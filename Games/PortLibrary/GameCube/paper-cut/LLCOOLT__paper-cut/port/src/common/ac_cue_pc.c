/* Action Command cue (settings: ac_cue; port/include/port/ac_cue.h): when
 * to press A for the timed presses the game judges as a jump lands.
 *
 * Attacks: a timed-A command (ac_timing_a: Jump, the partners' stomps) is
 * judged (its result handler) a few frames after the attacker lands, from
 * the presses in the frames before (battleAcTimingA_GetSuccessFrame). Guards:
 * an enemy's jump onto Mario or the partner is judged as it hits
 * (BattleActionCommandCheckDefence), from the presses in the last 10-5
 * frames by difficulty. A unit's jump counts its frames down to the landing
 * (moveFrames), so when such a jump starts the judging frame is known: the
 * landing plus a lag, learned from the last judgement of that kind. The cue
 * aims at the middle of the window and gives a lead-in (a ring that closes
 * on it, port/settings/settings_ui.cpp), since a human needs one: a flash at
 * the window's start would come too late to react to.
 *
 * Other commands (gauges, the hammer's stars) show their own timing; for
 * them the haptics give a tick as they step on and a pulse where they
 * succeed (acHaptics). Enemies that don't jump at you can't be predicted
 * from a jump: their guards are learned instead, by attack, from the attack's
 * declaration to its hit (attackCue). */
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_unit.h"
#include "battle/ac/ac_table.h"
#include "battle/ac/ac_timing_a.h"
#include "icon_ids.h"
#include "mario/mariost.h"
#include "port/ac_cue.h"
#include "port/enemy_variant.h"
#include "port/labs.h"
#include "port/rules.h"
#include "port/dojo.h"
#include "port/gameplus.h"
#include "port/settings.h"
#include "port/statesync.h"
#include <dolphin/vi.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int gPortAcCue = 0;
int gPortAcCueState = 0;
int gPortAcCueLead = 0;
void (*gPortHapticsCue)(int port, int kind) = NULL;
int gPortHapticsTriggers[4];
unsigned gPortHapticsTriggersAt;
int gPortAcCueToJudge = -1;
int gPortAcCueWindow = 0;
int gPortAcCueKind = 0; /* the judgement coming: 1 a timed A, 2 a guard (the dojo's bar) */
int gPortAcZone = 0;
unsigned gPortAcZoneAt;
int gPortAcCueShape = 0;
int gPortAcCueOnGameA = 0; /* the cue's ring drawn on the game's own A (a declared press, portAcCueTimedPress) */
unsigned gPortAcCueBattle = 0;

/* Shape cues (Accessibility): a gauge in its zone said for the cue's star (settings_ui.cpp) */
static int shapeCues(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("shape_cues", 0, 0, 1);
    }
    return *sOn && portLabOn("shape_cues");
}

int portAcCueIcon(int which) {
    return which == PORT_AC_ICON_SHIELD ? ICON_165 : ICON_1B2;
}

static void zoneSaid(int zone) {
    gPortAcZone = zone;
    gPortAcZoneAt = VIGetRetraceCount();
}

s32 battleAcTimingA_GetSuccessFrame(BattleWork* work);
s32 battleAcResult_TimingA(BattleWork* work);
s32 battleAcMain_GaugeTiming(BattleWork* work);
s32 battleAcMain_PowerGauge(BattleWork* work);
s32 battleAcMain_GaugeTiming2(BattleWork* work);
s32 battleAcMain_AirGauge(BattleWork* work);
s32 battleAcMain_PowerGaugeLv2(BattleWork* work);
s32 battleAcMain_Repeatedly(BattleWork* work);
s32 battleAcMain_RepeatedlyLv(BattleWork* work);
s32 battleAcMain_ShotTarget(BattleWork* work);
s32 battleAcMain_StickKeepLeft(BattleWork* work);

#define LEAD_IN 24 /* frames of ring before the ideal press */

static BattleUnit* sJumpUnit; /* the unit whose jump started last */
static int sKind;             /* its landing will be judged: 1 attack, 2 guard */
static int sWindow;           /* that judgement's window, frames */
static u32 sLanded;           /* retrace of the landing (0: not yet) */
static int sLag[3] = {0, 4, 4}; /* judgement after the landing, by kind (learned; these as measured on US) */
/* the same by the jumper's unit kind, once seen (+1; 0 not yet): a Goomba's
 * stomp is judged as it lands, a Spiky Goomba's 4 frames after. Those two are
 * known from the start (measured on US): the first guard against either was
 * cued from the default (or from whichever kind came first), 4 frames off,
 * and a test's timed guard (an online guest's TTYD_P1_PRESS=a@ac, b@ac~2)
 * pressed after the hit or too early for a Superguard's 3 frames */
#define LAG_KEY 32 /* (a lag kept as lag + LAG_KEY: 0 not yet, and a guard judged before the landing, a PM64 enemy's
                      drawn body touching first (gPortAcCueJudgeBack), negative) */
