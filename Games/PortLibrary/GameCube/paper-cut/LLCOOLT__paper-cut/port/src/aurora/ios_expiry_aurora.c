/* Before the iPhone install expires (iOS; Settings > General > Tips, "Install expiry", install_expiry_warn, on):
 * a sideloaded Paper Cut (AltStore, SideStore, Sideloadly; a free Apple ID's install lasts 7 days) stops opening
 * when its provisioning profile runs out, and a player could lose a week to an app that won't start. From three
 * days before, once a day, at a quiet moment (the title screen or the field with Mario's controls his, a few
 * seconds in), a notice says when it runs out and how to refresh it: in AltStore or SideStore, Refresh (or install
 * the same IPA again over it). Saves live in the app's own Documents/Saves and stay through a refresh or a
 * reinstall over it; only deleting the app loses them, which the notice warns about too.
 *
 * The date is the app's own embedded.mobileprovision's ExpirationDate (port/ios/ios_app.m,
 * portIosInstallSecondsLeft). Other systems never warn. Tests, any system: $TTYD_INSTALL_EXPIRES_IN=<seconds> stands
 * for the profile's time left; "[expiry] N days left: told" when the notice is shown. */
#include "port/settings.h"
#include "port/savestate.h"
#include "port/tr.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dolphin/vi.h>
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#if defined(TARGET_OS_IOS) && TARGET_OS_IOS
#include "port/ios_pc.h"
#endif

#define WARN_DAYS 3
#define QUIET_FRAMES 300 /* five seconds of a quiet screen first */

/* the seconds left (-1: no install expiry here) */
static long long secondsLeft(void) {
    const char* test = getenv("TTYD_INSTALL_EXPIRES_IN");
    if (test != NULL && test[0] != '\0') {
        return atoll(test);
    }
#if defined(TARGET_OS_IOS) && TARGET_OS_IOS
    return portIosInstallSecondsLeft();
#else
    return -1;
#endif
}

static int quietNow(void) {
    const SequenceType seq = seqGetSeq();
    if (seq == SEQ_TITLE) {
        return 1;
    }
    return seq == SEQ_GAME && gp != NULL && !gp->inBattle && marioChkKey();
}

void portInstallExpiryFrame(void) {
    static int sChecked; /* 0 not yet, 1 nothing to say this start, 2 waiting for a quiet moment */
    static long long sLeft;
    static int sQuiet;
    static int* sOn;
    static int* sToldDay;
    char english[256], shown[512];
    const long long today = (long long)(time(NULL) / 86400);
    int days;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("install_expiry_warn", 1, 0, 1);
        sToldDay = portSettingsDeclare("install_expiry_told", 0, 0, 0x7FFFFFFF);
    }
    if (sChecked == 0) {
        sLeft = secondsLeft();
        sChecked = sLeft < 0 || sLeft > (long long)WARN_DAYS * 86400 ? 1 : 2;
        if (sLeft >= 0) {
            printf("[expiry] the install runs out in %lld s\n", sLeft);
            fflush(stdout);
        }
    }
    if (sChecked != 2 || !*sOn || *sToldDay == (int)today) {
        return;
    }
    sQuiet = quietNow() ? sQuiet + 1 : 0;
    if (sQuiet < QUIET_FRAMES) {
        return;
    }
    sChecked = 1;
    *sToldDay = (int)today;
    portSettingsSave();
    days = (int)(sLeft / 86400);
    if (sLeft <= 0) {
        snprintf(english, sizeof(english), "%s",
                 "This install has run out: refresh it in AltStore or SideStore. Your saves stay; don't delete the "
                 "app.");
        snprintf(shown, sizeof(shown), "%s", portTr(english));
    } else if (days < 1) {
        snprintf(english, sizeof(english), "%s",
                 "This install runs out today: refresh it in AltStore or SideStore. Your saves stay; don't delete "
                 "the app.");
        snprintf(shown, sizeof(shown), "%s", portTr(english));
    } else {
        const char* format = days == 1 ? "This install runs out in %d day: refresh it in AltStore or SideStore. "
                                         "Your saves stay; don't delete the app."
                                       : "This install runs out in %d days: refresh it in AltStore or SideStore. "
                                         "Your saves stay; don't delete the app.";
        snprintf(english, sizeof(english), format, days);
        snprintf(shown, sizeof(shown), "%s", portTrf(format, days));
    }
    portSaveStateNoticeMade(shown, english);
    printf("[expiry] %d days left: told\n", days);
    fflush(stdout);
}
