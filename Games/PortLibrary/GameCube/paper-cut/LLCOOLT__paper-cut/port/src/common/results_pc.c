/* The results screen's record (port/include/port/results.h): what a mode's run ended with, the bests kept per
 * mode key, the per-run battle recorder and the action chosen. The screen itself is Aurora's
 * (port/src/aurora/results_aurora.c); a headless build logs the result and takes Leave (or $TTYD_RESULTS_PICK). */
#include "port/results.h"
#include "port/results_data.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/practice.h"
#include "port/replay.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- the recorder ---------------------------------------------------------------------------------- */

static PortRunStats sRun;

void portRunStatsBegin(void) {
    memset(&sRun, 0, sizeof(sRun));
}

void portRunStatsGet(PortRunStats* out) {
    if (out != NULL) {
        *out = sRun;
    }
}

void portRunStatsBattleOver(int result, int dealt, int taken, int bestHit, int turns, int stylish, int superguards,
                            int guards, int items, int starPower, int fp, int enemies, int starPoints) {
    sRun.battles++;
    if (result == 1) {
        sRun.won++;
        sRun.starPoints += starPoints;
    } else if (result == 4) {
        sRun.fled++;
    } else {
        sRun.lost++;
    }
    sRun.dealt += dealt;
    sRun.taken += taken;
    sRun.bestHit = bestHit > sRun.bestHit ? bestHit : sRun.bestHit;
    sRun.turns += turns;
    sRun.stylish += stylish;
    sRun.superguards += superguards;
    sRun.guards += guards;
    sRun.items += items;
    sRun.starPower += starPower;
    sRun.fp += fp;
    sRun.enemies += enemies;
}

/* --- the records ------------------------------------------------------------------------------------ */

#define RECORDS 512
static struct {
    char key[96];
    long long v;
} sRec[RECORDS];
static int sRecCount = -1;

static void recPath(char* out, size_t n) {
    snprintf(out, n, "%s/Results/%s/bests.txt", portPracticeUserDir(), PORT_GAME_ID);
}

static void recLoad(void) {
    char path[1024], line[160];
    FILE* f;
    if (sRecCount >= 0) {
        return;
    }
    sRecCount = 0;
    recPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL && sRecCount < RECORDS) {
        char* eq = strrchr(line, '=');
        if (line[0] == '#' || eq == NULL) {
            continue;
        }
        *eq = '\0';
        snprintf(sRec[sRecCount].key, sizeof(sRec[sRecCount].key), "%s", line);
        sRec[sRecCount].v = atoll(eq + 1);
        sRecCount++;
    }
    fclose(f);
}

static void recSave(void) {
    char path[1024];
    FILE* f;
    int i;
    snprintf(path, sizeof(path), "%s/Results", portPracticeUserDir());
    portMkdir(path);
    snprintf(path, sizeof(path), "%s/Results/%s", portPracticeUserDir(), PORT_GAME_ID);
    portMkdir(path);
    recPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: each mode's bests for its results screen (port/include/port/results.h)\n");
    for (i = 0; i < sRecCount; i++) {
        fprintf(f, "%s=%lld\n", sRec[i].key, sRec[i].v);
    }
    portFileWriteCloseQuick(f, path);
}

