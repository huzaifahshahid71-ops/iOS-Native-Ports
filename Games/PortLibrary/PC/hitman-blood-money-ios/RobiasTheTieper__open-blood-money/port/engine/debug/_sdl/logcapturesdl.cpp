#include "engine/debug/_sdl/logcapturesdl.h"

#include <stdio.h>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

// The ring of kept lines. A message with line breaks is kept as one line per
// break, so the Log tab can give every line the same height.
static SLogCaptureLine s_aLines[LOG_CAPTURE_LINES];
static uint64 s_lTotal;
static uint64 s_lFirst;
static uint64 s_lDropped;
static SDL_Mutex *s_pMutex;
static SDL_LogOutputFunction s_pDefaultOutput;
static void *s_pDefaultUserData;

#if defined(_WIN32)
// Where the lines are written: the redirected file or pipe, or a console.
static HANDLE s_hOutput;
static bool s_bOutputConsole;
#endif

void LogCaptureLock()
{
    if (s_pMutex)
        SDL_LockMutex(s_pMutex);
}

void LogCaptureUnlock()
{
    if (s_pMutex)
        SDL_UnlockMutex(s_pMutex);
}

uint32 LogCaptureCount()
{
    return static_cast<uint32>(s_lTotal - s_lFirst);
}

const SLogCaptureLine &LogCaptureLine(uint32 lIndex)
{
    return s_aLines[(s_lFirst + lIndex) % LOG_CAPTURE_LINES];
}

uint64 LogCaptureDropped()
{
    return s_lDropped;
}

void LogCaptureClear()
{
    LogCaptureLock();
    s_lFirst = s_lTotal;
    s_lDropped = 0;
    LogCaptureUnlock();
}

static void KeepLine(int lCategory, SDL_LogPriority ePriority, uint64 lTicksMs, const char *pszText, size_t lLength)
{
    SLogCaptureLine &Line = s_aLines[s_lTotal % LOG_CAPTURE_LINES];
    Line.lTicksMs = lTicksMs;
    Line.ePriority = ePriority;
    Line.lCategory = lCategory;
    if (lLength >= sizeof(Line.szText))
        lLength = sizeof(Line.szText) - 1;
    SDL_memcpy(Line.szText, pszText, lLength);
    Line.szText[lLength] = 0;
    s_lTotal++;
    if (s_lTotal - s_lFirst > LOG_CAPTURE_LINES) {
        s_lFirst = s_lTotal - LOG_CAPTURE_LINES;
        s_lDropped++;
    }
}

static void KeepMessage(int lCategory, SDL_LogPriority ePriority, const char *pszMessage)
{
    const uint64 lTicksMs = SDL_GetTicks();
    const char *pszLine = pszMessage;
    for (;;) {
        const char *pszEnd = SDL_strchr(pszLine, '\n');
        size_t lLength = pszEnd ? static_cast<size_t>(pszEnd - pszLine) : SDL_strlen(pszLine);
        if (lLength && pszLine[lLength - 1] == '\r')
            lLength--;
        // A trailing line break ends the message rather than adding an empty line.
        if (pszEnd || lLength || pszLine == pszMessage)
            KeepLine(lCategory, ePriority, lTicksMs, pszLine, lLength);
        if (!pszEnd || !pszEnd[1])
            break;
        pszLine = pszEnd + 1;
    }
}

#if defined(_WIN32)
// SDL's prefixes (SDL_log.c, GetLogPriorityPrefix), so redirected logs read as
// they did when SDL wrote them.
static const char *PriorityPrefix(SDL_LogPriority ePriority)
{
    switch (ePriority) {
    case SDL_LOG_PRIORITY_WARN:
        return "WARNING: ";
    case SDL_LOG_PRIORITY_ERROR:
    case SDL_LOG_PRIORITY_CRITICAL:
        return "ERROR: ";
    default:
        return "";
    }
}

