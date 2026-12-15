/* "Sync what matters" online play, the game's side (port/include/port/statesync.h;
 * the design and every merge rule: docs/STATE_SYNC.md).
 *
 * Layer 1, a shared world with each player free:
 * - every 3 frames each game sends where its player is (map, position, facing,
 *   pose and model, the partner's too, whether they're in a battle or an
 *   event); in the same room the other player is drawn as a ghost
 *   (statesync_ghost_pc.c), interpolated 100 ms behind their game's clock;
 * - the shared progress (story flags and words, the area's flags, the pouch's
 *   items and badges, coins, Star Pieces, Shine Sprites, Mario's level and
 *   the partners) is compared with a copy each frame (the "shadow"); what
 *   changed goes to the other game as a reliable message and is applied
 *   there (and to its shadow, so it isn't sent back);
 * - a new session (a join, mid-game: nothing starts again) first merges the
 *   whole progress both ways (union of flags, the higher of each word, the
 *   more of each item, ...), so the two end up with the same.
 * Layers 2-4 are in statesync_room_pc.c and statesync_battle_pc.c. */
#include "port/mem_guard.h" /* (portMemGuardQuit: the Aurora backend's) */
#include "port/qol.h"
#include "port/labs.h"
#include "port/save_words.h" /* (a file's own words: fileWord) */
#include "port/open_world.h" /* (a file's kind: fileKind) */
#include "port/battlex.h" /* (the port's own item ids: a peer's items checked) */
#include "port/badge_builder.h" /* (the combined badges: each game's own) */
#include "data/item_data.h"
#include "data/mapdata.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h" /* (the follow lines: the camera, statesync_follow_pc.inc) */
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "eff/eff_recovery.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party/party_yoshi.h"
#include "statuswindow.h"
#include "system.h"
#include "mario/mario_sbr.h"
#include "party.h"
#include "port/brothers.h"
#include "port/cosmetics.h"
#include "port/costume.h"
#include "port/player_menu.h"
#include "port/gameplus.h"
#include "port/luigi.h"
#include "port/online.h"
#include "port/cardsave_pc.h"
#include "port/ping.h"
#include "port/players.h"
#include "port/platform.h"
#include "port/pm64.h"
#include "port/spm.h" /* the host's Pixls worn, to its co-op guests (statesync_coop_pc.inc) */
#include "port/members.h"
#include "port/look_hp.h" /* a co-op guest's item on a partner: its own HP (statesync_coop_pc.inc) */
#include "port/settings.h"
#include "port/statesync.h"
#include "port/lan_find.h" /* (0.6.0: find games on your network) */
#include "port/together.h" /* (the picks: the dungeon master's is played together) */
#include "port/online_end.h"
#include "port/online_social.h"
#include "port/screen_live.h"
#include "port/spectate.h"
#include "port/online_status.h"
#include "port/online_labs.h"
#include "port/tr.h"
#include "win/win_main.h"
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef PORT_MODS
#include "port/lua_mods.h"
#endif
#ifdef TTYD_BACKEND_AURORA
#include "port/online_menu.h"
#include "port/raid.h"
#include "port/versus.h"
/* a raid boss under way: its lent loadout isn't anyone's progress (statesync_modes_pc.inc) */
#define raidHold() portRaidActive()
/* a versus fight, from its start to the field again: its lent loadouts and the ring's own words aren't
   anyone's progress (versus_aurora.c puts the file's back) */
#define versusHold() portVersusBusy()
/* any other mode's lent pouch (a boss rush's or refight's loadout, a puzzle's, the dojo's: the one check,
   port/include/port/mode_lending.h; their ends put the file's pouch back): not anyone's progress either (its
   level, boots and hammer, partners and items went out as gains a peer kept) */
#include "port/mode_lending.h"
#define lentHold() ((portModeLending() & PORT_LEND_POUCH) != 0 && !raidHold() && !versusHold())
/* 0.6.0: a Lua party mode that keeps each player's own (party.mode's apart: a coin rush's coins are each
   player's score, never anyone's progress; port/mods/lua_host.cpp) */
#define luaHold() portLuaPartyHolds()
/* any: the progress held */
#define modeHold() (raidHold() || versusHold() || lentHold() || luaHold())
/* a roguelike versus run or race (rogue_net_aurora.c): each player their own run, nobody following */
#include "port/rogue.h"
#define rogueApartHold() portRogueNetApart()
/* the party modes alone: playing together stops for these (a boss rush stays together, and so does a
   roguelike run together: its guests follow the host's floors) */
#define partyModeHold() (raidHold() || versusHold() || rogueApartHold() || luaHold())
#else
#define raidHold() 0
#define versusHold() 0
#define lentHold() 0
#define luaHold() 0
#define modeHold() 0
#define partyModeHold() 0
#endif

#define SEND_EVERY 3
#define INTERP_MS 100
#define INTERP_MAX_MS 400 /* the most a ghost is drawn behind its game, however far apart its places come */
/* A room on the relay (statesync_net_pc.c "a room's batches"): a place unchanged since the last isn't sent
   again for PLAYER_SAME_MS (the others take a player not heard from for 2 s as away), and to a game in no
   other player's room one goes every PLAYER_AWAY_EVERY frames; a changed state at once (the next 3 frames) */
#define PLAYER_SAME_MS 500
#define PLAYER_SAME_COOP_MS 250 /* playing together (the host's every frame otherwise) */
/* Light places (0.7.0): a still place again waits twice as long each time it goes unchanged, up to a cap: with a
   0.6.0 game in the room, PLAYER_SAME_MS as before (its away is AWAY_MS) and, playing together (every batch at the
   next 3 frames), PLAYER_SAME_COOP_MAX_MS; when every game in the room is light (each says PLAYER_CAP_LIGHT, the
   host says the whole room is: PlayerMsg.roomLight), LIGHT_SAME_MS, and each says its cap (PlayerMsg.sameMs): the
   others take it as away only past that and AWAY_LIGHT_MARGIN_MS more. A paused game's or a watcher's still place
   waits the cap from the first */
#define PLAYER_SAME_COOP_MAX_MS 750
#define LIGHT_SAME_MS 3000
#define AWAY_LIGHT_MARGIN_MS 3000
#define PLAYER_CAP_LIGHT 1 /* PlayerMsg.caps: this game takes light places and a light link (ssNetLight) */
/* Places between places (the next release): a moving player's place isn't sent while the others' games, carrying
   it on from the last two places sent (placeSpan: on in a straight line at the same pace, the same look), draw it
   within DR_EPS of where it is; it goes once they wouldn't (a turn, a stop, a jump: the last place that still fitted
   first, so the line ends where the player turned), at DR_BASE_MS after one sent close behind another (so the next
   line is carried on from places far enough apart to measure the pace well) and at DR_MAX_MS at the latest. Walking
   straight, a place every half second instead of every 3 frames (every frame playing together); the ghost is drawn
   as late as before (INTERP_MS: what it is drawn from just comes less often). Only when every game in the room
   carries places on (PLAYER_CAP_DR; the host says the room does: PlayerMsg.roomLight's ROOM_DR); any game carries
   on a place it has no newer one of, DR_CARRY_MS at most */
#define PLAYER_CAP_DR 2
#define ROOM_DR 2
#define DR_EPS 4.0f
#define DR_DIR_EPS 3.0f
#define DR_BASE_MS 90
#define DR_MAX_MS 500
#define DR_CARRY_MS 750
#define PLAYER_AWAY_EVERY 15
/* a room's pace to each player (ssNetPace): the frames its places and lists may wait for the next batch */
#define PACE_HERE 6       /* a player in the same room as another: 100 ms (ghosts drawn interpolated) */
#define PACE_AWAY 30      /* in no other player's room, or in a battle: 500 ms (only the state matters) */
#define PACE_TO_WATCHER 15 /* the host's to a watcher (it sends nothing that matters back) */
#define PACE_WATCHING 45  /* a watcher's own (its place is never drawn) */
/* the same on a light link (ssNetLightLink): the host's to a watcher every 333 ms (its ghosts still drawn within
   INTERP_MAX_MS), a watcher's own once a second */
#define PACE_TO_WATCHER_LIGHT 20
#define PACE_WATCHING_LIGHT 60
#define SAMPLES 32
#define IDS 1024
#define LISTS 4

enum { L_KEY, L_HELD, L_STORED, L_BADGE };

typedef struct PlayerMsg {
    uint32_t ms;
    char map[16];
    int32_t seq;
    uint8_t inBattle, keysOff, owns, hasPartner;
    uint32_t roomFrames;
    float x, y, z, dir;
    char model[24];
    char anim[32];
    int32_t partner;
    float px, py, pz, pdir;
    char pmodel[24];
    char panim[32];
    int32_t playAs; /* their Play as pick (portPlayAs): their ghost is drawn as it */
    int32_t player; /* their player number (1 the host, 2..4 the guests) */
    int32_t watch;  /* they watch (a watcher: no ghost, no room, no progress of theirs) */
    uint32_t battleId; /* the shared battle they're player 1 of (a game in the room may join it), 0 */
    char name[SS_NAME]; /* their player's name (untrusted: cleaned as it comes, cleanName) */
    char lua[24];       /* their Lua mods' hash (port/include/port/lua_mods.h), "" none */
    int32_t costume;    /* their costume (portCostumeCurrent: 0 none), worn by their ghost */
    uint8_t hasLuigi;   /* Brothers mode's Luigi is in their field: drawn beside their ghost */
    float lx, ly, lz, ldir;
    char lmodel[24];
    char lanim[32];
    int32_t modeFloor; /* the Pit's or the Paper Tower's floor they stand on (myModeFloor), 0 none */
    int32_t pm64;      /* the Paper Mario 64 partner in their partner's place (port/pm64.h), 0 none */
    int32_t travel;    /* their own fast travel setting (port/include/port/fast_travel.h): everyone's on lets
                          anyone travel */
    uint8_t coop;      /* a co-op guest (follows the host's world: no ghost of its own, statesync_coop_pc.inc) */
    uint8_t hasHelper[2];
    uint8_t paused; /* the host's Start menu is up (its world stands still): a guest's "Paused by" card */
    float hx[2], hy[2], hz[2], hdir[2]; /* the follower and the companion (players 3 and 4's) */
    char hmodel[2][24];
    char hanim[2][32];
    uint8_t card[PORT_PLAYER_MENU_CARD]; /* their player's card (port/player_menu.h), drawn at their place */
    /* the host's, seats 2-4: each guest's own character (statesync_coop_pc.inc "the guest's own character"):
       the epoch its guest's word must carry, the host holding it now, the character taken by its player */
    uint32_t seatEpoch[3];
    uint8_t seatHeld[3], seatFree[3];
    uint8_t pad2[2];
    /* the host's: each player number's session (by number - 1), counted up at each new session the host has
       with that number's game: a guest forgets what it had of another guest when it changes (a new player in
       that number, whose clock is another device's) */
    uint32_t sessEpoch[SS_PLAYERS];
    /* (0.6.0, at the end: an older game's message is shorter, PLAYER_MIN; an older game takes this one, as it
       checks only that a message is at least its own size) the Playbill's title worn by its player: the title's
       id ("title.critic", "rank.rogue"), never its text: each game names it in its own language; "" none */
    char title[SS_NAME];
    /* (0.7.0, at the end as the title: light places, PLAYER_CAP_LIGHT above) what this game takes (caps), the
       host's: every game linked to it takes them (its guests' still places may wait LIGHT_SAME_MS too), and the
       longest this game's still place waits now (0: an older game's, PLAYER_SAME_MS) */
    uint8_t caps, roomLight;
    uint16_t sameMs;
    /* (0.7.0, at the end as well) the house door this game's room shows from inside (portStateSyncDoorInside), 0
       none: the host's, shown so in its co-op guests' games (coopDoorFrame); an older game's: none */
    uint32_t door;
    /* (0.7.0, at the end) where that door is in the room's own data, and that data's size (portStateSyncDoorWhere):
       a guest's game whose own scripts never reached the door finds it there (0: nowhere; an older game's: none) */
    uint32_t doorAt, doorRel;
} PlayerMsg;
/* PlayerMsg.hasPartner: their partner is out (1), and walks unseen in their game (2: Brothers mode's Luigi in its
   place, brothers.h portBrothersPartnerUnseen); an older game reads any of it as out */
#define PARTNER_HERE 1
#define PARTNER_UNSEEN 2
/* the shortest PLAYER message taken: an older game's, without the fields added at the end since */
#define PLAYER_MIN offsetof(PlayerMsg, title)

typedef struct Stats {
    int16_t level, baseMaxHP, baseMaxFP, maximumBP, starPoints, maximumSP, rank;
    uint16_t starPowers;
    int8_t jump, hammer;
    uint16_t partyFlags[8];
    int16_t partyHPLevel[8], partyAttack[8], partyTech[8], partyBaseMaxHP[8];
} Stats;

typedef struct Progress {
    uint32_t gswf[0x100];
    uint8_t gsw[0x800];
    int32_t gsw0;
    char area[4];
    uint32_t lswf[0x10];
    uint8_t lsw[0x400];
    uint8_t count[LISTS][IDS];
    int16_t coins, starPieces, shines;
    Stats stats;
} Progress;

/* another player, as their PLAYER messages say (straight from them, or the host's forwarded) */
typedef struct Other {
    PlayerMsg s[SAMPLES];
    unsigned long long at[SAMPLES]; /* when each came, our clock */
    int count, head;
    long long offset; /* our clock minus theirs, the smallest seen (drifting up slowly) */
    int offsetSet;
    unsigned long long lastAt; /* the newest's arrival (a player not heard from for a while is away) */
    unsigned sameMs; /* their PlayerMsg.sameMs: the longest their still place waits (awayMs) */
    int roomLight;   /* the host's PlayerMsg.roomLight */
    int caps;        /* their PlayerMsg.caps */
    SsPeer info;
    int ghostShown;
    char name[SS_NAME]; /* cleaned */
    char lua[24];
    char title[SS_NAME]; /* their PlayerMsg.title, cleaned (titleClean) */
    int travel; /* their PlayerMsg.travel */
    /* how far behind their clock their ghost is drawn (INTERP_MS, more while their places come in batches
       further apart: a room on the relay), and the wait for their next place lately (the most, easing down) */
    int interpMs, waitMs;
    int rosterIn; /* the host's roster has them in the room (their name known before their first word) */
    int renewed;  /* a new session in their number: the next word taken is logged */
    /* the partners' flags as their last stats or whole progress had them (partyKnown: any yet; peerParty): what
       changed since is their change */
    uint16_t partyFlags[8];
    int partyKnown;
} Other;

#define AWAY_MS 2000
/* a player not heard from this long is away: AWAY_MS, longer when they said their still place waits longer */
/* a PlayerMsg.sameMs as it came off the network, held to what a game ever says (LIGHT_SAME_MS): a larger one
   (65535 from a damaged or foreign message) kept a gone player's ghost standing for over a minute */
static unsigned sameMsCapped(unsigned sameMs) {
    return sameMs > LIGHT_SAME_MS ? LIGHT_SAME_MS : sameMs;
}

static unsigned long long awayFor(unsigned sameMs) {
    sameMs = sameMsCapped(sameMs);
    return sameMs > PLAYER_SAME_COOP_MAX_MS ? (unsigned long long)sameMs + AWAY_LIGHT_MARGIN_MS : AWAY_MS;
}
static int sLastPause; /* a test's: this game's pauses from now on are its last (portStateSyncMarkLastPause) */
static int sTestPause; /* a test's: this game reads as paused (portStateSyncTestPause: Peach's interludes have no
                          Start menu, a test's last pause there) */
/* a follow-warp after the host (a watcher's, a co-op guest's) tried again this often while this game, settled in
   the field, is still in another room */
#define FOLLOW_RETRY_FRAMES 300

static struct {
    int on, checked;
    unsigned frame;
    int seq, lastSeq;
    int baseline; /* the shadow holds this game's progress */
    unsigned snapOwed; /* whole progresses asked for while a mode held it (bit p: player p; bit 0: everyone):
                          sent once it's over (a lent loadout isn't progress: pm64x_online_versus) */
    Progress shadow;
    Progress scratch;
    Other pl[SS_PLAYERS + 1]; /* by player number (1..4; this game's own unused) */
    int battlePeer;           /* the player a shared battle or scene is with (statesync_battle_pc.c) */
    int except;               /* sendDiffs: a player not to send to (0 none) */
    char map[16];
    unsigned roomFrames;
    int owns;
    unsigned logEvery;
    unsigned merges, applied, sentOps;
    int watch;           /* this game watches: it follows the host, its own Mario hidden */
    int pitFloor;        /* GSW_JON_FLOOR as this room was entered (the Pit's rooms repeat their maps) */
    int pitSeq;          /* the sequence last frame, for pitFloor */
    char watchWarp[16];  /* the room it last went to after the host */
    unsigned watchWarpAt; /* the frame it went (a follow that didn't take is tried again) */
    unsigned watchNotice; /* the notice last said (frame) */
    uint32_t sessEpoch[SS_PLAYERS + 1]; /* the host: each number's session count; a guest: the host's, as last heard */
    int frameEnded;       /* portStateSyncFrameEnd ran for this frame */
    unsigned long long rosterHash; /* the host: the roster as last sent to everyone */
    unsigned progressDrifts; /* the host's progress and this guest's apart at two digests in a row (healed) */
} G;

static const SsPeer kNobody;
static int sCountsAbs; /* the host: its counts to the guests at the frame's end */
static unsigned sHostGen; /* a guest: its sessions with the host, counted (a fresh one each) */
static unsigned sRelGen;  /* the session the reliable message being taken now came in (a queued one: its own) */
/* a guest: the host's last absolute counts taken (SS_R_COUNTS_ABS): their session and sequence */
static unsigned sAbsGen;
static uint32_t sAbsSeq;
static int sAbsAny;
static uint32_t sAbsOut; /* the host: its absolute counts' sequence */
static unsigned sStoryQuietUntil; /* a co-op guest: its story changes not sent until this frame (ssProgressQuiet) */
/* a co-op guest whose script went past a fight left to the host (ssProgressQuiet): 1 the host's fight not seen yet,
   2 seen under way; its story after it is its script's guess (a win), the host's whole progress taken once the
   host's fight is over (coopDigest) */
static int sFightSkipped;
static unsigned sFightSkippedAt;
/* another area's own words (LSWF/LSW) that came while this game was elsewhere: one area's, the latest, held to
   be taken when this game comes into that area, after its reset (swReInit), if within AREA_HELD_FRAMES. A player
   ahead into an area changes its words there before the others arrive; dropped, the host came in without them
   (s51-026: a guest's LSW(1) 1 in nok_01, the host's 0, an area DRIFT) */
/* each player's link mark (ssNetRelMark) after this game's last progress change sent (diffOut) */
static unsigned sProgressMark[SS_PLAYERS + 1];
/* the players whose session resumed (the link back after a drop or the relay's restart) with this game's progress
   still to merge again both ways (bit p: player p; resumeMergeFrame) */
static unsigned sResumeMerge;
#define AREA_HELD_FRAMES 3600
static struct {
    char area[4];
    unsigned at;
    int any;
    uint8_t lsw[0x400], lswHas[0x400 / 8];
    uint32_t set[0x10], clr[0x10];
} sAreaHeld;

void ssProgressQuiet(unsigned frames) {
    if (portStateSyncCoopGuest()) {
        sStoryQuietUntil = G.frame + frames;
        sFightSkipped = 1;
        sFightSkippedAt = G.frame;
    }
}

/* the last place this game sent in a room, and the one made since but held back as the same (playerOut) */
static struct {
    PlayerMsg sent, held;
    PlayerMsg prev; /* the one sent before sent (havePrev): the others carry sent on from it (drCarry) */
    int haveSent, heldSame, havePrev;
    unsigned sentFrame;
    unsigned long long sentMs;
    int sameSteps; /* the still place sent unchanged this many times in a row (its wait doubling: sameWaitMs) */
} PO;

/* Playing together (statesync_coop_pc.inc, included below) */
static void coopSession(int player, int fresh);
static void coopRel(int from, const uint8_t* p, size_t n);
static void coopSaveRel(int from, const uint8_t* p, size_t n);
static void gotPad(int from, const uint8_t* p, size_t n);
static void takeSnapshot(const Progress* r);
static void coopFillHelpers(PlayerMsg* m);
static void coopApplyPad(PADStatus* pads);
static void coopLeave(void);
static void coopDigest(int parts, const char* what);
/* the host's world (statesync_world_pc.inc, included below) */
static int worldHost(void);
static int worldGuest(void);
static int worldMirrorHeld(void);
static void worldOut(void);
static void worldSnapshot(int to);
static void worldHello(void);
static void worldPinFrame(void);
static void worldRel(const uint8_t* p, size_t n);
static void worldSnapRel(const uint8_t* p, size_t n);
static void worldHaveRel(int from, const uint8_t* p, size_t n);
static int worldRefuse(int from, int type);
static void worldStatus(char* out, size_t cap);
static void worldReset(void);
static int sFlushing; /* (below: a message taken from those kept for after a battle) */
static int coopTogether(void);
static int coopGuestRole(void); /* (a guest playing together, linked this moment or not) */
static void ndHostSent(void);          /* the delay log (statesync_coop_pc.inc) */
static void gotOwn(int from, const uint8_t* p, size_t n);
static void coopOwnFill(PlayerMsg* m);
static void coopOwnSend(void);
static void coopOwnFrame(void);
static void coopActRel(int from, const uint8_t* p, size_t n); /* the guests' field actions */
static void coopPingRel(int from, const uint8_t* p, size_t n); /* the players' pings (ping_pc.c) */
static void coopActFrame(void);
/* the guest's auto resync (statesync_resync_pc.inc, included below); C_RESYNC's v[0] for one */
#define RESYNC_FULL 1
#define RESYNC_BLEND_FRAMES 10 /* the guest: its character's way to the host's place after one (no pop) */
static void resyncAuto(const char* why);
static void resyncWorldMismatch(void);
static void resyncWorldTaken(void);
static int resyncSnapDropped(void);
static void resyncProgressAsked(const char* what);
static void resyncSession(int player, int fresh);
static int resyncHostTake(int from);
static void resyncHostRest(int from);
static int resyncBlendNow(void);
static void resyncFrame(void);
static int coopSendsEveryFrame(void);
static void ndGuestFrame(int afterDraw);
static void resumeWrite(int now); /* the session's file (below, "a session resumed") */
static void coopAwayForget(int player);
static void lifecycleTest(void);

/* player p plays with this game now: linked (directly, or through the host), heard from lately */
static int present(int p) {
    if (p < 1 || p > SS_PLAYERS || p == ssNetMe() || !G.pl[p].info.valid ||
        ssNetMs() - G.pl[p].lastAt > awayFor(G.pl[p].sameMs)) {
        return 0;
    }
    return ssNetIsHost() || p == 1 ? ssNetLinked(p) : ssNetLinked(1);
}

/* player p in this game's room, in the field */
static int myModeFloor(void);

static int hereIn(int p) {
    return present(p) && G.pl[p].info.seq == SEQ_GAME && G.seq == SEQ_GAME &&
           !strcmp(G.pl[p].info.map, gp->currentMapName) && G.pl[p].info.modeFloor == myModeFloor();
}

/* the ghost slots' order: the other players by number */
static int otherIndex(int p) {
    const int me = ssNetMe();
    const int i = me != 0 && p > me ? p - 2 : p - 1;
    return i >= 0 && i < SS_PLAYERS - 1 ? i : -1;
}

static void area(const char* map, char out[4]) {
    memset(out, 0, 4);
    memcpy(out, map, 3);
}

/* ---- the pouch's lists, as counts per id ---- */

static int16_t* listOf(PouchData* pd, int l, int* cap) {
    switch (l) {
        case L_KEY:
            *cap = MAX_KEY_ITEMS;
            return pd->keyItems;
        case L_HELD:
            *cap = MAX_HELD_ITEMS;
            return pd->heldItems;
        case L_STORED:
            *cap = MAX_STORED_ITEMS;
            return pd->storedItems;
        default:
            *cap = MAX_BADGES;
            return pd->badges;
    }
}

static void readStats(const PouchData* pd, Stats* s) {
    int i;
    memset(s, 0, sizeof(*s));
    s->level = pd->level;
    s->baseMaxHP = pd->baseMaxHP;
    s->baseMaxFP = pd->baseMaxFP;
    s->maximumBP = pd->maximumBP;
    s->starPoints = pd->starPoints;
    s->maximumSP = pd->maximumSP;
    s->rank = pd->rank;
    s->starPowers = pd->starPowersObtained;
    s->jump = pd->jumpLevel;
    s->hammer = pd->hammerLevel;
    /* (slot 0 is PARTNER_NONE: no partner, never read by the game; a file carries whatever was left there (a
       host's baseMaxHP 1, a guest's 0), so it isn't progress: left out, never compared, never written) */
    for (i = 1; i < 8; i++) {
        s->partyFlags[i] = pd->partyData[i].flags;
        s->partyHPLevel[i] = pd->partyData[i].HPLevel;
        s->partyAttack[i] = pd->partyData[i].attackLevel;
        s->partyTech[i] = pd->partyData[i].techLevel;
        s->partyBaseMaxHP[i] = pd->partyData[i].baseMaxHP;
    }
}

/* a word each player keeps their own, never crossing: the Paper Mario 64 partners worn (port/pm64.h),
   the Pit's floor (each player's room is their own floor: the Pit together follows by the floors
   the players stand on, statesync_modes_pc.inc), the combined badges' pairs (port/badge_builder.h), and
   each their own game, the file's own words (fileWord) */
/* a file's own identity, never another file's (each their own game: the progress merge and its deltas): the
   open world's stamp and tracks (a randomizer file's seed, pools, goal), the hardcore mark, the Archipelago
   slot's counters. Merged, a vanilla host's file took a randomizer guest's stamp (+15 words) and
   would have taken a hardcore mark the same way. Playing together they're the host's world's, as the rest */
static int fileWord(int i) {
    return (i >= PORT_GSW_OPEN_FIRST && i <= PORT_GSW_OPEN_LAST) ||
           (i >= PORT_GSW_HARDCORE_FIRST && i <= PORT_GSW_HARDCORE_LAST) ||
           (i >= PORT_GSW_AP_DIRTY_FIRST && i <= PORT_GSW_AP_DIRTY_LAST) ||
           (i >= PORT_GSW_AP_LOCATIONS_FIRST && i <= PORT_GSW_AP_LOCATIONS_LAST) ||
           (i >= PORT_GSW_AP_RECEIVED_FIRST && i <= PORT_GSW_AP_RECEIVED_LAST) ||
           (i >= PORT_GSW_AP_COUNTERS_FIRST && i <= PORT_GSW_AP_COUNTERS_LAST);
}

/* (the same for the flags: the Archipelago slot's location checks and items ever received) */
static uint32_t fileFlagBits(int w) {
    uint32_t m = 0;
    int b;
    for (b = 0; b < 32; b++) {
        const int f = w * 32 + b;
        if ((f >= PORT_GSWF_AP_LOCATIONS_FIRST && f <= PORT_GSWF_AP_LOCATIONS_LAST) ||
            (f >= PORT_GSWF_AP_EVER_FIRST && f <= PORT_GSWF_AP_EVER_LAST)) {
            m |= 1u << b;
        }
    }
    return m;
}

/* what makes a file the kind it is (fileKind below): the open world's stamp (its magic, stage, pools, goal and seed;
   not the chapter last played, the tracks and the rest, which play changes), the hardcore mark, the Archipelago
   slot's items received and counters. Only the file's own game sets them: the host never takes them from a guest,
   not even playing together (fuzz round 31: a garbled guest message made the host's file "hardcore" and
   "Archipelago", and its guest, back after a blip, left the room as for a file of another kind) */
