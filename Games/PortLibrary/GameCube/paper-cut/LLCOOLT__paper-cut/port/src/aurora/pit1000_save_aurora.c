/* The Pit of 1000's files (docs/PIT_OF_1000.md): the run kept to continue (pit1000_run.bin, the run's own, never the
 * story file: written every 10 floors) and the runs that ended (pit1000_history.txt, a line each). The history is
 * read by the settings page's thread and appended to by the game's: one lock over it. A replay played back (a
 * leaderboard's run checked) is the recording's run, never this player's: it touches neither. */
#include "pit1000_internal.h"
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
    snprintf(out, size, "%s/pit1000_run.bin", portSettingsUserPath());
}

int pit1000SaveWrite(const Pit1000Save* s) {
    char p[1024];
    if (portReplayPlaying()) {
        return 1;
    }
    runPath(p, sizeof(p));
    return portFileWriteAll(p, s, sizeof(*s));
}

int pit1000SaveRead(Pit1000Save* s) {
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
    return n == sizeof(*s) && s->magic == PIT1000_SAVE_MAGIC && s->version == PIT1000_SAVE_VERSION &&
           s->size == sizeof(*s) && s->next >= 1 && s->next <= PIT1000_FLOORS && s->start >= 1 &&
           s->start <= s->next && s->deepest >= 1 && s->deepest <= PIT1000_FLOORS;
}

void pit1000SaveRemove(void) {
    char p[1024];
    if (portReplayPlaying()) {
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
static PortPit1000Run sRuns[HISTORY_MAX]; /* oldest first */
static int sCount, sRead;

void pit1000SaveInit(void) {
    if (sLock == NULL) {
        sLock = SDL_CreateMutex(); /* (from portPit1000Init, at start, before the page or the game asks) */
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
    snprintf(out, size, "%s/pit1000_history.txt", portSettingsUserPath());
}

static int resultOf(const char* word) {
    return strcmp(word, "won") == 0 ? PIT1000_WON : strcmp(word, "lost") == 0 ? PIT1000_LOST : PIT1000_LEFT;
}

static const char* resultWord(int r) {
    return r == PIT1000_WON ? "won" : r == PIT1000_LOST ? "lost" : "left";
}

static void keep(const PortPit1000Run* r) {
    if (sCount == HISTORY_MAX) {
        memmove(&sRuns[0], &sRuns[1], sizeof(sRuns[0]) * (HISTORY_MAX - 1));
        sCount--;
    }
    sRuns[sCount++] = *r;
}

/* one line: 1|day|seed|start|reached|result|ms|level|cause */
static int parse(char* line, PortPit1000Run* r) {
    char* f[9];
    int n = 0;
    char* s = line;
    memset(r, 0, sizeof(*r));
    line[strcspn(line, "\r\n")] = '\0';
    while (n < 9) {
        f[n++] = s;
        s = strchr(s, '|');
        if (s == NULL) {
            break;
        }
        *s++ = '\0';
    }
    if (n < 9 || atoi(f[0]) != 1) {
        return 0;
    }
    r->day = (unsigned)strtoul(f[1], NULL, 10);
    r->seed = (unsigned)strtoul(f[2], NULL, 10);
    r->start = atoi(f[3]);
    r->reached = atoi(f[4]);
    r->result = resultOf(f[5]);
    r->ms = strtoull(f[6], NULL, 10);
    r->level = atoi(f[7]);
    snprintf(r->cause, sizeof(r->cause), "%s", f[8]);
    return r->reached >= 1 && r->reached <= PIT1000_FLOORS;
}

static void readHistory(void) {
    char p[1024], line[512];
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
        PortPit1000Run r;
        if (parse(line, &r)) {
            keep(&r);
        }
    }
    fclose(f);
}

void pit1000HistoryWrite(const PortPit1000Run* r) {
    char p[1024], cause[64];
    FILE* f;
    size_t i;
    if (portReplayPlaying()) {
        printf("[pit1000] history: a replay's run, not written\n");
        fflush(stdout);
        return;
    }
    for (i = 0; r->cause[i] != '\0' && i + 1 < sizeof(cause); i++) {
        cause[i] = r->cause[i] == '|' || r->cause[i] == '\n' || r->cause[i] == '\r' ? ' ' : r->cause[i];
    }
    cause[i] = '\0';
    lock();
    readHistory();
    keep(r);
    unlock();
    historyPath(p, sizeof(p));
    f = portFopen(p, "a"); /* (a line added: the file's old lines are never rewritten) */
    if (f != NULL) {
        fprintf(f, "1|%u|%u|%d|%d|%s|%llu|%d|%s\n", r->day, r->seed, r->start, r->reached, resultWord(r->result),
                r->ms, r->level, cause);
        fclose(f);
    }
    printf("[pit1000] history: run %d written (%s, floor %d)\n", sCount, resultWord(r->result), r->reached);
    fflush(stdout);
}

int portPit1000HistoryCount(void) {
    int n;
    lock();
    readHistory();
    n = sCount;
    unlock();
    return n;
}

int portPit1000HistoryGet(int i, PortPit1000Run* out) {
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

void portPit1000HistoryTotals(PortPit1000Totals* out) {
    int i;
    memset(out, 0, sizeof(*out));
    lock();
    readHistory();
    for (i = 0; i < sCount; i++) {
        const PortPit1000Run* r = &sRuns[i];
        const int rules = portPit1000RulesAt(r->reached);
        out->runs++;
        if (r->reached > out->bestFloor || (r->reached == out->bestFloor && r->ms < out->bestMs)) {
            out->bestFloor = r->reached;
            out->bestMs = r->ms;
        }
        if (rules > out->deepestRule) {
            out->deepestRule = rules;
        }
    }
    unlock();
}

void portPit1000HistoryClear(void) {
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
