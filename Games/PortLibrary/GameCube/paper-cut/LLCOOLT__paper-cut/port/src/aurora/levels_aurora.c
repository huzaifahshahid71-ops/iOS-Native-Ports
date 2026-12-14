/* Levels: the hold, the play, the goals (port/include/port/levels.h, docs/MAP_EDITOR.md "Levels").
 *
 * The hold keeps the file's pouch, saved words and flags and Mario's room and spot as it begins, sets the story's
 * step to the level's, and puts all of it back as it ends (Mario taken back to his room and spot). Meanwhile
 * portModeLending says the pouch, the map and the words are lent: the game's own save (a Save Block) saves
 * nothing, and autosave, quick resume and the achievements keep out.
 *
 * A play goes from the level's start (its set's PORT_MT_START) and counts game frames (60 a second, the same on
 * every machine) until its goal: the goal spot reached, the coins or the level's items collected, every enemy of
 * the level beaten, or the timer lasted out; its timer running out first, a Game Over, or Mario leaving the
 * level's rooms ends it lost. A win's time is kept as the level's best (<user>/levels/best.txt) if it is. */
#include "port/hud.h"
#include "port/levels.h"
#include "port/playbill.h"
#include "port/results.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/mode_hud.h"
#include "port/ui_kit.h"
#include "port/view.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "icon_ids.h"
#include <demo/DEMOPad.h>
#include <dolphin/pad.h>
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/map_edits.h"
#include "port/mod_host.h"
#include "port/mode_lending.h"
#include "port/modes.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "driver/seqdrv.h"
#include "manager/evtmgr.h"
#include "port/platform.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "system.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- the file kept --- */

static struct {
    PouchData pouch;
    s32 gsw0;
    u32 gswf[sizeof(((GlobalWork*)0)->gswf) / sizeof(u32)];
    u8 gsw[sizeof(((GlobalWork*)0)->gsw)];
    u32 lswf[sizeof(((GlobalWork*)0)->lswf) / sizeof(u32)];
    u8 lsw[sizeof(((GlobalWork*)0)->lsw)];
    char room[16];
    float pos[3];
} sFile;

static int sHeld;      /* the file kept (sFile) */
static int sReturning; /* the hold over: Mario on his way back to sFile's room and spot */
static int sStory;

/* asks (any thread): taken by the game's frame */
static int sAskHold = -1; /* __atomic: the story's step of a hold asked, -1 none */
static int sAskEnd;       /* __atomic */
static int sAskGo;        /* __atomic, with sGoRoom and sGoPos set first */
static char sGoRoom[16];
static float sGoPos[3];

static int sGoing;  /* a go under way: 1 map change asked, 2 done (Mario there) */
static int sForceChange; /* the next go changes the map even to the room it is in (the story's step changed) */
static char sGoingRoom[16];
static float sGoingPos[3];

static void keep(void) {
    sFile.pouch = *pouchGetPtr();
    sFile.gsw0 = gp->gsw0;
    memcpy(sFile.gswf, gp->gswf, sizeof(sFile.gswf));
    memcpy(sFile.gsw, gp->gsw, sizeof(sFile.gsw));
    memcpy(sFile.lswf, gp->lswf, sizeof(sFile.lswf));
    memcpy(sFile.lsw, gp->lsw, sizeof(sFile.lsw));
    snprintf(sFile.room, sizeof(sFile.room), "%s", gp->currentMapName);
    if (marioGetPtr() != NULL) {
        sFile.pos[0] = marioGetPtr()->position.x;
        sFile.pos[1] = marioGetPtr()->position.y;
        sFile.pos[2] = marioGetPtr()->position.z;
    }
}

/* the file's words and flags back (and the pouch: a level's coins, items and hurts aren't the file's) */
static void giveBack(void) {
    *pouchGetPtr() = sFile.pouch;
    portStatusWinSnap(); /* (the file's pouch shown as it is, never counted down from the mode's and blinked) */
    gp->gsw0 = sFile.gsw0;
    memcpy(gp->gswf, sFile.gswf, sizeof(sFile.gswf));
    memcpy(gp->gsw, sFile.gsw, sizeof(sFile.gsw));
    memcpy(gp->lswf, sFile.lswf, sizeof(sFile.lswf));
    memcpy(gp->lsw, sFile.lsw, sizeof(sFile.lsw));
}

/* the level's state from its start: the file's words again, the story's step the level's, the file's pouch */
static void fresh(void) {
    giveBack();
    swByteSet(0, sStory);
}

void portLevelHoldBegin(int story) {
    __atomic_store_n(&sAskHold, story < 0 ? 0 : story > PORT_LEVEL_STORY_MAX ? PORT_LEVEL_STORY_MAX : story,
                     __ATOMIC_SEQ_CST);
}

void portLevelHoldEnd(void) {
    __atomic_store_n(&sAskEnd, 1, __ATOMIC_SEQ_CST);
}

int portLevelHeld(void) {
    return sHeld || sReturning || __atomic_load_n(&sAskHold, __ATOMIC_SEQ_CST) >= 0;
}

static int sAskStop; /* (defined with the asks below) */

int portLevelHoldKept(void) {
    return sHeld && !__atomic_load_n(&sAskEnd, __ATOMIC_SEQ_CST) && __atomic_load_n(&sAskStop, __ATOMIC_SEQ_CST) != 2;
}

void portLevelGo(const char* room, const float pos[3]) {
    snprintf(sGoRoom, sizeof(sGoRoom), "%s", room != NULL ? room : "");
    memcpy(sGoPos, pos, sizeof(sGoPos));
    __atomic_store_n(&sAskGo, 1, __ATOMIC_SEQ_CST);
}

int portLevelArrived(void) {
    return sHeld && sGoing == 2 && __atomic_load_n(&sAskGo, __ATOMIC_SEQ_CST) == 0;
}

