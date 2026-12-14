#include "engine/debug/_sdl/profilersdl.h"

#if !defined(_WIN32)

void ProfilerStart() {}

#else

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL3/SDL.h>
#include "engine/debug/_sdl/debugstats.h"

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

// A sampling profiler for the main thread (docs/development/port/debug-ui.md).
// A second thread suspends it at a fixed rate, unwinds its stack from the
// suspended context with the images' unwind tables and stores the return
// addresses. When the sampling time is over it writes the symbols, then one
// line per sample, leaf first, for tools/port/profile_report.py to fold into
// self and inclusive time. dbghelp names the system DLLs' functions; it cannot
// read the PDB lld writes, so the executable's addresses are written as
// offsets ("@exe+1a2b") that the report names with llvm-symbolizer. Each
// sample starts with the game frame it was taken in ("F1234",
// DebugStatsFrame), so the report can keep only the frames the perf log
// calls hitches.

static const int PROFILE_MAX_FRAMES = 48;
static const size_t PROFILE_MAX_WORDS = 16u * 1024u * 1024u;

struct SProfiler {
    HANDLE hThread;
    char szPath[MAX_PATH];
    double fDelay;
    double fSeconds;
    int lHz;
    // Samples: a stack depth, the game frame, then that many addresses.
    unsigned long long *pWords;
    size_t lWords;
    unsigned lSamples;
};

static SProfiler s_Profiler;

static int CompareWords(const void *pA, const void *pB)
{
    const unsigned long long lA = *static_cast<const unsigned long long *>(pA);
    const unsigned long long lB = *static_cast<const unsigned long long *>(pB);
    if (lA != lB)
        return lA < lB ? -1 : 1;
    return 0;
}

static void TakeSample(HANDLE hThread)
{
    if (s_Profiler.lWords + PROFILE_MAX_FRAMES + 2 > PROFILE_MAX_WORDS)
        return;
    if (SuspendThread(hThread) == static_cast<DWORD>(-1))
        return;
    CONTEXT Context;
    memset(&Context, 0, sizeof(Context));
    Context.ContextFlags = CONTEXT_FULL;
    if (!GetThreadContext(hThread, &Context)) {
        ResumeThread(hThread);
        return;
    }
    unsigned long long *pOut = s_Profiler.pWords + s_Profiler.lWords;
    int lFrames = 0;
    for (; lFrames < PROFILE_MAX_FRAMES && Context.Rip; lFrames++) {
        pOut[2 + lFrames] = Context.Rip;
        DWORD64 lImageBase = 0;
        PRUNTIME_FUNCTION pFunction = RtlLookupFunctionEntry(Context.Rip, &lImageBase, 0);
        if (!pFunction) {
            // A leaf function: the return address is at the top of the stack.
            Context.Rip = *reinterpret_cast<DWORD64 *>(Context.Rsp);
            Context.Rsp += 8;
            continue;
        }
        void *pHandlerData = 0;
        DWORD64 lEstablisher = 0;
        RtlVirtualUnwind(UNW_FLAG_NHANDLER, lImageBase, Context.Rip, pFunction, &Context, &pHandlerData, &lEstablisher, 0);
    }
    ResumeThread(hThread);
    pOut[0] = static_cast<unsigned long long>(lFrames);
    pOut[1] = DebugStatsFrame();
    s_Profiler.lWords += 2 + lFrames;
    s_Profiler.lSamples++;
}

struct SProfileSymbol {
    unsigned long long lKey;
    char szName[256];
};

