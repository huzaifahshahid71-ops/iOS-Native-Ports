/* "Sync what matters" (port/include/port/statesync.h): the party modes when each player has
 * their own game: the quiz party, the Tattle-card duel against a player, the dungeon master, the
 * raid boss. Their messages are SS_R_MODES and up.
 * Included at the end of statesync_pc.c (a file of its own would change the source list, and
 * re-configuring an Aurora build re-checks port/patches/aurora against a shared Aurora checkout).
 *
 * The party games (the quiz, the card duel) are shows on one screen played from up to four
 * controllers. With each player in their own game, the host's game plays the show: each guest's
 * game shows the host's state as it comes (the question, the picks, the scores) and sends what its
 * player presses, which the host's game takes as that player's controller (player 2, 3 or 4). */
#include "port/statesync.h"
#include "port/letters.h"
#include "port/online.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum {
    M_PARTY_STATE = SS_R_MODES, /* the host: u8 game, u32 length, the game's state */
    M_PARTY_PRESS,              /* a guest: u8 game, u16 buttons pressed this frame */
    M_RAID_START,               /* the host: s32 week, s32 players */
    M_TOGETHER,                 /* the host: u32 kind (PORT_TOGETHER_*), u32 the tower's seed */
    M_PARTY_LEAVE,              /* a guest: u8 game: its player left the host's party game */
    M_ROGUE,                    /* the roguelike online: u8 origin player, u8 to (0 all), u8 kind, its payload
                                   (portStateSyncRogueSend; a guest's goes to the host, which passes it on) */
    M_HANDOFF,                  /* 0.6.0, the host hand-off: u8 kind, its bytes (statesync_handoff_pc.inc); a game
                                   without it logs it as not known and is never offered the room */
    /* 0.6.0 (an older game logs these as not known: the protocol stays the same) */
    M_LUA,  /* a Lua party mode's words (port/mods/lua_host.cpp): the host's to a guest or all, a guest's to the host */
    M_MAIL, /* letters from friends (port/letters.h): u8 origin player, its letters address (8 characters); a
               guest's to the host, which passes it on */
    M_LOOK, /* a player's Wardrobe colours (port/cosmetics.h, docs/ONLINE_COLOURS.md): u8 origin player, u8
               version (LOOK_VERSION), u8 count, count x (u8 slot, u8 r, u8 g, u8 b); a slot not listed is the
               game's own colour; bytes after the entries are a later build's and skipped */
};
_Static_assert(M_HANDOFF == SS_R_MODES + 6 && M_LUA == SS_R_MODES + 7 && M_MAIL == SS_R_MODES + 8 &&
                   M_LOOK == SS_R_MODES + 9,
               "the modes' message numbers never move (an older game reads them by number)");
_Static_assert(M_LOOK < SS_R_MODES_END, "the modes' messages stay in their range");
static void handoffRel(int from, const uint8_t* p, size_t n); /* statesync_handoff_pc.inc */

#define LUA_WORD_MAX 4096

#define ROGUE_WORD_MAX 2048

#define PARTY_STATE_MAX 8192

static struct {
    int game;
    uint32_t len;
    uint8_t data[PARTY_STATE_MAX];
    unsigned version;                       /* (each new state +1) */
    unsigned short pressed[SS_PLAYERS + 1]; /* the host: each player's buttons, not yet taken */
    unsigned left[3];                       /* the host: by game (PORT_PARTY_*), the players who left, not yet taken */
} sParty;

int portStateSyncPartyRole(void) {
    if (!portStateSyncLinked()) {
        return 0;
    }
    return ssNetIsHost() ? 1 : 2;
}

void portStateSyncPartyState(int game, const void* state, size_t n) {
    static uint8_t buf[5 + PARTY_STATE_MAX];
    uint32_t len = (uint32_t)n;
    if (portStateSyncPartyRole() != 1 || n > PARTY_STATE_MAX) {
        return;
    }
    buf[0] = (uint8_t)game;
    memcpy(buf + 1, &len, 4);
    memcpy(buf + 5, state, n);
    ssNetSendRelTo(SS_ALL, M_PARTY_STATE, buf, 5 + n);
}

int portStateSyncPartyStateGet(int game, void* out, size_t cap, unsigned* version) {
    if (sParty.version == 0 || sParty.game != game || sParty.len > cap) {
        return -1;
    }
    memcpy(out, sParty.data, sParty.len);
    if (version != NULL) {
        *version = sParty.version;
    }
    return (int)sParty.len;
}