static s8 sLagOf[3][256] = {[2] = {[UNIT_GOOMBA] = 0 + LAG_KEY, [UNIT_SPIKY_GOOMBA] = 4 + LAG_KEY}};
static s8 sLagOfPm64[3][64]; /* (the same for a PM64 enemy in a TTYD one's place, by the PM64 enemy: its drawn body
                                 lands when it lands, not when the host's model would) */
static s8* lagSlot(int kind, const BattleUnit* u) {
    const PortEnemyVariant* v = portEnemyVariantOf(u);
    return v != NULL && v->pm64 > 0 ? &sLagOfPm64[kind][v->pm64 & 63] : &sLagOf[kind][u->currentKind & 0xFF];
}
int gPortAcCueJudgeBack; /* the judgement being made counts as this many frames earlier (battle_ac.c: a PM64 enemy's
                            guard read from its visible contact, port/include/port/pm64_foes.h) */
static int sTest = -1;
static BattleUnit* sDoneUnit; /* judged last: its bounce away is no new attack */
static u32 sDoneUntil;
static BattleUnit* sGuarder;  /* a guard's: the unit landed on */
static u32 sJudgeAt;          /* a declared timed press (portAcCueTimedPress): its judgement's retrace, 0 none */
static int sForced;           /* that press's ring shown with the cue setting off (no landing to read it from) */
static int sCued;             /* this judgement's haptic pulse given */
static u32 sCuedAt;           /* its retrace, for the log */
static int* sHaptics;         /* the setting (port/settings/features/haptics.cpp) */
static int sHapticsLog = -1;

static int testing(void) {
    if (sTest < 0) {
        sTest = getenv("TTYD_AC_CUE_PRESS") != NULL; /* tests: on, and logged */
    }
    return sTest;
}

/* Controller haptics: on, and logged ($TTYD_HAPTICS_LOG, or the cue's tests) */
static int hapticsOn(void) {
    if (sHaptics == NULL) {
        sHaptics = portSettingsDeclare("controller_haptics", 1, 0, 1);
    }
    return *sHaptics;
}

static int hapticsLog(void) {
    if (sHapticsLog < 0) {
        sHapticsLog = getenv("TTYD_HAPTICS_LOG") != NULL || getenv("TTYD_HAPTICS_PRESS") != NULL;
    }
    return sHapticsLog;
}

/* the controller on this machine of player 0 (Mario's) or 1 (the second
 * player's). A shared battle online (sync what matters): player n is the
 * battle's controller n, this game's own its port 0 and the others' felt
 * over there (-1; a watcher's none). */
static int localPort(int player) {
    if (portStateSyncSharedBattle()) {
        return player == portStateSyncBattleSelf() ? 0 : -1;
    }
    return player;
}

/* A pulse on the controller of the player who presses for presser's attack
 * (guard 0) or guard (guard 1), as the game's own rumble allows (its Rumble
 * option, and not over a rumble it is giving). Output only. */
static void hapticsPulse(int kind, BattleUnit* presser, int guard, const char* what) {
    const int player = portSecondPlayerPlayerFor(presser, guard);
    const int port = localPort(player);
    const int allowed = gp != NULL && gp->rumbleEnabled && port >= 0 && gp->rumbleStatus[port] != 1;
    if (!hapticsOn()) {
        return; /* (the commands followed for a timed test press only: portPressCueWanted) */
    }
    if (hapticsLog()) {
        printf("[haptics] retrace %u: %s, player %d, port %d%s\n", (unsigned)VIGetRetraceCount(), what, player, port,
               allowed ? "" : " (no rumble: the game's option, its own rumble, or the other machine's)");
        fflush(stdout);
    }
    if (allowed && gPortHapticsCue != NULL) {
        gPortHapticsCue(port, kind);
    }
}

/* A timed press's window opens next frame (toJudge == the window: the press
 * read next frame is the first the judgement counts): a pulse on the
 * presser's controller, as the game's own rumble allows (its Rumble option,
 * and not over a rumble it is giving). Output only. */
static void hapticsFire(int kind, BattleUnit* presser, int toJudge) {
    const int player = portSecondPlayerPlayerFor(presser, kind == PORT_HAPTICS_GUARD);
    const int port = localPort(player);
    const int allowed = gp != NULL && gp->rumbleEnabled && port >= 0 && gp->rumbleStatus[port] != 1;
    sCued = 1;
    sCuedAt = VIGetRetraceCount();
    if (hapticsLog()) {
        printf("[haptics] retrace %u: %s cue, its %d-frame window opens next frame (judged in %d), player %d, "
               "port %d%s\n",
               (unsigned)sCuedAt, kind == PORT_HAPTICS_ATTACK ? "attack" : "guard", sWindow, toJudge, player, port,
               allowed ? "" : " (no rumble: the game's option, its own rumble, or the other machine's)");
        fflush(stdout);
    }
    if (allowed && gPortHapticsCue != NULL) {
        gPortHapticsCue(port, kind);
    }
}