static int fileKindWord(int i) {
    return (i >= PORT_OPEN_MAGIC && i < PORT_OPEN_SEED + PORT_OPEN_SEED_MAX && i != PORT_OPEN_STICKY) ||
           (i >= PORT_GSW_HARDCORE_FIRST && i <= PORT_GSW_HARDCORE_LAST) ||
           (i >= PORT_GSW_AP_RECEIVED_FIRST && i <= PORT_GSW_AP_COUNTERS_LAST);
}

/* each partner's own HP (port/look_hp.h): a put-away look's HP and max, and which look's HP each place's pouch record
   holds. They follow the looks worn, which are each player's own (portPm64GswOwn), and the partners' HP is never
   merged; taken across, two players wearing different looks pushed them back and forth every few frames and the
   progress digests never met (lpm_online_token: Jerry worn on Bobbery's place in one game only). Each their own
   game's alone; playing together the guests take the host's file, these with it */
static int lookHpWord(int i) {
    return (i >= PORT_GSW_LOOK_HP_FIRST && i <= PORT_GSW_LOOK_HP_LAST) ||
           (i >= PORT_GSW_LOOK_HP_POUCH_FIRST && i <= PORT_GSW_LOOK_HP_POUCH_LAST) ||
           (i >= PORT_GSW_LOOK_HP_MAX_FIRST && i <= PORT_GSW_LOOK_HP_MAX_LAST);
}

/* (the same for the flags: Luigi's partners' put-away HP) */
static uint32_t lookHpFlagBits(int w) {
    uint32_t m = 0;
    int b;
    if (w * 32 + 31 < PORT_GSWF_LOOK_HP_LUIGI_FIRST || w * 32 > PORT_GSWF_LOOK_HP_LUIGI_LAST) {
        return 0;
    }
    for (b = 0; b < 32; b++) {
        const int f = w * 32 + b;
        if (f >= PORT_GSWF_LOOK_HP_LUIGI_FIRST && f <= PORT_GSWF_LOOK_HP_LUIGI_LAST) {
            m |= 1u << b;
        }
    }
    return m;
}

static int ownWord(int i) {
    return portPm64GswOwn(i) || i == GSW_JON_FLOOR || portBadgeComboGswOwn(i) ||
           ((fileWord(i) || lookHpWord(i)) && !coopTogether());
}

/* a word a co-op guest's game sets for itself but the host's game decides: the Great Tree's Puni counter as last
   shown (with Mario, and in all), from the Punies following the host's Mario: a guest's own showed 0 and its
   value went over the host's 11 (netmatrix s51-005, a DRIFT in the bubble room). A guest's change to one is put
   back (sendDiffs), never sent */
static int hostWord(int i) {
    return i == GSW_MRI_PUNI_COUNTER_HERE || i == GSW_MRI_PUNI_COUNTER_TOTAL;
}

/* a word another game's message may not change here: each player's own, and on the host the file's kind */
static int notTakenWord(int i) {
    return ownWord(i) || (ssNetIsHost() && fileKindWord(i));
}

/* Each their own game with files of another kind: an open-world randomizer seed, an Archipelago slot or a hardcore
   file against one that isn't, or two seeds that differ. Their rooms aren't the same rooms (a randomized room's items
   are its seed's), so nothing can be shared or healed between them: the session refuses it, said plainly: a randomized guest's items "healed" away to the vanilla host's). The host turns that player away, a
   guest leaves (from the host's file alone: another guest's is the host's to judge). Playing together the guests
   take the host's file and this never comes up. */
static int sRelFrom;                   /* (the message being taken: whose) */
static int sFileRefuseFrom;            /* (a refusal to carry out at the frame: that player, 0 none) */
static const char* sFileRefuseWhy;     /* (English, translated by the notice) */
void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (keeps the pointer) */
void portCoopNoticeDrop(void);           /* second_player_pc.c: a notice still waiting dropped (the room left) */

/* a file's kind: its open-world stamp (magic, stage, pools, goal, seed: never the play since), its hardcore mark,
   whether it is an Archipelago slot's. Two files of the same kind compare equal; a plain file's is all zero */
static void fileKind(const uint8_t* gsw, uint8_t out[64]) {
    int i, ap = 0;
    memset(out, 0, 64);
    if (memcmp(gsw + PORT_OPEN_MAGIC, "PCOW", 4) == 0) {
        memcpy(out, gsw + PORT_OPEN_MAGIC, 8); /* (magic, stage, pools, the chapter last played zeroed below) */
        out[6] = 0;
        memcpy(out + 8, gsw + PORT_OPEN_SEED, PORT_OPEN_SEED_MAX);
    }
    memcpy(out + 56, gsw + PORT_GSW_HARDCORE_FIRST, PORT_GSW_HARDCORE_LAST - PORT_GSW_HARDCORE_FIRST + 1);
    for (i = PORT_GSW_AP_RECEIVED_FIRST; i <= PORT_GSW_AP_COUNTERS_LAST; i++) {
        ap |= gsw[i] != 0;
    }
    out[63] = (uint8_t)ap;
}

static int fileKindPlain(const uint8_t kind[64]) {
    int i;
    for (i = 0; i < 64; i++) {
        if (kind[i] != 0) {
            return 0;
        }
    }
    return 1;
}

/* a whole progress from another game of this session (each their own game): 1 when its file is another kind than
   this game's (nothing of it is taken, and the session refuses it at the next frame) */
static int fileKindRefused(const Progress* theirs) {
    uint8_t mine[64], other[64];
    const char* why;
    if (G.watch || (sRelFrom >= 1 && sRelFrom <= SS_PLAYERS && G.pl[sRelFrom].info.watch)) {
        /* (a watcher plays no file of its own in the session: never turned away for its kind. A watcher of a co-op
           room on a randomizer host was told its file was another kind and left) */
        return 0;
    }
    fileKind(gp->gsw, mine);
    fileKind(theirs->gsw, other);
    if (!memcmp(mine, other, sizeof(mine))) {
        return 0;
    }
    why = fileKindPlain(other) ? "Your file is a randomizer, Archipelago or hardcore file and the other player's "
                                 "isn't: play your own files with matching seeds, or play together in co-op."
          : fileKindPlain(mine) ? "The other player's file is a randomizer, Archipelago or hardcore file and yours "
                                  "isn't: play your own files with matching seeds, or play together in co-op."
                                : "Your files are different randomizer, Archipelago or hardcore files: play your own "
                                  "files with matching seeds, or play together in co-op.";
    ssLog("merge: player %d's file is another kind (open world %s/%s, hardcore %s/%s, Archipelago %s/%s): not taken",
          sRelFrom, mine[0] ? "yes" : "no", other[0] ? "yes" : "no", mine[56] ? "yes" : "no", other[56] ? "yes" : "no",
          mine[63] ? "yes" : "no", other[63] ? "yes" : "no");
    if (ssNetIsHost() || sRelFrom == 1) {
        sFileRefuseFrom = sRelFrom > 0 ? sRelFrom : 1;
        sFileRefuseWhy = why;
    }
    return 1;
}

/* each frame: a refusal of the file's kind carried out (the host: that player turned away; a guest: it leaves) */
static void fileRefusalFrame(void) {
    const int from = sFileRefuseFrom;
    if (from == 0) {
        return;
    }
    sFileRefuseFrom = 0;
    ssLog("net: refused: %s", sFileRefuseWhy);
    portCoopNotice(sFileRefuseWhy);
    if (ssNetIsHost()) {
        ssNetRemove(from);
    } else {
        portStateSyncLeave();
    }
}

/* a flag word's bits that cross between games (those not a file's or a player's own, as ownWord) */
static uint32_t sharedFlagBits(int w) {
    return coopTogether() ? 0xFFFFFFFFu : ~(fileFlagBits(w) | lookHpFlagBits(w));
}

static void readProgress(Progress* p) {
    PouchData* pd = pouchGetPtr();
    int l, i;
    memset(p, 0, sizeof(*p));
    memcpy(p->gswf, gp->gswf, sizeof(p->gswf));
    memcpy(p->gsw, gp->gsw, sizeof(p->gsw));
    p->gsw0 = gp->gsw0;
    area(gp->currentMapName, p->area);
    memcpy(p->lswf, gp->lswf, sizeof(p->lswf));
    memcpy(p->lsw, gp->lsw, sizeof(p->lsw));
    for (l = 0; l < LISTS; l++) {
        int cap;
        const int16_t* list = listOf(pd, l, &cap);
        for (i = 0; i < cap; i++) {
            /* (a combined badge never counted: its pair is this game's own, port/badge_builder.h) */
            if (list[i] > 0 && list[i] < IDS && p->count[l][list[i]] < 255 && portBadgeComboIs(list[i]) < 0) {
                p->count[l][list[i]]++;
            }
        }
    }
    p->coins = pd->coins;
    p->starPieces = pd->starPieceCount;
    p->shines = pd->shineSpriteCount;
    readStats(pd, &p->stats);
}

static unsigned long long fnv(const void* data, size_t n, unsigned long long h) {
    const uint8_t* b = (const uint8_t*)data;
    size_t i;
    for (i = 0; i < n; i++) {
        h = (h ^ b[i]) * 0x100000001B3ull;
    }
    return h;
}

/* the shared progress's hashes, for the logs: flags+words, the pouch */
static void digest(const Progress* p, unsigned long long* story, unsigned long long* pouch) {
    uint8_t gsw[sizeof(p->gsw)];
    uint32_t gswf[0x100];
    int i;
    memcpy(gsw, p->gsw, sizeof(gsw));
    for (i = 0; i < (int)sizeof(gsw); i++) {
        if (ownWord(i)) {
            gsw[i] = 0; /* (each player's own: not compared) */
        }
    }
    for (i = 0; i < 0x100; i++) {
        gswf[i] = p->gswf[i] & sharedFlagBits(i);
    }
    *story = fnv(gsw, sizeof(gsw), fnv(gswf, sizeof(gswf), fnv(&p->gsw0, 4, 0xCBF29CE484222325ull)));
    *pouch = fnv(p->count, sizeof(p->count), fnv(&p->coins, 6, 0xCBF29CE484222325ull));
}

/* the digest every 300 frames (SS_R_DIGEST): the hashes above, and those the logs' progress line hasn't: the
   area's own flags and words (their area: compared within one area alone), Mario's level and the partners
   (only what their merge brings together: the levels, upgrades, Star Power, partners joined; never the HP,
   FP and BP each level-up's choice gave) */
#define DIGEST_SETTLED 1u /* the sender's progress is the field's (no battle, scene or mode holds it) */
typedef struct DigestMsg {
    uint64_t story, pouch, area, stats;
    char areaName[4];
    uint32_t flags;
} DigestMsg;

static void digestAll(const Progress* p, DigestMsg* d) {
    unsigned long long story, pouch;
    int16_t st[8 + 4 * 8];
    int i, k = 0;
    memset(d, 0, sizeof(*d));
    digest(p, &story, &pouch);
    d->story = story;
    d->pouch = pouch;
    d->area = fnv(p->lsw, sizeof(p->lsw), fnv(p->lswf, sizeof(p->lswf), 0xCBF29CE484222325ull));
    memcpy(d->areaName, p->area, 4);
    memset(st, 0, sizeof(st));
    st[k++] = p->stats.level;
    st[k++] = p->stats.starPoints;
    st[k++] = p->stats.maximumSP;
    st[k++] = p->stats.rank;
    st[k++] = (int16_t)p->stats.starPowers;
    st[k++] = p->stats.jump;
    st[k++] = p->stats.hammer;
    k++;
    for (i = 0; i < 8; i++) {
        st[k++] = (int16_t)(p->stats.partyFlags[i] & POUCH_PARTY_FLAG_JOINED);
        st[k++] = p->stats.partyHPLevel[i];
        st[k++] = p->stats.partyAttack[i];
        st[k++] = p->stats.partyTech[i];
    }
    d->stats = fnv(st, sizeof(st), 0xCBF29CE484222325ull);
}

/* this game's progress is the field's now: comparable with another's */
static int progressSettled(void) {
    return gp != NULL && G.seq == SEQ_GAME && !gp->inBattle && !ssBattleBusy() && !ssScenePulled() && !modeHold();
}

/* tests ($TTYD_SYNC_CORRUPT item_add:<id>, area_flag:<n>): this game's progress put wrong on purpose, its
   shadow too, so no change goes out (as a change lost on the way); right after this frame's changes went */
static void corruptProgress(void) {
    char arg[32];
    if (!progressSettled()) {
        return;
    }
    if (ssCorruptDue("item_add", G.frame, arg, sizeof(arg))) {
        const int id = atoi(arg);
        if (id > 0 && id < IDS && pouchGetItem((ItemType)id)) {
            readProgress(&G.scratch);
            memcpy(G.shadow.count, G.scratch.count, sizeof(G.shadow.count));
            ssLog("test: corrupt: item %d added to this game's pouch, unsaid", id);
        } else {
            ssLog("test: corrupt: item %d not added (no room, or not an item)", id);
        }
    }
    if (ssCorruptDue("area_flag", G.frame, arg, sizeof(arg))) {
        const int bit = atoi(arg) & 0x1FF;
        gp->lswf[bit / 32] ^= 1u << (bit % 32);
        G.shadow.lswf[bit / 32] = gp->lswf[bit / 32];
        ssLog("test: corrupt: area flag %d flipped here (%s), unsaid", bit,
              (gp->lswf[bit / 32] & (1u << (bit % 32))) ? "on" : "off");
    }
}

/* ---- applying the other game's ---- */

/* (0: no room: more of it won't fit either) */
static int addItem(int l, int id) {
    BOOL ok = 0;
    if (l == L_STORED) {
        ok = pouchAddKeepItem((s16)id);
    } else {
        ok = pouchGetItem((ItemType)id);
        if (!ok && l == L_HELD) {
            ok = pouchAddKeepItem((s16)id); /* the bag full: to storage */
        }
    }
    if (!ok) {
        ssLog("merge: no room for item %d (list %d): not added", id, l);
    }
    return ok != 0;
}

/* (0: none of it here: no more to take either) */
static int removeItem(int l, int id) {
    PouchData* pd = pouchGetPtr();
    if (l == L_STORED) {
        int i;
        for (i = 0; i < MAX_STORED_ITEMS; i++) {
            if (pd->storedItems[i] == id) {
                memmove(&pd->storedItems[i], &pd->storedItems[i + 1],
                        (MAX_STORED_ITEMS - 1 - i) * sizeof(pd->storedItems[0]));
                pd->storedItems[MAX_STORED_ITEMS - 1] = 0;
                return 1;
            }
        }
        return 0;
    }
    if (!pouchRemoveItem((ItemType)id)) {
        ssLog("merge: item %d (list %d) not here to remove", id, l);
        return 0;
    }
    return 1;
}

/* a message's changes logged: the first few, then how many more (a message of thousands, a broken or hostile
   peer's, never floods the log nor stalls the game writing it) */
#define LOG_EACH 16
static int logEach(unsigned* shown) {
    return (*shown)++ < LOG_EACH;
}
static void logMore(unsigned shown, const char* what) {
    if (shown > LOG_EACH) {
        ssLog("merge: ... and %u more %s in that message", shown - LOG_EACH, what);
    }
}

/* ---- what another game sends, kept to the game's ranges (its tables are read by them: a peer is
   another program, trusted for nothing) ---- */

/* an item fit for its list: the game's ids of that kind, or the port's own (port/battlex.h); never a combined
   badge (port/badge_builder.h: its pair is the other game's slot's, not this one's) */
static int itemOk(int l, int id) {
    if (portBadgeComboIs(id) >= 0) {
        return 0;
    }
    if (l == L_KEY) {
        return id >= KEY_ITEM_MIN && id < KEY_ITEM_MAX;
    }
    if (l == L_BADGE) {
        return (id >= BADGE_MIN && id < BADGE_MAX) || (id >= PORT_ITEM_MIN && id < PORT_ITEM_END);
    }
    return (id >= ITEM_MIN && id < ITEM_MAX) || (id >= PORT_ITEM_MIN && id < PORT_ITEM_END);
}

static int16_t clampTo(int v, int lo, int hi) {
    return (int16_t)(v < lo ? lo : v > hi ? hi : v);
}

/* the levels (the partners' 0..2 index _party_max_hp_table), the rank, boots and hammer (0..3), Mario's
   level, the Star Powers' eight bits and the maxima */
static void statsClamp(Stats* s) {
    int i;
    s->level = clampTo(s->level, 1, 99);
    s->baseMaxHP = clampTo(s->baseMaxHP, 1, 999); /* (0: Mario's HP to 0 in the field, a game over) */
    s->baseMaxFP = clampTo(s->baseMaxFP, 0, 999);
    s->maximumBP = clampTo(s->maximumBP, 0, 999);
    s->starPoints = clampTo(s->starPoints, 0, 99);
    s->maximumSP = clampTo(s->maximumSP, 0, 800);
    s->rank = clampTo(s->rank, 0, 3);
    s->starPowers &= 0xFF;
    s->jump = (int8_t)clampTo(s->jump, 0, 3);
    s->hammer = (int8_t)clampTo(s->hammer, 0, 3);
    for (i = 0; i < 8; i++) {
        s->partyHPLevel[i] = clampTo(s->partyHPLevel[i], 0, 2);
        s->partyAttack[i] = clampTo(s->partyAttack[i], 0, 2);
        s->partyTech[i] = clampTo(s->partyTech[i], 0, 2);
        /* (0: a partner not joined yet, as the game keeps it: a clamp to 1 made the host's world differ from itself
           in every guest's mirror, and its pin wrote it each frame) */
        s->partyBaseMaxHP[i] = clampTo(s->partyBaseMaxHP[i], 0, 999);
    }
}

/* a whole progress as it came (what: for the log): items of their list's kind, no more of one than the
   list holds, the counts and the stats in range */
static void progressCheck(Progress* r, const char* what) {
    int l, id, dropped = 0;
    for (l = 0; l < LISTS; l++) {
        const int cap = l == L_KEY ? MAX_KEY_ITEMS : l == L_HELD ? MAX_HELD_ITEMS : l == L_STORED ? MAX_STORED_ITEMS
                                                                                                  : MAX_BADGES;
        for (id = 0; id < IDS; id++) {
            if (r->count[l][id] != 0 && !itemOk(l, id)) {
                r->count[l][id] = 0;
                dropped++;
            } else if (r->count[l][id] > cap) {
                r->count[l][id] = (uint8_t)cap;
            }
        }
    }
    r->gsw0 = r->gsw0 < 0 ? 0 : r->gsw0 > STORY_STG9_END_ROGUEPORT ? STORY_STG9_END_ROGUEPORT : r->gsw0; /* (a story step) */
    r->coins = clampTo(r->coins, 0, 9999);
    r->starPieces = clampTo(r->starPieces, 0, 999);
    r->shines = clampTo(r->shines, 0, 999);
    statsClamp(&r->stats);
    if (dropped) {
        ssLog("merge: %s had %d item ids not of their list: left out", what, dropped);
    }
}

/* the partners' flags of the message's player (sRelFrom) as r has them: kept; changes: theirs (a stats message),
   so what changed there since their last changes here too, as the game did it there: a partner left their party
   (partyLeft: Doopliss takes four in jin_04, tou's ending), is away or back (Vivian in jin_04 and gra), has another
   colour (Yoshi's, as his egg hatched) - which the stats' merge (only ever up, and only the joined bit) can't carry.
   Never from a whole progress (a new session, another file: its own party, merged up as the rest). In co-op the
   host's world is the world: Doopliss took the host's partners in jin_04 and a guest kept them, its stats apart at
   every digest after (s51-007's DRIFT); a guest's Yoshi was green where the host's had hatched another colour
   (s51-001). Returns the partners the message may bring into this party: of a change, only those new in theirs
   (one they had all along that this game hasn't: left here, their message went before the leave reached them) */
#define PARTY_SYNCED_FLAGS (POUCH_PARTY_FLAG_JOINED | POUCH_PARTY_FLAG_AWAY | 0xE000u) /* (and the colour bits) */
static unsigned peerParty(const Stats* r, int changes) {
    Other* o;
    unsigned joins = 0;
    int i;
    if (sRelFrom < 1 || sRelFrom > SS_PLAYERS) {
        return 0xFEu;
    }
    o = &G.pl[sRelFrom];
    changes = changes && o->partyKnown;
    for (i = 1; i < 8; i++) {
        const unsigned now = r->partyFlags[i] & PARTY_SYNCED_FLAGS;
        PouchPartyData* d = &pouchGetPtr()->partyData[i];
        unsigned diff = changes ? (o->partyFlags[i] ^ now) : 0u;
        if (ssNetIsHost() && coopTogether()) {
            diff &= 0x1FFFu; /* (a colour's a random pick, the host's world's: a co-op guest's own is never taken) */
        } else if (changes && sRelFrom == 1 && portStateSyncCoopGuest() && (d->flags & now & POUCH_PARTY_FLAG_JOINED)) {
            diff |= (d->flags ^ now) & 0xE000u; /* (and a co-op guest has the host's, whatever it picked) */
        }
        if (!changes || (diff & now & POUCH_PARTY_FLAG_JOINED)) {
            joins |= 1u << i;
        }
        if ((diff & now & POUCH_PARTY_FLAG_JOINED) && !(d->flags & POUCH_PARTY_FLAG_JOINED)) {
            /* (joins in applyStats, its HP with it; its away bit and colour as theirs, but the host's own colour) */
            const unsigned take = (ssNetIsHost() && coopTogether() ? 0x1FFFu : 0xFFFFu) & PARTY_SYNCED_FLAGS &
                                  ~(unsigned)POUCH_PARTY_FLAG_JOINED;
            d->flags = (u16)((d->flags & ~take) | (now & take));
        } else if ((diff & ~POUCH_PARTY_FLAG_JOINED) && (d->flags & POUCH_PARTY_FLAG_JOINED)) {
            const unsigned was = d->flags;
            d->flags = (u16)((d->flags & ~(diff & ~POUCH_PARTY_FLAG_JOINED)) | (now & diff & ~POUCH_PARTY_FLAG_JOINED));
            if (d->flags != was) {
                ssLog("merge: partner %d's flags %x -> %x (the other game's, player %d)", i, was, d->flags, sRelFrom);
            }
        }
        if ((diff & ~now & POUCH_PARTY_FLAG_JOINED) && (d->flags & POUCH_PARTY_FLAG_JOINED)) {
            partyLeft((PartyId)i);
            ssLog("merge: partner %d left the party (the other game's, player %d)", i, sRelFrom);
        }
        o->partyFlags[i] = (uint16_t)now;
    }
    o->partyKnown = 1;
    return joins;
}

/* joins: the partners r may bring into this party (bit i: partner i, peerParty) */
static void applyStats(const Stats* r, int log, unsigned joins) {
    PouchData* pd = pouchGetPtr();
    Stats mine;
    int i, changed = 0;
    readStats(pd, &mine);
    if (r->level > mine.level) {
        pd->level = r->level;
        pd->baseMaxHP = r->baseMaxHP;
        pd->baseMaxFP = r->baseMaxFP;
        pd->maximumBP = r->maximumBP;
        pd->starPoints = r->starPoints;
        changed = 1;
    } else if (r->level == mine.level && r->starPoints > mine.starPoints) {
        pd->starPoints = r->starPoints;
        changed = 1;
    }
    if (r->maximumSP > mine.maximumSP) {
        pd->maximumSP = r->maximumSP, changed = 1;
    }
    if (r->rank > mine.rank) {
        pd->rank = r->rank, changed = 1;
    }
    if ((r->starPowers | mine.starPowers) != mine.starPowers) {
        pd->starPowersObtained |= r->starPowers, changed = 1;
    }
    if (r->jump > mine.jump) {
        pd->jumpLevel = r->jump, changed = 1;
    }
    if (r->hammer > mine.hammer) {
        pd->hammerLevel = r->hammer, changed = 1;
    }
    for (i = 1; i < 8; i++) { /* (slot 0: no partner, readStats) */
        PouchPartyData* d = &pd->partyData[i];
        if ((r->partyFlags[i] & POUCH_PARTY_FLAG_JOINED) && !(d->flags & POUCH_PARTY_FLAG_JOINED) &&
            (joins & (1u << i))) {
            d->flags |= POUCH_PARTY_FLAG_JOINED;
            if (d->baseMaxHP < r->partyBaseMaxHP[i]) {
                d->baseMaxHP = r->partyBaseMaxHP[i];
                d->currentHP = d->baseMaxHP;
            }
            changed = 1;
            if (log) {
                ssLog("merge: partner %d joined the party (the other game's)", i);
            }
        }
        if (r->partyHPLevel[i] > d->HPLevel) {
            d->HPLevel = r->partyHPLevel[i];
            d->baseMaxHP = r->partyBaseMaxHP[i];
            changed = 1;
        }
        if (r->partyAttack[i] > d->attackLevel) {
            d->attackLevel = r->partyAttack[i], changed = 1;
        }
        if (r->partyTech[i] > d->techLevel) {
            d->techLevel = r->partyTech[i], changed = 1;
        }
    }
    if (changed) {
        pouchReviseMarioParam();
        pouchRevisePartyParam();
        if (log) {
            ssLog("merge: stats now level %d, SP max %d, jump %d hammer %d", pd->level, pd->maximumSP, pd->jumpLevel,
                  pd->hammerLevel);
        }
    }
}

/* the whole progress, merged (a new session): union of flags, the higher of
   each word, the more of each item, the higher of each count */
static void mergeSnapshot(const Progress* r) {
    PouchData* pd = pouchGetPtr();
    Progress mine;
    int i, l, id;
    unsigned flags = 0, words = 0, items = 0;
    readProgress(&mine);
    for (i = 0; i < 0x100; i++) {
        const uint32_t theirs = r->gswf[i] & sharedFlagBits(i);
        if ((gp->gswf[i] | theirs) != gp->gswf[i]) {
            flags += (unsigned)__builtin_popcount(theirs & ~gp->gswf[i]);
            gp->gswf[i] |= theirs;
        }
    }
    for (i = 1; i < 0x800; i++) {
        if (r->gsw[i] > gp->gsw[i] && !notTakenWord(i)) {
            gp->gsw[i] = r->gsw[i];
            words++;
        }
    }
    if (r->gsw0 > gp->gsw0) {
        ssLog("merge: story %d -> %d (the other game's is further)", gp->gsw0, r->gsw0);
        gp->gsw0 = r->gsw0;
    }
    if (!memcmp(r->area, mine.area, 4)) {
        for (i = 0; i < 0x10; i++) {
            gp->lswf[i] |= r->lswf[i];
        }
        for (i = 0; i < 0x400; i++) {
            if (r->lsw[i] > gp->lsw[i]) {
                gp->lsw[i] = r->lsw[i];
            }
        }
    }
    for (l = 0; l < LISTS; l++) {
        for (id = 1; id < IDS; id++) {
            int n;
            for (n = mine.count[l][id]; n < r->count[l][id] && addItem(l, id); n++) {
                items++;
            }
        }
    }
    if (r->coins > pd->coins) {
        pd->coins = r->coins;
    }
    if (r->starPieces > pd->starPieceCount) {
        pd->starPieceCount = r->starPieces;
    }
    if (r->shines > pd->shineSpriteCount) {
        pd->shineSpriteCount = r->shines;
    }
    if (ssNetIsHost() && (pd->coins != mine.coins || pd->starPieceCount != mine.starPieces ||
                          pd->shineSpriteCount != mine.shines)) {
        sCountsAbs = 1; /* (a guest's higher counts taken: every guest gets them, not the older ones) */
    }
    applyStats(&r->stats, 1, peerParty(&r->stats, 0));
    G.merges++;
    ssLog("merge: joined the other game's progress: +%u flags, +%u words, +%u items, story %d, coins %d", flags, words,
          items, gp->gsw0, pd->coins);
}

