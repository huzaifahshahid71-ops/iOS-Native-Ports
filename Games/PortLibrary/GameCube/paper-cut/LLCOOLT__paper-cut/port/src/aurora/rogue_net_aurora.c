/* The roguelike's seeds and online runs (port/include/port/rogue.h, docs/ROGUELIKE.md "Seed codes, the daily run"
 * and "Online"): R9 the seed codes and the daily run (its board: board_run_aurora.c), R10 runs over state sync.
 *
 * - Co-op: one run, the host's. Playing together, the host's "Start a run" is everyone's: the guests' games follow
 *   the host's world onto its floors as they follow it anywhere (statesync_coop_pc.inc), its battles are shared
 *   battles (each guest's floor script puts the hidden stand-in there for the invitation, as the modes' maps do),
 *   and each guest's game mirrors the run from the host's word: its floor, the run's pouch (lent here too, so the
 *   host's progress kept in this game is never touched) and the pick of one of three, drawn over its room; the
 *   pick is Mario's player's (seat 1, the host's rule for every co-op choice): a controller already plays the
 *   host's controller 1, and a click or tap on the mirrored pick is sent to the host.
 * - Versus and race: the host's start gives every game the same seed, difficulty and floors, and each player
 *   plays their own run (a party game: nobody follows anyone meanwhile, each floor its own, statesync_pc.c's
 *   partyModeHold); each game tells the others its floor, time and end, shown over the picture. A race ends
 *   everyone's run when one is won.
 *
 * Every word goes through the host (portStateSyncRogueSend, statesync_modes_pc.inc: one message type of the modes'
 * range, its own kinds within it). A game without this file never says hello, and the host starts no run together
 * while one of its players hasn't (the protocol stays the same: an older game ignores these words). */
#include "rogue_internal.h"
#include "port/hud.h"
#include "port/boards.h"
#include "port/labs.h"
#include "port/date_seed.h"
#include "port/mode_lending.h"
#include "port/practice.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/ui_kit.h"
#include "port/battlex.h"
#include "data/item_data.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "system.h"

#include <SDL3/SDL_timer.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (a literal: kept) */

/* --- seed codes and the daily run (R9) --- */

static const char kCodeLetters[33] = "0123456789ABCDEFGHJKMNPQRSTVWXYZ"; /* (no I, L, O, U: read aloud safely) */

static unsigned codeCheck(unsigned data) {
    unsigned x = data * 0x9E3779B1u;
    x ^= x >> 15;
    x *= 0x2C1B3C6Du;
    x ^= x >> 12;
    return x & 0x1FFu;
}

void portRogueCode(unsigned seed, int difficulty, int floorsChoice, char* out, int size) {
    const unsigned data = (seed % 100000u) | ((unsigned)(difficulty & 3) << 17) | ((unsigned)(floorsChoice & 3) << 19);
    const unsigned v = data | (codeCheck(data) << 21);
    char c[6];
    int i;
    for (i = 0; i < 6; i++) {
        c[5 - i] = kCodeLetters[(v >> (5 * i)) & 31u];
    }
    snprintf(out, (size_t)size, "%c%c%c-%c%c%c", c[0], c[1], c[2], c[3], c[4], c[5]);
}

int portRogueCodeRead(const char* text, unsigned* seed, int* difficulty, int* floorsChoice) {
    unsigned v = 0, data;
    int n = 0;
    for (; text != NULL && *text != '\0'; text++) {
        char ch = *text;
        const char* at;
        if (ch == '-' || ch == ' ') {
            continue;
        }
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        ch = ch == 'O' ? '0' : (ch == 'I' || ch == 'L') ? '1' : ch;
        at = strchr(kCodeLetters, ch);
        if (ch == '\0' || at == NULL || n >= 6) {
            return 0;
        }
        v = (v << 5) | (unsigned)(at - kCodeLetters);
        n++;
    }
    data = v & 0x1FFFFFu;
    if (n != 6 || codeCheck(data) != (v >> 21) || (data & 0x1FFFFu) == 0 || (data & 0x1FFFFu) > 99999u ||
        ((data >> 17) & 3u) >= ROGUE_DIFFICULTIES) {
        return 0;
    }
    *seed = data & 0x1FFFFu;
    *difficulty = (int)((data >> 17) & 3u);
    *floorsChoice = (int)((data >> 19) & 3u);
    return 1;
}

unsigned portRogueDailySeed(unsigned day) {
    return 1u + portDateSeedOf(day ^ 0x524F4755u) % 99999u; /* (within the seed setting's 1..99999: a code) */
}

void portRogueDailyCode(unsigned day, char* out, int size) {
    portRogueCode(portRogueDailySeed(day), ROGUE_DAILY_DIFFICULTY, ROGUE_DAILY_FLOORS, out, size);
}

static int sDailyAsked, sDaily;

int portRogueDaily(void) {
    return sDaily && portRogueActive();
}

/* --- the online run's state --- */