int portPressCueButtons(unsigned* hold, unsigned* tap) {
    /* (ac_power_gauge.c's and ac_gauge_timing.c's set-up: params[0] picks the buttons, as BattlePad bits, the
       pad's own; the stick-held kinds are not these) */
    const BattleWork* wp = _battleWorkPointer;
    const BattleActions* ac = wp != NULL ? &wp->actionCommands : NULL;
    *hold = *tap = 0;
    if (ac == NULL || ac->maincb == NULL || ac->acUnit == NULL || ac->acUnit->alliance != 0 || ac->acState < 99 ||
        ac->acState > 1002) {
        return 0;
    }
    if (ac->maincb == battleAcMain_PowerGauge) {
        switch (ac->params[0]) {
            case 2: *hold = 0x100; break; /* Bobbery's Bomb: A */
            case 3: *hold = 0x20; break;  /* Yoshi's Gulp: R */
            case 0: *tap = 0x60; break;
            default: *tap = 0x100; break; /* Ms. Mowz's Kiss Thief: A */
        }
    } else if (ac->maincb == battleAcMain_GaugeTiming && ac->params[0] != 2) {
        *tap = ac->params[0] == 0 ? 0x20 : 0x100;
    }
    return *hold != 0 || *tap != 0;
}

u32 battleAcButtonDownNext(BattleWork* work); /* ac_button_down.c */
unsigned portPressCueShown(void) {
    /* (ac_button_down.c: the button the row wants next, as pad bits: a test pressing the buttons shown at a person's
       pace, "shown+mash4": Sushie's Tidal Wave) */
    BattleWork* wp = _battleWorkPointer;
    const BattleActions* ac = wp != NULL ? &wp->actionCommands : NULL;
    if (ac == NULL || ac->maincb != battleAcMain_ButtonDown || ac->acUnit == NULL || ac->acUnit->alliance != 0 ||
        ac->acState < 1000 || ac->acState > 1002) {
        return 0;
    }
    return (unsigned)battleAcButtonDownNext(wp);
}

unsigned portPressCueMash(void) {
    /* (ac_air_gauge.c: Gale Force's gauge rises while A is held after a new press; the hands' held stick did
       nothing for it, so the gust never blew a Bristle away: storyhands_46) */
    const BattleWork* wp = _battleWorkPointer;
    const BattleActions* ac = wp != NULL ? &wp->actionCommands : NULL;
    if (ac == NULL || ac->maincb != battleAcMain_AirGauge || ac->acUnit == NULL || ac->acUnit->alliance != 0 ||
        ac->acState < 99 || ac->acState > 1002) {
        return 0;
    }
    return 0x100; /* (A, as BattlePad bits) */
}

int portPressCueStick(int* sx, int* sy) {
    /* (ac_shot_target.c: the cursor (work 0x14) moves stickX / 10 a frame, plus its own drift, and the command is
       a success when it ends within 28 of the hit point (work 0x8). The hands' held stick left took it off the
       target every time: Body Slam never landed, storyhands_30's Yux was never hit) */
    const BattleWork* wp = _battleWorkPointer;
    const BattleActions* ac = wp != NULL ? &wp->actionCommands : NULL;
    f32 dx, dy;
    *sx = *sy = 0;
    if (ac == NULL || ac->maincb != battleAcMain_ShotTarget || ac->acUnit == NULL || ac->acUnit->alliance != 0 ||
        ac->acState < 99 || ac->acState > 1002) {
        return 0;
    }
    dx = *(const f32*)((const u8*)ac->work + 0x8) - *(const f32*)((const u8*)ac->work + 0x14);
    dy = *(const f32*)((const u8*)ac->work + 0xC) - *(const f32*)((const u8*)ac->work + 0x18);
    /* (ten a unit, and past the pad's dead zone; nothing within 2 of it) */
    *sx = dx > 2.0f ? (int)(dx * 10.0f) + 20 : dx < -2.0f ? (int)(dx * 10.0f) - 20 : 0;
    *sy = dy > 2.0f ? (int)(dy * 10.0f) + 20 : dy < -2.0f ? (int)(dy * 10.0f) - 20 : 0;
    *sx = *sx > 127 ? 127 : *sx < -127 ? -127 : *sx;
    *sy = *sy > 127 ? 127 : *sy < -127 ? -127 : *sy;
    return 1;
}

/* The triggers the running command holds (Koops's Shell Toss style gauges,
 * held with R, or L and R), for the DualSense's resistance on them */
