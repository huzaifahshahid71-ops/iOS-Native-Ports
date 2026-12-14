#ifndef PORT_RESULTS_H
#define PORT_RESULTS_H

/* The results screen: one end-of-run screen for every Paper Cut mode (port/src/common/results_pc.c keeps the
 * run's record; port/src/aurora/results_aurora.c draws it in the game's own UI, port/include/port/ui_kit.h).
 *
 * A mode's run ends: it begins a result, adds what it has, and shows it.
 *
 *     portResultsBegin("boss_rush.own", "Boss rush", PORT_RESULTS_WON, 0);
 *     portResultsTime(ms, PORT_RESULTS_AUTO);             (the kit keeps the best per mode key)
 *     portResultsSplit("Hooktail", 41200, 1);             (each boss, floor or round: its own time)
 *     portResultsStatInt("Floors", 12, PORT_RESULTS_HIGHER);
 *     portResultsBattleStats(NULL);                       (the run's battles, from the recorder below)
 *     portResultsReward(ICON_COIN, "+120 coins");
 *     portResultsCode("Seed", "7KQ2-99XA");
 *     portResultsFell("Floor 37", "Bonetail");            (a loss: where, and to what)
 *     portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, myAct);
 *     portResultsShow(PORT_RESULTS_IN_FIELD);
 *
 * Texts: English (a portTr key: the kit translates it) or already in the menu language (portTr/portTrf'd,
 * UTF-8): either is drawn in the game's font (portUiGameText). Copied at the call: nothing need outlive it.
 *
 * The screen: the game's list window with the mode's name on the blue title tab; the outcome stamped on it
 * (Cleared! / Defeated / Left) with a flourish (the game's success jingle and a cheer for a win, its comic
 * flop for a loss); then pages: Summary (time and best, the custom stats, the fall, rewards, the code), Splits
 * (each stage, its best, new bests in green), Battles (damage dealt and taken, best hit, turns, Stylish moves,
 * Superguards, items, Star Power). Pages turn with L/R, left/right or the arrows; the actions are buttons at
 * the foot (controller, keyboard, mouse and touch alike). The field waits under it (system level 1).
 *
 * Records (bests): kept per mode key in the user folder (Results/<game id>/bests.txt): the total time, each
 * split and each stat that has a "better" direction. A run flagged PORT_RESULTS_NO_RECORDS (a replay, a run
 * begun part-way, a test cut short) compares with them but never sets one.
 *
 * Headless builds keep the record and log it ("[results] ..."); the screen counts as closed with Leave.
 * Plain C. */

