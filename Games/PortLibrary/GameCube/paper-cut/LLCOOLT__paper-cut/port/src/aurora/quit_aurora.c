/* Quitting on purpose (port/include/port/quit.h): the window's close, the launcher's Quit and the Start menu's
 * Quit tab end the game one clean way, its records written first, before a teardown that may fault or hang. */
#include "port/quit.h"
#include "port/bg_write.h" /* (portLogPipeSettle) */
#include "port/companion.h"
#include "port/p2_window.h"
#include "port/flight.h"
#include "port/gpu_start.h"
#include "port/mem_guard.h"
#include "port/mods.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/resume.h"
#include "port/settings.h"
#include "port/statesync.h"

#include <aurora/aurora.h>
#include <SDL3/SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#ifdef __ANDROID__
#include "port/android_pc.h" /* (portAndroidFinish) */
#endif

int cardIsExec(void); /* src/manager/cardmgr.c (its BOOL): a card operation is under way */

/* how long Aurora's teardown may take before the process ends there (status 0, everything written) */
#define QUIT_TEARDOWN_MS 5000

void portQuitEventSet(int on) {
#ifdef _WIN32
    wchar_t name[128];
    const DWORD n = GetEnvironmentVariableW(L"TTYD_QUIT_EVENT", name, (DWORD)(sizeof(name) / sizeof(name[0])));
    HANDLE event;
    if (n == 0 || n >= sizeof(name) / sizeof(name[0])) {
        return; /* (not started by Paper Cut.exe) */
    }
    event = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
    if (event != NULL) {
        if (on) {
            SetEvent(event);
        } else {
            ResetEvent(event);
        }
        CloseHandle(event);
    }
#else
    (void)on;
#endif
}

void portQuitMark(const char* why) {
    static int sMarked;
    if (sMarked) {
        return;
    }
    sMarked = 1;
    portQuitEventSet(1); /* (first: Paper Cut.exe's status 0, whatever the teardown below does) */
    printf("[quit] %s: a clean exit\n", why != NULL ? why : "quit");
    fflush(stdout);
    portGpuStartQuit(); /* (a graphics API still starting: not passed over next time) */
    portModsStartedOk(); /* (a quit isn't a failed start: mods' safe mode, port/include/port/mods.h) */
    portFlightQuit(why); /* (synced: the next start reads a clean exit, whatever the teardown does) */
    portMemGuardQuit();
}

/* the teardown's watchdog: a hang there (the graphics driver's or the sound's threads) ends the process
 * quietly, everything that matters written, instead of a window "not responding" for the player to end */
static int SDLCALL teardownWatch(void* data) {
    (void)data;
    SDL_Delay(QUIT_TEARDOWN_MS);
    printf("[quit] the teardown didn't end within %d ms: the process ends here\n", QUIT_TEARDOWN_MS);
    fflush(stdout);
#ifdef _WIN32
    portLogPipeSettle(500); /* (TerminateProcess runs no exit callback: the log's last lines in its file first) */
    TerminateProcess(GetCurrentProcess(), 0); /* (not ExitProcess: its DLL detach could wait on the hung thread) */
#endif
    _Exit(0);
    return 0;
}

void portQuitNow(const char* why) {
    portCrashQuitStarted(); /* ending on purpose: a fault from here on is no crash (#27) */
    portQuitMark(why);
    portResumeFlush();           /* quick resume: where the player was */
    portSettingsSaveIfChanged(); /* settings.txt as the settings are (a value set without a save) */
    portStateSyncAppQuit();      /* online: the room left as by Leave (the others told at once, not after a drop) */
    portCompanionShutdown();
    portP2WindowShutdown();
    fflush(stdout);
    fflush(stderr);
#ifdef __ANDROID__
    /* Android: the activity and its task finished first (SDL's own finish waits for main to return, which the exit
       below never does), so the app leaves the screen and the recent apps, not a black window or a process left */
    if (portAndroidFinish()) {
        printf("[quit] Android: the activity finishing\n");
        fflush(stdout);
        SDL_Delay(200); /* (the UI thread's finish under way before the process ends) */
    }
#endif
    SDL_DetachThread(SDL_CreateThread(teardownWatch, "quit watchdog", NULL));
    if (getenv("TTYD_QUIT_TEARDOWN_HANG") != NULL) {
        printf("[quit] test: the teardown hangs ($TTYD_QUIT_TEARDOWN_HANG)\n");
        fflush(stdout);
        for (;;) {
            SDL_Delay(1000);
        }
    }
    aurora_shutdown();
    exit(0);
}

static int sRequested;

int portQuitRequest(const char** why) {
    if (portReplayPlaying()) {
        if (why != NULL) {
            *why = "Not during a replay.";
        }
        return 0;
    }
    if (!sRequested) {
        sRequested = 1;
        printf("[quit] asked for%s\n", cardIsExec() ? ": once the memory card is idle" : "");
        fflush(stdout);
    }
    return 1;
}