static void hapticsTriggers(BattleWork* wp) {
    BattleActions* ac = &wp->actionCommands;
    int mask = 0, port, i;
    if (hapticsOn() && ac->maincb != NULL && ac->acUnit != NULL && ac->acUnit->alliance == 0 && ac->acState != 0) {
        if (ac->maincb == battleAcMain_GaugeTiming && ac->params[0] == 0) {
            mask = 2;
        } else if (ac->maincb == battleAcMain_PowerGauge && ac->params[0] == 0) {
            mask = 3;
        } else if (ac->maincb == battleAcMain_PowerGauge && ac->params[0] == 3) {
            mask = 2;
        }
    }
    port = mask != 0 ? localPort(portSecondPlayerPlayerFor(ac->acUnit, 0)) : -1;
    for (i = 0; i < 4; i++) {
        const int m = i == port ? mask : 0;
        if (m != gPortHapticsTriggers[i] && hapticsLog()) {
            printf("[haptics] retrace %u: port %d triggers %s\n", (unsigned)VIGetRetraceCount(), i,
                   m == 0 ? "free" : m == 2 ? "R resists" : "L and R resist");
            fflush(stdout);
        }
        gPortHapticsTriggers[i] = m;
    }
    gPortHapticsTriggersAt = VIGetRetraceCount();
}

void portAcCueJump(void* unit) {
    if (testing() || hapticsLog()) {
        BattleUnit* u = (BattleUnit*)unit;
        printf("[accue] retrace %u: jump of unit %d (alliance %d, kind %d) to %.0f %.0f %.0f in %d frames\n",
               (unsigned)VIGetRetraceCount(), (int)u->unitId, (int)u->alliance, (int)u->currentKind,
               u->moveTargetPos.x, u->moveTargetPos.y, u->moveTargetPos.z, (int)u->moveFrames);
        fflush(stdout);
    }
    if (sKind == 1 && sJumpUnit != NULL && (sJumpUnit != (BattleUnit*)unit || sJudgeAt != 0)) {
        return; /* an attack being judged keeps the cue (the target's reaction hops) */
    }
    sJumpUnit = (BattleUnit*)unit;
    sKind = 0;
    sLanded = 0;
    sCued = 0;
}

/* a jump's landing on Mario or the partner (not back home, nor in front):
 * the one landed on */
static BattleUnit* landsOnPlayer(BattleWork* wp, BattleUnit* jumper) {
    BattleUnit* units[2];
    int i;
    units[0] = BattleGetMarioPtr(wp);
    units[1] = BattleGetPartyPtr(wp);
    for (i = 0; i < 2; i++) {
        f32 x, y, z, dx, dz;
        if (units[i] == NULL) {
            continue;
        }
        BtlUnit_GetPos(units[i], &x, &y, &z);
        dx = jumper->moveTargetPos.x - x;
        dz = jumper->moveTargetPos.z - z;
        if (dx * dx + dz * dz < 25.0f * 25.0f) {
            return units[i];
        }
    }
    return NULL;
}

/* the guard's window, as BattleActionCommandCheckDefence judges it: the
 * guarding unit's Simplifiers and Unsimplifiers, Accessibility's wider windows */
static int guardWindow(BattleUnit* guarder) {
    static const u8 normal[7] = {10, 9, 8, 8, 7, 6, 5};
    int diff = 3, w, superguard = 0;
    if (guarder != NULL) {
        diff += guarder->badgesEquipped.Unsimplifier - guarder->badgesEquipped.Simplifier;
    }
    w = normal[diff < 0 ? 0 : diff > 6 ? 6 : diff];
    portDojoAssistGuard(&w, &superguard); /* Accessibility's guard assist, either kind */
    return w;
}

/* ---- Gauge and stick commands: a tick as they step on, a pulse where they
 * succeed. Read from the running command's own work (the layouts of the
 * ac_*.c files' structs, which keep their work in BattleActions.work). */

static BattleACMainCallback sAcMain; /* the command these are for */
static int sAcFresh;                 /* its first frame: what it starts in is no event */
static int sAcIn;                    /* in its success zone last frame */
static int sAcPeak;                  /* the highest step or level reached */
static u8 sAcTargetIn[8];            /* Mini-Egg: in each target's reach last frame */

#define AC_WORK_F(ac, off) (*(f32*)((u8*)(ac)->work + (off)))
#define AC_WORK_S32(ac, off) (*(s32*)((u8*)(ac)->work + (off)))
#define AC_WORK_S8(ac, off) (*(s8*)((u8*)(ac)->work + (off)))

/* the level a gauge at g has reached against thresholds t[0..n-1] */
static int levelOf(f32 g, const s32* t, int n) {
    int level = 0;
    while (level < n && g >= (f32)t[level]) {
        level++;
    }
    return level;
}

/* zone: in the success zone now (a pulse on entering it); level: a new peak
 * is a tick, or a pulse at top (> 0) and above */