/* Mario free in the field (not a map change, a battle, a scene) */
static int fieldFree(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioGetPtr() != NULL &&
           marioChkCtrl();
}

/* --- the play --- */

static int sPlaying;
static PortLevelStatus sStatus;
static int sAskPlay;    /* __atomic: a play asked (sAskRules set first) */
static int sAskRestart; /* __atomic */
static int sAskStop;    /* __atomic: 1 the play over, 2 the hold too */
static PortLevelRules sAskRules;
static int sLastCoins;
static int sCoinsKept; /* coins pouchAddCoin kept out of the pouch since the last play frame (portLevelCoinsKept) */

/* mario_pouch.c's pouchAddCoin: while a level holds the file (editing or playing it), coins gained are the level's
 * and never reach the pouch, so the HUD's count never rises (custom levels never pay coins: the pouch is the file's
 * and goes back as it was at the end anyway). Spending still spends. 1: kept out (counted for a coins goal) */
int portLevelCoinsKept(int coins) {
    if (coins <= 0 || !sHeld || sReturning) {
        return 0;
    }
    if (sPlaying && sStatus.started && sStatus.result == PORT_LEVEL_RUNNING) {
        sCoinsKept += coins;
    }
    return 1;
}

static void bestPath(char* out, size_t size) {
    snprintf(out, size, "%s/levels/best.txt", portSettingsUserPath());
}

/* the level's best time's frames (0 none) */
static unsigned bestOf(const char* id) {
    char path[1024], line[160];
    unsigned best = 0;
    FILE* f;
    bestPath(path, sizeof(path));
    f = portFopen(path, "r");
    if (f == NULL) {
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char key[64];
        unsigned frames = 0;
        if (sscanf(line, "%63s %u", key, &frames) == 2 && strcmp(key, id) == 0) {
            best = frames;
        }
    }
    fclose(f);
    return best;
}

static void bestWrite(const char* id, unsigned frames) {
    char path[1024], line[160];
    char* kept = NULL;
    size_t keptLen = 0;
    FILE* f;
    bestPath(path, sizeof(path));
    /* the others' lines kept, this level's written anew */
    f = portFopen(path, "r");
    while (f != NULL && fgets(line, sizeof(line), f) != NULL) {
        char key[64];
        unsigned n = 0;
        if (sscanf(line, "%63s %u", key, &n) == 2 && strcmp(key, id) != 0) {
            const size_t len = strlen(line);
            char* grown = (char*)realloc(kept, keptLen + len + 1);
            if (grown == NULL) {
                break;
            }
            kept = grown;
            memcpy(kept + keptLen, line, len + 1);
            keptLen += len;
        }
    }
    if (f != NULL) {
        fclose(f);
    }
    f = portFileWriteOpen(path, "w");
    if (f != NULL) {
        if (kept != NULL) {
            fputs(kept, f);
        }
        fprintf(f, "%s %u\n", id, frames);
        portFileWriteClose(f, path);
    }
    free(kept);
}

/* the start of the level's set, into the asked go; 0 none */
static int goToStart(void) {
    char room[16];
    PortMapThing t;
    if (!portMapEditsLevelFind(PORT_MT_START, room, &t)) {
        return 0;
    }
    portLevelGo(room, t.pos);
    return 1;
}

static void playStart(void) {
    PortMapThing goal;
    memset(&sStatus, 0, sizeof(sStatus));
    sStatus.playing = 1;
    sStatus.rules = sAskRules;
    sStatus.best = bestOf(sStatus.rules.id);
    if (portMapEditsLevelFind(PORT_MT_GOAL, sStatus.goalRoom, &goal)) {
        memcpy(sStatus.goalPos, goal.pos, sizeof(sStatus.goalPos));
        sStatus.goalRadius = goal.radius > 0.0f ? goal.radius : 40.0f;
    }
    sStory = sStatus.rules.story;
    sPlaying = 1;
    fresh();
    portMapEditsLevelReset();
    if (!goToStart()) {
        printf("[levels] %s: no start\n", sStatus.rules.name);
        fflush(stdout);
        sPlaying = 0;
        sStatus.playing = 0;
        return;
    }
    printf("[levels] play: %s (goal %d, %d, timer %d s, story %d)\n", sStatus.rules.name, sStatus.rules.goal,
           sStatus.rules.goalCount, sStatus.rules.timeLimit, sStatus.rules.story);
    fflush(stdout);
}

static int sAdded; /* the play's level came from a code or a file (portLevelPlayAdded) */

static void finish(int result) {
    const char* const kNames[] = {"running", "won", "time up", "lost", "left the level's rooms"};
    sStatus.result = result;
    if (result == PORT_LEVEL_WON && sStatus.rules.id[0] != '\0' &&
        (sStatus.best == 0 || sStatus.frames < sStatus.best)) {
        sStatus.newBest = 1;
        sStatus.best = sStatus.frames;
        bestWrite(sStatus.rules.id, sStatus.frames);
    }
    printf("[levels] %s: %s in %u frames (%.2f s)%s\n", sStatus.rules.name, kNames[result], sStatus.frames,
           (double)sStatus.frames / 60.0, sStatus.newBest ? ", a new best" : "");
    fflush(stdout);
    /* the Playbill (port/playbill.h): a level finished is the editors' run; someone else's (added from a code or
       a file) won, their goal "played" and rank 3 (after a room made 1 and a level shared 2: map_editor.cpp) */
    if (result != PORT_LEVEL_LEFT) {
        portModePlayed(PB_EDITOR);
    }
    if (result == PORT_LEVEL_WON && sAdded) {
        portModeGoal(PB_EDITOR, "played");
        portModeRank(PB_EDITOR, 3);
    }
}

