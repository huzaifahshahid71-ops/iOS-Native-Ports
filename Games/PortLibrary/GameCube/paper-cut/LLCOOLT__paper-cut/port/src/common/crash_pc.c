/* Crash reports for bring-up: on a fatal signal/exception, print the fault
 * and a symbolized backtrace to stderr. Installed from portCrashInit(). */
#include "port/file_pc.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "port/platform.h"
#include "port/low_address.h"
#include "port/soft_crash.h"
#include "port/gpu_start.h"
#include "port/build_id.h"
#include "port/bg_write.h" /* (portLogPipeDrain: the log's last lines before a report) */
#include "port/boot_fail.h"
#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

/* The crash report file (portCrashSetReportPath): what is printed for a
 * crash or stall also goes there, after a header with the build and where
 * the game was (portCrashSetContext), so it can be copied from the game at
 * the next start (Aurora: the settings page) or found in the save folder. */
static char sReportPath[1024];
static char sContext[200];
static char sMessage[400];

/* Ending on purpose (portCrashQuitStarted, port/platform.h): set by the quit paths and by the quit
 * signals' handler, read by the fault handlers below. */
static volatile int sQuitting;

void portCrashQuitStarted(void) {
    sQuitting = 1;
}

int portCrashQuitting(void) {
    return sQuitting;
}

void portCrashSetMessage(const char* text) {
    snprintf(sMessage, sizeof(sMessage), "%s", text);
}

/* (each half: the path made ready for the handlers, which only open it: Windows its UTF-16) */
static void reportPathSet(void);

/* Which Paper Cut crashed: the report's first line, and the log's at a crash or stall (players
 * can't always say which version they had). portBuildVersion is the version the About page and
 * online play show ("0.6.0", or "dev+<commit>"); made ready here, outside the handlers, since
 * its first call builds a string. */
#if defined(_WIN32)
#define CRASH_PLATFORM "Windows"
#elif defined(__ANDROID__)
#define CRASH_PLATFORM "Android"
#elif defined(__APPLE__) && TARGET_OS_IPHONE
#define CRASH_PLATFORM "iOS"
#elif defined(__APPLE__)
#define CRASH_PLATFORM "macOS"
#elif defined(__EMSCRIPTEN__)
#define CRASH_PLATFORM "Web"
#elif defined(__linux__)
#define CRASH_PLATFORM "Linux"
#else
#define CRASH_PLATFORM "?"
#endif
#if defined(_M_ARM64) || defined(__aarch64__)
#define CRASH_ARCH " arm64"
#elif defined(_M_X64) || defined(__x86_64__)
#define CRASH_ARCH " x86_64"
#else
#define CRASH_ARCH ""
#endif
#ifdef TTYD_BACKEND_AURORA
#define CRASH_BACKEND "Aurora"
#else
#define CRASH_BACKEND "headless"
#endif
static char sVersion[200];
static volatile int sVersionLogged;

static void versionReady(void) {
    if (sVersion[0] == '\0') {
        snprintf(sVersion, sizeof(sVersion), "Paper Cut: %s (" CRASH_PLATFORM CRASH_ARCH ", " CRASH_BACKEND ")\n",
                 portBuildVersion());
    }
}

void portCrashSetReportPath(const char* path) {
    versionReady();
    snprintf(sReportPath, sizeof(sReportPath), "%s", path != NULL ? path : "");
    reportPathSet();
}

void portCrashSetContext(const char* text) {
    snprintf(sContext, sizeof(sContext), "%s", text);
}

/* the last log lines (a ring), written at the report's end: what led up to it */
#define LOG_LINES 24
static char sLog[LOG_LINES][240];
static unsigned sLogNext;
/* and a longer ring of the same lines for a report file (port/settings/features/report_kit.cpp): the last
   KEEP_LINES, each cut where sLog's is */
#define KEEP_LINES 2000
static char sKeep[KEEP_LINES][240];
static unsigned sKeepNext;
static char sGpu[160];

void portCrashLogLine(const char* text) {
    /* (any thread logs: each line claims its own slot) */
    char* line = sLog[__atomic_fetch_add(&sLogNext, 1, __ATOMIC_RELAXED) % LOG_LINES];
    size_t i;
    snprintf(line, sizeof(sLog[0]), "%s", text != NULL ? text : "");
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == '\n' || line[i] == '\r') {
            line[i] = ' '; /* one line each */
        }
    }
    /* the longer ring a report file takes (portCrashLogKeep): the same line, a copy */
    {
        char* keep = sKeep[__atomic_fetch_add(&sKeepNext, 1, __ATOMIC_RELAXED) % KEEP_LINES];
        memcpy(keep, line, sizeof(sKeep[0]) - 1);
        keep[sizeof(sKeep[0]) - 1] = '\0';
    }
}

/* the longer ring's lines, oldest first, a line each (soft_crash.h: Make a report file); the length written */
size_t portCrashLogKeep(char* out, size_t size) {
    const unsigned next = __atomic_load_n(&sKeepNext, __ATOMIC_RELAXED);
    unsigned i, first = next > KEEP_LINES ? next - KEEP_LINES : 0;
    size_t n = 0;
    if (out == NULL || size == 0) {
        return 0;
    }
    out[0] = '\0';
    for (i = first; i < next && n + 1 < size; i++) {
        const int w = snprintf(out + n, size - n, "%s\n", sKeep[i % KEEP_LINES]);
        if (w < 0) {
            break;
        }
        n = n + (size_t)w >= size ? size - 1 : n + (size_t)w;
    }
    return n;
}

void portCrashSetGpu(const char* text) {
    snprintf(sGpu, sizeof(sGpu), "%s", text != NULL ? text : "");
}

const char* portCrashGpu(void) {
    return sGpu;
}

/* the graphics API starting now (port/include/port/gpu_start.h): the report says so, and on Windows the process
 * ends with PORT_EXIT_GPU_START, so Paper Cut.exe starts the game again without it */
static char sGpuStarting[48];

void portCrashSetGpuStarting(const char* api) {
    snprintf(sGpuStarting, sizeof(sGpuStarting), "%s", api != NULL ? api : "");
}

/* The start before its first frame (port/include/port/boot_fail.h): a crash then, or a graphics API that stays
 * starting, starts this program again as the helper that shows the message box. Set only by the Aurora backend
 * (main_aurora.c); never on a phone or tablet (one app: their next start says it). */
static volatile int sBooting;
static volatile int sBootHelper;   /* the helper can be started: its path made ready (bootPrepare) */
static int sBootUnderStart;        /* Paper Cut.exe's tries ($TTYD_START_TRIES): it starts the game again itself */
static int sBootStallSecs;         /* a graphics API starting this long with no first frame: the helper */
static int sBootWaitTest;          /* tests ($TTYD_RESTART_WAIT): this process waits for the helper, as a restart does */
static volatile int sBootWaiting;  /* waiting for the helper: no stall for $TTYD_WATCHDOG */
static const char kBootWhen[] = "when: starting, before the first frame (the window never drew)\n";
static int bootPrepare(void);      /* (each half) */
static void bootSpawn(const char* kind);
static void bootStallWatch(void);

void portCrashBootBegin(void) {
    const char* secs = getenv("TTYD_BOOT_STALL_SECS");
    const char* helper = getenv("TTYD_BOOT_FAIL_HELPER");
    sBooting = 1;
    sBootUnderStart = getenv("TTYD_START_TRIES") != NULL;
    sBootWaitTest = getenv("TTYD_RESTART_WAIT") != NULL;
    /* (tests' runs wait without limits on a loaded machine: no stall watch unless asked) */
    sBootStallSecs = secs != NULL && secs[0] != '\0' ? atoi(secs) : getenv("TTYD_FAST") != NULL ? 0 : 60;
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE) || defined(__EMSCRIPTEN__)
    (void)helper;
    (void)bootPrepare;
    sBootHelper = 0;
#else
    sBootHelper = (helper == NULL || helper[0] != '0') && bootPrepare();
#endif
    if (sBootHelper && sBootStallSecs > 0) {
        bootStallWatch();
    }
}

void portCrashBootDone(void) {
    sBooting = 0;
}

int portCrashBooting(void) {
    return sBooting;
}

/* this run's last log lines, oldest first, a line each (port/include/port/soft_crash.h: Report a problem) */
size_t portCrashLogTail(char* out, size_t size) {
    const unsigned next = __atomic_load_n(&sLogNext, __ATOMIC_RELAXED);
    unsigned i, first = next > LOG_LINES ? next - LOG_LINES : 0;
    size_t n = 0;
    if (out == NULL || size == 0) {
        return 0;
    }
    out[0] = '\0';
    for (i = first; i < next && n + 1 < size; i++) {
        const int w = snprintf(out + n, size - n, "%s\n", sLog[i % LOG_LINES]);
        if (w < 0) {
            break;
        }
        n = n + (size_t)w >= size ? size - 1 : n + (size_t)w;
    }
    return n;
}

/* the ring's lines, oldest first, through put */
static void logTail(void (*put)(const char* line)) {
    unsigned i, first = sLogNext > LOG_LINES ? sLogNext - LOG_LINES : 0;
    if (sLogNext == 0) {
        return;
    }
    put("\nlast log lines:\n");
    for (i = first; i < sLogNext; i++) {
        put(sLog[i % LOG_LINES]);
        put("\n");
    }
}

