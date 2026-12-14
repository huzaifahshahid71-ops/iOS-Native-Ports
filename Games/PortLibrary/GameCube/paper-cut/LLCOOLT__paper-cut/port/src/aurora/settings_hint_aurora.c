/* The first start's notice: once the player has the controls in the first
 * room, a line at the bottom of the screen in the game's font (as the co-op
 * notices, port/src/common/second_player_pc.c) says where Paper Cut's
 * settings are: the Start menu's last tab, or F1 (Back/Select on a
 * controller; the touch controls' three-bar button on a phone or tablet).
 * Shown once per user folder: settings_hint_shown in settings.txt.
 *
 * Not in tests that warp to a map ($TTYD_MAP), whose captures it would cover;
 * $TTYD_SETTINGS_HINT=1 shows it there too. */
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "port/platform.h"
#include "port/text_scale.h"
#include "port/text_fit.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

#define HINT_FRAMES 360 /* six seconds, the last half second fading */

#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
#define HINT_TEXT "Paper Cut's settings: the Start menu's last tab, or the three-bar button."
#else
#define HINT_TEXT "Paper Cut's settings: the Start menu's last tab, or {SETTINGS}."
#endif

static int sAge = -1; /* frames shown, -1 not yet */

/* each game frame (makeKey, src/system.c) */
void portSettingsHintFrame(void) {
    static int* sShown;
    static int sSkip = -1;
    if (sShown == NULL) {
        sShown = portSettingsDeclare("settings_hint_shown", 0, 0, 1);
    }
    if (sSkip < 0) {
        const char* force = getenv("TTYD_SETTINGS_HINT");
        sSkip = force != NULL ? atoi(force) == 0 : getenv("TTYD_MAP") != NULL;
    }
    if (sAge < 0) {
        /* the first room: the player has the controls in the field */
        if (*sShown || sSkip || gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle ||
            marioStGetSystemLevel() != 0 || !marioChkKey() || !marioChkCtrl()) {
            return;
        }
        sAge = 0;
        *sShown = 1;
        portSettingsSave(); /* once: a crash or a closed window doesn't bring it back */
        printf("[hint] %s\n", HINT_TEXT);
        fflush(stdout);
    }
    if (sAge >= HINT_FRAMES) {
        return;
    }
    sAge++;
    if (gp != NULL && !gp->inBattle && seqGetSeq() == SEQ_GAME) {
        /* low on the screen, in the game's window and font (port/ui_kit.h) */
        portUiPostNotice("settings-hint", PORT_UI_AT_BOTTOM, PORT_UI_ENGLISH, HINT_TEXT);
    }
}

/* the notice is on the screen now (tips_aurora.c waits for it) */
int portSettingsHintShowing(void) {
    return sAge >= 0 && sAge < HINT_FRAMES;
}
