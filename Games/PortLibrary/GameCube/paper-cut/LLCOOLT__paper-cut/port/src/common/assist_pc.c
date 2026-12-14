/* Hold instead of mashing (port/include/port/assist.h): the mash action
 * commands say which buttons they count presses of (portMashWanted, during
 * the game's frame); at the next read of the controllers (DEMOPad.c), each of
 * those buttons a player holds is pressed for 2 frames and let go for 3: 12
 * presses a second at 60 Hz, a good masher's pace, a little under the most.
 * The game's frames, not the wall clock: the same with slow speed. On the
 * local controllers before online co-op's exchange, so both games see the
 * same presses. $TTYD_SET_hold_to_mash=1 for tests. Hold or toggle below. */
#include "port/assist.h"
#include "port/ac_cue.h"
#include "port/labs.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_unit.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "party.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "port/discover.h"
#include "port/fire_breath.h"
#include "port/menu_buttons.h"
#include "port/ui_kit.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/bindings.h"
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MASH_PERIOD 5 /* frames */
#define MASH_DOWN 2   /* of them held */
#define MASH_GRACE 3  /* frames a mask stays wanted after the command last said so */
#define MASH_BUTTONS                                                                                                   \
    (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_TRIGGER_Z | PAD_TRIGGER_L | PAD_TRIGGER_R)

static unsigned int sWanted; /* said during this frame */
static unsigned int sMask;   /* the buttons mashed for the player now */
static int sGrace;
static int sPresses; /* made for the player in this command */
static int sHeld[PAD_MAX_CONTROLLERS][16]; /* frames each button has been held */

void portMashWanted(unsigned int buttons) {
    sWanted |= buttons & MASH_BUTTONS;
}

static void holdToggle(PADStatus* pads);
static void stickSpin(PADStatus* pads);

void portAssistPad(PADStatus* pads) {
    static int* sOn;
    int i, b;
    holdToggle(pads); /* (first: a button held for the player is held for what follows too) */
    stickSpin(pads);  /* (after it: a B latched by Tap instead of holding winds the spin hammer up too) */
    if (sOn == NULL) {
        sOn = portSettingsDeclare("hold_to_mash", 0, 0, 1);
    }
    if (sWanted != 0) {
        sMask = sWanted;
        sGrace = MASH_GRACE;
    } else if (sGrace > 0) {
        sGrace--;
    } else {
        if (sMask != 0 && sPresses > 0) { /* the command over: how many presses were made (tests read it) */
            printf("[hold to mash] %d presses made\n", sPresses);
            fflush(stdout);
        }
        sMask = 0;
        sPresses = 0;
    }
    sWanted = 0;
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        for (b = 0; b < 16; b++) {
            const unsigned int bit = 1u << b;
            if (!*sOn || !(sMask & bit) || pads[i].err != PAD_ERR_NONE || !(pads[i].button & bit)) {
                sHeld[i][b] = 0;
                continue;
            }
            if (sHeld[i][b] % MASH_PERIOD == 0) {
                sPresses++;
            }
            if (sHeld[i][b]++ % MASH_PERIOD >= MASH_DOWN) {
                pads[i].button &= (unsigned short)~bit; /* let go, between presses */
                if (bit == PAD_TRIGGER_L) {
                    pads[i].triggerLeft = 0;
                } else if (bit == PAD_TRIGGER_R) {
                    pads[i].triggerRight = 0;
                }
            }
        }
    }
}

/* --- Hold or toggle ("hold_toggle", port/include/port/assist.h) ---
 * The held actions: a tap (let go within TAP_FRAMES) of the button that starts one keeps it held for the
 * player until a tap of it again (that tap's press is never seen: the button just comes up), or until the
 * action is over; held longer, the button works as ever. On the local controllers before online's exchange,
 * as above. The actions:
 *   the field (player 1's controller)  X while Koops's shell, Flurrie's gust or Bobbery's bomb is out; A in
 *                                      the air on Yoshi's back (his flutter); B while the spin hammer winds up
 *   battle (the acting player's)       the button a hold-and-release action command holds (the power
 *                                      gauges' A or R, Lip Lock's A: held, then let go at the right moment)
 * $TTYD_SET_hold_toggle=1 for tests; "[hold toggle]" lines in the log as a button latches and lets go. */
#define TAP_FRAMES 15
#define TAP_WAIT 10 /* frames after a tap its action may still start in */
#define TOGGLE_BUTTONS                                                                                                 \
    (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_TRIGGER_Z | PAD_TRIGGER_L | PAD_TRIGGER_R)

s32 battleAcMain_PowerGauge(BattleWork* work);
s32 battleAcMain_PowerGaugeLv2(BattleWork* work);