static int rd16(const uint8_t* p) {
    int16_t v;
    memcpy(&v, p, 2);
    return v;
}

static uint32_t rd32(const uint8_t* p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}

static void ownDiffsOut(void);

/* another area's LSWF/LSW change (p: its area, 4 bytes, then the words): held for when this game comes there
   (sAreaHeld; a newer area's replaces it) */
static void holdAreaWords(int type, const uint8_t* p, size_t n) {
    size_t at;
    if (!sAreaHeld.any || memcmp(sAreaHeld.area, p, 3) != 0 || G.frame - sAreaHeld.at >= AREA_HELD_FRAMES) {
        memset(&sAreaHeld, 0, sizeof(sAreaHeld));
        memcpy(sAreaHeld.area, p, 3);
    }
    sAreaHeld.any = 1;
    sAreaHeld.at = G.frame;
    if (type == SS_R_LSWF) {
        for (at = 4; at + 10 <= n; at += 10) {
            const int w = rd16(p + at) & 0xF;
            const uint32_t set = rd32(p + at + 2), clr = rd32(p + at + 6);
            sAreaHeld.set[w] = (sAreaHeld.set[w] | set) & ~clr;
            sAreaHeld.clr[w] = (sAreaHeld.clr[w] | clr) & ~set;
        }
    } else {
        for (at = 4; at + 3 <= n; at += 3) {
            const int i = (int)((uint16_t)rd16(p + at)) & 0x3FF;
            sAreaHeld.lsw[i] = p[at + 2];
            sAreaHeld.lswHas[i >> 3] |= (uint8_t)(1u << (i & 7));
        }
    }
}

/* this game just came into area a (its words reset): another player's changes there, held, taken now */
static void takeHeldAreaWords(const char a[4]) {
    unsigned shown = 0;
    int i;
    if (!sAreaHeld.any || a[0] == 0) {
        return;
    }
    if (G.frame - sAreaHeld.at >= AREA_HELD_FRAMES) {
        sAreaHeld.any = 0;
        return;
    }
    if (memcmp(sAreaHeld.area, a, 3) != 0) {
        return; /* (another area still: kept for its time, this may be on the way) */
    }
    sAreaHeld.any = 0;
    for (i = 0; i < 0x10; i++) {
        if (sAreaHeld.set[i] | sAreaHeld.clr[i]) {
            gp->lswf[i] = (gp->lswf[i] | sAreaHeld.set[i]) & ~sAreaHeld.clr[i];
            G.shadow.lswf[i] = gp->lswf[i];
            G.applied++;
            if (logEach(&shown)) {
                ssLog("merge: LSWF word %d set %08x clear %08x (area %.3s, held until this game came here)", i,
                      sAreaHeld.set[i], sAreaHeld.clr[i], a);
            }
        }
    }
    for (i = 0; i < 0x400; i++) {
        if (sAreaHeld.lswHas[i >> 3] & (1u << (i & 7))) {
            gp->lsw[i] = G.shadow.lsw[i] = sAreaHeld.lsw[i];
            G.applied++;
            if (logEach(&shown)) {
                ssLog("merge: LSW(%d) = %d (area %.3s, held until this game came here)", i, sAreaHeld.lsw[i], a);
            }
        }
    }
    logMore(shown, "held area words");
}

static void applyRel(int type, const uint8_t* p, size_t n) {
    PouchData* pd = gp != NULL ? pouchGetPtr() : NULL;
    size_t at;
    unsigned shown = 0;
    char myArea[4];
    if (gp == NULL || !G.baseline) {
        return; /* (no file yet: a new session's merge comes with the file) */
    }
    area(gp->currentMapName, myArea);
    switch (type) {
        case SS_R_SNAPSHOT:
            if (n >= sizeof(Progress)) {
                static Progress sIn; /* (the payload sits at any offset: copied out, then checked) */
                memcpy(&sIn, p, sizeof(sIn));
                if (ssNetIsHost() && coopTogether() && !portStateSyncCoopGuest()) {
                    /* (nothing taken, so the shadow stays: rebased here, this frame's own changes not yet sent (an
                       item given as the guest's progress came) were never sent, and the guest drifted until the
                       next whole progress: online_host_gone_back under load) */
                    ssLog("merge: a guest's whole progress: not taken (playing together: the host's world counts)");
                    return;
                }
                /* (this game's own changes not yet sent go out first: the rebase below would swallow them, and
                   the other game's merge was of this game's progress as it was before them) */
                ownDiffsOut();
                if (coopGuestRole()) {
                    takeSnapshot(&sIn); /* (playing together: the host's world, whole; linked or not this moment) */
                } else if (fileKindRefused(&sIn)) {
                    return; /* (another kind of file: nothing of it taken; the session refused it, fileRefusalFrame) */
                } else {
                    progressCheck(&sIn, "the other game's progress");
                    mergeSnapshot(&sIn);
                }
                readProgress(&G.shadow);
            }
            return;
        case SS_R_GSWF:
            for (at = 0, shown = 0; at + 10 <= n; at += 10) {
                const int w = rd16(p + at) & 0xFF;
                const uint32_t set = rd32(p + at + 2) & sharedFlagBits(w), clr = rd32(p + at + 6) & sharedFlagBits(w);
                gp->gswf[w] = (gp->gswf[w] | set) & ~clr;
                G.shadow.gswf[w] = (G.shadow.gswf[w] | set) & ~clr;
                G.applied++;
                if (logEach(&shown)) {
                    ssLog("merge: GSWF word %d set %08x clear %08x -> %08x", w, set, clr, gp->gswf[w]);
                }
            }
            logMore(shown, "GSWF words");
            return;
        case SS_R_GSW:
            for (at = 0, shown = 0; at + 3 <= n; at += 3) {
                const int i = (int)((uint16_t)rd16(p + at)) & 0x7FF;
                if (notTakenWord(i)) {
                    continue; /* (each player's own; on the host, the file's kind) */
                }
                gp->gsw[i] = G.shadow.gsw[i] = p[at + 2];
                G.applied++;
                if (logEach(&shown)) {
                    ssLog("merge: GSW(%d) = %d", i, p[at + 2]);
                }
            }
            logMore(shown, "GSW words");
            return;
        case SS_R_GSW0:
            if (n >= 4) {
                const int32_t v = (int32_t)rd32(p) > STORY_STG9_END_ROGUEPORT ? STORY_STG9_END_ROGUEPORT : (int32_t)rd32(p);
                if (v > gp->gsw0) {
                    ssLog("merge: story GSW(0) %d -> %d", gp->gsw0, v);
                    gp->gsw0 = v;
                }
                G.shadow.gsw0 = gp->gsw0;
                G.applied++;
            }
            return;
        case SS_R_LSWF:
        case SS_R_LSW:
            if (n < 5) {
                return;
            }
            if (memcmp(p, myArea, 3) != 0) {
                holdAreaWords(type, p, n); /* (another area's: for when this game comes there) */
                return;
            }
            if (type == SS_R_LSWF) {
                for (at = 4, shown = 0; at + 10 <= n; at += 10) {
                    const int w = rd16(p + at) & 0xF;
                    const uint32_t set = rd32(p + at + 2), clr = rd32(p + at + 6);
                    gp->lswf[w] = (gp->lswf[w] | set) & ~clr;
                    G.shadow.lswf[w] = (G.shadow.lswf[w] | set) & ~clr;
                    G.applied++;
                    if (logEach(&shown)) {
                        ssLog("merge: LSWF word %d set %08x clear %08x (area %.3s)", w, set, clr, myArea);
                    }
                }
                logMore(shown, "LSWF words");
            } else {
                for (at = 4, shown = 0; at + 3 <= n; at += 3) {
                    const int i = (int)((uint16_t)rd16(p + at)) & 0x3FF;
                    gp->lsw[i] = G.shadow.lsw[i] = p[at + 2];
                    G.applied++;
                    if (logEach(&shown)) {
                        ssLog("merge: LSW(%d) = %d (area %.3s)", i, p[at + 2], myArea);
                    }
                }
                logMore(shown, "LSW words");
            }
            return;
        case SS_R_ITEMS:
            for (at = 0, shown = 0; at + 4 <= n; at += 4) {
                const int l = p[at] & 3, id = rd16(p + at + 1), d = (int8_t)p[at + 3];
                int k;
                if (!itemOk(l, id)) {
                    if (logEach(&shown)) {
                        ssLog("merge: item %d isn't one of list %d's: not taken", id, l);
                    }
                    continue;
                }
                for (k = 0; k < d && addItem(l, id); k++) {
                }
                for (k = 0; k < -d && removeItem(l, id); k++) {
                }
                G.applied++;
                if (logEach(&shown)) {
                    ssLog("merge: item %d %+d (list %d)", id, d, l);
                }
            }
            logMore(shown, "items");
            readProgress(&G.scratch);
            memcpy(G.shadow.count, G.scratch.count, sizeof(G.shadow.count)); /* (what was added or taken) */
            return;
        case SS_R_COUNTS:
            if (n >= 6) {
                int c = pd->coins + rd16(p), s = pd->starPieceCount + rd16(p + 2), h = pd->shineSpriteCount + rd16(p + 4);
                pd->coins = (s16)(c < 0 ? 0 : c > portCoinCap() ? portCoinCap() : c); /* (Coins up to 9,999: the host's setting) */
                pd->starPieceCount = (s16)clampTo(s, 0, 999); /* (as COUNTS_ABS: never past an s16) */
                pd->shineSpriteCount = (s16)clampTo(h, 0, 999);
                G.shadow.coins = pd->coins;
                G.shadow.starPieces = pd->starPieceCount;
                G.shadow.shines = pd->shineSpriteCount;
                G.applied++;
                ssLog("merge: coins %+d -> %d, star pieces %+d, shines %+d", rd16(p), pd->coins, rd16(p + 2),
                      rd16(p + 4));
                if (ssNetIsHost()) {
                    sCountsAbs = 1; /* (the guests get the host's counts as they now are) */
                }
            }
            return;
        case SS_R_COUNTS_ABS:
            if (n >= 10 && !ssNetIsHost()) {
                const int c = clampTo(rd16(p), 0, 9999), s = clampTo(rd16(p + 2), 0, 999), h = clampTo(rd16(p + 4), 0, 999);
                const uint32_t seq = rd32(p + 6);
                if (sAbsAny && (sRelGen < sAbsGen || (sRelGen == sAbsGen && (int32_t)(seq - sAbsSeq) <= 0))) {
                    ssLog("merge: the host's counts %u (session %u): older than the last taken (%u, session %u): not taken",
                          seq, sRelGen, sAbsSeq, sAbsGen);
                    return;
                }
                sAbsAny = 1;
                sAbsGen = sRelGen;
                sAbsSeq = seq;
                if (c != pd->coins || s != pd->starPieceCount || h != pd->shineSpriteCount) {
                    ssLog("merge: the host's counts: coins %d -> %d, star pieces %d -> %d, shines %d -> %d", pd->coins,
                          c, pd->starPieceCount, s, pd->shineSpriteCount, h);
                }
                pd->coins = (s16)c;
                pd->starPieceCount = (s16)s;
                pd->shineSpriteCount = (s16)h;
                G.shadow.coins = pd->coins;
                G.shadow.starPieces = pd->starPieceCount;
                G.shadow.shines = pd->shineSpriteCount;
            }
            return;
        case SS_R_STATS:
            if (n >= sizeof(Stats)) {
                Stats st; /* (copied out of the payload's odd offset, then kept to the game's ranges) */
                memcpy(&st, p, sizeof(st));
                statsClamp(&st);
                applyStats(&st, 1, peerParty(&st, 1));
                readStats(pd, &G.shadow.stats);
                G.applied++;
            }
            return;
        case SS_R_DIGEST:
            if (n >= sizeof(DigestMsg)) {
                DigestMsg mine, theirs;
                char what[64];
                int areaSame = 1, comparable;
                memcpy(&theirs, p, sizeof(theirs));
                readProgress(&G.scratch);
                digestAll(&G.scratch, &mine);
                /* (the area's own: a co-op guest's alone, in the host's area: the host's world. Each player free
                   enters an area with its flags new, as the game does, never merged) */
                if (portStateSyncCoopGuest() && !memcmp(mine.areaName, theirs.areaName, 4)) {
                    areaSame = mine.area == theirs.area;
                }
                ssLog("digest: story %s (%016llx/%016llx), pouch %s, stats %s, area %s", mine.story == theirs.story ?
                      "same" : "differs", (unsigned long long)mine.story, (unsigned long long)theirs.story,
                      mine.pouch == theirs.pouch ? "same" : "differs", mine.stats == theirs.stats ? "same" : "differs",
                      areaSame ? "same" : "differs");
                snprintf(what, sizeof(what), "%s%s%s%s", mine.story != theirs.story ? " story" : "",
                         mine.pouch != theirs.pouch ? " pouch" : "", mine.stats != theirs.stats ? " stats" : "",
                         areaSame ? "" : " area");
                /* (one that waited here for a battle's end is from before the battle's changes crossed: older than
                   this game's progress now, never compared) */
                comparable = (theirs.flags & DIGEST_SETTLED) && progressSettled() && !sFlushing;
                if (comparable && sRelFrom >= 1 && sRelFrom <= SS_PLAYERS &&
                    !ssNetRelAcked(sRelFrom, sProgressMark[sRelFrom])) {
                    /* (this game's own change still on its way to them: their digest may be from before it, so it
                       differs for that alone. Over a slow link two in a row called it a drift, the whole progress
                       taken back over this game's own change: online_coop_word_crossing at 1.5 s each way) */
                    comparable = 0;
                }
                /* (a guest: the host's again, or merged both ways, if the same part differs twice in a row) */
                coopDigest(!comparable ? -1
                                       : (mine.story != theirs.story ? 1 : 0) | (mine.pouch != theirs.pouch ? 2 : 0) |
                                             (mine.stats != theirs.stats ? 4 : 0) | (areaSame ? 0 : 8),
                           what[0] ? what + 1 : "nothing");
            }
            return;
        default:
            break;
    }
}

/* ---- this game's changes out ---- */

/* a change to every other player (but G.except: a new session's, whose merge has it) */
static void diffOut(int type, const void* p, size_t n) {
    int q;
    if (G.except == 0) {
        ssNetSendRel(type, p, n);
    } else {
        for (q = 1; q <= SS_PLAYERS; q++) {
            if (q != G.except && q != ssNetMe()) {
                ssNetSendRelTo(q, type, p, n);
            }
        }
    }
    for (q = 1; q <= SS_PLAYERS; q++) {
        sProgressMark[q] = ssNetRelMark(q); /* (a digest made before they took it isn't compared: SS_R_DIGEST) */
    }
}

static void sendDiffs(void) {
    Progress* now = &G.scratch;
    uint8_t buf[4096];
    size_t n;
    int i, l, id;
    char myArea[4];
    if (worldHost()) {
        worldOut(); /* (playing together: the host's world, absolute, with its revision: statesync_world_pc.inc) */
        return;
    }
    if (worldGuest()) {
        readProgress(&G.shadow); /* (playing together a guest sends no progress: its game shows the host's) */
        return;
    }
    readProgress(now);
    area(gp->currentMapName, myArea);
    if (sStoryQuietUntil != 0 && G.frame < sStoryQuietUntil) {
        /* (a co-op guest's script past a fight it left to the host, ssProgressQuiet: its story here isn't sent, the
           host's comes; the pouch's changes still go) */
        memcpy(G.shadow.gswf, now->gswf, sizeof(now->gswf));
        for (i = 0; i < 0x800; i++) {
            if (!(hostWord(i) && coopGuestRole())) {
                G.shadow.gsw[i] = now->gsw[i]; /* (a host's word still put back below, as last taken) */
            }
        }
        G.shadow.gsw0 = now->gsw0;
        memcpy(G.shadow.lswf, now->lswf, sizeof(now->lswf));
        memcpy(G.shadow.lsw, now->lsw, sizeof(now->lsw));
    } else {
        sStoryQuietUntil = 0;
    }
    /* GSWF */
    n = 0;
    for (i = 0; i < 0x100; i++) {
        if (((now->gswf[i] ^ G.shadow.gswf[i]) & sharedFlagBits(i)) != 0 && n + 10 <= sizeof(buf)) {
            const uint16_t w = (uint16_t)i;
            const uint32_t set = now->gswf[i] & ~G.shadow.gswf[i] & sharedFlagBits(i),
                           clr = G.shadow.gswf[i] & ~now->gswf[i] & sharedFlagBits(i);
            memcpy(buf + n, &w, 2);
            memcpy(buf + n + 2, &set, 4);
            memcpy(buf + n + 6, &clr, 4);
            n += 10;
        }
    }
    if (n) {
        diffOut(SS_R_GSWF, buf, n);
        G.sentOps++;
    }
    /* GSW */
    n = 0;
    for (i = 1; i < 0x800; i++) {
        if (now->gsw[i] != G.shadow.gsw[i] && hostWord(i) && coopGuestRole()) {
            gp->gsw[i] = now->gsw[i] = G.shadow.gsw[i]; /* (the host's, hostWord) */
            continue;
        }
        if (now->gsw[i] != G.shadow.gsw[i] && !ownWord(i) && n + 3 <= sizeof(buf)) {
            const uint16_t w = (uint16_t)i;
            memcpy(buf + n, &w, 2);
            buf[n + 2] = now->gsw[i];
            n += 3;
        }
    }
    if (n) {
        diffOut(SS_R_GSW, buf, n);
        G.sentOps++;
    }
    if (now->gsw0 != G.shadow.gsw0) {
        diffOut(SS_R_GSW0, &now->gsw0, 4);
        G.sentOps++;
        ssLog("story GSW(0) %d -> %d here: sent", G.shadow.gsw0, now->gsw0);
    }
    /* the area's own: only within one area (a new area clears them, swReInit: not sent) */
    if (!memcmp(myArea, G.shadow.area, 4)) {
        n = 4;
        memcpy(buf, myArea, 4);
        for (i = 0; i < 0x10; i++) {
            if (now->lswf[i] != G.shadow.lswf[i]) {
                const uint16_t w = (uint16_t)i;
                const uint32_t set = now->lswf[i] & ~G.shadow.lswf[i], clr = G.shadow.lswf[i] & ~now->lswf[i];
                memcpy(buf + n, &w, 2);
                memcpy(buf + n + 2, &set, 4);
                memcpy(buf + n + 6, &clr, 4);
                n += 10;
            }
        }
        if (n > 4) {
            diffOut(SS_R_LSWF, buf, n);
            G.sentOps++;
        }
        n = 4;
        for (i = 0; i < 0x400; i++) {
            if (now->lsw[i] != G.shadow.lsw[i] && n + 3 <= sizeof(buf)) {
                const uint16_t w = (uint16_t)i;
                memcpy(buf + n, &w, 2);
                buf[n + 2] = now->lsw[i];
                n += 3;
            }
        }
        if (n > 4) {
            diffOut(SS_R_LSW, buf, n);
            G.sentOps++;
        }
    }
    /* the pouch's lists */
    n = 0;
    for (l = 0; l < LISTS; l++) {
        for (id = 1; id < IDS; id++) {
            const int d = (int)now->count[l][id] - (int)G.shadow.count[l][id];
            if (d != 0 && n + 4 <= sizeof(buf)) {
                const int16_t v = (int16_t)id;
                buf[n] = (uint8_t)l;
                memcpy(buf + n + 1, &v, 2);
                buf[n + 3] = (uint8_t)(int8_t)d;
                n += 4;
                ssLog("item %d %+d here (list %d): sent", id, d, l);
            }
        }
    }
    if (n) {
        diffOut(SS_R_ITEMS, buf, n);
        G.sentOps++;
    }
    if (now->coins != G.shadow.coins || now->starPieces != G.shadow.starPieces || now->shines != G.shadow.shines) {
        int16_t d[3];
        d[0] = (int16_t)(now->coins - G.shadow.coins);
        d[1] = (int16_t)(now->starPieces - G.shadow.starPieces);
        d[2] = (int16_t)(now->shines - G.shadow.shines);
        diffOut(SS_R_COUNTS, d, sizeof(d));
        G.sentOps++;
        ssLog("coins %+d, star pieces %+d, shines %+d here: sent", d[0], d[1], d[2]);
    }
    if (memcmp(&now->stats, &G.shadow.stats, sizeof(Stats)) != 0) {
        diffOut(SS_R_STATS, &now->stats, sizeof(Stats));
        G.sentOps++;
    }
    G.shadow = *now;
}

/* this game's own changes may go out as deltas now (a file's game, in the field or a battle of its own, no
   shared one, no mode's lent loadout) */
static int ownDiffsOk(void) {
    return gp != NULL && G.baseline && (G.seq == SEQ_GAME || G.seq == SEQ_BATTLE || G.seq == SEQ_MAP_CHANGE) &&
           !ssBattleBusy() && !modeHold();
}

/* a new area: its own flags start again (swReInit); not a change to send */
static void ownDiffsArea(void) {
    char myArea[4];
    if (worldHost()) {
        return; /* (playing together the new area goes out as one of the world's ops, W_AREA, its flags whole) */
    }
    area(gp->currentMapName, myArea);
    if (memcmp(myArea, G.shadow.area, 4) != 0) {
        memcpy(G.shadow.lswf, gp->lswf, sizeof(G.shadow.lswf));
        memcpy(G.shadow.lsw, gp->lsw, sizeof(G.shadow.lsw));
        memcpy(G.shadow.area, myArea, 4);
        takeHeldAreaWords(myArea); /* (another player's changes here, made before this game came) */
    }
}

/* before the shadow is rebased on a whole progress taken: this game's changes not yet sent, out first (the
   frame's own sendDiffs would have sent them at its end; the rebase swallowed them, and the other games never
   had them until a drift check's whole merge) */
static void ownDiffsOut(void) {
    if (ownDiffsOk() && ssNetConnected() && !G.watch) {
        ownDiffsArea();
        sendDiffs();
    }
}

/* the whole progress to a player (SS_ALL: every one) */
static void sendSnapshot(int to) {
    if (modeHold()) {
        /* (a versus fight's, a raid's or a mode's lent loadout isn't anyone's progress: a guest's ask for the
           host's again, a session's merge, wait for the file's own back) */
        G.snapOwed |= 1u << (to >= 1 && to <= SS_PLAYERS ? to : 0);
        if (to == SS_ALL) {
            ssLog("the whole progress for every player held: a mode's under way (sent when it's over)");
        } else {
            ssLog("the whole progress for player %d held: a mode's under way (sent when it's over)", to);
        }
        return;
    }
    if (ssNetIsHost() && getenv("TTYD_SYNC_NO_SNAPSHOT") != NULL) {
        /* (tests: a host whose progress never comes, so a guest's join stops at that step and says so) */
        if (to == SS_ALL) {
            ssLog("test: the whole progress for every player not sent");
        } else {
            ssLog("test: the whole progress for player %d not sent", to);
        }
        return;
    }
    if (worldHost()) {
        worldSnapshot(to); /* (playing together: the host's whole world at its revision) */
        return;
    }
    if (worldGuest()) {
        worldHello(); /* (a guest playing together has no progress of its own to give: what its mirror holds) */
        return;
    }
    readProgress(&G.scratch);
    ssNetSendRelTo(to, SS_R_SNAPSHOT, &G.scratch, sizeof(Progress));
    if (to == SS_ALL) {
        ssLog("sent the whole progress for the merge (story %d)", G.scratch.gsw0);
    } else {
        ssLog("sent the whole progress to player %d for the merge (story %d)", to, G.scratch.gsw0);
    }
}

/* a map's name from another game, fit to warp to or to load: a name of this game's world (letters, digits and
   '_' within cap; one mapDataPtr finds: a name it doesn't know would load nothing) */
int ssMapNameOk(const char* s, size_t cap) {
    char name[32];
    size_t i;
    for (i = 0; i < cap && s[i] != 0; i++) {
        const char c = s[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) {
            return 0;
        }
    }
    if (i == 0 || i >= cap || i >= sizeof(name)) {
        return 0;
    }
    memcpy(name, s, i);
    name[i] = 0;
    return mapDataPtr(name) != NULL;
}

static void lookForget(int player); /* statesync_modes_pc.inc: their Wardrobe colours */
static void lookSession(int player, int fresh);
static void lookForgetAll(void);
static void forgetPlayer(int p) {
    if (p >= 1 && p <= SS_PLAYERS) {
        G.pl[p].count = 0;
        G.pl[p].offsetSet = 0;
    }
}

static void joinMenuBegin(int player);
/* a guest: the host's session count for player number q (its PLAYER word, its roster): a new one (another device
   in that number now, its clock its own) forgets what this game had of that number's, else its words could all
   seem older */
static void epochHeard(int q, uint32_t epoch) {
    if (q < 2 || q > SS_PLAYERS || q == ssNetMe() || epoch == G.sessEpoch[q]) {
        return;
    }
    if (G.sessEpoch[q] != 0) {
        ssLog("peer: player %d's session is new (the host's count %u -> %u): their words start again", q,
              G.sessEpoch[q], epoch);
    }
    G.pl[q].renewed = G.sessEpoch[q] != 0;
    G.sessEpoch[q] = epoch;
    forgetPlayer(q);
    lookForget(q); /* (another game in that number: its Wardrobe colours are its own to say) */
}

/* the roster (SS_R_ROSTER): who's in the room, by number, with their session count and name: the host's, to a
   new player at once and to everyone on any change, so a name is known before that player's first word comes
   through the host (it took seconds, and a player there a moment never had one) */
typedef struct RosterEntry {
    uint8_t player, in;
    uint16_t day; /* the host's entry: its day (portLockstepDay), the guests' daily content's day too */
    uint32_t epoch;
    char name[SS_NAME];
} RosterEntry;
static void rosterSend(int to);
static void rosterRel(int from, const uint8_t* p, size_t n);

static void worldSessionNew(void);
static int worldShadowOwned(void);

