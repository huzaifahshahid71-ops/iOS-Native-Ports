/* The roguelike's run profile and the run's own extras (docs/ROGUELIKE.md; port/include/port/rogue_meta.h):
 * R7 the profile (roguelike_profile.txt, apart from the story's saves: medals earned by each run, spent on unlocks),
 * the unlocks' starts (coins, badges, a partner, revives, a fourth choice, new events), the revive (a battle lost is
 * fought again where the run would end), a boss's reward (a partner's next rank first in the draft), and which floors
 * are shops, events (R5) and Paper Mario 64 floors (R12), from the seed. The run (rogue_aurora.c) calls the hooks of
 * rogue_meta.h; the windows are rogue_shop_aurora.c's, the PM64 parts rogue_pm64_aurora.c's. */
#include "rogue_internal.h"
#include "port/achievements.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/pm64.h"
#include "port/labs.h"
#include "port/playbill.h"
#include "port/settings.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "party.h"
#include "system.h"

#include <SDL3/SDL_mutex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- the unlocks --- */

typedef struct Unlock {
    const char* key; /* the profile's */
    const char* name;
    const char* note;
    int cost;
    int needs;
} Unlock;

static const Unlock kUnlocks[ROGUE_UNLOCKS] = {
    {"coin_purse", "A coin purse", "Each run starts with 20 coins for the shops.", 10, -1},
    {"start_badge", "A badge to start", "Each run starts with a 1 BP badge, worn.", 15, -1},
    {"start_badge2", "A second badge to start", "Each run starts with another 1 BP badge, worn.", 35,
     ROGUE_UNLOCK_BADGE},
    {"start_partner", "A partner to start", "Each run starts with a partner beside Mario.", 25, -1},
    {"revive", "A revive",
     "Once a run, a battle lost is fought again with HP and FP full instead of ending the run.", 30, -1},
    {"revive2", "A second revive", "A second revive in each run.", 60, ROGUE_UNLOCK_REVIVE},
    {"fourth_choice", "A fourth choice", "Every pick offers four rewards instead of three.", 40, -1},
    {"new_events", "New events",
     "Event floors can also be a dojo (a partner's next rank for coins) or a bargain bin (an item swapped for a "
     "better one).",
     20, -1},
};

/* --- the profile (roguelike_profile.txt): the settings page's thread and the game's, under one lock --- */

static SDL_Mutex* sLock;
static int sRead;
static int sMedals, sEarned, sOwned; /* sOwned: bits of ROGUE_UNLOCK_* */
static int sEncoreOpen;               /* the highest encore open (a run won at the one below opens it) */
static int sConverted;                /* the medals and unlocks went to the Playbill (once) */
static int sLastMedals, sLastCount;  /* the last run's, for the page's card */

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

static void profilePath(char* out, size_t size) {
    snprintf(out, size, "%s/roguelike_profile.txt", portSettingsUserPath());
}

/* (under the lock) */
static void readProfile(void) {
    char p[1024], line[512];
    FILE* f;
    if (sRead) {
        return;
    }
    sRead = 1;
    sMedals = sEarned = sOwned = sEncoreOpen = sConverted = 0;
    profilePath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* v = strchr(line, '=');
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '#' || v == NULL) {
            continue;
        }
        *v++ = '\0';
        if (strcmp(line, "medals") == 0) {
            sMedals = atoi(v);
        } else if (strcmp(line, "earned") == 0) {
            sEarned = atoi(v);
        } else if (strcmp(line, "converted") == 0) {
            sConverted = atoi(v) != 0;
        } else if (strcmp(line, "encore") == 0) {
            sEncoreOpen = atoi(v);
            sEncoreOpen = sEncoreOpen < 0 ? 0 : sEncoreOpen > ROGUE_ENCORES ? ROGUE_ENCORES : sEncoreOpen;
        } else if (strcmp(line, "unlocks") == 0) {
            char* k;
            while ((k = field(&v, ',')) != NULL) {
                int i;
                for (i = 0; i < ROGUE_UNLOCKS; i++) {
                    if (strcmp(k, kUnlocks[i].key) == 0) {
                        sOwned |= 1 << i;
                    }
                }
            }
        }
    }
    fclose(f);
    sMedals = sMedals < 0 ? 0 : sMedals;
}