/* Sound-name words (include/sfx_name_word.h) and crowd NPCs' names tell
 * numbers from name pointers as GameCube does, by the 0x80000000 address
 * bit; 64-bit hosts normally place images, heaps and stacks above it. Not
 * always: with Windows' bottom-up or high-entropy ASLR off (Exploit
 * Protection) the heap and the stacks lie near the bottom. That once stopped
 * the game and the launcher at start (an abort here); now such memory is
 * noted, and those words are then told apart by what they point at
 * (port/include/port/low_address.h). */
void portCheckHostAddress(const void* p, const char* what) {
    if ((uintptr_t)p < 0x80000000u) {
        printf("[memory] %s at %p is under 2 GiB: names are told from numbers by their text\n", what, p);
        fflush(stdout);
        gPortLowAddresses = 1;
    } else if (getenv("TTYD_TRACE")) {
        printf("[trace] %s at %p\n", what, p);
    }
}

/* $TTYD_CRASH_TEST=early (tests): a crash as soon as the handlers are in, before Aurora starts and
 * before the settings load (a graphics driver's crash in aurora_initialize): its report must be
 * there all the same (portCrashReportEarly). The other kinds: portCrashTestFrame, below. */
static void crashTestEarly(void) {
    const char* v = getenv("TTYD_CRASH_TEST");
    if (v != NULL && strcmp(v, "early") == 0) {
        printf("[crash test] early, before Aurora starts\n");
        fflush(stdout);
        *(volatile int*)(uintptr_t)8 = 1;
    }
}

static void checkAddressSpace(void) {
    static const char image[] = "";
    char stack = 0; /* (only its address is used) */
    void* heap = malloc(16);
    portCheckHostAddress(image, "the executable image");
    portCheckHostAddress(&stack, "the stack");
    portCheckHostAddress(heap, "the C heap");
    if (portLowAddressesAslrOff()) {
        printf("[memory] TTYD_LOW_ADDRESSES: started with bottom-up and high-entropy ASLR off; stack %p, heap %p\n",
               (void*)&stack, heap);
        fflush(stdout);
    } else if (portLowAddressesReservedMiB() > 0) {
        printf("[memory] TTYD_LOW_ADDRESSES: %llu MiB from 4 GiB up reserved; stack %p, heap %p\n",
               portLowAddressesReservedMiB(), (void*)&stack, heap);
        fflush(stdout);
    }
    if (getenv("TTYD_TRACE")) {
        printf("[trace] image %p stack %p heap %p\n", (const void*)image, (void*)&stack, heap);
    }
    free(heap);
}

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <signal.h>
#include <stdarg.h>
#include <string.h>

/* A thread context's program counter, frame and stack pointers and StackWalk64's machine: x64, or
 * ARM64 (Windows on ARM, cmake/toolchains/windows-arm64-clang.cmake). */
#if defined(_M_ARM64) || defined(__aarch64__)
#define CTX_PC(c) ((c).Pc)
#define CTX_FP(c) ((c).Fp)
#define CTX_SP(c) ((c).Sp)
#define CTX_MACHINE IMAGE_FILE_MACHINE_ARM64
#else
#define CTX_PC(c) ((c).Rip)
#define CTX_FP(c) ((c).Rbp)
#define CTX_SP(c) ((c).Rsp)
#define CTX_MACHINE IMAGE_FILE_MACHINE_AMD64
#endif

/* The report is written with CreateFileW/WriteFile only, to a path made ready beforehand: a crash
 * from heap corruption or inside the C runtime can hold the heap's or stdio's lock, and fopen or
 * vfprintf would then wait for ever (a hang instead of a report). Each write goes straight to the
 * file, so the header and the crash's line are there before the symbol lookups (dbghelp, which
 * allocates) start. */
static HANDLE sReport = INVALID_HANDLE_VALUE;
static wchar_t sReportPathW[1024];
/* a report written this run: the abort() that follows an invalid parameter's report keeps it
 * rather than writing its own over it */
static volatile LONG sReported;

static void reportPathSet(void) {
    if (sReportPath[0] == '\0' ||
        MultiByteToWideChar(CP_UTF8, 0, sReportPath, -1, sReportPathW, (int)(sizeof(sReportPathW) / sizeof(wchar_t))) == 0) {
        sReportPathW[0] = 0;
    }
}

static void writeRaw(HANDLE h, const char* text, size_t n) {
    DWORD written;
    if (h != NULL && h != INVALID_HANDLE_VALUE && n > 0) {
        WriteFile(h, text, (DWORD)n, &written, NULL);
    }
}

/* stderr, and the report file while one is open (no stdio: see above) */
static void out(const char* fmt, ...) {
    char buf[1024];
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n > (int)sizeof(buf) - 1) {
        n = (int)sizeof(buf) - 1;
    }
    if (n > 0) {
        writeRaw(GetStdHandle(STD_ERROR_HANDLE), buf, (size_t)n);
        writeRaw(sReport, buf, (size_t)n);
    }
}

/* Starts the report file: the build, where the game was, the message, and
 * where the executable is loaded (offsets symbolize against that build). */
static void reportBegin(const char* what) {
    char buf[1400];
    int n;
    portLogPipeDrain(500); /* (the log's lines the pipe still holds: in the file before the report's) */
    if (!sVersionLogged && sVersion[0] != '\0') {
        /* the log's header too (headless runs and early crashes have no report file) */
        sVersionLogged = 1;
        writeRaw(GetStdHandle(STD_ERROR_HANDLE), "\n", 1);
        writeRaw(GetStdHandle(STD_ERROR_HANDLE), sVersion, strlen(sVersion));
    }
    if (sReportPathW[0] == 0 || sReport != INVALID_HANDLE_VALUE || sReported) {
        return;
    }
    sReport = CreateFileW(sReportPathW, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL,
                          NULL);
    if (sReport == INVALID_HANDLE_VALUE) {
        return;
    }
    sReported = 1;
    n = snprintf(buf, sizeof(buf),
                 "%sPaper Cut %s report\nversion: %s, built %s %s\ngame: %s\n%s%s%s%s%s%s%s%s%simage: %p\n", sVersion,
                 what, PORT_REGION_SHORT " (" PORT_GAME_ID ")", __DATE__, __TIME__, sContext[0] != '\0' ? sContext : "?",
                 sGpu[0] != '\0' ? "gpu: " : "", sGpu, sGpu[0] != '\0' ? "\n" : "",
                 sGpuStarting[0] != '\0' ? "while starting the graphics API: " : "", sGpuStarting,
                 sGpuStarting[0] != '\0' ? " (the next start passes it over)\n" : "",
                 sMessage[0] != '\0' ? "message: " : "", sMessage, sMessage[0] != '\0' ? "\n" : "",
                 (void*)GetModuleHandleA(NULL));
    writeRaw(sReport, buf, n > 0 && n < (int)sizeof(buf) ? (size_t)n : 0);
    if (sBooting) {
        writeRaw(sReport, kBootWhen, sizeof(kBootWhen) - 1); /* (the next start offers Safe graphics: boot_fail.h) */
    }
}

static void putReport(const char* line) {
    writeRaw(sReport, line, strlen(line));
}

static void reportEnd(void) {
    if (sReport != INVALID_HANDLE_VALUE) {
        logTail(putReport);
        FlushFileBuffers(sReport);
        CloseHandle(sReport);
        sReport = INVALID_HANDLE_VALUE;
    }
}

/* dbghelp once (SymInitialize again without SymCleanup fails) */
static void symbolsReady(HANDLE proc) {
    static LONG sReady;
    if (InterlockedExchange(&sReady, 1) == 0) {
        SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
        SymInitialize(proc, NULL, TRUE);
    }
}

static void printFrame(HANDLE proc, DWORD64 addr) {
    char buf[sizeof(SYMBOL_INFO) + 256];
    SYMBOL_INFO* sym = (SYMBOL_INFO*)buf;
    DWORD64 disp = 0;
    IMAGEHLP_LINE64 line;
    DWORD lineDisp = 0;
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    line.SizeOfStruct = sizeof(line);
    if (SymFromAddr(proc, addr, &disp, sym)) {
        if (SymGetLineFromAddr64(proc, addr, &lineDisp, &line)) {
            out("  %016llx %s+0x%llx (%s:%lu)\n", (unsigned long long)addr, sym->Name,
                    (unsigned long long)disp, line.FileName, (unsigned long)line.LineNumber);
        } else {
            out("  %016llx %s+0x%llx\n", (unsigned long long)addr, sym->Name, (unsigned long long)disp);
        }
    } else {
        /* no symbol (a system DLL): its module, e.g. where a stalled thread waits */
        HMODULE mod = NULL;
        char name[MAX_PATH];
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               (LPCSTR)(uintptr_t)addr, &mod) &&
            GetModuleFileNameA(mod, name, sizeof(name)) != 0) {
            const char* base = strrchr(name, '\\');
            out("  %016llx %s+0x%llx\n", (unsigned long long)addr, base != NULL ? base + 1 : name,
                    (unsigned long long)(addr - (DWORD64)(uintptr_t)mod));
        } else {
            out("  %016llx ?\n", (unsigned long long)addr);
        }
    }
}