void ssOnSession(int player, int fresh) {
    PO.haveSent = 0; /* (a session, new or again: this game's place to it at once, never held as the same) */
    PO.havePrev = 0;
    if (fresh && !ssNetIsHost() && player == 1) {
        worldSessionNew(); /* (the host's deltas from before it are gone: its whole world comes again) */
    }
    ssBattleSession(player, fresh);
    coopSession(player, fresh);
    resyncSession(player, fresh);
    lookSession(player, fresh);
    joinMenuBegin(player);
    if (fresh) {
        coopAwayForget(player); /* (a game started again never says it's back: it is) */
        forgetPlayer(player);
        if (ssNetIsHost() && player >= 1 && player <= SS_PLAYERS) {
            G.sessEpoch[player]++; /* (the guests hear it in the roster and this game's words: they forget that number's) */
            rosterSend(player);    /* (the new one: every name now; the others get it at the frame's look, rosterFrame) */
        } else if (!ssNetIsHost()) {
            sHostGen++; /* (a new session with the host: its counts' sequence starts again) */
        }
        ssRoomHeldSend(); /* (the defeat records this game keeps: the new one's, and the others', told again) */
        if (G.baseline) {
            /* this game's changes not sent yet go to the others first (the new one's merge has them);
               (in a shared battle the diffs wait: the new one's merge takes them twice then) */
            /* (not while a mode holds the progress: the pouch is a lent loadout then, and its difference
               from the file's own would go out as gains; the shadow is rebased when the mode ends) */
            if (ssNetIsHost() && !ssBattleBusy() && gp != NULL && G.seq == SEQ_GAME && !modeHold()) {
                G.except = player;
                sendDiffs();
                G.except = 0;
            }
            if (!G.watch && !worldHost()) {
                sendSnapshot(player); /* (a watcher's progress isn't anyone's, nor a co-op guest's) */
            } else if (G.watch && player == 1 && coopTogether()) {
                worldHello(); /* (a watcher with its file already: the host's whole world, or the deltas it missed) */
            }
            /* (playing together the host waits for the guest's word on what its mirror holds, SS_R_WHAVE, or its
               own file at its join: the deltas it missed, or the whole world; statesync_world_pc.inc) */
            if (!modeHold() && !worldShadowOwned()) {
                readProgress(&G.shadow); /* (what changed while apart is in the merge, not sent again) */
            }
        }
    } else if (player >= 1 && player <= SS_PLAYERS && !coopTogether()) {
        /* a session resumed, each their own game: the two progresses merged again both ways, as a
           new session's are. While the link was down a whole progress taken here (a merge kept for after a battle)
           rebased the shadow over this game's own change, which couldn't go out (ownDiffsOut: not connected); the
           resumed link's backlog never had it and the digests called it a drift at the next two. Done at the next free frame
           (resumeMergeFrame); playing together the guest's auto resync takes the host's world instead */
        sResumeMerge |= 1u << player;
    }
}

/* the resumed sessions' merges (ssOnSession): once this game's own changes may go out, those first (to everyone:
   the merge below must not count them again), then its whole progress to that player; their digests are compared
   only once they've taken it (sProgressMark). Their game does the same, so both end the same */
static void resumeMergeFrame(void) {
    int p;
    if (sResumeMerge == 0) {
        return;
    }
    if (coopTogether() || G.watch) {
        sResumeMerge = 0; /* (playing together: the auto resync's; a watcher's progress isn't anyone's) */
        return;
    }
    if (!G.baseline || !ownDiffsOk() || G.seq != SEQ_GAME || !ssNetConnected()) {
        return; /* (no file, a battle or a mode: when it's over) */
    }
    ownDiffsArea();
    sendDiffs();
    for (p = 1; p <= SS_PLAYERS; p++) {
        if ((sResumeMerge & (1u << p)) && ssNetLinked(p)) {
            sResumeMerge &= ~(1u << p);
            ssLog("net: session with player %d resumed: the progress merged again both ways", p);
            sendSnapshot(p);
            sProgressMark[p] = ssNetRelMark(p);
        } else if (!ssPlayerIn(p)) {
            sResumeMerge &= ~(1u << p);
        }
    }
}

/* what comes during a shared battle or scene, but for the battle: kept until it's over (both games
   must stay alike while it runs). Once anything waits, everything of these kinds after it waits behind it:
   they're taken in the order they came, never a newer one before an older (an older absolute word or count
   taken last would undo the newer). */
typedef struct Deferred {
    struct Deferred* next;
    int from;
    int type;
    unsigned gen; /* the session it came in (sHostGen) */
    size_t n;
    uint8_t data[1];
} Deferred;
static Deferred *sDeferHead, *sDeferTail;
static size_t sDeferBytes; /* (what's kept: a peer that floods one battle with messages can't take all the memory) */
#define DEFER_MAX (16u << 20)
static int sFlushing; /* flushDeferred is taking the queue's head: it isn't queued again behind itself */

static void deferRel(int from, int type, const uint8_t* p, size_t n) {
    Deferred* d;
    if (sDeferBytes + n > DEFER_MAX) {
        static int sSaid;
        if (!sSaid) {
            sSaid = 1;
            ssLog("over 16 MB of messages kept for after a battle: player %d's type %d and later ones left out", from,
                  type);
        }
        return;
    }
    d = (Deferred*)malloc(sizeof(Deferred) + n);
    if (d == NULL) {
        return;
    }
    if (gp != NULL && gp->inBattle && !ssBattleBusy() && type < SS_R_NPC_DEAD) {
        /* (said once for the first progress kept: a room's news kept before it doesn't hide it, as it did when
           the host's room came first under load, online_fuzz_rank_in_battle) */
        const Deferred* q = sDeferHead;
        while (q != NULL && q->type >= SS_R_NPC_DEAD) {
            q = q->next;
        }
        if (q == NULL) {
            ssLog("player %d's progress kept for after this game's own battle (type %d)", from, type);
        }
    }
    sDeferBytes += n;
    d->next = NULL;
    d->from = from;
    d->type = type;
    d->gen = sRelGen;
    d->n = n;
    memcpy(d->data, p, n);
    if (sDeferTail != NULL) {
        sDeferTail->next = d;
    } else {
        sDeferHead = d;
    }
    sDeferTail = d;
}

static void deferClear(void) {
    while (sDeferHead != NULL) {
        Deferred* d = sDeferHead;
        sDeferHead = d->next;
        free(d);
    }
    sDeferTail = NULL;
    sDeferBytes = 0;
}

/* a message of the kinds kept (the progress's, the room's) that can't be taken now: a shared battle or scene,
   a mode's lent loadout, a battle here (its pouch and the room are the battle's until it ends), no file's
   game yet (the progress's: its whole merge first) */
static int relMustWait(int type) {
    return ssBattleBusy() || modeHold() || (gp != NULL && gp->inBattle) || (type < SS_R_NPC_DEAD && !G.baseline);
}

static void takeRel(int from, int type, const uint8_t* p, size_t n);

static void flushDeferred(void) {
    const unsigned gen = sRelGen;
    while (sDeferHead != NULL && !relMustWait(sDeferHead->type)) {
        Deferred* d = sDeferHead;
        sDeferHead = d->next;
        if (sDeferHead == NULL) {
            sDeferTail = NULL;
        }
        sDeferBytes -= d->n;
        sFlushing = 1;
        sRelGen = d->gen;
        takeRel(d->from, d->type, d->data, d->n);
        sFlushing = 0;
        free(d);
    }
    sRelGen = gen;
}

void ssProgressRebase(void) {
    /* (the world's host: its shadow is the world as sent, changed by worldOut alone; a rebase would keep a change
       from every guest's mirror, and the next delta's hash would differ: statesync_world_pc.inc) */
    if (G.baseline && gp != NULL && !worldShadowOwned()) {
        uint8_t kept[0x800];
        int i;
        memcpy(kept, G.shadow.gsw, sizeof(kept));
        readProgress(&G.shadow);
        for (i = 0; i < 0x800 && coopGuestRole(); i++) {
            if (hostWord(i)) {
                /* (the host's, as last taken: this game's copy of the host's scene set its own (the Puni counter's
                   0 in mri_03), and rebased on it the put-back in sendDiffs kept that 0: s51-010's DRIFT) */
                gp->gsw[i] = G.shadow.gsw[i] = kept[i];
            }
        }
    }
}

/* versus fights: with one player at a time; the host takes a guest's when it isn't sharing one with
   another. (A shared battle's and a scene's are any player's: statesync_battle_pc.c sorts them.) */
static int battleFrom(int from) {
    if (from == G.battlePeer) {
        return 1;
    }
    /* (not one out of this room while the one it's with is in it: pickBattlePeer keeps that one, and the two took
       turns each frame or so, a guest back from a drop mid-fight replaying its steps: mp_online_goons_quiet3) */
    if (ssNetIsHost() && !ssBattleBusy() && !(G.battlePeer >= 2 && hereIn(G.battlePeer) && !hereIn(from))) {
        ssLog("battle: now with player %d (was %d)", from, G.battlePeer);
        G.battlePeer = from;
        return 1;
    }
    return 0;
}

static void takeRel(int from, int type, const uint8_t* p, size_t n) {
    if (type == SS_R_COOP) {
        coopRel(from, p, n);
        return;
    }
    if (type == SS_R_COOP_SAVE) {
        coopSaveRel(from, p, n);
        return;
    }
    if (type == SS_R_ROSTER) {
        rosterRel(from, p, n); /* (the host's word on who's in the room: never deferred) */
        return;
    }
    if (type == SS_R_COOP_ACT) {
        coopActRel(from, p, n); /* (a guest's field action, the host's answer: never deferred, never passed on) */
        return;
    }
    if (type == SS_R_PING) {
        coopPingRel(from, p, n); /* (an arrow: never deferred; the host passes a guest's on) */
        return;
    }
    if (type < SS_R_BATTLE && (relMustWait(type) || (sDeferHead != NULL && !sFlushing))) {
        /* (no file's game here yet: the other's progress waits for it, its whole merge first; a battle here,
           shared or this player's own: the progress and the room's news for the field after; something older
           waiting: this one behind it) */
        deferRel(from, type, p, n);
        return;
    }
    if (type == SS_R_WORLD) {
        worldRel(p, n);
    } else if (type == SS_R_WSNAP) {
        worldSnapRel(p, n);
    } else if (type == SS_R_WHAVE) {
        worldHaveRel(from, p, n);
    } else if (type == SS_R_DEAD_HELD) {
        ssRoomHeldRel(from, p, n); /* (whose list it is matters: statesync_room_pc.c) */
    } else if (type >= SS_R_NPC_DEAD && type < SS_R_BATTLE) {
        ssRoomRel(type, p, n);
    } else if (type >= SS_R_MODES && type < SS_R_MODES_END) {
        ssModesRel(from, type, p, n); /* (the party modes: statesync_modes_pc.c) */
    } else if (type == SS_R_BATTLE || type == SS_R_SETTINGS) {
        if (type == SS_R_BATTLE && ssNetIsHost() && !ssBattleBusy()) {
            (void)battleFrom(from); /* (the one a scene or a versus fight would be with) */
        }
        ssBattleRel(from, type, p, n);
    } else if (type == SS_R_SCENE) {
        ssBattleRel(from, type, p, n); /* (a scene pulls in every player: up to three pull this game) */
    } else if (type >= SS_R_BATTLE) {
        if (battleFrom(from)) {
            ssBattleRel(from, type, p, n);
        } else {
            ssLog("battle: player %d's message (type %d) while sharing with player %d: not taken", from, type,
                  G.battlePeer);
        }
    } else {
        sRelFrom = from;
        applyRel(type, p, n);
        sRelFrom = 0;
    }
}

/* the host: a guest's message the others need too, tagged with where it came from (urgent: a place whose
   player's state changed, at once in a room as its own player sent it) */
static void forward(int origin, int rel, int type, const uint8_t* p, size_t n, const char* map, int urgent) {
    uint8_t buf[2 + 65536];
    uint8_t* m = n + 2 <= sizeof(buf) ? buf : (uint8_t*)malloc(n + 2);
    int q;
    if (m == NULL) {
        return;
    }
    m[0] = (uint8_t)origin;
    m[1] = (uint8_t)type;
    memcpy(m + 2, p, n);
    for (q = 2; q <= SS_PLAYERS; q++) {
        if (q == origin) {
            continue;
        }
        if (rel) {
            ssNetSendRelTo(q, SS_R_FWD, m, n + 2);
        } else if (ssNetLinked(q) && (map == NULL || (G.pl[q].info.valid && !strncmp(G.pl[q].info.map, map, 16)))) {
            if (urgent) {
                ssNetSendToNow(q, SS_MSG_FWD, m, n + 2);
            } else {
                ssNetSendTo(q, SS_MSG_FWD, m, n + 2);
            }
        }
    }
    if (m != buf) {
        free(m);
    }
}

/* the reliable ones every game takes: the progress (the host is where they all meet), the rooms' */
/* (the host hand-off's words, statesync_modes_pc.inc's M_HANDOFF: between a guest and the host alone, never passed
   on: a guest's answer carries its relay ticket) */
#define SS_R_HANDOFF_WORD (SS_R_MODES + 6)
static int shared(int type) {
    return (type >= SS_R_SNAPSHOT && type <= SS_R_STATS) || (type >= SS_R_NPC_DEAD && type <= SS_R_DEAD_HELD) ||
           (type >= SS_R_MODES && type < SS_R_MODES_END && type != SS_R_HANDOFF_WORD);
}

/* the host: a guest's message for other players (to: by bit, player p 1 << (p - 1)): this game's
   taken here, the others' passed on tagged with its origin */
static void passOn(int origin, unsigned to, int type, const uint8_t* p, size_t n) {
    uint8_t buf[2 + 4096];
    uint8_t* m = n + 2 <= sizeof(buf) ? buf : (uint8_t*)malloc(n + 2);
    int q;
    if (m == NULL) {
        return;
    }
    m[0] = (uint8_t)origin;
    m[1] = (uint8_t)type;
    memcpy(m + 2, p, n);
    for (q = 2; q <= SS_PLAYERS; q++) {
        if ((to & (1u << (q - 1))) && q != origin) {
            ssNetSendRelTo(q, SS_R_FWD, m, n + 2);
        }
    }
    if (m != buf) {
        free(m);
    }
    if (to & 1u) {
        takeRel(origin, type, p, n);
    }
}

void ssBattleSendTo(unsigned mask, int type, const void* p, size_t n) {
    const int me = ssNetMe();
    int q;
    if (me >= 1 && me <= SS_PLAYERS) {
        mask &= ~(1u << (me - 1));
    }
    if (mask == 0) {
        return;
    }
    if (ssNetIsHost()) {
        for (q = 2; q <= SS_PLAYERS; q++) {
            if (mask & (1u << (q - 1))) {
                ssNetSendRelTo(q, type, p, n);
            }
        }
    } else if (mask == 1u) {
        ssNetSendRelTo(1, type, p, n); /* (the host's alone: as it is) */
    } else {
        /* (for other guests too: once to the host, which passes it on) */
        uint8_t buf[2 + 4096];
        uint8_t* m = n + 2 <= sizeof(buf) ? buf : (uint8_t*)malloc(n + 2);
        if (m == NULL) {
            return;
        }
        m[0] = (uint8_t)(0x80u | (mask & 0x0Fu));
        m[1] = (uint8_t)type;
        memcpy(m + 2, p, n);
        ssNetSendRelTo(1, SS_R_FWD, m, n + 2);
        if (m != buf) {
            free(m);
        }
    }
}

void ssOnRel(int from, int type, const uint8_t* p, size_t n) {
    sRelGen = sHostGen; /* (it came in this session: a queued one keeps its own) */
    if (type == SS_R_FWD) {
        if (ssNetIsHost() && from >= 2 && from <= SS_PLAYERS && n >= 2 && (p[0] & 0x80u)) {
            passOn(from, p[0] & 0x0Fu, p[1], p + 2, n - 2); /* (a guest's battle message for others) */
        } else if (!ssNetIsHost() && from == 1 && n >= 2 && p[0] >= 2 && p[0] <= SS_PLAYERS && p[0] != ssNetMe()) {
            takeRel(p[0], p[1], p + 2, n - 2);
        }
        return;
    }
    if (ssNetIsHost() && worldRefuse(from, type)) {
        return; /* (playing together: a guest's progress is never the world's) */
    }
    if (ssNetIsHost() && from >= 2 && shared(type) && !(type == SS_R_SNAPSHOT && coopTogether())) {
        forward(from, 1, type, p, n, NULL, 0);
    }
    takeRel(from, type, p, n);
    if (ssNetIsHost() && from >= 2 && (type == SS_R_GSWF || type == SS_R_GSW || type == SS_R_LSWF || type == SS_R_LSW)) {
        /* (and back to the guest it came from, the same words: the host's own older change to them may have
           crossed it on the way and put that guest's back, while the host took the guest's and, its shadow the
           same, never sent it again: s51-011, a guest's LSW(1) 1 where the host and the others had its own 2, an
           area DRIFT at nok_01. Taken again there it's the value it already has, or the crossing healed) */
        ssNetSendRelTo(from, type, p, n);
    }
}

/* ---- the players' places ---- */

static const char* poseModel(s32 pose) {
    if (pose < 0) {
        return "";
    }
    return animPoseGetAnimBaseDataPtr(pose)->fileName;
}

/* ---- the players' names and Lua mods ---- */

/* A name as it came (at most cap bytes, maybe not ended) as one this game shows: whole UTF-8
 * characters only, no control characters (C0, DEL, C1, the line and paragraph separators, the
 * direction overrides), no markup the game's text or the menus read (< > { }), no spaces at its
 * ends, at most size - 1 bytes. */
static void cleanName(const char* in, size_t cap, char* out, size_t size) {
    const unsigned char* p = (const unsigned char*)in;
    const unsigned char* end = p;
    size_t n = 0;
    while ((size_t)(end - p) < cap && *end != '\0') {
        end++;
    }
    while (p < end && n + 1 < size) {
        unsigned c = *p;
        int len = c < 0x80 ? 1 : (c & 0xE0) == 0xC0 ? 2 : (c & 0xF0) == 0xE0 ? 3 : (c & 0xF8) == 0xF0 ? 4 : 0;
        int k, ok = len > 0 && p + len <= end;
        for (k = 1; ok && k < len; k++) {
            ok = (p[k] & 0xC0) == 0x80;
        }
        if (!ok) {
            p++; /* (not UTF-8: left out) */
            continue;
        }
        if (len > 1) {
            c &= len == 2 ? 0x1F : len == 3 ? 0x0F : 0x07;
            for (k = 1; k < len; k++) {
                c = (c << 6) | (p[k] & 0x3F);
            }
        }
        if (!(c < 0x20 || c == 0x7F || (c >= 0x80 && c < 0xA0) || c == '<' || c == '>' || c == '{' || c == '}' ||
              c == 0x2028 || c == 0x2029 || (c >= 0x202A && c <= 0x202E) || (c >= 0x2066 && c <= 0x2069) ||
              (len == 2 && c < 0x80) || (len == 3 && c < 0x800) || (len == 4 && c < 0x10000) ||
              (c >= 0xD800 && c <= 0xDFFF) || c > 0x10FFFF || (c == ' ' && n == 0))) {
            if (n + (size_t)len + 1 > size) {
                break;
            }
            memcpy(out + n, p, (size_t)len);
            n += (size_t)len;
        }
        p += len;
    }
    while (n > 0 && out[n - 1] == ' ') {
        n--;
    }
    out[n] = '\0';
}

/* this game's player's name: the Online tab's "Your name" ($TTYD_SYNC_NAME: tests, the headless
   build), cleaned as the others' are */
static const char* ownName(void) {
    static char sName[SS_NAME];
    const char* name = getenv("TTYD_SYNC_NAME");
#ifdef TTYD_BACKEND_AURORA
    if (name == NULL) {
        name = portOnlineMenuName();
    }
#endif
    cleanName(name != NULL ? name : "", name != NULL ? 64 : 1, sName, sizeof(sName)); /* ("": its one byte) */
    return sName;
}

static const char* ownLua(void) {
#ifdef PORT_MODS
    return portLuaHash();
#else
    return "";
#endif
}

/* the host: the roster as it is now (entries by number, 1..SS_PLAYERS) */
static void rosterFill(RosterEntry r[SS_PLAYERS]) {
    int q;
    memset(r, 0, sizeof(RosterEntry) * SS_PLAYERS);
    for (q = 1; q <= SS_PLAYERS; q++) {
        RosterEntry* e = &r[q - 1];
        e->player = (uint8_t)q;
        e->in = (uint8_t)(q == 1 || ssNetLinked(q));
        e->epoch = G.sessEpoch[q];
        e->day = (uint16_t)(q == 1 ? portLockstepDay() : 0);
        snprintf(e->name, sizeof(e->name), "%s", q == 1 ? ownName() : e->in ? G.pl[q].name : "");
    }
}

static void rosterSend(int to) {
    RosterEntry r[SS_PLAYERS];
    if (!ssNetIsHost()) {
        return;
    }
    rosterFill(r);
    ssNetSendRelTo(to, SS_R_ROSTER, r, sizeof(r));
}

/* the host, each frame: the roster to everyone when anything in it changed (a player in or out, a new session, a
   name first heard or changed) */
static void rosterFrame(void) {
    RosterEntry r[SS_PLAYERS];
    unsigned long long h;
    if (!ssNetIsHost() || !ssNetConnected()) {
        return;
    }
    rosterFill(r);
    h = fnv(r, sizeof(r), 0xCBF29CE484222325ull);
    if (h != G.rosterHash) {
        G.rosterHash = h;
        ssNetSendRelTo(SS_ALL, SS_R_ROSTER, r, sizeof(r));
    }
}

/* a guest: the host's roster */
static void rosterRel(int from, const uint8_t* p, size_t n) {
    size_t at;
    int newcomer = 0;
    if (from != 1 || ssNetIsHost()) {
        return;
    }
    for (at = 0; at + sizeof(RosterEntry) <= n; at += sizeof(RosterEntry)) {
        RosterEntry e;
        Other* o;
        char name[SS_NAME];
        memcpy(&e, p + at, sizeof(e));
        if (e.player < 1 || e.player > SS_PLAYERS || e.player == ssNetMe()) {
            continue;
        }
        o = &G.pl[e.player];
        if (e.player != 1 && e.in && (!o->rosterIn || e.epoch != G.sessEpoch[e.player])) {
            newcomer = 1; /* (another guest in the room, or a new session in that number) */
        }
        if (e.player != 1) {
            epochHeard(e.player, e.epoch);
        } else if (e.day != 0 && e.day != portLockstepDayOverride) {
            /* (the host's day: the daily shop's shelves, the day's climb and puzzle the same in both games) */
            portLockstepDayOverride = e.day;
            ssLog("online: the host's day (%u) is this game's daily content's day", (unsigned)e.day);
        }
        o->rosterIn = e.in != 0;
        cleanName(e.name, sizeof(e.name), name, sizeof(name));
        if (o->rosterIn && name[0] != '\0' && strcmp(name, o->name) != 0) {
            snprintf(o->name, sizeof(o->name), "%s", name);
            ssLog("peer: player %d's name: \"%s\" (the host's roster)", e.player, name);
        }
    }
    if (newcomer) {
        ssRoomHeldSend(); /* (the defeat records this game keeps, for the new one: statesync_room_pc.c) */
    }
}

int ssPlayerIn(int p) {
    if (p < 1 || p > SS_PLAYERS || p == ssNetMe() || !ssNetConnected()) {
        return 0;
    }
    if (ssNetIsHost() || p == 1) {
        return ssNetLinked(p);
    }
    return G.pl[p].rosterIn;
}

/* the Playbill's title worn (statesync.h): an id is letters, digits, '.', '_' and '-' only; anything else, none */
static const char* (*sTitleOwn)(void);
static const char* (*sTitleName)(const char* id);

