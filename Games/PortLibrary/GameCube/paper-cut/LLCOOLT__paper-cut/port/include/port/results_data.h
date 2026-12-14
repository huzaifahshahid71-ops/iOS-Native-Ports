#ifndef PORT_RESULTS_DATA_H
#define PORT_RESULTS_DATA_H

/* The results screen's record as kept (port/src/common/results_pc.c) for its drawing
 * (port/src/aurora/results_aurora.c). Modes use port/include/port/results.h, never this. */

#include "port/results.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_RESULTS_SPLITS 64
#define PORT_RESULTS_STATS 16
#define PORT_RESULTS_REWARDS 12

typedef struct PortResultsSplit {
    char label[64];
    char note[40];
    unsigned long long ms, bestMs; /* bestMs: the record before this run, 0 none */
    int done, newBest;
} PortResultsSplit;

typedef struct PortResultsStat {
    char label[64];
    char value[160]; /* a sentence fits (a puzzle's Hint: at 48 it was cut to "A guard won't d" and missed its translation) */
    int hasBest, newBest;
    long long best;
} PortResultsStat;

typedef struct PortResultsReward {
    int icon;
    int made; /* text already in the game's encoding (portResultsRewardMade) */
    char text[96];
} PortResultsReward;

typedef struct PortResultsData {
    int begun;
    unsigned sourceMark; /* portResultsRewardSource's mark at Begin */
    unsigned serial;
    char modeKey[48];
    char title[64];
    char subtitle[96];
    /* or (portResultsSubtitleInts): an English format and its two numbers, translated where it is drawn */
    char subtitleFmt[64];
    int subtitleArgs[2];
    int outcome, flags, when;
    int hasTime, newBest;
    unsigned long long ms, bestMs;
    PortResultsSplit splits[PORT_RESULTS_SPLITS];
    int splitCount;
    PortResultsStat stats[PORT_RESULTS_STATS];
    int statCount;
    PortRunStats battle;
    int hasBattle;
    PortResultsReward rewards[PORT_RESULTS_REWARDS];
    int rewardCount;
    char codeLabel[32], code[64];
    char fellWhere[96], fellTo[96];
    unsigned actions;
    int (*act)(unsigned action);
    char nextLabel[48], retryLabel[48];
    char stamp[32]; /* the stamp's English word in place of the outcome's ("" the outcome's own) */
} PortResultsData;

extern PortResultsData gPortResults;
/* the screen's state (portResultsUp's): 0 none, 1 waiting, 2 up */
void portResultsSetState(int state);
/* the screen closed with action: the mode's act, or the kit's own */
void portResultsClosed(unsigned action);
/* $TTYD_RESULTS_PICK's action, 0 none */
unsigned portResultsTestPick(void);

#ifdef __cplusplus
}
#endif

#endif