/* each frame of a play: the timer, the goal */
static void playFrame(void) {
    int items, coins, beaten, enemies, now;
    const MarioWork* mp = marioGetPtr();
    if (!sStatus.started) {
        if (sGoing == 2) {
            sStatus.started = 1;
            if (pouchGetPtr()->coins > sFile.pouch.coins) {
                pouchGetPtr()->coins = sFile.pouch.coins; /* (a coin at the start, taken before the timer ran) */
            }
            sLastCoins = pouchGetPtr()->coins;
            sCoinsKept = 0; /* (one before the start: the level's own coins count it, portMapEditsLevelCounts) */
            printf("[levels] %s: at the start, the timer runs\n", sStatus.rules.name);
            fflush(stdout);
        }
        return;
    }
    if (sStatus.result != PORT_LEVEL_RUNNING) {
        return;
    }
    sStatus.frames++;
    if (sStatus.frames <= 30) {
        /* the cutscene bars the editor's (or the results card's) held keys brought: gone at once with the start,
           not fading over the level's first half second across the timer's line (r62_adfix15 level_timer at 4:3
           and 21:9: grey bands at the top and the foot) */
        CameraEntry* cam = camGetPtr(CAMERA_2D);
        if (cam != NULL && !(cam->flags & CAM_FLAG_LETTER_BOX) && cam->letterBoxAlpha > 0) {
            cam->letterBoxAlpha = 0;
            printf("[levels] the cutscene bars cleared at the start (frame %d)\n", sStatus.frames);
            fflush(stdout);
        }
    }
    portMapEditsLevelCounts(&items, &coins, &beaten, &enemies);
    now = pouchGetPtr()->coins;
    if (sStatus.rules.goal == PORT_LEVEL_GOAL_COINS) {
        /* coins gained: the ones pouchAddCoin kept out of the pouch (portLevelCoinsKept), and any put in another
           way (a shop's spending doesn't take them back) */
        sStatus.progress += sCoinsKept + (now > sLastCoins ? now - sLastCoins : 0);
        if (coins > sStatus.progress) {
            /* the level's own coins taken (counted from its start): a coin at the start, taken as the level
               begins, was in the pouch before the timer ran, so the pouch alone missed it */
            sStatus.progress = coins;
        }
        sStatus.target = sStatus.rules.goalCount;
    } else if (sStatus.rules.goal == PORT_LEVEL_GOAL_ITEMS) {
        sStatus.progress = items;
        sStatus.target = sStatus.rules.goalCount;
    } else if (sStatus.rules.goal == PORT_LEVEL_GOAL_DEFEAT) {
        sStatus.progress = beaten;
        sStatus.target = enemies;
    }
    sCoinsKept = 0;
    if (now > sLastCoins) {
        /* a level's coins are the level's: counted above (its goal, its card), never the pouch's, so the HUD's
           count stays the file's (r62: x100 -> x101 read as a level paying real coins). Spending still spends.
           (A backstop: pouchAddCoin keeps them out already, portLevelCoinsKept; pinned here a frame late, the HUD
           had already shown x101 - r62_adfix12) */
        pouchGetPtr()->coins = (s16)sLastCoins;
        now = sLastCoins;
    }
    sLastCoins = now;
    /* out of the level's rooms (a room's own exit): the level is over */
    if (fieldFree() && !portMapEditsLevelHas(gp->currentMapName)) {
        finish(PORT_LEVEL_LEFT);
        return;
    }
    switch (sStatus.rules.goal) {
        case PORT_LEVEL_GOAL_REACH:
            if (mp != NULL && sStatus.goalRoom[0] != '\0' && strcmp(gp->currentMapName, sStatus.goalRoom) == 0) {
                const float dx = mp->position.x - sStatus.goalPos[0], dz = mp->position.z - sStatus.goalPos[2];
                const float dy = mp->position.y - sStatus.goalPos[1];
                if (dx * dx + dz * dz <= sStatus.goalRadius * sStatus.goalRadius && dy > -40.0f && dy < 100.0f) {
                    finish(PORT_LEVEL_WON);
                    return;
                }
            }
            break;
        case PORT_LEVEL_GOAL_COINS:
        case PORT_LEVEL_GOAL_ITEMS:
            if (sStatus.target > 0 && sStatus.progress >= sStatus.target) {
                finish(PORT_LEVEL_WON);
                return;
            }
            break;
        case PORT_LEVEL_GOAL_DEFEAT:
            if (enemies > 0 && beaten >= enemies) {
                finish(PORT_LEVEL_WON);
                return;
            }
            break;
        case PORT_LEVEL_GOAL_SURVIVE:
            if (sStatus.rules.timeLimit > 0 && sStatus.frames >= (unsigned)sStatus.rules.timeLimit * 60u) {
                finish(PORT_LEVEL_WON);
                return;
            }
            break;
        default:
            break;
    }
    if (sStatus.rules.goal != PORT_LEVEL_GOAL_SURVIVE && sStatus.rules.timeLimit > 0 &&
        sStatus.frames >= (unsigned)sStatus.rules.timeLimit * 60u) {
        finish(PORT_LEVEL_TIME_UP);
    }
}

void portLevelPlayBegin(const PortLevelRules* rules) {
    sAskRules = *rules;
    __atomic_store_n(&sAskPlay, 1, __ATOMIC_SEQ_CST);
    if (!sHeld) {
        portLevelHoldBegin(rules->story);
    }
}

void portLevelPlayRestart(void) {
    __atomic_store_n(&sAskRestart, 1, __ATOMIC_SEQ_CST);
}

void portLevelPlayStop(void) {
    __atomic_store_n(&sAskStop, 1, __ATOMIC_SEQ_CST);
}

void portLevelLeave(void) {
    __atomic_store_n(&sAskStop, 2, __ATOMIC_SEQ_CST);
}

int portLevelPlaying(void) {
    return sPlaying || __atomic_load_n(&sAskPlay, __ATOMIC_SEQ_CST);
}