static void titleClean(const char* in, char* out, size_t size) {
    size_t i;
    out[0] = '\0';
    for (i = 0; in[i] != '\0'; i++) {
        const char c = in[i];
        if (i + 1 >= size || !((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                               c == '.' || c == '_' || c == '-')) {
            return;
        }
    }
    snprintf(out, size, "%s", in);
}

void portStateSyncTitleSource(const char* (*own)(void), const char* (*nameOf)(const char* id)) {
    sTitleOwn = own;
    sTitleName = nameOf;
}

const char* portStateSyncPlayerTitle(int player) {
    static char sOwn[SS_NAME];
    if (!G.on || player < 1 || player > SS_PLAYERS) {
        return "";
    }
    if (player == ssNetMe()) {
        titleClean(sTitleOwn != NULL ? sTitleOwn() : "", sOwn, sizeof(sOwn));
        return sOwn;
    }
    return G.pl[player].info.valid || G.pl[player].rosterIn ? G.pl[player].title : "";
}

const char* portStateSyncTitleOwn(void) {
    static char sOwn[SS_NAME];
    titleClean(sTitleOwn != NULL ? sTitleOwn() : "", sOwn, sizeof(sOwn));
    return sOwn;
}

const char* portStateSyncPlayerTitleShown(int player) {
    const char* id = portStateSyncPlayerTitle(player);
    const char* name = id[0] != '\0' && sTitleName != NULL ? sTitleName(id) : NULL;
    return name != NULL ? name : ""; /* (an id this game doesn't know, a newer game's: none) */
}

const char* portStateSyncPlayerName(int player) {
    if (!G.on || player < 1 || player > SS_PLAYERS) {
        return "";
    }
    if (player == ssNetMe()) {
        return ownName();
    }
    /* (kept while they're quiet: a shared battle's wait for them is when their messages stop) */
    return G.pl[player].info.valid || G.pl[player].rosterIn ? G.pl[player].name : "";
}

/* The release's font: Latin-1 on the US and EU releases, ASCII on the JP one (its font's
   Shift-JIS has no Latin-1); '?' for what it can't show (pause_online_aurora.c's gameText) */
void portStateSyncPlayerNameShown(int player, char* out, size_t size) {
    const unsigned char* p = (const unsigned char*)portStateSyncPlayerName(player);
    const unsigned char* end = p + strlen((const char*)p); /* (an end the analyzer can see) */
    const int jp = strcmp(PORT_GAME_ID, "G8MJ01") == 0;
    size_t n = 0;
    if (size == 0) {
        return;
    }
    if (portStreamerMode() && player != ssNetMe() && *p != '\0') {
        /* 0.6.0's streamer mode (port/include/port/online_social.h): another player's name never on screen */
        snprintf(out, size, portTrGame("Player %d"), player);
        return;
    }
    while (p < end && n + 1 < size) {
        unsigned c = *p++;
        if (c >= 0x80) {
            int more = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : 1;
            c &= more == 3 ? 0x07 : more == 2 ? 0x0F : 0x1F;
            for (; more > 0 && p < end && (*p & 0xC0) == 0x80; more--) {
                c = (c << 6) | (*p++ & 0x3F);
            }
        }
        if ((jp && (c >= 0x80 || c == '\\' || c == '`')) || c > 0xFF) {
            c = '?';
        }
        out[n++] = (char)c;
    }
    out[n] = '\0';
}

int portStateSyncLuaSame(void) {
    int p;
    if (!G.on) {
        return 1;
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        if (p != ssNetMe() && present(p) && strcmp(G.pl[p].lua, ownLua()) != 0) {
            return 0;
        }
    }
    return 1;
}

int portStateSyncAllTravel(void) {
    int p;
    if (!G.on) {
        return 1;
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        /* (every linked player, by their travel setting as last heard: one quiet a while, loading a room or a
           battle, was left out as gone by present()'s 2 s and fast travel went on for all while they had it off.
           Asked only apart, not playing together, where no seats are held) */
        const int linked = ssNetIsHost() || p == 1 ? ssNetLinked(p) : ssNetLinked(1);
        if (p != ssNetMe() && linked && G.pl[p].info.valid && !G.pl[p].info.watch && !G.pl[p].travel) {
            return 0;
        }
    }
    return 1;
}

/* ---- a room's diet (statesync_net_pc.c "a room's batches"): what this game's place costs the relay ---- */

/* two places the same, but for the clock and the room's frame count (motion 0: and but for where each
   character is, which way, its pose: the player's state alone). Every message is built from zeros, so its
   bytes compare whole */
static int playerSame(const PlayerMsg* a, const PlayerMsg* b, int motion) {
    static PlayerMsg sSameX, sSameY;
    int k;
    sSameX = *a;
    sSameY = *b;
    sSameX.ms = sSameY.ms = 0;
    sSameX.roomFrames = sSameY.roomFrames = 0;
    sSameX.sameMs = sSameY.sameMs = 0; /* (its wait, backing off: no change of the player's) */
    if (!motion) {
        PlayerMsg* m[2] = {&sSameX, &sSameY};
        int i;
        for (i = 0; i < 2; i++) {
            PlayerMsg* q = m[i];
            q->x = q->y = q->z = q->dir = 0.0f;
            q->px = q->py = q->pz = q->pdir = 0.0f;
            q->lx = q->ly = q->lz = q->ldir = 0.0f;
            memset(q->model, 0, sizeof(q->model));
            memset(q->anim, 0, sizeof(q->anim));
            memset(q->pmodel, 0, sizeof(q->pmodel));
            memset(q->panim, 0, sizeof(q->panim));
            memset(q->lmodel, 0, sizeof(q->lmodel));
            memset(q->lanim, 0, sizeof(q->lanim));
            for (k = 0; k < 2; k++) {
                q->hx[k] = q->hy[k] = q->hz[k] = q->hdir[k] = 0.0f;
                memset(q->hmodel[k], 0, sizeof(q->hmodel[k]));
                memset(q->hanim[k], 0, sizeof(q->hanim[k]));
            }
        }
    }
    return !memcmp(&sSameX, &sSameY, sizeof(sSameX));
}

/* two places alike but for where (the same room, models, moves, who's out): one can be carried on from the other */
static int drLook(const PlayerMsg* a, const PlayerMsg* b) {
    int k;
    if (strncmp(a->map, b->map, sizeof(a->map)) != 0 || strcmp(a->model, b->model) != 0 ||
        strcmp(a->anim, b->anim) != 0 || a->hasPartner != b->hasPartner || a->hasLuigi != b->hasLuigi) {
        return 0;
    }
    if (a->hasPartner && (strcmp(a->pmodel, b->pmodel) != 0 || strcmp(a->panim, b->panim) != 0)) {
        return 0;
    }
    if (a->hasLuigi && (strcmp(a->lmodel, b->lmodel) != 0 || strcmp(a->lanim, b->lanim) != 0)) {
        return 0;
    }
    for (k = 0; k < 2; k++) {
        if (a->hasHelper[k] != b->hasHelper[k] ||
            (a->hasHelper[k] && (strcmp(a->hmodel[k], b->hmodel[k]) != 0 || strcmp(a->hanim[k], b->hanim[k]) != 0))) {
            return 0;
        }
    }
    return 1;
}

/* Where a player is drawn at time at (their clock) from their places a (the one before) and b (the newest, at or
   before at): 1 and *t (from a, b at 1) when b is carried on along a to b ("places between places", above), else 0
   (drawn at b). The sender's own test (drFits) and every game's ghost (placeSpan) take it from here alike */
static int drCarry(const PlayerMsg* a, const PlayerMsg* b, long long at, float* t) {
    const long long span = (long long)b->ms - (long long)a->ms;
    long long past = at - (long long)b->ms;
    if (span <= 0 || span > 60000 || past <= 0 || !drLook(a, b)) {
        return 0;
    }
    if (past > DR_CARRY_MS) {
        past = DR_CARRY_MS;
    }
    *t = (float)(span + past) / (float)span;
    return 1;
}

/* the two of player p's places around target, as interpolate() draws them: *a and *b (b == a: a alone) and *t,
   carried on past the newest (drCarry); 0 with none */
static int placeSpan(const Other* o, long long target, const PlayerMsg** pa, const PlayerMsg** pb, float* pt) {
    const PlayerMsg *a = NULL, *b = NULL;
    float t = 0.0f;
    int i;
    for (i = 0; i < o->count; i++) {
        const PlayerMsg* s = &o->s[(o->head + SAMPLES - o->count + i) % SAMPLES];
        if ((long long)s->ms <= target) {
            a = s;
        } else {
            b = s;
            break;
        }
    }
    if (a == NULL) {
        if (b == NULL) {
            return 0;
        }
        a = b; /* all newer than the target (just came): the oldest */
    } else if (b != NULL && b->ms != a->ms) {
        t = (float)(target - (long long)a->ms) / (float)(b->ms - a->ms);
    } else if (b == NULL && o->count >= 2) {
        /* (past the newest: carried on from the one before it, as its game expects) */
        const PlayerMsg* before = &o->s[(o->head + SAMPLES - 2) % SAMPLES];
        if (drCarry(before, a, target, &t)) {
            b = a;
            a = before;
        } else {
            b = a;
        }
    } else {
        b = a;
    }
    *pa = a;
    *pb = b;
    *pt = t;
    return 1;
}

/* another player in this game's room (a watcher too: it watches this one) */
static int anyoneHere(void) {
    int p;
    for (p = 1; p <= SS_PLAYERS; p++) {
        if (hereIn(p)) {
            return 1;
        }
    }
    return 0;
}

/* players p and q (neither this game) in the same room, both in the field */
static int bothIn(int p, int q) {
    return present(p) && present(q) && G.pl[p].info.seq == SEQ_GAME && G.pl[q].info.seq == SEQ_GAME &&
           !strcmp(G.pl[p].info.map, G.pl[q].info.map) && G.pl[p].info.modeFloor == G.pl[q].info.modeFloor;
}

/* each link's pace (ssNetPace), from where everyone is: a link carries this game's place and, the host's,
   the other guests' passed on, so it's PACE_HERE while the player at its far end shares a room with anyone */
static void roomPace(void) {
    const int me = ssNetMe();
    int p, q;
    if (!ssNetRoom()) {
        return;
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        int pace = PACE_AWAY, watch = 0;
        if (p == me || (!ssNetIsHost() && p != 1)) {
            continue; /* (a guest's one link is the host's) */
        }
        if (G.watch) {
            pace = ssNetLightLink(p) ? PACE_WATCHING_LIGHT : PACE_WATCHING, watch = 1;
        } else if (!present(p)) {
            pace = 0; /* (nothing known of it yet, or away: as before 0.5.1, every 3 frames) */
        } else if (G.pl[p].info.watch) {
            pace = ssNetLightLink(p) ? PACE_TO_WATCHER_LIGHT : PACE_TO_WATCHER, watch = 1;
        } else if (portStateSyncCoopHost() || portStateSyncCoopGuest() || G.pl[p].info.coop) {
            pace = 0; /* (playing together: the host's world and each guest's controller, every 3 frames) */
        } else if (ssNetIsHost()) {
            int here = hereIn(p);
            for (q = 2; q <= SS_PLAYERS && !here; q++) {
                here = q != p && !G.pl[q].info.watch && bothIn(p, q);
            }
            pace = here ? PACE_HERE : PACE_AWAY;
        } else {
            pace = anyoneHere() ? PACE_HERE : PACE_AWAY;
        }
        ssNetPace(p, pace, watch);
    }
}

/* this game's place out. By address each one as before. In a room a place goes when the player's state
   changed (at once), when they moved (each one playing together, the co-op host's every frame; otherwise
   every SEND_EVERY frames with another player in the room, else every PLAYER_AWAY_EVERY), or the same again
   after PLAYER_SAME_MS (PLAYER_SAME_COOP_MS), backing off (sameWaitMs). A still player starting to move: the last
   still one first, so their ghost sets off when they did, not drawn creeping from where they stood a while back */

/* every game in this room takes light places ("Light places", above): a guest's word is the host's, which sees
   them all; the host's, every game linked to it says so */
static int lightPlaces(void) {
    int p;
    if (!ssNetRoom() || !ssNetConnected()) {
        return 0;
    }
    if (!ssNetIsHost()) {
        return ssNetLightLink(1) && G.pl[1].roomLight;
    }
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (ssNetLinked(p) && !ssNetLightLink(p)) {
            return 0;
        }
    }
    return 1;
}

/* the longest this game's still place waits now: light places' LIGHT_SAME_MS, else as a 0.6.0 game takes it */
static unsigned sameCapMs(int coop) {
    return lightPlaces() ? LIGHT_SAME_MS : coop ? PLAYER_SAME_COOP_MAX_MS : PLAYER_SAME_MS;
}

/* a still place's wait before it goes again: doubling each time it went unchanged, up to the cap; a paused game's
   or a watcher's the cap at once */
static unsigned long long sameWaitMs(const PlayerMsg* m, int coop) {
    const unsigned cap = sameCapMs(coop);
    unsigned long long ms = coop ? PLAYER_SAME_COOP_MS : PLAYER_SAME_MS;
    int k;
    if ((m->paused & 1) || G.watch) {
        return cap;
    }
    for (k = 0; k < PO.sameSteps && ms < cap; k++) {
        ms *= 2;
    }
    return ms < cap ? ms : cap;
}

/* every game in this room carries places on ("places between places"): a light room whose games all say so, the
   host's word for a guest */
static int drPlaces(void) {
    int p;
    if (!lightPlaces()) {
        return 0;
    }
    if (!ssNetIsHost()) {
        return (G.pl[1].roomLight & ROOM_DR) != 0;
    }
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (ssNetLinked(p) && !(G.pl[p].caps & PLAYER_CAP_DR)) {
            return 0;
        }
    }
    return 1;
}

static float lerpAngle(float a, float b, float t);

static float drOff(float x, float y, float z, float ax, float ay, float az, float bx, float by, float bz, float t) {
    const float dx = x - (ax + (bx - ax) * t), dy = y - (ay + (by - ay) * t), dz = z - (az + (bz - az) * t);
    return dx * dx + dy * dy + dz * dz;
}

static int drDirOff(float d, float a, float b, float t) {
    float e = d - lerpAngle(a, b, t);
    while (e > 180.0f) {
        e -= 360.0f;
    }
    while (e < -180.0f) {
        e += 360.0f;
    }
    return e > DR_DIR_EPS || e < -DR_DIR_EPS;
}

/* this game's place m as the others' games draw it now from the last two sent (drCarry: carried on, or at the last
   sent), within DR_EPS: everything drawn of it (Mario, the partner, Luigi, the helpers), its look the same */
static unsigned sDrMiss[8]; /* (the log's: why a place didn't fit, by what: drFits) */
static int drFits(const PlayerMsg* m) {
    const PlayerMsg *a = &PO.prev, *b = &PO.sent;
    const float e2 = DR_EPS * DR_EPS;
    float t = 1.0f;
    int k;
    if (!PO.haveSent || !drLook(b, m)) {
        sDrMiss[0]++;
        return 0;
    }
    if (!PO.havePrev || !drCarry(a, b, (long long)m->ms, &t)) {
        a = b; /* (drawn at the last sent) */
        t = 1.0f;
    }
    if (drOff(m->x, m->y, m->z, a->x, a->y, a->z, b->x, b->y, b->z, t) > e2) {
        sDrMiss[1]++;
        return 0;
    }
    if (drDirOff(m->dir, a->dir, b->dir, t)) {
        sDrMiss[2]++;
        return 0;
    }
    if (m->hasPartner && drOff(m->px, m->py, m->pz, a->px, a->py, a->pz, b->px, b->py, b->pz, t) > e2) {
        sDrMiss[3]++;
        return 0;
    }
    if (m->hasPartner && drDirOff(m->pdir, a->pdir, b->pdir, t)) {
        sDrMiss[4]++;
        return 0;
    }
    if (m->hasLuigi && (drOff(m->lx, m->ly, m->lz, a->lx, a->ly, a->lz, b->lx, b->ly, b->lz, t) > e2 ||
                        drDirOff(m->ldir, a->ldir, b->ldir, t))) {
        return 0;
    }
    for (k = 0; k < 2; k++) {
        if (m->hasHelper[k] &&
            (drOff(m->hx[k], m->hy[k], m->hz[k], a->hx[k], a->hy[k], a->hz[k], b->hx[k], b->hy[k], b->hz[k], t) > e2 ||
             drDirOff(m->hdir[k], a->hdir[k], b->hdir[k], t))) {
            return 0;
        }
    }
    return 1;
}

static void playerOut(const PlayerMsg* m) {
    const unsigned long long now = ssNetMs();
    const int coop = portStateSyncCoopHost() || portStateSyncCoopGuest();
    int state, moved, fits;
    if (!ssNetRoom()) {
        ssNetSend(SS_MSG_PLAYER, m, sizeof(*m));
        PO.haveSent = 0;
        PO.havePrev = 0;
        return;
    }
    state = !PO.haveSent || !playerSame(m, &PO.sent, 0);
    moved = state || !playerSame(m, &PO.sent, 1);
    fits = !state && drFits(m);
    if (!moved && now - PO.sentMs < sameWaitMs(m, coop) && (fits || !drPlaces())) {
        PO.held = *m;
        PO.heldSame = 1;
        return; /* (the same as the last: the others draw it as it was) */
    }
    if (moved && !state && fits && drPlaces() &&
        m->ms - PO.sent.ms < (PO.sent.ms - PO.prev.ms >= DR_BASE_MS ? DR_MAX_MS : DR_BASE_MS)) {
        PO.held = *m;
        PO.heldSame = 1;
        return; /* (carried on there as it is: "places between places") */
    }
    if (!coop && !state && moved && !anyoneHere() && G.frame - PO.sentFrame < PLAYER_AWAY_EVERY) {
        PO.heldSame = 0;
        return; /* (nobody draws it: fewer places) */
    }
    {
        /* (the log's count of places sent, by why, once a minute: what spends the relay's messages) */
        static unsigned sWhy[6], sHeld;
        static unsigned sWhyAt; /* (G.frame: a minute of play) */
        sWhy[state ? 0 : !drPlaces() ? 5 : moved && !fits ? 1 : moved ? 2 : fits ? 3 : 4]++;
        sHeld += PO.heldSame && moved;
        if (G.frame - sWhyAt >= 3600u) {
            if (sWhyAt != 0) {
                ssLog("places: sent %u changed, %u off the line, %u on time, %u still, %u stopped, %u not carried; "
                      "%u last-fitting first; off the line by its look %u, where %u, facing %u, the partner's place %u, "
                      "facing %u",
                      sWhy[0], sWhy[1], sWhy[2], sWhy[3], sWhy[4], sWhy[5], sHeld, sDrMiss[0], sDrMiss[1], sDrMiss[2],
                      sDrMiss[3], sDrMiss[4]);
                memset(sDrMiss, 0, sizeof(sDrMiss));
            }
            memset(sWhy, 0, sizeof(sWhy));
            sHeld = 0;
            sWhyAt = G.frame;
        }
    }
    PO.prev = PO.sent;
    PO.havePrev = PO.haveSent;
    if (PO.heldSame && moved) {
        ssNetSend(SS_MSG_PLAYER, &PO.held, sizeof(PO.held));
        PO.prev = PO.held;
        PO.havePrev = 1;
    }
    if (state && !G.watch) {
        ssNetSendToNow(SS_ALL, SS_MSG_PLAYER, m, sizeof(*m)); /* (a battle, a menu, a map, keys: at once) */
    } else {
        ssNetSend(SS_MSG_PLAYER, m, sizeof(*m));
    }
    PO.sent = *m;
    PO.haveSent = 1;
    PO.heldSame = 0;
    PO.sentFrame = G.frame;
    PO.sentMs = now;
    PO.sameSteps = moved ? 0 : PO.sameSteps < 8 ? PO.sameSteps + 1 : 8;
}

static void sendPlayer(void) {
    PlayerMsg m;
    MarioWork* mario = marioGetPtr();
    PartyEntry* party;
    memset(&m, 0, sizeof(m));
    snprintf(m.name, sizeof(m.name), "%s", ownName());
    snprintf(m.lua, sizeof(m.lua), "%s", ownLua());
    titleClean(sTitleOwn != NULL ? sTitleOwn() : "", m.title, sizeof(m.title));
    m.travel = portGameplus("fast_travel") != 0;
    m.ms = (uint32_t)ssNetMs();
    snprintf(m.map, sizeof(m.map), "%s", gp->currentMapName);
    m.seq = G.seq;
    m.inBattle = (uint8_t)(gp->inBattle != 0);
    m.keysOff = (uint8_t)(G.seq == SEQ_GAME && !marioChkKey());
    m.owns = (uint8_t)G.owns;
    m.roomFrames = G.roomFrames;
    m.playAs = portPlayAs();
    m.player = ssNetMe();
    m.watch = G.watch;
    m.coop = (uint8_t)portStateSyncCoopGuest();
    if (ssNetRoom()) {
        /* (light places: what this game takes, the host's word for the room, this game's still place's cap) */
        const int light = lightPlaces();
        m.caps = PLAYER_CAP_LIGHT | PLAYER_CAP_DR;
        m.roomLight = (uint8_t)(ssNetIsHost() && light ? (drPlaces() ? 1 | ROOM_DR : 1) : 0);
        m.sameMs = (uint16_t)(light ? LIGHT_SAME_MS : 0);
    }
    if (m.coop) {
        m.keysOff = (uint8_t)(G.seq == SEQ_GAME && winCheck()); /* (its keys are off: it follows; busy in a menu) */
    }
    {
        const WindowWork* w = winGetPtr();
        /* (the host's: its own Start menu, or the guest playing Mario's, which holds this world too. A test's held
           pause holds in any sequence: the ending's scenes change rooms under it (gor_11, gor_00), and each map
           change read as the pause's end, the guest went on and left while the host still held it, waiting for
           that guest for good: online_story_91_shadow_queen) */
        m.paused = (uint8_t)((G.seq == SEQ_GAME && ((w != NULL && w->menuState > 0 && w->menuState < 100) ||
                                                    portStateSyncCoopMarioMenuHeld())) ||
                             sTestPause);
        if (m.paused && sLastPause) {
            m.paused |= 2; /* (a test's: the host's last pause, portStateSyncMarkLastPause) */
        }
        if (!ssNetIsHost() && (G.pl[1].info.paused & 2)) {
            /* (a test's: the host's last pause is up here, as this game last heard it; the host waits for every
               guest to have seen it end before it goes, "wait_peer !last_seen": a guest whose link stalled through
               it was left waiting for an end it never heard) */
            m.paused |= 4;
        }
    }
    portPlayerMenuCard(m.card);
    coopFillHelpers(&m);
    m.battleId = ssBattleSharedId();
    if (mario != NULL) {
        m.x = mario->position.x;
        m.y = mario->position.y;
        m.z = mario->position.z;
        m.dir = mario->displayDirection;
        if (G.seq == SEQ_GAME) {
            snprintf(m.model, sizeof(m.model), "%s", poseModel(mario->paperAnimGroupId[marioAnimeId()]));
            snprintf(m.anim, sizeof(m.anim), "%s", mario->animName != NULL ? mario->animName : "");
        }
    }
    party = G.seq == SEQ_GAME ? partyGetPtr(marioGetPartyId()) : NULL;
    if (party != NULL && party->paperAnimGroup >= 0) {
        /* (Luigi as the partner: it walks unseen here, so it's in the party (the seats, a swap) but drawn nowhere) */
        m.hasPartner = portBrothersPartnerUnseen() ? (PARTNER_HERE | PARTNER_UNSEEN) : PARTNER_HERE;
        m.partner = party->currentMemberId;
        m.px = party->position.x;
        m.py = party->position.y;
        m.pz = party->position.z;
        m.pdir = party->displayDirection;
        snprintf(m.pmodel, sizeof(m.pmodel), "%s", poseModel(party->paperAnimGroup));
        snprintf(m.panim, sizeof(m.panim), "%s", party->animName != NULL ? party->animName : "");
        m.pm64 = portPm64PartnerOn(party->currentMemberId);
    }
    {
        /* the costume this player is seen in (unlocked, fitting their pick: portCostumeDraw's), none else */
        const int c = portCostumeCurrent();
        m.costume = c > 0 && portCostumeUnlocked(c - 1) && portCostumeFits(c - 1) ? c : 0;
    }
    m.modeFloor = myModeFloor();
    m.door = G.seq == SEQ_GAME ? portStateSyncDoorInside() : 0;
    m.doorAt = m.door != 0 ? portStateSyncDoorWhere(&m.doorRel) : 0;
    party = G.seq == SEQ_GAME && portBrothersInField() ? portBrothersFieldLuigi() : NULL;
    if (party != NULL && party->paperAnimGroup >= 0) {
        m.hasLuigi = 1;
        m.lx = party->position.x;
        m.ly = party->position.y;
        m.lz = party->position.z;
        m.ldir = party->displayDirection;
        snprintf(m.lmodel, sizeof(m.lmodel), "%s", poseModel(party->paperAnimGroup));
        snprintf(m.lanim, sizeof(m.lanim), "%s", party->animName != NULL ? party->animName : "");
    }
    if (ssNetIsHost()) {
        int q;
        for (q = 1; q <= SS_PLAYERS; q++) {
            m.sessEpoch[q - 1] = G.sessEpoch[q];
        }
        coopOwnFill(&m);
        ndHostSent();
    }
    playerOut(&m);
}

static void gotPlayer(int from, const PlayerMsg* m) {
    Other* o = &G.pl[from];
    const unsigned long long now = ssNetMs();
    const long long off = (long long)(uint32_t)now - (long long)m->ms;
    const int last = (o->head + SAMPLES - 1) % SAMPLES;
    /* (their away as they say it now, or said it last: the longer) */
    const unsigned long long away = awayFor(m->sameMs > o->sameMs ? m->sameMs : o->sameMs);
    if (from == 1 && !ssNetIsHost()) {
        /* the host's word: a new session in another player's number (another device there now, its clock
           its own) forgets what this game had of that number's, else its words could all seem older */
        int q;
        for (q = 2; q <= SS_PLAYERS; q++) {
            epochHeard(q, m->sessEpoch[q - 1]);
        }
    }
    if (o->count > 0 && now - o->lastAt > away) {
        forgetPlayer(from); /* (away a while: what comes now may be another device's clock, its own start) */
    }
    if (o->count > 0 && (int32_t)(m->ms - o->s[last].ms) <= 0) {
        if ((int32_t)(m->ms - o->s[last].ms) > -5000) {
            return; /* older than the newest (a reordered one) */
        }
        /* (a step back this big is another clock: its game began again, or another game in that place, whose
           every word would be "older" for as long as its clock is behind; its words from now) */
        ssLog("peer: player %d's clock began again: its words from now", from);
        forgetPlayer(from); /* (the one reset: as a new session's in that number, epochHeard, or one away a while) */
    }
    if (!o->offsetSet || off < o->offset) {
        o->offset = off;
        o->offsetSet = 1;
    } else {
        o->offset += (off - o->offset) / 64; /* their clock drifting: follow slowly */
    }
    if (o->count > 0 && strcmp(o->s[last].map, m->map) != 0) {
        ssLog("peer: player %d moved to %s (from %s)", from, m->map, o->s[last].map);
        o->count = 0; /* nothing to blend with across rooms */
        o->waitMs = 0;
    }
    if (o->count > 0 && m->ms - o->s[last].ms <= 120u && gp != NULL && !strcmp(m->map, gp->currentMapName)) {
        /* how long the newest place was all this game had of them, as this one comes (their places a few frames
           apart and here: not a still player's or one elsewhere, sent seldom on purpose). Their ghost is drawn
           that far behind and a little more (interpStep), so it always has a place ahead to move to */
        const long long waited = (long long)(uint32_t)now - o->offset - (long long)o->s[last].ms;
        const int w = waited < 0 ? 0 : waited > INTERP_MAX_MS ? INTERP_MAX_MS : (int)waited;
        o->waitMs = w > o->waitMs ? w : o->waitMs - (o->waitMs - w) / 16;
    }
    o->s[o->head] = *m;
    o->at[o->head] = now;
    o->head = (o->head + 1) % SAMPLES;
    if (o->count < SAMPLES) {
        o->count++;
    }
    if (!o->info.valid || now - o->lastAt > away) {
        ssLog("peer: player %d is here in this online game (in %s)", from, m->map);
    }
    if (o->renewed) {
        o->renewed = 0;
        ssLog("peer: player %d's words taken again (their new session, in %s)", from, m->map);
    }
    o->lastAt = now;
    o->sameMs = sameMsCapped(m->sameMs);
    o->roomLight = m->roomLight;
    o->caps = m->caps;
    if (ssNetIsHost() ? from >= 2 : from == 1) {
        ssNetLight(from, (m->caps & PLAYER_CAP_LIGHT) != 0); /* (a link of this game's own: light when it says so) */
    }
    o->info.valid = 1;
    snprintf(o->info.map, sizeof(o->info.map), "%s", m->map);
    o->info.seq = m->seq;
    o->info.inBattle = m->inBattle;
    o->info.keysOff = m->keysOff;
    o->info.paused = m->paused;
    memcpy(o->info.card, m->card, sizeof(o->info.card));
    o->info.owns = m->owns;
    o->info.roomFrames = m->roomFrames;
    o->info.watch = m->watch;
    o->info.coop = m->coop;
    o->info.battleId = m->battleId;
    o->info.modeFloor = m->modeFloor;
    if ((m->travel != 0) != o->travel) {
        o->travel = m->travel != 0;
        ssLog("peer: player %d's fast travel is %s", from, o->travel ? "on" : "off");
    }
    {
        char name[SS_NAME], lua[sizeof(m->lua)], title[SS_NAME];
        cleanName(m->name, sizeof(m->name), name, sizeof(name));
        if (strcmp(name, o->name) != 0) {
            snprintf(o->name, sizeof(o->name), "%s", name);
            ssLog("peer: player %d's name: \"%s\"", from, name);
        }
        titleClean(m->title, title, sizeof(title)); /* (an older game's: none) */
        if (strcmp(title, o->title) != 0) {
            snprintf(o->title, sizeof(o->title), "%s", title);
            ssLog("peer: player %d's title: \"%s\" (%s)", from, title, portStateSyncPlayerTitleShown(from));
        }
        snprintf(lua, sizeof(lua), "%.*s", (int)sizeof(m->lua) - 1, m->lua);
        if (strcmp(lua, o->lua) != 0) {
            snprintf(o->lua, sizeof(o->lua), "%s", lua);
            if (strcmp(o->lua, ownLua()) != 0) {
                ssLog("peer: player %d's Lua mods aren't this game's: they're paused (HUD-only ones still draw)",
                      from);
            }
        }
    }
}

/* who owns this game's room's NPCs and objects: this game (its number), the lowest-numbered other
   player here who says so, 0 none */
static int roomOwner(void) {
    int p;
    if (G.owns) {
        return ssNetMe();
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        if (hereIn(p) && G.pl[p].info.owns) {
            return p;
        }
    }
    return 0;
}

/* a peer's number: as it is when finite and within any map, else 0 */
static float saneFloat(float v) {
    return isfinite(v) && fabsf(v) < 1e6f ? v : 0.0f;
}

