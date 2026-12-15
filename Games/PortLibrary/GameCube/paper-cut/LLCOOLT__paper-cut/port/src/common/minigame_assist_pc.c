/* Minigame assists (port/include/port/minigame_assist.h). */
#include <stdio.h>
#include <string.h>
#include "port/minigame_assist.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/mode_lending.h"
#endif

#define DANCE_AFTER (60 * 10) /* the dance's assist lasts this many frames after its last button check */

static int sDanceFrames; /* frames left of Peach's dance's assist (0: none) */

void portMinigameMark(int which) {
    if (which == PORT_MINIGAME_DANCE) {
        sDanceFrames = DANCE_AFTER;
    }
}

/* a choice's speed: 0 100% (off), 1-5 90% down to 50% (Game speed's choices) */
static int choiceSpeed(const char* key, int** cache) {
    if (*cache == NULL) {
        *cache = portSettingsDeclare(key, 0, 0, 5);
    }
    if (*cache == NULL || **cache <= 0) {
        return 100;
    }
    return 100 - 10 * (**cache < 5 ? **cache : 5);
}

static int which(void) {
    const char* map = gp != NULL ? gp->currentMapName : "";
    const int seq = (int)seqGetSeq();
    if (sDanceFrames > 0) {
        sDanceFrames--;
    }
    if (strcmp(map, "aji_17") != 0) {
        sDanceFrames = 0;
    }
    if (seq != SEQ_GAME) {
        return PORT_MINIGAME_NONE; /* (a battle, a map change, the menus outside the game) */
    }
    if (strncmp(map, "yuu_0", 5) == 0 && map[5] >= '0' && map[5] <= '3' && map[6] == '\0') {
        return PORT_MINIGAME_PARLOR;
    }
    if (sDanceFrames > 0) {
        return PORT_MINIGAME_DANCE;
    }
    if (strncmp(map, "kpa_", 4) == 0) {
        return PORT_MINIGAME_BOWSER;
    }
    return PORT_MINIGAME_NONE;
}

int portMinigameSpeedPct(void) {
    static int *sParlor, *sDance, *sBowser;
    static int sTold = 100;
    static const char* const kNames[] = {"", "the Pianta Parlor's game", "Peach's dance", "Bowser's stage"};
    const int w = which();
    int pct = 100;
    if (gp == NULL || portStateSyncOn()) {
        return 100; /* (online: both games keep the same pace) */
    }
#ifdef TTYD_BACKEND_AURORA
    if (portModeLending() != 0) {
        return 100; /* (a Paper Cut mode: its boards and records at the game's own speed) */
    }
#endif
    switch (w) {
    case PORT_MINIGAME_PARLOR:
        pct = choiceSpeed("minigame_parlor_speed", &sParlor);
        break;
    case PORT_MINIGAME_DANCE:
        pct = choiceSpeed("minigame_dance_speed", &sDance);
        break;
    case PORT_MINIGAME_BOWSER:
        pct = choiceSpeed("minigame_bowser_speed", &sBowser);
        break;
    default:
        break;
    }
    if (pct != sTold) {
        sTold = pct;
        if (pct < 100) {
            printf("[minigame] %s at %d%%\n", kNames[w], pct);
        } else {
            printf("[minigame] back to full speed\n");
        }
        fflush(stdout);
    }
    return pct;
}