/* (under the lock) */
static void writeProfile(void) {
    char p[1024], text[1024];
    int n, i, first = 1;
    n = snprintf(text, sizeof(text),
                 "# Paper Cut's roguelike profile: medals to spend, medals earned in all, the highest encore open, "
                 "the unlocks bought\n"
                 "medals=%d\nearned=%d\nencore=%d\nconverted=%d\nunlocks=",
                 sMedals, sEarned, sEncoreOpen, sConverted);
    for (i = 0; i < ROGUE_UNLOCKS && n > 0 && n < (int)sizeof(text) - 32; i++) {
        if (sOwned & (1 << i)) {
            n += snprintf(text + n, sizeof(text) - (size_t)n, "%s%s", first ? "" : ",", kUnlocks[i].key);
            first = 0;
        }
    }
    if (n > 0 && n < (int)sizeof(text) - 2) {
        text[n++] = '\n';
        text[n] = '\0';
    }
    profilePath(p, sizeof(p));
    if (!portFileWriteAll(p, text, strlen(text))) {
        printf("[rogue] the profile couldn't be written\n");
        fflush(stdout);
    }
}

int portRogueMedals(void) {
    int n;
    lock();
    readProfile();
    n = sMedals;
    unlock();
    return n;
}

int portRogueMedalsEarned(void) {
    int n;
    lock();
    readProfile();
    n = sEarned;
    unlock();
    return n;
}

/* One currency (the Playbill's tickets): the unlocks are its rows "rogue.<key>" (playbill_unlocks.inc), bought
   here or at the Box Office; the medals are the runs' score only. A profile's medals and the unlocks they bought
   before are the Playbill's once (convertMedals). */
static const char* unlockId(int u) {
    static char ids[ROGUE_UNLOCKS][32];
    if (ids[u][0] == '\0') {
        snprintf(ids[u], sizeof(ids[u]), "rogue.%s", kUnlocks[u].key);
    }
    return ids[u];
}

/* the Playbill's tickets are the currency while its Lab is on; else the medals as before */
int portRogueTickets(void) {
    return portLabOn("playbill");
}

int portRogueUnlockOwned(int u) {
    int n;
    if (u < 0 || u >= ROGUE_UNLOCKS) {
        return 0;
    }
    if (portRogueTickets()) {
        return portUnlockOwned(unlockId(u));
    }
    lock();
    readProfile();
    n = (sOwned >> u) & 1;
    unlock();
    return n;
}

int portRogueUnlockCost(int u) {
    if (u < 0 || u >= ROGUE_UNLOCKS) {
        return 0;
    }
    return portRogueTickets() ? portUnlockCost(portUnlockIndex(unlockId(u))) : kUnlocks[u].cost;
}

int portRogueWallet(void) {
    return portRogueTickets() ? portPlaybillTickets() : portRogueMedals();
}

int portRogueUnlockNeeds(int u) {
    return u >= 0 && u < ROGUE_UNLOCKS ? kUnlocks[u].needs : -1;
}

const char* portRogueUnlockName(int u) {
    return u >= 0 && u < ROGUE_UNLOCKS ? kUnlocks[u].name : "";
}

const char* portRogueUnlockNote(int u) {
    return u >= 0 && u < ROGUE_UNLOCKS ? kUnlocks[u].note : "";
}

int portRogueUnlockBuy(int u, const char** why) {
    *why = NULL;
    if (u < 0 || u >= ROGUE_UNLOCKS) {
        *why = "No such unlock.";
        return 0;
    }
    if (portRogueUnlockOwned(u)) {
        *why = "Already unlocked.";
    } else if (kUnlocks[u].needs >= 0 && !portRogueUnlockOwned(kUnlocks[u].needs)) {
        *why = "Unlock the one before it first.";
    } else if (!portRogueTickets()) {
        lock();
        readProfile();
        if (sMedals < kUnlocks[u].cost) {
            *why = "Not enough medals: runs earn them.";
        } else {
            sMedals -= kUnlocks[u].cost;
            sOwned |= 1 << u;
            writeProfile();
            printf("[rogue] unlocked %s for %d medals (%d left)\n", kUnlocks[u].key, kUnlocks[u].cost, sMedals);
            fflush(stdout);
        }
        unlock();
    } else if (portUnlockBuy(unlockId(u), why)) {
        printf("[rogue] unlocked %s for %d tickets (%d left)\n", kUnlocks[u].key, portRogueUnlockCost(u),
               portPlaybillTickets());
        fflush(stdout);
    }
    return *why == NULL;
}