void ssOnMessage(int from, int type, const uint8_t* p, size_t n) {
    if (type == SS_MSG_FWD) {
        if (!ssNetIsHost() && from == 1 && n >= 2 && p[0] >= 2 && p[0] <= SS_PLAYERS && p[0] != ssNetMe()) {
            ssOnMessage(p[0], p[1], p + 2, n - 2);
        }
        return;
    }
    if (from < 1 || from > SS_PLAYERS) {
        return;
    }
    if (type == SS_MSG_PAD) {
        gotPad(from, p, n); /* (a co-op guest's controller: the host's alone) */
        return;
    }
    if (type == SS_MSG_OWN) {
        gotOwn(from, p, n); /* (a co-op guest's own character, as its game walks it: the host's alone) */
        return;
    }
    if (ssNetIsHost() && from >= 2 &&
        (type == SS_MSG_PLAYER || type == SS_MSG_NPCS || type == SS_MSG_MOBJS || type == SS_MSG_ROOM)) {
        /* (a room's lists only to those in that room) */
        int urgent = 0;
        if (type == SS_MSG_PLAYER && n >= PLAYER_MIN) {
            /* (its player's state changed: passed on at once, as its game sent it) */
            static PlayerMsg sIn;
            const Other* o = &G.pl[from];
            memset(&sIn, 0, sizeof(sIn));
            memcpy(&sIn, p, n < sizeof(sIn) ? n : sizeof(sIn));
            urgent = o->count == 0 || !playerSame(&sIn, &o->s[(o->head + SAMPLES - 1) % SAMPLES], 0);
        }
        forward(from, 0, type, p, n, type == SS_MSG_PLAYER || n < 16 ? NULL : (const char*)p, urgent);
    }
    if (type == SS_MSG_PLAYER && n >= PLAYER_MIN) {
        PlayerMsg m;
        int k;
        memset(&m, 0, sizeof(m)); /* (an older game's, shorter: the fields added since are none) */
        memcpy(&m, p, n < sizeof(m) ? n : sizeof(m));
        /* (every name ends inside its field; every place is a number within any map) */
        m.map[15] = m.model[23] = m.anim[31] = m.pmodel[23] = m.panim[31] = m.lmodel[23] = m.lanim[31] = '\0';
        m.lua[sizeof(m.lua) - 1] = m.name[sizeof(m.name) - 1] = m.title[sizeof(m.title) - 1] = '\0';
        for (k = 0; k < 2; k++) {
            m.hmodel[k][23] = m.hanim[k][31] = '\0';
            m.hx[k] = saneFloat(m.hx[k]), m.hy[k] = saneFloat(m.hy[k]), m.hz[k] = saneFloat(m.hz[k]);
            m.hdir[k] = saneFloat(m.hdir[k]);
        }
        m.x = saneFloat(m.x), m.y = saneFloat(m.y), m.z = saneFloat(m.z), m.dir = saneFloat(m.dir);
        m.px = saneFloat(m.px), m.py = saneFloat(m.py), m.pz = saneFloat(m.pz), m.pdir = saneFloat(m.pdir);
        m.lx = saneFloat(m.lx), m.ly = saneFloat(m.ly), m.lz = saneFloat(m.lz), m.ldir = saneFloat(m.ldir);
        gotPlayer(from, &m);
    } else if (gp != NULL && from == roomOwner() && from != ssNetMe()) {
        ssRoomMessage(type, p, n); /* (the room's owner's only) */
    }
}

const SsPeer* ssPeer(void) {
    return G.battlePeer >= 1 && G.battlePeer <= SS_PLAYERS && present(G.battlePeer) ? &G.pl[G.battlePeer].info
                                                                                     : &kNobody;
}

int ssBattlePeer(void) {
    return G.battlePeer;
}

const SsPeer* ssPeerOf(int player) {
    return present(player) ? &G.pl[player].info : &kNobody;
}

/* wait_peer's WHAT (input_pc.c): "card", "paused" (the host's), "paused_last" (the host's pause marked its last:
   "online last_pause"), "last_seen" (a guest that still sees that last pause up), "here" (linked at all), "host" (the host heard
   now: "!paused" alone also holds while the host is unheard, a link out), "battle" (in a
   battle), "field" (in the field: seq 2), "room" (in this game's room), "coop" (a co-op guest following the
   host), "free" (in the field, keys on), "busy" (a player not free), "map=NAME" (in that room); a count after it (e.g. "here3", "room2") asks that many other players at
   least, else one; '!' before it: none shows it */
static unsigned hoOvers(void); /* statesync_handoff_pc.inc */
int portStateSyncPeerShows(const char* what) {
    const int negate = what[0] == '!';
    const int fewer = what[0] == '<'; /* ("<here3": fewer than 3 show it, as the frame one leaves) */
    char name[24];
    size_t n;
    int p, shows = 0, need = 1, stale = 0;
    snprintf(name, sizeof(name), "%s", negate || fewer ? what + 1 : what);
    if (strcmp(name, "handoff_over") == 0) {
        /* (onlhand 12-09) "handoff_over": this game saw a hand-off end, moved or not: the other guests of a
           netmatrix hand-off row stay till then (a fixed wait ran out while the host still waited for a stalled
           taker, and the host then waited for them for good) */
        shows = hoOvers() > 0;
        return negate ? !shows : shows;
    }
    if (strncmp(name, "look=", 5) == 0) {
        /* "look=P,N": this game took player P's Wardrobe colours N times at least (1: heard at all; each change
           is one more): two games' scripts and clips meet on a change of colours (a game with no picture: at once) */
#ifdef TTYD_BACKEND_AURORA
        int who = 0, times = 1;
        sscanf(name + 5, "%d,%d", &who, &times);
        shows = portCosmeticsLookTaken(who) >= times;
#else
        shows = 1;
#endif
        return negate ? !shows : shows;
    }
    if (strcmp(name, "fresh") == 0) {
        need = 0; /* (bare "fresh": every linked player fresh, none at all too: the others' scripts may be over) */
    }
    n = strlen(name);
    if (strncmp(name, "map=", 4) != 0) {
        while (n > 0 && name[n - 1] >= '0' && name[n - 1] <= '9') {
            n--;
        }
        if (name[n] != '\0') {
            need = atoi(name + n);
            name[n] = '\0';
        }
    }
    for (p = 1; p <= SS_PLAYERS; p++) {
        const SsPeer* o = ssPeerOf(p);
        if (strcmp(name, "fresh") == 0) {
            /* (fresh: a player's link heard within 1.5 s and answering pings, live both ways now: a stalled one's
               isn't. Not its player messages: a guest sends none while the host's world is paused) */
            /* (and one whose relay place a game holds while not linked: a stall's reconnect, its hello held) */
            if (p != ssNetMe() && (ssNetLinked(p) || ssNetPlaceHeld(p)) && !(o->valid && o->watch)) {
                /* (a light link's keep-alive and still places come up to 3 s apart, its pings with them) */
                const int light = ssNetLightLink(p);
                if (ssNetLinked(p) && ssNetQuietMs(p) >= 0 && ssNetQuietMs(p) < (light ? 4000 : 1500) &&
                    ssNetPongMs(p) >= 0 && ssNetPongMs(p) < (light ? 10000 : 6000)) {
                    shows++;
                } else {
                    stale++; /* (every linked player fresh: one stalled or half open holds it) */
                }
            }
            continue;
        }
        if (!o->valid) {
            continue;
        }
        /* (unpaused: the host here and its world not held: "!paused" passes as well with the host out of reach, and a
           guest on a half-open link took that for its pause's end and ended its script, c61-000) */
        if ((strcmp(name, "card") == 0 && (o->card[0] & 1)) || (strcmp(name, "paused") == 0 && p == 1 && o->paused) ||
            (strcmp(name, "unpaused") == 0 && p == 1 && !(o->paused & 1)) ||
            (strcmp(name, "paused_last") == 0 && p == 1 && (o->paused & 2)) ||
            (strcmp(name, "last_seen") == 0 && p >= 2 && (o->paused & 4)) ||
            strcmp(name, "here") == 0 || (strcmp(name, "host") == 0 && p == 1) ||
            (strcmp(name, "battle") == 0 && o->inBattle) ||
            (strcmp(name, "field") == 0 && o->seq == 2 && !o->inBattle) || (strcmp(name, "coop") == 0 && o->coop) ||
            (strcmp(name, "room") == 0 && gp != NULL && strcmp(o->map, gp->currentMapName) == 0) ||
            /* (free: in the field with its keys on, as a versus fight or a party game asks of the others; busy:
               a player, not a watcher, who isn't: on the title, loading, in a battle, a scene or a menu) */
            (strcmp(name, "free") == 0 && !o->watch && o->seq == 2 && !o->inBattle && !o->keysOff) ||
            (strcmp(name, "busy") == 0 && !o->watch && (o->seq != 2 || o->inBattle || o->keysOff)) ||
            (strncmp(name, "map=", 4) == 0 && strcmp(o->map, name + 4) == 0)) {
            shows++;
        }
    }
    if (negate && strcmp(name, "last_seen") == 0) {
        /* (no guest still sees the host's last pause up: each one still in the room heard saying so. A guest linked
           (or its place held for a reconnect) but unheard counts as still seeing it: the relay went quiet both ways
           in the pause, the guest's words stopped, and the host read the silence as "none sees it", went on and
           left; the guest, its link back, waited for a pause's end from a host already gone (42_egg, 63, 71 online,
           "wait_peer !paused" never). A guest really gone (no link, no place) holds nothing) */
        for (p = 2; p <= SS_PLAYERS; p++) {
            if (p != ssNetMe() && (ssNetLinked(p) || ssNetPlaceHeld(p)) && !ssPeerOf(p)->valid) {
                return 0;
            }
        }
        return shows == 0;
    }
    if (negate && strcmp(name, "paused") == 0) {
        /* (the host's pause seen over: the host heard now and not paused. A link out read as "!paused" too, so a guest
           took its own stall for the pause's end, went on and ended while the host still held its pause waiting for
           it) */
        return shows == 0 && (ssNetIsHost() || ssPeerOf(1)->valid);
    }
    return negate ? shows == 0 : fewer ? shows < need : shows >= need && stale == 0;
}

void portStateSyncTestPause(int on) {
    sTestPause = on;
    ssLog("test: this game reads as paused to the others: %s", on ? "on" : "off");
}

void portStateSyncMarkLastPause(void) {
    sLastPause = 1;
    ssLog("test: this game's pauses from now on are marked its last");
}

int ssPlayerHere(int player) {
    return gp != NULL && hereIn(player);
}

int ssNearestOther(float x, float y, float z, float* ox, float* oy, float* oz) {
    MarioWork* mario = marioGetPtr();
    float best;
    int p, found = 0;
    if (gp == NULL || mario == NULL) {
        return 0;
    }
    best = (mario->position.x - x) * (mario->position.x - x) + (mario->position.z - z) * (mario->position.z - z);
    for (p = 1; p <= SS_PLAYERS; p++) {
        const PlayerMsg* s;
        float d;
        if (p == ssNetMe() || !hereIn(p) || G.pl[p].info.watch || G.pl[p].info.keysOff || G.pl[p].info.inBattle ||
            G.pl[p].count == 0) {
            continue;
        }
        s = &G.pl[p].s[(G.pl[p].head + SAMPLES - 1) % SAMPLES];
        d = (s->x - x) * (s->x - x) + (s->z - z) * (s->z - z);
        (void)y;
        if (d < best) {
            best = d;
            *ox = s->x;
            *oy = s->y;
            *oz = s->z;
            found = 1;
        }
    }
    return found;
}

int ssBattleLinked(void) {
    return G.battlePeer != 0 && ssNetLinked(G.battlePeer);
}

int ssBattleRoomHeld(void) {
    /* (the host's battle begun while the relay was down was fought alone, never shared: battle id 0, and the guests
       back in the room a moment later had nothing to join, c60-049/087) */
    return G.on && (ssNetConnected() || (ssNetIsHost() && !G.watch));
}

/* the battle's player in this game's room (statesync_battle_pc.c) */
int ssSameRoom(void) {
    return gp != NULL && ssBattleLinked() && hereIn(G.battlePeer);
}

/* who a shared battle or scene would be with: a guest's, the host; the host's, while none runs, a
   guest free in its room (the lowest number), else one in its room, else any */
static void pickBattlePeer(void) {
    int p, pick = 0;
    if (!ssNetIsHost()) {
        G.battlePeer = 1;
        return;
    }
    if (ssBattleBusy() || ssBattleHeld()) {
        return;
    }
    if (G.battlePeer >= 2 && hereIn(G.battlePeer)) {
        return; /* (kept while it's in this room) */
    }
    for (p = 2; p <= SS_PLAYERS && pick == 0; p++) {
        if (hereIn(p) && !G.pl[p].info.inBattle && !G.pl[p].info.keysOff && !G.pl[p].info.watch) {
            pick = p;
        }
    }
    for (p = 2; p <= SS_PLAYERS && pick == 0; p++) {
        if (hereIn(p) && !G.pl[p].info.watch) {
            pick = p;
        }
    }
    for (p = 2; p <= SS_PLAYERS && pick == 0; p++) {
        if (present(p) && !G.pl[p].info.watch) {
            pick = p;
        }
    }
    if (pick != 0 && pick != G.battlePeer) {
        ssLog("battle: shared battles and scenes now with player %d", pick);
        G.battlePeer = pick;
    }
}

static float lerpAngle(float a, float b, float t) {
    float d = fmodf(b - a, 360.0f);
    if (d > 180.0f) {
        d -= 360.0f;
    } else if (d < -180.0f) {
        d += 360.0f;
    }
    return a + d * t;
}

/* player p where their game was INTERP_MS ago, between the two samples around it */
static void between(SsGhostPose* out, float t, float ax, float ay, float az, float adir, float bx, float by, float bz,
                    float bdir, const char* model, const char* aanim, const char* banim) {
    out->x = ax + (bx - ax) * t;
    out->y = ay + (by - ay) * t;
    out->z = az + (bz - az) * t;
    out->dir = lerpAngle(adir, bdir, t);
    snprintf(out->model, sizeof(out->model), "%s", model);
    snprintf(out->anim, sizeof(out->anim), "%s", t < 0.5f ? aanim : banim);
    out->chr = 0;
    out->costume = 0;
    out->pm64 = 0;
}

/* the time a player's ghost is drawn at: INTERP_MS behind their clock (smooth; further while their places
   come further apart, interpStep) */
static long long interpTarget(int p) {
    return (long long)(uint32_t)ssNetMs() - G.pl[p].offset - (G.pl[p].interpMs > 0 ? G.pl[p].interpMs : INTERP_MS);
}

/* each frame: how far behind each ghost is drawn, eased toward the wait for their places lately and a frame
   more (at least INTERP_MS, as before 0.5.1: places every 3 frames by address or from an older game keep it
   there), a few ms a frame so the ghost never jumps */
static void interpStep(void) {
    int p;
    for (p = 1; p <= SS_PLAYERS; p++) {
        Other* o = &G.pl[p];
        int goal = o->waitMs + 20;
        goal = goal < INTERP_MS ? INTERP_MS : goal > INTERP_MAX_MS ? INTERP_MAX_MS : goal;
        if (o->interpMs <= 0) {
            o->interpMs = INTERP_MS;
        }
        o->interpMs = goal > o->interpMs ? (goal - o->interpMs > 4 ? o->interpMs + 4 : goal)
                                         : (o->interpMs > goal ? o->interpMs - 1 : goal);
    }
}

static int interpolate(int p, SsGhostPose* me, SsGhostPose* partner, int* hasPartner, SsGhostPose* luigi,
                       int* hasLuigi) {
    const PlayerMsg *a = NULL, *b = NULL;
    float t = 0.0f;
    if (!placeSpan(&G.pl[p], interpTarget(p), &a, &b, &t)) {
        return 0;
    }
    me->x = a->x + (b->x - a->x) * t;
    me->y = a->y + (b->y - a->y) * t;
    me->z = a->z + (b->z - a->z) * t;
    me->dir = lerpAngle(a->dir, b->dir, t);
    snprintf(me->model, sizeof(me->model), "%s", a->model);
    snprintf(me->anim, sizeof(me->anim), "%s", t < 0.5f ? a->anim : b->anim);
    me->chr = a->playAs;
    me->costume = a->costume;
    /* (one walking unseen in their game, Luigi in its place, isn't drawn here either) */
    *hasPartner = a->hasPartner && b->hasPartner && !((a->hasPartner | b->hasPartner) & PARTNER_UNSEEN) &&
                  !strcmp(a->pmodel, b->pmodel);
    if (*hasPartner) {
        between(partner, t, a->px, a->py, a->pz, a->pdir, b->px, b->py, b->pz, b->pdir, a->pmodel, a->panim, b->panim);
        partner->pm64 = a->pm64; /* their own pick, drawn on their partner's ghost */
    }
    *hasLuigi = a->hasLuigi && b->hasLuigi && !strcmp(a->lmodel, b->lmodel);
    if (*hasLuigi) {
        between(luigi, t, a->lx, a->ly, a->lz, a->ldir, b->lx, b->ly, b->lz, b->ldir, a->lmodel, a->lanim, b->lanim);
    }
    return 1;
}

/* ---- the frame ---- */

static void watchSet(void);
static void modesFrame(void); /* statesync_modes_pc.inc */
/* the host hand-off (statesync_handoff_pc.inc) */
static void handoffFrame(void);
static const char* handoffWaitName(void);
static int handoffSaveHere(void);
static void handoffWorldGone(void);
static int handoffAway(void);
static int handoffBack(void);
static int succLeave(void);
static void titleJoinImage(const uint8_t* p, size_t n);
static int sHoQuiet; /* (coopLeave: this session is left for the hand-off: no goodbye, no "where now" window) */
static int sLeaveEnd; /* (portStateSyncLeaveEnd: the host's Leave ends the room for everyone, nobody takes it) */

int portStateSyncOn(void) {
    if (!G.checked) {
        const char* v = getenv("TTYD_SYNC_LOG");
        G.checked = 1;
        G.on = ssNetStart(); /* (tests: the environment's; players: the menu, the launcher, an invite) */
        G.logEvery = v != NULL && (int)strtol(v, NULL, 10) > 0 ? (unsigned)(int)strtol(v, NULL, 10) : 60;
        G.lastSeq = -1;
        if (G.on) {
            watchSet();
        }
    }
    return G.on;
}

int portStateSyncLinked(void) {
    return portStateSyncOn() && ssNetConnected();
}

static void roomFrame(void) {
    const int me = ssNetMe();
    const int follows = G.watch || portStateSyncCoopGuest(); /* (the host's world: never this game's room) */
    int same = 0, owner = 0, lowest = follows ? 0 : me, p;
    for (p = 1; p <= SS_PLAYERS; p++) {
        if (hereIn(p) && !G.pl[p].info.watch) { /* (a watcher never owns a room) */
            same = 1;
            if (owner == 0 && G.pl[p].info.owns) {
                owner = p;
            }
            if (lowest == 0 || p < lowest) {
                lowest = p;
            }
        }
    }
    if (strcmp(G.map, gp->currentMapName) != 0 || G.seq != SEQ_GAME) {
        if (strcmp(G.map, gp->currentMapName) != 0) {
            snprintf(G.map, sizeof(G.map), "%s", gp->currentMapName);
            G.roomFrames = 0;
            G.owns = 0;
            ssRoomReset();
        }
    } else {
        G.roomFrames++;
    }
    /* who owns the room's enemies and objects: whoever was here first among everyone (one coming
       into a room another owns follows it); at once (two claim, or none does), the lowest player
       number: the host first */
    if (G.seq == SEQ_GAME) {
        if (follows && ssNetConnected()) {
            G.owns = 0;
        } else if (!same) {
            G.owns = 1;
        } else if (G.owns && owner != 0 && owner < me) {
            G.owns = 0;
            ssLog("room: player %d and this game both claimed %s; player %d keeps it", owner, G.map, owner);
        } else if (!G.owns && owner == 0 && lowest == me) {
            G.owns = 1;
        }
    }
    ssRoomFrame(G.frame, same, G.owns);
}

/* Tests (headless has no menu): the Start menu's actions at a frame, as a player would choose them.
 * $TTYD_SYNC_MENU_JOIN_AT=<frame>:<code or address> joins then (portStateSyncJoin; with
 * TTYD_SYNC_TEST_RELAY for a code), $TTYD_SYNC_MENU_HOST_AT=<frame>[:address] hosts a room (or by
 * address: on $TTYD_SYNC_PORT), $TTYD_SYNC_LEAVE_AT=<frame> leaves (portStateSyncLeave). */
static void menuTests(void) {
    static unsigned sFrame;
    static int sRead, sJoinAt = -1, sHostAt = -1, sLeaveAt = -1, sHostAddress;
    static char sJoin[64];
    sFrame++;
    if (!sRead) {
        const char* v;
        sRead = 1;
        if ((v = getenv("TTYD_SYNC_MENU_JOIN_AT")) != NULL && strchr(v, ':') != NULL) {
            sJoinAt = (int)strtol(v, NULL, 10);
            snprintf(sJoin, sizeof(sJoin), "%s", strchr(v, ':') + 1);
        }
        if ((v = getenv("TTYD_SYNC_MENU_HOST_AT")) != NULL) {
            sHostAt = (int)strtol(v, NULL, 10);
            sHostAddress = strstr(v, ":address") != NULL;
        }
        if ((v = getenv("TTYD_SYNC_LEAVE_AT")) != NULL) {
            sLeaveAt = (int)strtol(v, NULL, 10);
        }
    }
    if ((int)sFrame == sJoinAt) {
        ssLog("test: the menu's Join with %s: %s", sJoin, portStateSyncJoin(sJoin) ? "on" : portStateSyncNote());
    }
    if ((int)sFrame == sHostAt) {
        const char* port = getenv("TTYD_SYNC_PORT");
        ssLog("test: the menu's Host%s: %s", sHostAddress ? " by address" : " a room",
              portStateSyncHost(sHostAddress, port != NULL ? (int)strtol(port, NULL, 10) : 0) ? portStateSyncCode()
                                                                            : portStateSyncNote());
    }
    if ((int)sFrame == sLeaveAt) {
        const unsigned long long t0 = ssNetMs();
        ssLog("test: the menu's Leave");
        portStateSyncLeave();
        /* (the game never waits on the network: a relay thread stuck connecting is let go, not waited for) */
        ssLog("test: Leave took %llu ms", (unsigned long long)(ssNetMs() - t0));
    }
    /* $TTYD_SYNC_MENU_AT=<frame>:<pit|tower|versus|raid>[,<frame>:...]: the Online tab's rows for the modes,
       chosen at those frames (versus+N: the opponent N steps on from the first one). A refusal that can clear (the
       other game not connected yet, busy, or a shared battle or scene under way) is tried again each frame
       for up to $TTYD_SYNC_MENU_RETRY frames (3600): a loaded machine's other game once reached the field
       after the one frame named, and the fight never happened. */
    {
        enum { MENU_AT_ROWS = 32 }; /* (testpass.py's lint menu_at_rows keeps scenarios within it) */
        static const char* sAt;
        static int sAtRead, sRetry, sTooMany;
        static unsigned char sDone[MENU_AT_ROWS], sStepped[MENU_AT_ROWS], sSaid[MENU_AT_ROWS];
        const char* v;
        int row = 0;
        if (!sAtRead) {
            const char* r = getenv("TTYD_SYNC_MENU_RETRY");
            sAtRead = 1;
            sAt = getenv("TTYD_SYNC_MENU_AT");
            sRetry = r != NULL && *r ? (int)strtol(r, NULL, 10) : 3600;
        }
        for (v = sAt; v != NULL && *v != '\0'; row++) {
            const char* what = strchr(v, ':');
            const char* why = "";
            int ok = 0;
            const int at = (int)strtol(v, NULL, 10);
            if (what == NULL) {
                break;
            }
            what++;
            if (row >= MENU_AT_ROWS && !sTooMany) {
                /* (never skipped without a word: a check on a later effect alone would pass untried) */
                sTooMany = 1;
                ssLog("test: TTYD_SYNC_MENU_AT has more than %d rows: row %d on never run", MENU_AT_ROWS, row + 1);
            }
            if (row < MENU_AT_ROWS && !sDone[row] && (int)sFrame >= at) {
                if (!strncmp(what, "pit", 3) || !strncmp(what, "tower", 5)) {
                    ok = portStateSyncTogether(what[0] == 'p' ? PORT_TOGETHER_PIT : PORT_TOGETHER_TOWER, &why);
                } else if (!strncmp(what, "versus", 6)) {
                    int k;
                    /* (stepped once: a retry asks the same opponent again. Counted from the first opponent, not
                       the battle peer of the moment: that moves to whoever last shared a battle or scene, and
                       versus+1 once wrapped from player 3 back to player 2) */
                    if (what[6] == '+' && !sStepped[row]) {
                        portStateSyncVersusStep(0);
                    }
                    for (k = what[6] == '+' && !sStepped[row] ? (int)strtol(what + 7, NULL, 10) : 0; k > 0; k--) {
                        portStateSyncVersusStep(1);
                    }
                    sStepped[row] = 1;
                    ok = portStateSyncVersus(&why);
                } else if (!strncmp(what, "raid", 4)) {
#ifdef TTYD_BACKEND_AURORA
                    ok = portRaidStart(&why);
#else
                    why = "Not in this build.";
#endif
                }
                {
                    const char* said = why != NULL ? why : "";
                    const int clears = !ok && (strstr(said, "Not connected") != NULL || strstr(said, "busy") != NULL ||
                                               strstr(said, "under way") != NULL);
                    const int last = !clears || (int)sFrame - at >= sRetry;
                    if (ok || last) {
                        sDone[row] = 1;
                        ssLog("test: the menu's %.*s: %s%s", (int)strcspn(what, ","), what, ok ? "begun" : said,
                              !ok && clears ? " (tried until the deadline)" : "");
                    } else if (!sSaid[row]) {
                        sSaid[row] = 1; /* (the first refusal said once, then tried each frame) */
                        ssLog("test: the menu's %.*s: %s (trying again each frame)", (int)strcspn(what, ","), what,
                              said);
                    }
                }
            }
            v = strchr(what, ',');
            v = v != NULL ? v + 1 : NULL;
        }
    }
}

/* ---- watchers ----
 * A watcher's game follows the host's: warped to the host's room as the host goes, its own Mario and
 * partner hidden and kept where the host's Mario is (the camera follows it), the host's ghost drawn
 * there. It sends no progress (it takes the others', as any player's game does), owns no room, isn't
 * drawn in the others' games and isn't asked into scenes or versus fights. A shared battle takes it
 * as a watcher: it plays the battle from the players' controllers and is never waited for
 * (statesync_battle_pc.c). */

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */
void portCoopNoticeMade(const char* shown); /* second_player_pc.c: one already the game's (keeps the pointer) */

static int sWatchNext; /* the menu's choice for the next join */

void portStateSyncWatchNext(int on) {
    sWatchNext = on != 0;
}

int portStateSyncWatcher(void) {
    return G.on && G.watch;
}

int portStateSyncHostPick(void) {
    const Other* o = &G.pl[1];
    if (!G.on || ssNetIsHost() || o->count <= 0) {
        return -1;
    }
    return o->s[(o->head + SAMPLES - 1) % SAMPLES].playAs;
}

int portStateSyncArrivePlace(const char* map, float* x, float* y, float* z) {
    int i;
    if (!G.on || map == NULL || map[0] == '\0' || x == NULL || y == NULL || z == NULL) {
        return 0;
    }
    if (ssBattlePullArrive(map, x, y, z)) {
        ssLog("arrive: %s by no entrance, beside the other player's scene (%.0f, %.0f, %.0f)", map, *x, *y, *z);
        return 1;
    }
    if (!portStateSyncCoopGuest() && !G.watch) {
        return 0;
    }
    /* (the host's newest place in that room, in its field: the follow's warps go where the host is) */
    for (i = 0; i < G.pl[1].count; i++) {
        const PlayerMsg* s = &G.pl[1].s[(G.pl[1].head + SAMPLES - 1 - i) % SAMPLES];
        if (strncmp(s->map, map, sizeof(s->map)) != 0) {
            break; /* (onlfollow2 12-09: older words of that room are from an earlier stay there, not this one) */
        }
        /* (only a place said from that room's field: while the host's game still loads it, its word names
           the room but Mario is still where he was in the last one; the follow now starts then) */
        if (s->inBattle || s->seq != SEQ_GAME || !isfinite(s->x) ||
            !isfinite(s->y) ||
            !isfinite(s->z) || fabsf(s->x) >= 1e6f || fabsf(s->y) >= 1e6f || fabsf(s->z) >= 1e6f) {
            continue;
        }
        *x = s->x;
        *y = s->y;
        *z = s->z;
        ssLog("arrive: %s by no entrance, at the host's place (%.0f, %.0f, %.0f)", map, *x, *y, *z);
        return 1;
    }
    ssLog("arrive: %s by no entrance, no place of the host's there yet: the room's origin", map);
    return 0;
}