enum {
    K_HELLO,  /* every game, now and then: this game has the roguelike online (no payload) */
    K_START,  /* the host: a versus run or race for everyone (StartMsg) */
    K_STATE,  /* the run's owner: its state (StateMsg; a co-op host's with the run's pouch after it) */
    K_PICK,   /* Mario's player, a co-op guest: u8 floor, u8 the pick (0-2) */
};

/* the words, little-endian packed by hand (as the modes' are): fixed-width fields only */
typedef struct StartMsg {
    uint8_t net, difficulty, floors, pad;
    uint32_t seed, runId;
} StartMsg;

typedef struct StateMsg {
    uint8_t net, active, floor, floors;
    uint8_t difficulty, result, drafting, cursor; /* result: 0 under way, ROGUE_LEFT/WON/LOST + 1 once over */
    uint8_t hasPouch, count, pad[2];              /* count: the draft's choices (2-4: an encore, the unlock);
                                                     pad[0]: the host's tour map is up (older games: 0) */
    uint32_t seed, runId, ms;
    int16_t choices[ROGUE_DRAFT_MAX][2];
} StateMsg;

#define STATE_BYTES ((int)sizeof(StateMsg))
#define POUCH_BYTES ((int)sizeof(PouchData))
typedef char kStateMsgFits[sizeof(StateMsg) == 40 ? 1 : -1];

static unsigned sHello;         /* players (bit p) that said hello */
static unsigned sHelloAt;       /* G frame of the last hello sent */
static int sNet;                /* ROGUE_NET_* of this game's own run (0 none) */
static uint32_t sRunId;         /* this game's online run */
static int sApart;              /* a versus run or race under way among the players: nobody follows anyone */
static unsigned long long sApartAt; /* SDL ms of the last word of it */

static struct {
    int pending;
    StartMsg m;
    unsigned long long at;
} sStart; /* the host's versus start, taken once this game is free */

static struct {
    int asked;
    unsigned seed;
    int difficulty, floors;
} sAsk; /* the next run's own parameters (a versus start, a test, a daily run) */

/* the co-op guest's mirror of the host's run */
static struct {
    int on;
    StateMsg s;
    PouchData pouch, saved, applied;
    int havePouch, pouchFresh, savedOk;
    unsigned long long heardAt;
    int drift;
    int loads; /* portPracticeFileLoads when the run was taken up: a file loaded since is this game's own */
} sMirror;

/* the others' runs (versus, race) */
typedef struct Rival {
    int known;
    StateMsg s;
    unsigned long long at;
} Rival;
static Rival sRivals[SS_PLAYERS + 1];
static int sRemotePick = -1, sRemoteFloor;

static unsigned long long nowMs(void) {
    return SDL_GetTicks();
}

static int linked(void) {
    return portStateSyncLinked();
}

static int isHost(void) {
    return portStateSyncPartyRole() == 1;
}

static int isGuest(void) {
    return portStateSyncPartyRole() == 2;
}

int portRogueNetKind(void) {
    return sMirror.on ? ROGUE_NET_COOP : portRogueActive() ? sNet : 0;
}

int portRogueNetFollowing(void) {
    return sMirror.on;
}

int portRogueNetApart(void) {
    return sApart && linked();
}

int portRogueNetHostFloor(int* floor, int* floors) {
    if (!sMirror.on) {
        return 0;
    }
    *floor = sMirror.s.floor;
    *floors = sMirror.s.floors;
    return 1;
}

int portRogueNetModeFloor(void) {
    if (sMirror.on) {
        return 3000 + sMirror.s.floor; /* (the host's: the same room's players, a shared battle's) */
    }
    if (!portRogueActive() || sNet == 0) {
        return 0;
    }
    if (sNet == ROGUE_NET_COOP) {
        return 3000 + portRogueFloor();
    }
    /* each player's own floor (no one else's battle, ghost or room is this one's) */
    return 4000 + 100 * portStateSyncMe() + portRogueFloor();
}

int portRogueNetRival(int i, char* name, int size, int* floor, int* floors, int* state, unsigned long long* ms) {
    int p, n = 0;
    for (p = 1; p <= SS_PLAYERS; p++) {
        const Rival* r = &sRivals[p];
        if (!r->known || p == portStateSyncMe()) {
            continue;
        }
        if (n++ == i) {
            snprintf(name, (size_t)size, "%s", portStateSyncPlayerName(p));
            *floor = r->s.floor;
            *floors = r->s.floors;
            *state = r->s.result == 0 ? -1 : r->s.result - 1;
            *ms = r->s.ms;
            return 1;
        }
    }
    return 0;
}

/* --- the words --- */

static void tell(int to, int kind, const void* p, size_t n) {
    portStateSyncRogueSend(to, kind, p, n);
}