static void acEvent(BattleActions* ac, int zone, int level, int top, const char* name) {
    zoneSaid(zone || (top > 0 && level >= top));
    if ((zone || (top > 0 && level >= top)) && portPressCueWanted()) {
        /* (a gauge's top too: the Hammer's last light, Gale Force's top level, where a held stick is let go;
           a test's KEYS@acstart..zone held the Hammer's stick past it, and the swing failed) */
        const int port = localPort(portSecondPlayerPlayerFor(ac->acUnit, 0));
        portPressCue(port, PORT_PRESS_CUE_ZONE, 0); /* (a test's press timed to it: input_pc.c) */
    }
    if (sAcFresh) {
        sAcIn = zone;
        sAcPeak = level;
        sAcFresh = 0;
        return;
    }
    if (zone && !sAcIn) {
        hapticsPulse(PORT_HAPTICS_ZONE, ac->acUnit, 0, name);
    }
    sAcIn = zone;
    if (level > sAcPeak) {
        sAcPeak = level;
        if (!zone) {
            hapticsPulse(top > 0 && level >= top ? PORT_HAPTICS_ZONE : PORT_HAPTICS_TICK, ac->acUnit, 0, name);
        }
    }
}

static void acHaptics(BattleWork* wp) {
    BattleActions* ac = &wp->actionCommands;
    zoneSaid(0); /* (said again below while a command is in its zone) */
    if ((!hapticsOn() && !portPressCueWanted() && !shapeCues()) || ac->maincb == NULL || ac->acUnit == NULL ||
        ac->acUnit->alliance != 0) {
        sAcMain = NULL;
        return;
    }
    if (ac->maincb != sAcMain || ac->acState < 100) {
        sAcMain = ac->maincb;
        sAcFresh = 1;
        memset(sAcTargetIn, 0, sizeof(sAcTargetIn));
        if (ac->acState < 100) {
            return;
        }
    }
    if (ac->acState > 1002 || ac->acUnit->badgesEquipped.AutoCommand) {
        return; /* done, or playing itself */
    }
    if (portPressCueWanted()) {
        /* running, for a test's press timed to it (input_pc.c) */
        portPressCue(localPort(portSecondPlayerPlayerFor(ac->acUnit, 0)), PORT_PRESS_CUE_START, 0);
    }
    if (ac->maincb == battleAcMain_GaugeTiming) {
        /* Shell Toss, Power Shell: stop the marker within 12 of the middle
         * (mode 0) or at params[3] and above (mode 1) */
        const f32 g = AC_WORK_F(ac, 0x4);
        const int zone = ac->params[2] == 1 ? g >= (f32)ac->params[3] : (g - 50.0f <= 12.0f && 50.0f - g <= 12.0f);
        acEvent(ac, zone, 0, 0, "gauge: in the zone");
    } else if (ac->maincb == battleAcMain_PowerGauge) {
        /* Bomb, Gulp, Kiss Thief: at params[4] and above */
        acEvent(ac, AC_WORK_F(ac, 0x4) >= (f32)ac->params[4], 0, 0, "power gauge: far enough");
    } else if (ac->maincb == battleAcMain_GaugeTiming2) {
        /* Mini-Egg: the bar within 6 of a target not scored yet */
        const f32 cursor = AC_WORK_F(ac, 0x4);
        const int n = ac->params[2] < 0 ? 0 : ac->params[2] > 8 ? 8 : ac->params[2];
        int i;
        for (i = 0; i < n; i++) {
            const f32 d = cursor - AC_WORK_F(ac, 0x18 + 4 * i);
            const int in = AC_WORK_S8(ac, 0x38 + i) == 0 && d <= 6.0f && d >= -6.0f;
            if (in && !sAcTargetIn[i] && !sAcFresh) {
                hapticsPulse(PORT_HAPTICS_ZONE, ac->acUnit, 0, "gauge: at a target");
            }
            if (in) {
                zoneSaid(1);
                if (!sAcTargetIn[i] && portPressCueWanted()) {
                    /* (a test's press as each light comes on, A@zone: the PM64 three-chances moves, Mini-Egg) */
                    portPressCue(localPort(portSecondPlayerPlayerFor(ac->acUnit, 0)), PORT_PRESS_CUE_ZONE, 0);
                }
            }
            sAcTargetIn[i] = (u8)in;
        }
        sAcFresh = 0;
    } else if (ac->maincb == battleAcMain_AirGauge) {
        /* Gale Force: levels against params[3..], params[2] of them */
        const int n = ac->params[2] - 1 < 0 ? 0 : ac->params[2] - 1 > 4 ? 4 : ac->params[2] - 1;
        acEvent(ac, 0, levelOf(AC_WORK_F(ac, 0x4), &ac->params[3], n), n, "air gauge: a level up");
    } else if (ac->maincb == battleAcMain_PowerGaugeLv2) {
        /* Lip Lock: the level in outputParams[0]; success from params[4] */
        acEvent(ac, 0, ac->outputParams[0], ac->params[4], "power gauge: a level up");
    } else if (ac->maincb == battleAcMain_Repeatedly) {
        /* running away, Rally Wink: the gauge at the moving mark; a tick when full */
        const f32 g = AC_WORK_F(ac, 0x18), mark = AC_WORK_F(ac, 0x10);
        acEvent(ac, mark > 0.0f && g >= mark, g >= 100.0f ? 1 : 0, 0, "mash gauge: at the mark");
    } else if (ac->maincb == battleAcMain_RepeatedlyLv) {
        /* Shell Slam, Ground Pound, Bob-ombast...: the gauge (outputParams[1])
         * at params[6]; a tick when full */
        const int g = ac->outputParams[1];
        acEvent(ac, ac->params[6] > 0 && g >= ac->params[6], g >= 100 ? 1 : 0, 0, "mash gauge: far enough");
    } else if (ac->maincb == battleAcMain_ShotTarget) {
        /* Body Slam: the stick has the cursor on the target */
        acEvent(ac, AC_WORK_S32(ac, 0x20) != 0, 0, 0, "aim: on the target");
    } else if (ac->maincb == battleAcMain_StickKeepLeft) {
        /* the Hammer: a tick as each light comes on (outputParams[1]), the
         * pulse at the last, big one: let go now */
        acEvent(ac, 0, ac->outputParams[1], ac->params[0] > 0 ? ac->params[0] : 0, "stick: a light");
    } else {
        sAcFresh = 0;
    }
}