int portStateSyncCoopHostPartnerOut(void) {
    const PlayerMsg* s;
    if (!portStateSyncCoopGuest() || G.pl[1].count == 0) {
        return -1;
    }
    s = &G.pl[1].s[(G.pl[1].head + SAMPLES - 1) % SAMPLES]; /* (the newest) */
    if (s->inBattle || !s->hasPartner) {
        return -1;
    }
    return (s->hasPartner & PARTNER_UNSEEN) ? 0 : 1;
}

int ssWatchChosen(void) {
    const char* v = getenv("TTYD_SYNC_WATCH");
    const int want = sWatchNext || (v != NULL && (int)strtol(v, NULL, 10) > 0);
    /* (watching is a Lab: online supports co-op; off, the join plays a seat) */
    return want && portOnlineLabOr("online_watch", "joining to watch");
}

static void watchSet(void) {
    G.watch = !ssNetIsHost() && ssWatchChosen();
    G.watchWarp[0] = 0;
    G.watchNotice = 0;
    if (G.watch) {
        ssLog("watch: this game watches the host's");
    }
}

static void watchShow(int hidden) {
    MarioWork* mario = marioGetPtr();
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    if (mario != NULL) {
        mario->dispFlags = hidden ? (mario->dispFlags | MARIO_DISP_FLAG_HIDDEN)
                                  : (mario->dispFlags & ~(u32)MARIO_DISP_FLAG_HIDDEN);
    }
    if (party != NULL) {
        party->flags2 = hidden ? (party->flags2 | PARTY_DISP_FLAG_HIDDEN) : (party->flags2 & ~PARTY_DISP_FLAG_HIDDEN);
    }
}

/* A watcher's status bar pinned open: its hidden Mario is set where the one watched stands each sample, so the
   game's own open-when-still / close-when-moving rule flipped it every few seconds (the spectate strip jumping
   with it). Pinned only while nothing else forces it (a message window's force wins; ours comes back after) and let
   go when watching ends. */
StatusWindowWork* portStatusWinWork(void); /* statuswindow.c */
static int sWatchHudPinned;

static void watchHudPin(int on) {
    StatusWindowWork* w = portStatusWinWork();
    const WindowWork* menu = winGetPtr();
    if (w == NULL) {
        return;
    }
    if (on && menu != NULL && menu->menuState > 0 && menu->menuState < 100) {
        /* (the Start menu up: let go, so the bars hide under it as in a game alone; pinned again once it's closed.
           Pinned, the HP bars and coins drew through the tab row, raid2_online_lobby's watch_ask, J2 11-20) */
        on = 0;
    }
    if (on) {
        if (!(w->flags & (STATUSWIN_FLAG_FORCE_OPEN | STATUSWIN_FLAG_FORCE_CLOSE))) {
            statusWinForceOpen();
            sWatchHudPinned = 1;
        }
    } else if (sWatchHudPinned) {
        sWatchHudPinned = 0;
        if (w->flags & STATUSWIN_FLAG_FORCE_OPEN) {
            statusWinForceOff();
        }
    }
}

/* The host's name as this screen shows it, else "the host" (translated) */
static void hostName(char* out, size_t size) {
    portStateSyncPlayerNameShown(1, out, size);
    if (out[0] == '\0') {
        snprintf(out, size, "%s", portTrGame("the host"));
    }
}

/* A guest that joins with its Start menu up (it joined from its Online page): the menu is closed for it,
   through the menu's own close (win_root.c: the Online page's Close, or B at the tabs: the camera, the map,
   the sound, the letterbox and the system level put back as ever), and its game follows the host's from
   there. "Joining <host>'s game..." meanwhile. If the menu can't close by itself in 10 seconds (a page of
   the game's own open: the player is in it), it's the player's, as any menu opened later is (followHeld). */
static struct {
    int want;
    unsigned at;
    int told;
} sJoinClose;

static void joinMenuBegin(int player) {
    if (ssNetIsHost() || player != 1 || gp == NULL || seqGetSeq() != SEQ_GAME || !winCheck()) {
        return;
    }
    sJoinClose.want = 1;
    sJoinClose.at = G.frame;
    sJoinClose.told = 0;
    ssLog("join: this game's Start menu is up: closed for the host's game");
}

static void joinMenuFrame(void) {
    if (!sJoinClose.want) {
        return;
    }
    if (!winCheck() || !ssNetConnected()) {
        ssLog("join: this game's Start menu %s", winCheck() ? "stays (not linked any more)" : "closed");
        sJoinClose.want = 0;
        return;
    }
    if (!sJoinClose.told && (G.pl[1].name[0] != '\0' || G.frame - sJoinClose.at > 60)) {
        static char sText[160];
        char name[SS_NAME * 2];
        hostName(name, sizeof(name));
        snprintf(sText, sizeof(sText), portTrGame("Joining %s's game..."), name);
        portCoopNoticeMade(sText);
        sJoinClose.told = 1;
    }
    if (G.frame - sJoinClose.at > 600) {
        ssLog("join: this game's Start menu didn't close by itself (a page of the game's open): the player's");
        sJoinClose.want = 0;
    }
}

int portStateSyncMenuCloseWanted(void) {
    return sJoinClose.want && portStateSyncOn();
}

/* A guest's warp after the host's world (co-op's, a watcher's; the Pit's follow checks winCheck itself) waits
   while its Start menu is up: a map change under the open menu wiped it before its close put the field back
   (its backdrop's 3D camera and map off: the guests saw only black). The menu up at the join is closed for
   the player (above); one opened later is the player's: "<host> went to another room: close the menu to
   follow", and closing it takes the guest along at once. 1: held (said once a map). */
static int followHeld(const char* who, const char* map) {
    static char sSaid[16];
    if (!winCheck()) {
        sSaid[0] = '\0';
        return 0;
    }
    if (strcmp(sSaid, map) != 0 && !sJoinClose.want) {
        static char sText[192];
        char name[SS_NAME * 2];
        snprintf(sSaid, sizeof(sSaid), "%s", map);
        ssLog("%s: the host is in %s: along once this game's Start menu is closed", who, map);
        hostName(name, sizeof(name));
        snprintf(sText, sizeof(sText), portTrGame("%s went to another room: close the menu to follow."), name);
        portCoopNoticeMade(sText);
    }
    return 1;
}

/* A guest in the host's room: what its screen shows, once it has been there a second and a half with no menu
   up (port/screen_live.h: "live", or what hides the field), and again if that changes (tests read the line); a
   new room or a gap (a battle, a scene, a session over) starts it again */
static void screenNote(const char* who) {
    static char sMap[16];
    static unsigned sFrames, sLast;
    static int sLive = -1;
    char what[96];
    int live;
    const int gap = G.frame != sLast + 1;
    sLast = G.frame;
    if (gap || strcmp(sMap, gp->currentMapName) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sFrames = 0;
        sLive = -1;
    }
    if (winCheck() || ++sFrames < 90) {
        return;
    }
    live = portScreenLive(what, sizeof(what));
    if (live != sLive) {
        sLive = live;
        ssLog("%s: this game's screen in %s: %s", who, gp->currentMapName, what);
    }
}

/* the spectator camera (statesync_spectate_pc.inc): whom a watcher follows; the host's is watchFrame's own */
enum { SPOT_HOST, SPOT_FOLLOW, SPOT_ROOM, SPOT_HOLD };
static int spectateSpot(char map[16], float pos[3]);
static void spectateGo(int how, const char* map, const float pos[3], MarioWork* mario);

static void watchFrame(void) {
    const Other* h = &G.pl[1];
    MarioWork* mario = marioGetPtr();
    {
        /* $TTYD_SYNC_WATCH_AT=<frame> (tests): a guest playing until then watches from then (to come
           into the host's room while a battle is under way) */
        static int sAt = -1;
        if (sAt < 0) {
            const char* v = getenv("TTYD_SYNC_WATCH_AT");
            sAt = v != NULL ? (int)strtol(v, NULL, 10) : 0;
        }
        if (sAt > 0 && !G.watch && !ssNetIsHost() && G.frame >= (unsigned)sAt) {
            sAt = 0;
            G.watch = 1;
            ssLog("watch: (test) this game watches the host's from now");
        }
    }
    if (!G.watch || !ssNetConnected()) {
        watchHudPin(0);
        return;
    }
    if (G.seq != SEQ_GAME || seqCheckSeq() || gp->inBattle || ssBattleBusy() || mario == NULL) {
        return;
    }
    if (marioChkKey()) {
        marioKeyOff();
    }
    watchShow(1);
    watchHudPin(1);
    if (portSpectateFollowed() == 1 && (G.watchNotice == 0 || G.frame - G.watchNotice >= 600)) {
        /* (by name, as the spectator camera's own "Watching Test Guest.": "Watching the host's game." read as
           another thing, review) */
        static char sText[160];
        char name[SS_NAME * 2];
        G.watchNotice = G.frame; /* (another player followed, or the free camera: its own notice said it) */
        hostName(name, sizeof(name));
        snprintf(sText, sizeof(sText), portTrGame("Watching %s."), name);
        portCoopNoticeMade(sText);
    }
    if (!present(1) || h->count == 0 || (h->info.seq != SEQ_GAME && h->info.seq != SEQ_BATTLE)) {
        return;
    }
    {
        /* the spectator camera's pick (statesync_spectate_pc.inc): another player followed, or the free camera */
        char spotMap[16];
        float spot[3];
        const int how = spectateSpot(spotMap, spot);
        if (how == SPOT_FOLLOW && !strcmp(spotMap, gp->currentMapName)) {
            /* (their name over them: who is followed shows. A partner's tag sits low over them, but beside the
               host's Mario it ran into his cap (review, r63_mpfix7 strip_guest): there it goes up to his tag's
               height, clear of him) */
            float at[3] = {spot[0], spot[1], spot[2]};
            SsGhostPose hm, hp, hl;
            int hasP = 0, hasL = 0;
            if (portSpectateFollowed() != 1 && !strcmp(h->info.map, gp->currentMapName) &&
                interpolate(1, &hm, &hp, &hasP, &hl, &hasL) && fabsf(hm.x - spot[0]) < 50.0f &&
                fabsf(hm.z - spot[2]) < 40.0f && at[1] < hm.y + 12.0f) {
                at[1] = hm.y + 12.0f; /* (+ the mark's 32 for players 2-4: Mario's 44) */
            }
            portSpectateMark(portSpectateFollowed(), at);
        } else if (how == SPOT_HOST && !strcmp(h->info.map, gp->currentMapName) && h->info.seq == SEQ_GAME) {
            SsGhostPose hm, hp, hl;
            int hasP = 0, hasL = 0;
            if (interpolate(1, &hm, &hp, &hasP, &hl, &hasL)) {
                const float at[3] = {hm.x, hm.y, hm.z};
                portSpectateMark(1, at);
            }
        }
        if (how != SPOT_HOST) {
            spectateGo(how, spotMap, spot, mario);
            return;
        }
    }
    if (strcmp(h->info.map, gp->currentMapName) != 0) {
        /* (once, then again every few seconds while this game is settled in another room: an entry script that
           moved it on, a warp that didn't take) */
        const int again = !strcmp(G.watchWarp, h->info.map) && G.frame - G.watchWarpAt >= FOLLOW_RETRY_FRAMES;
        if ((strcmp(G.watchWarp, h->info.map) != 0 || again) && ssMapNameOk(h->info.map, sizeof(h->info.map)) &&
            !followHeld("watch", h->info.map)) {
            snprintf(G.watchWarp, sizeof(G.watchWarp), "%s", h->info.map);
            G.watchWarpAt = G.frame;
            ssLog("watch: the host went to %s: after them%s", h->info.map, again ? " (again: this game is elsewhere)" : "");
            seqSetSeq(SEQ_MAP_CHANGE, G.watchWarp, NULL); /* (this game's copy: seqSetSeq keeps the pointer) */
        }
        return;
    }
    if (h->info.seq != SEQ_GAME) {
        return; /* (in a battle: joined under way, statesync_battle_pc.c) */
    }
    screenNote("watch");
    {
        const PlayerMsg* m = &h->s[(h->head + SAMPLES - 1) % SAMPLES];
        mario->position.x = m->x;
        mario->position.y = m->y;
        mario->position.z = m->z;
    }
}

static int sRestoreKeys, sRestoreWatchShow, sRestoreCoopHide;
static void ssModesReset(void);
static int worldHasMirror(void);

#include "statesync_coop_pc.inc"
#include "statesync_world_pc.inc"
#include "statesync_resync_pc.inc"
#include "statesync_spectate_pc.inc"
#include "statesync_follow_pc.inc"

static void launchFrame(void);

/* the tests' stuck-screen check (testpass.py's online checks, docs/TESTING.md): the field hidden (portScreenLive:
   black, covered by a fade, a fade that never ends; not a battle or a map change) said once it has been for 300
   frames, every 600 after, when the picture shows again, and at the end (portStateSyncExitDrain) */
static unsigned sCoveredSince, sCoveredSaid;
static char sCoveredWhat[96];

static void screenFrame(void) {
    char what[96];
    unsigned n;
    if (portScreenLive(what, sizeof(what)) || strncmp(what, "not the field", 13) == 0) {
        if (sCoveredSince != 0 && G.frame - sCoveredSince >= 300) {
            ssLog("screen: shown again after %u frames covered (%s)", G.frame - sCoveredSince, sCoveredWhat);
        }
        sCoveredSince = 0;
        return;
    }
    if (sCoveredSince == 0) {
        sCoveredSince = G.frame;
        sCoveredSaid = 0;
    }
    snprintf(sCoveredWhat, sizeof(sCoveredWhat), "%s", what);
    n = G.frame - sCoveredSince;
    if (n >= 300 && (sCoveredSaid == 0 || n - sCoveredSaid >= 600)) {
        sCoveredSaid = n;
        ssLog("screen: covered %u frames (%s) map %s", n, what, gp->currentMapName);
    }
}

/* the host: its coins, star pieces and shines as they now are, to the guests (asked by sCountsAbs) */
static void sendCountsAbs(void) {
    int16_t c[3];
    uint8_t m[10]; /* (the counts, then their sequence: an older one is never taken after a newer) */
    if (!sCountsAbs || !ssNetIsHost() || !ssNetConnected() || !G.baseline || G.seq != SEQ_GAME || ssBattleBusy() ||
        modeHold()) {
        return;
    }
    sendDiffs(); /* (after this frame's own changes went out as deltas: the guests end where the host is) */
    if (worldHost()) {
        sCountsAbs = 0; /* (playing together the world's deltas carry the counts as they are) */
        return;
    }
    c[0] = pouchGetPtr()->coins;
    c[1] = pouchGetPtr()->starPieceCount;
    c[2] = pouchGetPtr()->shineSpriteCount;
    sAbsOut++;
    memcpy(m, c, sizeof(c));
    memcpy(m + 6, &sAbsOut, 4);
    ssNetSendRel(SS_R_COUNTS_ABS, m, sizeof(m));
    sCountsAbs = 0;
}

/* the frames after a Leave in which this game's screen is said whenever it changes (a guest left from the settings
   page saw its world go black behind it, r26/r32 online_leave_settings: what covered it) */
static int sLeaveScreenFrames;

static void leaveScreenFrame(void) {
    static int sLive = -2;
    static char sWhat[96];
    char what[96];
    int live;
    if (sLeaveScreenFrames <= 0 || gp == NULL) {
        sLive = -2;
        return;
    }
    sLeaveScreenFrames--;
    live = portScreenLive(what, sizeof(what));
    if (live != sLive || strcmp(what, sWhat) != 0) {
        sLive = live;
        snprintf(sWhat, sizeof(sWhat), "%s", what);
        printf("[sync] after the leave: this game's screen in %s: %s (seq %d%s)\n", gp->currentMapName, what,
               seqGetSeq(), gp->inBattle ? ", a battle" : "");
        fflush(stdout);
    }
    if (sLeaveScreenFrames % 60 == 0) {
        /* (and once a second: Mario's place, whether he's drawn, his keys: "no Mario in view" after a Leave) */
        MarioWork* m = marioGetPtr();
        if (m != NULL) {
            printf("[sync] after the leave: Mario at (%.0f, %.0f, %.0f), %s, keys %s\n", m->position.x,
                   m->position.y, m->position.z, (m->dispFlags & MARIO_DISP_FLAG_HIDDEN) ? "hidden" : "drawn",
                   marioChkKey() ? "on" : "off");
            fflush(stdout);
        }
    }
}

void ssRoomDeferredThaw(void);

static void deferredRestoreFrame(void) {
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return;
    }
    if (sRestoreWatchShow) {
        sRestoreWatchShow = 0;
        watchShow(0);
    }
    if (sRestoreCoopHide) {
        sRestoreCoopHide = 0;
        coopHideOwn(0);
    }
    if (sRestoreKeys) {
        sRestoreKeys = 0;
        if (!marioChkKey()) {
            marioKeyOn();
        }
    }
}

void portStateSyncGameFrame(void) {
    int p;

    leaveScreenFrame();
    menuTests();
    launchFrame();
    portOnlineEndFrame(); /* (the host gone, removed, left, the service unreachable: where now; online_end_pc.c) */
    portOnlineStatusFrame(); /* (the join's steps, the connection's quality: online_status_pc.c) */
    portLanFindFrame(); /* (0.6.0: a shown room said on the local network, the join page's listener: lan_find_pc.c) */
    ssBattleFieldFrame(); /* (on or off line: a battle taken from another game ends in the field all the same) */
    handoffFrame();       /* (the host hand-off's next step: on or off line, a switch leaves and comes back) */
    ssRoomDeferredThaw();
    deferredRestoreFrame();
    if (!portStateSyncOn()) {
        sFileRefuseFrom = 0;
        return;
    }
    fileRefusalFrame(); /* (a file of another kind refused: that player turned away, or this guest leaves) */
    if (!portStateSyncOn()) {
        return;
    }
    if (!G.frameEnded && G.frame > 0) {
        portStateSyncFrameEnd(); /* (the last frame's end never came: a loop of its own, a hook in its place) */
    }
    G.frame++;
    G.seq = seqGetSeq();
    G.frameEnded = 0;
    if (gp == NULL) {
        return;
    }
    screenFrame();
    /* the progress's copy: taken when a file's game starts (new, loaded, or a test's warp) */
    if (G.seq != G.lastSeq) {
        if (G.seq == SEQ_TITLE || G.seq == SEQ_LOAD || G.seq == SEQ_LOGO) {
            G.baseline = 0;
        }
        G.lastSeq = G.seq;
    }
    /* the Pit's floor this room is (taken as it's entered: a floor gone down by another player
       changes the shared word before this player follows) */
    if (G.seq == SEQ_GAME && G.pitSeq != SEQ_GAME && G.pitSeq != SEQ_BATTLE) {
        G.pitFloor = swByteGet(GSW_JON_FLOOR);
    }
    G.pitSeq = G.seq;
    if (!G.baseline && G.seq == SEQ_GAME) {
        if (!worldCarriedBegin()) {
            readProgress(&G.shadow); /* (a carried world's shadow kept: its differences are the next revision) */
        }
        G.baseline = 1;
        ssLog("a file's game began on %s, story %d: its progress is the shadow's", gp->currentMapName, gp->gsw0);
        if (ssNetConnected() && !G.watch) {
            sendSnapshot(SS_ALL); /* (another file here: merged again) */
        } else if (ssNetConnected() && coopTogether()) {
            /* (a watcher: no progress of its own to give, but the host's whole world to ask for, as a co-op
               guest's hello does. The host answers what its mirror holds, SS_R_WHAVE, and never sends it
               unasked: without this a watcher kept its own file's world, keys 0 to the host's 1, every digest
               "story differs", grad_spectate_play) */
            worldHello();
        }
    }
    {
        static int sRaidHeld;
        const int held = raidHold();
        if (sRaidHeld && !held) {
            ssProgressRebase(); /* (the raid's over, the game's own loadout back: not a change) */
            ssLog("raid: over: the progress is shared again");
        } else if (!sRaidHeld && held) {
            ssLog("raid: under way: the progress isn't shared until it's over");
        }
        sRaidHeld = held;
    }
    {
        static int sVersusHeld;
        const int held = versusHold();
        if (sVersusHeld && !held) {
            ssProgressRebase(); /* (the fight's over, the file's own loadout and words back: not a change) */
            ssLog("versus: over: the progress is shared again");
        } else if (!sVersusHeld && held) {
            ssLog("versus: under way: the progress isn't shared until it's over");
        }
        sVersusHeld = held;
    }
    {
        static int sLentHeld;
        const int held = lentHold();
        if (sLentHeld && !held) {
            ssProgressRebase(); /* (the run's over, the file's own pouch back: not a change) */
            ssLog("modes: lent loadout back: the progress is shared again");
        } else if (!sLentHeld && held) {
            ssLog("modes: a lent loadout: the progress isn't shared until it's given back");
        }
        sLentHeld = held;
    }
    {
        static int sLuaHeld;
        const int held = luaHold();
        if (sLuaHeld && !held) {
            ssProgressRebase(); /* (the Lua party mode's over: what each game got in it stays its own, not a change) */
            ssLog("luaparty: over: the progress is shared again");
        } else if (!sLuaHeld && held) {
            ssLog("luaparty: under way, each player apart: the progress isn't shared until it's over");
        }
        sLuaHeld = held;
    }
    if (G.snapOwed != 0 && !modeHold()) {
        /* (the whole progresses asked for while a mode held it: the file's own now) */
        const unsigned owed = G.snapOwed;
        int p;
        G.snapOwed = 0;
        if (G.baseline && ssNetConnected() && !G.watch) {
            if (owed & 1u) {
                sendSnapshot(SS_ALL);
            } else {
                for (p = 1; p <= SS_PLAYERS; p++) {
                    if (owed & (1u << p)) {
                        sendSnapshot(p);
                    }
                }
            }
        }
    }
    resumeMergeFrame(); /* (a resumed session's merge both ways, its own changes out first) */
    if (ownDiffsOk()) {
        ownDiffsArea();
        if (ssNetConnected() && !G.watch) {
            sendDiffs(); /* (a co-op guest's too: an item it uses from its own menu is the shared pouch's) */
            corruptProgress(); /* (tests: this game's progress put wrong on purpose, unsaid: $TTYD_SYNC_CORRUPT) */
        } else {
            /* not connected: the changes wait in the shadow's difference until the session
               (the new session's merge carries them) */
        }
    }
    lifecycleTest(); /* (tests: $TTYD_SYNC_BACKGROUND_AT, a phone's app to the background and back) */
    roomPace(); /* (a room's: each link's pace from where everyone is, before this frame's places go) */
    if (!ssBattleBusy() && !gp->inBattle && G.baseline && !modeHold()) {
        flushDeferred(); /* (before this frame's pump: what waited is taken before anything newer comes) */
    }
    ssNetPump(G.frame);
    rosterFrame(); /* (the host: who's in the room, their names, to everyone on a change) */
    if (sCountsAbs) {
        sendCountsAbs();
    }
    if (G.frame % SEND_EVERY == 0 && ssNetConnected() && !coopSendsEveryFrame()) {
        sendPlayer(); /* (a co-op host's: every frame, at the frame's end, portStateSyncFrameEnd) */
    }
    if (G.frame % 300 == 0 && ssNetConnected() && G.baseline && !modeHold()) {
        /* (none while a mode holds the progress: a co-op guest took the host's lent versus loadout as the
           host's progress when the digests differed, and kept it after: pm64x_online_versus) */
        DigestMsg d;
        if (ssNetIsHost()) {
            /* the host's counts just before its digest, never just after: a guest compares the digest as it
               comes, and with the counts a frame behind it, a guest back from away (its coins merged into the
               host's, the host's older counts taken meanwhile) differed at two digests running: "DRIFT
               progress: pouch differs" (the online soak's seed 101) */
            sCountsAbs = 1;
            sendCountsAbs();
        }
        readProgress(&G.scratch);
        digestAll(&G.scratch, &d);
        d.flags = progressSettled() ? DIGEST_SETTLED : 0;
        ssNetSendRel(SS_R_DIGEST, &d, sizeof(d));
    }
    pickBattlePeer();
    roomFrame();
    watchFrame();
    joinMenuFrame(); /* (a Start menu up at the join: closed for the player) */
    coopSeatsFrame();
    coopMarioMenuFrame();
    coopFollowFrame();
    coopOwnFrame(); /* (each guest's own character: the host's hold, the guest's own walk) */
    coopActFrame(); /* (the guests' field actions: answers waited for, the host's watched ones) */
    resyncFrame();  /* (a guest's auto resync: the host's whole state again when the small heals didn't do) */
    followFrame();  /* (tests: where this game is, each time it changes: statesync_follow_pc.inc) */
    coopSaveFrame();
    if (coopPeopleFrame()) {
        return; /* (this game left: the room is over, online_end_pc.c asks where to go) */
    }
    if (G.frame % 60 == 30) {
        resumeWrite(0); /* (the session's file, for coming back after a crash: when it changed) */
    }
    /* (coopPeopleFrame above: the players list, the host gone, removals, welcome back: statesync_coop_pc.inc) */
    coopHostLog();
    if (portStateSyncSoloOnly() != NULL && ssNetConnected()) {
        ssLog("solo: %s: off line", portStateSyncSoloOnly());
        portCoopNotice(portStateSyncSoloOnly());
        portStateSyncLeave();
        return;
    }
    if (sLabLeave && ssNetConnected()) {
        sLabLeave = 0;
        ssLog("labs: the host plays a mode that is a Lab here (off): off line");
        portCoopNotice("The host is playing an experimental mode. Turn it on in Settings to join.");
        portStateSyncLeave();
        return;
    }
    modesFrame();
    ssBattleFrame(G.frame, ssSameRoom());
    interpStep();
    /* the ghosts: every other player in this room, with their partner */
    for (p = 1; p <= SS_PLAYERS; p++) {
        Other* o = &G.pl[p];
        const int slot = otherIndex(p);
        SsGhostPose me, partner, luigi;
        int hasPartner = 0, hasLuigi = 0;
        if (p == ssNetMe() || slot < 0) {
            continue;
        }
        /* (a co-op guest has no character of its own here: the host's game draws the one it plays) */
        if (hereIn(p) && !G.pl[p].info.watch && !G.pl[p].info.coop && !gp->inBattle &&
            interpolate(p, &me, &partner, &hasPartner, &luigi, &hasLuigi)) {
            if (p == 1) {
                coopOwnNewest(&partner, &hasPartner, &luigi, &hasLuigi); /* (a co-op guest's own character) */
            }
            coopHelperGhosts(p, slot, (portStateSyncCoopGuest() || (G.watch && coopTogether())) && p == 1);
            ssGhostDraw(slot, 0, &me);
            if (me.costume > 0) {
                portCostumeWantOther(me.costume); /* (its pose loaded here too: else it's never drawn) */
            }
            if (hasPartner) {
                ssGhostDraw(slot, 1, &partner);
            } else {
                ssGhostHide(slot, 1);
            }
            if (hasLuigi) {
                ssGhostDraw(slot, 2, &luigi);
            } else {
                ssGhostHide(slot, 2);
            }
            if (!o->ghostShown) {
                ssLog("ghost: player %d is here in %s", p, gp->currentMapName);
            }
            o->ghostShown = 1;
            if (G.frame % G.logEvery == 0) {
                MarioWork* mario = marioGetPtr();
                ssLog("ghost: player %d at (%.1f, %.1f, %.1f) dir %.0f %s/%s partner %s/%s at (%.1f, %.1f, %.1f); me at "
                      "(%.1f, %.1f, %.1f)",
                      p, me.x, me.y, me.z, me.dir, me.model, me.anim, hasPartner ? partner.model : "-",
                      hasPartner ? partner.anim : "-", hasPartner ? partner.x : 0.0f, hasPartner ? partner.y : 0.0f,
                      hasPartner ? partner.z : 0.0f, mario->position.x, mario->position.y, mario->position.z);
            }
        } else if (o->ghostShown) {
            o->ghostShown = 0;
            ssGhostHide(slot, -1);
            ssLog("ghost: player %d gone (%s)", p, present(p) ? o->info.map : "not here");
        }
    }
    if (portStateSyncCoopGuest()) {
        ndGuestFrame(1); /* (the delay log: this guest's own character as drawn now) */
    }
    if (G.frame % G.logEvery == 0) {
        unsigned long long d[2] = {0, 0};
        const SsPeer* bp = ssPeer();
        char progress[40];
        if (G.baseline) {
            readProgress(&G.scratch);
            digest(&G.scratch, &d[0], &d[1]);
        }
        /* (a party game's or a battle's isn't the shared progress: held, so a log's last progress line is
           the field's, as portStateSyncExitDrain's; a test that ends with a game still in the versus ring or
           a battle compares what was shared before it) */
        if (G.baseline && (modeHold() || ssBattleBusy() || gp->inBattle)) {
            snprintf(progress, sizeof(progress), "held (%s)", gp->inBattle || ssBattleBusy() ? "a battle" : "a party game");
        } else {
            snprintf(progress, sizeof(progress), "%016llx/%016llx", d[0], d[1]);
        }
        ssLog("status: %s seq %d map %s story %d coins %d keys %d | peer %s %s | owns %d | progress %s | "
              "merges %u applied %u sent %u | %s",
              ssNetIsHost() ? "host" : "guest", G.seq, gp->currentMapName, gp->gsw0, pouchGetPtr()->coins,
              G.seq == SEQ_GAME ? (int)marioChkKey() : -1, ssNetConnected() ? "linked" : "not linked",
              bp->valid ? bp->map : "-", G.owns, progress, G.merges, G.applied, G.sentOps, ssNetSummary());
        if (G.baseline && (worldHost() || worldMirrorHeld())) {
            char world[256];
            worldStatus(world, sizeof(world));
            ssLog("status: %s", world);
        }
    }
}

