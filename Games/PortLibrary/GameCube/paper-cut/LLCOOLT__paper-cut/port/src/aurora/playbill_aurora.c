/* The Playbill (port/include/port/playbill.h): tickets, ranks, goals, this week's bill and the unlocks, kept
 * for the device in the user folder's playbill.txt (never the save files). The Box Office (the Start menu's
 * form, port/settings/features/playbill.cpp) reads and spends through these calls; the modes earn through
 * portModeReward. One lock: the settings page's thread and the game's both ask. */
#include "port/playbill.h"
#include "port/achievements.h"
#include "port/badge_builder.h"
#include "port/date_seed.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/labs.h"
#include "port/mode_leave.h"
#include "port/player_trouble.h"
#include "port/tr.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <SDL3/SDL_mutex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LAB "playbill"
#define RANKS 5
#define PLAYED_PAY 2       /* a run finished */
#define PLAYED_PER_DAY 3   /* paid runs a day per mode */
#define WEEK_PAY 10        /* each act of this week's bill */
#define WEEK_FULL 15       /* all three */
#define BONUS_MAX 50       /* a one-off at most */

/* --- the modes ---------------------------------------------------------------------------------------- */

typedef struct Mode {
    const char* id;
    const char* name;
    const char* purpose;
    const char* lab; /* the whole mode is a Lab: suggested only while it's on */
    int weekly;      /* can be on this week's bill */
    /* its modes' own on/off switches (Enhancements > Field > Modes: port/settings/settings_layout.cpp kModes),
     * space-separated: open while any is on (NULL: none) */
    const char* switches;
} Mode;

static const Mode kModes[] = {
    {PB_STORY, "The adventure", "The story itself: every chapter cleared counts here too.", NULL, 0, NULL},
    {PB_ROGUE, "Roguelike tour", "Mastery: a new tour each run, encores to climb.", "rogue", 1, "rogue"},
    {PB_CAREER, "Glitz Pit career", "Story-adjacent: a fighter's rise to the belt, prizes sent home.", "glitz_career",
     1, "career"},
    {PB_PUZZLES, "Battle puzzles", "Practice and mastery: one battle, one clever answer, par to beat.", NULL, 1,
     "puzzles"},
    {PB_CARDS, "Tattle cards", "Party and collection: the Tattle Log as a deck to duel with.", NULL, 1, "cards"},
    {PB_TOWER, "Paper Tower", "Mastery: a climb of six acts, splits and gold stamps.", NULL, 1, "paper_tower"},
    {PB_RAID, "Raid boss", "Party: this week's boss, two to four players together.", NULL, 1, "raid"},
    {PB_BOSSES, "Boss rush and refights", "Practice and mastery: the story's bosses, again and harder.", NULL, 1,
     "boss_rush boss_rush2 refights"},
    {PB_PIT, "The Pit", "Mastery: how deep can you go, alone or together.", NULL, 1, "endless_pit pit_coop pit1000"},
    {PB_QUIZ, "Quiz party", "Party: what do you know about the Thousand-Year Door?", NULL, 1, "quiz"},
    {PB_VERSUS, "Versus and exhibitions", "Party: Mario against Mario, or the Glitz Pit's fighters.", NULL, 1,
     "versus exhibitions"},
    {PB_CHAPTERS, "Chapter select", "Story-adjacent: any chapter again, with a par to beat.", NULL, 1, "chapters"},
    {PB_REMIX, "Master Quest and Remix", "Mastery: the whole story, harder or shuffled.", NULL, 1, "remix"},
    {PB_RACES, "Ghost races", "Mastery: race your own best, or friends.", "ghost_races", 1, "ghost_races time_trials"},
    {PB_TROUBLES, "Your Troubles", "Creativity: make the Trouble Center's requests yourself.", "troubles", 0,
     "troubles"},
    {PB_EDITOR, "Map and level editors", "Creativity: build rooms and levels, share them as codes.", "map_editor", 0,
     "map_editor levels"},
    {PB_BADGES, "Badge features", "Practice: loadouts, Fuse badges and the draft.", NULL, 0, NULL},
};
#define MODES ((int)(sizeof(kModes) / sizeof(kModes[0])))

static const char* const kRankNames[RANKS + 1] = {"", "Understudy", "Bit player", "Featured", "Headliner",
                                                  "Superstar"};
static const int kRankPay[RANKS + 1] = {0, 5, 10, 15, 25, 40};

/* the rank a mode can reach: 5, but 3 for Your Troubles and the editors (nothing in them gives more: reachability
   sweep 11-20). Their 3 is their top: kept as RANKS, so the Superstar title and the Playbill's 100 % count it */
static int modeTop(int m) {
    return m >= 0 && m < MODES && (strcmp(kModes[m].id, PB_TROUBLES) == 0 || strcmp(kModes[m].id, PB_EDITOR) == 0)
               ? 3
               : RANKS;
}

/* --- the goals and unlocks (.inc tables) -------------------------------------------------------------- */

typedef struct Goal {
    const char* mode;
    const char* key;
    const char* name;
    int tickets;
} Goal;

static const Goal kGoals[] = {
#include "playbill_goals.inc"
};
#define GOALS ((int)(sizeof(kGoals) / sizeof(kGoals[0])))

typedef struct Unlock {
    const char* id;
    const char* name;
    const char* note;
    int kind;
    int cost;
    const char* mode;
    int wired;
    int item;
    int coins;
    const char* lab;
} Unlock;

static const Unlock kUnlocks[] = {
#include "playbill_unlocks.inc"
};
#define UNLOCKS ((int)(sizeof(kUnlocks) / sizeof(kUnlocks[0])))

/* --- the profile ------------------------------------------------------------------------------------- */

