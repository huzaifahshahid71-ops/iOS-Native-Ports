#ifndef PORT_AC_CUE_H
#define PORT_AC_CUE_H

/* Action Command cue (port/src/common/ac_cue_pc.c): when the timed A press a
 * jump's landing is judged on (a Jump attack, guarding an enemy's stomp) is
 * due, so the overlay can show it. */
#ifdef __cplusplus
extern "C" {
#endif

extern int gPortAcCue;      /* the setting: 0 off, 1 on screen, 2 also a tap (phones) */
extern int gPortAcCueState; /* now: 0 nothing, 1 attack, 2 guard */
extern int gPortAcCueLead;  /* game frames until the ideal press (<= 0: now) */
/* a battle unit's jump starts (btlevtcmd_JumpPosition, MarioJumpPosition) */
void portAcCueJump(void* unit);
/* an attack is declared (btlevtcmd_AttackDeclare): attacker, target, and the
 * declaring script's place, which tells the attacks apart */
void portAcCueAttack(void* attacker, void* target, const void* where);
/* a timed A press with no jump to read it from (a Pixl's move, pixl_battle_pc.c's pixlBtlAcPress): judged toJudge
 * frames from now, its window window frames; forced shows the ring with the cue setting off (it is the press's
 * prompt then), and the shape cues, haptics and a test's timed press follow it as a landing */
void portAcCueTimedPress(void* unit, int toJudge, int window, int forced);
/* a save state or rewind put back: the units the cue followed forgotten */
void portAcCueStateLoaded(void);

/* Controller haptics (Controls > Controller haptics, port/settings/features/
 * haptics.cpp): a pulse on the player's controller as a timed press's window
 * opens, read from the same prediction as the cue. Output only: nothing the
 * game reads changes. */
enum {
    PORT_HAPTICS_ATTACK = 1, /* a timed press's window opens */
    PORT_HAPTICS_GUARD = 2,  /* a guard's window opens */
    PORT_HAPTICS_TICK = 3,   /* a gauge or stick command steps on (a light, a level) */
    PORT_HAPTICS_ZONE = 4,   /* a gauge or stick command is where it succeeds: press or let go now */
};
/* the pulse (Aurora sets it; NULL headless): local controller port, kind */
extern void (*gPortHapticsCue)(int port, int kind);
/* the triggers the running action command holds, per local port: bit 0 L, bit 1 R */
extern int gPortHapticsTriggers[4];
extern unsigned gPortHapticsTriggersAt; /* the retrace they were last set (stale: out of battle) */
/* tests: frames from this frame to the judgement (-1 none), and its window */
extern int gPortAcCueToJudge;
extern int gPortAcCueWindow;
/* Shape cues (Accessibility, "shape_cues"): a gauge or stick command of the players' is where it succeeds now
 * (1; 0 not, or none running), and the retrace that was said at (stale: no command) */
extern int gPortAcZone;
extern unsigned gPortAcZoneAt;
/* Shape cues: the cue's state as gPortAcCueState (1 attack, 2 guard), set with the cue itself off too (the
 * shield and star drawn alone), 0 with shape cues off; and a count of battles (a new one: the cue's
 * once-a-battle log lines again) */
extern int gPortAcCueShape;
extern unsigned gPortAcCueBattle;
/* the game's icons the shape cues are drawn with (the release's icon ids) */
#define PORT_AC_ICON_STAR 0   /* the Star Power sparkle (battle_audience.c's; the status bar's star) */
#define PORT_AC_ICON_SHIELD 1 /* the battle menu's Defend (battle_seq_command.c) */
int portAcCueIcon(int which);
/* second_player_pc.c: the player (0 or 1) who presses for unit's attack
 * (guard 0) or its guard (guard 1) */
int portSecondPlayerPlayerFor(void* unit, int guard);

/* Tests and media captures: a scripted controller's press timed to an action command, not a frame
 * ($TTYD_P2_PRESS=KEYS@ac..., input_pc.c). Each battle frame, the commands say whose press they wait for:
 * port, the local controller port; toIdeal, frames from this frame to the one whose press is ideal (a timed
 * press: the duo moves' mark, a stomp's or a guard's window middle; 0 for the others). */
enum {
    PORT_PRESS_CUE_AC = 0,    /* a timed press is coming (toIdeal counts down to it) */
    PORT_PRESS_CUE_START = 1, /* a gauge, stick or mash command is running for this port */
    PORT_PRESS_CUE_ZONE = 2,  /* that command's gauge or marker is where it succeeds */
    PORT_PRESS_CUE_AC_B = 3,  /* a timed press for the B button: one player's duo move, the partner's half ("@acb";
                               * on "@ac" both keys fired at whichever half came first, Mario's A early, r62_ta2b4) */
    PORT_PRESS_CUE_START_B = 4, /* a mash for the B button running: one player's duo move, the partner's half
                                 * ("@acbstart"), each half's keys on its own command */
    PORT_PRESS_CUE_CONTACT = 5, /* a PM64 enemy's drawn body has just touched Mario or his partner ("@pm64": a guard
                                 * pressed on the visible contact, port/include/port/pm64_foes.h) */
    PORT_PRESS_CUE_KINDS = 6
};
void portPressCue(int port, int kind, int toIdeal);
/* a $TTYD_Pn_PRESS waits on these: the commands report them even with haptics and the cue off */
int portPressCueWanted(void);
/* the running command's own buttons where a held stick won't do (TTYD_HANDS' KEYS@acstart..zone): *hold, held
 * from its start to its zone (Bobbery's Bomb: A; Yoshi's Gulp: R), or *tap, pressed alone at its zone (Kiss
 * Thief's A, a gauge stopped by R or A); 0 for both (the stick's kinds: the Hammer, Shell Toss) */
int portPressCueButtons(unsigned* hold, unsigned* tap);
/* the running command steered by the stick to a point (Flurrie's Body Slam: its cursor onto the target): the
 * stick that takes it there now (1), or 0 for any other command (input_pc.c's held stick to the zone) */
int portPressCueStick(int* sx, int* sy);
/* the button the running command wants pressed again and again (Gale Force's A), or 0 */
unsigned portPressCueMash(void);
/* the button a buttons-shown command (ac_button_down: Fiery Jinx, Tidal Wave) wants next, as pad bits, or 0 */
unsigned portPressCueShown(void);

#ifdef __cplusplus
}
#endif

#endif