/* a test game's last frame (fingerprint_pc.c portTestExit): its reliable messages delivered, and its
   progress as it ends, after what came meanwhile (the logs' last progress line) */
void portStateSyncExitDrain(void) {
    unsigned long long d[2] = {0, 0};
    if (!G.on || gp == NULL) {
        return;
    }
    ssNetDrain(4000);
    if (sCoveredSince != 0) {
        ssLog("screen: at the end, covered %u frames (%s) map %s", G.frame - sCoveredSince, sCoveredWhat,
              gp->currentMapName);
    } else {
        ssLog("screen: at the end, shown (seq %d map %s battle %d)", G.seq, gp->currentMapName, (int)gp->inBattle);
    }
    if (G.baseline && !modeHold() && !ssBattleBusy() && !gp->inBattle) { /* (a party game's or a battle's isn't progress) */
        readProgress(&G.scratch);
        digest(&G.scratch, &d[0], &d[1]);
        ssLog("status: at the end, map %s story %d coins %d | progress %016llx/%016llx", gp->currentMapName, gp->gsw0,
              pouchGetPtr()->coins, d[0], d[1]);
    }
    {
        /* (the desyncs this session found and healed: the tests count them) */
        unsigned found, healed, unhealed;
        ssRoomDesyncCounts(&found, &healed, &unhealed);
        ssLog("desync: rooms %u found, %u healed, %u can't be | progress %u healed | battle stages %u healed", found,
              healed, unhealed, G.progressDrifts, ssBattleStageDrifts());
    }
    /* (the connections closed now: the others see this game go at once, never a connection left open and
       silent while the program winds down, dropped as "quiet" seconds later) */
    ssNetStop();
}

/* the frame's end (marioStMain, after every system's update): the host's word to its co-op guests every frame,
   as the frame left it (its guests' characters moved by the controllers it just played); a room's batch; the
   tests' pace (where a real game waits for the screen) */
void portStateSyncFrameEnd(void) {
    if (!portStateSyncOn() || G.frameEnded) {
        return;
    }
    G.frameEnded = 1;
    worldPinFrame(); /* (a guest playing together: its game's world the host's again, before the draw) */
    if (gp != NULL && ssNetConnected() && coopSendsEveryFrame()) {
        sendPlayer();
    }
    if (gp != NULL && ssNetConnected()) {
        coopOwnSend(); /* (a co-op guest: its own character as this frame left it) */
        if (portStateSyncCoopGuest() && portStateSyncCoopLocalSeat() != 0) {
            ndGuestFrame(1); /* (the delay log: walked here, it's drawn as this frame's update left it) */
        }
    }
    ssNetFrameEnd();
    {
        /* $TTYD_SYNC_PACE=<fps> (tests): two unpaced test games ($TTYD_FAST) kept to one rate, so
           their frames line up roughly in time as two players' would */
        static double sNext;
        static int sPace = -1;
        if (sPace < 0) {
            const char* v = getenv("TTYD_SYNC_PACE");
            sPace = v != NULL ? (int)strtol(v, NULL, 10) : 0;
        }
        if (sPace > 0 && portStateSyncCatchUp() == 1) { /* (catching up a shared battle: as fast as it can) */
            const double now = (double)ssNetMs();
            if (sNext == 0.0 || now - sNext > 500.0) {
                sNext = now;
            }
            sNext += 1000.0 / sPace;
            if (now < sNext - 1.0) {
                ssNetSleep((int)(sNext - now)); /* (a sleep: a wait would end at once on what came meanwhile) */
            }
        }
    }
}

void portStateSyncApplyPad(PADStatus* pads) {
    if (!G.on) {
        return;
    }
    if (portStateSyncCoopHost() && gp != NULL && !gp->inBattle) {
        ssNetPoll(); /* (the guests' controller frames come since the frame's pump: played now, not next frame) */
    }
    coopApplyPad(pads);
    ssBattleApplyPad(pads);
}

/* ---- the Start menu's (pause_online_aurora.c; port/include/port/statesync.h) ---- */

int ssNetFailed(void); /* statesync_net_pc.c */

/* on from the menu: this game's progress is the shadow's at its next field frame, merged with the
   other's once they're there */
static void menuStarted(void) {
    portOnlineEndStale(); /* (the last room's leave window: over, this is a new session) */
    G.on = 1;
    G.lastSeq = -1;
    G.baseline = 0;
    memset(G.pl, 0, sizeof(G.pl));
    memset(G.sessEpoch, 0, sizeof(G.sessEpoch));
    lookForgetAll();
    ssModesReset();
    G.rosterHash = 0;
    G.battlePeer = 0;
    G.map[0] = '\0';
    G.owns = 0;
    watchSet();
}

static const char* sSoloNote;

/* the last Host or Join as asked (Try again: portStateSyncRetry) */
static struct {
    int kind; /* 0 none, 1 host, 2 join */
    int byAddress, port, watch;
    char text[128];
} sLastAsk;

static char sHostCode[16]; /* the next Host's room code (a resumed room's), "" a new one */
static void resumeForget(void);

int portStateSyncRetry(void) {
    const int kind = sLastAsk.kind;
    char text[sizeof(sLastAsk.text)];
    snprintf(text, sizeof(text), "%s", sLastAsk.text);
    portStateSyncLeave(); /* (the failed one off first) */
    if (kind == 1) {
        return portStateSyncHost(sLastAsk.byAddress, sLastAsk.port);
    }
    if (kind == 2) {
        portStateSyncWatchNext(sLastAsk.watch);
        return portStateSyncJoin(text);
    }
    return 0;
}

int portStateSyncHost(int byAddress, int port) {
    if (portStateSyncOn()) {
        return 1;
    }
    sLastAsk.kind = 1;
    sLastAsk.byAddress = byAddress;
    sLastAsk.port = port;
    if ((sSoloNote = portStateSyncSoloOnly()) != NULL) {
        return 0; /* (portStateSyncNote says why) */
    }
    /* (a room resumed after this game closed: the same code, so its players, waiting for it, find it again) */
    if (!ssNetBegin(1, !byAddress, !byAddress && sHostCode[0] != '\0' ? sHostCode : NULL, port)) {
        return 0;
    }
    menuStarted();
    return 1;
}

/* 0.6.0 (friends by code, port/include/port/online_social.h): a room hosted again under a code this game
   hosted before, so the friends who keep it find it */
int portStateSyncHostCode(const char* code) {
    int ok;
    snprintf(sHostCode, sizeof(sHostCode), "%s", code);
    ok = portStateSyncHost(0, 0);
    sHostCode[0] = '\0';
    return ok;
}

int portStateSyncJoin(const char* text) {
    char code[16];
    int n = 0;
    const char* c;
    if (portStateSyncOn()) {
        return 1;
    }
    sLastAsk.kind = 2;
    sLastAsk.watch = sWatchNext;
    snprintf(sLastAsk.text, sizeof(sLastAsk.text), "%s", text);
    if ((sSoloNote = portStateSyncSoloOnly()) != NULL) {
        return 0;
    }
    /* a code: 8 of the code's characters (a dash and spaces left out); anything else an address */
    for (c = text; *c != '\0' && n < 15; c++) {
        if (*c != '-' && *c != ' ') {
            code[n++] = *c;
        }
    }
    code[n] = '\0';
    if (!ssNetBegin(0, n == 8 && strchr(text, '.') == NULL && strchr(text, ':') == NULL, text, 0)) {
        return 0;
    }
    menuStarted();
    return 1;
}

void portStateSyncAppQuit(void) {
    if (!G.on) {
        return;
    }
    ssLog("quit: the app closes on purpose: this game leaves the room first (the others told at once%s)",
          ssNetIsHost() && portStateSyncSuccessionCan(0) ? ", the room passed on" : "");
    portStateSyncLeave();
}

void portStateSyncLeave(void) {
    if (!G.on) {
        return;
    }
    ssBattleStop();
    ssRoomStop();
    ssModesReset();
    ssGhostHide(-1, -1);
    coopLeave();
    ssNetStop();
    sLeaveScreenFrames = 600; /* (its screen said for ten seconds: leaveScreenFrame) */
    resumeForget(); /* (a Leave: nothing to come back to) */
    deferClear();
    portLockstepDayOverride = 0; /* (this game's own day again) */
    sAbsAny = 0;
    worldReset();
    G.on = 0;
    G.baseline = 0;
    memset(G.pl, 0, sizeof(G.pl));
    G.battlePeer = 0;
    G.owns = 0;
    if (G.watch && gp != NULL) {
        if (seqGetSeq() == SEQ_GAME && !gp->inBattle) {
            watchShow(0);
            if (!marioChkKey()) {
                marioKeyOn();
            }
        } else if (gp->inBattle || seqGetSeq() == SEQ_BATTLE || seqGetSeq() == SEQ_MAP_CHANGE) {
            sRestoreWatchShow = 1;
            sRestoreKeys = 1;
        } else {
            watchShow(0);
        }
    }
    if (gp != NULL) {
        watchHudPin(0);
    }
    G.watch = 0;
}

int portStateSyncPhase(void) {
    if (!portStateSyncOn()) {
        return ssNetNote()[0] != '\0' ? PORT_SYNC_FAILED : PORT_SYNC_OFF;
    }
    if (ssNetConnected()) {
        return PORT_SYNC_LINKED;
    }
    return ssNetFailed() ? PORT_SYNC_FAILED : PORT_SYNC_WAITING;
}

const char* portStateSyncCode(void) {
    return ssNetCode();
}

int portStateSyncPort(void) {
    return ssNetPort();
}

const char* portStateSyncNote(void) {
    if (sSoloNote != NULL && !G.on) {
        return sSoloNote;
    }
    return ssNetNote();
}

/* ---- a phone's app in the background, and a session resumed after the game closed ----
 * (docs/STATE_SYNC.md "Leaving and coming back"; port/include/port/statesync.h) */

static struct {
    int linked;                /* this session has been linked (worth coming back to) */
    unsigned long long writtenAt;
    SsResumeFile last;         /* as last written (its "at" left out of the comparison) */
    int offer;                 /* 0 not looked yet, 1 there, 2 none */
    SsResumeFile offered;
} sRes;

/* the session as it stands, to <user>/online_resume.txt when it changed (or a minute went by, or now) */
static void resumeWrite(int now) {
    SsResumeFile r;
    int p;
    memset(&r, 0, sizeof(r));
    if (!G.on || !ssNetResumeInfo(&r.net)) {
        return;
    }
    sRes.linked |= ssNetConnected();
    if (!sRes.linked) {
        return; /* (never in the room yet: a Join again is the same) */
    }
    r.watch = G.watch;
    r.player = ssNetMe();
    r.seat = r.player >= 1 ? seatOf(r.player) : 0;
    snprintf(r.hostName, sizeof(r.hostName), "%s", portStateSyncPlayerName(1));
    if (ssNetIsHost()) {
        for (p = 2; p <= SS_PLAYERS; p++) {
            r.lastSeat[p] = seatOf(p) != 0 ? seatOf(p) : K.lastSeat[p];
        }
        r.hostSeat = K.hostSeat;
        r.succ = portStateSyncSuccessionCan(0); /* (then every 2 s: its "at" says when this game went) */
    }
    if (!now && !memcmp(&r, &sRes.last, sizeof(r)) && ssNetMs() - sRes.writtenAt < (r.succ ? 2000 : 60000)) {
        return;
    }
    sRes.last = r;
    sRes.writtenAt = ssNetMs();
    ssResumeWrite(&r);
}

static void resumeForget(void) {
    if (sRes.linked || sRes.writtenAt != 0) {
        ssLog("resume: the session's file let go (a Leave)");
    }
    ssResumeDelete();
    memset(&sRes, 0, sizeof(sRes));
    sRes.offer = 2; /* (this run's own session is over: nothing to offer) */
}

void portStateSyncBackground(int state) {
    if (!G.on) {
        return;
    }
    if (state == PORT_SYNC_APP_AWAY || state == PORT_SYNC_APP_SUSPEND) {
        /* the others told first (the message out before the app is held), the file as it is now (the
           system may end an app in the background without a word) */
        handoffAway(); /* (a phone's room, hosted here: to the guest with the best link, its go with it) */
        coopAwaySend(1);
        resumeWrite(1);
        ssNetBackground(1, state == PORT_SYNC_APP_SUSPEND);
        return;
    }
    handoffBack(); /* (a hand-off begun as it went: its wait for the new host counts from now) */
    if (K.awaySelf) {
        ssNetBackground(0, 0); /* (connected again first: the word that it's back goes with the resume) */
        coopAwaySend(0);
    }
}

/* tests: $TTYD_SYNC_BACKGROUND_AT=<frame>:<ms>[:close|:kill|:crash|:quit] the app to the background at that frame
   (b<step>: at a shared battle's step) for ms, as a phone's: the others told, then the game held that long
   (Android's: its connections kept); close (iOS's): its connections closed too, then held; kill: the system
   ends it there (no Leave: its session's file stays); crash: it ends at once, without even the word */
static struct {
    int read, at, step, ms, stepHit;
    char mode[8];
} sLife = {0, -1, -1};

static void lifecycleGo(int ms, const char* mode);

void ssLifecycleBattleStep(unsigned step) {
    if (sLife.step >= 0 && (int)step >= sLife.step) {
        sLife.step = -1;
        sLife.stepHit = 1; /* (at the next frame's start: never in the middle of the battle's own step) */
    }
}

static void lifecycleTest(void) {
    if (!sLife.read) {
        const char* v = getenv("TTYD_SYNC_BACKGROUND_AT");
        const char* c = v != NULL ? strchr(v, ':') : NULL;
        sLife.read = 1;
        if (c != NULL) {
            const char* m = strchr(c + 1, ':');
            if (v[0] == 'b') {
                sLife.step = (int)strtol(v + 1, NULL, 10);
            } else {
                sLife.at = (int)strtol(v, NULL, 10);
            }
            sLife.ms = (int)strtol(c + 1, NULL, 10);
            snprintf(sLife.mode, sizeof(sLife.mode), "%s", m != NULL ? m + 1 : "");
        }
    }
    if (!sLife.stepHit && (sLife.at < 0 || G.frame != (unsigned)sLife.at)) {
        return;
    }
    sLife.at = -1;
    sLife.stepHit = 0;
    lifecycleGo(sLife.ms, sLife.mode);
}

static void lifecycleGo(int ms, const char* mode) {
    ssLog("test: the app to the background at frame %u for %d ms%s%s", G.frame, ms, mode[0] ? ", " : "", mode);
    if (!strcmp(mode, "quit")) {
        ssLog("test: the app quits on purpose (the window closed)");
        portStateSyncAppQuit(); /* (as vi_aurora.c's AURORA_EXIT) */
        fflush(stdout);
#ifdef TTYD_BACKEND_AURORA
        portMemGuardQuit(); /* (the memory guard's record and the run's peak: a clean end) */
#endif
        _Exit(0);
    }
    if (!strcmp(mode, "crash")) {
        ssLog("test: the game ends at once (a crash: no word, no Leave)");
        fflush(stdout);
        _Exit(0);
    }
    portStateSyncBackground(!strcmp(mode, "close") ? PORT_SYNC_APP_SUSPEND : PORT_SYNC_APP_AWAY);
    if (!strcmp(mode, "kill")) {
        ssLog("test: the system ends the app in the background (no Leave)");
        fflush(stdout);
        _Exit(0);
    }
    ssNetSleep(ms); /* (the game's thread held, as the system holds a phone's app) */
    ssLog("test: the app in front again");
    portStateSyncBackground(PORT_SYNC_APP_BACK);
}

int portStateSyncResumeOffer(char* hostName, size_t cap, int* hosted) {
    if (G.on) {
        return 0;
    }
    if (sRes.offer == 0) {
        sRes.offer = ssResumeRead(&sRes.offered) ? 1 : 2;
        if (sRes.offer == 1) {
            ssLog("resume: this game closed in a room %lld s ago without leaving it: offered (%s)",
                  ssResumeNow() - sRes.offered.at,
                  sRes.offered.net.host ? "its host: the same room again" : "a player: back in their seat");
        }
    }
    if (sRes.offer != 1 || ssResumeNow() - sRes.offered.at > ssResumeMaxS()) {
        return 0;
    }
    if (hostName != NULL && cap > 0) {
        snprintf(hostName, cap, "%s", sRes.offered.hostName);
    }
    if (hosted != NULL) {
        *hosted = sRes.offered.net.host;
    }
    return 1;
}

void portStateSyncResumeForget(void) {
    ssResumeDelete();
    sRes.offer = 2;
}

/* a host gone this long (seconds) has its room hosted on by a guest when it had one named (succession: the first
   takes it 15 s after the relay says the host's place is empty; tests: $TTYD_SYNC_SUCCESSION_WAIT=<s>) */
static long long resumeSuccS(void) {
    const char* v = getenv("TTYD_SYNC_SUCCESSION_WAIT");
    return v != NULL && atoi(v) > 0 ? atoi(v) : 10;
}

int portStateSyncResume(void) {
    SsResumeFile r;
    int ok;
    if (G.on || !portStateSyncResumeOffer(NULL, 0, NULL)) {
        return 0;
    }
    r = sRes.offered;
    sRes.offer = 2;
    if (r.net.host && r.net.room && r.succ && ssResumeNow() - r.at >= resumeSuccS()) {
        /* a host gone long enough for its guests' succession (one of them hosts the room on from its own game, with
           this game's session and ticket): back as a player, a new one, never with that ticket (it would take the
           room back from the one hosting it, its world from before it went) */
        ssLog("resume: this game hosted the room and went %lld s ago: a player named to host on after it has the "
              "room by now (succession): joining it as a player",
              ssResumeNow() - r.at);
        ok = portStateSyncJoin(r.net.where);
        ssLog("resume: back in the room this game hosted, as a player: %s", ok ? "on" : portStateSyncNote());
        if (ok) {
            sRes.linked = 1;
        }
        return ok;
    }
    ssNetResumeSet(r.net.nonce, r.net.ticket, r.net.asPeer, r.net.host ? r.net.peers : NULL);
    if (r.net.host) {
        /* (each player's seat theirs again as they come back: coopSeatsFrame) */
        memcpy(K.lastSeat, r.lastSeat, sizeof(K.lastSeat));
        K.hostSeat = r.hostSeat;
        snprintf(sHostCode, sizeof(sHostCode), "%s", r.net.room ? r.net.where : "");
        ok = portStateSyncHost(!r.net.room, r.net.port);
        sHostCode[0] = '\0';
    } else {
        if (r.net.room && r.seat >= 1) {
            /* ("Welcome back: you're 2P again." when the host gives the seat back) */
            snprintf(K.lastRoom, sizeof(K.lastRoom), "%.4s-%s", r.net.where, r.net.where + 4);
            K.lastMySeat = r.seat;
            K.welcomed = 0;
        }
        portStateSyncWatchNext(r.watch);
        ok = portStateSyncJoin(r.net.where);
    }
    ssLog("resume: %s the room this game was in (player %d, seat %d): %s",
          r.net.host ? "hosting again" : "back in", r.player, r.seat, ok ? "on" : portStateSyncNote());
    if (ok) {
        sRes.linked = 1; /* (it was: its file is kept while it comes back) */
    }
    return ok;
}

/* ---- invite links and the launcher ---- */

static int sameNoCase(const char* a, const char* b, size_t n) {
    size_t i;
    for (i = 0; i < n; i++) {
        const int x = a[i] >= 'a' && a[i] <= 'z' ? a[i] - 32 : a[i];
        const int y = b[i] >= 'a' && b[i] <= 'z' ? b[i] - 32 : b[i];
        if (x != y) {
            return 0;
        }
        if (x == '\0') {
            return 1;
        }
    }
    return 1;
}

/* papercut://join/K7P2-QX9M (any case, the dash or none, anything after a / ? or # left out) */
int portStateSyncInviteCode(const char* url, char* out, size_t size) {
    char code[PORT_ONLINE_CODE_LENGTH + 1];
    size_t n = 0;
    const char* p;
    if (url == NULL || size < sizeof(code) || !sameNoCase(url, "papercut:", 9)) {
        return 0;
    }
    for (p = url + 9; *p == '/'; p++) {
    }
    if (!sameNoCase(p, "join/", 5)) {
        return 0;
    }
    for (p += 5; *p != '\0' && *p != '/' && *p != '?' && *p != '#'; p++) {
        const char c = *p >= 'a' && *p <= 'z' ? (char)(*p - 32) : *p;
        if (c == '-') {
            continue;
        }
        if (strchr(PORT_ONLINE_CODE_CHARS, c) == NULL || n >= PORT_ONLINE_CODE_LENGTH) {
            return 0;
        }
        code[n++] = c;
    }
    if (n != PORT_ONLINE_CODE_LENGTH) {
        return 0;
    }
    code[n] = '\0';
    snprintf(out, size, "%s", code);
    return 1;
}

int portStateSyncInviteLink(char* out, size_t size) {
    const char* code = ssNetCode();
    if (code[0] == '\0') {
        return 0;
    }
    snprintf(out, size, "papercut://join/%s", code);
    return 1;
}

static struct {
    int set, host, byAddress, port, watch;
    char code[128];
} sLaunch;

void portStateSyncLaunch(int host, int byAddress, const char* code, int port, int watch) {
    sLaunch.set = 1;
    sLaunch.host = host;
    sLaunch.byAddress = byAddress;
    sLaunch.port = port;
    sLaunch.watch = watch;
    snprintf(sLaunch.code, sizeof(sLaunch.code), "%s", code != NULL ? code : "");
}

/* each frame: the launcher's choice once the game runs ($TTYD_SYNC_INVITE: a link's, tests); and
   an invite link that came while it runs (Aurora: invite.cpp), told once (the Start menu's Online
   tab offers its room: it never joins by itself) */
#ifdef TTYD_BACKEND_AURORA
int portOnlinePeekInvite(char* out, size_t size); /* invite.cpp */
#endif
static void launchFrame(void) {
    static int sRead;
    if (!sRead) {
        const char* link = getenv("TTYD_SYNC_INVITE");
        char code[16];
        sRead = 1;
        if (link != NULL && *link) {
            if (portStateSyncInviteCode(link, code, sizeof(code))) {
                /* (the room's half only: logs go out with crash reports) */
                ssLog("invite: a link to room %.4s-****: joining it", code);
                portStateSyncLaunch(0, 0, code, 0, 0);
            } else {
                ssLog("invite: not an invite link");
            }
        }
    }
    {
        /* tests ($TTYD_SYNC_RESUME=1): the Multiplayer page's "Rejoin" taken at once, as a player would (a game
           relaunched after it was ended in a room) */
        static int sResumeLooked;
        const char* v = getenv("TTYD_SYNC_RESUME");
        char who[SS_NAME];
        int hosted = 0;
        if (!sResumeLooked && v != NULL && *v == '1' && !G.on && gp != NULL && G.frame == 0) {
            sResumeLooked = 1;
            if (portStateSyncResumeOffer(who, sizeof(who), &hosted)) {
                ssLog("test: the Multiplayer page's %s", hosted ? "Open your room again" : "Rejoin your last room");
                portStateSyncResume();
            } else {
                ssLog("test: nothing to resume");
            }
        }
    }
    if (sLaunch.set && !G.on) {
        int ok;
        sLaunch.set = 0;
        portStateSyncWatchNext(sLaunch.watch);
        ok = sLaunch.host ? portStateSyncHost(sLaunch.byAddress, sLaunch.port) : portStateSyncJoin(sLaunch.code);
        ssLog("launch: %s%s: %s", sLaunch.host ? "host" : sLaunch.watch ? "watch" : "join",
              sLaunch.host ? (sLaunch.byAddress ? " by address" : " a room") : "",
              ok ? "on" : portStateSyncNote());
        if (ok && sLaunch.host && !sLaunch.byAddress) {
            portCoopNotice("Your room is open: its code is in the Start menu, Multiplayer, Online.");
        }
    }
#ifdef TTYD_BACKEND_AURORA
    {
        static char sTold[16];
        static unsigned sAt;
        char code[16];
        if (++sAt % 30 == 0 && !G.on && portOnlinePeekInvite(code, sizeof(code)) && strcmp(code, sTold) != 0) {
            snprintf(sTold, sizeof(sTold), "%s", code);
            portCoopNotice("An invite link came: the Start menu's Multiplayer page offers its room.");
        }
    }
#endif
}

/* the party modes (their own file, included) */
#include "statesync_modes_pc.inc"
#include "statesync_handoff_pc.inc"
_Static_assert(M_HANDOFF == SS_R_HANDOFF_WORD, "the hand-off's word is never passed on (shared)");

/* every message's size, the same in every build (port/statesync.h WIRE_SIZE) */
WIRE_SIZE(PlayerMsg, 584); /* (536 before 0.6.0's title: PLAYER_MIN; 568 before 0.7.0's light places, 572 before
                              its house doors, 576 before their places) */
_Static_assert(offsetof(PlayerMsg, title) == 536, "an older game's PLAYER message is the start of this one");
WIRE_SIZE(RosterEntry, 40);
WIRE_SIZE(Stats, 98);
WIRE_SIZE(Progress, 8368);
WIRE_SIZE(DigestMsg, 40);