static void WriteOutput(SDL_LogPriority ePriority, const char *pszMessage)
{
    const bool bDebugger = IsDebuggerPresent() != 0;
    if (!s_hOutput && !bDebugger)
        return;
    const char *pszPrefix = PriorityPrefix(ePriority);
    const size_t lLength = SDL_strlen(pszPrefix) + SDL_strlen(pszMessage) + 3;
    char *pszOutput = static_cast<char *>(SDL_malloc(lLength));
    if (!pszOutput)
        return;
    SDL_snprintf(pszOutput, lLength, "%s%s\r\n", pszPrefix, pszMessage);
    if (bDebugger || s_bOutputConsole) {
        const int lWide = MultiByteToWideChar(CP_UTF8, 0, pszOutput, -1, 0, 0);
        wchar_t *pszWide = lWide > 0 ? static_cast<wchar_t *>(SDL_malloc(lWide * sizeof(wchar_t))) : 0;
        if (pszWide && MultiByteToWideChar(CP_UTF8, 0, pszOutput, -1, pszWide, lWide) > 0) {
            if (bDebugger)
                OutputDebugStringW(pszWide);
            DWORD lWritten = 0;
            if (s_hOutput && s_bOutputConsole)
                WriteConsoleW(s_hOutput, pszWide, static_cast<DWORD>(lWide - 1), &lWritten, 0);
        }
        SDL_free(pszWide);
    }
    if (s_hOutput && !s_bOutputConsole) {
        DWORD lWritten = 0;
        WriteFile(s_hOutput, pszOutput, static_cast<DWORD>(SDL_strlen(pszOutput)), &lWritten, 0);
    }
    SDL_free(pszOutput);
}
#endif

static void SDLCALL LogOutput(void *pUserData, int lCategory, SDL_LogPriority ePriority, const char *pszMessage)
{
    if (!pszMessage)
        return;
    LogCaptureLock();
    KeepMessage(lCategory, ePriority, pszMessage);
#if defined(_WIN32)
    (void)pUserData;
    WriteOutput(ePriority, pszMessage);
#else
    if (s_pDefaultOutput)
        s_pDefaultOutput(s_pDefaultUserData ? s_pDefaultUserData : pUserData, lCategory, ePriority, pszMessage);
#endif
    LogCaptureUnlock();
}

void LogCaptureInstall()
{
    if (s_pMutex)
        return;
    s_pMutex = SDL_CreateMutex();
    SDL_GetLogOutputFunction(&s_pDefaultOutput, &s_pDefaultUserData);
    SDL_SetLogOutputFunction(LogOutput, 0);
}

bool LogConsoleRequested(int argc, char **argv)
{
    const char *pszEnv = SDL_getenv("OPENBLOOD_CONSOLE");
    if (pszEnv && pszEnv[0] && SDL_strcmp(pszEnv, "0") != 0)
        return true;
    for (int i = 1; i < argc; i++) {
        if (argv[i] && SDL_strcmp(argv[i], "--console") == 0)
            return true;
    }
    return false;
}

void LogConsoleSetup(bool bConsole)
{
#if defined(_WIN32)
    LogCaptureLock();
    // Output a tool redirected to a file or pipe, or a console the program was
    // started with, is used as it is.
    HANDLE hError = GetStdHandle(STD_ERROR_HANDLE);
    const DWORD lType = hError && hError != INVALID_HANDLE_VALUE ? GetFileType(hError) : FILE_TYPE_UNKNOWN;
    DWORD lMode = 0;
    if (lType == FILE_TYPE_DISK || lType == FILE_TYPE_PIPE) {
        s_hOutput = hError;
        s_bOutputConsole = false;
    } else if (lType == FILE_TYPE_CHAR && GetConsoleMode(hError, &lMode)) {
        s_hOutput = hError;
        s_bOutputConsole = true;
    } else if (bConsole && (AttachConsole(ATTACH_PARENT_PROCESS) || AllocConsole())) {
        // --console: the terminal the game was started from, or a new window.
        HANDLE hConsole = CreateFileW(L"CONOUT$", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0,
            OPEN_EXISTING, 0, 0);
        if (hConsole != INVALID_HANDLE_VALUE) {
            SetStdHandle(STD_OUTPUT_HANDLE, hConsole);
            SetStdHandle(STD_ERROR_HANDLE, hConsole);
            FILE *pStream = 0;
            freopen_s(&pStream, "CONOUT$", "w", stdout);
            freopen_s(&pStream, "CONOUT$", "w", stderr);
            s_hOutput = hConsole;
            s_bOutputConsole = true;
        }
    }
    LogCaptureUnlock();
#else
    (void)bConsole;
#endif
}
