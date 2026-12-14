#include "engine/system/_sdl/crashsdl.h"

#if defined(__ANDROID__) || defined(__EMSCRIPTEN__)

// Keep Android's native crash handler installed so debuggerd can capture the
// original fault and report library-relative addresses in logcat.
void InstallCrashHandler() {}
void CrashHandlerSetReportPath() {}

const char *CrashReportPath()
{
    return "";
}

#else

#include "engine/system/_sdl/crashcontext.h"
#include "engine/system/_sdl/userfiles.h"
#include "openblood/scriptlevel.h"
#include <signal.h>
#include <string.h>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>
#include <fcntl.h>
#include <io.h>
#include <sys/stat.h>
#else
#include <execinfo.h>
#include <fcntl.h>
#include <unistd.h>
#endif

static const int CRASH_MAX_FRAMES = 64;
static const int CRASH_STDERR = 2;

// The report goes to stderr and to a file in the port's user directory, so a
// crash from a normal Finder or Explorer launch (where stderr is not visible)
// can still be read afterwards, from the debug overlay's performance tab or by
// hand.
static int s_iCrashFile = -1;
static char s_szCrashPath[USER_FILE_MAX_PATH];

static void WriteBytes(int iFileDescriptor, const char *pData, size_t lSize)
{
#if defined(_WIN32)
    int iWritten = _write(iFileDescriptor, pData, static_cast<unsigned>(lSize));
#else
    ssize_t iWritten = write(iFileDescriptor, pData, lSize);
#endif
    (void)iWritten;
}

static void WriteText(const char *pszText)
{
    WriteBytes(CRASH_STDERR, pszText, strlen(pszText));
    if (s_iCrashFile >= 0)
        WriteBytes(s_iCrashFile, pszText, strlen(pszText));
}

static void WriteChar(char c)
{
    WriteBytes(CRASH_STDERR, &c, 1);
    if (s_iCrashFile >= 0)
        WriteBytes(s_iCrashFile, &c, 1);
}

static void WriteHexDigits(uint64 lValue, int iDigits)
{
    static const char s_aDigits[] = "0123456789abcdef";
    WriteText("0x");
    for (int i = iDigits - 1; i >= 0; i--)
        WriteChar(s_aDigits[(lValue >> (i * 4)) & 0xf]);
}

static void WriteDecimal(uint32 lValue)
{
    char szDigits[12];
    int iCount = 0;
    do {
        szDigits[iCount++] = static_cast<char>('0' + lValue % 10);
        lValue /= 10;
    } while (lValue && iCount < static_cast<int>(sizeof(szDigits)));
    while (iCount)
        WriteChar(szDigits[--iCount]);
}

static void WriteHex(const char *pszName, uint64 lValue)
{
    WriteText(pszName);
    WriteHexDigits(lValue, 16);
}

extern uint32 g_ScriptMessageCounts[0x10000];
extern uint32 g_lLastScriptMessage;

static void WriteScriptMessages()
{
    WriteText("last script message: ");
    WriteHexDigits(g_lLastScriptMessage, 4);
    WriteText("\ntop script messages:");
    uint32 aUsed[8];
    for (int rank = 0; rank < 8; rank++) {
        uint32 lBest = 0;
        uint32 lBestCount = 0;
        for (uint32 i = 0; i < 0x10000; i++) {
            bool bUsed = false;
            for (int j = 0; j < rank; j++) {
                if (aUsed[j] == i) {
                    bUsed = true;
                    break;
                }
            }
            if (!bUsed && g_ScriptMessageCounts[i] > lBestCount) {
                lBest = i;
                lBestCount = g_ScriptMessageCounts[i];
            }
        }
        if (!lBestCount)
            break;
        aUsed[rank] = lBest;
        WriteText(" ");
        WriteHexDigits(lBest, 4);
        WriteText(" x");
        WriteDecimal(lBestCount);
    }
    WriteText("\n");
}