void portLevelStatusGet(PortLevelStatus* out) {
    *out = sStatus;
    out->playing = sPlaying;
}

const char* portLevelRefusal(void) {
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return "Start it in the field, with a file loaded.";
    }
    if (portStateSyncOn() || portStateSyncLinked() || portStateSyncHostWorld()) {
        return "Not while playing online.";
    }
    if (portReplayActive()) {
        return "Not in a replay.";
    }
    if (portLevelHeld()) {
        return NULL; /* (the level's own: the editor's play, a restart) */
    }
    return portModeStartRefusal(); /* (another mode, indoors, a stretch of the story that a trip would undo) */
}

int portLevelStoryNow(void) {
    return gp == NULL ? 0 : sHeld ? (int)sFile.gsw0 : (int)gp->gsw0;
}

int portLevelLending(void) {
    return portLevelHeld() ? PORT_LEND_POUCH | PORT_LEND_MAP | PORT_LEND_WORDS : 0;
}

/* --- the frame --- */

/* $TTYD_LEVEL_TEST: the events alive as the hold ends and for a few frames after, each with its script (a crash
   at the hold's end ran a stale event: which one) */
static int sEvtDump;

static void evtDump(const char* when) {
    EventWork* w = evtGetWork();
    int i;
    if (w == NULL || w->entries == NULL) {
        return;
    }
    for (i = 0; i < w->count; i++) {
        const EventEntry* e = &w->entries[i];
        char a[96], b[96];
        if (!(e->flags & EVENT_ACTIVE)) {
            continue;
        }
        portSymbolName(e->restartFrom, a, sizeof(a));
        portSymbolName(e->nextCommand, b, sizeof(b));
        printf("[levels] event %s: id %d flags %02x start %p (%s) next %p (%s)\n", when, (int)e->eventId,
               (unsigned)e->flags, e->restartFrom, a, e->nextCommand, b);
    }
    fflush(stdout);
}

static void endHold(void) {
    if (sHeld && getenv("TTYD_LEVEL_TEST") != NULL) {
        evtDump("at the hold's end");
        sEvtDump = 4;
    }
    if (!sHeld) {
        return;
    }
    giveBack();
    sHeld = 0;
    sPlaying = 0;
    sStatus.playing = 0;
    sGoing = 0;
    portMapEditsLevelOn(0);
    portMapEditsLevelClear();
    printf("[levels] the hold over: the file's own again (story %d), back to %s\n", (int)gp->gsw0, sFile.room);
    fflush(stdout);
    /* the room loaded again even when it is the file's own at the file's step: a level's things placed live (a coin
       not taken, an enemy's dropped coins, its light) went only with a respawn that waits on running actions, and
       r62's 03_after still had a level coin lying in gor_01 after Leave. A fresh load has nothing of the level's */
    sReturning = 1;
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sFile.room, NULL);
}

static void frameHookPlay(void) {
    int story;
    if (gp == NULL) {
        return;
    }
    if (sEvtDump > 0) {
        char when[32];
        snprintf(when, sizeof(when), "%d frames after", 5 - sEvtDump);
        evtDump(when);
        sEvtDump--;
    }
    if (seqGetSeq() == SEQ_GAME_OVER || seqGetSeq() == SEQ_TITLE) {
        if (sHeld) {
            if (sPlaying && sStatus.result == PORT_LEVEL_RUNNING) {
                finish(PORT_LEVEL_LOST);
            }
            giveBack(); /* (the file loads anew anyway: nothing of the level's stays) */
            sHeld = 0;
            sPlaying = 0;
            sStatus.playing = 0;
            portMapEditsLevelOn(0);
            portMapEditsLevelClear();
            printf("[levels] the hold over (%s)\n", seqGetSeq() == SEQ_TITLE ? "the title" : "a Game Over");
            fflush(stdout);
        }
        sReturning = 0;
        sGoing = 0;
        __atomic_store_n(&sAskHold, -1, __ATOMIC_SEQ_CST);
        __atomic_store_n(&sAskGo, 0, __ATOMIC_SEQ_CST);
        __atomic_store_n(&sAskPlay, 0, __ATOMIC_SEQ_CST);
        return;
    }
    /* the hold asked: the file kept, the level's story */
    story = __atomic_load_n(&sAskHold, __ATOMIC_SEQ_CST);
    if (story >= 0 && fieldFree()) {
        __atomic_store_n(&sAskHold, -1, __ATOMIC_SEQ_CST);
        if (!sHeld) {
            keep();
            sHeld = 1;
            sReturning = 0;
            printf("[levels] the hold: the file kept (story %d, %s), the level's story %d\n", (int)sFile.gsw0,
                   sFile.room, story);
            fflush(stdout);
        }
        sForceChange = story != (int)gp->gsw0; /* (the room loaded again at the level's story by the first go) */
        sStory = story;
        swByteSet(0, story);
    }
    if (!sHeld) {
        /* back where the hold began */
        if (sReturning && fieldFree() && strcmp(gp->currentMapName, sFile.room) == 0) {
            portMapEditsPutMario(sFile.pos, 0.0f);
            sReturning = 0;
            printf("[levels] back at %.0f %.0f %.0f in %s\n", sFile.pos[0], sFile.pos[1], sFile.pos[2], sFile.room);
            fflush(stdout);
        } else if (sReturning && fieldFree() && strcmp(gp->currentMapName, sFile.room) != 0) {
            sReturning = 0; /* (somewhere else: a warp) */
        }
        if (__atomic_load_n(&sAskHold, __ATOMIC_SEQ_CST) >= 0 && !__atomic_load_n(&sAskEnd, __ATOMIC_SEQ_CST)) {
            return; /* (a hold asked, waiting for Mario to be free: its play and go wait with it) */
        }
        __atomic_store_n(&sAskGo, 0, __ATOMIC_SEQ_CST);
        __atomic_store_n(&sAskPlay, 0, __ATOMIC_SEQ_CST);
        __atomic_store_n(&sAskStop, 0, __ATOMIC_SEQ_CST);
        if (__atomic_exchange_n(&sAskEnd, 0, __ATOMIC_SEQ_CST)) {
            __atomic_store_n(&sAskHold, -1, __ATOMIC_SEQ_CST); /* (asked and taken back before it began) */
        }
        return;
    }
    if (__atomic_exchange_n(&sAskEnd, 0, __ATOMIC_SEQ_CST)) {
        endHold();
        return;
    }
    if (__atomic_exchange_n(&sAskPlay, 0, __ATOMIC_SEQ_CST)) {
        playStart();
    }
    if (__atomic_exchange_n(&sAskRestart, 0, __ATOMIC_SEQ_CST) && sPlaying) {
        const PortLevelRules rules = sStatus.rules;
        sAskRules = rules;
        playStart();
    }
    {
        const int stop = __atomic_exchange_n(&sAskStop, 0, __ATOMIC_SEQ_CST);
        if (stop != 0) {
            if (sPlaying && sStatus.result == PORT_LEVEL_RUNNING) {
                printf("[levels] %s: left after %u frames\n", sStatus.rules.name, sStatus.frames);
                fflush(stdout);
            }
            sPlaying = 0;
            sStatus.playing = 0;
            if (stop == 2) {
                endHold();
                return;
            }
        }
    }
    /* a go: the map change, then Mario at the spot once free */
    if (__atomic_exchange_n(&sAskGo, 0, __ATOMIC_SEQ_CST)) {
        snprintf(sGoingRoom, sizeof(sGoingRoom), "%s", sGoRoom);
        memcpy(sGoingPos, sGoPos, sizeof(sGoingPos));
        sGoing = 1;
        if (strcmp(gp->currentMapName, sGoingRoom) != 0 || sForceChange) {
            sForceChange = 0;
            printf("[levels] to %s\n", sGoingRoom);
            fflush(stdout);
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, sGoingRoom, NULL);
        } else {
            portMapEditsRespawn(); /* (here: its things placed again, instantly) */
        }
    }
    if (sGoing == 1 && fieldFree() && strcmp(gp->currentMapName, sGoingRoom) == 0) {
        portMapEditsPutMario(sGoingPos, 0.0f);
        sGoing = 2;
        printf("[levels] at %.0f %.0f %.0f in %s\n", sGoingPos[0], sGoingPos[1], sGoingPos[2], sGoingRoom);
        fflush(stdout);
    }
    if (sPlaying) {
        playFrame();
    }
}

