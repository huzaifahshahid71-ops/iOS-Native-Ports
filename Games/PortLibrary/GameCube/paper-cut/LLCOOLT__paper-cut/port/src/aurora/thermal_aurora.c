/* A hot phone steps down (port/include/port/thermal.h), and a phone's one-time tip for the remake look. */
#include <SDL3/SDL_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port/remake_tiers.h"
#include "port/settings.h"
#include "port/thermal.h"
#include "port/ui_kit.h"

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif
#if defined(__APPLE__) && TARGET_OS_IPHONE
#include <objc/message.h>
#include <objc/runtime.h>
#endif
#if defined(__ANDROID__)
#include <dlfcn.h>
#endif

int portRemake3dRoomActive(void); /* remake_3d.cpp */

#define POLL_MS 5000
#define SERIOUS_MS 60000 /* serious this long: step 2 */
#define COOL_MS 30000    /* fair or nominal this long: one step back up */
#define NOTICE_FRAMES 300
#define TIP_FRAMES 420

static int sState = -1, sStep;
static Uint64 sNext, sSeriousSince, sCoolSince;
static int sNoticeAge = NOTICE_FRAMES, sTipAge = TIP_FRAMES;

static int phone(void) {
    static int sPhone = -1;
    if (sPhone < 0) {
        const char* e = getenv("TTYD_REMAKE_PHONE");
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
        sPhone = 1;
#else
        sPhone = 0;
#endif
        if (e != NULL && e[0] != '\0') {
            sPhone = e[0] != '0';
        }
    }
    return sPhone;
}

/* the system's state, 0 nominal .. 3 critical, or -1 */
static int readState(void) {
    const char* fake = getenv("TTYD_REMAKE_THERMAL");
    if (fake != NULL && fake[0] >= '0' && fake[0] <= '3') {
        return fake[0] - '0';
    }
#if defined(__APPLE__) && TARGET_OS_IPHONE
    {
        /* [[NSProcessInfo processInfo] thermalState]: NSProcessInfoThermalState 0 nominal .. 3 critical */
        Class cls = objc_getClass("NSProcessInfo");
        id info;
        long state;
        if (cls == NULL) {
            return -1;
        }
        info = ((id(*)(Class, SEL))objc_msgSend)(cls, sel_registerName("processInfo"));
        if (info == NULL) {
            return -1;
        }
        state = ((long (*)(id, SEL))objc_msgSend)(info, sel_registerName("thermalState"));
        return state < 0 ? 0 : state > 3 ? 3 : (int)state;
    }
#elif defined(__ANDROID__)
    {
        /* AThermal (API 30): NONE 0, LIGHT 1, MODERATE 2, SEVERE 3, CRITICAL 4, EMERGENCY 5, SHUTDOWN 6, looked up
         * at run time so older systems still start */
        static int sTried;
        static void* sManager;
        static int (*sStatus)(void*);
        int s;
        if (!sTried) {
            void* lib = dlopen("libandroid.so", RTLD_NOW);
            sTried = 1;
            if (lib != NULL) {
                void* (*acquire)(void) = (void* (*)(void))dlsym(lib, "AThermal_acquireManager");
                sStatus = (int (*)(void*))dlsym(lib, "AThermal_getCurrentThermalStatus");
                sManager = acquire != NULL ? acquire() : NULL;
            }
        }
        if (sManager == NULL || sStatus == NULL) {
            return -1;
        }
        s = sStatus(sManager);
        return s <= 0 ? 0 : s == 1 ? 1 : s == 2 ? 2 : 3;
    }
#else
    return -1;
#endif
}

int portThermalStep(void) {
    return sStep;
}

int portThermalState(void) {
    return sState;
}

static int stepFor(int state, Uint64 now) {
    int want = sStep;
    if (state >= 3) {
        sSeriousSince = sSeriousSince ? sSeriousSince : now;
        sCoolSince = 0;
        return PORT_THERMAL_STEP_SAVER;
    }
    if (state == 2) {
        sSeriousSince = sSeriousSince ? sSeriousSince : now;
        sCoolSince = 0;
        if (now - sSeriousSince >= SERIOUS_MS) {
            return PORT_THERMAL_STEP_SAVER;
        }
        return want > PORT_THERMAL_STEP_LIGHTER ? want : PORT_THERMAL_STEP_LIGHTER;
    }
    /* fair, nominal or unknown: cooling down, a step at a time */
    sSeriousSince = 0;
    if (want == 0) {
        sCoolSince = 0;
        return 0;
    }
    if (sCoolSince == 0) {
        sCoolSince = now;
    } else if (now - sCoolSince >= COOL_MS) {
        sCoolSince = now;
        want--;
    }
    return want;
}

/* the one-time tip on a phone's first remake room, where a setting the remake look makes costly is on */
static void tip(void) {
    static int* sShown;
    static int* sSuper;
    static int* sUpscale;
    const char* rate;
    if (sTipAge < TIP_FRAMES) {
        sTipAge++;
        portUiPostNotice("remake-phone-tip", PORT_UI_AT_BOTTOM, PORT_UI_ENGLISH,
                         "For a cooler phone with the remake look: Frame rate 60, Supersampling and Texture "
                         "upscaling off (Graphics).");
        return;
    }
    if (sShown == NULL) {
        sShown = portSettingsDeclare("remake_phone_tip", 0, 0, 1);
        sSuper = portSettingsDeclare("supersample", 0, 0, 3);
        sUpscale = portSettingsDeclare("texture_upscale", 0, 0, 2);
    }
    if (sShown == NULL || *sShown || !portRemake3dRoomActive()) {
        return;
    }
    rate = portSettings()->framerate;
    if ((sSuper == NULL || *sSuper <= 0) && (sUpscale == NULL || *sUpscale <= 0) && strcmp(rate, "60") == 0) {
        return;
    }
    *sShown = 1;
    portSettingsSave(); /* once */
    sTipAge = 0;
    printf("[remakeperf] phone tip: supersample %d, texture upscale %d, frame rate %s\n", sSuper ? *sSuper : 0,
           sUpscale ? *sUpscale : 0, rate);
    fflush(stdout);
}

int portThermalPoll(void) {
    static int sFake = -1;
    const Uint64 now = SDL_GetTicks();
    int changed = 0;
    if (sFake < 0) {
        sFake = getenv("TTYD_REMAKE_THERMAL") != NULL;
    }
    if (!phone() && !sFake) {
        return 0;
    }
    if (now >= sNext) {
        int step;
        sNext = now + POLL_MS;
        sState = readState();
        step = stepFor(sState, now);
        if (step != sStep) {
            printf("[remakeperf] device %s: step %d (thermal state %d)\n", step > sStep ? "hot" : "cooler", step,
                   sState);
            fflush(stdout);
            if (step > sStep) {
                sNoticeAge = 0;
            }
            sStep = step;
            changed = 1;
        }
    }
    if (sNoticeAge < NOTICE_FRAMES) {
        sNoticeAge++;
        portUiPostNotice("device-hot", PORT_UI_AT_TOP, PORT_UI_ENGLISH,
                         sStep >= PORT_THERMAL_STEP_SAVER ? "Your device is hot: 30 frames a second until it cools."
                                                          : "Your device is hot: lighter graphics until it cools.");
    }
    if (phone()) {
        tip();
    }
    return changed;
}