/* the exception being reported, for the walk on a fresh thread (a stack overflow) */
static EXCEPTION_RECORD sOverflowRec;
static CONTEXT sOverflowCtx;
static HANDLE sOverflowThread;

static void reportException(const EXCEPTION_RECORD* rec, const CONTEXT* from, HANDLE thread) {
    HANDLE proc = GetCurrentProcess();
    CONTEXT ctx = *from;
    STACKFRAME64 frame = {0};
    int i;
    reportBegin("crash");
    out("\n*** crash: exception 0x%08lx at %p", (unsigned long)rec->ExceptionCode, rec->ExceptionAddress);
    if (rec->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && rec->NumberParameters >= 2) {
        out(" (%s 0x%llx)", rec->ExceptionInformation[0] ? "write to" : "read from",
                (unsigned long long)rec->ExceptionInformation[1]);
    } else if (rec->ExceptionCode == EXCEPTION_STACK_OVERFLOW) {
        out(" (stack overflow)");
    }
    out("\n");
    symbolsReady(proc);
    frame.AddrPC.Offset = CTX_PC(ctx);
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrFrame.Offset = CTX_FP(ctx);
    frame.AddrFrame.Mode = AddrModeFlat;
    frame.AddrStack.Offset = CTX_SP(ctx);
    frame.AddrStack.Mode = AddrModeFlat;
    for (i = 0; i < 48; i++) {
        if (!StackWalk64(CTX_MACHINE, proc, thread, &frame, &ctx, NULL, SymFunctionTableAccess64,
                         SymGetModuleBase64, NULL) ||
            frame.AddrPC.Offset == 0) {
            break;
        }
        printFrame(proc, frame.AddrPC.Offset);
    }
    reportEnd();
}

static DWORD WINAPI overflowReport(void* arg) {
    (void)arg;
    reportException(&sOverflowRec, &sOverflowCtx, sOverflowThread);
    return 0;
}