/* ---- Guards against attacks that aren't jumps: learned per attack (the
 * place in the script that declares it, the attacker's kind and where it
 * stands) as the frames from the declaration to the hit. Once two of the
 * same attack took the same time (to a frame), the next is cued. */

typedef struct AttackTiming {
    const void* where;
    s16 kind;
    s16 x;
    s16 lag[2]; /* the last two, newest first (-1: not yet) */
} AttackTiming;
static AttackTiming sAtkTable[64];
static int sAtkNext;
static AttackTiming* sAtk; /* the attack running (NULL: none) */
static u32 sAtkAt;         /* its declaration's retrace */
static BattleUnit* sAtkTarget;
static int sAtkCued;

/* a unit kept here still one of the battle's (not one freed as the last battle ended, or removed since) */
static int liveUnit(const BattleWork* wp, const BattleUnit* u) {
    int i;
    if (wp == NULL || u == NULL) {
        return 0;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        if (wp->units[i] == u) {
            return 1;
        }
    }
    return 0;
}

static void forgetUnits(void) {
    sJumpUnit = NULL;
    sKind = 0;
    sJudgeAt = 0;
    sForced = 0;
    sLanded = 0;
    sDoneUnit = NULL;
    sGuarder = NULL;
    sAtk = NULL;
    sAtkTarget = NULL;
}

/* a save state or rewind put back (savestate_aurora.c): the units kept here were the other moment's */
void portAcCueStateLoaded(void) {
    forgetUnits();
}

#define ATK_TABLE_N ((int)(sizeof(sAtkTable) / sizeof(sAtkTable[0])))

void portAcCueAttack(void* attacker, void* target, const void* where) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* a = (BattleUnit*)attacker;
    BattleUnit* t = (BattleUnit*)target;
    AttackTiming* e = NULL;
    s16 x;
    int i;
    if (a == NULL || t == NULL || wp == NULL || a->alliance == 0 ||
        (t != BattleGetMarioPtr(wp) && t != BattleGetPartyPtr(wp))) {
        return;
    }
    x = (s16)((s32)a->homePosition.x / 8);
    for (i = 0; i < ATK_TABLE_N; i++) {
        AttackTiming* c = &sAtkTable[i];
        if (c->where == where && c->kind == (s16)a->currentKind && c->x == x) {
            e = c;
            break;
        }
    }
    if (e == NULL) {
        e = &sAtkTable[sAtkNext];
        sAtkNext = (sAtkNext + 1) % ATK_TABLE_N;
        e->where = where;
        e->kind = (s16)a->currentKind;
        e->x = x;
        e->lag[0] = e->lag[1] = -1;
    }
    sAtk = e;
    sAtkAt = VIGetRetraceCount();
    sAtkTarget = t;
    sAtkCued = 0;
    if (hapticsLog()) {
        printf("[haptics] retrace %u: attack of kind %d on unit %d declared; learned %d, %d frames to the hit\n",
               (unsigned)sAtkAt, (int)a->currentKind, (int)t->unitId, e->lag[0], e->lag[1]);
        fflush(stdout);
    }
}

/* the unit an enemy's declared attack is aimed at, until its first hit is
 * judged (NULL: none): the remake guard stances (field_remake_pc.c) */
void* portAcCueDefender(void) {
    if (sAtk == NULL || (int)(VIGetRetraceCount() - sAtkAt) > 1200 || !liveUnit(_battleWorkPointer, sAtkTarget)) {
        return NULL;
    }
    return sAtkTarget;
}