static void fillState(StateMsg* m, int result) {
    RoguePick c[ROGUE_DRAFT_MAX];
    int cursor = 0, floor = 0, i;
    memset(m, 0, sizeof(*m));
    m->net = (uint8_t)sNet;
    m->active = (uint8_t)(portRogueActive() && result == 0);
    m->floor = (uint8_t)(portRogueActive() ? portRogueFloor() : sRivals[0].s.floor);
    m->floors = (uint8_t)portRogueFloors();
    m->difficulty = (uint8_t)portRogueDifficulty();
    m->result = (uint8_t)result;
    m->seed = portRogueSeed();
    m->runId = sRunId;
    m->ms = (uint32_t)(portRogueActive() ? portRogueElapsed() : sRivals[0].s.ms);
    m->pad[0] = (uint8_t)(m->active && portRogueRouteUp());
    m->pad[1] = (uint8_t)(rogueDraftPicker() + 1); /* (the seat whose player picks: the picks take turns) */
    if (m->active && (m->count = (uint8_t)rogueDraftShown(c, &cursor, &floor)) != 0) {
        m->drafting = 1;
        m->cursor = (uint8_t)cursor;
        for (i = 0; i < m->count; i++) {
            m->choices[i][0] = c[i].kind;
            m->choices[i][1] = c[i].id;
        }
    }
}

static void sendState(int result, int withPouch) {
    static uint8_t buf[STATE_BYTES + POUCH_BYTES];
    StateMsg m;
    size_t n = STATE_BYTES;
    fillState(&m, result);
    if (withPouch && sNet == ROGUE_NET_COOP && m.active) {
        m.hasPouch = 1;
        memcpy(buf + STATE_BYTES, pouchGetPtr(), POUCH_BYTES);
        n += POUCH_BYTES;
    }
    memcpy(buf, &m, STATE_BYTES);
    sRivals[0].s = m; /* (this game's last word: its end's floor and time) */
    tell(SS_ALL, K_STATE, buf, n);
}

/* --- the co-op guest's mirror --- */

static int fieldNow(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq();
}

static const char* sEndWhy; /* the host's run over: why, its end here waiting for the field (mirrorFrame) */

static void mirrorEnd(const char* why) {
    sEndWhy = NULL;
    if (!sMirror.on) {
        return;
    }
    sMirror.on = 0;
    rogueDraftMirror(NULL, 0, 0, 0, 0);
    /* the progress this game kept of the host's back, unless a file was loaded meanwhile (the co-op end's "Back
       to your own adventure"): then that file's is this game's own. Told by a file's load itself, never by
       comparing pouches: a shared battle's end puts this player's own pouch back too, and when it came just
       before the run's end the pouch differed from the run's last one, read as a file loaded
       (mp_online_rogue_coop_drop2). Whichever comes first, the one outcome */
    if (sMirror.savedOk && portPracticeFileLoads() == sMirror.loads) {
        *pouchGetPtr() = sMirror.saved;
        portStatusWinSnap(); /* (the file's pouch shown as it is, never counted down from the mode's and blinked) */
        printf("[roguenet] the host's run is over here (%s): this game's pouch back, level %d\n", why,
               pouchGetPtr()->level);
    } else {
        printf("[roguenet] the host's run is over here (%s): a file of its own is loaded, kept\n", why);
    }
    sMirror.savedOk = 0;
    sMirror.havePouch = 0;
    fflush(stdout);
}

static int roguePickOk(int kind, int id) {
    switch (kind) {
    case PICK_ITEM:
    case PICK_BADGE:
        return id > 0 && id < PORT_ITEM_TABLE_SIZE;
    case PICK_PARTNER:
        return id >= 1 && id <= 7;
    case PICK_UPGRADE:
        return (id & 0xF) >= UPGRADE_HP && (id & 0xF) <= UPGRADE_RANK;
    default:
        return 0;
    }
}

static int roguePouchOk(const PouchData* p) {
    int i;
    if (p->level < 1 || p->level > 99) {
        return 0;
    }
    for (i = 0; i < MAX_HELD_ITEMS; i++) {
        if (p->heldItems[i] < 0 || p->heldItems[i] >= PORT_ITEM_TABLE_SIZE) {
            return 0;
        }
    }
    for (i = 0; i < MAX_KEY_ITEMS; i++) {
        if (p->keyItems[i] < 0 || p->keyItems[i] >= PORT_ITEM_TABLE_SIZE) {
            return 0;
        }
    }
    for (i = 0; i < MAX_STORED_ITEMS; i++) {
        if (p->storedItems[i] < 0 || p->storedItems[i] >= PORT_ITEM_TABLE_SIZE) {
            return 0;
        }
    }
    for (i = 0; i < MAX_BADGES; i++) {
        if (p->badges[i] < 0 || p->badges[i] >= PORT_ITEM_TABLE_SIZE ||
            p->equippedBadges[i] < 0 || p->equippedBadges[i] >= PORT_ITEM_TABLE_SIZE) {
            return 0;
        }
    }
    return 1;
}