static LONG WINAPI onException(EXCEPTION_POINTERS* info) {
    HANDLE proc = GetCurrentProcess();
    if (sQuitting) {
        /* ending on purpose (the window closed, the system logging off): part of ending, no report */
        TerminateProcess(proc, 0);
    }
    if (info->ExceptionRecord->ExceptionCode == EXCEPTION_STACK_OVERFLOW) {
        /* this thread's stack is all but gone (SetThreadStackGuarantee's few pages on the main thread): the
         * walk and dbghelp run on a thread of their own, with this one's context */
        HANDLE helper;
        sOverflowRec = *info->ExceptionRecord;
        sOverflowCtx = *info->ContextRecord;
        sOverflowThread = NULL;
        DuplicateHandle(proc, GetCurrentThread(), proc, &sOverflowThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
        helper = CreateThread(NULL, 512 * 1024, overflowReport, NULL, 0, NULL);
        if (helper != NULL) {
            WaitForSingleObject(helper, 30000);
            bootSpawn("crash");
            return EXCEPTION_EXECUTE_HANDLER;
        }
    }
    reportException(info->ExceptionRecord, info->ContextRecord, GetCurrentThread());
    bootSpawn("crash"); /* (before the first frame: the message box, boot_fail.h) */
    if (sGpuStarting[0] != '\0') {
        TerminateProcess(proc, PORT_EXIT_GPU_START); /* (Paper Cut.exe starts the game again without that API) */
    }
    return EXCEPTION_EXECUTE_HANDLER;
}

/* abort() (also std::terminate, an uncaught C++ exception in Aurora or Dawn)
 * raises SIGABRT and then fast-fails (0xC0000409), which no exception filter
 * or debugger sees: print where it came from first. */
static void onAbort(int sig) {
    HANDLE proc = GetCurrentProcess();
    void* frames[48];
    USHORT n, i;
    (void)sig;
    if (sQuitting) {
        TerminateProcess(proc, 0); /* (ending on purpose: no report) */
    }
    if (sReported) {
        /* the abort() after a report already written (an invalid parameter's): that one stays */
        bootSpawn("crash");
        return;
    }
    fflush(stdout); /* (abort: std::terminate and the like, no fault inside stdio; the log's last lines) */
    reportBegin("crash");
    out("\n*** crash: abort()\n");
    symbolsReady(proc);
    n = CaptureStackBackTrace(1, 48, frames, NULL);
    for (i = 0; i < n; i++) {
        printFrame(proc, (DWORD64)(uintptr_t)frames[i]);
    }
    reportEnd();
    bootSpawn("crash"); /* (Aurora's fatal errors at start too) */
    if (sGpuStarting[0] != '\0') {
        TerminateProcess(proc, PORT_EXIT_GPU_START); /* (Paper Cut.exe starts the game again without that API) */
    }
}

/* The C runtime reports invalid arguments (e.g. a bad printf format pointer)
 * by ending the process silently: print where it happened first. */
static void onInvalidParameter(const wchar_t* expr, const wchar_t* func, const wchar_t* file, unsigned line,
                               uintptr_t reserved) {
    HANDLE proc = GetCurrentProcess();
    void* frames[48];
    USHORT n, i;
    (void)expr, (void)func, (void)file, (void)line, (void)reserved;
    if (sQuitting) {
        TerminateProcess(proc, 0); /* (ending on purpose: no report) */
    }
    reportBegin("crash");
    out("\n*** crash: invalid argument to a C runtime function\n");
    symbolsReady(proc);
    n = CaptureStackBackTrace(1, 48, frames, NULL);
    for (i = 0; i < n; i++) {
        printFrame(proc, (DWORD64)(uintptr_t)frames[i]);
    }
    reportEnd();
    abort(); /* (onAbort leaves this report as it is: sReported) */
}

/* $TTYD_WATCHDOG=<seconds>: if no frame completes for that long, print the
 * main thread's stack (where the game is stuck) and exit with status 4. */
static volatile LONG sFrames;
static HANDLE sMainThread;

void portWatchdogFrame(void) {
    InterlockedIncrement(&sFrames);
}

static DWORD WINAPI watchdog(void* arg) {
    int secs = (int)(intptr_t)arg, idle = 0;
    LONG last = -1;
    for (;;) {
        Sleep(1000);
        if (sFrames != last || portIsPaused() || sBootWaiting) {
            last = sFrames;
            idle = 0;
        } else if (++idle >= secs) {
            HANDLE proc = GetCurrentProcess();
            CONTEXT ctx;
            STACKFRAME64 frame = {0};
            int i;
            SuspendThread(sMainThread);
            memset(&ctx, 0, sizeof(ctx));
            ctx.ContextFlags = CONTEXT_FULL;
            GetThreadContext(sMainThread, &ctx);
            reportBegin("stall");
            out("\n*** stall: no frame for %d s; main thread:\n", secs);
            symbolsReady(proc);
            printFrame(proc, CTX_PC(ctx)); /* even if the walk below cannot start (a thread in a system wait) */
            frame.AddrPC.Offset = CTX_PC(ctx);
            frame.AddrPC.Mode = AddrModeFlat;
            frame.AddrFrame.Offset = CTX_FP(ctx);
            frame.AddrFrame.Mode = AddrModeFlat;
            frame.AddrStack.Offset = CTX_SP(ctx);
            frame.AddrStack.Mode = AddrModeFlat;
            for (i = 0; i < 48; i++) {
                if (!StackWalk64(CTX_MACHINE, proc, sMainThread, &frame, &ctx, NULL,
                                 SymFunctionTableAccess64, SymGetModuleBase64, NULL) ||
                    frame.AddrPC.Offset == 0) {
                    break;
                }
                printFrame(proc, frame.AddrPC.Offset);
            }
            fflush(stderr);
            reportEnd();
            _Exit(4);
        }
    }
    return 0;
}

/* Integer division by zero: the PowerPC result, as the GameCube computes it
 * (divzero_pc.c). First in line, before any crash report. Unchecked by AddressSanitizer: first in line, it
 * also sees the faults that build's own handler, after it, answers by mapping its shadow memory, and a checked
 * read here would fault again and again. */
#if defined(__clang__)
__attribute__((no_sanitize("address")))
#endif
static LONG WINAPI onIntDivide(EXCEPTION_POINTERS* info) {
#if defined(_M_ARM64) || defined(__aarch64__)
    /* ARM64's divide gives 0 rather than trapping (clang adds no check), as on Android and Apple
     * silicon: nothing to emulate */
    (void)info;
    return EXCEPTION_CONTINUE_SEARCH;
#else
    DWORD code = info->ExceptionRecord->ExceptionCode;
    CONTEXT* ctx = info->ContextRecord;
    if ((code == EXCEPTION_INT_DIVIDE_BY_ZERO || code == EXCEPTION_INT_OVERFLOW) &&
        portEmulateIntDivide((unsigned long long*)&ctx->Rax, (unsigned long long*)&ctx->Rdx,
                             (unsigned long long*)&ctx->Rip, code == EXCEPTION_INT_OVERFLOW)) {
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
#endif
}

/* The helper (port/include/port/boot_fail.h): this program again, "--boot-fail <kind> <pid>", started from the
 * exception filter with CreateProcessW only (kernel32: no heap or stdio of this process needed); the game's
 * console or redirected output given to it, so its lines are in the same log. */
static wchar_t sBootExe[1024];
static wchar_t sBootLine[1200];
static volatile LONG sBootSpawned;

static int bootPrepare(void) {
    const DWORD n = GetModuleFileNameW(NULL, sBootExe, (DWORD)(sizeof(sBootExe) / sizeof(sBootExe[0])));
    return n > 0 && n < sizeof(sBootExe) / sizeof(sBootExe[0]) - 1;
}

static void bootSpawn(const char* kind) {
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    wchar_t wkind[16];
    size_t i;
    if (!sBooting || !sBootHelper) {
        return;
    }
    if (sGpuStarting[0] != '\0' && sBootUnderStart && strcmp(kind, "crash") == 0) {
        return; /* (Paper Cut.exe starts the game again without that API first: gpu_start.h) */
    }
    if (InterlockedExchange(&sBootSpawned, 1) != 0) {
        return;
    }
    for (i = 0; kind[i] != '\0' && i + 1 < sizeof(wkind) / sizeof(wkind[0]); i++) {
        wkind[i] = (wchar_t)(unsigned char)kind[i];
    }
    wkind[i] = 0;
    swprintf(sBootLine, sizeof(sBootLine) / sizeof(sBootLine[0]), L"\"%ls\" --boot-fail %ls %lu", sBootExe, wkind,
             (unsigned long)GetCurrentProcessId());
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    portLogPipeSettle(500); /* (this start's lines in the log's file before the helper's: port/bg_write.h) */
    if (CreateProcessW(sBootExe, sBootLine, NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hThread);
        out("\n[boot-fail] the start failed before the first frame (%s): the message box, process %lu\n", kind,
            (unsigned long)pi.dwProcessId);
        if (sBootWaitTest && strcmp(kind, "crash") == 0) {
            sBootWaiting = 1;
            WaitForSingleObject(pi.hProcess, INFINITE);
        }
        CloseHandle(pi.hProcess);
    } else {
        out("\n[boot-fail] the start failed before the first frame (%s); the message box couldn't start (%lu)\n",
            kind, (unsigned long)GetLastError());
    }
}

/* a graphics API starting (gpu_start.h's stretches) for sBootStallSecs with no first frame: the helper, the
 * game left as it is (the driver may yet come back; the box's Safe graphics ends it) */
static DWORD WINAPI bootStall(void* arg) {
    int held = 0;
    (void)arg;
    while (sBooting) {
        Sleep(1000);
        held = sBooting && sGpuStarting[0] != '\0' ? held + 1 : 0;
        if (held >= sBootStallSecs) {
            out("\n[boot-fail] %s has been starting for %d s with no first frame\n", sGpuStarting, held);
            bootSpawn("stall");
            break;
        }
    }
    return 0;
}

static void bootStallWatch(void) {
    HANDLE h = CreateThread(NULL, 64 * 1024, bootStall, NULL, 0, NULL);
    if (h != NULL) {
        CloseHandle(h);
    }
}

void portCrashInit(void) {
    const char* wd = getenv("TTYD_WATCHDOG");
    versionReady();
    checkAddressSpace();
    AddVectoredExceptionHandler(1, onIntDivide); /* game behaviour, not a report: always */
    if (getenv("TTYD_NO_CRASH_HANDLER") == NULL) {
        /* a stack overflow on the main thread leaves the filter this much stack (onException) */
        ULONG guarantee = 64 * 1024;
        SetThreadStackGuarantee(&guarantee);
        SetUnhandledExceptionFilter(onException);
        _set_invalid_parameter_handler(onInvalidParameter);
        signal(SIGABRT, onAbort);
    }
    if (wd != NULL && atoi(wd) > 0) {
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &sMainThread, 0, FALSE,
                        DUPLICATE_SAME_ACCESS);
        CreateThread(NULL, 0, watchdog, (void*)(intptr_t)atoi(wd), 0, NULL);
    }
    crashTestEarly();
}

/* $TTYD_CRASH_TEST=<frames>[:kind] (tests): a crash of that kind after that many retraces (crash_pc.c's
 * portCrashTestFrame) */
static void crashTestInvalid(void) {
    FILE* volatile none = NULL;
    fclose(none); /* (the C runtime's invalid parameter handler, then its abort()) */
}

/* (Windows asks a program to end with window messages, which SDL turns into SDL_EVENT_QUIT, or
 * ends it outright: no signals to take) */
void portCrashQuitSignalsInit(void) {}

const char* portSymbolName(const void* addr, char* buf, size_t size) {
    static int init;
    char sbuf[sizeof(SYMBOL_INFO) + 256];
    SYMBOL_INFO* sym = (SYMBOL_INFO*)sbuf;
    DWORD64 disp = 0;
    if (!init) {
        symbolsReady(GetCurrentProcess());
        init = 1;
    }
    sym->SizeOfStruct = sizeof(SYMBOL_INFO);
    sym->MaxNameLen = 255;
    if (addr != NULL && SymFromAddr(GetCurrentProcess(), (DWORD64)(uintptr_t)addr, &disp, sym)) {
        snprintf(buf, size, "%s+0x%llx", sym->Name, (unsigned long long)disp);
    } else {
        snprintf(buf, size, "%p", addr);
    }
    return buf;
}

#else
/* POSIX (Linux, Android, macOS, iOS): the same reports as the Windows half.
 * Fatal signals are handled on an alternate stack (a stack overflow still
 * reports); frames come from the unwinder (_Unwind_Backtrace, which crosses
 * the signal frame) starting at the interrupted instruction. Names: on Linux
 * and Android from the executable's own ELF symbol table, read at startup
 * (the game's functions are not in the dynamic symbol table, and statics
 * never are), else dladdr. Each frame line is
 *   "  <16 hex digits> symbol+0xoff (module+0xoff)"
 * (tools/port/map_sweep.py reads the symbol; `addr2line -e <exe> 0x<off>`
 * gives the line of an executable frame). glibc needs _GNU_SOURCE for
 * dladdr/dl_iterate_phdr/REG_RIP: CMakeLists.txt defines it for this file. */
#if defined(__GLIBC__) && !defined(__USE_GNU)
#error "crash_pc.c needs _GNU_SOURCE on glibc (set for this file in CMakeLists.txt)"
#endif
#include <signal.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <dlfcn.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#else
#include <unwind.h>
#endif
#include <fcntl.h>
#include <sys/wait.h>
#if defined(__linux__)
#include <ucontext.h>
#include <elf.h>
#include <link.h>
#endif
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#include <mach-o/loader.h>
#endif

#define MAX_FRAMES 48
/* $TTYD_WATCHDOG: the watchdog thread sends this to the main thread, which
 * prints its own stack (no portable way to read another thread's). */
#define STALL_SIGNAL SIGUSR2

static int sReportFd = -1;

/* (the handlers open sReportPath with open() only: nothing to make ready) */
static void reportPathSet(void) {}

/* (tests' invalid-parameter crash: Windows only; an abort() here) */
static void crashTestInvalid(void) {
    abort();
}
#if defined(__linux__)
/* (loadSymbols below) the executable's load address and name, for the report's image line */
static uintptr_t sExeBias;
static char sExeName[64] = "exe";
/* how this copy runs: ", AppImage" or ", Flatpak" (a mount or a sandbox it lives in) */
static const char* sPackage = "";
#endif

/* stderr without stdio: the fault may be inside it (its lock held). */
static void out(const char* fmt, ...) {
    char buf[600];
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    if (n > (int)sizeof(buf) - 1) {
        n = (int)sizeof(buf) - 1;
    }
    if (n > 0) {
        ssize_t written = write(2, buf, (size_t)n);
        if (sReportFd >= 0) {
            written = write(sReportFd, buf, (size_t)n);
        }
        (void)written;
    }
}

/* Starts the report file (signal-safe: open/write only). */
static void reportBegin(const char* what) {
    if (!sVersionLogged && sVersion[0] != '\0') {
        /* the log's header too (headless runs and early crashes have no report file) */
        ssize_t w = write(2, "\n", 1);
        sVersionLogged = 1;
        w = write(2, sVersion, strlen(sVersion));
        (void)w;
    }
    if (sReportPath[0] == '\0' || sReportFd >= 0) {
        return;
    }
    sReportFd = open(sReportPath, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (sReportFd < 0) {
        return;
    }
    {
        /* write() to the file only: stderr gets the usual lines */
        const int fd = sReportFd;
        char buf[1400];
        int n = snprintf(buf, sizeof(buf), "%sPaper Cut %s report\nversion: %s, built %s %s\ngame: %s\n%s%s%s%s%s%s%s%s%s",
                         sVersion, what, PORT_REGION_SHORT " (" PORT_GAME_ID ")",
                         __DATE__, __TIME__, sContext[0] != '\0' ? sContext : "?", sGpu[0] != '\0' ? "gpu: " : "",
                         sGpu, sGpu[0] != '\0' ? "\n" : "",
                         sGpuStarting[0] != '\0' ? "while starting the graphics API: " : "", sGpuStarting,
                         sGpuStarting[0] != '\0' ? " (the next start passes it over)\n" : "",
                         sMessage[0] != '\0' ? "message: " : "", sMessage, sMessage[0] != '\0' ? "\n" : "");
        ssize_t w = write(fd, buf, (size_t)(n > 0 && n < (int)sizeof(buf) ? n : 0));
        if (sBooting) {
            w = write(fd, kBootWhen, sizeof(kBootWhen) - 1); /* (the next start offers Safe graphics: boot_fail.h) */
        }
#if defined(__APPLE__)
        {
            /* the image's UUID and load address: offsets symbolize against that build */
            const struct mach_header_64* h = (const struct mach_header_64*)_dyld_get_image_header(0);
            const struct load_command* lc = (const struct load_command*)(h + 1);
            uint32_t i;
            for (i = 0; h != NULL && i < h->ncmds; i++) {
                if (lc->cmd == LC_UUID) {
                    const uint8_t* u = ((const struct uuid_command*)lc)->uuid;
                    n = snprintf(buf, sizeof(buf),
                                 "image: %02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X at %p\n",
                                 u[0], u[1], u[2], u[3], u[4], u[5], u[6], u[7], u[8], u[9], u[10], u[11], u[12],
                                 u[13], u[14], u[15], (const void*)h);
                    w = write(fd, buf, (size_t)(n > 0 && n < (int)sizeof(buf) ? n : 0));
                    break;
                }
                lc = (const struct load_command*)((const char*)lc + lc->cmdsize);
            }
        }
#endif
#if defined(__linux__)
        /* where the executable is loaded: a crash's addresses symbolize against that build */
        n = snprintf(buf, sizeof(buf), "image: %s at %p%s\n", sExeName, (void*)sExeBias, sPackage);
        w = write(fd, buf, (size_t)(n > 0 && n < (int)sizeof(buf) ? n : 0));
#endif
        (void)w;
    }
}

static void putReport(const char* line) {
    ssize_t w = write(sReportFd, line, strlen(line));
    (void)w;
}

static void reportEnd(void) {
    if (sReportFd >= 0) {
        logTail(putReport);
        fsync(sReportFd);
        close(sReportFd);
        sReportFd = -1;
    }
}

/* The interrupted instruction of a signal's context. */
static uintptr_t contextPC(void* ucv) {
#if defined(__linux__) && defined(__x86_64__)
#ifndef REG_RIP
#define REG_RIP 16
#endif
    return (uintptr_t)((ucontext_t*)ucv)->uc_mcontext.gregs[REG_RIP];
#elif defined(__linux__) && defined(__i386__)
#ifndef REG_EIP
#define REG_EIP 14
#endif
    return (uintptr_t)((ucontext_t*)ucv)->uc_mcontext.gregs[REG_EIP];
#elif defined(__linux__) && defined(__aarch64__)
    return (uintptr_t)((ucontext_t*)ucv)->uc_mcontext.pc;
#elif defined(__linux__) && defined(__arm__)
    return (uintptr_t)((ucontext_t*)ucv)->uc_mcontext.arm_pc;
#elif defined(__APPLE__) && defined(__x86_64__)
    return (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__rip;
#elif defined(__APPLE__) && defined(__aarch64__) && defined(__darwin_arm_thread_state64_get_pc)
    return (uintptr_t)__darwin_arm_thread_state64_get_pc(((ucontext_t*)ucv)->uc_mcontext->__ss);
#elif defined(__APPLE__) && defined(__aarch64__)
    return (uintptr_t)((ucontext_t*)ucv)->uc_mcontext->__ss.__pc;
#else
    (void)ucv;
    return 0;
#endif
}

#if defined(__linux__)
/* The executable's symbols (functions and data, statics included), sorted by
 * address, from /proc/self/exe's .symtab (.dynsym if stripped). */
typedef struct ExeSym {
    uintptr_t addr;
    uintptr_t size;
    const char* name;
} ExeSym;
static ExeSym* sSyms;
static size_t sSymCount;
static uintptr_t sExeLo, sExeHi; /* (sExeBias, sExeName: above) */
static int sSymsLoaded;

static int exeSegments(struct dl_phdr_info* info, size_t size, void* arg) {
    int i;
    (void)size;
    (void)arg;
    /* the first object reported is the executable */
    sExeBias = (uintptr_t)info->dlpi_addr;
    sExeLo = UINTPTR_MAX;
    sExeHi = 0;
    for (i = 0; i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)* ph = &info->dlpi_phdr[i];
        if (ph->p_type == PT_LOAD) {
            uintptr_t lo = sExeBias + (uintptr_t)ph->p_vaddr;
            if (lo < sExeLo) {
                sExeLo = lo;
            }
            if (lo + (uintptr_t)ph->p_memsz > sExeHi) {
                sExeHi = lo + (uintptr_t)ph->p_memsz;
            }
        }
    }
    return 1;
}

static int compareSyms(const void* a, const void* b) {
    uintptr_t x = ((const ExeSym*)a)->addr, y = ((const ExeSym*)b)->addr;
    return x < y ? -1 : x > y;
}

static int readAt(int fd, void* buf, size_t size, off_t off) {
    return pread(fd, buf, size, off) == (ssize_t)size;
}

static void loadSymbols(void) {
    char path[1024];
    ssize_t len;
    int fd;
    ElfW(Ehdr) eh;
    ElfW(Shdr)* sh = NULL;
    ElfW(Sym)* syms = NULL;
    char* strtab = NULL;
    size_t i, nsyms, strSize;
    int symIdx = -1;
    if (sSymsLoaded) {
        return;
    }
    sSymsLoaded = 1;
    dl_iterate_phdr(exeSegments, NULL);
    len = readlink("/proc/self/exe", path, sizeof(path) - 1);
    if (len <= 0) {
        return;
    }
    path[len] = '\0';
    snprintf(sExeName, sizeof(sExeName), "%s", strrchr(path, '/') != NULL ? strrchr(path, '/') + 1 : path);
    fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        return;
    }
    if (!readAt(fd, &eh, sizeof(eh), 0) || memcmp(eh.e_ident, ELFMAG, SELFMAG) != 0 ||
        eh.e_shentsize != sizeof(ElfW(Shdr)) || eh.e_shnum == 0) {
        goto done;
    }
    sh = (ElfW(Shdr)*)malloc(eh.e_shnum * sizeof(*sh));
    if (sh == NULL || !readAt(fd, sh, eh.e_shnum * sizeof(*sh), (off_t)eh.e_shoff)) {
        goto done;
    }
    for (i = 0; i < eh.e_shnum; i++) {
        if (sh[i].sh_type == SHT_SYMTAB) {
            symIdx = (int)i;
        }
    }
    for (i = 0; symIdx < 0 && i < eh.e_shnum; i++) {
        if (sh[i].sh_type == SHT_DYNSYM) {
            symIdx = (int)i;
        }
    }
    if (symIdx < 0 || sh[symIdx].sh_link >= eh.e_shnum) {
        goto done;
    }
    nsyms = (size_t)(sh[symIdx].sh_size / sizeof(ElfW(Sym)));
    strSize = (size_t)sh[sh[symIdx].sh_link].sh_size;
    syms = (ElfW(Sym)*)malloc(nsyms * sizeof(ElfW(Sym)) + 1);
    strtab = (char*)malloc(strSize + 1);
    sSyms = (ExeSym*)malloc(nsyms * sizeof(ExeSym) + 1);
    if (syms == NULL || strtab == NULL || sSyms == NULL ||
        !readAt(fd, syms, nsyms * sizeof(ElfW(Sym)), (off_t)sh[symIdx].sh_offset) ||
        !readAt(fd, strtab, strSize, (off_t)sh[sh[symIdx].sh_link].sh_offset)) {
        free(strtab);
        free(sSyms);
        strtab = NULL;
        sSyms = NULL;
        goto done;
    }
    strtab[strSize] = '\0';
    for (i = 0; i < nsyms; i++) {
        const ElfW(Sym)* s = &syms[i];
        int type = s->st_info & 0xF;
        if ((type == STT_FUNC || type == STT_OBJECT) && s->st_shndx != SHN_UNDEF && s->st_shndx < SHN_LORESERVE &&
            s->st_value != 0 && s->st_name < strSize) {
            sSyms[sSymCount].addr = sExeBias + (uintptr_t)s->st_value;
            sSyms[sSymCount].size = (uintptr_t)s->st_size;
            sSyms[sSymCount].name = strtab + s->st_name;
            sSymCount++;
        }
    }
    qsort(sSyms, sSymCount, sizeof(ExeSym), compareSyms);
    strtab = NULL; /* kept: the names point into it */
done:
    free(strtab);
    free(syms);
    free(sh);
    close(fd);
}

/* the executable's symbol at addr (NULL if outside it or past its size) */
static const ExeSym* findExeSym(uintptr_t addr) {
    size_t lo = 0, hi = sSymCount;
    const ExeSym* s;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (sSyms[mid].addr <= addr) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo == 0) {
        return NULL;
    }
    s = &sSyms[lo - 1];
    return s->size != 0 && addr >= s->addr + s->size ? NULL : s;
}
#else
static void loadSymbols(void) {}
#endif