static void ResolveAddress(HANDLE hProcess, unsigned long long lAddress, SProfileSymbol *pOut)
{
    union {
        SYMBOL_INFO Info;
        char aBuffer[sizeof(SYMBOL_INFO) + 256];
    } Symbol;
    memset(&Symbol, 0, sizeof(Symbol));
    Symbol.Info.SizeOfStruct = sizeof(SYMBOL_INFO);
    Symbol.Info.MaxNameLen = 255;
    DWORD64 lDisplacement = 0;
    // dbghelp cannot read the PDB lld writes for the executable: name its
    // addresses by offset, for llvm-symbolizer to read afterwards.
    const unsigned long long lExe = reinterpret_cast<unsigned long long>(GetModuleHandleA(0));
    MEMORY_BASIC_INFORMATION Region;
    if (VirtualQuery(reinterpret_cast<void *>(lAddress), &Region, sizeof(Region)) &&
        reinterpret_cast<unsigned long long>(Region.AllocationBase) == lExe) {
        pOut->lKey = lAddress;
        _snprintf(pOut->szName, sizeof(pOut->szName), "@exe+%llx", lAddress - lExe);
        return;
    }
    if (SymFromAddr(hProcess, lAddress, &lDisplacement, &Symbol.Info)) {
        pOut->lKey = Symbol.Info.Address;
        _snprintf(pOut->szName, sizeof(pOut->szName), "%s", Symbol.Info.Name);
        pOut->szName[sizeof(pOut->szName) - 1] = 0;
        return;
    }
    // No symbol: one entry per module.
    HMODULE hModule = 0;
    char szModule[MAX_PATH] = "?";
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCSTR>(lAddress), &hModule)) {
        char szPath[MAX_PATH];
        DWORD lLength = GetModuleFileNameA(hModule, szPath, sizeof(szPath));
        const char *pszName = szPath;
        for (DWORD i = 0; i < lLength; i++)
            if (szPath[i] == '\\' || szPath[i] == '/')
                pszName = szPath + i + 1;
        if (lLength)
            _snprintf(szModule, sizeof(szModule), "%s", pszName);
    }
    pOut->lKey = reinterpret_cast<unsigned long long>(hModule) | 1u;
    _snprintf(pOut->szName, sizeof(pOut->szName), "[%s]", szModule);
    pOut->szName[sizeof(pOut->szName) - 1] = 0;
}

static size_t FindWord(const unsigned long long *pSorted, size_t lCount, unsigned long long lWord)
{
    size_t lLow = 0, lHigh = lCount;
    while (lLow < lHigh) {
        size_t lMid = (lLow + lHigh) / 2;
        if (pSorted[lMid] < lWord)
            lLow = lMid + 1;
        else
            lHigh = lMid;
    }
    return lLow;
}

static void WriteReport()
{
    FILE *pFile = fopen(s_Profiler.szPath, "w");
    if (!pFile)
        return;
    // Every distinct address, sorted.
    unsigned long long *pAddresses = static_cast<unsigned long long *>(malloc((s_Profiler.lWords + 1) * sizeof(unsigned long long)));
    if (!pAddresses) {
        fclose(pFile);
        return;
    }
    size_t lAddresses = 0;
    for (size_t i = 0; i < s_Profiler.lWords;) {
        const size_t lFrames = static_cast<size_t>(s_Profiler.pWords[i]);
        for (size_t f = 0; f < lFrames; f++)
            pAddresses[lAddresses++] = s_Profiler.pWords[i + 2 + f];
        i += 2 + lFrames;
    }
    qsort(pAddresses, lAddresses, sizeof(unsigned long long), CompareWords);
    size_t lUnique = 0;
    for (size_t i = 0; i < lAddresses; i++)
        if (!lUnique || pAddresses[lUnique - 1] != pAddresses[i])
            pAddresses[lUnique++] = pAddresses[i];
    SProfileSymbol *pSymbols = static_cast<SProfileSymbol *>(malloc((lUnique + 1) * sizeof(SProfileSymbol)));
    unsigned long long *pKeys = static_cast<unsigned long long *>(malloc((lUnique + 1) * sizeof(unsigned long long)));
    if (!pSymbols || !pKeys) {
        fclose(pFile);
        free(pKeys);
        free(pSymbols);
        free(pAddresses);
        return;
    }
    // Name them; symbols are identified by their start address.
    HANDLE hProcess = GetCurrentProcess();
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
    SymInitialize(hProcess, 0, TRUE);
    for (size_t i = 0; i < lUnique; i++) {
        ResolveAddress(hProcess, pAddresses[i], &pSymbols[i]);
        pKeys[i] = pSymbols[i].lKey;
    }
    SymCleanup(hProcess);
    fprintf(pFile, "# samples %u hz %d\n", s_Profiler.lSamples, s_Profiler.lHz);
    for (size_t i = 0; i < lUnique; i++)
        fprintf(pFile, "S %llx %s\n", pKeys[i], pSymbols[i].szName);
    for (size_t i = 0; i < s_Profiler.lWords;) {
        const size_t lFrames = static_cast<size_t>(s_Profiler.pWords[i]);
        fprintf(pFile, "F%llu", s_Profiler.pWords[i + 1]);
        for (size_t f = 0; f < lFrames; f++) {
            const size_t lIndex = FindWord(pAddresses, lUnique, s_Profiler.pWords[i + 2 + f]);
            fprintf(pFile, " %llx", pKeys[lIndex]);
        }
        fputc('\n', pFile);
        i += 2 + lFrames;
    }
    fclose(pFile);
    free(pKeys);
    free(pSymbols);
    free(pAddresses);
}

