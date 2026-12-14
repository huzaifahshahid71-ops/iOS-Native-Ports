#ifndef PORT_FIELD_TRIALS_H
#define PORT_FIELD_TRIALS_H
/* Partner field trials (Experimental, the setting "field_trials", off by default; Extras > Side jobs): short timed
 * trials of each partner's field skill, set in the game's own rooms with the game's own puzzles
 * (port/src/aurora/field_trials_aurora.c; the rows, the Start menu's form and the box over the game:
 * port/settings/features/field_trials.cpp).
 *
 *  - The place: a Toad coach in the first room under Rogueport (tik_01, by the bombable walls), placed by the
 *    world's people (port/include/port/world_people.h). Talking to him starts a trial; the Start menu's Modes tab
 *    (Field trials) is the second way in.
 *  - A trial is a room, a partner and targets: flags of the game's own (a poster blown, a wall bombed, a foe in the
 *    Tattle Log, a switch hit, a bush's item found), each made fresh at the start, or a room ridden across on Yoshi
 *    (the trial's own). Done when every target is. Each trial's partner is put out at its start. The clock runs
 *    through battles (a Tattle trial's are its point).
 *  - Start, Try again and Leave work as the time trials' (port/include/port/courses.h; their two save states, a
 *    trial and a time trial never at once): the game as it was is kept before the warp and put back on Leave, so
 *    the puzzles, items and story stay the file's own. The clock is the field's frames from Mario's first step.
 *  - Medals: bronze, silver and gold times (PROVISIONAL until timed in real play). Each medal's reward is paid
 *    once on each save file, after Leave puts the file back: bronze 10 coins, silver 20 coins, gold the trial's
 *    badge from the Lovely Howz of Badges' stock (src/event/evt_badgeshop.c badge_special_table*: sold for
 *    coins, so nothing the game rations is handed out). GSWFs PORT_GSWF_FIELD_TRIALS_FIRST + trial * 3 + medal - 1 (save_words.h).
 *  - A trial lends the map (port/mode_lending.h): a Save Block saves nothing, no autosave, quick resume or
 *    achievements meanwhile. Not online (state sync), in a replay, on a hardcore file or in an Archipelago game.
 *  - Files: <user>/field_trials.txt ("<key> <best frames>"), this device's best times.
 *
 * Tests: $TTYD_FIELD_TRIAL_TEST=<key> starts that trial at the first field frame it can (logged "[trials] ..."). */
#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_TRIAL_MEDAL_NONE, PORT_TRIAL_MEDAL_BRONZE, PORT_TRIAL_MEDAL_SILVER, PORT_TRIAL_MEDAL_GOLD };
enum {
    PORT_TRIAL_OFF,
    PORT_TRIAL_STARTING, /* the before state, the targets made fresh, the warp, the partner, the start state */
    PORT_TRIAL_READY,    /* in the start room: the clock waits for Mario's first step */
    PORT_TRIAL_RUNNING,
    PORT_TRIAL_FINISHED, /* the result stands; Try again or Leave */
    PORT_TRIAL_RESTARTING,
    PORT_TRIAL_LEAVING,
};

/* the setting on, a file in play, not online or in a replay */
int portFieldTrialsOn(void);
int portFieldTrialCount(void);
const char* portFieldTrialKey(int i);
const char* portFieldTrialName(int i);  /* English (portTr it) */
const char* portFieldTrialBrief(int i); /* English: what to do */
/* the file in play can run it now: NULL, or why not (English) */
const char* portFieldTrialClosed(int i);
unsigned portFieldTrialMedalFrames(int i, int medal);
unsigned portFieldTrialBest(int i); /* frames, 0 none */
int portFieldTrialMedalFor(int i, unsigned frames);
const char* portFieldTrialMedalName(int medal); /* English */
/* the medals of trial i whose reward this file has had (a bit per medal: 1 bronze, 2 silver, 4 gold) */
int portFieldTrialClaimed(int i);

/* start trial i: 0 and why (English) when it can't now */
int portFieldTrialStart(int i, const char** why);
int portFieldTrialRestart(const char** why);
int portFieldTrialLeave(const char** why);
int portFieldTrialState(void);
int portFieldTrialActive(void); /* the trial, -1 none */
unsigned portFieldTrialFrames(void);
/* the targets: done, in all, and of the ones left, those in the room Mario is in */
void portFieldTrialTargets(int* done, int* count, int* leftHere);
/* the medals earned in this run of trials whose rewards are paid on Leave (a bit per medal) */
int portFieldTrialPending(void);

/* port/mode_lending.h's: PORT_LEND_MAP while a trial runs (modes_aurora.c portModeLending) */
int portFieldTrialLending(void);
/* the coach and the frame hook (world_people_aurora.c's portWorldPeopleInit) */
void portFieldTrialsInit(void);

#ifdef __cplusplus
}
#endif

#endif