static void mirrorHeard(const StateMsg* m, const uint8_t* pouch) {
    if (!m->active) {
        if (sMirror.on && sEndWhy == NULL) {
            const int r = m->result > 0 ? m->result - 1 : ROGUE_LEFT;
            portCoopNotice(r == ROGUE_WON ? "The run is won!" : r == ROGUE_LOST ? "The run is lost." : "The host left the run.");
            sMirror.s = *m;
            /* (ended in the field once no shared battle runs, mirrorFrame: a battle's end puts this player's own
               pouch back, the run's, and after the run's end that came over the pouch given back here) */
            sEndWhy = r == ROGUE_WON ? "won" : r == ROGUE_LOST ? "lost" : "left";
        }
        return;
    }
    if (sEndWhy != NULL && m->runId != sMirror.s.runId) {
        sEndWhy = NULL;
    }
    if (!sMirror.on) {
        sMirror.on = 1;
        sMirror.saved = *pouchGetPtr();
        sMirror.savedOk = 1;
        sMirror.loads = portPracticeFileLoads();
        sMirror.havePouch = 0;
        sMirror.drift = 0;
        portCoopNotice("The host started a roguelike run: everyone comes along.");
        printf("[roguenet] following the host's run: seed %u, floor %d of %d, difficulty %d\n", m->seed, m->floor,
               m->floors, m->difficulty);
    } else if (m->runId != sMirror.s.runId) {
        printf("[roguenet] the host's run is another now (seed %u): followed from floor %d\n", m->seed, m->floor);
    } else if (m->floor != sMirror.s.floor) {
        printf("[roguenet] the host's run: floor %d of %d\n", m->floor, m->floors);
    }
    fflush(stdout);
    sMirror.s = *m;
    sMirror.heardAt = nowMs();
    if (pouch != NULL) {
        PouchData tmp;
        memcpy(&tmp, pouch, sizeof(PouchData));
        tmp.yoshiName[sizeof(tmp.yoshiName) - 1] = '\0';
        if (roguePouchOk(&tmp)) {
            sMirror.pouch = tmp;
            sMirror.pouchFresh = 1;
        }
    }
    {
        const int seat = m->pad[1] >= 1 && m->pad[1] <= 4 ? m->pad[1] : 1;
        rogueDraftMirrorPicker(seat, portStateSyncSeatPlayer(seat) == portStateSyncMe());
    }
    rogueDraftMirror(NULL, 0, m->floor, m->cursor, 0);
    if (m->drafting) {
        RoguePick c[ROGUE_DRAFT_MAX];
        int i, ok = 1;
        for (i = 0; i < m->count; i++) {
            c[i].kind = m->choices[i][0];
            c[i].id = m->choices[i][1];
            if (!roguePickOk(c[i].kind, c[i].id)) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            rogueDraftMirror(c, m->count, m->floor, m->cursor, 1);
        }
    }
}

static void mirrorFrame(void) {
    const SequenceType seq = seqGetSeq();
    int k;
    if (!sMirror.on) {
        return;
    }
    if (seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_GAME_OVER) {
        mirrorEnd(seq == SEQ_GAME_OVER ? "a game over" : "the title");
        return;
    }
    if (!portStateSyncOn() || portStateSyncPhase() == PORT_SYNC_OFF || (!linked() && nowMs() - sMirror.heardAt > 130000)) {
        mirrorEnd("no host"); /* (the host's 2 minutes to come back gone: the room's own end follows) */
        return;
    }
    if (sEndWhy != NULL) {
        /* the host's run over: its end once this game is in the field with no shared battle, so a battle's own
           pouch put back always comes first and the file's pouch is the last word, whichever order the run's
           end and the battle's came in */
        if (fieldNow() && !portStateSyncSharedBattle()) {
            mirrorEnd(sEndWhy);
        }
        return;
    }
    if (sMirror.pouchFresh && fieldNow()) {
        /* the run's pouch as the host's game has it (only in the field: a shared battle has its own) */
        PouchData* p = pouchGetPtr();
        if (sMirror.havePouch && memcmp(p, &sMirror.applied, sizeof(PouchData)) != 0 && sMirror.drift < 3) {
            sMirror.drift++;
            printf("[roguenet] desync: this game's run pouch drifted from the host's (level %d, HP %d here; %d, %d "
                   "the host's): healed\n",
                   p->level, p->currentHP, sMirror.pouch.level, sMirror.pouch.currentHP);
            fflush(stdout);
        }
        *p = sMirror.pouch;
        sMirror.applied = sMirror.pouch;
        sMirror.havePouch = 1;
        sMirror.pouchFresh = 0;
    }
    if (sMirror.s.pad[0] && !sMirror.s.drafting && fieldNow()) {
        /* (the host's tour map up: its way is the host's) */
        portUiPostNotice("rogue-route-host", PORT_UI_AT_TOP, PORT_UI_ENGLISH, "The host chooses the way.");
    }
    if (sMirror.s.drafting && fieldNow()) {
        const int seat = sMirror.s.pad[1] >= 1 && sMirror.s.pad[1] <= 4 ? sMirror.s.pad[1] : 1;
        k = rogueDraftMirrorFrame();
        if (k >= 0 && portStateSyncSeatPlayer(seat) == portStateSyncMe()) {
            uint8_t m[2];
            m[0] = sMirror.s.floor;
            m[1] = (uint8_t)k;
            tell(1, K_PICK, m, sizeof(m));
            printf("[roguenet] the picking player (seat %d) picks %d on floor %d: sent to the host\n", seat, k,
                   sMirror.s.floor);
            fflush(stdout);
        }
    }
}