static DWORD WINAPI ProfilerThread(void *pParameter)
{
    HANDLE hTarget = static_cast<HANDLE>(pParameter);
    HANDLE hTimer = CreateWaitableTimerExW(0, 0, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    Sleep(static_cast<DWORD>(s_Profiler.fDelay * 1000.0));
    LARGE_INTEGER Frequency, Start, Now;
    QueryPerformanceFrequency(&Frequency);
    QueryPerformanceCounter(&Start);
    const long long lPeriod100ns = 10000000ll / s_Profiler.lHz;
    for (;;) {
        QueryPerformanceCounter(&Now);
        if (static_cast<double>(Now.QuadPart - Start.QuadPart) / static_cast<double>(Frequency.QuadPart) >= s_Profiler.fSeconds)
            break;
        DWORD lExit = 0;
        if (!GetExitCodeThread(hTarget, &lExit) || lExit != STILL_ACTIVE)
            break;
        TakeSample(hTarget);
        if (hTimer) {
            LARGE_INTEGER Due;
            Due.QuadPart = -lPeriod100ns;
            SetWaitableTimer(hTimer, &Due, 0, 0, 0, FALSE);
            WaitForSingleObject(hTimer, INFINITE);
        } else {
            Sleep(1);
        }
    }
    SDL_Log("profiler: %u samples taken, naming them", s_Profiler.lSamples);
    WriteReport();
    SDL_Log("profiler: %u samples written to %s", s_Profiler.lSamples, s_Profiler.szPath);
    return 0;
}

void ProfilerStart()
{
    const char *pszPath = SDL_getenv("OPENBLOOD_PROFILE");
    if (!pszPath || !pszPath[0] || s_Profiler.hThread)
        return;
    _snprintf(s_Profiler.szPath, sizeof(s_Profiler.szPath), "%s", pszPath);
    const char *pszDelay = SDL_getenv("OPENBLOOD_PROFILE_DELAY");
    const char *pszSeconds = SDL_getenv("OPENBLOOD_PROFILE_SECONDS");
    const char *pszHz = SDL_getenv("OPENBLOOD_PROFILE_HZ");
    s_Profiler.fDelay = pszDelay ? atof(pszDelay) : 20.0;
    s_Profiler.fSeconds = pszSeconds ? atof(pszSeconds) : 30.0;
    s_Profiler.lHz = pszHz ? atoi(pszHz) : 1000;
    if (s_Profiler.lHz < 1)
        s_Profiler.lHz = 1;
    s_Profiler.pWords = static_cast<unsigned long long *>(
        VirtualAlloc(0, PROFILE_MAX_WORDS * sizeof(unsigned long long), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!s_Profiler.pWords)
        return;
    HANDLE hMain = 0;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &hMain,
        THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, 0);
    s_Profiler.hThread = CreateThread(0, 0, ProfilerThread, hMain, 0, 0);
    SDL_Log("profiler: sampling to %s after %.0f s for %.0f s", s_Profiler.szPath, s_Profiler.fDelay, s_Profiler.fSeconds);
    if (s_Profiler.hThread)
        SetThreadPriority(s_Profiler.hThread, THREAD_PRIORITY_TIME_CRITICAL);
}

#endif