/* once: the medals a profile has to spend become tickets (two medals a ticket, the unlocks' prices halved alike),
   the unlocks it bought the Playbill's (game thread, the first frame) */
static void convertMedals(void) {
    int u, medals, owned, paid = 0;
    if (!portRogueTickets()) {
        return; /* (the Playbill off: the medals stay the currency) */
    }
    lock();
    readProfile();
    medals = sMedals;
    owned = sOwned;
    if (sConverted) {
        unlock();
        return;
    }
    sConverted = 1;
    sMedals = 0;
    writeProfile();
    unlock();
    for (u = 0; u < ROGUE_UNLOCKS; u++) {
        if (owned & (1 << u)) {
            portUnlockGrant(unlockId(u));
        }
    }
    if (medals / 2 > 0) {
        paid = portModeReward(PB_ROGUE, PB_REWARD_BONUS, medals / 2, "rogue.medals");
    }
    printf("[rogue] medals converted once: %d medals -> %d tickets, unlocks %#x now the Playbill's\n", medals, paid,
           owned);
    fflush(stdout);
}

int portRogueLastMedals(int* medals, int* total) {
    int n;
    lock();
    readProfile();
    *medals = sLastMedals;
    *total = sMedals;
    n = sLastCount;
    unlock();
    return n;
}

/* --- the run's own --- */

static RogueMetaRun sRun;
static int has(int u);
static int* sEncoreSet; /* the "rogue_encore" setting */
static int sTestEncore = -1; /* tests: $TTYD_ROGUE_ENCORE */

int portRogueEncoreOpen(void) {
    int n;
    lock();
    readProfile();
    n = sEncoreOpen;
    unlock();
    return n;
}

int portRogueEncore(void) {
    return portRogueActive() ? sRun.encore : 0;
}

int rogueEncore(void) {
    return sRun.encore;
}

int rogueMetaEventCount(void) {
    return has(ROGUE_UNLOCK_EVENTS) ? EVENTS : EVENT_DOJO;
}
static int sResumed;  /* the run was continued: its floors as they were kept */
static int sLent;     /* the file's PM64 partners' looks kept (roguePm64Lend) */
static int sRevived;  /* a count, for the page */
static int* sUseUnlocks;
static int* sPm64Floors;

RogueMetaRun* rogueMetaRun(void) {
    return &sRun;
}

int portRogueCoins(void) {
    return portRogueActive() && pouchGetPtr() != NULL ? pouchGetPtr()->coins : 0;
}

int portRogueRevives(void) {
    return portRogueActive() ? sRun.revives : 0;
}

int portRogueFloorPm64(void) {
    const int f = portRogueFloor();
    /* (R3: a chapter area keeps its chapter's own enemies and music) */
    return f >= 1 && f <= ROGUE_MAX_FLOORS && sRun.pm64[f] && roguePm64Ready() && rogueFloorKindAt(f) != ROGUE_AREA;
}

int portRogueRevived(void) {
    return sRevived;
}

int rogueTestPick(void) {
    const char* v = getenv("TTYD_ROGUE_PICK");
    return v != NULL && *v ? atoi(v) : -1;
}

static int has(int u) {
    return (sRun.unlocks >> u) & 1;
}

/* a 1 BP badge from the seed, not one the pouch has */
static void startBadge(PortSeedRand* r) {
    int tries;
    for (tries = 0; tries < 20; tries++) {
        const short id = rogueBadgeOf(r, 0);
        if (!pouchCheckItem(id)) {
            const RoguePick p = {PICK_BADGE, id};
            rogueGive(&p);
            printf("[rogue] start: badge %d\n", id);
            return;
        }
    }
}

