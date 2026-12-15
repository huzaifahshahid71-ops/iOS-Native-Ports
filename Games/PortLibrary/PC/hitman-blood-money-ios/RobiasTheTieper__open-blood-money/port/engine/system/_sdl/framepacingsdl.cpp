#include "engine/system/_sdl/framepacingsdl.h"

#if defined(SDL_PLATFORM_ANDROID)
#include <dlfcn.h>
#include <unistd.h>

// The NDK functions are looked up in libandroid.so rather than linked: the
// performance hints are newer (Android 13) than the oldest Android the port
// runs on (11), and a phone without them still runs the game.
struct ANativeWindow;
struct APerformanceHintManager;
struct APerformanceHintSession;

typedef int32_t (*FSetFrameRate)(ANativeWindow *pWindow, float fFrameRate, int8_t lCompatibility);
typedef APerformanceHintManager *(*FGetManager)();
typedef APerformanceHintSession *(*FCreateSession)(APerformanceHintManager *pManager, const int32_t *pThreads, size_t lCount,
    int64_t lTargetNS);
typedef int (*FUpdateTarget)(APerformanceHintSession *pSession, int64_t lTargetNS);
typedef int (*FReportActual)(APerformanceHintSession *pSession, int64_t lActualNS);

// ANATIVEWINDOW_FRAME_RATE_COMPATIBILITY_DEFAULT: a game's rate, which the
// system may meet with a multiple of it.
static const int8_t FRAME_RATE_COMPATIBILITY_DEFAULT = 0;

struct SFramePacing {
    bool bLoaded;
    FSetFrameRate pSetFrameRate;
    FGetManager pGetManager;
    FCreateSession pCreateSession;
    FUpdateTarget pUpdateTarget;
    FReportActual pReportActual;
    void *pNativeWindow;
    uint32 lWindowRate;
    APerformanceHintSession *pSession;
    bool bSessionFailed;
    uint32 lSessionRate;
};

static SFramePacing s_Pacing;

static void LoadFunctions()
{
    s_Pacing.bLoaded = true;
    void *pLibrary = dlopen("libandroid.so", RTLD_NOW | RTLD_LOCAL);
    if (!pLibrary)
        return;
    s_Pacing.pSetFrameRate = reinterpret_cast<FSetFrameRate>(dlsym(pLibrary, "ANativeWindow_setFrameRate"));
    s_Pacing.pGetManager = reinterpret_cast<FGetManager>(dlsym(pLibrary, "APerformanceHint_getManager"));
    s_Pacing.pCreateSession = reinterpret_cast<FCreateSession>(dlsym(pLibrary, "APerformanceHint_createSession"));
    s_Pacing.pUpdateTarget = reinterpret_cast<FUpdateTarget>(dlsym(pLibrary, "APerformanceHint_updateTargetWorkDuration"));
    s_Pacing.pReportActual = reinterpret_cast<FReportActual>(dlsym(pLibrary, "APerformanceHint_reportActualWorkDuration"));
    SDL_Log("frame pacing: display rate %s, performance hints %s", s_Pacing.pSetFrameRate ? "available" : "unavailable",
        s_Pacing.pGetManager && s_Pacing.pCreateSession && s_Pacing.pReportActual ? "available" : "unavailable");
}

static void TellFrameRate(SDL_Window *pWindow, uint32 lFrameRate)
{
    if (!s_Pacing.pSetFrameRate || !pWindow)
        return;
    void *pNative = SDL_GetPointerProperty(SDL_GetWindowProperties(pWindow), SDL_PROP_WINDOW_ANDROID_WINDOW_POINTER, 0);
    if (!pNative || (pNative == s_Pacing.pNativeWindow && lFrameRate == s_Pacing.lWindowRate))
        return;
    s_Pacing.pNativeWindow = pNative;
    s_Pacing.lWindowRate = lFrameRate;
    const int32_t lResult =
        s_Pacing.pSetFrameRate(static_cast<ANativeWindow *>(pNative), static_cast<float>(lFrameRate), FRAME_RATE_COMPATIBILITY_DEFAULT);
    SDL_Log("frame pacing: asked the display for %u Hz (%d)", lFrameRate, static_cast<int>(lResult));
}

static void ReportWork(uint32 lFrameRate, uint64 lWorkNS)
{
    if (s_Pacing.bSessionFailed || !s_Pacing.pGetManager || !s_Pacing.pCreateSession || !s_Pacing.pReportActual || !lFrameRate)
        return;
    const int64_t lTargetNS = static_cast<int64_t>(SDL_NS_PER_SECOND / lFrameRate);
    if (!s_Pacing.pSession) {
        APerformanceHintManager *pManager = s_Pacing.pGetManager();
        // The main thread runs the game's update and the draw submission.
        const int32_t lThread = static_cast<int32_t>(gettid());
        s_Pacing.pSession = pManager ? s_Pacing.pCreateSession(pManager, &lThread, 1, lTargetNS) : 0;
        s_Pacing.bSessionFailed = !s_Pacing.pSession;
        s_Pacing.lSessionRate = lFrameRate;
        SDL_Log("frame pacing: performance hint session %s", s_Pacing.pSession ? "started" : "refused");
        if (!s_Pacing.pSession)
            return;
    }
    if (lFrameRate != s_Pacing.lSessionRate && s_Pacing.pUpdateTarget) {
        s_Pacing.pUpdateTarget(s_Pacing.pSession, lTargetNS);
        s_Pacing.lSessionRate = lFrameRate;
    }
    if (lWorkNS)
        s_Pacing.pReportActual(s_Pacing.pSession, static_cast<int64_t>(lWorkNS));
}

void FramePacingFrame(SDL_Window *pWindow, uint32 lFrameRate, uint64 lWorkNS)
{
    if (!s_Pacing.bLoaded)
        LoadFunctions();
    TellFrameRate(pWindow, lFrameRate);
    ReportWork(lFrameRate, lWorkNS);
}

#else

void FramePacingFrame(SDL_Window *, uint32, uint64) {}

#endif