/* the button a hold-and-release action command running now holds, on the controller of the player whose
 * command it is (port), else 0. Only buttons: Shell Toss and Power Shell (the gauge timing's stick held
 * left) hold the stick, which a tap can't stand in for. */
static unsigned int battleHoldButton(int port) {
    BattleWork* wp = _battleWorkPointer;
    BattleActions* ac;
    unsigned int bit = 0;
    int player;
    if (wp == NULL || gp == NULL || !gp->inBattle) {
        return 0;
    }
    ac = &wp->actionCommands;
    if (ac->maincb == NULL || ac->acUnit == NULL || ac->acUnit->alliance != 0 || ac->acState < 1000 ||
        ac->acState > 1001) {
        return 0;
    }
    if (ac->maincb == battleAcMain_PowerGauge) {
        /* (params[0] 2 holds A, 3 holds R; 0 and 1 are a press) */
        bit = ac->params[0] == 2 ? PAD_BUTTON_A : ac->params[0] == 3 ? PAD_TRIGGER_R : 0;
    } else if (ac->maincb == battleAcMain_PowerGaugeLv2 && ac->acState == 1000) {
        bit = PAD_BUTTON_A; /* Lip Lock (1001: a confused unit's, no hold) */
    }
    if (bit == 0) {
        return 0;
    }
    /* the acting player's controller (co-op's partner, Brothers mode's Luigi), the one the command reads;
       online's shared battles: this machine's own player only */
    player = portSecondPlayerPlayerFor(ac->acUnit, 0);
    if (portStateSyncSharedBattle()) {
        player = player == portStateSyncBattleSelf() ? 0 : -1;
    }
    return player == port ? bit : 0;
}

/* button bit's held action under way for player port */
static int holdAction(int port, unsigned int bit) {
    MarioWork* mario;
    PartyEntry* party;
    s32 partyId;
    if (gp != NULL && gp->inBattle) {
        return (battleHoldButton(port) & bit) != 0;
    }
    if (port != 0 || gp == NULL || gp->inBattle || (mario = marioGetPtr()) == NULL) {
        return 0;
    }
    switch (bit) {
        case PAD_BUTTON_X:
            partyId = marioGetPartyId();
            party = partyId >= 0 ? partyGetPtr(partyId) : NULL;
            return party != NULL && (party->flags & PARTY_FLAG_IS_BEING_USED) &&
                   !(party->flags & PARTY_FLAG_IS_EVT_USE) &&
                   (party->currentMemberId == PARTY_MEMBER_KOOPS || party->currentMemberId == PARTY_MEMBER_FLURRIE ||
                    party->currentMemberId == PARTY_MEMBER_BOBBERY);
        case PAD_BUTTON_A:
            return mario->currMotionId == MARIO_MOTION_YOSHI && mario->airTimer > 0;
        case PAD_BUTTON_B:
            return mario->currMotionId == MARIO_MOTION_HAMMER_2;
        default:
            return 0;
    }
}

/* button bit of pad held (on) or not, its trigger's analog with it */
static void setButton(PADStatus* pad, unsigned int bit, int on) {
    if (on) {
        pad->button |= (unsigned short)bit;
    } else {
        pad->button &= (unsigned short)~bit;
    }
    if (bit == PAD_TRIGGER_L) {
        pad->triggerLeft = on ? 255 : 0;
    } else if (bit == PAD_TRIGGER_R) {
        pad->triggerRight = on ? 255 : 0;
    }
}