#define KEYS_MAX 256
#define KEY_LEN 48
#define GIFTS_MAX 512
#define GIFT_LEN 80

static SDL_Mutex* sLock;
static int sRead;
static int sTickets, sEarned;
static int sRank[MODES];
static unsigned char sGoalMet[GOALS];
static unsigned char sOwned[UNLOCKS];
static char sBonus[KEYS_MAX][KEY_LEN]; /* "mode.key" of the one-offs paid */
static int sBonusCount;
static char sGifts[GIFTS_MAX][GIFT_LEN]; /* "id@file" claimed */
static int sGiftCount;
static char sTitle[KEY_LEN];
static unsigned sDay;
static int sPlays[MODES]; /* paid runs on sDay */
static int sWeek;
static int sWeekPlayed; /* bits: the bill's acts played in sWeek */
static int sWeekFull;
/* Your Troubles (player_trouble.h's hook): the hashes of codes added here, of requests made here (never counted
   as added), and of added ones finished (each once): "finish 5 Troubles from codes you added" */
#define TROUBLE_KEPT 64
#define TROUBLE_GOAL 5
enum { T_ADDED, T_MADE, T_DONE, T_LISTS };
static const char* const kTroubleKey[T_LISTS] = {"tadd", "tmade", "tdone"};
static unsigned sTrouble[T_LISTS][TROUBLE_KEPT];
static int sTroubleCount[T_LISTS];

static PortPlaybillPay sPays[16];
static unsigned sSerial;
static int sQuiet;

static void lock(void) {
    if (sLock == NULL) {
        sLock = SDL_CreateMutex();
    }
    if (sLock != NULL) {
        SDL_LockMutex(sLock);
    }
}

static void unlock(void) {
    if (sLock != NULL) {
        SDL_UnlockMutex(sLock);
    }
}

static void profilePath(char* out, size_t size) {
    const char* name = getenv("TTYD_PLAYBILL_FILE");
    snprintf(out, size, "%s/%s", portSettingsUserPath(), name != NULL && name[0] != '\0' ? name : "playbill.txt");
}

static int modeIndex(const char* mode) {
    int i;
    if (mode == NULL) {
        return -1;
    }
    for (i = 0; i < MODES; i++) {
        if (strcmp(kModes[i].id, mode) == 0) {
            return i;
        }
    }
    return -1;
}