/* --- the words heard (statesync_modes_pc.inc) --- */

void portRogueNetRel(int origin, int kind, const uint8_t* p, size_t n) {
    if (origin < 1 || origin > SS_PLAYERS || !portLabOn("rogue")) { /* (a Lab off: as a game before it) */
        return;
    }
    switch (kind) {
    case K_HELLO:
        if (!(sHello & (1u << origin))) {
            printf("[roguenet] player %d has the roguelike online\n", origin);
            fflush(stdout);
        }
        sHello |= 1u << origin;
        break;
    case K_START:
        if (origin != 1 || isHost() || n < sizeof(StartMsg)) {
            return;
        }
        memcpy(&sStart.m, p, sizeof(StartMsg));
        if ((sStart.m.net != ROGUE_NET_VERSUS && sStart.m.net != ROGUE_NET_RACE) ||
            sStart.m.difficulty >= ROGUE_DIFFICULTIES || sStart.m.floors < 1 || sStart.m.floors > ROGUE_MAX_FLOORS ||
            sStart.m.seed == 0) {
            return;
        }
        sStart.pending = 1;
        sStart.at = nowMs();
        sApart = 1;
        sApartAt = nowMs();
        memset(sRivals + 1, 0, sizeof(Rival) * SS_PLAYERS);
        printf("[roguenet] the host started a %s: seed %u, %d floors, difficulty %d\n",
               sStart.m.net == ROGUE_NET_RACE ? "race" : "versus run", sStart.m.seed, sStart.m.floors,
               sStart.m.difficulty);
        fflush(stdout);
        break;
    case K_STATE: {
        StateMsg m;
        if (n < STATE_BYTES || origin == portStateSyncMe()) {
            return;
        }
        memcpy(&m, p, STATE_BYTES);
        if (m.floor > ROGUE_MAX_FLOORS || m.floors > ROGUE_MAX_FLOORS || m.cursor >= ROGUE_DRAFT_MAX || (m.drafting && (m.count < 2 || m.count > ROGUE_DRAFT_MAX))) {
            return;
        }
        if (m.net == ROGUE_NET_COOP) {
            /* (the host's run, for a co-op guest's mirror; a guest's word of one is no one's) */
            if (origin == 1 && isGuest() && !portStateSyncWatcher()) {
                mirrorHeard(&m, m.hasPouch && n >= (size_t)(STATE_BYTES + POUCH_BYTES) ? p + STATE_BYTES : NULL);
            }
            return;
        }
        if (m.net == ROGUE_NET_VERSUS || m.net == ROGUE_NET_RACE) {
            Rival* r = &sRivals[origin];
            if (sRunId == 0 || m.runId != sRunId) {
                return;
            }
            if (!r->known || r->s.floor != m.floor || r->s.result != m.result) {
                printf("[roguenet] player %d's run: floor %d of %d, %s\n", origin, m.floor, m.floors,
                       m.result == 0 ? "under way" : m.result - 1 == ROGUE_WON ? "won" : m.result - 1 == ROGUE_LOST ? "lost" : "left");
                fflush(stdout);
            }
            r->known = 1;
            r->s = m;
            r->at = nowMs();
            sApartAt = nowMs();
            if (m.net == ROGUE_NET_RACE && m.result - 1 == ROGUE_WON && portRogueActive() && sNet == ROGUE_NET_RACE) {
                printf("[roguenet] player %d won the race: this run ends\n", origin);
                fflush(stdout);
                portCoopNotice("Another player won the race: the run is over.");
                portRogueStop();
            }
        }
        break;
    }
    case K_PICK:
        if (!isHost() || n < 2 || p[1] > ROGUE_DRAFT_MAX || sNet != ROGUE_NET_COOP ||
            origin != portStateSyncSeatPlayer(rogueDraftPicker() + 1)) {
            return;
        }
        sRemoteFloor = p[0];
        sRemotePick = p[1];
        break;
    default:
        break;
    }
}

/* --- starts --- */

static unsigned newRunId(void) {
    return (unsigned)SDL_GetTicksNS() ^ 0x5EED0000u;
}

/* every player in the room has said hello (a game without the roguelike can't follow a run) */
static int everyoneCan(void) {
    int p;
    for (p = 1; p <= SS_PLAYERS; p++) {
        if (p != portStateSyncMe() && portStateSyncPlayerHere(p) && !(sHello & (1u << p))) {
            return 0;
        }
    }
    return 1;
}

static int boardRogue(void) {
    const int st = portBoardRunState();
    return portBoardRunBoard() == PORT_BOARD_ROGUE && (st == PORT_BOARD_RUN_ARMED || st == PORT_BOARD_RUN_RUNNING);
}