/* "symbol+0xoff (module+0xoff)" for addr, or "module+0xoff", or "?".
 * lookup is addr - 1 for return addresses (a call may end a function). */
static void describe(uintptr_t addr, uintptr_t lookup, char* buf, size_t size) {
    Dl_info info;
#if defined(__linux__)
    if (lookup >= sExeLo && lookup < sExeHi) {
        const ExeSym* s = findExeSym(lookup);
        if (s != NULL) {
            snprintf(buf, size, "%s+0x%llx (%s+0x%llx)", s->name, (unsigned long long)(addr - s->addr), sExeName,
                     (unsigned long long)(addr - sExeBias));
        } else {
            snprintf(buf, size, "%s+0x%llx", sExeName, (unsigned long long)(addr - sExeBias));
        }
        return;
    }
#endif
    memset(&info, 0, sizeof(info));
    if (dladdr((void*)lookup, &info) && info.dli_fname != NULL) {
        const char* base = strrchr(info.dli_fname, '/') != NULL ? strrchr(info.dli_fname, '/') + 1 : info.dli_fname;
        if (info.dli_sname != NULL && info.dli_saddr != NULL) {
            snprintf(buf, size, "%s+0x%llx (%s+0x%llx)", info.dli_sname,
                     (unsigned long long)(addr - (uintptr_t)info.dli_saddr), base,
                     (unsigned long long)(addr - (uintptr_t)info.dli_fbase));
        } else {
            snprintf(buf, size, "%s+0x%llx", base, (unsigned long long)(addr - (uintptr_t)info.dli_fbase));
        }
        return;
    }
    snprintf(buf, size, "?");
}