#ifdef __cplusplus
extern "C" {
#endif

/* --- the per-run battle stats recorder (fed by every battle's end, battlex_pc.c) --------------------- */

typedef struct PortRunStats {
    int battles, won, lost, fled;
    long long dealt, taken;
    int bestHit;
    int turns;
    int stylish, superguards, guards;
    int items;     /* items used in battle */
    int starPower; /* Star Powers (special moves) used */
    int fp;        /* FP spent */
    int enemies;   /* enemies defeated */
    int starPoints;
} PortRunStats;

/* Zero the recorder: a run starts (portResultsBegin doesn't; call it where the run's first fight is set up). */
void portRunStatsBegin(void);
/* The counts since portRunStatsBegin. */
void portRunStatsGet(PortRunStats* out);
/* battlex_pc.c: a battle ended (result 1 won, 3 lost, 4 fled, else lost) with its numbers. */
void portRunStatsBattleOver(int result, int dealt, int taken, int bestHit, int turns, int stylish, int superguards,
                            int guards, int items, int starPower, int fp, int enemies, int starPoints);

/* --- a result ---------------------------------------------------------------------------------------- */

#define PORT_RESULTS_WON 1
#define PORT_RESULTS_LOST 2
#define PORT_RESULTS_LEFT 3

/* portResultsBegin flags */
#define PORT_RESULTS_NO_RECORDS 1 /* nothing from this run becomes a best (a replay, a partial run) */
#define PORT_RESULTS_QUIET 2      /* no jingle (the mode played its own) */

/* modeKey: a stable ASCII id for the records ("boss_rush.own", "pit1000.coop"); title: the mode's name. Clears
   whatever was begun before and not shown. */
void portResultsBegin(const char* modeKey, const char* title, int outcome, int flags);
/* An outcome line under the stamp (optional; "Boss rush (Remixed, Hard)", "Round 12"). */
void portResultsSubtitle(const char* text);
/* The same from an English format with up to two %d ("Floor %d", "Floor %d of %d"): translated where it is drawn,
   so a language changed with the screen up shows it in the new one (one made with portTr kept the old: "Floor 1"
   among Italian, r62_adfix_d3 look_43 03_result_it) */
void portResultsSubtitleInts(const char* englishFormat, int a, int b);
/* The stamp's word in English, in place of the outcome's (optional; a career retired is "Retired", not "Left the
   run"): translated where it is drawn, as the outcome's own. */
void portResultsStamp(const char* english);

#define PORT_RESULTS_AUTO (~0ULL) /* prevBest: the kit's own record for this mode key */
/* The run's time; prevBest 0 none, PORT_RESULTS_AUTO the kit's record, else the mode's own best before this
   run. A won run faster than it is a new best (kept with AUTO). */
void portResultsTime(unsigned long long ms, unsigned long long prevBest);
/* After portResultsTime: the time shown as a new best or not, whatever the flags (a mode that keeps its own best
   with PORT_RESULTS_NO_RECORDS: the levels' best per level). */
void portResultsNewBest(int on);
/* A stage: its label and its own time (not the running total; 0: no time, the label alone). done 0: the stage
   the run ended on (shown as where it stopped). Compared with the record for (mode key, label). Up to 64. */
void portResultsSplit(const char* label, unsigned long long ms, int done);
/* A short note on the last split added ("3 turns", "Gold", "par 4"), shown dim beside its label. */
void portResultsSplitNote(const char* note);

#define PORT_RESULTS_PLAIN 0
#define PORT_RESULTS_HIGHER 1 /* more is better: a record kept */
#define PORT_RESULTS_LOWER -1 /* less is better */
/* A stat of the mode's own (floors cleared, cards won, score): a value as text, or a number with a direction. */
void portResultsStat(const char* label, const char* value);
void portResultsStatInt(const char* label, long long value, int better);
/* The run's battle stats: s, or NULL for the recorder's since portRunStatsBegin. A run with no battles leaves
   the Battles page out. */
void portResultsBattleStats(const PortRunStats* s);
/* A reward: one of the game's icons (-1 none) and its line ("Gold Medal", "+120 coins", "Unlocked: Hard"). */
void portResultsReward(int icon, const char* text);
/* The same with its line already in the game's encoding (portTrGame's or portUiGameFormat's, the game's own item
   names): shown as it is, never looked up again (a line made with portTr's UTF-8 lost every kanji the JP font
   lacks to '?'). */
void portResultsRewardMade(int icon, const char* text);
/* A seed or share code, with its label ("Seed", "Share code"). */
void portResultsCode(const char* label, const char* code);
/* A loss: where (a floor, a boss's place, a round) and what to (the enemy, a condition broken). Either may be
   NULL. */
void portResultsFell(const char* where, const char* to);

/* The buttons at the foot, left to right as listed here; Leave is always there (closing the screen). */
#define PORT_RESULTS_RETRY 1u /* the same run again */
#define PORT_RESULTS_NEXT 2u  /* the next one (a next floor, a next puzzle, a next match) */
#define PORT_RESULTS_MODES 4u /* the Start menu's Modes hub (the kit opens it when act leaves it) */
#define PORT_RESULTS_LEAVE 8u /* close: back to the field */
/* act(action) runs on the game's frame once the screen has closed (PORT_RESULTS_* one bit); it returns 1 when
   it handled the action, 0 for the kit's own (MODES opens the hub, LEAVE does nothing more, RETRY and NEXT
   nothing). act may be NULL. Labels: "Retry" and "Next" by default; nextLabel (English, optional) renames
   Next ("New seed", "Next floor"). */
void portResultsActions(unsigned mask, int (*act)(unsigned action));
void portResultsNextLabel(const char* label);
void portResultsRetryLabel(const char* label);

/* when */
#define PORT_RESULTS_IN_FIELD 0 /* once the field is back and idle (a run's last battle, its black and fade over) */
#define PORT_RESULTS_NOW 1      /* at once, wherever (a party game's screen, a battle on the stage) */
/* Shows what was begun. A second Show before the first closed replaces it. */
void portResultsShow(int when);

/* Rewards from elsewhere (the Playbill's pays: port/include/port/playbill.h): mark() is called at each
   portResultsBegin and its value kept; pull(since) at portResultsShow, which adds its rows with
   portResultsReward. Registered once at start; NULL clears. */
#define PORT_RESULTS_REWARD_SOURCE 1 /* (it is here: callers test this, not the header alone) */
void portResultsRewardSource(unsigned (*mark)(void), void (*pull)(unsigned since));

/* The screen is waiting or up (1 waiting for the field, 2 up), else 0. */
int portResultsUp(void);
/* The last action chosen (PORT_RESULTS_*; 0 none yet) and a serial bumped by each close. */
unsigned portResultsLastAction(unsigned* serial);
/* How the last action was chosen: "A", "B", "pointer" (a click or a tap), "test" (Aurora; headless "test") */
const char* portResultsPickedBy(void);
/* The screen is closing (an action chosen, its window going): 1 for those frames, before the act runs */
int portResultsClosing(void);

/* --- for the screen and the tests -------------------------------------------------------------------- */

/* ($TTYD_RESULTS_PICK=retry|next|modes|leave, tests: the action taken by itself once the screen has stood
   $TTYD_RESULTS_HOLD frames, default 90) */

/* tests (flows_pc.c's "results:LABEL"): the button whose English label is LABEL ("Retry", "Leave", a renamed
   one's own), its middle in the 2D units; 0 when the screen isn't up or has none */
int portResultsButtonAt(const char* label, float* gx, float* gy);

/* win_main.c / win_root.c: the Modes button asked for the Start menu on its Modes hub */
int portResultsModesPoll(void);
int portResultsModesTake(void);

/* system.c, each game frame (Aurora); DEMOPad.c, the pads while it is up (nothing for the game) */
void portResultsFrame(void);
struct PADStatus;
void portResultsPad(struct PADStatus* pads);

#ifdef __cplusplus
}
#endif

#endif