const char* rogueNetRefusal(void) {
    if (portReplayActive() && !boardRogue()) {
        return "Not during online play or a replay.";
    }
    if (!linked()) {
        return NULL;
    }
    if (portStateSyncWatcher()) {
        return "Not during online play or a replay.";
    }
    if (sAsk.asked) {
        return NULL; /* (a start of the host's: its versus run or race) */
    }
    if (isGuest()) {
        return "The host starts the run: everyone comes along.";
    }
    if (!portStateSyncCoopOn() || portRogueNetApart()) {
        return "Not during a party game.";
    }
    if (!everyoneCan()) {
        return "Every player needs a game with the roguelike online.";
    }
    return NULL;
}

int rogueNetTakeStart(unsigned* seed, int* difficulty, int* floors) {
    sDaily = 0;
    if (sDailyAsked) {
        sDailyAsked = 0;
        sDaily = 1;
        *seed = portRogueDailySeed(portDateDay());
        *difficulty = ROGUE_DAILY_DIFFICULTY;
        *floors = portRogueFloorsOf(ROGUE_DAILY_FLOORS);
        printf("[roguenet] the daily run: seed %u\n", *seed);
        fflush(stdout);
    }
    if (sAsk.asked) {
        sAsk.asked = 0;
        *seed = sAsk.seed;
        *difficulty = sAsk.difficulty;
        *floors = sAsk.floors;
    }
    /* playing together, the host's run is everyone's: a co-op run */
    if (sNet == 0 && linked() && isHost() && portStateSyncCoopOn()) {
        sNet = ROGUE_NET_COOP;
        sRunId = newRunId();
    }
    return 1;
}

int portRogueStartDaily(const char** why) {
    sDailyAsked = 1;
    if (!portRogueStart(why)) {
        sDailyAsked = 0;
        return 0;
    }
    return 1;
}

static unsigned settingSeed(void) {
    const int* s = portSettingsFind("rogue_seed");
    if (s != NULL && *s != 0) {
        return (unsigned)*s;
    }
    return 1u + portDateSeedOf((unsigned)SDL_GetTicksNS()) % 99999u;
}

static int settingInt(const char* key, int fallback) {
    const int* v = portSettingsFind(key);
    return v != NULL ? *v : fallback;
}

/* the host: a versus run or race on the same seed for everyone (co-op: the plain Start, playing together) */
int portRogueNetStart(int kind, const char** why) {
    StartMsg m;
    if (!portLabOn("rogue")) {
        *why = "Roguelike mode is in Labs: switch it on there first.";
        return 0;
    }
    if (kind != ROGUE_NET_VERSUS && kind != ROGUE_NET_RACE) {
        *why = "That isn't one of the roguelike's online runs.";
        return 0;
    }
    if (!linked() || portStateSyncPlayersNow() < 2) {
        *why = "Not connected to the other player.";
        return 0;
    }
    if (!isHost()) {
        *why = "The host starts the run: everyone comes along.";
        return 0;
    }
    if (!everyoneCan()) {
        *why = "Every player needs a game with the roguelike online.";
        return 0;
    }
    memset(&m, 0, sizeof(m));
    m.net = (uint8_t)kind;
    m.seed = settingSeed();
    m.difficulty = (uint8_t)settingInt("rogue_difficulty", ROGUE_NORMAL);
    m.floors = (uint8_t)portRogueFloorsOf(settingInt("rogue_floors", 1));
    m.runId = newRunId();
    {
        /* tests: $TTYD_ROGUE_NET's seed, floors and difficulty */
        const char* t = getenv("TTYD_ROGUE_NET");
        const char* c = t != NULL ? strchr(t, ',') : NULL;
        if (c != NULL) {
            unsigned seed = 0;
            int floors = 0, difficulty = -1;
            sscanf(c + 1, "%u,%d,%d", &seed, &floors, &difficulty);
            m.seed = seed != 0 ? seed : m.seed;
            m.floors = (uint8_t)(floors >= 1 && floors <= ROGUE_MAX_FLOORS ? floors : m.floors);
            m.difficulty = (uint8_t)(difficulty >= 0 && difficulty < ROGUE_DIFFICULTIES ? difficulty : m.difficulty);
        }
    }
    sAsk.asked = 1;
    sAsk.seed = m.seed;
    sAsk.difficulty = m.difficulty;
    sAsk.floors = m.floors;
    if (!portRogueStart(why)) {
        sAsk.asked = 0;
        return 0;
    }
    sNet = kind;
    sRunId = m.runId;
    sApart = 1;
    sApartAt = nowMs();
    memset(sRivals, 0, sizeof(sRivals));
    tell(SS_ALL, K_START, &m, sizeof(m));
    printf("[roguenet] %s started here: seed %u, %d floors, difficulty %d: sent to every player\n",
           kind == ROGUE_NET_RACE ? "a race" : "a versus run", m.seed, m.floors, m.difficulty);
    fflush(stdout);
    return 1;
}

