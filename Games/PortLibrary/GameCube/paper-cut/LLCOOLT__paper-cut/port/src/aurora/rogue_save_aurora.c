/* The roguelike's files (docs/ROGUELIKE.md): the run kept to continue (roguelike_run.bin, the run's own, never the
 * story file) and the runs that ended (roguelike_history.txt, a line each). The history is read by the settings
 * page's thread and appended to by the game's: one lock over it. */
#include "rogue_internal.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/replay.h"
#include "port/settings.h"

#include <SDL3/SDL_mutex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- the run kept --- */

static void runPath(char* out, size_t size) {
    snprintf(out, size, "%s/roguelike_run.bin", portSettingsUserPath());
}

/* a replay played back (a leaderboard's daily run checked): its run is the recording's, never this player's, so
   none of the files is touched (the run kept to continue, the history) */
static int playback(void) {
    return portReplayPlaying();
}

int rogueSaveWrite(const RogueSave* s) {
    char p[1024];
    if (playback()) {
        return 1;
    }
    runPath(p, sizeof(p));
    return portFileWriteAll(p, s, sizeof(*s));
}

int rogueSaveRead(RogueSave* s) {
    char p[1024];
    FILE* f;
    size_t n;
    runPath(p, sizeof(p));
    f = portFopen(p, "rb");
    if (f == NULL) {
        return 0;
    }
    n = fread(s, 1, sizeof(*s), f);
    fclose(f);
    /* (another version's or another build's layout, or cut short: not a run to continue) */
    return n == sizeof(*s) && s->magic == ROGUE_SAVE_MAGIC && s->version == ROGUE_SAVE_VERSION &&
           s->size == sizeof(*s) && s->floors >= 1 && s->floors <= ROGUE_MAX_FLOORS && s->next >= 1 &&
           s->next <= s->floors && s->difficulty >= 0 && s->difficulty < ROGUE_DIFFICULTIES && s->pickCount >= 0 &&
           s->pickCount <= ROGUE_MAX_PICKS;
}

void rogueSaveRemove(void) {
    char p[1024];
    if (playback()) {
        return;
    }
    runPath(p, sizeof(p));
    if (portPathKind(p) == 1) {
        portRemove(p);
    }
}

/* --- the history --- */

#define HISTORY_MAX 200 /* the newest kept in memory and on the page */

static SDL_Mutex* sLock;
static PortRogueRun sRuns[HISTORY_MAX]; /* oldest first */
static int sCount, sRead;

void rogueSaveInit(void) {
    if (sLock == NULL) {
        sLock = SDL_CreateMutex(); /* (from portRogueInit, at start, before the page or the game asks) */
    }
}

static void lock(void) {
    if (sLock != NULL) {
        SDL_LockMutex(sLock);
    }
}

static void unlock(void) {
    if (sLock != NULL) {
        SDL_UnlockMutex(sLock);
    }
}

static void historyPath(char* out, size_t size) {
    snprintf(out, size, "%s/roguelike_history.txt", portSettingsUserPath());
}

static int resultOf(const char* word) {
    return strcmp(word, "won") == 0 ? ROGUE_WON : strcmp(word, "lost") == 0 ? ROGUE_LOST : ROGUE_LEFT;
}

static const char* resultWord(int r) {
    return r == ROGUE_WON ? "won" : r == ROGUE_LOST ? "lost" : "left";
}

static void keep(const PortRogueRun* r) {
    if (sCount == HISTORY_MAX) {
        memmove(&sRuns[0], &sRuns[1], sizeof(sRuns[0]) * (HISTORY_MAX - 1));
        sCount--;
    }
    sRuns[sCount++] = *r;
}

/* one line: 2|day|seed|difficulty|floors|reached|result|ms|level|cause tag|cause|picks */
static int parse(char* line, PortRogueRun* r) {
    char* f[12];
    int n = 0, i;
    char* s = line;
    memset(r, 0, sizeof(*r));
    line[strcspn(line, "\r\n")] = '\0';
    while (n < 12) {
        f[n++] = s;
        s = strchr(s, '|');
        if (s == NULL) {
            break;
        }
        *s++ = '\0';
    }
    if (n < 12 || atoi(f[0]) != 2) {
        return 0;
    }
    r->day = (unsigned)strtoul(f[1], NULL, 10);
    r->seed = (unsigned)strtoul(f[2], NULL, 10);
    r->difficulty = atoi(f[3]);
    r->floors = atoi(f[4]);
    r->reached = atoi(f[5]);
    r->result = resultOf(f[6]);
    r->ms = strtoull(f[7], NULL, 10);
    r->level = atoi(f[8]);
    snprintf(r->cause, sizeof(r->cause), "%s", f[10]);
    r->picks = f[11][0] != '\0';
    for (i = 0; f[11][i] != '\0'; i++) {
        r->picks += f[11][i] == ',';
    }
    return r->difficulty >= 0 && r->difficulty < ROGUE_DIFFICULTIES && r->floors >= 1;
}