void portStateSyncPartyPress(int game, unsigned short buttons) {
    uint8_t m[3];
    if (portStateSyncPartyRole() != 2 || buttons == 0) {
        return;
    }
    m[0] = (uint8_t)game;
    memcpy(m + 1, &buttons, 2);
    ssNetSendRelTo(1, M_PARTY_PRESS, m, sizeof(m));
    {
        static int sSaid;
        if (sSaid < 3) {
            sSaid++;
            ssLog("party: this player's press %04x to the host (game %d)", buttons, game);
        }
    }
}

unsigned short portStateSyncPartyPressed(int player) {
    unsigned short b;
    if (player < 1 || player > SS_PLAYERS) {
        return 0;
    }
    b = sParty.pressed[player];
    sParty.pressed[player] = 0;
    return b;
}

void portStateSyncPartyLeave(int game) {
    uint8_t m = (uint8_t)game;
    if (portStateSyncPartyRole() != 2) {
        return;
    }
    ssNetSendRelTo(1, M_PARTY_LEAVE, &m, 1);
    ssLog("party: this player left the host's party game %d", game);
}

unsigned portStateSyncPartyLeft(int game) {
    unsigned b;
    if (game < 1 || game > 2) {
        return 0;
    }
    b = sParty.left[game];
    sParty.left[game] = 0;
    return b;
}

/* ---- the raid boss: the host's start is everyone's ---- */

static struct {
    int pending;
    int32_t week, players;
    unsigned long long at; /* when it came: a game still loading or in a battle takes it once free, for 20 s */
} sRaid;

int portStateSyncPlayersNow(void) {
    int p, n = 1;
    if (!portStateSyncLinked()) {
        return 1;
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        n += present(p) && !G.pl[p].info.watch; /* (a watcher isn't a player) */
    }
    return n;
}

int portStateSyncPlayersLinked(void) {
    int p, n = 1;
    if (!portStateSyncLinked()) {
        return 1;
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        /* (present's link, without its heard-from-lately: a game loading a room sends nothing for a while) */
        if (p != ssNetMe() && G.pl[p].info.valid && !G.pl[p].info.watch &&
            (ssNetIsHost() || p == 1 ? ssNetLinked(p) : ssNetLinked(1))) {
            n++;
        }
    }
    return n;
}

int portStateSyncPlayerInRoom(int player) {
    if (!portStateSyncLinked() || player < 1 || player > SS_PLAYERS) {
        return 0;
    }
    /* (still linked, heard from lately or not: a game held still by a party game may say little for a while) */
    return player == ssNetMe() ||
           (G.pl[player].info.valid && (ssNetIsHost() || player == 1 ? ssNetLinked(player) : ssNetLinked(1)));
}

int portStateSyncPlayerHere(int player) {
    if (!portStateSyncLinked() || player < 1 || player > SS_PLAYERS) {
        return 0;
    }
    return player == ssNetMe() || (present(player) && !G.pl[player].info.watch);
}

int portStateSyncOthersAway(void) {
    int p, n = 0;
    if (!portStateSyncLinked() || gp == NULL) {
        return 0;
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        /* (in the room but its keys still off, coming in: not free for an invitation yet) */
        n += present(p) && !G.pl[p].info.watch && (!hereIn(p) || G.pl[p].info.keysOff || G.pl[p].info.inBattle);
    }
    return n;
}

void portStateSyncRaidSend(int week, int players) {
    int32_t m[2];
    if (portStateSyncPartyRole() != 1) {
        return;
    }
    m[0] = week;
    m[1] = players;
    ssNetSendRelTo(SS_ALL, M_RAID_START, m, sizeof(m));
    ssLog("raid: started here (week %d, %d players): sent to every guest", week, players);
}

int portStateSyncRaidTake(int* week, int* players) {
    if (!sRaid.pending) {
        return 0;
    }
    sRaid.pending = 0;
    if (ssNetMs() - sRaid.at > 20000) {
        ssLog("raid: the host's start came 20 s ago and this game wasn't free since: not joined");
        return 0;
    }
    *week = sRaid.week;
    *players = sRaid.players;
    return 1;
}

/* ---- the Pit of 100 Trials and the Paper Tower together ---- */