void rogueMetaStart(unsigned seed, int floors, int difficulty) {
    PortSeedRand r;
    (void)floors;
    (void)difficulty;
    memset(&sRun, 0, sizeof(sRun));
    sResumed = 0;
    convertMedals(); /* (the Playbill switched on since the game started: the medals become tickets now, once) */
    /* (none in a run that must be everyone's same: today's run, a versus run or race: rogue_net_aurora.c) */
    if ((sUseUnlocks == NULL || *sUseUnlocks) && !rogueNetPlain()) {
        int u;
        for (u = 0; u < ROGUE_UNLOCKS; u++) {
            sRun.unlocks |= portRogueUnlockOwned(u) << u; /* (the Playbill's: one currency) */
        }
    }
    sRun.revives = has(ROGUE_UNLOCK_REVIVE) + has(ROGUE_UNLOCK_REVIVE2);
    /* the encore asked for, as far as it is open (none in a run everyone plays the same) */
    if (!rogueNetPlain()) {
        const int want = sTestEncore >= 0 ? sTestEncore : sEncoreSet != NULL ? *sEncoreSet : 0;
        const int open = sTestEncore >= 0 ? ROGUE_ENCORES : portRogueEncoreOpen();
        sRun.encore = want < open ? want : open;
    }
    roguePm64Lend();
    sLent = 1;
    portSeedRandInit(&r, seed ^ 0x57A27u);
    if (has(ROGUE_UNLOCK_COINS)) {
        pouchAddCoin(20);
    }
    if (has(ROGUE_UNLOCK_BADGE)) {
        startBadge(&r);
    }
    if (has(ROGUE_UNLOCK_BADGE2)) {
        startBadge(&r);
    }
    if (has(ROGUE_UNLOCK_PARTNER)) {
        RoguePick p = {PICK_PARTNER, (short)(1 + portSeedRandNext(&r, 7))};
        if (!rogueMetaPartnerDraw(&r, &p)) {
            p.kind = PICK_PARTNER;
        }
        rogueGive(&p);
        printf("[rogue] start: partner %d:%d\n", p.kind, p.id);
    }
    printf("[rogue] unlocks for the run: %#x (%d coins, %d revives), encore %d\n", sRun.unlocks,
           pouchGetPtr()->coins, sRun.revives, sRun.encore);
    fflush(stdout);
}

void rogueMetaResume(const RogueMetaRun* m) {
    sRun = *m;
    sResumed = 1;
    roguePm64Lend();
    sLent = 1;
    portPm64WornSet(sRun.worn); /* (the run's PM64 partners on their hosts again) */
}

void rogueMetaKeep(RogueMetaRun* out) {
    if (sLent && roguePm64PartnersReady()) {
        portPm64WornGet(sRun.worn); /* (a look changed on the Party tab is kept too) */
    }
    *out = sRun;
}

void rogueMetaRestore(void) {
    rogueShopClose();
    if (sLent) {
        sLent = 0;
        roguePm64Return();
    }
}

/* --- the floors --- */

/* $TTYD_ROGUE_FLOORS=<floor>:shop|event[:<event>]|pm64|battle,...: tests, those floors so (battle: as planned) */
static unsigned char sForced[ROGUE_MAX_FLOORS + 1]; /* tests: floors $TTYD_ROGUE_FLOORS made so (the tour's column of one) */

int rogueMetaForced(int floor) {
    return floor >= 1 && floor <= ROGUE_MAX_FLOORS && sForced[floor];
}

int rogueMetaTestNamed(int floor) {
    const char* e = getenv("TTYD_ROGUE_FLOORS");
    char list[256];
    char* rest = list;
    char* item;
    if (e == NULL || *e == '\0') {
        return 0;
    }
    snprintf(list, sizeof(list), "%s", e);
    while ((item = field(&rest, ',')) != NULL) {
        if (atoi(item) == floor && strchr(item, ':') != NULL) {
            return 1;
        }
    }
    return 0;
}

static void testFloors(int floors) {
    const char* e = getenv("TTYD_ROGUE_FLOORS");
    char list[256];
    char* rest = list;
    char* item;
    if (e == NULL || *e == '\0') {
        return;
    }
    snprintf(list, sizeof(list), "%s", e);
    while ((item = field(&rest, ',')) != NULL) {
        const int f = atoi(item);
        const char* what = strchr(item, ':');
        if (f < 1 || f > floors || what == NULL) {
            continue;
        }
        what++;
        sForced[f] = 1;
        if (strncmp(what, "shop", 4) == 0) {
            sRun.kind[f] = ROGUE_SHOP;
        } else if (strncmp(what, "event", 5) == 0) {
            const char* k = strchr(what, ':');
            sRun.kind[f] = ROGUE_EVENT;
            sRun.event[f] = (unsigned char)(k != NULL ? atoi(k + 1) % EVENTS : EVENT_FOUNTAIN);
        } else if (strncmp(what, "pm64", 4) == 0) {
            sRun.pm64[f] = 1;
        } else if (strncmp(what, "battle", 6) == 0) {
            sRun.kind[f] = 0; /* (the plan's own floor, no shop or event) */
        }
    }
}