#ifdef __EMSCRIPTEN__
/* WebAssembly has no unwinder: the runtime's call stack, with function names. */
static void printStack(uintptr_t pc, int fromAbort) {
    static char buf[16384];
    (void)pc;
    (void)fromAbort;
    emscripten_get_callstack(EM_LOG_C_STACK, buf, sizeof(buf));
    out("%s\n", buf);
}
#else
typedef struct Trace {
    uintptr_t* ip;
    int n;
    int max;
} Trace;

static _Unwind_Reason_Code traceStep(struct _Unwind_Context* ctx, void* arg) {
    Trace* t = (Trace*)arg;
    uintptr_t ip = (uintptr_t)_Unwind_GetIP(ctx);
    if (ip == 0 || t->n >= t->max) {
        return _URC_END_OF_STACK;
    }
    t->ip[t->n++] = ip;
    return _URC_NO_REASON;
}

/* The current thread's stack from the interrupted instruction pc (the
 * handler's own frames and the signal trampoline left out). fromAbort: start
 * at abort()'s caller, as the frames below it are the C library's. */
static void printStack(uintptr_t pc, int fromAbort) {
    uintptr_t ips[MAX_FRAMES * 2];
    Trace t;
    char buf[480];
    int i, start = -1, printed;
    t.ip = ips;
    t.n = 0;
    t.max = MAX_FRAMES * 2;
    _Unwind_Backtrace(traceStep, &t);
    for (i = 0; i < t.n; i++) {
        if (ips[i] == pc) {
            start = i;
            break;
        }
    }
    if (fromAbort) {
        for (i = start < 0 ? 0 : start; i < t.n; i++) {
            Dl_info info;
            memset(&info, 0, sizeof(info));
            if (dladdr((void*)(ips[i] - 1), &info) && info.dli_sname != NULL && strcmp(info.dli_sname, "abort") == 0) {
                start = i + 1;
                break;
            }
        }
    }
    if (start < 0) {
        /* the unwinder did not reach the interrupted frame: that frame, then
         * everything it saw */
        if (pc != 0) {
            describe(pc, pc, buf, sizeof(buf));
            out("  %016llx %s\n", (unsigned long long)pc, buf);
        }
        start = 0;
    }
    for (i = start, printed = 0; i < t.n && printed < MAX_FRAMES; i++, printed++) {
        describe(ips[i], ips[i] == pc ? ips[i] : ips[i] - 1, buf, sizeof(buf));
        out("  %016llx %s\n", (unsigned long long)ips[i], buf);
    }
}
#endif /* __EMSCRIPTEN__ */

static const char* signalName(int sig) {
    switch (sig) {
    case SIGSEGV:
        return "SIGSEGV";
    case SIGBUS:
        return "SIGBUS";
    case SIGILL:
        return "SIGILL";
    case SIGFPE:
        return "SIGFPE";
    case SIGABRT:
        return "SIGABRT";
    case SIGTRAP:
        return "SIGTRAP";
    default:
        return "?";
    }
}

static volatile sig_atomic_t sInHandler;

/* SIGFPE from an integer division by zero (x86-64): the PowerPC result, as the
 * GameCube computes it (divzero_pc.c), and carry on. */
static int emulateDivide(siginfo_t* si, void* ucv) {
#if defined(__x86_64__) && (defined(__linux__) || defined(__APPLE__))
    if (si->si_code == FPE_INTDIV || si->si_code == FPE_INTOVF) {
#if defined(__linux__)
        greg_t* g = ((ucontext_t*)ucv)->uc_mcontext.gregs;
        return portEmulateIntDivide((unsigned long long*)&g[REG_RAX], (unsigned long long*)&g[REG_RDX],
                                    (unsigned long long*)&g[REG_RIP], si->si_code == FPE_INTOVF);
#else
        __typeof__(((ucontext_t*)ucv)->uc_mcontext->__ss)* ss = &((ucontext_t*)ucv)->uc_mcontext->__ss;
        return portEmulateIntDivide((unsigned long long*)&ss->__rax, (unsigned long long*)&ss->__rdx,
                                    (unsigned long long*)&ss->__rip, si->si_code == FPE_INTOVF);
#endif
    }
#else
    (void)si;
    (void)ucv;
#endif
    return 0;
}

#if defined(__linux__) && !defined(__ANDROID__)
/* $APPDIR at start: an AppImage's mount (its runtime sets it), "" otherwise */
static char sAppDir[512];

static uintptr_t parseHex(const char** p) {
    uintptr_t v = 0;
    for (;;) {
        const char c = **p;
        const int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
        if (d < 0) {
            return v;
        }
        v = v * 16 + (uintptr_t)d;
        (*p)++;
    }
}

/* whether addr is in a mapping of a file under $APPDIR (/proc/self/maps; signal-safe: open and
 * read only): the AppImage's own libraries and files, as well as the executable */
static int mappedFromAppDir(uintptr_t addr) {
    char buf[4096 + 1];
    size_t have = 0, len = strlen(sAppDir);
    int found = 0;
    const int fd = open("/proc/self/maps", O_RDONLY | O_CLOEXEC);
    if (fd < 0 || len == 0) {
        if (fd >= 0) {
            close(fd);
        }
        return 0;
    }
    for (;;) {
        char* line = buf;
        char* nl;
        const ssize_t n = read(fd, buf + have, sizeof(buf) - 1 - have);
        if (n <= 0) {
            break;
        }
        have += (size_t)n;
        buf[have] = '\0';
        while ((nl = (char*)memchr(line, '\n', have - (size_t)(line - buf))) != NULL) {
            /* "lo-hi perms offset dev inode   path" */
            const char* p = line;
            uintptr_t lo, hi;
            *nl = '\0';
            lo = parseHex(&p);
            if (*p == '-') {
                p++;
                hi = parseHex(&p);
                if (addr >= lo && addr < hi) {
                    const char* path = strchr(p, '/');
                    found = path != NULL && strncmp(path, sAppDir, len) == 0 && (path[len] == '/' || path[len] == '\0');
                    close(fd);
                    return found;
                }
            }
            line = nl + 1;
        }
        have -= (size_t)(line - buf);
        memmove(buf, line, have);
        if (have == sizeof(buf) - 1) {
            have = 0; /* (a line longer than the buffer: not a mapping's) */
        }
    }
    close(fd);
    return found;
}
#endif

/* A SIGBUS at addr from this program's own file not being readable: its code (the fault's address
 * is the instruction's), the executable's code or data, or on Linux anything mapped from the
 * AppImage it runs from. */
static int ownFileFault(uintptr_t addr, uintptr_t pc) {
    if (pc != 0 && addr == pc) {
        return 1;
    }
#if defined(__linux__)
    if (addr >= sExeLo && addr < sExeHi) {
        return 1;
    }
#endif
#if defined(__linux__) && !defined(__ANDROID__)
    if (sAppDir[0] != '\0' && mappedFromAppDir(addr)) {
        return 1;
    }
#endif
    return 0;
}

/* The quit signals (portCrashQuitSignalsInit): SIGTERM, SIGINT and SIGHUP mark the program as
 * ending at once (an AppImage's mount may already be going: Steam, a logout and Ctrl+C signal the
 * whole group, the AppImage's runtime too), then go on as SDL's own handler does (SDL_EVENT_QUIT
 * at its next look at the events: the normal quit, quick resume's save and all). SIGHUP, which SDL
 * doesn't take, is passed on as a SIGTERM. Should the quit not finish (stuck), the program ends
 * 10 s later all the same. */
static struct sigaction sPrevTerm, sPrevInt, sPrevHup;
static struct sigaction sQuitAction;

static void callPrevious(const struct sigaction* prev, int sig, siginfo_t* si, void* uc) {
    if ((prev->sa_flags & SA_SIGINFO) != 0 && prev->sa_sigaction != NULL) {
        prev->sa_sigaction(sig, si, uc);
    } else if (prev->sa_handler != SIG_DFL && prev->sa_handler != SIG_IGN && prev->sa_handler != NULL) {
        prev->sa_handler(sig);
    } else if (prev->sa_handler == SIG_DFL) {
        /* nobody else to ask (SDL not taking signals): ended as before, the quit marked */
        signal(sig, SIG_DFL);
        raise(sig);
    }
}