static void holdToggle(PADStatus* pads) {
    static int* sOn;
    static u8 sLatched[PAD_MAX_CONTROLLERS][16]; /* held for the player */
    static u8 sSwallow[PAD_MAX_CONTROLLERS][16]; /* the tap that let go, not seen until it is let go itself */
    static u8 sWas[PAD_MAX_CONTROLLERS][16];     /* down last frame (the controller's own) */
    static u8 sWait[PAD_MAX_CONTROLLERS][16];    /* frames a tap may still find its action starting */
    static int sDown[PAD_MAX_CONTROLLERS][16];   /* frames held */
    int i, b;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("hold_toggle", 0, 0, 1);
    }
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        for (b = 0; b < 16; b++) {
            const unsigned int bit = 1u << b;
            int down;
            if (!(TOGGLE_BUTTONS & bit)) {
                continue;
            }
            if (!*sOn || !portLabOn("tap_hold") || pads[i].err != PAD_ERR_NONE) {
                sLatched[i][b] = sSwallow[i][b] = sWas[i][b] = sWait[i][b] = 0;
                sDown[i][b] = 0;
                continue;
            }
            down = (pads[i].button & bit) != 0;
            if (sSwallow[i][b]) {
                if (down) {
                    setButton(&pads[i], bit, 0);
                } else {
                    sSwallow[i][b] = 0;
                }
            } else if (sLatched[i][b]) {
                if (!holdAction(i, bit)) {
                    sLatched[i][b] = 0; /* the action is over: the button as it is */
                    printf("[hold toggle] player %d button 0x%x: let go (the action is over)\n", i + 1, bit);
                    fflush(stdout);
                } else if (down && !sWas[i][b]) {
                    sLatched[i][b] = 0;
                    sSwallow[i][b] = 1;
                    setButton(&pads[i], bit, 0);
                    printf("[hold toggle] player %d button 0x%x: let go (tapped again)\n", i + 1, bit);
                    fflush(stdout);
                } else {
                    setButton(&pads[i], bit, 1);
                }
            } else if (down) {
                sDown[i][b]++;
                sWait[i][b] = 0;
            } else {
                if (sWas[i][b] && sDown[i][b] <= TAP_FRAMES) {
                    sWait[i][b] = TAP_WAIT; /* a tap: its action may start in the next frames */
                }
                sDown[i][b] = 0;
                if (sWait[i][b] > 0) {
                    sWait[i][b]--;
                    if (holdAction(i, bit)) {
                        sLatched[i][b] = 1;
                        sWait[i][b] = 0;
                        setButton(&pads[i], bit, 1);
                        printf("[hold toggle] player %d button 0x%x: held until tapped again\n", i + 1, bit);
                        fflush(stdout);
                    }
                }
            }
            sWas[i][b] = (u8)down;
        }
    }
}

/* --- Stick spin (GitHub #129; port/include/port/assist.h) ---
 * The moves the game starts from the stick turned round and round (mario_sbr.c marioGetRub: Tube Mode from Paper
 * Mode with R held, the spin hammer with B held, the Ultra Boots' Spring Jump with A held), without turning it:
 * while a spin runs, that player's stick is turned at full tilt a sixteenth of a turn a frame (a turn in 16
 * frames, as a steady hand turns it), on their own controller's input before online's exchange and a replay's
 * recording, as the rest of this file. Two ways in, the same on every device:
 *   - the binding "Stick spin (hold)" (Controls > Bindings: N on the keyboard, no controller button by default):
 *     while it is held, in the field, that player's stick turns;
 *   - Hold to spin (Accessibility, "spin_hold", on): player 1 holds the move's own button with the stick let go
 *     for SPIN_WAIT frames (B with the Super Hammer, standing; R in Paper Mode with Tube Mode), and the stick turns
 *     until the move starts, the button is let go, the stick is pushed or SPIN_MAX frames pass: a controller's,
 *     a key's, a mouse button's or a touch control's B or R alike.
 * Tests: $TTYD_STICK_SPIN_HELD=<players> ("1", "12") holds the binding for them; "[stick spin] player N: ..." in the
 * log as a spin starts and stops. */
#define SPIN_STEP 22.5f /* degrees a frame */
#define SPIN_REST 24    /* a raw stick no further out than this is let go (Aurora's own dead zone is about 31) */
#define SPIN_WAIT 60    /* frames the move's button is held with the stick let go before it turns */
#define SPIN_MAX 240    /* frames one Hold to spin turns at most */
#define SPIN_HINT 20    /* frames of that wait before its hint shows (a hold that is a hammer's swing shows none) */

/* the field, Mario under the player's control, no menu up */
static int spinFieldFree(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioGetPtr() != NULL &&
           pouchGetPtr() != NULL && !portMenuUpAny();
}

/* player port's Stick spin binding held */
static int spinBound(int port) {
    static const char* sTest;
    static int sTestRead;
    if (!sTestRead) {
        sTest = getenv("TTYD_STICK_SPIN_HELD");
        sTestRead = 1;
    }
    if (sTest != NULL && strchr(sTest, '1' + port) != NULL) {
        return 1;
    }
#ifdef TTYD_BACKEND_AURORA
    return portBindingsHeldOn(PORT_BIND_STICK_SPIN, port) != 0;
#else
    return 0;
#endif
}

/* the button of a move that waits on the stick turned, held on pad (player 1's) where it would start one now: B
 * (the spin hammer: the Super Hammer or better, Mario standing or walking), R (the tube: Paper Mode, the Tube
 * curse); else 0. moving: Mario may be walking (a spin under way turns him round) */