static void readHistory(void) {
    char p[1024], line[1024];
    FILE* f;
    if (sRead) {
        return;
    }
    sRead = 1;
    sCount = 0;
    historyPath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        PortRogueRun r;
        if (parse(line, &r)) {
            keep(&r);
        }
    }
    fclose(f);
}

/* a field without the line's marks */
static void clean(const char* in, char* out, size_t size) {
    size_t i;
    for (i = 0; in != NULL && in[i] != '\0' && i + 1 < size; i++) {
        out[i] = in[i] == '|' || in[i] == '\n' || in[i] == '\r' ? ' ' : in[i];
    }
    out[i] = '\0';
}

/* r's line, with the cause's tag and the picks (kind:id,...) that only the file keeps */
void rogueHistoryWrite(const PortRogueRun* r, const char* causeTag, const RoguePick* picks, int pickCount) {
    char p[1024], tag[64], cause[64], list[ROGUE_MAX_PICKS * 12 + 1];
    size_t used = 0;
    FILE* f;
    int i;
    if (playback()) {
        printf("[rogue] history: a replay's run, not written\n");
        fflush(stdout);
        return;
    }
    clean(causeTag, tag, sizeof(tag));
    clean(r->cause, cause, sizeof(cause));
    list[0] = '\0';
    for (i = 0; i < pickCount && used + 12 < sizeof(list); i++) {
        used += (size_t)snprintf(list + used, sizeof(list) - used, "%s%d:%d", i ? "," : "", picks[i].kind,
                                 picks[i].id);
    }
    lock();
    readHistory();
    keep(r);
    unlock();
    historyPath(p, sizeof(p));
    f = portFopen(p, "a"); /* (a line added: the file's old lines are never rewritten) */
    if (f != NULL) {
        fprintf(f, "2|%u|%u|%d|%d|%d|%s|%llu|%d|%s|%s|%s\n", r->day, r->seed, r->difficulty, r->floors, r->reached,
                resultWord(r->result), r->ms, r->level, tag, cause, list);
        fclose(f);
    }
    printf("[rogue] history: run %d written (%s, floor %d of %d)\n", sCount, resultWord(r->result), r->reached,
           r->floors);
    fflush(stdout);
}

int portRogueHistoryCount(void) {
    int n;
    lock();
    readHistory();
    n = sCount;
    unlock();
    return n;
}

int portRogueHistoryGet(int i, PortRogueRun* out) {
    int ok = 0;
    lock();
    readHistory();
    if (i >= 0 && i < sCount) {
        *out = sRuns[sCount - 1 - i];
        ok = 1;
    }
    unlock();
    return ok;
}

void portRogueHistoryTotals(PortRogueTotals* out) {
    int i, j;
    memset(out, 0, sizeof(*out));
    lock();
    readHistory();
    for (i = 0; i < sCount; i++) {
        const PortRogueRun* r = &sRuns[i];
        int same = 0;
        out->runs++;
        if (r->reached > out->bestFloor) {
            out->bestFloor = r->reached;
        }
        if (r->result == ROGUE_WON) {
            out->wins++;
            if (out->fastestWin == 0 || r->ms < out->fastestWin) {
                out->fastestWin = r->ms;
            }
        }
        if (r->result != ROGUE_LOST || r->cause[0] == '\0') {
            continue;
        }
        for (j = 0; j < sCount; j++) {
            same += sRuns[j].result == ROGUE_LOST && strcmp(sRuns[j].cause, r->cause) == 0;
        }
        if (same > out->commonCauseRuns) {
            out->commonCauseRuns = same;
            snprintf(out->commonCause, sizeof(out->commonCause), "%s", r->cause);
        }
    }
    unlock();
}

void portRogueHistoryClear(void) {
    char p[1024];
    lock();
    sCount = 0;
    sRead = 1;
    historyPath(p, sizeof(p));
    if (portPathKind(p) == 1) {
        portRemove(p);
    }
    unlock();
}