static void onQuitTimeout(int sig) {
    (void)sig;
    _exit(0);
}

static int sTermTaken, sIntTaken;

static void onQuitSignal(int sig, siginfo_t* si, void* uc) {
    const int saved = errno;
    sQuitting = 1;
    signal(SIGALRM, onQuitTimeout);
    alarm(10);
    /* SIGHUP: as a SIGTERM (SDL's handler only quits for SIGTERM and SIGINT) */
    callPrevious(sig == SIGINT ? &sPrevInt : &sPrevTerm, sig == SIGINT ? SIGINT : SIGTERM, si, uc);
    /* SDL's handler puts itself back with signal() (taking over again): this one first */
    if (sTermTaken) {
        sigaction(SIGTERM, &sQuitAction, NULL);
    }
    if (sIntTaken) {
        sigaction(SIGINT, &sQuitAction, NULL);
    }
    errno = saved;
}

void portCrashQuitSignalsInit(void) {
#if !defined(__EMSCRIPTEN__)
    static const int kQuit[] = {SIGTERM, SIGINT, SIGHUP};
    struct sigaction* prev[] = {&sPrevTerm, &sPrevInt, &sPrevHup};
    int* taken[] = {&sTermTaken, &sIntTaken, NULL};
    size_t i;
    memset(&sQuitAction, 0, sizeof(sQuitAction));
    sQuitAction.sa_sigaction = onQuitSignal;
    sQuitAction.sa_flags = SA_SIGINFO | SA_RESTART;
    sigemptyset(&sQuitAction.sa_mask);
    sigaddset(&sQuitAction.sa_mask, SIGTERM);
    sigaddset(&sQuitAction.sa_mask, SIGINT);
    sigaddset(&sQuitAction.sa_mask, SIGHUP);
    for (i = 0; i < sizeof(kQuit) / sizeof(kQuit[0]); i++) {
        if (sigaction(kQuit[i], NULL, prev[i]) != 0) {
            continue;
        }
        if ((prev[i]->sa_flags & SA_SIGINFO) == 0 && prev[i]->sa_handler == SIG_IGN) {
            continue; /* ignored by whoever started it (nohup): left so */
        }
        if (sigaction(kQuit[i], &sQuitAction, NULL) == 0 && taken[i] != NULL) {
            *taken[i] = 1;
        }
    }
#endif
}

/* The crash's report: its header, the signal and the stack from pc (signal-safe: open and write) */
static void writeCrash(int sig, siginfo_t* si, uintptr_t pc) {
    reportBegin("crash");
    if (sig == SIGABRT) {
        /* abort() (also std::terminate in Aurora or Dawn): as on Windows,
         * the game's trace first */
        fflush(stdout);
        out("\n*** crash: abort()\n");
    } else {
        out("\n*** crash: signal %d (%s) at %p", sig, signalName(sig), (void*)pc);
        if (sig == SIGSEGV || sig == SIGBUS) {
            out(" (address 0x%llx)", (unsigned long long)(uintptr_t)si->si_addr);
        }
        out("\n");
    }
    printStack(pc, sig == SIGABRT);
    reportEnd();
    bootSpawn("crash"); /* (before the first frame: the message box, boot_fail.h) */
}

static void onSignal(int sig, siginfo_t* si, void* uc) {
    uintptr_t pc = contextPC(uc);
    if (sig == SIGFPE && emulateDivide(si, uc)) {
        return;
    }
    if (sInHandler) {
        /* a fault while reporting one: just die */
        signal(sig, SIG_DFL);
        return;
    }
    sInHandler = 1;
    if (sig == SIGBUS && ownFileFault((uintptr_t)si->si_addr, pc)) {
        /* this program's own file couldn't be read in (its code or data): moved, replaced or deleted
         * while running, or the mount it runs from gone, as an AppImage's is when Steam, a logout or
         * Ctrl+C ends its whole group at once (#27). Not the game's fault: no report (the next start
         * would offer one for a normal quit), the place on stderr only; the unwinder would fault on
         * the same file. */
        char buf[480];
        describe(pc, pc, buf, sizeof(buf));
        out("\n*** signal %d (SIGBUS) at %p (address 0x%llx)\n  %016llx %s\n  (this program's own file could "
            "not be read: it was moved, replaced or deleted while running, or the drive or mount it runs from "
            "went away%s)\n",
            sig, (void*)pc, (unsigned long long)(uintptr_t)si->si_addr, (unsigned long long)pc, buf,
            sQuitting ? "; the program was ending" : "");
        if (sQuitting) {
            _exit(0);
        }
        signal(sig, SIG_DFL);
        raise(sig);
        return;
    }
    if (sQuitting) {
        /* ending on purpose (portCrashQuitStarted: the window closed, Quit, Steam's Exit game, a
         * logout): a fault in the shutdown is part of ending, not a crash; no report */
        out("\n*** signal %d (%s) at %p while ending: no crash report\n", sig, signalName(sig), (void*)pc);
        _exit(0);
    }
    writeCrash(sig, si, pc);
    /* the default action when the handler returns: core dump / exit status */
    signal(sig, SIG_DFL);
    raise(sig);
}

/* Android's own handler (android_pc.c, which hands over to debuggerd for the tombstone): the same
 * report first. Once, and not while ending on purpose. */
void portCrashWriteReport(int sig, void* si, void* uc) {
    if (sInHandler || sQuitting) {
        return;
    }
    sInHandler = 1;
    writeCrash(sig, (siginfo_t*)si, contextPC(uc));
}

/* $TTYD_WATCHDOG=<seconds>: if no frame completes for that long (paused time
 * does not count), the main thread prints its stack (where the game is
 * stuck) and the process exits with status 4. */
static volatile int sFrames;
static volatile int sStallSecs;
static pthread_t sMainThread;

void portWatchdogFrame(void) {
    __atomic_fetch_add(&sFrames, 1, __ATOMIC_RELAXED);
}

static void onStall(int sig, siginfo_t* si, void* uc) {
    (void)sig;
    (void)si;
    fflush(stdout);
    reportBegin("stall");
    out("\n*** stall: no frame for %d s; main thread:\n", (int)sStallSecs);
    printStack(contextPC(uc), 0);
    reportEnd();
    portTestFlush(); /* (the main thread: the fingerprint file up to the stall) */
    _Exit(4);
}

static void sleepSeconds(int secs) {
    struct timespec ts;
    ts.tv_sec = secs;
    ts.tv_nsec = 0;
    while (nanosleep(&ts, &ts) != 0) {
    }
}

static void* watchdog(void* arg) {
    int secs = (int)(intptr_t)arg, idle = 0, last = -1;
    portCrashThreadInit(); /* (its own alternate stack: crash_thread_pc.c) */
    for (;;) {
        int frames;
        sleepSeconds(1);
        frames = __atomic_load_n(&sFrames, __ATOMIC_RELAXED);
        if (frames != last || portIsPaused() || sBootWaiting) {
            last = frames;
            idle = 0;
        } else if (++idle >= secs) {
            sStallSecs = secs;
            pthread_kill(sMainThread, STALL_SIGNAL);
            /* the main thread exits from its handler; if it cannot run it
             * (the signal blocked, or stuck in the kernel), exit anyway */
            sleepSeconds(10);
            out("\n*** stall: no frame for %d s; the main thread did not report its stack\n", secs);
            _Exit(4);
        }
    }
    return NULL;
}

#if defined(__linux__) && !defined(__ANDROID__)
/* An AppImage: its mount can go before this program does (Steam's Exit game, a logout and Ctrl+C
 * end the AppImage's runtime, which serves the mount, with the game: #27), and code not read in by
 * then can't be (SIGBUS). So every page of the executable, and of any library from the mount, is
 * read in once at start, on a thread of its own: quitting then runs from memory. */
static volatile unsigned sTouched;

static int touchSegments(struct dl_phdr_info* info, size_t size, void* arg) {
    int* first = (int*)arg;
    const int own = *first || (info->dlpi_name != NULL && sAppDir[0] != '\0' &&
                               strncmp(info->dlpi_name, sAppDir, strlen(sAppDir)) == 0);
    const uintptr_t page = (uintptr_t)sysconf(_SC_PAGESIZE);
    int i;
    (void)size;
    *first = 0; /* (the first object reported is the executable) */
    for (i = 0; own && i < info->dlpi_phnum; i++) {
        const ElfW(Phdr)* ph = &info->dlpi_phdr[i];
        if (ph->p_type == PT_LOAD && (ph->p_flags & PF_R) != 0 && ph->p_filesz != 0) {
            const uintptr_t lo = (uintptr_t)info->dlpi_addr + (uintptr_t)ph->p_vaddr;
            uintptr_t at;
            unsigned sum = 0;
            for (at = lo & ~(page - 1); at < lo + (uintptr_t)ph->p_filesz; at += page) {
                sum += *(const volatile unsigned char*)at;
            }
            sTouched += sum;
        }
    }
    return 0;
}

static void* readOwnFileIn(void* arg) {
    int first = 1;
    (void)arg;
    dl_iterate_phdr(touchSegments, &first);
    return NULL;
}
#endif