static int recFind(const char* key) {
    int i;
    recLoad();
    for (i = 0; i < sRecCount; i++) {
        if (strcmp(sRec[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

/* the record for mode key + what, *had 1 when there is one */
static long long recGet(const char* what, int* had) {
    char key[96];
    int i;
    snprintf(key, sizeof(key), "%s|%s", gPortResults.modeKey, what);
    i = recFind(key);
    *had = i >= 0;
    return i >= 0 ? sRec[i].v : 0;
}

static int sRecDirty;
static void recSet(const char* what, long long v) {
    char key[96];
    int i;
    if (gPortResults.flags & PORT_RESULTS_NO_RECORDS) {
        return;
    }
    snprintf(key, sizeof(key), "%s|%s", gPortResults.modeKey, what);
    i = recFind(key);
    if (i < 0) {
        if (sRecCount >= RECORDS) {
            return;
        }
        i = sRecCount++;
        snprintf(sRec[i].key, sizeof(sRec[i].key), "%s", key);
    }
    sRec[i].v = v;
    sRecDirty = 1;
}

/* --- a result -------------------------------------------------------------------------------------- */

PortResultsData gPortResults;
static int sState;       /* 0 none, 1 waiting for the field, 2 up */
static unsigned sAction, sActionSerial;
static int sModesAsk;    /* the Modes button: the Start menu on its hub, asked */

static void copy(char* dst, size_t n, const char* src) {
    snprintf(dst, n, "%s", src != NULL ? src : "");
}

static unsigned (*sSourceMark)(void);
static void (*sSourcePull)(unsigned since);

void portResultsRewardSource(unsigned (*mark)(void), void (*pull)(unsigned since)) {
    sSourceMark = mark;
    sSourcePull = pull;
}

void portResultsBegin(const char* modeKey, const char* title, int outcome, int flags) {
    const unsigned serial = gPortResults.serial; /* (counts on across results: the screen shows each new one) */
    memset(&gPortResults, 0, sizeof(gPortResults));
    gPortResults.serial = serial;
    copy(gPortResults.modeKey, sizeof(gPortResults.modeKey), modeKey);
    copy(gPortResults.title, sizeof(gPortResults.title), title);
    gPortResults.outcome = outcome;
    gPortResults.flags = flags;
    if (portReplayActive()) {
        gPortResults.flags |= PORT_RESULTS_NO_RECORDS; /* (a replay's run isn't yours) */
    }
    gPortResults.actions = PORT_RESULTS_LEAVE;
    gPortResults.begun = 1;
    gPortResults.sourceMark = sSourceMark != NULL ? sSourceMark() : 0;
}

void portResultsSubtitle(const char* text) {
    copy(gPortResults.subtitle, sizeof(gPortResults.subtitle), text);
    gPortResults.subtitleFmt[0] = '\0';
}

void portResultsSubtitleInts(const char* englishFormat, int a, int b) {
    copy(gPortResults.subtitleFmt, sizeof(gPortResults.subtitleFmt), englishFormat);
    gPortResults.subtitleArgs[0] = a;
    gPortResults.subtitleArgs[1] = b;
    /* (the English filled in too: the plain subtitle, for anything that reads it) */
    snprintf(gPortResults.subtitle, sizeof(gPortResults.subtitle), englishFormat != NULL ? englishFormat : "", a, b);
}

void portResultsStamp(const char* english) {
    copy(gPortResults.stamp, sizeof(gPortResults.stamp), english);
}

void portResultsTime(unsigned long long ms, unsigned long long prevBest) {
    int had = 0;
    gPortResults.hasTime = 1;
    gPortResults.ms = ms;
    if (prevBest == PORT_RESULTS_AUTO) {
        const long long b = recGet("time", &had);
        prevBest = had ? (unsigned long long)b : 0;
        gPortResults.newBest = gPortResults.outcome == PORT_RESULTS_WON && ms > 0 && (prevBest == 0 || ms < prevBest) &&
                               !(gPortResults.flags & PORT_RESULTS_NO_RECORDS);
        if (gPortResults.newBest) {
            recSet("time", (long long)ms);
        }
    } else {
        gPortResults.newBest = gPortResults.outcome == PORT_RESULTS_WON && ms > 0 && (prevBest == 0 || ms < prevBest) &&
                               !(gPortResults.flags & PORT_RESULTS_NO_RECORDS);
    }
    gPortResults.bestMs = prevBest;
}

void portResultsNewBest(int on) {
    gPortResults.newBest = on != 0;
}

void portResultsSplit(const char* label, unsigned long long ms, int done) {
    PortResultsSplit* s;
    char what[80];
    int had = 0;
    long long b;
    if (gPortResults.splitCount >= PORT_RESULTS_SPLITS || label == NULL) {
        return;
    }
    s = &gPortResults.splits[gPortResults.splitCount++];
    copy(s->label, sizeof(s->label), label);
    s->ms = ms;
    s->done = done;
    snprintf(what, sizeof(what), "split:%s", label);
    b = recGet(what, &had);
    s->bestMs = had ? (unsigned long long)b : 0;
    s->newBest = done && ms > 0 && (!had || (unsigned long long)b > ms) && !(gPortResults.flags & PORT_RESULTS_NO_RECORDS);
    if (s->newBest) {
        recSet(what, (long long)ms);
    }
}

void portResultsSplitNote(const char* note) {
    if (gPortResults.splitCount > 0) {
        copy(gPortResults.splits[gPortResults.splitCount - 1].note,
             sizeof(gPortResults.splits[gPortResults.splitCount - 1].note), note);
    }
}

void portResultsStat(const char* label, const char* value) {
    PortResultsStat* s;
    if (gPortResults.statCount >= PORT_RESULTS_STATS || label == NULL) {
        return;
    }
    s = &gPortResults.stats[gPortResults.statCount++];
    memset(s, 0, sizeof(*s));
    copy(s->label, sizeof(s->label), label);
    copy(s->value, sizeof(s->value), value);
}

void portResultsStatInt(const char* label, long long value, int better) {
    PortResultsStat* s;
    char what[80];
    int had = 0;
    long long b;
    if (gPortResults.statCount >= PORT_RESULTS_STATS || label == NULL) {
        return;
    }
    s = &gPortResults.stats[gPortResults.statCount++];
    memset(s, 0, sizeof(*s));
    copy(s->label, sizeof(s->label), label);
    snprintf(s->value, sizeof(s->value), "%lld", value);
    if (better == PORT_RESULTS_PLAIN) {
        return;
    }
    snprintf(what, sizeof(what), "stat:%s", label);
    b = recGet(what, &had);
    s->hasBest = had;
    s->best = b;
    s->newBest = !(gPortResults.flags & PORT_RESULTS_NO_RECORDS) &&
                 (better > 0 ? (value > 0 && (!had || value > b)) : (!had || value < b));
    if (s->newBest) {
        recSet(what, value);
    }
}

void portResultsBattleStats(const PortRunStats* s) {
    if (s != NULL) {
        gPortResults.battle = *s;
    } else {
        portRunStatsGet(&gPortResults.battle);
    }
    gPortResults.hasBattle = gPortResults.battle.battles > 0;
}

void portResultsReward(int icon, const char* text) {
    PortResultsReward* r;
    if (gPortResults.rewardCount >= PORT_RESULTS_REWARDS || text == NULL) {
        return;
    }
    r = &gPortResults.rewards[gPortResults.rewardCount++];
    r->icon = icon;
    r->made = 0;
    copy(r->text, sizeof(r->text), text);
}

void portResultsRewardMade(int icon, const char* text) {
    const int at = gPortResults.rewardCount;
    portResultsReward(icon, text);
    if (gPortResults.rewardCount > at) {
        gPortResults.rewards[at].made = 1;
    }
}

void portResultsCode(const char* label, const char* code) {
    copy(gPortResults.codeLabel, sizeof(gPortResults.codeLabel), label != NULL ? label : "Code");
    copy(gPortResults.code, sizeof(gPortResults.code), code);
}

void portResultsFell(const char* where, const char* to) {
    copy(gPortResults.fellWhere, sizeof(gPortResults.fellWhere), where);
    copy(gPortResults.fellTo, sizeof(gPortResults.fellTo), to);
}

void portResultsActions(unsigned mask, int (*act)(unsigned action)) {
    gPortResults.actions = mask | PORT_RESULTS_LEAVE;
    gPortResults.act = act;
}

void portResultsNextLabel(const char* label) {
    copy(gPortResults.nextLabel, sizeof(gPortResults.nextLabel), label);
}

void portResultsRetryLabel(const char* label) {
    copy(gPortResults.retryLabel, sizeof(gPortResults.retryLabel), label);
}

static const char* outcomeName(int o) {
    return o == PORT_RESULTS_WON ? "won" : o == PORT_RESULTS_LOST ? "lost" : "left";
}

/* the tests' pick ($TTYD_RESULTS_PICK), 0 none */
unsigned portResultsTestPick(void) {
    const char* p = getenv("TTYD_RESULTS_PICK");
    if (p == NULL || p[0] == '\0') {
        return 0;
    }
    return strcmp(p, "retry") == 0 ? PORT_RESULTS_RETRY
           : strcmp(p, "next") == 0 ? PORT_RESULTS_NEXT
           : strcmp(p, "modes") == 0 ? PORT_RESULTS_MODES
                                     : PORT_RESULTS_LEAVE;
}

void portResultsShow(int when) {
    int i;
    if (!gPortResults.begun) {
        return;
    }
    if (sSourcePull != NULL) {
        sSourcePull(gPortResults.sourceMark); /* (the Playbill's pays since the run began: Reward rows) */
    }
    if (sRecDirty) {
        sRecDirty = 0;
        recSave();
    }
    gPortResults.when = when;
    gPortResults.serial++;
    printf("[results] %s: %s%s, %llu ms%s, %d splits, %d stats, %d battles, %d rewards%s%s\n", gPortResults.modeKey,
           outcomeName(gPortResults.outcome), gPortResults.flags & PORT_RESULTS_NO_RECORDS ? " (no records)" : "",
           gPortResults.ms, gPortResults.newBest ? " (a new best)" : "", gPortResults.splitCount,
           gPortResults.statCount, gPortResults.battle.battles, gPortResults.rewardCount,
           gPortResults.code[0] != '\0' ? ", code " : "", gPortResults.code);
    for (i = 0; i < gPortResults.splitCount; i++) {
        printf("[results]   split %s: %llu ms (best %llu)%s%s\n", gPortResults.splits[i].label, gPortResults.splits[i].ms,
               gPortResults.splits[i].bestMs, gPortResults.splits[i].newBest ? " new best" : "",
               gPortResults.splits[i].done ? "" : " (ended here)");
    }
    if (gPortResults.hasBattle) {
        const PortRunStats* b = &gPortResults.battle;
        printf("[results]   battles %d (won %d): dealt %lld taken %lld best hit %d turns %d stylish %d superguards %d "
               "items %d star power %d\n",
               b->battles, b->won, b->dealt, b->taken, b->bestHit, b->turns, b->stylish, b->superguards, b->items,
               b->starPower);
    }
    if (gPortResults.fellWhere[0] != '\0' || gPortResults.fellTo[0] != '\0') {
        printf("[results]   fell at %s to %s\n", gPortResults.fellWhere, gPortResults.fellTo);
    }
    fflush(stdout);
#ifdef TTYD_BACKEND_AURORA
    sState = 1;
#else
    {
        unsigned pick = portResultsTestPick();
        portResultsClosed(pick != 0 && (gPortResults.actions & pick) ? pick : PORT_RESULTS_LEAVE);
    }
#endif
}

int portResultsUp(void) {
    return sState;
}

void portResultsSetState(int state) {
    sState = state;
}

void portResultsClosed(unsigned action) {
    int (*act)(unsigned) = gPortResults.act;
    sState = 0;
    sAction = action;
    sActionSerial++;
    gPortResults.begun = 0;
    printf("[results] closed: %s (%s)\n",
           action == PORT_RESULTS_RETRY  ? "retry"
           : action == PORT_RESULTS_NEXT ? "next"
           : action == PORT_RESULTS_MODES ? "modes"
                                          : "leave",
           portResultsPickedBy());
    fflush(stdout);
    if (act != NULL && act(action)) {
        return;
    }
    if (action == PORT_RESULTS_MODES) {
        sModesAsk = 1;
    }
}

unsigned portResultsLastAction(unsigned* serial) {
    if (serial != NULL) {
        *serial = sActionSerial;
    }
    return sAction;
}

int portResultsModesPoll(void) {
    return sModesAsk;
}

int portResultsModesTake(void) {
    const int was = sModesAsk;
    sModesAsk = 0;
    return was;
}

#ifndef TTYD_BACKEND_AURORA
/* (headless: no screen, so no buttons) */
int portResultsButtonAt(const char* label, float* gx, float* gy) {
    (void)label;
    (void)gx;
    (void)gy;
    return 0;
}
#endif

#ifndef TTYD_BACKEND_AURORA
const char* portResultsPickedBy(void) {
    return "test";
}
#endif

#ifndef TTYD_BACKEND_AURORA
int portResultsClosing(void) {
    return 0;
}
#endif