/* --- what a play shows over the game, in the game's own look (port/ui_kit.h) ---
 *
 * The goal's marker (a Star Point's icon over the spot, "Goal" under it), the timer's two keys (Start again,
 * Leave: the mouse and a finger; a controller's Back held and F4 start it again too, the Start menu's Leave the
 * level leaves: levels.cpp, mode_leave_aurora.c) and the results card (Play again, Edit when played from the
 * editor, Leave: the stick or the d-pad and A, a click or a tap). The timer's line is the modes' box (levels.cpp).
 * Drawn with the 2D camera (y up, x about the middle). */

#define HUD_KEY_W 120.0f
#define HUD_KEY_H 28.0f
#define HUD_KEY_GAP 12.0f
#define CARD_W 300.0f
#define CARD_ROW 26.0f
#define CARD_KEY_H 30.0f
#define CARD_KEYS_MAX 3

enum { CARD_AGAIN, CARD_EDIT, CARD_LEAVE };

static int sEditable;          /* the play came from the editor (its card offers Edit) */
static int sHudUp;             /* the timer's keys drawn this frame */
static float sHudTop;          /* their top (2D units) */
static float sHudDx;           /* their move across off the touch controls (hudFrame) */
static PortUiOpen sCardUi;     /* the results card opening and closing as the game's windows */
static int sCardUp;            /* the card has the controls */
static int sCardKeysOff;       /* Mario's keys taken while it does */
static int sCardCursor;
static int sCardKeys[CARD_KEYS_MAX];
static int sCardKeyCount;
static float sCardX, sCardY, sCardH, sCardKeyTop; /* as last drawn (the pointer's hit test) */
static PortLevelStatus sCardStatus;  /* what it shows (kept while it closes) */

void portLevelPlayEditable(int on) {
    sEditable = on != 0;
    sAdded = 0;
}

void portLevelPlayAdded(int on) {
    sAdded = on != 0;
}

int portLevelCardUp(void) {
    return sCardUp && !portResultsClosing(); /* (a key taken on the results screen: down as its window goes) */
}

static void timeText(unsigned frames, char* out, size_t size) {
    const unsigned ds = frames * 10u / 60u; /* (tenths, as the results screen and the timer's line) */
    snprintf(out, size, "%u:%02u.%u", ds / 600u, ds / 10u % 60u, ds % 10u);
}

/* a player's level name in the game's font: ASCII as it is, the rest marked */
static void nameText(const char* name, char* out, size_t size) {
    size_t i, n = 0;
    for (i = 0; name[i] != '\0' && n + 1 < size; i++) {
        const unsigned char c = (unsigned char)name[i];
        if (c >= 0x80 && (c & 0xC0) == 0x80) {
            continue; /* (a UTF-8 letter's later bytes: one mark for it) */
        }
        out[n++] = c < 0x80 && c != '<' && c != '>' ? (char)c : '?';
    }
    out[n] = '\0';
}

static float hudKeyX(int i) {
    return sHudDx + (i == 0 ? -HUD_KEY_W - HUD_KEY_GAP * 0.5f : HUD_KEY_GAP * 0.5f);
}

