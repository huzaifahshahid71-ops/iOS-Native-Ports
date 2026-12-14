/* Puzzle help (port/include/port/puzzle_help.h): what the puzzle rooms tell it. The room open now, and each puzzle's
 * tries this session. Both backends (the rooms' scripts call these); the partner's words are Aurora's
 * (puzzle_help_aurora.c). */
#include "port/puzzle_help.h"
#include "port/practice.h"
#include "port/settings.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* presses of a switch puzzle with no wrong move that count as one try (the stars' seven switches, the Great
   Tree's four panels: a player who knows the answer needs fewer than this) */
#define PRESSES_PER_TRY 8

static PortPuzzleRoom sRoom = {-1, "", NULL, NULL, NULL};
static int sTries[PORT_PUZZLE_COUNT];
static int sPresses[PORT_PUZZLE_COUNT];
static int* sOn;

/* a save file loaded since the tries were counted: they are that file's, so a new one starts from none */
static void syncFile(void) {
    static int sLoads = -1;
    const int loads = portPracticeFileLoads();
    if (loads != sLoads) {
        sLoads = loads;
        memset(sTries, 0, sizeof(sTries));
        memset(sPresses, 0, sizeof(sPresses));
        sRoom.id = -1;
    }
}

int portPuzzleHelpOn(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("puzzle_help", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

static int valid(int id) {
    syncFile();
    return id >= 0 && id < PORT_PUZZLE_COUNT;
}

const PortPuzzleRoom* portPuzzleHelpRoom(void) {
    /* (a registration lasts while its room does: the rel's scripts it points at go with the room) */
    if (sRoom.id >= 0 && (gp == NULL || strcmp(gp->currentMapName, sRoom.map) != 0)) {
        sRoom.id = -1;
    }
    return &sRoom;
}

void portPuzzleHelpClose(void) {
    sRoom.id = -1;
}

int portPuzzleHelpTries(int id) {
    return valid(id) ? sTries[id] : 0;
}

void portPuzzleHelpTry(int id) {
    if (!valid(id)) {
        return;
    }
    if (sTries[id] < 1000) {
        sTries[id]++;
    }
    printf("[puzzle-help] try %d on puzzle %d\n", sTries[id], id);
    fflush(stdout);
}

void portPuzzleHelpAddTry(int id) {
    portPuzzleHelpTry(id);
}

void portPuzzleHelpForget(int id) {
    if (valid(id)) {
        sTries[id] = 0;
        sPresses[id] = 0;
    }
}

/* CALL(portEvtPuzzleRoom, id, PTR(solve), PTR(show), PTR(numbers)) */
int portEvtPuzzleRoom(EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int id = (int)evtGetValue(event, args[0]);
    (void)isFirstCall;
    if (!valid(id) || gp == NULL) {
        return EVT_RETURN_DONE;
    }
    sRoom.id = id;
    snprintf(sRoom.map, sizeof(sRoom.map), "%s", gp->currentMapName);
    sRoom.solve = (void*)evtGetValue(event, args[1]);
    sRoom.show = (void*)evtGetValue(event, args[2]);
    sRoom.numbers = (PortPuzzleNumbers)evtGetValue(event, args[3]);
    if (getenv("TTYD_PUZZLE_TRIES") != NULL && sTries[id] == 0) {
        /* (tests: the tries so far, to reach an offer without playing every wrong try) */
        sTries[id] = atoi(getenv("TTYD_PUZZLE_TRIES"));
    }
    printf("[puzzle-help] puzzle %d open in %s (%d tries so far)\n", id, sRoom.map, sTries[id]);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* CALL(portEvtPuzzleTry, id) */
int portEvtPuzzleTry(EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    portPuzzleHelpTry((int)evtGetValue(event, event->args[0]));
    return EVT_RETURN_DONE;
}

/* CALL(portEvtPuzzlePress, id) */
int portEvtPuzzlePress(EventEntry* event, int isFirstCall) {
    const int id = (int)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (valid(id) && ++sPresses[id] >= PRESSES_PER_TRY) {
        sPresses[id] = 0;
        portPuzzleHelpTry(id);
    }
    return EVT_RETURN_DONE;
}

/* the game side is Aurora's (puzzle_help_aurora.c); the headless build has no partner's words */
__attribute__((weak)) int portPuzzleHelpAsk(void) {
    return 0;
}