static void attackJudged(void) {
    if (sAtk != NULL) {
        const int lag = (int)(VIGetRetraceCount() - sAtkAt) - gPortAcCueJudgeBack;
        if (lag > 0 && lag < 0x7FFF) {
            sAtk->lag[1] = sAtk->lag[0];
            sAtk->lag[0] = (s16)lag;
        }
        sAtk = NULL; /* the first hit only */
    }
}

static void attackCue(void) {
    int toJudge, d;
    if (sAtk == NULL) {
        return;
    }
    toJudge = sAtk->lag[0] - (int)(VIGetRetraceCount() - sAtkAt);
    if ((int)(VIGetRetraceCount() - sAtkAt) > 1200) {
        sAtk = NULL; /* never hit (it missed, or was no attack on us after all) */
        return;
    }
    d = sAtk->lag[0] - sAtk->lag[1];
    if (sAtkCued || sAtk->lag[0] <= 0 || sAtk->lag[1] <= 0 || d > 1 || d < -1) {
        return;
    }
    if (sKind == 2 || (sCued && VIGetRetraceCount() - sCuedAt < 30)) {
        return; /* a jump's guard: cued from the jump */
    }
    if (toJudge >= 0 && toJudge <= guardWindow(sAtkTarget)) {
        sAtkCued = 1;
        hapticsPulse(PORT_HAPTICS_GUARD, sAtkTarget, 1, "guard cue (an attack learned)");
    }
}

void portAcCueJudged(int kind, int result) {
    if (kind == sKind && sLanded != 0 && sJudgeAt == 0) {
        /* learn when this kind is judged after a landing */
        const int lag = (int)(VIGetRetraceCount() - sLanded) - gPortAcCueJudgeBack;
        if (lag >= -LAG_KEY + 1 && lag < 30) {
            if (gPortAcCueJudgeBack == 0) {
                sLag[kind] = lag; /* (the kinds' default: TTYD's own enemies) */
            }
            if (sJumpUnit != NULL) {
                *lagSlot(kind, sJumpUnit) = (s8)(lag + LAG_KEY);
            }
        }
    }
    if (testing()) {
        printf("[accue] retrace %u: %s verdict %d (%s)\n", (unsigned)VIGetRetraceCount(), kind == 1 ? "timed-A" : "guard",
               result, kind == 1 ? "3 = in time" : "4 guard, 5 superguard");
        fflush(stdout);
    }
    if (hapticsLog()) {
        if (kind == sKind && sCued) {
            printf("[haptics] retrace %u: %s judged, verdict %d; the cue came %d frames before (window %d)\n",
                   (unsigned)VIGetRetraceCount(), kind == 1 ? "attack" : "guard", result,
                   (int)(VIGetRetraceCount() - sCuedAt), sWindow);
        } else {
            printf("[haptics] retrace %u: %s judged, verdict %d, with no cue\n", (unsigned)VIGetRetraceCount(),
                   kind == 1 ? "attack" : "guard", result);
        }
        fflush(stdout);
    }
    if (kind == 2) {
        attackJudged();
    }
    if (kind == sKind) {
        sDoneUnit = sJumpUnit;
        sDoneUntil = VIGetRetraceCount() + 60;
        sJumpUnit = NULL;
        sKind = 0;
        sJudgeAt = 0;
        sForced = 0;
    }
}

/* A timed press with no jump to read it from (port/include/port/ac_cue.h): the cue, its shape, haptics and a
 * test's timed press follow it as a jump's landing, judged toJudge frames from now with a window of window. */
void portAcCueTimedPress(void* unit, int toJudge, int window, int forced) {
    if (unit == NULL || toJudge < 0) {
        return;
    }
    sJumpUnit = (BattleUnit*)unit;
    sKind = 1;
    sWindow = window;
    sLanded = VIGetRetraceCount();
    sJudgeAt = VIGetRetraceCount() + (u32)toJudge;
    sForced = forced;
    sCued = 0;
    if (testing() || hapticsLog()) {
        printf("[accue] retrace %u: timed press of unit %d declared, judged in %d frames (window %d)%s\n",
               (unsigned)VIGetRetraceCount(), (int)sJumpUnit->unitId, toJudge, window, forced ? ", ring shown" : "");
        fflush(stdout);
    }
}