static const char* const kHudKeys[2] = {"Start again", "Leave"};

static void hudDisp(CameraId cam, void* param) {
    int i;
    (void)cam;
    (void)param;
    /* the goal: a Star Point's icon pulsing over its spot, "Goal" under it, both outlined over the picture */
    if (sStatus.rules.goal == PORT_LEVEL_GOAL_REACH && strcmp(sStatus.goalRoom, gp->currentMapName) == 0) {
        Vec at = {sStatus.goalPos[0], sStatus.goalPos[1] + 40.0f, sStatus.goalPos[2]}, out;
        getScreenPoint(&at, &out);
        if (portViewMirrored()) {
            out.x = -out.x;
        }
        {
            const float pulse = 1.0f + 0.12f * sinf((float)sStatus.frames * 0.1f);
            Vec pos = {out.x, out.y, 0.0f};
            if (pos.x > portUiHalfWidth() - 20.0f) {
                pos.x = portUiHalfWidth() - 20.0f;
            } else if (pos.x < -portUiHalfWidth() + 20.0f) {
                pos.x = -portUiHalfWidth() + 20.0f;
            }
            iconDispGxAlpha(&pos, ICON_DISP_2D, ICON_18C, 0xFF, 1.4f * pulse);
            portUiText(pos.x, pos.y - 18.0f, 0.7f, PORT_UI_WHITE, PORT_UI_CENTRE | PORT_UI_EDGE, 0.0f,
                       portUiGameText("Goal"));
        }
    }
    if (!sHudUp) {
        return;
    }
    for (i = 0; i < 2; i++) {
        const float x = hudKeyX(i);
        portUiKey(x, sHudTop, HUD_KEY_W, HUD_KEY_H, 0, 0xFF);
        portUiText(x + HUD_KEY_W * 0.5f, sHudTop - 4.0f, 0.75f, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   HUD_KEY_W - 10.0f, portUiGameText(kHudKeys[i]));
    }
}

static void hudFrame(void) {
    float gx, gy;
    const float bottom = portModeHudBoxesBottom(); /* (the boxes alone: the keys' own room is reserved below) */
    sHudTop = (bottom > 0.0f ? 240.0f - bottom * 480.0f : 200.0f) - 8.0f;
    {
        /* (off the touch controls on a phone, the pair together: under the top middle's row of buttons, J1's
           touch-overlap class) */
        float x = -HUD_KEY_W - HUD_KEY_GAP * 0.5f;
        portUiTouchPlace(&x, &sHudTop, HUD_KEY_W * 2.0f + HUD_KEY_GAP, HUD_KEY_H);
        sHudDx = x - (-HUD_KEY_W - HUD_KEY_GAP * 0.5f);
    }
    sHudUp = sPlaying && sStatus.result == PORT_LEVEL_RUNNING && sStatus.started && seqGetSeq() == SEQ_GAME &&
             !seqCheckSeq() && !gp->inBattle && !portModeHoldingBlack();
    if (!sHudUp) {
        return;
    }
    /* the keys' room under the timer's box: the kit's notices at the top (a Playbill payout, an achievement) go
       under them, not behind them (r64_levelslua level_timer_ui: "+10 tickets" showed between the two keys) */
    portModeHudReserveUnder(hudKeyX(0), hudKeyX(1) + HUD_KEY_W, sHudTop - HUD_KEY_H - 2.0f);
    /* a tap on a key is the key's (the touch controls hand it over instead of pressing A); a click too */
    portMenuTapZone(hudKeyX(0), sHudTop - HUD_KEY_H, hudKeyX(1) + HUD_KEY_W, sHudTop);
    if (!portReplayActive() && portMenuTapPeek(&gx, &gy) && gy <= sHudTop && gy >= sHudTop - HUD_KEY_H) {
        int i;
        for (i = 0; i < 2; i++) {
            if (gx >= hudKeyX(i) && gx <= hudKeyX(i) + HUD_KEY_W) {
                portMenuTapTake();
                portUiSfx(PORT_UI_SFX_OK);
                printf("[levels] the timer's %s (pointer)\n", kHudKeys[i]);
                fflush(stdout);
                if (i == 0) {
                    portLevelPlayRestart();
                } else {
                    portLevelLeave();
                }
                break;
            }
        }
    }
    dispEntry(CAMERA_2D, 512.0f, 1, hudDisp, NULL);
}

static const char* cardKeyName(int key) {
    return key == CARD_AGAIN ? "Play again" : key == CARD_EDIT ? "Edit" : "Leave";
}

static float cardKeyW(void) {
    return (CARD_W - 40.0f - (float)(sCardKeyCount - 1) * 10.0f) / (float)sCardKeyCount;
}

static float cardKeyX(int i) {
    return sCardX + 20.0f + (float)i * (cardKeyW() + 10.0f);
}

