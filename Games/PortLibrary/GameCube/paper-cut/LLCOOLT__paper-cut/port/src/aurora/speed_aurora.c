/* Fast-forward: while the fast-forward control is held (or toggled on) the
 * game runs at the settings' speed: its clock (os_time_aurora.c) and the
 * frame pacing (vi_aurora.c, which waits on that clock) both scale, so
 * frame-counted and timed things keep in step. VSync is off meanwhile (a
 * vsynced present would hold the frame rate to the display's). The audio
 * device keeps real time.
 *
 * Controls: Tab, a controller's right stick click, the on-screen ">>"
 * (port/touch/touch_overlay.cpp). With "Skip the intro" the boot logos also
 * run fast (portIntroFrame, seq_logo.c).
 *
 * Slow speed (Accessibility, port/settings/features/slow_speed.cpp), its
 * opposite: the game at 50-90 % (in battle only, if so set), for more time
 * for the action commands. The game's clock runs that much slower and the
 * frames, paced on it, come that much later: the game sees the same frames,
 * only later. With $TTYD_FAST's virtual clock (tests) the frames are paced
 * on the wall clock instead (portSpeedPercent, vi_aurora.c). Not online (both
 * games keep the same pace: portStateSyncOn), not while fast-forwarding. The audio device
 * keeps real time, as with fast-forward: the music and sounds stay smooth.
 *
 * Faster battles (port/include/port/battle_speed.h) set a battle's speed
 * the same way, 1.5x or 2x while the player isn't acting; fast-forward held
 * on top of it wins.
 *
 * A screen that shows frames only at its refresh (the Steam Deck's
 * compositor, forced vsync) can't take the faster frames: those due already
 * run undrawn then, so everything stepped once a frame (Mario's walking)
 * keeps the clock's pace as the timed animations do (vi_aurora.c
 * portPacingFastBehind, GitHub #63). Not online (portStateSyncOn). */
#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <stdio.h>
#include <stdlib.h>
#include "port/platform.h"
#include "port/settings.h"
#include "port/gameplay.h"
#include "port/speed.h"
#include "port/replay.h"
#include "driver/seqdrv.h"
#include "port/battle_speed.h"
#include "port/statesync.h"
#include "port/rules.h" /* $TTYD_RULE_TRACE: the control's decisions */
#include "port/gameplus.h"
#include "port/scene_skip.h"
#include "port/minigame_assist.h"
#include "port/video_export.h"
#include "port/explore_aids.h" /* Quicker moments */

#define INTRO_SPEED 16

extern int gPortIntroFrames; /* gameplay_pc.c */

static int sHeld;   /* the control held (hold mode) */
static int sToggled; /* toggled on (toggle mode) */
static int sVsyncOff;
static int sReplaySpeed = 1;
static int sSkipMuted; /* a skipped scene's silence applied */

int portReplaySpeed(void) {
    return sReplaySpeed < 1 ? 1 : sReplaySpeed;
}

static int sPercent = 100; /* slow speed this frame */

/* slow speed as the settings say (100: off) */
static int slowWanted(void) {
    static const int* sChoice;
    static const int* sBattleOnly;
    if (sChoice == NULL) {
        sChoice = portSettingsFind("slow_speed"); /* 0 off, 1-5: 90 % down to 50 % */
        sBattleOnly = portSettingsFind("slow_speed_battle");
    }
    /* Minigame assists (port/include/port/minigame_assist.h): the minigame running now, slower; the slower of it and
     * Game speed wins */
    const int minigame = portMinigameSpeedPct();
    if (sChoice == NULL || *sChoice <= 0 || portStateSyncSharedBattle() || portStateSyncOn()) {
        return minigame; /* (online: as its text says, both games keep the same pace; the minigames' too) */
    }
    if (sBattleOnly != NULL && *sBattleOnly && seqGetSeq() != SEQ_BATTLE) {
        return minigame;
    }
    {
        const int slow = 100 - 10 * (*sChoice < 5 ? *sChoice : 5);
        return slow < minigame ? slow : minigame;
    }
}

int portSpeedPercent(void) {
    return sPercent;
}

void portSpeedControl(int down) {
    if (portSettings()->ffToggle) {
        if (down) {
            sToggled = !sToggled;
        }
    } else {
        sHeld = down;
    }
    /* ($TTYD_RULE_TRACE: "Fast-forward stays on" and "Fast-forward speed" as the control is pressed or let go;
     * a $TTYD_FAST run's virtual clock is never sped, so this is where their decision is seen) */
    portRuleTrace("ff_toggle", portSettings()->ffToggle, "the control %s: fast-forward %s", down ? "pressed" : "let go",
                  (portSettings()->ffToggle ? sToggled : sHeld) ? "on" : "off");
    if (down) {
        portRuleTrace("ff_speed", portSettings()->ffSpeed != 3, "the control pressed: %dx", portSettings()->ffSpeed);
    }
}