static int eventCount(void) {
    return has(ROGUE_UNLOCK_EVENTS) ? EVENTS : EVENT_DOJO;
}

void rogueMetaPlan(unsigned seed, int floors, int difficulty) {
    PortSeedRand r;
    int f, b, last = -1;
    char line[256];
    size_t used;
    (void)difficulty;
    if (!sResumed) {
        memset(sRun.kind, 0, sizeof(sRun.kind));
        memset(sRun.event, 0, sizeof(sRun.event));
        memset(sRun.pm64, 0, sizeof(sRun.pm64));
        memset(sForced, 0, sizeof(sForced));
        portSeedRandInit(&r, seed ^ 0x5409Eu);
        /* (the tour map's stops are the shops and events now, chosen on the way: rogue_route_aurora.c; the
           blocks' draws below stay, so the PM64 floors' draws after them are as before) */
        /* a block of five floors: one shop or event on one of its battle floors (not the first floor); from the
           tenth floor on, a second, an event, when three battle floors are left */
        for (b = 0; b * 5 < floors; b++) {
            int cand[5], n = 0, k;
            for (f = b * 5 + 1; f <= b * 5 + 5 && f <= floors; f++) {
                if (f >= 2 && rogueFloorKindAt(f) == ROGUE_BATTLE) {
                    cand[n++] = f;
                }
            }
            for (k = 0; k < (b >= 2 && n >= 3 ? 2 : 1) && n > 0; k++) {
                const int i = (int)portSeedRandNext(&r, (unsigned)n);
                const int at = cand[i];
                /* (the first of a block a shop by chance: one in two, every other block one in three) */
                const int shop = k == 0 && portSeedRandNext(&r, b % 2 == 0 ? 2u : 3u) == 0;
                cand[i] = cand[--n];
                (void)at;
                if (!shop) {
                    int e = (int)portSeedRandNext(&r, (unsigned)eventCount());
                    if (e == last) {
                        e = (e + 1) % eventCount();
                    }
                    last = e;
                }
            }
        }
        /* Paper Mario 64 floors (a ROM linked, "rogue_pm64"): 1, each block of five by chance (one at least); 2,
           every floor */
        if (roguePm64Ready() && sPm64Floors != NULL && *sPm64Floors > 0) {
            const int blocks = (floors + 4) / 5;
            const int sure = (int)portSeedRandNext(&r, (unsigned)blocks);
            for (b = 0; b < blocks; b++) {
                if (*sPm64Floors >= 2 || b == sure || portSeedRandNext(&r, 2) == 0) {
                    for (f = b * 5 + 1; f <= b * 5 + 5 && f <= floors; f++) {
                        sRun.pm64[f] = 1;
                    }
                }
            }
        }
        testFloors(floors);
    }
    used = (size_t)snprintf(line, sizeof(line), "[rogue] extras:");
    for (f = 1; f <= floors && used < sizeof(line) - 24; f++) {
        if (sRun.kind[f] == ROGUE_SHOP || sRun.kind[f] == ROGUE_EVENT || sRun.kind[f] == ROGUE_ELITE ||
            sRun.kind[f] == ROGUE_TREASURE || sRun.kind[f] == ROGUE_REST) {
            if (rogueFloorKindAt(f) != ROGUE_BATTLE && rogueFloorKindAt(f) != sRun.kind[f]) {
                sRun.kind[f] = 0; /* (only a battle floor becomes one) */
                continue;
            }
            rogueFloorSetKind(f, sRun.kind[f]);
            if (sRun.kind[f] == ROGUE_SHOP) {
                used += (size_t)snprintf(line + used, sizeof(line) - used, " %d shop", f);
            } else if (sRun.kind[f] == ROGUE_EVENT) {
                used += (size_t)snprintf(line + used, sizeof(line) - used, " %d event %d", f, sRun.event[f]);
            } else {
                used += (size_t)snprintf(line + used, sizeof(line) - used, " %d kind %d", f, sRun.kind[f]);
            }
        }
        if (sRun.pm64[f] && used < sizeof(line) - 24) {
            used += (size_t)snprintf(line + used, sizeof(line) - used, " %d pm64", f);
        }
    }
    printf("%s\n", line);
    fflush(stdout);
}