#ifdef TTYD_BACKEND_AURORA
#include "port/playmodes.h"
#include "port/postgame.h"
#include "port/rogue.h"
#define towerOn() portTowerActive()
#define towerFloor() portTowerFloor()
#else
#define towerOn() 0
#define towerFloor() 0
#define PORT_TOWER_FLOORS 0 /* (no tower here: no floor of it followed) */
#endif

static struct {
    int pending;
    uint32_t kind, seed;
    unsigned long long at;
    unsigned followAt; /* G.frame of the last follow asked */
} sTogether;

static void ssModesReset(void) {
    memset(&sParty, 0, sizeof(sParty));
    memset(&sRaid, 0, sizeof(sRaid));
    memset(&sTogether, 0, sizeof(sTogether));
}

/* ---- the roguelike online (rogue_net_aurora.c): its words, through the host ---- */

void portStateSyncRogueSend(int to, int kind, const void* p, size_t n) {
    static uint8_t buf[3 + ROGUE_WORD_MAX];
    const int me = ssNetMe();
    if (!portStateSyncLinked() || me < 1 || n > ROGUE_WORD_MAX || to < SS_ALL || to > SS_PLAYERS || to == me) {
        return;
    }
    buf[0] = (uint8_t)me;
    buf[1] = (uint8_t)to;
    buf[2] = (uint8_t)kind;
    if (n > 0) {
        memcpy(buf + 3, p, n);
    }
    /* (a guest reaches only the host, which passes on what isn't only its own) */
    ssNetSendRelTo(ssNetIsHost() ? to : 1, M_ROGUE, buf, 3 + n);
}

/* the host: a guest's word for another guest or for everyone passed on (never back to its sender) */
static void roguePass(int from, const uint8_t* p, size_t n) {
    int q;
    if (!ssNetIsHost() || from < 2) {
        return;
    }
    for (q = 2; q <= SS_PLAYERS; q++) {
        if (q != from && (p[1] == SS_ALL || p[1] == q) && ssNetLinked(q)) {
            ssNetSendRelTo(q, M_ROGUE, p, n);
        }
    }
}

static void rogueHeard(int from, const uint8_t* p, size_t n) {
    if (n < 3 || n > 3 + ROGUE_WORD_MAX || p[0] < 1 || p[0] > SS_PLAYERS || p[1] > SS_PLAYERS) {
        return;
    }
    if (from != 1 && p[0] != from) {
        return; /* (a guest speaks only for itself; the host passes on the others' words) */
    }
    roguePass(from, p, n);
    if (p[1] != SS_ALL && p[1] != ssNetMe()) {
        return;
    }
#ifdef TTYD_BACKEND_AURORA
    portRogueNetRel(p[0], p[2], p + 3, n - 3);
#endif
}

/* ---- Lua party modes (port/mods/lua_host.cpp): the host's game runs the mode; its words go out, the guests'
   reports come in. Never passed between guests ---- */

void portStateSyncLuaSend(int to, const void* p, size_t n) {
    if (!portStateSyncLinked() || n == 0 || n > LUA_WORD_MAX || to < SS_ALL || to > SS_PLAYERS || to == ssNetMe()) {
        return;
    }
    ssNetSendRelTo(ssNetIsHost() ? to : 1, M_LUA, p, n);
}

static void luaHeard(int from, const uint8_t* p, size_t n) {
    if (n == 0 || n > LUA_WORD_MAX || from < 1 || from > SS_PLAYERS || (!ssNetIsHost() && from != 1) ||
        (ssNetIsHost() && from == 1)) {
        return; /* (the host speaks to the guests, a guest to the host: nothing else is a mode's word) */
    }
#ifdef PORT_MODS
    portLuaPartyRel(from, p, n);
#endif
}

/* ---- letters from friends (port/letters.h): each game's letters address, to everyone in the room ---- */

