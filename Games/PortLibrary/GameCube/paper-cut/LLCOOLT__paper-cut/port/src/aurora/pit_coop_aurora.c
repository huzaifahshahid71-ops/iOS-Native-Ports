/* The Pit of 100 Trials in co-op (port/include/port/playmodes.h): a run
 * down the Pit from its first floor with the second player on the partner
 * (Multiplayer > Second player, turned on for the run and put back after),
 * the floor and the time over the picture, the deepest floor and the best
 * time to the bottom kept in <user>/modes.txt's neighbour pit_coop.txt.
 *
 * The start is the Pit's own: GSW_JON_FLOOR to 0, and the map change the
 * pipe in Rogueport's underground makes (jon_00, "dokan_2"). Players 3 and 4
 * who join take the partner's turns in rotation with player 2 (the partner
 * relay, second_player_pc.c), each with their own companion brought in free;
 * idle between turns, they sit in the crowd. The run ends
 * when Mario leaves the Pit (its pipe home, or the 100th floor's way out), at
 * a Game Over or at the title; then he goes back to the room he started in
 * if he isn't in Rogueport already. Online (portPitCoopStartOnline, the
 * host's Pit together on the Online tab): every player's game starts the
 * same run, each player on their own Mario (no second player), and they go
 * down the floors together (statesync_modes_pc.inc). */
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/playmodes.h"
#include "port/playbill.h"
#include "port/moderun.h"
#include "port/modes.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/tr.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mariost.h"

#include "port/run_clock.h"
#include <SDL3/SDL_timer.h>
#include <stdio.h>
#include <string.h>

static int sActive;          /* a run under way */
static int sEntered;         /* the Pit's first map reached */
static int sStartAsked;      /* __atomic */
static int sStopAsked;       /* __atomic */
static int sSavedSecond = -1; /* "second_player" as it was */
static int sOnline;          /* online: each player on their own Mario, no second player */
static char sReturnMap[16];
static Uint64 sStartedAt;
static int sResultCount, sResultFloor;
static unsigned long long sResultMs;
static int sBestFloor;
static unsigned long long sBestMs;
static int sBestRead;

static void bestPath(char* out, size_t size) {
    snprintf(out, size, "%s/pit_coop.txt", portSettingsUserPath());
}

static void readBest(void) {
    char p[1024];
    FILE* f;
    if (sBestRead) {
        return;
    }
    sBestRead = 1;
    bestPath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f != NULL) {
        if (fscanf(f, "floor %d ms %llu", &sBestFloor, &sBestMs) != 2) {
            sBestFloor = 0;
            sBestMs = 0;
        }
        fclose(f);
    }
}

static void writeBest(void) {
    char p[1024];
    FILE* f;
    bestPath(p, sizeof(p));
    f = portFileWriteOpen(p, "w");
    if (f != NULL) {
        fprintf(f, "floor %d ms %llu\n", sBestFloor, sBestMs);
        portFileWriteClose(f, p);
    }
}

int portPitCoopUnlocked(void) {
    return gp != NULL && (swByteGet(GSW_JON_DEEPEST_FLOOR) > 0 || swStoryPeek() >= STORY_STG2_END_TO_GLITZVILLE);
}

int portPitCoopActive(void) {
    return __atomic_load_n(&sActive, __ATOMIC_SEQ_CST);
}

int portPitCoopFloor(void) {
    return sActive && gp != NULL ? swByteGet(GSW_JON_FLOOR) + 1 : 0;
}

unsigned long long portPitCoopElapsed(void) {
    return sActive ? portRunClockMs() - sStartedAt : 0;
}

int portPitCoopResult(int* floor, unsigned long long* ms) {
    *floor = sResultFloor;
    *ms = sResultMs;
    return sResultCount;
}

int portPitCoopBest(int* floor, unsigned long long* ms) {
    readBest();
    *floor = sBestFloor;
    *ms = sBestMs;
    return sBestFloor > 0;
}