int portQuitBusy(void) {
    return sRequested;
}

/* as the window's close: SDL_EVENT_QUIT, which Aurora gives as AURORA_EXIT (vi_aurora.c: portQuitNow) */
static void pushQuit(void) {
    SDL_Event quit;
    SDL_zero(quit);
    quit.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&quit);
}

#ifdef _WIN32
/* Windows logging off or shutting down: WM_ENDSESSION, sent to the window (not through SDL's message loop),
 * after which the process may be ended at any moment with no WM_CLOSE first. What the game keeps is written
 * and the records say a clean exit, so the next start doesn't take it for a run that stopped on screen. The
 * window's procedure is wrapped for it once the window is there. */
static WNDPROC sWindowProc;

static LRESULT CALLBACK endSessionProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_ENDSESSION && wParam) {
        portCrashQuitStarted();
        portQuitMark("Windows ended the session");
        portResumeFlush();
        portSettingsSaveIfChanged();
        portStateSyncAppQuit();
        fflush(stdout);
    }
    return CallWindowProcW(sWindowProc, hwnd, message, wParam, lParam);
}

/* a console's close or Ctrl+C (a run from a terminal; Windows ends the process once this returns): the window's
 * close asked for, and its clean exit given the time it takes (portQuitNow ends the process meanwhile) */
static BOOL WINAPI consoleCtrl(DWORD type) {
    if (type == CTRL_C_EVENT || type == CTRL_BREAK_EVENT || type == CTRL_CLOSE_EVENT) {
        pushQuit();
        Sleep(QUIT_TEARDOWN_MS - 500);
        return TRUE;
    }
    return FALSE;
}

/* Paper Cut.exe ($TTYD_STARTER_PID, port/windows/papercut_start.c) ended from outside: a launcher's Close game
 * (RecompLauncher ends the program it started, that one) left the game running on its own, and ending the game with
 * it gave "closed unexpectedly" at the next start. So the game quits as its window's close does. (Its own waits on
 * the game, and a handover's end, never end Paper Cut.exe while a game of it runs.) */
static DWORD WINAPI starterWatch(void* arg) {
    HANDLE starter = (HANDLE)arg;
    WaitForSingleObject(starter, INFINITE);
    CloseHandle(starter);
    if (!portCrashQuitting()) {
        printf("[quit] Paper Cut.exe was ended (a launcher's Close game): the game quits too\n");
        fflush(stdout);
        pushQuit();
    }
    return 0;
}

static void watchStarter(void) {
    const char* text = getenv("TTYD_STARTER_PID");
    HANDLE starter, thread;
    if (text == NULL || text[0] == '\0') {
        return;
    }
    starter = OpenProcess(SYNCHRONIZE, FALSE, (DWORD)strtoul(text, NULL, 10));
    if (starter == NULL) {
        return;
    }
    thread = CreateThread(NULL, 64 * 1024, starterWatch, starter, 0, NULL);
    if (thread != NULL) {
        CloseHandle(thread);
    } else {
        CloseHandle(starter);
    }
}

static void watchEndSession(void) {
    static int sDone;
    SDL_Window* window;
    HWND hwnd;
    if (sDone || (window = aurora_get_window()) == NULL) {
        return;
    }
    sDone = 1;
    SetConsoleCtrlHandler(consoleCtrl, TRUE);
    watchStarter();
    hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
    if (hwnd != NULL) {
        sWindowProc = (WNDPROC)GetWindowLongPtrW(hwnd, GWLP_WNDPROC);
        if (sWindowProc != NULL) {
            SetWindowLongPtrW(hwnd, GWLP_WNDPROC, (LONG_PTR)endSessionProc);
        }
    }
}
#endif

static int sFramesPaused; /* "Preparing graphics" (warmup.cpp): its frames are not the game's */

void portQuitFramesPause(int on) {
    sFramesPaused = on;
}

void portQuitFrame(void) {
    static long sFrame;
    static const char* sAt = (const char*)1;
    if (sAt == (const char*)1) {
        sAt = getenv("TTYD_QUIT_AT");
    }
#ifdef _WIN32
    watchEndSession();
#endif
    if (!sFramesPaused) {
        sFrame++; /* ($TTYD_QUIT_AT counts the game's frames, as an input script's do: not the warm-up's) */
    }
    if (sAt != NULL && !sFramesPaused && sFrame == atol(sAt)) {
        printf("[quit] test: the window's close at frame %ld ($TTYD_QUIT_AT)\n", sFrame);
        fflush(stdout);
        if (sFrame == 1) {
            /* (before the first frame is drawn, the graphics API still starting: as AURORA_EXIT then, at once;
               SDL's event would come after this frame is drawn) */
            portQuitNow("the window closed");
        }
        pushQuit();
    }
    if (sRequested == 1 && !cardIsExec()) {
        sRequested = 2;
        pushQuit();
    }
}