static void cardDisp(CameraId cam, void* param) {
    const PortLevelStatus* s = &sCardStatus;
    const char* title = s->result == PORT_LEVEL_WON       ? "Cleared!"
                        : s->result == PORT_LEVEL_TIME_UP ? "Time's up!"
                        : s->result == PORT_LEVEL_LEFT    ? "You left the level's rooms."
                                                          : "The level is over.";
    const float inner = CARD_W - 40.0f;
    char name[PORT_LEVEL_NAME], t[32];
    float y, a;
    int rows, i;
    unsigned char a8;
    (void)cam;
    (void)param;
    nameText(s->rules.name, name, sizeof(name));
    rows = portUiTextLines(0.9f, inner, name) + portUiTextLines(0.9f, inner, portUiGameText(title)) + 1 +
           (s->best > 0 ? 1 : 0) + (s->newBest ? 1 : 0);
    sCardH = 36.0f + (float)rows * CARD_ROW + 18.0f + CARD_KEY_H + 22.0f;
    a = portUiDialogFade(&sCardUi, sCardUp, sCardX, sCardY, CARD_W, sCardH, 0x50);
    if (a <= 0.0f) {
        return;
    }
    a8 = (unsigned char)(255.0f * a);
    portUiTitleTab(sCardX + CARD_W * 0.5f, sCardY + 14.0f, 150.0f, portUiGameText("Results"), a8);
    y = sCardY - 30.0f;
    y -= CARD_ROW * (float)portUiText(sCardX + 20.0f, y, 0.9f, portUiFade(PORT_UI_INK, a), PORT_UI_LEFT, inner, name);
    y -= CARD_ROW * (float)portUiText(sCardX + 20.0f, y, 0.9f,
                                      portUiFade(s->result == PORT_LEVEL_WON ? PORT_UI_GOLD : PORT_UI_INK, a),
                                      PORT_UI_LEFT, inner, portUiGameText(title));
    portUiFlat(sCardX + 20.0f, y - 6.0f, inner, 2.0f, portUiFade(PORT_UI_GREY, a), 1.0f); /* (the help box's rule) */
    y -= 14.0f;
    timeText(s->frames, t, sizeof(t));
    y -= CARD_ROW * (float)portUiText(sCardX + 20.0f, y, 0.8f, portUiFade(PORT_UI_INK, a), PORT_UI_LEFT, inner,
                                      portUiGameFormat("Time: %s", t));
    if (s->best > 0) {
        timeText(s->best, t, sizeof(t));
        y -= CARD_ROW * (float)portUiText(sCardX + 20.0f, y, 0.8f, portUiFade(PORT_UI_INK, a), PORT_UI_LEFT, inner,
                                          portUiGameFormat("Best: %s", t));
    }
    if (s->newBest) {
        y -= CARD_ROW * (float)portUiText(sCardX + 20.0f, y, 0.8f, portUiFade(PORT_UI_GOLD, a), PORT_UI_LEFT, inner,
                                          portUiGameText("A new best!"));
    }
    y -= 8.0f;
    sCardKeyTop = y;
    for (i = 0; i < sCardKeyCount; i++) {
        const float x = cardKeyX(i);
        portUiKey(x, y, cardKeyW(), CARD_KEY_H, i == sCardCursor, a8);
        portUiText(x + cardKeyW() * 0.5f, y - 5.0f, 0.75f, portUiFade(PORT_UI_INK, a), PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   cardKeyW() - 8.0f, portUiGameText(cardKeyName(sCardKeys[i])));
    }
    if (sCardUp && a >= 1.0f) {
        portUiCursor(cardKeyX(sCardCursor), y - CARD_KEY_H * 0.5f);
    }
}

static void cardRelease(void) {
    sCardUp = 0;
    if (sCardKeysOff) {
        sCardKeysOff = 0;
        marioKeyOn();
    }
}

static void cardTake(int i, const char* how) {
    const int key = sCardKeys[i];
    portUiSfx(PORT_UI_SFX_OK);
    printf("[levels] results card: %s (%s)\n", cardKeyName(key), how);
    fflush(stdout);
    cardRelease();
    if (key == CARD_AGAIN) {
        portLevelPlayRestart();
    } else if (key == CARD_EDIT) {
        portLevelPlayStop(); /* (the editor opens again: the hold is its) */
    } else {
        portLevelLeave();
    }
}

/* the play's end on the shared results screen (port/include/port/results.h): its buttons are the card's keys
   (Play again, Edit when played from the editor, Leave), named alike, so flows' card:NAME finds them too */
static int sReopenWait; /* frames before the card may come up again after a key taken on the screen */
static int levelResultsAct(unsigned action) {
    const int want = action == PORT_RESULTS_RETRY ? CARD_AGAIN : action == PORT_RESULTS_NEXT ? CARD_EDIT : CARD_LEAVE;
    int i;
    for (i = 0; i < sCardKeyCount; i++) {
        if (sCardKeys[i] == want) {
            sReopenWait = 40; /* (the play's restart clears its result a few frames on: no card again before) */
            cardTake(i, portResultsPickedBy()); /* ("A", "pointer": the card's own words for the tests) */
            return 1;
        }
    }
    return 1;
}

static void levelResults(void) {
    const PortLevelStatus* s = &sStatus;
    char progress[32];
    const unsigned long long ms = (unsigned long long)s->frames * 1000ULL / 60ULL;
    portResultsBegin("levels", "Your levels", /* (the mode's name, as the other modes' tabs: not the editor's) */
                     s->result == PORT_LEVEL_WON    ? PORT_RESULTS_WON
                     : s->result == PORT_LEVEL_LEFT ? PORT_RESULTS_LEFT
                                                    : PORT_RESULTS_LOST,
                     PORT_RESULTS_NO_RECORDS); /* (a level keeps its own best: levels' bestWrite) */
    portResultsSubtitle(s->rules.name);
    portResultsTime(ms, s->newBest ? 0 : (unsigned long long)s->best * 1000ULL / 60ULL);
    /* (the level keeps its own best, so the shared screen keeps no record: its "New best!" is the level's) */
    portResultsNewBest(s->newBest && s->result == PORT_LEVEL_WON);
    /* what the level asked (the editor's own words for its goals), how far, and its timer: the card had a time and
       a bare "2/2" alone */
    if (s->rules.goal >= 0 && s->rules.goal < PORT_LEVEL_GOAL_COUNT) {
        static const char* const kGoal[PORT_LEVEL_GOAL_COUNT] = {"Free play",     "Reach the goal",   "Collect coins",
                                                                 "Collect items", "Beat every enemy", "Last out the timer"};
        portResultsStat("Goal", kGoal[s->rules.goal]);
    }
    if (s->target > 0) {
        snprintf(progress, sizeof(progress), "%d/%d", s->progress, s->target);
        portResultsStat("Progress", progress);
    }
    if (s->rules.timeLimit > 0) {
        snprintf(progress, sizeof(progress), "%d:%02d", s->rules.timeLimit / 60, s->rules.timeLimit % 60);
        portResultsStat("Time limit", progress);
    }
    if (s->result == PORT_LEVEL_TIME_UP) {
        portResultsFell(NULL, "Time's up!");
    }
    portResultsActions(PORT_RESULTS_RETRY | (sEditable ? PORT_RESULTS_NEXT : 0u) | PORT_RESULTS_LEAVE, levelResultsAct);
    portResultsRetryLabel("Play again");
    portResultsNextLabel("Edit");
    portResultsShow(PORT_RESULTS_NOW);
}