int portPitCoopStart(const char** why) {
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (portReplayActive()) { /* (recording too: a start from the page is no input) */
        *why = "Not during a replay.";
        return 0;
    }
    if (!portPitCoopUnlocked()) {
        *why = "The Pit of 100 Trials opens once this file has found it (or after chapter 2).";
        return 0;
    }
    if (portPitCoopActive() || portChapterActive() ||
        (portModeStatus()->mode != PORT_MODE_NONE && !portModeStatus()->finished)) {
        *why = "Not while another mode runs.";
        return 0;
    }
    __atomic_store_n(&sStartAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

int portPitCoopStartOnline(const char** why) {
    int ok;
    sOnline = 1;
    ok = portPitCoopStart(why);
    if (!ok) {
        sOnline = 0;
    }
    return ok;
}

void portPitCoopStop(void) {
    __atomic_store_n(&sStopAsked, 1, __ATOMIC_SEQ_CST);
}

static void secondPlayerBack(void) {
    int* v = portSettingsFind("second_player");
    if (v != NULL && sSavedSecond >= 0) {
        *v = sSavedSecond;
    }
    portSettingsExtraSaveAs("second_player", 0, 0);
    sSavedSecond = -1;
}

int portPitCoopAutosave(void) {
    /* autosave (port/src/common/autosave_pc.c): the run's floor kept as the deepest as soon as Mario is on it, as
       endRun would keep it (the story's file saves itself at the floor change) */
    int floor;
    if (!sActive || !sEntered || gp == NULL || seqGetSeq() != SEQ_GAME ||
        strncmp(gp->currentMapName, "jon", 3) != 0) {
        return 0;
    }
    floor = swByteGet(GSW_JON_FLOOR) + 1;
    readBest();
    if (floor <= sBestFloor) {
        return 0;
    }
    sBestFloor = floor;
    writeBest();
    printf("[autosave] Pit in co-op: floor %d kept as the deepest\n", floor);
    fflush(stdout);
    return 1;
}

/* the results card's New run (not online: there the host starts the next run for everyone) */
static int resultsAct(unsigned action) {
    const char* why = NULL;
    if (action == PORT_RESULTS_RETRY) {
        if (!portPitCoopStart(&why)) {
            printf("[pit] co-op new run refused: %s\n", why != NULL ? why : "?");
            fflush(stdout);
        }
        return 1;
    }
    return 0;
}

/* the run's card (port/results.h; the Playbill's pays in its Rewards rows): the floor reached, the time (a record
   only to the bottom), the deepest floor, the battles */
static void results(int bottom, int lost, int online) {
    portResultsBegin("pit_coop", "Pit of 100 Trials in co-op",
                     bottom ? PORT_RESULTS_WON : lost ? PORT_RESULTS_LOST : PORT_RESULTS_LEFT,
                     portReplayActive() ? PORT_RESULTS_NO_RECORDS : 0);
    portResultsSubtitleInts("Floor %d", sResultFloor, 0);
    portResultsTime(sResultMs, bottom ? PORT_RESULTS_AUTO : 0);
    portResultsStatInt("Deepest floor", sResultFloor, PORT_RESULTS_HIGHER);
    portResultsBattleStats(NULL);
    portResultsActions((online ? 0u : PORT_RESULTS_RETRY) | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, resultsAct);
    portResultsRetryLabel("New run");
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

static void endRun(int goHome) {
    const int floor = gp != NULL ? swByteGet(GSW_JON_FLOOR) + 1 : 0;
    const int bottom = gp != NULL && swByteGet(GSW_JON_FLOOR) >= 99;
    sResultFloor = sEntered ? floor : 0;
    sResultMs = portRunClockMs() - sStartedAt;
    sResultCount++;
    readBest();
    if (sResultFloor > sBestFloor) {
        sBestFloor = sResultFloor;
    }
    if (bottom && (sBestMs == 0 || sResultMs < sBestMs)) {
        sBestMs = sResultMs;
    }
    writeBest();
    printf("[pit] co-op run over at floor %d, %llu ms\n", sResultFloor, sResultMs);
    fflush(stdout);
    if (sEntered) {
        /* the Playbill (port/playbill.h; per device, so each player's game online): a run down together is the
           Pit's run; ten floors together its co-op goal; the floors the Pit's ranks (25 a rank, as alone), and the
           bottom reached together its Superstar */
        portModePlayed(PB_PIT);
        if (sResultFloor >= 10) {
            portModeGoal(PB_PIT, "coop");
        }
        if (sResultFloor >= 50) {
            portModeGoal(PB_PIT, "floor50");
        }
        if (bottom) {
            portModeGoal(PB_PIT, "floor100");
            portModeRank(PB_PIT, 5);
        } else if (sResultFloor >= 25) {
            portModeRank(PB_PIT, sResultFloor / 25);
        }
        results(bottom, !goHome, sOnline);
    }
    sActive = 0;
    sEntered = 0;
    sOnline = 0;
    secondPlayerBack();
    if (goHome && gp != NULL && strncmp(gp->currentMapName, "tik", 3) != 0 &&
        strncmp(gp->currentMapName, "gor", 3) != 0) {
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "tik_06", NULL);
    }
}

void portPitCoopFrame(void) {
    const SequenceType seq = seqGetSeq();
    portModeRunPitCoopFrame(); /* (tests: $TTYD_MODERUN_PITCOOP, port/include/port/moderun.h) */
    if (sActive) {
        if (seq == SEQ_GAME_OVER || seq == SEQ_TITLE) {
            endRun(0);
            return;
        }
        if (seq != SEQ_GAME || gp == NULL) {
            return;
        }
        if (strncmp(gp->currentMapName, "jon", 3) == 0) {
            sEntered = 1;
        } else if (sEntered || __atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
            __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
            endRun(1); /* out of the Pit */
            return;
        } else if (!seqCheckSeq() && portRunClockMs() - sStartedAt > 10000) {
            endRun(0);
            return;
        }
        if (__atomic_exchange_n(&sStopAsked, 0, __ATOMIC_SEQ_CST)) {
            endRun(1);
        }
        return;
    }
    __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
    if (seq == SEQ_TITLE || seq == SEQ_GAME_OVER || (sOnline && !portStateSyncLinked())) {
        __atomic_store_n(&sStartAsked, 0, __ATOMIC_SEQ_CST);
        sOnline = 0;
    }
    /* (and once a menu is closed: the Start menu's page starts it too) */
    if (seq == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() && marioStGetSystemLevel() == 0 &&
        __atomic_exchange_n(&sStartAsked, 0, __ATOMIC_SEQ_CST)) {
        int* v = portSettingsFind("second_player");
        snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
        if (v != NULL && !sOnline) {
            sSavedSecond = *v;
            *v = 1; /* for the run; put back after (and never saved meanwhile) */
            portSettingsExtraSaveAs("second_player", 1, sSavedSecond);
        }
        swByteSet(GSW_JON_FLOOR, 0);
        sActive = 1;
        sEntered = 0;
        sStartedAt = portRunClockMs();
        portRunStatsBegin(); /* (the run's battle numbers, for its results card) */
        printf("[pit] co-op run from %s\n", sReturnMap);
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, "jon_00", "dokan_2");
    }
}