static unsigned int spinMoveButton(const PADStatus* pad, int moving) {
    MarioWork* mario = marioGetPtr();
    const PouchData* pouch = pouchGetPtr();
    if (mario == NULL || pouch == NULL || !marioChkCtrl() || (mario->flags & MARIO_FLAG_IS_8_BIT) ||
        portFireBreathOn()) { /* (Play as Bowser: B held is his breath, his hammer's spin none) */
        return 0;
    }
    if ((pad->button & PAD_BUTTON_B) && pouch->hammerLevel >= 2 &&
        (mario->currMotionId == MARIO_MOTION_STAY || (moving && mario->currMotionId == MARIO_MOTION_WALK))) {
        return PAD_BUTTON_B;
    }
    if ((pad->button & PAD_TRIGGER_R) && mario->currMotionId == MARIO_MOTION_SLIT &&
        pouchCheckItem(ITEM_TUBE_CURSE)) {
        return PAD_TRIGGER_R;
    }
    return 0;
}

static void stickSpin(PADStatus* pads) {
    static int* sOn;
    static int sWait;                         /* player 1: frames a move's button has waited, the stick let go */
    static int sAuto;                         /* player 1: frames Hold to spin has turned (0 none; -1 done until
                                                 its button is let go: a tube left with R still held isn't rolled
                                                 up again) */
    static unsigned int sAutoButton;          /* the button it turns (turned) for */
    static float sAngle[PAD_MAX_CONTROLLERS]; /* where each player's turned stick points, degrees */
    static u8 sWas[PAD_MAX_CONTROLLERS];      /* turned last frame (1 binding, 2 Hold to spin) */
    static int sHinted;                       /* its hint up (logged once each time) */
    int i;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("spin_hold", 1, 0, 1);
    }
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        PADStatus* pad = &pads[i];
        const int field = pad->err == PAD_ERR_NONE && spinFieldFree();
        const int rest = abs(pad->stickX) <= SPIN_REST && abs(pad->stickY) <= SPIN_REST;
        int how = 0;
        if (field && spinBound(i)) {
            how = 1;
        }
        if (i == 0) {
            /* Hold to spin: waits with the stick let go, turns until the move is under way */
            if (sAuto != 0) {
                if (!(pad->button & sAutoButton)) {
                    sAuto = 0; /* (its button let go: ready again) */
                } else if (sAuto > 0 && (!field || !*sOn || !rest || spinMoveButton(pad, 1) != sAutoButton ||
                                         ++sAuto > SPIN_MAX)) {
                    sAuto = -1; /* (the move under way, the stick pushed: the player's own, or too long) */
                }
                sWait = 0;
            } else {
                const unsigned int want = field && *sOn && rest ? spinMoveButton(pad, 0) : 0;
                if (want == 0 || (sWait > 0 && want != sAutoButton)) {
                    sWait = 0;
                } else if (++sWait >= SPIN_WAIT) {
                    sAuto = 1;
                    sWait = 0;
                }
                if (want != 0) {
                    sAutoButton = want;
                }
            }
            if (sAuto > 0 && how == 0) {
                how = 2;
            }
            /* the hint, low on the picture: from a third of a second of waiting until the move is under way */
            if ((sAuto == 0 && sWait >= SPIN_HINT) || sAuto > 0) {
                portUiPostNotice("stick-spin", PORT_UI_AT_BOTTOM, PORT_UI_ENGLISH | PORT_UI_FIXED,
                                 sAutoButton == PAD_BUTTON_B ? "Keep holding {B}: the stick spins for you"
                                                             : "Keep holding {R}: the stick spins for you");
                if (!sHinted) {
                    sHinted = 1;
                    printf("[stick spin] hint up: %s\n", sAutoButton == PAD_BUTTON_B ? "B" : "R");
                    fflush(stdout);
                }
            } else {
                sHinted = 0;
            }
        }
        if (how != 0) {
            const float rad = sAngle[i] * 0.017453292f;
            if (sWas[i] == 0) {
                printf("[stick spin] player %d: turning (%s)\n", i + 1,
                       how == 1 ? "the binding"
                       : sAutoButton == PAD_BUTTON_B ? "Hold to spin: B, the spin hammer"
                                                     : "Hold to spin: R, the tube");
                fflush(stdout);
                portDiscoverUsed("stick_spin");
            }
            pad->stickX = (s8)lroundf(cosf(rad) * 127.0f);
            pad->stickY = (s8)lroundf(sinf(rad) * 127.0f);
            sAngle[i] += SPIN_STEP;
            if (sAngle[i] >= 360.0f) {
                sAngle[i] -= 360.0f;
            }
        } else if (sWas[i] != 0) {
            printf("[stick spin] player %d: stopped\n", i + 1);
            fflush(stdout);
        }
        sWas[i] = (u8)how;
    }
}
