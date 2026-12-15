/* Linking without a frozen or black window (port/include/port/link_wait.h): the link's state, read by its stage
 * (port/settings/features/warmup.cpp), and the links asked for from a page, run at the next frame's start. The
 * owner's AYN Thor (12-10): the remake's folder picked with Android's picker listed its whole tree on the thread
 * that draws, and the window stayed black until it was done. */
#include "port/link_wait.h"

#include <stdio.h>
#include <string.h>
#include <time.h>
#ifdef TTYD_BACKEND_AURORA
#include <SDL3/SDL_timer.h>
#endif
#ifdef __ANDROID__
#include "port/android_pc.h"
#endif

static PortLinkPresenter sPresenter;
static const char* sWhat = "";
static volatile int sRunning, sDone, sTotal, sCancellable, sCancel, sAnyPressStops;
static const char* volatile sCountFormat;
static const char* volatile sNote;

/* this machine's clock in ms */
static unsigned long long nowMs(void) {
#ifdef TTYD_BACKEND_AURORA
    return SDL_GetTicks();
#else
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (unsigned long long)ts.tv_sec * 1000u + (unsigned long long)(ts.tv_nsec / 1000000);
#endif
}

void portLinkSetPresenter(PortLinkPresenter presenter) {
    sPresenter = presenter;
}

int portLinkRun(const char* what, void (*work)(void* user), void* user, int cancellable) {
    unsigned long long start;
    int cancelled;
    if (work == NULL) {
        return 1;
    }
    if (sRunning) {
        work(user); /* (part of the link under way: its stage goes on) */
        return !sCancel;
    }
    sWhat = what != NULL ? what : "";
    sDone = sTotal = sCancel = sAnyPressStops = 0;
    sCountFormat = sNote = NULL;
    sCancellable = cancellable;
    sRunning = 1;
#ifdef __ANDROID__
    portAndroidListTreeCancel(0);
#endif
    printf("[link] %s: started\n", sWhat);
    fflush(stdout);
    start = nowMs();
    if (sPresenter == NULL || !sPresenter(work, user)) {
        work(user); /* (no frame can be presented here: as before) */
    }
    cancelled = sCancel;
    printf("[link] %s: %s in %llu ms (%d files%s)\n", sWhat, cancelled ? "cancelled" : "done", nowMs() - start,
           sDone, sTotal > 0 ? " of the count" : "");
    fflush(stdout);
#ifdef __ANDROID__
    portAndroidListTreeCancel(0);
#endif
    sRunning = 0;
    sCancel = 0;
    return !cancelled;
}

/* the links asked for, run at the next frame's start (in order) */
typedef struct {
    const char* what;
    void (*work)(void*);
    void (*done)(void*, int);
    void* user;
    int cancellable;
} Later;
#define LATER_MAX 8
static Later sLater[LATER_MAX];
static int sLaterCount;

void portLinkLater(const char* what, void (*work)(void* user), void (*done)(void* user, int ok), void* user,
                   int cancellable) {
    if (sPresenter == NULL || sRunning || sLaterCount >= LATER_MAX) {
        /* (no window; or inside a link's own work; or too many asked at once: now, as before) */
        const int ok = portLinkRun(what, work, user, cancellable);
        if (done != NULL) {
            done(user, ok);
        }
        return;
    }
    sLater[sLaterCount].what = what;
    sLater[sLaterCount].work = work;
    sLater[sLaterCount].done = done;
    sLater[sLaterCount].user = user;
    sLater[sLaterCount].cancellable = cancellable;
    sLaterCount++;
}

int portLinkBusy(void) {
    return sRunning || sLaterCount > 0;
}

void portLinkFrame(void) {
    static int sIn;
    if (sIn || sRunning) {
        return;
    }
    sIn = 1;
    while (sLaterCount > 0) {
        const Later l = sLater[0];
        int ok;
        memmove(&sLater[0], &sLater[1], sizeof(Later) * (size_t)(sLaterCount - 1));
        sLaterCount--;
        ok = portLinkRun(l.what, l.work, l.user, l.cancellable);
        if (l.done != NULL) {
            l.done(l.user, ok);
        }
    }
    sIn = 0;
}

void portLinkProgress(int done, int total) {
    if (sRunning) {
        sDone = done;
        sTotal = total;
    }
}

void portLinkSetCancellable(int on) {
    if (sRunning) {
        sCancellable = on;
    }
}

void portLinkSetWhat(const char* what) {
    if (sRunning && what != NULL) {
        sWhat = what;
        printf("[link] now: %s\n", what);
        fflush(stdout);
    }
}

void portLinkSetLook(const char* countFormat, const char* note, int anyPressStops) {
    if (sRunning) {
        sCountFormat = countFormat;
        sNote = note;
        sAnyPressStops = anyPressStops;
        sCancellable = anyPressStops ? 1 : sCancellable;
    }
}

int portLinkCancelled(void) {
    return sRunning && sCancel;
}

int portLinkState(PortLinkState* out) {
    if (out != NULL) {
        memset(out, 0, sizeof(*out));
        out->what = sWhat;
        out->done = sDone;
        out->total = sTotal;
        out->cancellable = sCancellable;
        out->cancelled = sCancel;
        out->countFormat = sCountFormat;
        out->note = sNote;
        out->anyPressStops = sAnyPressStops;
#ifdef __ANDROID__
        out->listed = sRunning ? portAndroidListTreeCount() : 0;
#endif
    }
    return sRunning;
}

void portLinkCancel(void) {
    if (!sRunning || !sCancellable || sCancel) {
        return;
    }
    sCancel = 1;
#ifdef __ANDROID__
    portAndroidListTreeCancel(1); /* (a listing under way stops at its next file) */
#endif
    printf("[link] %s: Cancel pressed\n", sWhat);
    fflush(stdout);
}
