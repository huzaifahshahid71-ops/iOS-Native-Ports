/* The process's CPU time so far (every thread, user and kernel), in milliseconds: remake_perf.cpp's once-a-second
 * line says how much of it a frame took, which a busy machine's waits don't change as they change the frame's wall
 * time (a test PC running a dozen games and builds). 0 where it isn't known. */
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#include <time.h>
#endif
#include <stdio.h>
#include <string.h>

double portProcessCpuMs(void) {
#if defined(_WIN32)
    FILETIME created, exited, kernel, user;
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user)) {
        return 0.0;
    }
    {
        const unsigned long long k = ((unsigned long long)kernel.dwHighDateTime << 32) | kernel.dwLowDateTime;
        const unsigned long long u = ((unsigned long long)user.dwHighDateTime << 32) | user.dwLowDateTime;
        return (double)(k + u) / 10000.0; /* (100 ns units) */
    }
#else
    struct rusage r;
    if (getrusage(RUSAGE_SELF, &r) != 0) {
        return 0.0;
    }
    return (double)(r.ru_utime.tv_sec + r.ru_stime.tv_sec) * 1000.0 +
           (double)(r.ru_utime.tv_usec + r.ru_stime.tv_usec) / 1000.0;
#endif
}

/* The calling thread's own CPU time so far (user and kernel), in milliseconds: a frame's game-thread work, which
 * neither a wait in the frame (the GPU, a lock, a file) nor a busy machine's scheduling adds to. 0 where unknown. */
double portThreadCpuMs(void) {
#if defined(_WIN32)
    FILETIME created, exited, kernel, user;
    if (!GetThreadTimes(GetCurrentThread(), &created, &exited, &kernel, &user)) {
        return 0.0;
    }
    {
        const unsigned long long k = ((unsigned long long)kernel.dwHighDateTime << 32) | kernel.dwLowDateTime;
        const unsigned long long u = ((unsigned long long)user.dwHighDateTime << 32) | user.dwLowDateTime;
        return (double)(k + u) / 10000.0;
    }
#elif defined(CLOCK_THREAD_CPUTIME_ID)
    struct timespec ts;
    if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts) != 0) {
        return 0.0;
    }
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
#else
    return 0.0;
#endif
}

/* What else a slow frame held, since the last call (a test's evidence for where a frame's wall time went): the
 * process's CPU time, its page faults and file bytes read and written, the whole machine's busy share and its free
 * memory. Written into buf ("" where unknown). */
void portFrameMachineNote(char* buf, unsigned long n) {
#if defined(_WIN32)
    static int have = 0;
    static unsigned long long wasIdle, wasKernel, wasUser, wasRead, wasWrite;
    static unsigned long wasFaults;
    static double wasCpu;
    FILETIME fi, fk, fu;
    IO_COUNTERS io;
    PROCESS_MEMORY_COUNTERS pmc;
    MEMORYSTATUSEX ms;
    unsigned long long idle = 0, kern = 0, usr = 0;
    double cpu = portProcessCpuMs();
    memset(&io, 0, sizeof io);
    memset(&pmc, 0, sizeof pmc);
    pmc.cb = sizeof pmc;
    ms.dwLength = sizeof ms;
    if (GetSystemTimes(&fi, &fk, &fu)) {
        idle = ((unsigned long long)fi.dwHighDateTime << 32) | fi.dwLowDateTime;
        kern = ((unsigned long long)fk.dwHighDateTime << 32) | fk.dwLowDateTime; /* (kernel includes idle) */
        usr = ((unsigned long long)fu.dwHighDateTime << 32) | fu.dwLowDateTime;
    }
    GetProcessIoCounters(GetCurrentProcess(), &io);
    GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof pmc);
    if (!GlobalMemoryStatusEx(&ms)) {
        ms.ullAvailPhys = 0;
    }
    if (have) {
        const unsigned long long total = (kern - wasKernel) + (usr - wasUser);
        const unsigned long long idl = idle - wasIdle;
        const double busy = total > 0 ? 100.0 * (double)(total - (idl < total ? idl : total)) / (double)total : 0.0;
        snprintf(buf, n,
                 "process cpu %.1f ms, page faults %lu, read %llu KB, written %llu KB, machine busy %.0f%%, free "
                 "memory %llu MB",
                 cpu - wasCpu, pmc.PageFaultCount - wasFaults, (io.ReadTransferCount - wasRead) >> 10,
                 (io.WriteTransferCount - wasWrite) >> 10, busy, (unsigned long long)(ms.ullAvailPhys >> 20));
    } else if (n > 0) {
        buf[0] = '\0';
    }
    have = 1;
    wasIdle = idle;
    wasKernel = kern;
    wasUser = usr;
    wasRead = io.ReadTransferCount;
    wasWrite = io.WriteTransferCount;
    wasFaults = pmc.PageFaultCount;
    wasCpu = cpu;
#else
    if (n > 0) {
        buf[0] = '\0';
    }
#endif
}