static int mailAddressOk(const uint8_t* a) {
    int i;
    for (i = 0; i < PORT_ONLINE_CODE_LENGTH; i++) {
        if (a[i] == '\0' || strchr(PORT_ONLINE_CODE_CHARS, a[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

void portStateSyncMailSay(const char* address) {
    uint8_t m[1 + PORT_ONLINE_CODE_LENGTH];
    const int me = ssNetMe();
    if (!portStateSyncLinked() || me < 1 || address == NULL || strlen(address) != PORT_ONLINE_CODE_LENGTH ||
        G.watch) {
        return;
    }
    m[0] = (uint8_t)me;
    memcpy(m + 1, address, PORT_ONLINE_CODE_LENGTH);
    ssNetSendRelTo(ssNetIsHost() ? SS_ALL : 1, M_MAIL, m, sizeof(m));
}

static void mailHeard(int from, const uint8_t* p, size_t n) {
    char address[PORT_ONLINE_CODE_LENGTH + 1];
    int q;
    if (n != 1 + PORT_ONLINE_CODE_LENGTH || p[0] < 1 || p[0] > SS_PLAYERS || (from != 1 && p[0] != from) ||
        !mailAddressOk(p + 1)) {
        return; /* (a guest speaks only for itself; the host passes on the others') */
    }
    if (ssNetIsHost() && from >= 2) {
        for (q = 2; q <= SS_PLAYERS; q++) {
            if (q != from && ssNetLinked(q)) {
                ssNetSendRelTo(q, M_MAIL, p, n);
            }
        }
    }
    memcpy(address, p + 1, PORT_ONLINE_CODE_LENGTH);
    address[PORT_ONLINE_CODE_LENGTH] = '\0';
    portLettersHeard(p[0], address);
}

/* ---- Wardrobe colours (port/cosmetics.h "Other players' colours"): each game's look, to everyone in the room ----
 * Said when the players in the room change (a join, a new session in a number), when this player's look
 * changes, and every ten seconds; a watcher says none. Whatever comes is checked whole before any of it is taken:
 * a message that isn't one is refused, and the look that player had stays. */

#define LOOK_VERSION 1
#define LOOK_HEAD 3
#define LOOK_BYTES_MAX 512 /* a whole message: its entries (4 x PORT_COSMETIC_LOOK_MAX) and a later build's more */
#define LOOK_CHECK_FRAMES 20
#define LOOK_AGAIN_FRAMES 600 /* said again this often, changed or not: a game that lost it has it back */

static struct {
    uint8_t said[LOOK_HEAD + 4 * PORT_COSMETIC_LOOK_MAX];
    int saidN;       /* 0: nothing said this session */
    unsigned room;   /* the players in the room and their sessions, as last said to */
    unsigned saidAt; /* G.frame */
    unsigned firstAt; /* G.frame of the first one said this session */
    int badDone;
} sLook;

static void lookTake(int player, const uint8_t* entries, int n) {
#ifdef TTYD_BACKEND_AURORA
    portCosmeticsLookHeard(player, entries, n);
#else
    (void)player;
    (void)entries;
    (void)n;
#endif
}

/* this game's look as the message's entries (-1: a game with no picture, no Wardrobe) */
static int lookWrite(uint8_t* out, int cap) {
#ifdef TTYD_BACKEND_AURORA
    return portCosmeticsLookWrite(out, cap);
#else
    (void)out;
    (void)cap;
    return -1;
#endif
}

/* that player's look forgotten (another game took their number, the session over) */
static void lookForget(int player) {
    lookTake(player, NULL, -1);
}

/* a session with that player, new or again: this game's look is said again; a new one (another game in that
   number) is forgotten first */
static void lookSession(int player, int fresh) {
    if (fresh) {
        lookForget(player);
    }
    sLook.room = 0;
}

static void lookForgetAll(void) {
    int p;
    for (p = 1; p <= SS_PLAYERS; p++) {
        lookForget(p);
    }
    memset(&sLook, 0, sizeof(sLook));
}

/* why a message isn't a look (NULL: it is one) */
static const char* lookBad(int from, const uint8_t* p, size_t n) {
    if (n < LOOK_HEAD || n > LOOK_BYTES_MAX) {
        return "its length";
    }
    if (p[0] < 1 || p[0] > SS_PLAYERS || p[0] == ssNetMe() || (from != 1 && p[0] != from)) {
        return "whose it says it is"; /* (a guest speaks only for itself; the host passes on the others') */
    }
    if (p[1] != LOOK_VERSION) {
        return "its version";
    }
    if (p[2] > PORT_COSMETIC_LOOK_MAX || (size_t)LOOK_HEAD + 4u * p[2] > n) {
        return "its count";
    }
    return NULL;
}

static void lookHeard(int from, const uint8_t* p, size_t n) {
    const char* bad = lookBad(from, p, n);
    if (bad != NULL) {
        ssLog("look: player %d's message (%u bytes) refused: %s", from, (unsigned)n, bad);
        return;
    }
    /* (a guest's reaches the other guests as every message of the modes does: the host's ssOnRel passes it on) */
    ssLog("look: player %d's colours (%d)", p[0], p[2]);
    lookTake(p[0], p + LOOK_HEAD, 4 * p[2]);
}

/* tests: $TTYD_SYNC_LOOK_BAD=<frames>: that long after this game first said its look, it says four things that
   aren't one (too short, another version, a count past its bytes, another player's number on it), each of which
   the others must refuse, keeping the look they have */
static void lookBadSay(void) {
    static const uint8_t count[] = {0, LOOK_VERSION, 60, 0, 255, 0, 0};
    const char* v = getenv("TTYD_SYNC_LOOK_BAD");
    const int me = ssNetMe();
    const int to = ssNetIsHost() ? SS_ALL : 1;
    uint8_t m[LOOK_HEAD + 4];
    if (v == NULL || sLook.badDone || me < 1 || sLook.firstAt == 0 || G.frame - sLook.firstAt < (unsigned)atoi(v)) {
        return;
    }
    sLook.badDone = 1;
    m[0] = (uint8_t)me;
    m[1] = LOOK_VERSION;
    ssNetSendRelTo(to, M_LOOK, m, 2);
    m[1] = LOOK_VERSION + 8;
    m[2] = 1;
    m[3] = 0;
    m[4] = m[5] = m[6] = 0xFF;
    ssNetSendRelTo(to, M_LOOK, m, sizeof(m));
    memcpy(m, count, sizeof(m));
    m[0] = (uint8_t)me;
    ssNetSendRelTo(to, M_LOOK, m, sizeof(m));
    m[0] = (uint8_t)(me == 1 ? 2 : 1);
    m[1] = LOOK_VERSION;
    m[2] = 1;
    ssNetSendRelTo(to, M_LOOK, m, sizeof(m));
    ssLog("look: four messages that aren't a look sent (the test's)");
}

/* each linked frame: this game's look said when it should be */
static void lookFrame(void) {
    uint8_t m[LOOK_HEAD + 4 * PORT_COSMETIC_LOOK_MAX];
    unsigned room = 0;
    const int me = ssNetMe();
    int p, n = 0;
    for (p = 1; p <= SS_PLAYERS; p++) {
        /* (a player out of the room keeps their look here: a link down for a moment is no reason to lose it;
           another game in that number is a new session, lookSession) */
        if (p != me && ssPlayerIn(p)) {
            room = room * 31u + (unsigned)p * 1000003u + G.sessEpoch[p] + 1u;
        }
    }
    if (me < 1 || G.watch || room == 0) {
        sLook.room = 0;
        return;
    }
    lookBadSay();
    if (room == sLook.room && G.frame % LOOK_CHECK_FRAMES != 0) {
        return;
    }
    n = lookWrite(m + LOOK_HEAD, (int)sizeof(m) - LOOK_HEAD);
    if (n < 0) {
        return; /* (a game with no picture has no Wardrobe: nothing to say) */
    }
    m[0] = (uint8_t)me;
    m[1] = LOOK_VERSION;
    m[2] = (uint8_t)(n / 4);
    n += LOOK_HEAD;
    if (room == sLook.room && sLook.saidN == n && !memcmp(sLook.said, m, (size_t)n) &&
        G.frame - sLook.saidAt < LOOK_AGAIN_FRAMES) {
        return;
    }
    memcpy(sLook.said, m, (size_t)n);
    sLook.saidN = n;
    sLook.room = room;
    sLook.saidAt = G.frame;
    if (sLook.firstAt == 0) {
        sLook.firstAt = G.frame > 0 ? G.frame : 1;
    }
    ssNetSendRelTo(ssNetIsHost() ? SS_ALL : 1, M_LOOK, m, (size_t)n);
    ssLog("look: this player's colours said (%d)", m[2]);
}

/* the floor this player stands on: the Pit's 1000 + floor (1-100), the tower's 2000 + floor, a roguelike run's
   3000 + its floor (together) or 4000 + 100 player + floor (each their own: rogue_net_aurora.c), 0 */
static int myModeFloor(void) {
    if (gp == NULL) {
        return 0;
    }
#ifdef TTYD_BACKEND_AURORA
    {
        const int rogue = portRogueNetModeFloor(); /* (before the Pit's: the run's rooms are its "jon" files) */
        if (rogue != 0) {
            return rogue;
        }
    }
#endif
    if (!strncmp(gp->currentMapName, "jon", 3)) {
        return 1000 + G.pitFloor + 1;
    }
    if (towerOn()) {
        return 2000 + towerFloor();
    }
    return 0;
}

int portEvtPitFloorShared(struct EventEntry* event, int isFirstCall) {
    (void)event;
    (void)isFirstCall;
    if (portStateSyncLinked() && gp != NULL && swByteGet(GSW_JON_FLOOR) != G.pitFloor) {
        ssLog("pit: this room is floor %d (the shared floor says %d): down from here", G.pitFloor + 1,
              swByteGet(GSW_JON_FLOOR) + 1);
        swByteSet(GSW_JON_FLOOR, G.pitFloor);
    }
    return 2; /* EVT_RETURN_DONE */
}

static int startTogether(uint32_t kind, uint32_t seed, const char** why) {
#ifdef TTYD_BACKEND_AURORA
    if (kind == PORT_TOGETHER_PIT) {
        return portPitCoopStartOnline(why);
    }
    if (kind == PORT_TOGETHER_TOWER) {
        return portTowerStartSeed(seed, why);
    }
#else
    (void)seed;
#endif
    (void)kind;
    *why = "Not in this build.";
    return 0;
}

int portStateSyncTogether(int kind, const char** why) {
    uint32_t m[2];
    if (!portStateSyncLinked()) {
        *why = "Not connected to the other player.";
        return 0;
    }
    if (!ssNetIsHost()) {
        *why = "The host starts it: everyone's game goes there together.";
        return 0;
    }
    m[0] = (uint32_t)kind;
#ifdef TTYD_BACKEND_AURORA
    m[1] = kind == PORT_TOGETHER_TOWER ? portTowerSeedNow() : 0;
#else
    m[1] = 0;
#endif
    if (!startTogether(m[0], m[1], why)) {
        return 0;
    }
    ssNetSendRelTo(SS_ALL, M_TOGETHER, m, sizeof(m));
    ssLog("together: %s started here (seed %u): sent to every guest", kind == PORT_TOGETHER_PIT ? "the Pit" : "the tower",
          m[1]);
    return 1;
}

/* another player's floor, fit to follow (their word is another program's): the Pit's 1..100 in one of its
   rooms (a map of this game's world, "jon"), the tower's 1..PORT_TOWER_FLOORS */
static int peerFloorOk(const SsPeer* o) {
    const int kind = o->modeFloor / 1000, floor = o->modeFloor % 1000;
    if (kind == 1) {
        return floor >= 1 && floor <= 100 && !strncmp(o->map, "jon", 3) && ssMapNameOk(o->map, sizeof(o->map));
    }
    return kind == 2 && floor >= 1 && floor <= PORT_TOWER_FLOORS;
}

static void modesFrame(void) {
    const int mine = myModeFloor();
    int p, best = 0, who = 0;
    if (gp == NULL || !portStateSyncLinked()) {
        return;
    }
    lookFrame();
    /* (never under this game's open Start menu: a map change there wiped it with the field still hidden behind
       its backdrop, followHeld) */
    if (sTogether.pending && sTogether.at != 0 && ssNetMs() - sTogether.at > 20000) {
        sTogether.pending = 0;
        ssLog("together: the host's start timed out");
    }
    if (sTogether.pending && G.seq == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioChkKey() && !winCheck()) {
        const char* why = NULL;
        sTogether.pending = 0;
        if (startTogether(sTogether.kind, sTogether.seed, &why)) {
            portCoopNotice(sTogether.kind == PORT_TOGETHER_PIT ? "The host started the Pit of 100 Trials for everyone."
                                                              : "The host started the Paper Tower for everyone.");
        } else {
            portCoopNotice(why);
            ssLog("together: the host's start refused here: %s", why);
        }
    }
    /* another player gone on to a higher floor of the same: followed once this player is free */
    if (mine == 0 || G.watch || G.seq != SEQ_GAME || seqCheckSeq() || gp->inBattle || !marioChkKey() || winCheck() ||
        ssBattleHeld() || G.frame - sTogether.followAt < 60) {
        return;
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        const SsPeer* o = &G.pl[p].info;
        if (p != ssNetMe() && present(p) && !o->watch && o->seq == SEQ_GAME && o->modeFloor / 1000 == mine / 1000 &&
            o->modeFloor > best && peerFloorOk(o)) {
            best = o->modeFloor;
            who = p;
        }
    }
    if (best <= mine) {
        return;
    }
    sTogether.followAt = G.frame;
    if (mine / 1000 == 1) {
        static char sMap[sizeof(G.pl[0].info.map)]; /* (this game's copy: seqSetSeq keeps the pointer) */
        snprintf(sMap, sizeof(sMap), "%s", G.pl[who].info.map);
        swByteSet(GSW_JON_FLOOR, best % 1000 - 1); /* (1..100: peerFloorOk) */
        ssLog("pit: player %d is on floor %d: after them to %s", who, best % 1000, sMap);
        seqSetSeq(SEQ_MAP_CHANGE, sMap, "dokan_2");
    } else {
#ifdef TTYD_BACKEND_AURORA
        ssLog("tower: player %d is on floor %d: after them", who, best % 1000);
        portTowerJoinFloor(best % 1000);
#endif
    }
}

void ssModesRel(int from, int type, const uint8_t* p, size_t n) {
    switch (type) {
        case M_PARTY_STATE: {
            uint32_t len;
            if (from != 1 || ssNetIsHost() || n < 5) {
                return;
            }
            memcpy(&len, p + 1, 4);
            if (len > PARTY_STATE_MAX || len > n - 5) {
                return;
            }
            sParty.game = p[0];
            sParty.len = len;
            memcpy(sParty.data, p + 5, len);
            sParty.version++;
            break;
        }
        case M_TOGETHER:
            if (from != 1 || ssNetIsHost() || n < 8) {
                return;
            }
            memcpy(&sTogether.kind, p, 4);
            memcpy(&sTogether.seed, p + 4, 4);
            if (sTogether.kind != PORT_TOGETHER_PIT && sTogether.kind != PORT_TOGETHER_TOWER) {
                ssLog("together: the host's start of kind %u: not one this game knows", sTogether.kind);
                return;
            }
            sTogether.pending = 1;
            sTogether.at = ssNetMs();
            ssLog("together: the host started %u (seed %u): starting it here", sTogether.kind, sTogether.seed);
            break;
        case M_PARTY_PRESS: {
            unsigned short b;
            if (!ssNetIsHost() || from < 2 || from > SS_PLAYERS || n < 3 || p[0] < 1 || p[0] > 2) {
                return;
            }
            if (sParty.game != 0 && p[0] != sParty.game) {
                return;
            }
            memcpy(&b, p + 1, 2);
            sParty.pressed[from] |= b;
            {
                static int sSaid;
                if (sSaid < 3) {
                    sSaid++;
                    ssLog("party: player %d's press %04x (game %d)", from, b, p[0]);
                }
            }
            break;
        }
        case M_PARTY_LEAVE:
            if (!ssNetIsHost() || from < 2 || from > SS_PLAYERS || n < 1 || p[0] < 1 || p[0] > 2) {
                return;
            }
            sParty.left[p[0]] |= 1u << from;
            sParty.pressed[from] = 0; /* (its last presses aren't its answer any more) */
            ssLog("party: player %d left party game %d", from, p[0]);
            break;
        case M_RAID_START: {
            int32_t m[2];
            if (from != 1 || ssNetIsHost() || n < sizeof(m)) {
                return;
            }
            memcpy(m, p, sizeof(m));
            if (m[1] > SS_PLAYERS) {
                m[1] = SS_PLAYERS; /* (no more players than a room holds) */
            }
            sRaid.week = m[0];
            sRaid.players = m[1];
            sRaid.pending = 1;
            sRaid.at = ssNetMs();
            ssLog("raid: the host started one (week %d, %d players)", m[0], m[1]);
            break;
        }
        case M_ROGUE:
            rogueHeard(from, p, n);
            break;
        case M_LUA:
            luaHeard(from, p, n);
            break;
        case M_MAIL:
            mailHeard(from, p, n);
            break;
        case M_HANDOFF:
            handoffRel(from, p, n);
            break;
        case M_LOOK:
            lookHeard(from, p, n);
            break;
        default:
            ssLog("modes: player %d's message %d (%u bytes): not known here", from, type, (unsigned)n);
            break;
    }
}
