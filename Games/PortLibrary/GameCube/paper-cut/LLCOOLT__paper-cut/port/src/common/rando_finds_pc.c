/* The randomizer's finds and seeds, the game's side (port/include/port/rando_seeds.h): the importance notices, the
 * seeds played noted as the file is played, and the Shine Sprite hunt's goal notice.
 *
 * Tests: "[randofinds] ..." lines. */
#include "port/rando_seeds.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/open_world.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "data/item_data.h"
#include "driver/fadedrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <dolphin/os.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_NOTICES 6
#define POLL_FRAMES 20
#define NOTE_FRAMES 300

/* --- the notices --- */

int portRandoImportanceOn(void) {
    static int* sKey;
    if (sKey == NULL) {
        sKey = portSettingsDeclare("rando_importance", 1, 0, 1);
    }
    return portLabOn("rando_importance") && sKey != NULL && *sKey != 0 && !portReplayActive();
}

static const char* const kWord[4] = {"Filler", "Useful", "Needed to win", "Trap"};
/* Archipelago's colours, as pale tints of the game's paper so the ink stays readable: filler cyan, useful blue,
   progression plum, trap salmon */
static const unsigned kTint[4] = {0xCFF5F5FFu, 0xD2DEFFFFu, 0xE2D2FFFFu, 0xFFD6CCFFu};

static struct {
    char text[200];
    int kind;
} sNotice[MAX_NOTICES];
static int sNotices, sNoticeAge;

static void queue(int kind, const char* gameName) {
    if (kind < 0 || kind > 3 || sNotices >= MAX_NOTICES) {
        return;
    }
    snprintf(sNotice[sNotices].text, sizeof(sNotice[0].text), "%s\n%s", portTrGame(kWord[kind]), gameName);
    sNotice[sNotices].kind = kind;
    sNotices++;
    printf("[randofinds] %s: %s\n", kWord[kind], gameName);
    fflush(stdout);
}

void portRandoImportanceNotice(int kind, const char* name) {
    char made[160];
    if (!portRandoImportanceOn() || name == NULL) {
        return;
    }
    snprintf(made, sizeof(made), "%s", portUiGameTextMade(name)); /* (UTF-8 to the game's font) */
    queue(kind, made);
}

/* the item's name in the game's encoding, its tags taken out */
static void itemName(int item, char* out, size_t size) {
    const char* s = item > 0 && item < ITEM_TYPE_MAX ? msgSearch(itemDataTable[item].name) : NULL;
    size_t n = 0;
    while (s != NULL && *s != '\0' && n + 1 < size) {
        if (*s == '<' && strchr(s, '>') != NULL) {
            s = strchr(s, '>') + 1;
            continue;
        }
        out[n++] = *s == '\n' ? ' ' : *s;
        s++;
    }
    out[n] = '\0';
}

static int calm(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !winCheck() && fadeIsFinish() &&
           marioChkCtrl();
}

static void noticeFrame(void) {
    int last;
    if (sNotices == 0) {
        return;
    }
    last = sNotice[0].kind == 0 ? 150 : 270; /* (filler briefly: there's a lot of it) */
    if (!calm()) {
        if (sNoticeAge > 0) {
            sNoticeAge = last; /* (a menu or a scene over it: on to the next) */
        } else {
            return; /* (after the game's own "You got" window, never over it) */
        }
    }
    if (++sNoticeAge > last) {
        memmove(&sNotice[0], &sNotice[1], (size_t)(sNotices - 1) * sizeof(sNotice[0]));
        sNotices--;
        sNoticeAge = 0;
        return;
    }
    portUiPostNoticeTint("rando-find", PORT_UI_AT_TOP, PORT_UI_TITLED | (sNoticeAge == 1 ? PORT_UI_SOUND : 0),
                         kTint[sNotice[0].kind], sNotice[0].text);
}

/* --- the seeds played --- */