static void WriteScriptState()
{
    WriteText("script: ");
    WriteText(ScriptRunningName());
    WriteHex(" object=", ScriptRunningObject());
    WriteText("\n");
}

// The part of the report every platform writes: what the game was doing.
static void WriteGameState()
{
    CrashContextWrite(CRASH_STDERR);
    if (s_iCrashFile >= 0)
        CrashContextWrite(s_iCrashFile);
    WriteScriptState();
    WriteScriptMessages();
}

#if defined(_WIN32)
// Windows: aborts (the guest's usage errors, ZDebugBreak) arrive as SIGABRT and
// faults as structured exceptions. The stack is named from openbloodmoney.pdb, next
// to the executable, through dbghelp.
static volatile LONG s_lReporting;

static void OpenCrashFile()
{
    if (s_szCrashPath[0])
        s_iCrashFile = _open(s_szCrashPath, _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY, _S_IREAD | _S_IWRITE);
}

static void CloseCrashFile()
{
    if (s_iCrashFile >= 0) {
        _close(s_iCrashFile);
        s_iCrashFile = -1;
    }
}

// An address as an offset into the executable, or as MODULE+offset when another
// image holds it (a level's script library, a system DLL).
static void WriteAddress(uint64 lAddress)
{
    HMODULE hExe = GetModuleHandleA(0);
    HMODULE hModule = 0;
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(lAddress), &hModule) &&
        hModule && hModule != hExe) {
        char szPath[MAX_PATH];
        DWORD lLength = GetModuleFileNameA(hModule, szPath, sizeof(szPath));
        const char *pszName = szPath;
        for (DWORD i = 0; i < lLength; i++) {
            if (szPath[i] == '\\' || szPath[i] == '/')
                pszName = szPath + i + 1;
        }
        WriteText(lLength ? pszName : "?");
        WriteText("+");
        WriteHexDigits(lAddress - reinterpret_cast<uint64>(hModule), 8);
        return;
    }
    WriteHexDigits(lAddress - reinterpret_cast<uint64>(hExe), 8);
}

static void WriteBacktrace()
{
    void *apFrames[CRASH_MAX_FRAMES];
    USHORT iCount = RtlCaptureStackBackTrace(0, CRASH_MAX_FRAMES, apFrames, 0);
    HANDLE hProcess = GetCurrentProcess();
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_LOAD_LINES | SYMOPT_DEFERRED_LOADS);
    bool bSymbols = SymInitialize(hProcess, 0, TRUE) != FALSE;
    WriteText("backtrace:\n");
    for (USHORT i = 0; i != iCount; i++) {
        const uint64 lAddress = reinterpret_cast<uint64>(apFrames[i]);
        WriteText("  ");
        WriteAddress(lAddress);
        if (bSymbols) {
            union {
                SYMBOL_INFO Info;
                char aBuffer[sizeof(SYMBOL_INFO) + 256];
            } Symbol;
            memset(&Symbol, 0, sizeof(Symbol));
            Symbol.Info.SizeOfStruct = sizeof(SYMBOL_INFO);
            Symbol.Info.MaxNameLen = 255;
            DWORD64 lDisplacement = 0;
            if (SymFromAddr(hProcess, lAddress, &lDisplacement, &Symbol.Info)) {
                WriteText(" ");
                WriteText(Symbol.Info.Name);
            }
            IMAGEHLP_LINE64 Line;
            memset(&Line, 0, sizeof(Line));
            Line.SizeOfStruct = sizeof(Line);
            DWORD lLineDisplacement = 0;
            if (SymGetLineFromAddr64(hProcess, lAddress, &lLineDisplacement, &Line)) {
                WriteText(" ");
                WriteText(Line.FileName);
                WriteText(":");
                WriteDecimal(Line.LineNumber);
            }
        }
        WriteText("\n");
    }
    if (bSymbols)
        SymCleanup(hProcess);
}

