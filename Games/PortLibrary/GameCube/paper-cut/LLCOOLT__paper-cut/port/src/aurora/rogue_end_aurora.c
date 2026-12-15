/* The roguelike's end on the shared results screen (port/include/port/results.h; docs/ROGUELIKE.md): once Mario is
 * back in the field, the run won, lost or left, its time with a split a floor, the floors cleared, the tough fights
 * and bosses won, the coins, the picks taken and skipped, the medals and an encore opened, the run's code, the
 * battles' own numbers (the kit's recorder), and its buttons: Run again (the same seed, difficulty and floors), New
 * seed (the same with a new seed), Modes and Leave. The kit draws it in the game's window and takes every input. */
#include "rogue_internal.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/ui_kit.h"
#include "port/rogue.h"
#include "port/rogue_meta.h"
#include "port/tr.h"
#include "data/item_data.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* a translated line (UTF-8, the menu language: the kit's own texts' way), from four kept in turn */
static const char* fmt(const char* english, ...) {
    static char buf[4][128];
    static int n;
    char* out = buf[n++ & 3];
    va_list ap;
    va_start(ap, english);
    vsnprintf(out, sizeof(buf[0]), portTr(english), ap);
    va_end(ap);
    return out;
}

static int sOurs;     /* the screen up (or waiting for the field) is the run's */
static int sPostedFor = -1; /* the run end (portRogueResult's count) the screen was posted for */

static const char* difficultyKey(int d) {
    return d == ROGUE_EASY ? "easy" : d == ROGUE_HARD ? "hard" : d == ROGUE_OWN_RULES ? "own" : "normal";
}

static int act(unsigned action) {
    const char* why = NULL;
    sOurs = 0;
    if (action != PORT_RESULTS_RETRY && action != PORT_RESULTS_NEXT) {
        return 0; /* (Modes and Leave: the kit's own) */
    }
    if (!portRogueStartAgain(action == PORT_RESULTS_RETRY, &why)) {
        printf("[rogue] results: %s refused: %s\n", action == PORT_RESULTS_RETRY ? "run again" : "new seed",
               why != NULL ? why : "?");
    } else {
        printf("[rogue] results: %s\n", action == PORT_RESULTS_RETRY ? "run again" : "new seed");
    }
    fflush(stdout);
    return 1;
}

void rogueEndAsk(void) {
    const RogueMetaRun* m = rogueMetaRun();
    int result = 0, floor = 0, medals = 0, total = 0, f, choice, cleared;
    (void)total;
    unsigned long long ms = 0;
    const int floors = portRogueFloors();
    char key[48], code[16], where[32];
    if (portRogueNetFollowing()) {
        return; /* (a co-op guest: the host's run; its cards say it) */
    }
    portRogueResult(&result, &floor, &ms);
    portRogueLastMedals(&medals, &total); /* (the medals: the runs' score; the Playbill's tickets show themselves) */
    if (portRogueDaily()) {
        snprintf(key, sizeof(key), "rogue.daily");
    } else {
        snprintf(key, sizeof(key), "rogue.%s.%d.e%d", difficultyKey(portRogueDifficulty()), floors, m->encore);
    }
    portResultsBegin(key, "Roguelike",
                     result == ROGUE_WON ? PORT_RESULTS_WON : result == ROGUE_LOST ? PORT_RESULTS_LOST : PORT_RESULTS_LEFT,
                     portReplayActive() ? PORT_RESULTS_NO_RECORDS : 0);
    portResultsSubtitleInts("Floor %d of %d", floor, floors); /* (translated where it is drawn) */
    snprintf(where, sizeof(where), "%s", fmt("Floor %d of %d", floor, floors)); /* (the loss's "Fell at") */
    portResultsTime(ms, result == ROGUE_WON ? PORT_RESULTS_AUTO : 0);
    for (f = 1; f <= floor && f <= floors; f++) {
        const unsigned long long split = rogueFloorSplit(f);
        char label[32];
        if (split == 0) {
            continue; /* (a floor of an earlier sitting of a continued run: not timed) */
        }
        snprintf(label, sizeof(label), "%s", fmt("Floor %d", f));
        portResultsSplit(label, split, f < floor || result == ROGUE_WON);
    }
    cleared = result == ROGUE_WON ? floors : floor - 1;
    portResultsStatInt("Floors cleared", cleared < 0 ? 0 : cleared, PORT_RESULTS_HIGHER);
    portResultsStatInt("Tough fights won", m->elites, PORT_RESULTS_PLAIN);
    portResultsStatInt("Bosses beaten", m->bosses, PORT_RESULTS_PLAIN);
    portResultsStatInt("Coins earned", m->coins, PORT_RESULTS_PLAIN);
    portResultsStatInt("Picks taken", portRogueRunPicks(), PORT_RESULTS_PLAIN);
    portResultsStatInt("Picks skipped", m->skipped, PORT_RESULTS_PLAIN);
    portResultsStatInt("Medals", medals, PORT_RESULTS_HIGHER);
    if (m->encore > 0) {
        portResultsStatInt("Roguelike encore", m->encore, PORT_RESULTS_PLAIN);
    }
    portResultsBattleStats(NULL);
    if (result == ROGUE_WON && portRogueEncoreOpen() > m->encore) {
        portResultsRewardMade(itemDataTable[ITEM_SHOOTING_STAR].icon_id,
                              portUiGameFormat("Encore %d is open", portRogueEncoreOpen()));
    }
    choice = floors <= 5 ? 0 : floors <= 10 ? 1 : floors <= 20 ? 2 : 3;
    portRogueCode(portRogueSeed(), portRogueDifficulty(), choice, code, sizeof(code));
    portResultsCode("This run's code", code);
    if (result == ROGUE_LOST) {
        portResultsFell(where, portRogueResultCause()[0] != '\0' ? portRogueResultCause() : NULL);
    }
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_NEXT | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, act);
    portResultsRetryLabel("Run again");
    portResultsNextLabel("New seed");
    portResultsShow(PORT_RESULTS_IN_FIELD);
    sOurs = 1;
    sPostedFor = portRogueResult(&result, &floor, &ms);
    printf("[rogue] results posted: %s, floor %d of %d, %d tough, %d bosses, %d coins, %d skipped, code %s\n", key, floor,
           floors, m->elites, m->bosses, m->coins, m->skipped, code);
    fflush(stdout);
}

int portRogueEndShown(void) {
    int result, floor;
    unsigned long long ms;
    if (sOurs && portResultsUp() == 0) {
        sOurs = 0; /* (closed some other way) */
    }
    /* (the last run's end went to the results screen: no card of its own over the picture, shown or closed) */
    return sOurs || (sPostedFor >= 0 && sPostedFor == portRogueResult(&result, &floor, &ms));
}

int portRogueEndOpen(void) {
    return sOurs && portResultsUp() != 0;
}

int portRogueEndUp(void) {
    return portRogueEndOpen() && portResultsUp() == 2;
}