static int chaptersEnded(void) {
    static const short kEnd[8] = {
        STORY_STG1_END_TO_STAGE_2,         STORY_STG2_END_TO_GLITZVILLE,   STORY_STG3_END_TO_STAGE_4,
        STORY_STG4_END_OFF_TO_THE_KEYS,    STORY_STG5_END_THE_TRAIN_LEAVES, STORY_STG6_END_ULTRA_HAMMER,
        STORY_STG7_END_TO_THE_LAST_DUNGEON, STORY_STG8_END_AFTER_THE_BATTLE,
    };
    int c, n = 0;
    for (c = 0; c < 8; c++) {
        const int story = portOpenOn() ? portOpenChapterStory(c + 1) : swByteGet(GSW_STORY_PROGRESS);
        n += story >= kEnd[c];
    }
    return n;
}

static void noteSeed(void) {
    PortRandoPlayed p;
    int open = 0, stars = 0, i;
    const char* link = portRandoPlayedLink(&open);
    unsigned mask;
    time_t now;
    struct tm* local;
    if (link == NULL || link[0] == '\0' || !portLabOn("seeds_played")) {
        return;
    }
    memset(&p, 0, sizeof(p));
    now = time(NULL);
    local = localtime(&now);
    if (local != NULL) {
        strftime(p.first, sizeof(p.first), "%Y-%m-%d", local);
    }
    p.last = (long long)now;
    snprintf(p.link, sizeof(p.link), "%s", link);
    p.open = open;
    p.slot = gp->saveSlot >= 0 && gp->saveSlot <= 3 ? (int)gp->saveSlot + 1 : 0;
    p.chapters = chaptersEnded();
    mask = pouchGetPtr()->starPowersObtained & 0xFEu;
    for (i = 1; i <= 7; i++) {
        stars += (mask >> i) & 1;
    }
    p.stars = stars;
    p.finished = p.chapters >= 8;
    p.seconds = (int)OSTicksToSeconds(gp->retraceLocalTime);
    portRandoPlayedNote(&p);
    {
        static char sTold[100];
        if (strcmp(sTold, link) != 0) {
            snprintf(sTold, sizeof(sTold), "%s", link);
            printf("[randofinds] seed played: %s (file %d, %s), chapters %d, stars %d\n", link, p.slot,
                   open ? "open world" : "classic", p.chapters, p.stars);
            fflush(stdout);
            portDiscoverReady("seeds_played");
            portDiscoverReady("rando_importance");
        }
    }
}

/* --- the frame --- */

void portRandoFindsFrame(void) {
    static unsigned sTick;
    const SequenceType seq = seqGetSeq();
    if (gp == NULL || seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_LOGO || seq == SEQ_GAME_OVER) {
        portRandoFindsForget(); /* (a file loaded: what it has found isn't new) */
        if (seq == SEQ_TITLE || seq == SEQ_LOAD) {
            sNotices = 0;
        }
        return;
    }
    if (seq != SEQ_GAME || pouchGetPtr() == NULL || portReplayActive()) {
        return;
    }
    sTick++;
    if (sTick % POLL_FRAMES == 0) {
        long long items[8];
        int kinds[8], n, k;
        n = portRandoNewFinds(items, kinds, 8);
        if (n > 4) {
            n = 0; /* (many at once: a state loaded or a save, not finds) */
        }
        for (k = 0; k < n && portRandoImportanceOn(); k++) {
            char name[100];
            const int game = portRandoGameItem(items[k]);
            if (game > 0) {
                itemName(game, name, sizeof(name));
            } else {
                snprintf(name, sizeof(name), "%s", portUiGameTextMade(portRandoItemApName(items[k])));
            }
            if (name[0] != '\0') {
                queue(kinds[k], name);
                portDiscoverUsed("rando_importance");
            }
        }
        portOpenShineGoalCheck();
    }
    if (sTick % NOTE_FRAMES == 0) {
        noteSeed();
    }
    noticeFrame();
}