int rogueMetaFloorOpen(int floor) {
    if (floor < 1 || floor > ROGUE_MAX_FLOORS || (sRun.kind[floor] != ROGUE_SHOP && sRun.kind[floor] != ROGUE_EVENT)) {
        return 0;
    }
    rogueShopOpen(portRogueSeed(), floor, sRun.kind[floor], sRun.event[floor]);
    return 1;
}

int rogueMetaUp(void) {
    return rogueShopUp();
}

void rogueMetaFrame(void) {
    rogueShopFrame();
}

/* --- battles --- */

void rogueMetaBattleArm(NpcEntry* npc) {
    if (npc != NULL && sRun.revives > 0) {
        npc->battleInfo.battleFlags |= NPC_BATTLE_LOSS_OK; /* (a loss comes back to the run: rogueMetaRevive) */
        printf("[rogue] floor %d: a revive is held (%d)\n", portRogueFloor(), sRun.revives);
        fflush(stdout);
    }
}

void rogueMetaBattleWon(int floor, int kind) {
    int coins = rogueCoinsFor(portRogueSeed(), floor, kind);
    if (kind == ROGUE_ELITE) {
        coins *= 2; /* (a tough fight) */
        sRun.elites++;
    }
    if (sRun.encore >= 6) {
        coins -= coins / 4; /* (encore 6: fewer coins) */
    }
    pouchAddCoin(coins);
    sRun.coins += coins;
    if (kind == ROGUE_BOSS) {
        sRun.bosses++;
        sRun.bossReward = 1;
    }
    printf("[rogue] floor %d: +%d coins (%d)\n", floor, coins, pouchGetPtr()->coins);
    fflush(stdout);
}

int rogueMetaRevive(int floor) {
    PouchData* p = pouchGetPtr();
    int i;
    if (sRun.revives <= 0) {
        return 0;
    }
    sRun.revives--;
    sRevived++;
    p->currentHP = p->maximumHP;
    p->currentFP = p->maximumFP;
    for (i = 1; i <= 7; i++) {
        p->partyData[i].currentHP = p->partyData[i].maximumHP;
    }
    printf("[rogue] revived on floor %d: HP %d, FP %d, %d revives left\n", floor, p->currentHP, p->currentFP,
           sRun.revives);
    fflush(stdout);
    return 1;
}

/* --- the draft --- */

/* (the run's own unlocks and rewards: never another mode's draft, the Pit of 1000's) */
int rogueMetaDraftChoices(void) {
    if (!portRogueActive()) {
        return 3;
    }
    return (has(ROGUE_UNLOCK_CHOICE) ? 4 : 3) - (sRun.encore >= 7); /* (encore 7: one fewer) */
}

int rogueMetaDraftFirst(RoguePick* out) {
    const PouchData* p = pouchGetPtr();
    int i, best = 0;
    if (!sRun.bossReward || !portRogueActive()) {
        return 0;
    }
    sRun.bossReward = 0;
    /* the partner of the lowest rank who can rank up */
    for (i = 1; i <= 7; i++) {
        if (partyChkJoin((PartyId)i) && p->partyData[i].attackLevel < 2 &&
            (best == 0 || p->partyData[i].attackLevel < p->partyData[best].attackLevel)) {
            best = i;
        }
    }
    if (best == 0) {
        return 0;
    }
    out->kind = PICK_UPGRADE;
    out->id = (short)UPGRADE_ID(UPGRADE_RANK, best);
    printf("[rogue] a boss's reward: partner %d's next rank first\n", best);
    fflush(stdout);
    return 1;
}

/* --- the run's end: medals --- */