void portAcCueUpdate(BattleWork* wp) {
    static const BattleWork* sBattle;
    static u32 sSeenAt;
    BattleActions* ac = &wp->actionCommands;
    BattleUnit* j;
    int state = 0, lead = 0;
    /* a new battle (or one after a gap: its units are new ones, maybe at the old ones' addresses) */
    if (wp != sBattle || (u32)(VIGetRetraceCount() - sSeenAt) > 120) {
        sBattle = wp;
        gPortAcCueBattle++;
        forgetUnits();
    }
    sSeenAt = VIGetRetraceCount();
    if (sJumpUnit != NULL && !liveUnit(wp, sJumpUnit)) {
        sJumpUnit = NULL;
        sKind = 0;
        sJudgeAt = 0;
        sForced = 0;
    }
    if (sDoneUnit != NULL && !liveUnit(wp, sDoneUnit)) {
        sDoneUnit = NULL;
    }
    if (sGuarder != NULL && !liveUnit(wp, sGuarder)) {
        sGuarder = NULL;
        if (sKind == 2) {
            sJumpUnit = NULL;
            sKind = 0;
        }
    }
    if (sAtkTarget != NULL && !liveUnit(wp, sAtkTarget)) {
        sAtk = NULL;
        sAtkTarget = NULL;
    }
    j = sJumpUnit;
    {
        /* $TTYD_AC_CUE_SHOW=<lead> (tests): the cue held on screen at that lead */
        const char* show = getenv("TTYD_AC_CUE_SHOW");
        if (show != NULL) {
            gPortAcCueState = 1;
            gPortAcCueLead = atoi(show);
            return;
        }
    }
    hapticsTriggers(wp);
    acHaptics(wp);
    if (hapticsOn()) {
        attackCue();
    }
    gPortAcCueToJudge = -1;
    gPortAcCueKind = 0;
    if ((!gPortAcCue && !sForced && !testing() && !hapticsOn() && !portDojoWanted() && !portPressCueWanted() &&
         !shapeCues()) ||
        j == NULL) {
        gPortAcCueState = 0;
        gPortAcCueShape = 0;
        gPortAcCueOnGameA = 0;
        return;
    }
    if (sKind == 0 && sLanded == 0 && j->moveFrames > 0) {
        if (ac->resultcb == battleAcResult_TimingA && ac->acState == 100 && ac->acUnit == j) {
            sKind = 1;
            sWindow = battleAcTimingA_GetSuccessFrame(wp);
            sCued = 0;
        } else if (ac->maincb == NULL && j != BattleGetMarioPtr(wp) && j != BattleGetPartyPtr(wp) &&
                   !(j == sDoneUnit && (s32)(VIGetRetraceCount() - sDoneUntil) < 0) &&
                   (sGuarder = landsOnPlayer(wp, j)) != NULL) {
            sKind = 2;
            sWindow = guardWindow(sGuarder);
            sCued = 0;
        }
    }
    if (sKind != 0) {
        /* frames until the judgement, then until the ideal press (the
         * window's middle, before it) */
        const int known = *lagSlot(sKind, j);
        const int lag = known > 0 ? known - LAG_KEY : sLag[sKind];
        const int toJudge = sJudgeAt != 0  ? (int)(sJudgeAt - VIGetRetraceCount())
                            : sLanded == 0 ? j->moveFrames + lag
                                           : lag - (int)(VIGetRetraceCount() - sLanded);
        lead = toJudge - sWindow / 2;
        if (lead <= LEAD_IN && toJudge >= 0) {
            state = sKind;
        }
        gPortAcCueToJudge = toJudge >= 0 ? toJudge : -1;
        gPortAcCueWindow = sWindow;
        if (toJudge >= 0 && portPressCueWanted()) {
            /* a test's press timed to it (input_pc.c): the presser's port, the window's middle as
               $TTYD_AC_CUE_PRESS presses it (lead <= 0 seen: pressed on the next read) */
            const int port = localPort(portSecondPlayerPlayerFor(sKind == 1 ? j : sGuarder, sKind == 2));
            portPressCue(port, PORT_PRESS_CUE_AC, lead + 1);
        }
        gPortAcCueKind = sKind;
        portRulesAcWindow(j, sKind, toJudge, sWindow); /* rules_pc.c: the Spring Jump cue */
        if (hapticsOn() && !sCued && toJudge >= 0 && toJudge <= sWindow) {
            hapticsFire(sKind, sKind == 1 ? j : sGuarder, toJudge);
        }
        if (toJudge < -10) {
            sJumpUnit = NULL; /* never judged (missed, cancelled) */
            sKind = 0;
            sJudgeAt = 0;
            sForced = 0;
        }
    }
    if (sLanded == 0 && j->moveFrames <= 0) {
        sLanded = VIGetRetraceCount();
    }
    /* shape cues draw their shield and star from it with the cue itself off */
    gPortAcCueShape = shapeCues() ? state : 0;
    if (!gPortAcCue && !sForced && !testing()) {
        state = 0; /* haptics or shape cues alone: no ring on screen */
    }
    if (testing() && state != gPortAcCueState) {
        printf("[accue] retrace %u: cue %d (lead %d)\n", (unsigned)VIGetRetraceCount(), state, lead);
        fflush(stdout);
    }
    gPortAcCueState = state;
    gPortAcCueLead = lead;
    gPortAcCueOnGameA = sJudgeAt != 0 && state == 1;
}