static void WriteReport(const char *pszWhat, DWORD lCode, uint64 lAddress, const EXCEPTION_RECORD *pRecord = 0)
{
    if (InterlockedExchange(&s_lReporting, 1))
        return;
    OpenCrashFile();
    WriteText(pszWhat);
    if (lCode) {
        WriteText(" code ");
        WriteHexDigits(lCode, 8);
        WriteText(" at ");
        WriteAddress(lAddress);
        // An access violation names the address it touched.
        if (pRecord && lCode == EXCEPTION_ACCESS_VIOLATION && pRecord->NumberParameters >= 2) {
            WriteText(pRecord->ExceptionInformation[0] == 1 ? " writing " : " reading ");
            WriteHexDigits(pRecord->ExceptionInformation[1], 16);
        }
    }
    WriteText("\n");
    WriteGameState();
    WriteBacktrace();
    CloseCrashFile();
}

static LONG WINAPI ExceptionFilter(EXCEPTION_POINTERS *pPointers)
{
    const EXCEPTION_RECORD *pRecord = pPointers->ExceptionRecord;
    WriteReport("fatal exception", pRecord->ExceptionCode, reinterpret_cast<uint64>(pRecord->ExceptionAddress), pRecord);
    return EXCEPTION_CONTINUE_SEARCH;
}

static void AbortHandler(int)
{
    WriteReport("fatal signal SIGABRT", 0, 0);
    signal(SIGABRT, SIG_DFL);
}

void InstallCrashHandler()
{
    SetUnhandledExceptionFilter(ExceptionFilter);
    signal(SIGABRT, AbortHandler);
}
#else
static void CrashHandler(int iSignal, siginfo_t *pInfo, void *)
{
    if (s_szCrashPath[0])
        s_iCrashFile = open(s_szCrashPath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    WriteText(iSignal == SIGSEGV ? "fatal signal SIGSEGV\n" : iSignal == SIGBUS ? "fatal signal SIGBUS\n"
            : iSignal == SIGILL                                                 ? "fatal signal SIGILL\n"
            : iSignal == SIGFPE                                                 ? "fatal signal SIGFPE\n"
            : iSignal == SIGTRAP                                                ? "fatal signal SIGTRAP (ZDebugBreak)\n"
                                                                                : "fatal signal SIGABRT\n");
    if (pInfo && (iSignal == SIGSEGV || iSignal == SIGBUS)) {
        WriteText("fault address: ");
        WriteHexDigits(reinterpret_cast<uintptr>(pInfo->si_addr), 16);
        WriteText("\n");
    }
    WriteGameState();
    WriteText("backtrace:\n");
    void *apFrames[CRASH_MAX_FRAMES];
    int iCount = backtrace(apFrames, CRASH_MAX_FRAMES);
    backtrace_symbols_fd(apFrames, iCount, STDERR_FILENO);
    if (s_iCrashFile >= 0)
        backtrace_symbols_fd(apFrames, iCount, s_iCrashFile);
    if (s_iCrashFile >= 0) {
        close(s_iCrashFile);
        s_iCrashFile = -1;
    }
    signal(iSignal, SIG_DFL);
    raise(iSignal);
}

void InstallCrashHandler()
{
    void *apUnwinderLoad[1];
    backtrace(apUnwinderLoad, 1);
    static const int Signals[] = { SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGTRAP, SIGABRT };
    struct sigaction Action;
    memset(&Action, 0, sizeof(Action));
    Action.sa_sigaction = CrashHandler;
    Action.sa_flags = SA_SIGINFO;
    sigemptyset(&Action.sa_mask);
    for (unsigned i = 0; i != sizeof(Signals) / sizeof(Signals[0]); i++)
        sigaction(Signals[i], &Action, 0);
}
#endif

void CrashHandlerSetReportPath()
{
    UserFilePath("crash.txt", s_szCrashPath);
    UserFileMakeParent(s_szCrashPath);
}

const char *CrashReportPath()
{
    return s_szCrashPath;
}

#endif