/* a guest: the host's versus start taken once this game is free (30 s at most) */
static void startFrame(void) {
    const char* why = NULL;
    if (!sStart.pending) {
        return;
    }
    if (nowMs() - sStart.at > 30000) {
        sStart.pending = 0;
        printf("[roguenet] the host's start came 30 s ago and this game wasn't free since: not joined\n");
        fflush(stdout);
        return;
    }
    if (!fieldNow() || !marioChkKey() || portRogueActive()) {
        return;
    }
    sStart.pending = 0;
    sAsk.asked = 1;
    sAsk.seed = sStart.m.seed;
    sAsk.difficulty = sStart.m.difficulty;
    sAsk.floors = sStart.m.floors;
    if (portRogueStart(&why)) {
        sNet = sStart.m.net;
        sRunId = sStart.m.runId;
        portCoopNotice(sNet == ROGUE_NET_RACE ? "The host started a roguelike race: the first to win ends it."
                                              : "The host started a roguelike versus run: the same floors, each your own.");
    } else {
        sAsk.asked = 0;
        portCoopNotice(why);
        printf("[roguenet] the host's start refused here: %s\n", why);
        fflush(stdout);
    }
}

/* --- each frame --- */

/* tests: $TTYD_ROGUE_NET=<coop|versus|race>,<seed>,<floors>,<difficulty> on the host: that run once every player
   in the room is linked and has said hello and this game has been free 700 frames (tried again each second) */
static void testFrame(void) {
    static int sRead, sFree, sDone, sTries;
    static const char* sTest;
    const char* why = NULL;
    int ok;
    if (!sRead) {
        const char* code = getenv("TTYD_ROGUE_CODE");
        sRead = 1;
        sTest = getenv("TTYD_ROGUE_NET");
        if (sTest != NULL && *sTest == '\0') {
            sTest = NULL;
        }
        if (code != NULL && *code != '\0') {
            /* tests: a code read as the page's Use this code reads it, and the code of what it read written back */
            unsigned seed = 0;
            int difficulty = 0, floors = 0;
            char again[16] = "";
            const int ok = portRogueCodeRead(code, &seed, &difficulty, &floors);
            if (ok) {
                portRogueCode(seed, difficulty, floors, again, sizeof(again));
            }
            printf("[roguenet] test: code %s %s: seed %u, difficulty %d, floors choice %d (%s)\n", code,
                   ok ? "read" : "refused", seed, difficulty, floors, again);
            fflush(stdout);
        }
    }
    if (sTest != NULL && !sDone && !strncmp(sTest, "daily", 5)) {
        /* $TTYD_ROGUE_NET=daily: today's run, once this game has been free 700 frames (no one else needed) */
        sFree = fieldNow() && marioChkKey() ? sFree + 1 : 0;
        if (sFree >= 700) {
            sDone = 1;
            ok = portRogueStartDaily(&why);
            printf("[roguenet] test: today's run %s%s\n", ok ? "asked" : "refused: ", ok ? "" : why);
            fflush(stdout);
        }
        return;
    }
    if (sTest == NULL || sDone || !isHost()) {
        return;
    }
    sFree = fieldNow() && marioChkKey() && linked() && portStateSyncPlayersNow() >= 2 ? sFree + 1 : 0;
    if (sFree < 700 || sFree % 60 != 0) {
        return;
    }
    if (!strncmp(sTest, "coop", 4)) {
        const char* c = strchr(sTest, ',');
        unsigned seed = 1;
        int floors = 5, difficulty = ROGUE_NORMAL;
        if (c != NULL) {
            sscanf(c + 1, "%u,%d,%d", &seed, &floors, &difficulty);
        }
        sAsk.asked = 1; /* (no versus start: the coop's own parameters, then a plain Start playing together) */
        sAsk.seed = seed != 0 ? seed : 1;
        sAsk.floors = floors >= 1 && floors <= ROGUE_MAX_FLOORS ? floors : 5;
        sAsk.difficulty = difficulty >= 0 && difficulty < ROGUE_DIFFICULTIES ? difficulty : ROGUE_NORMAL;
        if (!everyoneCan()) {
            why = "Every player needs a game with the roguelike online.";
            ok = 0;
        } else {
            ok = portRogueStart(&why);
        }
        if (!ok) {
            sAsk.asked = 0;
        }
    } else {
        ok = portRogueNetStart(!strncmp(sTest, "race", 4) ? ROGUE_NET_RACE : ROGUE_NET_VERSUS, &why);
    }
    if (ok) {
        sDone = 1;
        printf("[roguenet] test: %.*s run asked\n", (int)strcspn(sTest, ","), sTest);
    } else if (++sTries % 10 == 1) {
        printf("[roguenet] test: start refused (%s): tried again\n", why != NULL ? why : "?");
    }
    fflush(stdout);
}