/* The helper (port/include/port/boot_fail.h): this program again, "--boot-fail <kind> <pid>", started from the
 * signal handler with fork and execv only (both async-signal-safe), the child's signal mask cleared first (the
 * handler's signal is blocked in it). An AppImage's helper is started from the AppImage itself (a mount of its
 * own, kept when this one's goes with this process); in a Flatpak this process waits for it (the sandbox ends
 * with this process). */
static char sBootExe[1024];
static char sBootPid[24];
static int sBootWait;
static volatile int sBootSpawned;

static int bootPrepare(void) {
#if defined(__linux__) && !defined(__ANDROID__)
    const char* appimage = getenv("APPIMAGE");
    if (appimage != NULL && appimage[0] != '\0') {
        snprintf(sBootExe, sizeof(sBootExe), "%s", appimage);
    } else {
        const ssize_t n = readlink("/proc/self/exe", sBootExe, sizeof(sBootExe) - 1);
        if (n <= 0) {
            return 0;
        }
        sBootExe[n] = '\0';
    }
    sBootWait = access("/.flatpak-info", F_OK) == 0;
#elif defined(__APPLE__)
    uint32_t size = sizeof(sBootExe);
    if (_NSGetExecutablePath(sBootExe, &size) != 0) {
        return 0;
    }
#else
    return 0;
#endif
    snprintf(sBootPid, sizeof(sBootPid), "%ld", (long)getpid());
    return 1;
}

static void bootSpawn(const char* kind) {
    pid_t pid;
    if (!sBooting || !sBootHelper || __atomic_exchange_n(&sBootSpawned, 1, __ATOMIC_SEQ_CST) != 0) {
        return;
    }
    pid = fork();
    if (pid == 0) {
        char* args[5];
        sigset_t none;
        args[0] = sBootExe;
        args[1] = (char*)"--boot-fail";
        args[2] = (char*)kind;
        args[3] = sBootPid;
        args[4] = NULL;
        sigemptyset(&none);
        sigprocmask(SIG_SETMASK, &none, NULL);
        execv(sBootExe, args);
        _exit(127);
    }
    if (pid < 0) {
        out("\n[boot-fail] the start failed before the first frame (%s); the message box couldn't start\n", kind);
        return;
    }
    out("\n[boot-fail] the start failed before the first frame (%s): the message box, process %ld\n", kind,
        (long)pid);
    if ((sBootWait || sBootWaitTest) && strcmp(kind, "crash") == 0) {
        int status;
        sBootWaiting = 1;
        while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
        }
    }
}

/* a graphics API starting (gpu_start.h's stretches) for sBootStallSecs with no first frame: the helper, the
 * game left as it is (the driver may yet come back; the box's Safe graphics ends it) */
static void* bootStall(void* arg) {
    int held = 0;
    (void)arg;
    while (sBooting) {
        sleepSeconds(1);
        held = sBooting && sGpuStarting[0] != '\0' ? held + 1 : 0;
        if (held >= sBootStallSecs) {
            out("\n[boot-fail] %s has been starting for %d s with no first frame\n", sGpuStarting, held);
            bootSpawn("stall");
            break;
        }
    }
    return NULL;
}

static void bootStallWatch(void) {
    pthread_t thread;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&thread, &attr, bootStall, NULL);
    pthread_attr_destroy(&attr);
}

void portCrashInit(void) {
    const char* wd = getenv("TTYD_WATCHDOG");
    struct sigaction sa;
    versionReady();
    checkAddressSpace();
    /* a write to a closed socket or pipe (online, the relay, LAN pages, Discord, a
     * child's stdin) reports EPIPE to its caller instead of ending the game */
    signal(SIGPIPE, SIG_IGN);
#if defined(__linux__)
    sPackage = getenv("APPIMAGE") != NULL ? ", AppImage" : access("/.flatpak-info", F_OK) == 0 ? ", Flatpak" : "";
#endif
#if defined(__linux__) && !defined(__ANDROID__)
    if (getenv("APPIMAGE") != NULL) {
        const char* dir = getenv("APPDIR");
        pthread_t thread;
        pthread_attr_t attr;
        snprintf(sAppDir, sizeof(sAppDir), "%s", dir != NULL ? dir : "");
        pthread_attr_init(&attr);
        pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
        if (getenv("TTYD_NO_READ_IN") == NULL) {
            pthread_create(&thread, &attr, readOwnFileIn, NULL);
        }
        pthread_attr_destroy(&attr);
    }
#endif
    if (getenv("TTYD_NO_CRASH_HANDLER") == NULL) {
        /* SIGTRAP: __builtin_trap and Apple's libc checks (brk on arm64) */
        static const int kSignals[] = {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT, SIGTRAP};
        stack_t ss;
        size_t i;
        /* names, the unwinder and dladdr ready before anything can crash */
        loadSymbols();
#ifndef __EMSCRIPTEN__
        {
            uintptr_t ip[4];
            Trace t;
            Dl_info info;
            t.ip = ip;
            t.n = 0;
            t.max = 4;
            _Unwind_Backtrace(traceStep, &t);
            dladdr((void*)&portCrashInit, &info);
        }
#endif
        /* an alternate stack, so a stack overflow is reported too */
        memset(&ss, 0, sizeof(ss));
        ss.ss_size = 256 * 1024;
        ss.ss_sp = malloc(ss.ss_size);
        if (ss.ss_sp != NULL) {
            sigaltstack(&ss, NULL);
        }
        memset(&sa, 0, sizeof(sa));
        sa.sa_sigaction = onSignal;
        sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
        sigemptyset(&sa.sa_mask);
        for (i = 0; i < sizeof(kSignals) / sizeof(kSignals[0]); i++) {
            sigaction(kSignals[i], &sa, NULL);
        }
    } else {
        /* no crash reports, but division by zero is game behaviour (divzero_pc.c) */
        memset(&sa, 0, sizeof(sa));
        sa.sa_sigaction = onSignal;
        sa.sa_flags = SA_SIGINFO;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGFPE, &sa, NULL);
    }
    if (wd != NULL && atoi(wd) > 0) {
        pthread_t thread;
        pthread_attr_t attr;
        loadSymbols();
        sMainThread = pthread_self();
        memset(&sa, 0, sizeof(sa));
        sa.sa_sigaction = onStall;
        sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
        sigemptyset(&sa.sa_mask);
        sigaction(STALL_SIGNAL, &sa, NULL);
        pthread_attr_init(&attr);
        pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
        if (pthread_create(&thread, &attr, watchdog, (void*)(intptr_t)atoi(wd)) != 0) {
            fprintf(stderr, "TTYD_WATCHDOG: cannot start the watchdog thread\n");
        }
        pthread_attr_destroy(&attr);
    }
    crashTestEarly();
}

const char* portSymbolName(const void* addr, char* buf, size_t size) {
    loadSymbols();
#if defined(__linux__)
    if ((uintptr_t)addr >= sExeLo && (uintptr_t)addr < sExeHi) {
        const ExeSym* s = findExeSym((uintptr_t)addr);
        if (s != NULL) {
            snprintf(buf, size, "%s+0x%llx", s->name, (unsigned long long)((uintptr_t)addr - s->addr));
            return buf;
        }
    }
#endif
    {
        Dl_info info;
        memset(&info, 0, sizeof(info));
        if (addr != NULL && dladdr(addr, &info) && info.dli_sname != NULL && info.dli_saddr != NULL) {
            snprintf(buf, size, "%s+0x%llx", info.dli_sname,
                     (unsigned long long)((uintptr_t)addr - (uintptr_t)info.dli_saddr));
            return buf;
        }
    }
    snprintf(buf, size, "%p", addr);
    return buf;
}
#endif

/* $TTYD_CRASH_TEST=<frames>[:segv|abort|invalid|stack] (tests, docs/TECHNICAL.md): the game crashes on purpose
 * after that many retraces (vi_aurora.c), so a scenario can check the report and the next start's
 * recovery screen. segv (the default) writes to address 8; invalid is a C runtime function given a
 * bad argument (Windows' invalid-parameter handler, then its abort; elsewhere an abort); stack
 * recurses until the stack runs out. Never set in a player's run. */
static int crashTestDeeper(volatile int depth) {
    volatile char block[4096];
    block[0] = (char)depth;
    return crashTestDeeper(depth + 1) + block[0]; /* (no tail call: the block stays) */
}

void portCrashTestFrame(void) {
    static int sAt = -1, sFrame;
    static char sKind[16];
    if (sAt < 0) {
        const char* v = getenv("TTYD_CRASH_TEST");
        const char* colon = v != NULL ? strchr(v, ':') : NULL;
        sAt = v != NULL ? atoi(v) : 0;
        snprintf(sKind, sizeof(sKind), "%s", colon != NULL ? colon + 1 : "segv");
    }
    if (sAt <= 0 || ++sFrame < sAt) {
        return;
    }
    printf("[crash test] %s after %d frames\n", sKind, sAt);
    fflush(stdout);
    sAt = 0;
    if (strcmp(sKind, "abort") == 0) {
        abort();
    } else if (strcmp(sKind, "invalid") == 0) {
        crashTestInvalid();
    } else if (strcmp(sKind, "stack") == 0) {
        printf("%d\n", crashTestDeeper(0));
    } else {
        *(volatile int*)(uintptr_t)8 = 1;
    }
}
