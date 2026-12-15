/* Relay playthrough (port/include/port/play_together.h): who played which part of which chapter of a save, kept in
 * the save's own Paper Cut block, so the record goes with the save from one friend's device to the next.
 *
 * The record is up to RELAY_MAX parts. A part is a run of play by one name in one chapter: a new one starts when the
 * chapter changes (the story's GSW 0 passing a chapter's end, as save_info_pc.c counts them) or when the file is
 * played on a device whose name differs (the online name: Settings, Multiplayer). Each part keeps its play time (the
 * game's own clock, gp->retraceLocalTime, as the file select's) and its best fight won (the battle recap's numbers,
 * port/include/port/stats.h: the most enemies for the least damage, Stylish moves and Superguards counting).
 *
 * In the block: "relay.<i>=<chapter>|<seconds>|<enemies>,<stylish>,<superguards>,<damage>,<turns>|<name>" a part.
 * A save made with the setting off keeps the file's lines as they were; a copy keeps them (save_files.cpp). Plain C,
 * every build; nothing in a replay. */
#include "port/play_together.h"
#include "port/online_menu.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/stats.h"
#include "port/tr.h"
#include "driver/seqdrv.h"
#include "evt/evt_story.h"
#include "mario/mariost.h"
#include <dolphin/os.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RELAY_MAX 12
#define RELAY_NAME 24
#define RELAY_SHOWN 6 /* the Journal's page: the newest parts */

typedef struct Part {
    int chapter; /* 0 the prologue, 1-8, 9 after the story */
    long long ticks;
    int enemies, stylish, superguards, damage, turns, score; /* the best fight (score < 0: none yet) */
    char name[RELAY_NAME];
} Part;

static struct {
    Part part[RELAY_MAX];
    int count;
    char id[40];    /* the file's id these are of ("" a new file, not saved yet) */
    int known;      /* a file is in play and these are its parts */
    long long last; /* the game's clock last frame (0: none yet) */
    unsigned recap; /* the last battle recap counted */
} R;
static int sTitle; /* the title came since the last file was loaded: the next game is a new one */

/* GSW 0 at each chapter's end (as save_info_pc.c) */
static const s32 kEnd[] = {
    STORY_STG0_END_TO_STAGE_1,      STORY_STG1_END_TO_STAGE_2,       STORY_STG2_END_TO_GLITZVILLE,
    STORY_STG3_END_TO_STAGE_4,      STORY_STG4_END_OFF_TO_THE_KEYS,  STORY_STG5_END_THE_TRAIN_LEAVES,
    STORY_STG6_END_ULTRA_HAMMER,    STORY_STG7_END_TO_THE_LAST_DUNGEON, STORY_STG8_END_AFTER_THE_BATTLE,
};

static int chapterOf(s32 story) {
    int i;
    for (i = 0; i < (int)(sizeof(kEnd) / sizeof(kEnd[0])); i++) {
        if (story < kEnd[i]) {
            return i;
        }
    }
    return 9;
}

int portRelayOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("relay_play", 0, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

/* this device's name for the record: the online name ($TTYD_SYNC_NAME: tests, the headless build), else "Player" */
static void runner(char* out, size_t size) {
    const char* name = getenv("TTYD_SYNC_NAME");
    size_t i, n = 0;
#ifdef TTYD_BACKEND_AURORA
    if (name == NULL) {
        name = portOnlineMenuName();
    }
#endif
    if (name == NULL || name[0] == '\0') {
        name = "Player";
    }
    for (i = 0; name[i] != '\0' && n + 1 < size; i++) {
        const char c = name[i];
        out[n++] = c == '|' || c == '\n' || c == '\r' || c == '=' ? ' ' : c; /* (the line's own marks) */
    }
    out[n] = '\0';
}

/* the line value after "relay.<i>=": a part, 1 when it reads */
static int parsePart(const char* v, Part* p) {
    long long secs = 0;
    const char* bar;
    memset(p, 0, sizeof(*p));
    if (sscanf(v, "%d|%lld|%d,%d,%d,%d,%d|", &p->chapter, &secs, &p->enemies, &p->stylish, &p->superguards,
               &p->damage, &p->turns) != 7 ||
        p->chapter < 0 || p->chapter > 9 || secs < 0) {
        return 0;
    }
    bar = strchr(v, '|');
    bar = bar != NULL ? strchr(bar + 1, '|') : NULL;
    bar = bar != NULL ? strchr(bar + 1, '|') : NULL;
    if (bar == NULL) {
        return 0;
    }
    snprintf(p->name, sizeof(p->name), "%.*s", (int)strcspn(bar + 1, "\r\n"), bar + 1);
    p->ticks = (long long)OSSecondsToTicks((OSTime)secs);
    p->score = p->enemies > 0 ? p->enemies * 10 + p->stylish * 3 + p->superguards * 5 - p->damage * 2 : -1;
    return 1;
}

void portRelayFileLoaded(int slot, const char* block) {
    const char* at = block;
    PortBattleRecap seen;
    sTitle = 0;
    memset(&R, 0, sizeof(R));
    R.known = 1;
    R.recap = portBattleRecapLast(&seen); /* (a fight won before this file was loaded isn't its) */
    if (block == NULL) {
        return;
    }
    /* (its id: the block's "id=" line) */
    {
        const char* id = strstr(block, "\nid=");
        if (id != NULL) {
            snprintf(R.id, sizeof(R.id), "%.*s", (int)strcspn(id + 4, "\r\n"), id + 4);
        }
    }
    while ((at = strstr(at, "\nrelay.")) != NULL && R.count < RELAY_MAX) {
        const char* eq = strchr(at, '=');
        at += 7;
        if (eq != NULL && parsePart(eq + 1, &R.part[R.count])) {
            R.count++;
        }
    }
    printf("[relay] file %d loaded: %d part(s) of its relay\n", slot + 1, R.count);
    fflush(stdout);
}

/* the part being played now (a new one when the chapter or the name changed) */
static Part* current(int chapter) {
    char name[RELAY_NAME];
    Part* p;
    runner(name, sizeof(name));
    p = R.count > 0 ? &R.part[R.count - 1] : NULL;
    if (p != NULL && p->chapter == chapter && strcmp(p->name, name) == 0) {
        return p;
    }
    if (R.count == RELAY_MAX) {
        memmove(&R.part[0], &R.part[1], sizeof(Part) * (RELAY_MAX - 1)); /* (the oldest part goes) */
        R.count--;
    }
    p = &R.part[R.count++];
    memset(p, 0, sizeof(*p));
    p->chapter = chapter;
    p->score = -1;
    snprintf(p->name, sizeof(p->name), "%s", name);
    printf("[relay] part %d: chapter %d, %s\n", R.count, chapter, name);
    fflush(stdout);
    return p;
}

void portRelayFrame(void) {
    const SequenceType seq = seqGetSeq();
    PortBattleRecap recap;
    unsigned serial;
    Part* p;
    if (seq == SEQ_TITLE) {
        sTitle = 1; /* (back at the title: the next game is a file loaded, or a new one) */
    }
    if (seq == SEQ_TITLE || seq == SEQ_LOAD) {
        R.last = 0;
        return;
    }
    if (!portRelayOn() || gp == NULL || (seq != SEQ_GAME && seq != SEQ_BATTLE) || portReplayActive()) {
        R.last = 0;
        return;
    }
    if (!R.known || sTitle) {
        sTitle = 0;
        memset(&R, 0, sizeof(R)); /* a new game: no record yet, no id until its first save */
        R.known = 1;
        R.recap = portBattleRecapLast(&recap);
    }
    p = current(chapterOf(gp->gsw0));
    if (R.last != 0 && gp->retraceLocalTime > R.last &&
        gp->retraceLocalTime - R.last < (long long)OSSecondsToTicks((OSTime)5)) {
        p->ticks += gp->retraceLocalTime - R.last;
    }
    R.last = gp->retraceLocalTime;
    serial = portBattleRecapLast(&recap);
    if (serial != 0 && serial != R.recap) {
        const int score = recap.enemies * 10 + recap.stylish * 3 + recap.superguards * 5 - recap.damageTaken * 2;
        R.recap = serial;
        if (recap.enemies > 0 && score > p->score) {
            p->score = score;
            p->enemies = recap.enemies;
            p->stylish = recap.stylish;
            p->superguards = recap.superguards;
            p->damage = recap.damageTaken;
            p->turns = recap.turns;
            printf("[relay] chapter %d's best fight for %s: %d enemies, %d damage taken\n", p->chapter, p->name,
                   p->enemies, p->damage);
            fflush(stdout);
        }
    }
}

int portRelaySaveLines(const char* old, const char* fileId, char* out, int cap) {
    int n = 0, i;
    if (out == NULL || cap <= 0) {
        return 0;
    }
    out[0] = '\0';
    if (portRelayOn() && R.known && fileId != NULL &&
        (strcmp(R.id, fileId) == 0 || R.id[0] == '\0')) {
        snprintf(R.id, sizeof(R.id), "%s", fileId); /* (a new file's first save gives it its id) */
        for (i = 0; i < R.count; i++) {
            const Part* p = &R.part[i];
            char line[160];
            const int len = snprintf(line, sizeof(line), "relay.%d=%d|%lld|%d,%d,%d,%d,%d|%s\n", i, p->chapter,
                                     (long long)OSTicksToSeconds((OSTime)p->ticks), p->enemies, p->stylish,
                                     p->superguards, p->damage, p->turns, p->name);
            if (len <= 0 || n + len >= cap) {
                break; /* (whole lines only) */
            }
            memcpy(out + n, line, (size_t)len + 1);
            n += len;
        }
        printf("[relay] saved: %d part(s)\n", R.count);
        fflush(stdout);
        return n;
    }
    /* another file's save, or the setting off: the file's own lines as they were */
    for (const char* at = old != NULL ? strstr(old, "\nrelay.") : NULL; at != NULL; at = strstr(at, "\nrelay.")) {
        const size_t len = strcspn(at + 1, "\n") + 1;
        if (n + (int)len >= cap) {
            break;
        }
        memcpy(out + n, at + 1, len);
        n += (int)len;
        out[n - 1] = '\n';
        out[n] = '\0';
        at += len;
    }
    return n;
}

int portRelayJournalText(char* out, int cap) {
    int n = 0, i, first;
    if (out == NULL || cap <= 0) {
        return 0;
    }
    out[0] = '\0';
    if (!R.known || R.count == 0) {
        return 0;
    }
    first = R.count > RELAY_SHOWN ? R.count - RELAY_SHOWN : 0;
    for (i = first; i < R.count && n < cap - 1; i++) {
        const Part* p = &R.part[i];
        const long long secs = (long long)OSTicksToSeconds((OSTime)p->ticks);
        char name[RELAY_NAME * 2], chapter[64], time[16], best[160];
        portTextForGame(p->name, name, sizeof(name));
        if (p->chapter == 0) {
            snprintf(chapter, sizeof(chapter), "%s", portTrGame("Prologue"));
        } else if (p->chapter == 9) {
            snprintf(chapter, sizeof(chapter), "%s", portTrGame("After the story"));
        } else {
            snprintf(chapter, sizeof(chapter), portTrGame("Chapter %d"), p->chapter);
        }
        snprintf(time, sizeof(time), "%lld:%02lld", secs / 3600, secs / 60 % 60);
        if (p->score < 0) {
            snprintf(best, sizeof(best), "%s", portTrGame("no fight won yet"));
        } else if (p->damage == 0) {
            snprintf(best, sizeof(best), portTrGame("best fight: %d enemies, no damage"), p->enemies);
        } else {
            snprintf(best, sizeof(best), portTrGame("best fight: %d enemies, %d damage"), p->enemies, p->damage);
        }
        n += snprintf(out + n, (size_t)(cap - n), "%s%s: %s, %s, %s", n > 0 ? "\n" : "", chapter, name, time, best);
    }
    if (n >= cap) {
        n = cap - 1;
        out[n] = '\0';
    }
    return n;
}