void portSpeedToggle(void) {
    if (portSettings()->ffToggle) {
        sToggled = !sToggled;
    } else {
        sHeld = !sHeld; /* (until the held control's next release) */
    }
}

int portSpeedActive(void) {
    return portClockSpeedPct() > 100;
}

void portSpeedFrame(void) {
    static int sFast = -1, sTest = -1;
    int speed = 1;
    if (sFast < 0) {
        sFast = getenv("TTYD_FAST") != NULL; /* tests: a virtual clock already */
    }
    sPercent = slowWanted();
    {
        static int sTold = 100; /* "[speed] slow speed N%" on each change */
        if (sPercent != sTold) {
            sTold = sPercent;
            printf("[speed] slow speed %d%%\n", sPercent);
        }
    }
    if (sFast || portLockstep()) {
        /* online co-op too: the other game can't run faster; a replay's
           playback can (its frames sooner, the game clock as it was) */
        sReplaySpeed = portReplayPlaying() && (portSettings()->ffToggle ? sToggled : sHeld) ? portSettings()->ffSpeed : 1;
        if (sReplaySpeed == 1) {
            sReplaySpeed = portStateSyncCatchUp(); /* (a shared battle joined under way, catching up) */
        }
        if (portVideoExporting()) {
            /* a replay saved as a video (port/include/port/video_export.h): as fast as the encoder takes the
             * frames, vsync off for it (nobody watches the picture under the export's progress) */
            sReplaySpeed = portVideoExportSpeed();
            if (!sVsyncOff) {
                sVsyncOff = 1;
                aurora_enable_vsync(0);
            }
        }
        return;
    }
    if (sTest < 0) {
        /* $TTYD_FF_TEST (tests): fast-forward held from the start */
        sTest = getenv("TTYD_FF_TEST") != NULL;
    }
    if (portStateSyncOn()) {
        /* Online (sync what matters): no fast-forward, as docs/STATE_SYNC.md says. Each game runs its own
         * world, so it couldn't put the games out of step, but a co-op host's faster world was everyone's
         * (the guests' characters are played in it) and a guest's ran ahead of the host's it follows */
        static int sTold;
        if ((sHeld || sToggled) && !sTold) {
            sTold = 1;
            printf("[speed] fast-forward: not while playing online\n");
            fflush(stdout);
        }
        sToggled = 0;
    } else if (sTest || (portSettings()->ffToggle ? sToggled : sHeld)) {
        speed = portSettings()->ffSpeed;
    }
    if (gPortIntroFrames > 0 && gPortSkipIntro && speed < INTRO_SPEED) {
        speed = INTRO_SPEED;
    }
    gPortIntroFrames = 0;
    speed *= 100;
    if (speed < portBattleSpeedPct()) {
        speed = portBattleSpeedPct();
    }
    if (speed < portSceneSpeedPct()) {
        speed = portSceneSpeedPct(); /* a boss's intro again after a Game Over (Skip repeated scenes) */
    }
    if (speed < portSceneSkipSpeedPct()) {
        speed = portSceneSkipSpeedPct(); /* a scene skipped (Skip any scene, port/scene_skip.h) */
    }
    if (speed < portQuickMomentsSpeedPct()) {
        speed = portQuickMomentsSpeedPct(); /* a chest, a Save Block, a pipe (Quicker moments, port/explore_aids.h) */
    }
    if (portSceneSkipMuted() != sSkipMuted) {
        sSkipMuted = portSceneSkipMuted();
        portSettingsApply(); /* (the master gain: silent while skipping, settings_aurora.c) */
    }
    if (speed > 100) {
        sPercent = 100; /* fast-forward and a faster battle win over slow speed */
    }
    portClockSetSpeedPct(speed);
    portClockSetPercent(sPercent);
    /* a faster battle's vsync off for all of it, not at each change of speed */
    if ((speed > 100 || portBattleSpeedOn()) != sVsyncOff) {
        sVsyncOff = speed > 100 || portBattleSpeedOn();
        aurora_enable_vsync(!sVsyncOff && portSettings()->vsync);
    }
}

/* The settings changed vsync: not while fast-forwarding. */
int portSpeedVsync(int vsync) {
    return vsync && !sVsyncOff;
}