static void cardFrame(void) {
    u32 trg;
    float gx, gy;
    int point, i;
    const int want = sPlaying && sStatus.result != PORT_LEVEL_RUNNING && seqGetSeq() == SEQ_GAME;
    if (!want) {
        if (sCardUp) {
            cardRelease();
        }
        if (sCardUi.live || sCardUi.closing) {
            dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL); /* (closing: its contents fade out with it) */
        }
        return;
    }
    if (!sCardUp) {
        /* (up once a result comes: kept up until a key is taken or the play ends) */
        if (sReopenWait > 0) {
            sReopenWait--;
            return;
        }
        if (sCardUi.live || seqCheckSeq() || gp->inBattle) {
            if (sCardUi.live || sCardUi.closing) {
                dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL);
            }
            return;
        }
        sCardUp = 1;
        sCardStatus = sStatus;
        sCardKeyCount = 0;
        sCardKeys[sCardKeyCount++] = CARD_AGAIN;
        if (sEditable) {
            sCardKeys[sCardKeyCount++] = CARD_EDIT;
        }
        sCardKeys[sCardKeyCount++] = CARD_LEAVE;
        sCardCursor = 0;
        /* (beside Mario, not over him: he stands in the picture's middle) */
        sCardX = portUiHalfWidth() * 0.46f - CARD_W * 0.5f;
        if (sCardX + CARD_W > portUiHalfWidth() - 12.0f) {
            sCardX = portUiHalfWidth() - 12.0f - CARD_W;
        }
        sCardY = 130.0f;
        if (!marioKeyOffChk()) {
            marioKeyOff();
            sCardKeysOff = 1;
        }
        printf("[levels] results card up: %d keys%s\n", sCardKeyCount, sEditable ? " (Edit among them)" : "");
        fflush(stdout);
        levelResults();
    }
    sCardStatus = sStatus;
    if (portResultsUp() != 0) {
        return; /* (the shared results screen has the keys: its buttons are the card's, levelResultsAct) */
    }
    if (portUiOpenAge(&sCardUi) >= PORT_UI_OPEN_FRAMES) {
        trg = portMenuButtons(0, keyGetButtonTrg(0)); /* (the controller's own confirm: port/menu_buttons.h) */
        /* the stick and the keyboard's arrows turn the cursor as the d-pad does */
        trg |= ((keyGetDirTrg(0) & DEMO_STICK_LEFT) ? PAD_BUTTON_LEFT : 0u) |
               ((keyGetDirTrg(0) & DEMO_STICK_RIGHT) ? PAD_BUTTON_RIGHT : 0u);
        if (trg & PAD_BUTTON_LEFT) {
            sCardCursor = (sCardCursor + sCardKeyCount - 1) % sCardKeyCount;
            portUiSfx(PORT_UI_SFX_MOVE);
        } else if (trg & PAD_BUTTON_RIGHT) {
            sCardCursor = (sCardCursor + 1) % sCardKeyCount;
            portUiSfx(PORT_UI_SFX_MOVE);
        } else if (trg & PAD_BUTTON_A) {
            cardTake(sCardCursor, "A");
            dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL); /* (its close starts this frame) */
            return;
        }
        /* the mouse's pointer and click, a finger's tap: a key of the card (none in a replay) */
        point = portReplayActive() ? 0 : portMenuPoint(&gx, &gy);
        if (point != 0 && gy <= sCardY && gy >= sCardY - sCardH) {
            const float keyTop = sCardKeyTop;
            for (i = 0; i < sCardKeyCount; i++) {
                if (gx >= cardKeyX(i) && gx <= cardKeyX(i) + cardKeyW() && gy <= keyTop && gy >= keyTop - CARD_KEY_H) {
                    if (point == 1) {
                        cardTake(i, "pointer");
                        dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL);
                        return;
                    }
                    if (sCardCursor != i) {
                        portUiSfx(PORT_UI_SFX_MOVE);
                    }
                    sCardCursor = i;
                }
            }
        }
    }
    dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL);
}

int portLevelCardKeyAt(const char* want, float* gx, float* gy) {
    int i;
    if (!sCardUp || sCardUi.closing) {
        return 0;
    }
    if (portResultsUp() != 0) {
        return portResultsButtonAt(want, gx, gy); /* (the shared screen's button of that name) */
    }
    for (i = 0; i < sCardKeyCount; i++) {
        if (strcmp(cardKeyName(sCardKeys[i]), want) == 0) {
            *gx = cardKeyX(i) + cardKeyW() * 0.5f;
            *gy = sCardKeyTop - CARD_KEY_H * 0.5f; /* (as last drawn: cardFrame's hit test) */
            return 1;
        }
    }
    return 0;
}

static void frameHook(void) {
    frameHookPlay();
    if (gp == NULL) {
        return;
    }
    if (seqGetSeq() == SEQ_GAME_OVER || seqGetSeq() == SEQ_TITLE) {
        cardRelease();
        sHudUp = 0;
        return;
    }
    hudFrame();
    cardFrame();
}

#include "port/hook_list.h"
#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portLevelsInit(void) {
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