static int goalIndex(const char* mode, const char* key) {
    int i;
    if (mode == NULL || key == NULL) {
        return -1;
    }
    for (i = 0; i < GOALS; i++) {
        if (strcmp(kGoals[i].mode, mode) == 0 && strcmp(kGoals[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

static int unlockIndex(const char* id) {
    int i;
    if (id == NULL) {
        return -1;
    }
    for (i = 0; i < UNLOCKS; i++) {
        if (strcmp(kUnlocks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

/* the next field of a list (s: where it goes on, cut at sep), or NULL at its end */
static char* field(char** s, char sep) {
    char* f = *s;
    char* at;
    if (f == NULL || *f == '\0') {
        return NULL;
    }
    at = strchr(f, sep);
    if (at != NULL) {
        *at = '\0';
        *s = at + 1;
    } else {
        *s = NULL;
    }
    return f;
}

/* "mode:n,mode:n" into per-mode values */
static void readModeList(char* v, int* out) {
    char* f;
    while ((f = field(&v, ',')) != NULL) {
        char* c = strchr(f, ':');
        int m;
        if (c == NULL) {
            continue;
        }
        *c = '\0';
        m = modeIndex(f);
        if (m >= 0) {
            out[m] = atoi(c + 1);
        }
    }
}

static int bonusHas(const char* key) {
    int i;
    for (i = 0; i < sBonusCount; i++) {
        if (strcmp(sBonus[i], key) == 0) {
            return 1;
        }
    }
    return 0;
}

static int giftHas(const char* key) {
    int i;
    for (i = 0; i < sGiftCount; i++) {
        if (strcmp(sGifts[i], key) == 0) {
            return 1;
        }
    }
    return 0;
}

/* (under the lock) */
static int troubleHas(int list, unsigned hash) {
    int i;
    for (i = 0; i < sTroubleCount[list]; i++) {
        if (sTrouble[list][i] == hash) {
            return 1;
        }
    }
    return 0;
}

/* 1 when newly kept (the oldest goes when full: only T_DONE's count matters, and it stops at the goal) */
static int troubleKeep(int list, unsigned hash) {
    if (troubleHas(list, hash)) {
        return 0;
    }
    if (sTroubleCount[list] >= TROUBLE_KEPT) {
        memmove(&sTrouble[list][0], &sTrouble[list][1], sizeof(unsigned) * (TROUBLE_KEPT - 1));
        sTroubleCount[list]--;
    }
    sTrouble[list][sTroubleCount[list]++] = hash;
    return 1;
}

static void readProfile(void) {
    char p[1024], line[1024];
    FILE* f;
    if (sRead) {
        return;
    }
    sRead = 1;
    profilePath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f == NULL) {
        const char* t = getenv("TTYD_PLAYBILL_TICKETS");
        const char* worn = getenv("TTYD_PLAYBILL_TITLE");
        sTickets = t != NULL ? atoi(t) : 0;
        sTickets = sTickets < 0 ? 0 : sTickets;
        if (worn != NULL && unlockIndex(worn) >= 0) { /* (tests: a title owned and worn from the start) */
            sOwned[unlockIndex(worn)] = 1;
            snprintf(sTitle, sizeof(sTitle), "%s", worn);
        }
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* v = strchr(line, '=');
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '#' || v == NULL) {
            continue;
        }
        *v++ = '\0';
        if (strcmp(line, "tickets") == 0) {
            sTickets = atoi(v);
        } else if (strcmp(line, "earned") == 0) {
            sEarned = atoi(v);
        } else if (strcmp(line, "title") == 0) {
            snprintf(sTitle, sizeof(sTitle), "%s", v);
        } else if (strcmp(line, "day") == 0) {
            sDay = (unsigned)strtoul(v, NULL, 10);
        } else if (strcmp(line, "plays") == 0) {
            readModeList(v, sPlays);
        } else if (strcmp(line, "week") == 0) {
            char* f2 = v;
            char* w = field(&f2, ',');
            sWeek = w != NULL ? atoi(w) : 0;
            w = field(&f2, ',');
            sWeekPlayed = w != NULL ? atoi(w) : 0;
            w = field(&f2, ',');
            sWeekFull = w != NULL ? atoi(w) : 0;
        } else if (strcmp(line, "rank") == 0) {
            readModeList(v, sRank);
        } else if (strcmp(line, "goal") == 0) {
            char* dot = strchr(v, '.');
            if (dot != NULL) {
                int g;
                *dot = '\0';
                g = goalIndex(v, dot + 1);
                if (g >= 0) {
                    sGoalMet[g] = 1;
                }
            }
        } else if (strcmp(line, "bonus") == 0) {
            if (sBonusCount < KEYS_MAX && !bonusHas(v)) {
                snprintf(sBonus[sBonusCount++], KEY_LEN, "%s", v);
            }
        } else if (strcmp(line, "own") == 0) {
            int u = unlockIndex(v);
            if (u >= 0) {
                sOwned[u] = 1;
            }
        } else if (strcmp(line, "gift") == 0) {
            if (sGiftCount < GIFTS_MAX && !giftHas(v)) {
                snprintf(sGifts[sGiftCount++], GIFT_LEN, "%s", v);
            }
        } else {
            int l;
            for (l = 0; l < T_LISTS; l++) {
                if (strcmp(line, kTroubleKey[l]) == 0) {
                    troubleKeep(l, (unsigned)strtoul(v, NULL, 10));
                }
            }
        }
    }
    fclose(f);
    sTickets = sTickets < 0 ? 0 : sTickets;
    sEarned = sEarned < sTickets ? sTickets : sEarned;
    {
        int m;
        for (m = 0; m < MODES; m++) {
            sRank[m] = sRank[m] < 0 ? 0 : sRank[m] > RANKS ? RANKS : sRank[m];
            if (sRank[m] >= modeTop(m)) {
                sRank[m] = RANKS; /* (a profile from before: its top rank kept as 3) */
            }
        }
    }
}

/* (under the lock) */
static void writeProfile(void) {
    static char text[96 * 1024];
    char p[1024];
    size_t n = 0;
    int i;
#define PUT(...)                                                                                                       \
    do {                                                                                                               \
        if (n < sizeof(text) - 1) {                                                                                    \
            int w = snprintf(text + n, sizeof(text) - n, __VA_ARGS__);                                                 \
            n += w > 0 ? (size_t)w : 0;                                                                                \
            n = n > sizeof(text) - 1 ? sizeof(text) - 1 : n;                                                           \
        }                                                                                                              \
    } while (0)
    PUT("# Paper Cut's Playbill (the Box Office): tickets to spend and earned in all, the title worn, today's paid\n"
        "# runs, this week's bill (week, acts played, all three), ranks, goals met, one-offs paid, unlocks owned and\n"
        "# gifts claimed (id@game:slot:name). Kept for the device, apart from the save files.\n");
    PUT("tickets=%d\nearned=%d\ntitle=%s\nday=%u\nplays=", sTickets, sEarned, sTitle, sDay);
    for (i = 0; i < MODES; i++) {
        if (sPlays[i] > 0) {
            PUT("%s:%d,", kModes[i].id, sPlays[i]);
        }
    }
    PUT("\nweek=%d,%d,%d\nrank=", sWeek, sWeekPlayed, sWeekFull);
    for (i = 0; i < MODES; i++) {
        if (sRank[i] > 0) {
            PUT("%s:%d,", kModes[i].id, sRank[i]);
        }
    }
    PUT("\n");
    for (i = 0; i < GOALS; i++) {
        if (sGoalMet[i]) {
            PUT("goal=%s.%s\n", kGoals[i].mode, kGoals[i].key);
        }
    }
    for (i = 0; i < sBonusCount; i++) {
        PUT("bonus=%s\n", sBonus[i]);
    }
    for (i = 0; i < UNLOCKS; i++) {
        if (sOwned[i]) {
            PUT("own=%s\n", kUnlocks[i].id);
        }
    }
    for (i = 0; i < sGiftCount; i++) {
        PUT("gift=%s\n", sGifts[i]);
    }
    {
        int l;
        for (l = 0; l < T_LISTS; l++) {
            for (i = 0; i < sTroubleCount[l]; i++) {
                PUT("%s=%u\n", kTroubleKey[l], sTrouble[l][i]);
            }
        }
    }
#undef PUT
    profilePath(p, sizeof(p));
    if (!portFileWriteAll(p, text, n)) {
        printf("[playbill] the profile couldn't be written\n");
        fflush(stdout);
    }
}

/* --- the week ----------------------------------------------------------------------------------------- */

static int weekNow(void) {
    const char* e = getenv("TTYD_PLAYBILL_WEEK");
    if (e != NULL && e[0] != '\0') {
        return atoi(e);
    }
    return (int)((portDateDay() + 3u) / 7u); /* weeks from Monday (1970-01-01 was a Thursday) */
}

/* the week's three acts: modes drawn from the weekly ones, the same for everyone */
static void weekActs(int week, int out[PB_WEEK_ACTS]) {
    int pool[MODES], count = 0, i;
    unsigned x = portDateSeedOf((unsigned)week * 7u + 0x5EA7u);
    for (i = 0; i < MODES; i++) {
        if (kModes[i].weekly) {
            pool[count++] = i;
        }
    }
    for (i = 0; i < PB_WEEK_ACTS && count > 0; i++) {
        int pick;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        pick = (int)(x % (unsigned)count);
        out[i] = pool[pick];
        pool[pick] = pool[--count];
    }
}

/* (under the lock) a new day or week: their counts start again */
static void roll(void) {
    const unsigned day = portDateDay();
    const int week = weekNow();
    if (day != sDay) {
        sDay = day;
        memset(sPlays, 0, sizeof(sPlays));
    }
    if (week != sWeek) {
        sWeek = week;
        sWeekPlayed = 0;
        sWeekFull = 0;
    }
}

/* --- earning ------------------------------------------------------------------------------------------ */

static int allowed(void) {
    return portLabOn(LAB) && !portReplayActive() && !portPracticeTainted();
}

/* (under the lock) a payout: the tickets, and the record for the notice and the results */
static void pay(int mode, int kind, int tickets, int rank, const char* what) {
    PortPlaybillPay* p;
    if (tickets <= 0) {
        return;
    }
    sTickets += tickets;
    sEarned += tickets;
    sSerial++;
    p = &sPays[sSerial % (sizeof(sPays) / sizeof(sPays[0]))];
    memset(p, 0, sizeof(*p));
    p->serial = sSerial;
    p->mode = mode;
    p->kind = kind;
    p->tickets = tickets;
    p->rank = rank;
    snprintf(p->what, sizeof(p->what), "%s", what != NULL ? what : "");
    printf("[playbill] +%d tickets (%s, %s %s): %d to spend, %d in all\n", tickets, kModes[mode].id,
           kind == PB_REWARD_PLAYED ? "played" : kind == PB_REWARD_GOAL ? "goal" : kind == PB_REWARD_RANK ? "rank"
                                                                                                        : "bonus",
           kind == PB_REWARD_RANK ? kRankNames[rank] : p->what, sTickets, sEarned);
    fflush(stdout);
}

int portModeReward(const char* mode, int kind, int amount, const char* key) {
    const int m = modeIndex(mode);
    int before, changed = 0;
    if (m < 0 || !allowed()) {
        return 0;
    }
    lock();
    readProfile();
    roll();
    before = sEarned;
    switch (kind) {
    case PB_REWARD_PLAYED: {
        int acts[PB_WEEK_ACTS], i;
        if (sPlays[m] < PLAYED_PER_DAY) {
            sPlays[m]++;
            pay(m, PB_REWARD_PLAYED, PLAYED_PAY, 0, NULL);
            changed = 1;
        }
        weekActs(sWeek, acts);
        for (i = 0; i < PB_WEEK_ACTS; i++) {
            if (acts[i] == m && !(sWeekPlayed & (1 << i))) {
                sWeekPlayed |= 1 << i;
                pay(m, PB_REWARD_BONUS, WEEK_PAY, 0, "week");
                changed = 1;
            }
        }
        if (!sWeekFull && sWeekPlayed == (1 << PB_WEEK_ACTS) - 1) {
            sWeekFull = 1;
            pay(m, PB_REWARD_BONUS, WEEK_FULL, 0, "full_house");
            changed = 1;
        }
        if (sWeekPlayed == (1 << PB_WEEK_ACTS) - 1) {
            portAchievementCounterMax("box_full_week", 1); /* (Sold Out: the save file loaded as it was played) */
        }
        break;
    }
    case PB_REWARD_GOAL: {
        const int g = goalIndex(mode, key);
        if (g < 0) {
            printf("[playbill] no goal %s.%s (playbill_goals.inc)\n", mode, key != NULL ? key : "(null)");
            fflush(stdout);
        } else {
            int k, all = 1;
            if (!sGoalMet[g]) {
                sGoalMet[g] = 1;
                pay(m, PB_REWARD_GOAL, kGoals[g].tickets, 0, key);
                changed = 1;
            }
            for (k = 0; k < GOALS; k++) {
                all &= strcmp(kGoals[k].mode, kGoals[g].mode) != 0 || sGoalMet[k];
            }
            if (all) {
                portAchievementCounterMax("box_mode_goals", 1); /* (Standing Ovation: every goal of this mode) */
            }
        }
        break;
    }
    case PB_REWARD_RANK: {
        const int top = modeTop(m);
        int r = amount > top ? top : amount, sum = 0, k;
        if (r >= top) {
            r = RANKS; /* (its top rank: the Superstar title, its pay up to there) */
            portAchievementCounterMax("box_superstar", 1); /* (Superstar: the save file loaded as it was reached) */
        }
        if (r > sRank[m]) {
            for (k = sRank[m] + 1; k <= r; k++) {
                sum += kRankPay[k];
            }
            sRank[m] = r;
            pay(m, PB_REWARD_RANK, sum, r, NULL);
            changed = 1;
        }
        break;
    }
    case PB_REWARD_BONUS: {
        char k[KEY_LEN];
        if (key == NULL || key[0] == '\0' || amount <= 0) {
            break;
        }
        snprintf(k, sizeof(k), "%s.%s", mode, key);
        if (!bonusHas(k) && sBonusCount < KEYS_MAX) {
            snprintf(sBonus[sBonusCount++], KEY_LEN, "%s", k);
            pay(m, PB_REWARD_BONUS, amount > BONUS_MAX ? BONUS_MAX : amount, 0, key);
            changed = 1;
        }
        break;
    }
    }
    if (changed) {
        writeProfile();
    }
    before = sEarned - before;
    unlock();
    return before;
}

int portModePlayed(const char* mode) {
    return portModeReward(mode, PB_REWARD_PLAYED, 0, NULL);
}

int portModeGoal(const char* mode, const char* goal) {
    return portModeReward(mode, PB_REWARD_GOAL, 0, goal);
}

int portModeRank(const char* mode, int rank) {
    return portModeReward(mode, PB_REWARD_RANK, rank, NULL);
}

/* --- reading ------------------------------------------------------------------------------------------ */

int portPlaybillModeCount(void) {
    return MODES;
}

const char* portPlaybillModeId(int i) {
    return i >= 0 && i < MODES ? kModes[i].id : "";
}

const char* portPlaybillModeName(int i) {
    return i >= 0 && i < MODES ? kModes[i].name : "";
}

const char* portPlaybillModePurpose(int i) {
    return i >= 0 && i < MODES ? kModes[i].purpose : "";
}

int portPlaybillModeIndex(const char* mode) {
    return modeIndex(mode);
}

/* $TTYD_PLAYBILL_EARN (tests): payouts made once, as the Box Office first asks: a comma list of mode:played,
 * mode:goal:<key>, mode:rank:<n>, mode:bonus:<n>:<key> */
static void testEarn(void) {
    static int sDone;
    char list[512];
    char* v = list;
    char* f;
    const char* e = getenv("TTYD_PLAYBILL_EARN");
    if (sDone || e == NULL || e[0] == '\0') {
        return;
    }
    sDone = 1;
    snprintf(list, sizeof(list), "%s", e);
    while ((f = field(&v, ',')) != NULL) {
        char* parts = f;
        const char* mode = field(&parts, ':');
        const char* kind = field(&parts, ':');
        const char* a1 = field(&parts, ':');
        const char* a2 = field(&parts, ':');
        if (mode == NULL || kind == NULL) {
            continue;
        }
        if (strcmp(kind, "played") == 0) {
            portModePlayed(mode);
        } else if (strcmp(kind, "goal") == 0 && a1 != NULL) {
            portModeGoal(mode, a1);
        } else if (strcmp(kind, "rank") == 0 && a1 != NULL) {
            portModeRank(mode, atoi(a1));
        } else if (strcmp(kind, "bonus") == 0 && a1 != NULL && a2 != NULL) {
            portModeReward(mode, PB_REWARD_BONUS, atoi(a1), a2);
        }
    }
}

int portPlaybillTickets(void) {
    int n;
    testEarn();
    lock();
    readProfile();
    n = sTickets;
    unlock();
    return n;
}

int portPlaybillTicketsEarned(void) {
    int n;
    lock();
    readProfile();
    n = sEarned;
    unlock();
    return n;
}

int portPlaybillRankOf(const char* mode) {
    const int m = modeIndex(mode);
    int n;
    if (m < 0) {
        return 0;
    }
    lock();
    readProfile();
    n = sRank[m];
    unlock();
    return n;
}

const char* portPlaybillRankName(int rank) {
    return rank >= 0 && rank <= RANKS ? kRankNames[rank] : "";
}

/* goal i of the mode (its index in kGoals), -1 */
static int nthGoal(const char* mode, int i) {
    int g, k = 0;
    for (g = 0; g < GOALS && mode != NULL; g++) {
        if (strcmp(kGoals[g].mode, mode) == 0) {
            if (k++ == i) {
                return g;
            }
        }
    }
    return -1;
}

int portPlaybillGoalCount(const char* mode) {
    int g, n = 0;
    for (g = 0; g < GOALS && mode != NULL; g++) {
        n += strcmp(kGoals[g].mode, mode) == 0;
    }
    return n;
}

const char* portPlaybillGoalKey(const char* mode, int i) {
    const int g = nthGoal(mode, i);
    return g >= 0 ? kGoals[g].key : "";
}

const char* portPlaybillGoalName(const char* mode, int i) {
    const int g = nthGoal(mode, i);
    return g >= 0 ? kGoals[g].name : "";
}

const char* portPlaybillGoalNote(const char* mode, int i) {
    (void)mode;
    (void)i;
    return ""; /* (names say it; a row may gain a note later) */
}

int portPlaybillGoalTickets(const char* mode, int i) {
    const int g = nthGoal(mode, i);
    return g >= 0 ? kGoals[g].tickets : 0;
}

int portPlaybillGoalMet(const char* mode, const char* goal) {
    const int g = goalIndex(mode, goal);
    int n;
    if (g < 0) {
        return 0;
    }
    lock();
    readProfile();
    n = sGoalMet[g];
    unlock();
    return n;
}

int portPlaybillGoalsMet(const char* mode) {
    int g, n = 0;
    lock();
    readProfile();
    for (g = 0; g < GOALS && mode != NULL; g++) {
        n += strcmp(kGoals[g].mode, mode) == 0 && sGoalMet[g];
    }
    unlock();
    return n;
}

int portPlaybillPercent(void) {
    int g, m, have = 0;
    const int all = GOALS + MODES * RANKS;
    lock();
    readProfile();
    for (g = 0; g < GOALS; g++) {
        have += sGoalMet[g];
    }
    for (m = 0; m < MODES; m++) {
        have += sRank[m];
    }
    unlock();
    return all > 0 ? have * 100 / all : 0;
}

void portPlaybillWeek(int modes[PB_WEEK_ACTS], int played[PB_WEEK_ACTS]) {
    int i;
    lock();
    readProfile();
    roll();
    weekActs(sWeek, modes);
    for (i = 0; i < PB_WEEK_ACTS; i++) {
        played[i] = (sWeekPlayed >> i) & 1;
    }
    unlock();
}

int portPlaybillWeekBonus(void) {
    return WEEK_PAY;
}

int portPlaybillWeekFullHouse(void) {
    return WEEK_FULL;
}

/* a mode the player can play now: its Lab on and, with switches of its own, one of them on (the Box Office
 * neither suggests, bills nor lists a mode switched off: world entrances follow toggles) */
static int modeOpen(int m) {
    const char* w = kModes[m].switches;
    int any = w == NULL;
    while (w != NULL && *w != 0 && !any) {
        char id[32];
        const char* sp = strchr(w, ' ');
        const int n = sp != NULL ? (int)(sp - w) : (int)strlen(w);
        snprintf(id, sizeof(id), "%.*s", n, w);
        any = portModeOn(id);
        w = sp != NULL ? sp + 1 : NULL;
    }
    return (kModes[m].lab == NULL || portLabOn(kModes[m].lab)) && any;
}

int portPlaybillModeOpen(int i) {
    return i >= 0 && i < MODES && modeOpen(i);
}

int portPlaybillNext(const char** why, const char** goal) {
    int acts[PB_WEEK_ACTS], i, m, best = -1, bestGoal = -1;
    *why = "";
    *goal = "";
    lock();
    readProfile();
    roll();
    weekActs(sWeek, acts);
    for (i = 0; i < PB_WEEK_ACTS; i++) {
        if (!(sWeekPlayed & (1 << i)) && modeOpen(acts[i])) {
            unlock();
            *why = "On this week's bill.";
            return acts[i];
        }
    }
    /* the cheapest goal left of a mode already begun (a rank, a goal, a run today) */
    for (m = 0; m < MODES; m++) {
        int begun = sRank[m] > 0 || sPlays[m] > 0, g;
        for (g = 0; g < GOALS && !begun; g++) {
            begun = sGoalMet[g] && strcmp(kGoals[g].mode, kModes[m].id) == 0;
        }
        if (!begun || !modeOpen(m)) {
            continue;
        }
        for (g = 0; g < GOALS; g++) {
            if (!sGoalMet[g] && strcmp(kGoals[g].mode, kModes[m].id) == 0 &&
                (bestGoal < 0 || kGoals[g].tickets < kGoals[bestGoal].tickets)) {
                bestGoal = g;
                best = m;
            }
        }
    }
    if (best >= 0) {
        unlock();
        *why = "A goal is close: A shows its page.";
        *goal = kGoals[bestGoal].name;
        return best;
    }
    for (m = 1; m < MODES; m++) {
        int g, met = 0;
        for (g = 0; g < GOALS; g++) {
            met |= sGoalMet[g] && strcmp(kGoals[g].mode, kModes[m].id) == 0;
        }
        if (sRank[m] == 0 && !met && modeOpen(m)) {
            unlock();
            *why = "Not tried yet.";
            return m;
        }
    }
    unlock();
    return -1;
}

unsigned portPlaybillSerial(void) {
    unsigned s;
    lock();
    s = sSerial;
    unlock();
    return s;
}

int portPlaybillPaysSince(unsigned serial, PortPlaybillPay* out, int max) {
    const unsigned ring = sizeof(sPays) / sizeof(sPays[0]);
    unsigned s;
    int n = 0;
    lock();
    s = serial + 1;
    if (sSerial > ring && s + ring <= sSerial) {
        s = sSerial - ring + 1;
    }
    for (; s <= sSerial && n < max; s++) {
        out[n++] = sPays[s % ring];
    }
    unlock();
    return n;
}

const char* portPlaybillPayText(const PortPlaybillPay* p, const char* (*tr)(const char*), char* out, int size) {
    char what[96];
    what[0] = '\0';
    if (p->kind == PB_REWARD_PLAYED) {
        snprintf(what, sizeof(what), "%s", tr(kModes[p->mode].name));
    } else if (p->kind == PB_REWARD_RANK) {
        snprintf(what, sizeof(what), tr("%s: %s"), tr(kModes[p->mode].name), tr(kRankNames[p->rank]));
    } else if (p->kind == PB_REWARD_GOAL) {
        const int g = goalIndex(kModes[p->mode].id, p->what);
        snprintf(what, sizeof(what), "%s", g >= 0 ? tr(kGoals[g].name) : p->what);
    } else if (strcmp(p->what, "week") == 0) {
        snprintf(what, sizeof(what), "%s", tr("This week's bill"));
    } else if (strcmp(p->what, "full_house") == 0) {
        snprintf(what, sizeof(what), "%s", tr("A full house: all three this week"));
    } else {
        snprintf(what, sizeof(what), "%s", tr(kModes[p->mode].name));
    }
    snprintf(out, (size_t)size, tr("+%d tickets: %s"), p->tickets, what);
    return out;
}

void portPlaybillQuiet(int frames) {
    lock();
    sQuiet = frames;
    unlock();
}

/* (the Box Office's notice: frames of quiet left, counted down by its caller each frame) */
/* the Start menu is up (playbill.cpp's notice waits: over the tabs it would hide them) */
int portPlaybillMenuUp(void);
int portPlaybillMenuUp(void) {
    const WindowWork* wp = gp != NULL && seqGetSeq() == SEQ_GAME ? winGetPtr() : NULL;
    return wp != NULL && wp->menuState != 0;
}

int portPlaybillQuietTick(void);
int portPlaybillQuietTick(void) {
    int q;
    lock();
    q = sQuiet;
    sQuiet = q > 0 ? q - 1 : 0;
    unlock();
    return q;
}

/* --- unlocks ------------------------------------------------------------------------------------------ */

int portUnlockCount(void) {
    return UNLOCKS;
}

const char* portUnlockId(int i) {
    return i >= 0 && i < UNLOCKS ? kUnlocks[i].id : "";
}

const char* portUnlockName(int i) {
    return i >= 0 && i < UNLOCKS ? kUnlocks[i].name : "";
}

const char* portUnlockNote(int i) {
    return i >= 0 && i < UNLOCKS ? kUnlocks[i].note : "";
}

int portUnlockKind(int i) {
    return i >= 0 && i < UNLOCKS ? kUnlocks[i].kind : -1;
}

int portUnlockCost(int i) {
    return i >= 0 && i < UNLOCKS ? kUnlocks[i].cost : 0;
}

int portUnlockMode(int i) {
    return i >= 0 && i < UNLOCKS ? modeIndex(kUnlocks[i].mode) : -1;
}

int portUnlockShown(int i) {
    return i >= 0 && i < UNLOCKS && kUnlocks[i].wired && (kUnlocks[i].lab == NULL || portLabOn(kUnlocks[i].lab));
}

int portUnlockIndex(const char* id) {
    return unlockIndex(id);
}

const char* portUnlockGameName(int i) {
    const int item = i >= 0 && i < UNLOCKS ? kUnlocks[i].item : 0;
    if (item <= 0 || itemDataTable[item].name == NULL) {
        return NULL;
    }
    return msgSearch(itemDataTable[item].name);
}

int portUnlockOwned(const char* id) {
    int n = 0;
    if (id != NULL && strncmp(id, "rank.", 5) == 0) { /* a mode's Superstar title */
        const int m = modeIndex(id + 5);
        if (m < 0) {
            return 0;
        }
        lock();
        readProfile();
        n = sRank[m] >= RANKS;
        unlock();
        return n;
    } else {
        const int u = unlockIndex(id);
        if (u < 0) {
            return 0;
        }
        lock();
        readProfile();
        n = sOwned[u];
        unlock();
    }
    return n;
}

int portUnlockBuy(const char* id, const char** why) {
    const int u = unlockIndex(id);
    *why = NULL;
    if (u < 0 || !portUnlockShown(u) || kUnlocks[u].cost <= 0) {
        *why = "That isn't sold here.";
        return 0;
    }
    lock();
    readProfile();
    if (sOwned[u]) {
        unlock();
        *why = "You have it already.";
        return 0;
    }
    if (sTickets < kUnlocks[u].cost) {
        unlock();
        *why = "Not enough tickets yet.";
        return 0;
    }
    sTickets -= kUnlocks[u].cost;
    sOwned[u] = 1;
    writeProfile();
    portAchievementCounterMax("box_bought", 1); /* (Front Row Seat) */
    printf("[playbill] bought %s for %d tickets: %d left\n", kUnlocks[u].id, kUnlocks[u].cost, sTickets);
    fflush(stdout);
    unlock();
    return 1;
}

int portUnlockGrant(const char* id) {
    const int u = unlockIndex(id);
    int n = 0;
    if (u < 0 || !allowed()) {
        return 0;
    }
    lock();
    readProfile();
    if (!sOwned[u]) {
        sOwned[u] = 1;
        n = 1;
        writeProfile();
        printf("[playbill] earned %s\n", kUnlocks[u].id);
        fflush(stdout);
    }
    unlock();
    return n;
}

/* the save file loaded now, as the gifts know it ("" none) */
static void fileKey(char* out, size_t size) {
    out[0] = '\0';
    if (gp == NULL || gp->lastSlot < 0 || gp->lastSlot > 3 || pouchGetPtr() == NULL) {
        return;
    }
    snprintf(out, size, "%s:%d:%.16s", PORT_GAME_ID, (int)gp->lastSlot, (const char*)gp->playerName);
}

int portUnlockClaimed(const char* id) {
    char file[48], key[GIFT_LEN];
    int n;
    fileKey(file, sizeof(file));
    if (file[0] == '\0') {
        return 0;
    }
    snprintf(key, sizeof(key), "%s@%s", id, file);
    lock();
    readProfile();
    n = giftHas(key);
    unlock();
    return n;
}

int portUnlockClaim(const char* id, const char** why) {
    const int u = unlockIndex(id);
    char file[48], key[GIFT_LEN];
    *why = NULL;
    if (u < 0 || kUnlocks[u].kind != PB_UNLOCK_GIFT) {
        *why = "That isn't a gift.";
        return 0;
    }
    if (portStateSyncOn() || portReplayActive()) {
        *why = "Not while playing online or watching a replay.";
        return 0;
    }
    if (portModeLeaveName() != NULL) {
        *why = "Leave the mode first: gifts go to the adventure's own Mario.";
        return 0;
    }
    fileKey(file, sizeof(file));
    if (file[0] == '\0' || seqGetSeq() != SEQ_GAME) {
        *why = "Load a save file first.";
        return 0;
    }
    if (!portUnlockOwned(id)) {
        *why = "Buy it first.";
        return 0;
    }
    snprintf(key, sizeof(key), "%s@%s", id, file);
    lock();
    readProfile();
    if (giftHas(key)) {
        unlock();
        *why = "This file has it already.";
        return 0;
    }
    if (sGiftCount >= GIFTS_MAX) {
        unlock();
        *why = "No more gifts can be kept.";
        return 0;
    }
    if (kUnlocks[u].item != 0 && !pouchGetItem((ItemType)kUnlocks[u].item)) {
        unlock();
        *why = "No room in the bag.";
        return 0;
    }
    if (kUnlocks[u].coins > 0) {
        pouchAddCoin(kUnlocks[u].coins);
    }
    snprintf(sGifts[sGiftCount++], GIFT_LEN, "%s", key);
    writeProfile();
    printf("[playbill] gift %s claimed by %s\n", id, file);
    fflush(stdout);
    unlock();
    return 1;
}

const char* portPlaybillTitle(void) {
    static char title[KEY_LEN];
    lock();
    readProfile();
    snprintf(title, sizeof(title), "%s", sTitle);
    unlock();
    return title;
}

int portPlaybillWear(const char* id) {
    if (id != NULL && id[0] != '\0' && !portUnlockOwned(id)) {
        return 0;
    }
    lock();
    readProfile();
    snprintf(sTitle, sizeof(sTitle), "%s", id != NULL ? id : "");
    writeProfile();
    unlock();
    return 1;
}

const char* portPlaybillTitleName(const char* (*tr)(const char*)) {
    return portPlaybillTitleNameOf(portPlaybillTitle(), tr);
}

const char* portPlaybillTitleNameOf(const char* t, const char* (*tr)(const char*)) {
    static char outs[4][96];
    static int which;
    char* out;
    which = (which + 1) % 4;
    out = outs[which];
    out[0] = '\0';
    if (t == NULL) {
        return out;
    }
    if (strncmp(t, "rank.", 5) == 0) {
        const int m = modeIndex(t + 5);
        if (m >= 0) {
            snprintf(out, 96, tr("%s Superstar"), tr(kModes[m].name));
        }
    } else if (t[0] != '\0') {
        const int u = unlockIndex(t);
        if (u >= 0 && kUnlocks[u].kind == PB_UNLOCK_TITLE) {
            snprintf(out, 96, "%s", tr(kUnlocks[u].name));
        }
    }
    return out;
}

/* --- the adventure: a chapter cleared (the story's rise seen in play, as achievements_pc.c's watchChapter; a
 * load that sets the story is not counted) --- */

void portPlaybillStoryFrame(void) {
    static const int kEnds[] = {STORY_STG2_00_BOGGLY_WOODS, STORY_STG5_00_LOGBOOK, STORY_STG8_END_AFTER_THE_BATTLE};
    static const char* const kGoal[] = {"ch1", "ch4", "end"};
    static const int kRank[] = {1, 3, 5}; /* (the Door opened: the adventure's Superstar) */
    static int sPrev = -1;
    static int sLoads = -1;
    int story, i;
    if (seqGetSeq() != SEQ_GAME || pouchGetPtr() == NULL) {
        sPrev = -1;
        return;
    }
    if (portPracticeFileLoads() != sLoads) { /* a file loaded: its story is where it starts, not a rise */
        sLoads = portPracticeFileLoads();
        sPrev = -1;
    }
    story = swStoryPeek();
    if (sPrev >= 0 && story > sPrev && !portStateSyncOn()) {
        for (i = 0; i < (int)(sizeof(kEnds) / sizeof(kEnds[0])); i++) {
            if (sPrev < kEnds[i] && story >= kEnds[i]) {
                portModeGoal(PB_STORY, kGoal[i]);
                portModeRank(PB_STORY, kRank[i]);
            }
        }
    }
    sPrev = story;
}

/* --- the game side's hooks (common code that can't call the Playbill: headless has none) --------------- */

/* Your Troubles (player_trouble.h): made 1, shared 2, five Troubles finished from codes added here 3 */
static void troubleEvent(int ev, unsigned hash) {
    int done = -1;
    if (!portLabOn(LAB)) {
        return;
    }
    switch (ev) {
    case PORT_TROUBLE_EV_MADE:
        lock();
        readProfile();
        if (troubleKeep(T_MADE, hash)) {
            writeProfile();
        }
        unlock();
        portModeGoal(PB_TROUBLES, "made");
        portModeRank(PB_TROUBLES, 1);
        break;
    case PORT_TROUBLE_EV_SHARED:
        portModeGoal(PB_TROUBLES, "shared");
        portModeRank(PB_TROUBLES, 2);
        break;
    case PORT_TROUBLE_EV_ADDED:
        lock();
        readProfile();
        if (!troubleHas(T_MADE, hash) && troubleKeep(T_ADDED, hash)) {
            writeProfile();
        }
        unlock();
        break;
    case PORT_TROUBLE_EV_FINISHED:
        portModePlayed(PB_TROUBLES);
        if (!allowed()) {
            break;
        }
        lock();
        readProfile();
        if (troubleHas(T_ADDED, hash) && !troubleHas(T_MADE, hash) && troubleKeep(T_DONE, hash)) {
            done = sTroubleCount[T_DONE];
            writeProfile();
        }
        unlock();
        if (done >= 0) {
            printf("[playbill] troubles: %d finished from codes added (%u)\n", done, hash);
            fflush(stdout);
        }
        if (done >= TROUBLE_GOAL) {
            portModeGoal(PB_TROUBLES, "codes5");
            portModeRank(PB_TROUBLES, 3);
        }
        break;
    }
}

/* the badge builder (badge_builder.h): a badge made, the badge features' goal "built" and rank 2 (a loadout stored
   1: badge_loadouts_aurora.c; the badge draft won through 3-5: achievements_modes_aurora.c) */
static void badgeMade(void) {
    portModeGoal(PB_BADGES, "built");
    portModeRank(PB_BADGES, 2);
}

/* the title worn online (statesync.h): its id, sent only while the Playbill is on; another player's named here */
static const char* titleOwn(void) {
    return portLabOn(LAB) ? portPlaybillTitle() : "";
}

static const char* titleNameOf(const char* id) {
    const char* name = portPlaybillTitleNameOf(id, portTrGame);
    return name[0] != '\0' ? name : NULL;
}

void portPlaybillHooks(void) {
    gPortTroublePlaybill = troubleEvent;
    gPortBadgeComboMade = badgeMade;
    portStateSyncTitleSource(titleOwn, titleNameOf);
}