static void ownFrame(void) {
    static int sWasActive, sLastFloor, sLastDraft, sLastCursor, sLastRoute, sSeenResults = -1;
    static unsigned sLastSent;
    const unsigned frame = (unsigned)SDL_GetTicks() / 16u;
    const int active = portRogueActive();
    int result = 0, rfloor = 0, cursor = 0, floor = 0, drafting;
    unsigned long long ms = 0;
    RoguePick c[ROGUE_DRAFT_MAX];
    const int count = portRogueResult(&result, &rfloor, &ms);
    if (sSeenResults < 0) {
        sSeenResults = count;
    }
    if (count != sSeenResults) {
        /* a run of this game's ended: its end told (an online one), the daily flag down */
        sSeenResults = count;
        if (sNet != 0 && linked()) {
            sRivals[0].s.floor = (uint8_t)rfloor; /* (fillState's floor and time once the run is over) */
            sRivals[0].s.ms = (uint32_t)ms;
            sendState(result + 1, 0);
            printf("[roguenet] this game's %s run is over (%s on floor %d): told the others\n",
                   sNet == ROGUE_NET_COOP ? "co-op" : sNet == ROGUE_NET_RACE ? "race" : "versus",
                   result == ROGUE_WON ? "won" : result == ROGUE_LOST ? "lost" : "left", rfloor);
            fflush(stdout);
        }
        if (sNet == ROGUE_NET_COOP) {
            sNet = 0;
        }
        sDaily = 0;
    }
    if (!active) {
        if (sNet == ROGUE_NET_VERSUS || sNet == ROGUE_NET_RACE) {
            sNet = 0; /* (still apart until every other run is over: below) */
        }
        sWasActive = 0;
        return;
    }
    if (sNet == 0 || !linked()) {
        sWasActive = active;
        return;
    }
    if (sNet == ROGUE_NET_COOP && sRemotePick >= 0) {
        if (rogueDraftShown(c, &cursor, &floor) && floor == sRemoteFloor) {
            printf("[roguenet] the picking player (player %d) picked %d on floor %d\n",
                   portStateSyncSeatPlayer(rogueDraftPicker() + 1),
                   sRemotePick, floor);
            fflush(stdout);
            rogueDraftTakeRemote(sRemotePick);
        }
        sRemotePick = -1;
    }
    drafting = rogueDraftShown(c, &cursor, &floor);
    if (!sWasActive || portRogueFloor() != sLastFloor || drafting != sLastDraft || (drafting && cursor != sLastCursor) ||
        portRogueRouteUp() != sLastRoute || frame - sLastSent > 120) {
        /* (the pouch with each floor and pick and every two seconds: a guest that came back has it at once) */
        const int pouch = !sWasActive || portRogueFloor() != sLastFloor || drafting != sLastDraft || frame - sLastSent > 120;
        sendState(0, pouch);
        sLastSent = frame;
        sLastFloor = portRogueFloor();
        sLastDraft = drafting;
        sLastCursor = cursor;
        sLastRoute = portRogueRouteUp();
    }
    sWasActive = active;
}

/* a versus run or race is over for the room once every player's own run is (or a minute without a word) */
static void apartFrame(void) {
    int p, open = portRogueActive() || sStart.pending;
    if (!sApart) {
        return;
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        const Rival* r = &sRivals[p];
        if (p != portStateSyncMe() && r->known && r->s.result == 0 && portStateSyncPlayerInRoom(p) &&
            nowMs() - r->at < 60000) {
            open = 1;
        }
    }
    if (nowMs() - sApartAt < 5000) {
        open = 1; /* (the others' first word on its way) */
    }
    if (!open || !linked()) {
        sApart = 0;
        printf("[roguenet] the %s is over for everyone: playing together again\n", "versus run");
        fflush(stdout);
    }
}

static void frameHook(void) {
    const unsigned now = (unsigned)SDL_GetTicks();
    if (!portLabOn("rogue")) {
        return; /* (a Lab off: no hello, so a host's roguelike online refuses as with a game before it) */
    }
    if (linked()) {
        if (now - sHelloAt > 5000 || sHelloAt == 0) {
            sHelloAt = now == 0 ? 1 : now;
            tell(SS_ALL, K_HELLO, NULL, 0);
        }
    } else {
        sHello = 0;
    }
    testFrame();
    startFrame();
    ownFrame();
    apartFrame();
    mirrorFrame();
}

int rogueNetLending(void) {
    return sMirror.on ? PORT_LEND_POUCH | PORT_LEND_MAP : 0;
}

int rogueNetPlain(void) {
    /* (asked as the run starts, after rogueNetTakeStart: today's run, a versus run or race, a board's run) */
    return sDaily || sNet == ROGUE_NET_VERSUS || sNet == ROGUE_NET_RACE || boardRogue();
}

/* out: 1 when this game is an online co-op guest (the host's game runs the floor; its battle comes as a shared
   battle's invitation, which names the host's stand-in: this game's own is put here, hidden) */
USER_FUNC(evt_rogue_net_guest) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portStateSyncCoopGuest() ? 1 : 0);
    return EVT_RETURN_DONE;
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void rogueNetInit(void) {
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