void rogueMetaEnded(int result, int reached, int floors, int difficulty) {
    int cleared = result == ROGUE_WON ? floors : reached - 1, m;
    cleared = cleared < 0 ? 0 : cleared;
    m = cleared + 3 * sRun.bosses + (result == ROGUE_WON ? 5 + floors / 5 : 0);
    if (difficulty == ROGUE_EASY) {
        m = (m + 1) / 2;
    } else if (difficulty == ROGUE_HARD) {
        m += m / 2;
    }
    lock();
    readProfile();
    sEarned += m; /* (with the Playbill on, a score: the tickets are the currency, paid below and on the results) */
    if (!portRogueTickets()) {
        sMedals += m;
    }
    /* a run won at the highest encore open (not on Easy) opens the next */
    if (result == ROGUE_WON && difficulty != ROGUE_EASY && sRun.encore >= sEncoreOpen && sEncoreOpen < ROGUE_ENCORES) {
        sEncoreOpen = sRun.encore + 1;
        printf("[rogue] encore %d open\n", sEncoreOpen);
    }
    sLastMedals = m;
    sLastCount++;
    writeProfile();
    printf("[rogue] medals: +%d (%d now, %d earned in all)\n", m, sMedals, sEarned);
    fflush(stdout);
    {
        const int open = sEncoreOpen;
        unlock();
        /* the Playbill (port/include/port/playbill.h): a run played, its goals, the rank by the encores won (1 a
           win, 2 encore 2, 3 encore 4, 4 encore 7, 5 encore 10) */
        portModePlayed(PB_ROGUE);
        portModeGoal(PB_ROGUE, "first_run");
        if (portRogueDaily()) {
            portModeGoal(PB_ROGUE, "daily");
        }
        if (result == ROGUE_WON) {
            /* (the highest encore won: this run's, or the one below the highest open) */
            const int won = sRun.encore > open - 1 ? sRun.encore : open - 1;
            portModeGoal(PB_ROGUE, "win");
            portAchievementCounterMax("rogue_won", 1);              /* (Rave Reviews) */
            portAchievementCounterMax("rogue_encore", sRun.encore); /* (Encore!: encore 3 or higher) */
            if (sRun.encore >= 3) {
                portModeGoal(PB_ROGUE, "encore3");
            }
            portModeRank(PB_ROGUE, won >= 10 ? 5 : won >= 7 ? 4 : won >= 4 ? 3 : won >= 2 ? 2 : 1);
        }
    }
}

/* --- tests and start --- */

/* $TTYD_ROGUE_MEDALS=<n>: the profile's medals set to n; $TTYD_ROGUE_UNLOCK=<key>,...: those bought, as the page
   would (on the game's first frame: the user folder known by then) */
static void frameHook(void) {
    static int sDone;
    const char* medals;
    const char* buy;
    if (sDone) {
        return;
    }
    sDone = 1;
    medals = getenv("TTYD_ROGUE_MEDALS");
    buy = getenv("TTYD_ROGUE_UNLOCK");
    if (medals != NULL && *medals) {
        lock();
        readProfile();
        sMedals = atoi(medals);
        writeProfile();
        unlock();
        printf("[rogue] test: %d medals\n", portRogueMedals());
    }
    convertMedals(); /* (after a test's medals: they become tickets as a player's would) */
    if (buy != NULL && *buy) {
        char list[256];
        char* rest = list;
        char* k;
        snprintf(list, sizeof(list), "%s", buy);
        while ((k = field(&rest, ',')) != NULL) {
            int u;
            for (u = 0; u < ROGUE_UNLOCKS; u++) {
                const char* why = NULL;
                if (strcmp(k, kUnlocks[u].key) == 0 && !portRogueUnlockBuy(u, &why)) {
                    printf("[rogue] test: %s not unlocked: %s\n", k, why);
                }
            }
        }
    }
    fflush(stdout);
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void rogueMetaInit(void) {
    if (sLock == NULL) {
        sLock = SDL_CreateMutex();
    }
    sUseUnlocks = portSettingsDeclare("rogue_unlocks", 1, 0, 1);
    sPm64Floors = portSettingsDeclare("rogue_pm64", 0, 0, 2);
    sEncoreSet = portSettingsDeclare("rogue_encore", 0, 0, ROGUE_ENCORES);
    if (getenv("TTYD_ROGUE_ENCORE") != NULL && *getenv("TTYD_ROGUE_ENCORE")) {
        sTestEncore = atoi(getenv("TTYD_ROGUE_ENCORE")); /* tests: the run's encore, open or not */
    }
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    roguePm64Init();
}
