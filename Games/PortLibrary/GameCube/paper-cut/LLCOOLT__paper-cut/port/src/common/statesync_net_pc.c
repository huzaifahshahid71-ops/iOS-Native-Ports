/* "Sync what matters" online play's connections (port/include/port/statesync.h).
 *
 * By address, the host listens and up to three guests connect to it (players
 * 2, 3 and 4; each connects again when its connection drops). A guest has one
 * connection, to the host; everything between two guests goes through the
 * host's game (statesync_pc.c forwards it, tagged with the player it came
 * from). Messages are [u32 length][u8 type][payload]. Two kinds:
 * - unreliable (the players' places, the room's NPCs): the latest wins, a lost
 *   one is replaced by the next;
 * - reliable (story flags, the pouch, defeats, the shared battle's input):
 *   numbered, kept until the other side acknowledges them, sent again when the
 *   acknowledgement doesn't come (go-back-N), taken in order exactly once. A
 *   reconnect resends what the other side is missing, so a drop loses nothing.
 * Each connection (a Peer: the host has one per guest) has its own numbering,
 * log, hello and check (the same build, disc and mods, or refused). Every message but the hello goes through
 * $TTYD_NET_FAULTS (drop, dup, reorder, delay, disconnects;
 * port/online_faults.h), which the reliable layer must come through intact;
 * a disconnect_at drops every connection of that game.
 *
 * Each game has a random session id (its hello's nonce). A hello with an id
 * the other side hasn't seen is a new session: both forget the numbering and
 * the game side merges the whole progress again (ssOnSession(player, 1)).
 * The host gives each guest its player number in its hello's answer, and
 * keeps it for that guest's session id: a guest that comes back is the same
 * player. A fifth game is turned away.
 *
 * Or by a room on the relay (docs/ONLINE_RELAY.md), as 0.4's
 * rooms: a code ROOM-SECRET, the relay told only the room's half. Up to four
 * there too: the relay's guest place (player 2) and its two peer places
 * (players 3 and 4, and watchers, which never take the guest's), each with a
 * key of its own with the host (below, "a room's frames"). The
 * relay's WebSocket (online_ws_pc.c) carries frames [u32 length][u8 kind]
 * [data]: the key's two rounds (EC J-PAKE from the secret half,
 * online_seal_pc.c), then only sealed ones (ChaCha20-Poly1305, the stream's
 * count), each holding one of the messages above. The relay counts messages,
 * so the frames go in batches, one relay message per player: what a player
 * does at the next 3 game frames (and whenever this game waits for the
 * other), places and upkeep at that player's pace (below, "a room's
 * batches"). Its
 * "peer" (both in the room) starts the key again, "gone" ends the session
 * until they're back; a dropped connection takes its place again with the
 * relay's ticket. The reliable messages come through all of it as above.
 * $TTYD_SYNC_TEST_RELAY=<address>:<port> (tests, the headless build, which
 * has no WebSocket or sealing): the same rooms on a local stand-in for the
 * relay over plain TCP (local test tools), nothing sealed. */
#undef select /* port_prefix.h's rename for the game (tik_05.c): this is the host's */
#include "port/statesync.h"
#include "port/online.h"
#include "port/online_faults.h"
#include "port/online_ice.h"
#include "port/online_link.h"
#include "port/online_status.h"
#include "port/online_sock.h"
#include "port/online_social.h"
#include "port/pixl.h"
#include "port/pm64.h"
#include "port/gameplus.h"
#include "port/settings.h" /* the host's must-match settings, the guest's for the session (joinAdopt) */
#include "port/spm.h"
#include "port/superluigi.h" /* Luigi's partners: every player or none ("luigip") */
#include "port/versions.h"

#ifdef PORT_MODS
#include "port/mods.h"
#endif

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

/* the headless build's fuzzer of the online messages (statesync_fuzz_pc.inc, at the end) */
#ifndef TTYD_BACKEND_AURORA
static void fzSeen(int type, const uint8_t* p, size_t n);
static void fzPump(unsigned frame);
static void fzLinkHere(void);
#define FZ_SEEN(type, p, n) fzSeen(type, p, n)
#define FZ_PUMP(frame) fzPump(frame)
#define FZ_LINK_HERE() fzLinkHere()
#else
#define FZ_SEEN(type, p, n) ((void)0)
#define FZ_PUMP(frame) ((void)0)
#define FZ_LINK_HERE() ((void)0)
#endif

#define SS_MAGIC 0x32595353u /* "SSY2" (SSY1: before the version check, refused as not a sync game) */
#define SS_DEFAULT_PORT 47700 /* (PORT_ONLINE_DEFAULT_PORT: the menu's port setting) */
#define LOG_CAP 8192         /* reliable messages kept until acknowledged */
#define RX_CAP (1 << 20)
/* Resends. Both ways to the others are streams (TCP by address, the relay's WebSocket): nothing in one is
   lost while it's up, so nothing is sent again on a timer (that only doubled the reliable messages on a slow
   link: every one past 300 ms). A dropped connection's are sent again on the resume (the hello's expect). A
   gap seen in a stream (tests' $TTYD_NET_FAULTS drops, or a broken one) is said with the acknowledgement,
   and the sender goes back to it at once (GAP_RESEND_MS apart at most); a last message still unanswered
   while the other side's words keep coming is sent again after TAIL_MS (or four round trips). */
#define GAP_RESEND_MS 200
#define ACK_GAP 1u /* SS_MSG_ACK's flags: a reliable message came after a gap (the third word: those held) */
#define TAIL_MS 2000
#define PING_MS 500
/* A room's relay messages (docs/ONLINE_RELAY.md "What the free plan holds"): each one in is part of the
   relay's free day, shared by every player, so a room's upkeep rides the batches the game sends anyway.
   By address none of these apply (nothing is counted there). */
#define ROOM_PING_MS 4000        /* a ping with a batch going anyway; its answer goes at once (the round trip) */
/* The one keep-alive rule: nothing sent to a player for ROOM_KEEPALIVE_MS, a ping (by the direct way when it is
   up, else by the relay); the others drop a link after QUIET_MS of nothing, and online_status_pc.c calls a link
   poor after 2.5 s of it. The relay's WebSocket itself, idle while everything goes direct, gets its own ping
   after 20 s of nothing written (online_ws_pc.c: answered by the runtime, never a request of the relay's day). */
#define ROOM_KEEPALIVE_MS 1500
/* A light link (0.7.0: both games say so in their PLAYER words, ssNetLight; a 0.6.0 game's never is): its
   keep-alive backs off while nothing else goes, ROOM_KEEPALIVE_MS doubling up to LIGHT_KEEPALIVE_MAX_MS (well
   inside QUIET_MS, and inside online_status_pc.c's light "poor"), and the words that only ride along (the room's
   digest and the logs' one) wait up to LIGHT_RIDE_FRAMES for a batch going anyway (a still player's place, its
   heartbeat backing off to 3 s: statesync_pc.c) instead of costing a relay message of their own */
#define LIGHT_KEEPALIVE_MAX_MS 3000
#define LIGHT_RIDE_FRAMES 180
#define LIGHT_ACK_FRAMES 90 /* a light link's acknowledgement (no gap in it) waits this long (1.5 s, inside the 2 s
                               tail before a stream sends again): it rides the next batch instead of costing one
                               for each reliable message that came */
#define LIGHT_PING_MS 8000  /* a light link's ping with a batch going anyway (its pong is a batch too); the other
                               side's poor-link test allows 10 s */
#define ROOM_ACK_FRAMES 6        /* a changed acknowledgement waits at most this long (100 ms) */
#define ROOM_LIST_FRAMES 6       /* playing together (no pace): the room's NPC and object lists wait this long */
#define ROOM_ACK_REFRESH_MS 1000 /* and the same one again, with a batch going anyway */
#define FRAME_MS 17               /* a frame, for a batch's deadline while frames stand still (a wait's pumps) */
#define MAX_PEERS (SS_PLAYERS - 1) /* the host's guests */
#define LOBBY 4                    /* the host's connections whose hello hasn't come yet */
#define OUT_CAP (8u << 20)   /* one player's bytes waiting to go out at most: past it, the player is dropped */
#define BATCH_MAX (256u << 10) /* a room's frames in one relay message at most (the relay takes up to 1 MB) */
#define FRAME_MAX ((1u << 20) - 4096) /* one frame at most (a relay message, with the relay's wrapping) */
#define RESUME_PER_PUMP 256  /* kept messages sent again per pump after a resume */
#define RESEND_LOW (256u << 10) /* resends (a resume's, go-back-N) only while less than this is on its way */
#define PLACE_GRACE_MS 60000 /* a dropped player's place kept from a new game this long (its reconnect) */
/* a guest the host turned away with every place taken (four players, or places kept for dropped ones): asked
   again, waiting longer each time, until this long past the places' grace, then told so for good */
#define KEY_WAIT_MS 10000ull /* a room's key round with no answer this long: into the room again (a joining game) */
#define FULL_RETRY_FIRST_MS 2000ull
#define FULL_RETRY_MAX_MS 15000ull
#define FULL_GIVE_UP_MS (placeGraceMs() + 60000ull)
/* nothing from the other game this long: its connection made again. A stream (TCP, the relay's WebSocket)
   often comes back by itself from a shorter gap (a tunnel, a lift, Wi-Fi to cellular), and making it again
   costs a connect, TLS, the key and a resume: 8 s rides out what 5 s didn't. A player who said they stepped
   away (a phone in the background: ssNetPeerAway) is waited for longer. */
#define QUIET_MS 8000
/* the relay unreachable after this session was in its room: tried this long (backing off) before "Can't
   reach the online service" ($TTYD_SYNC_SERVICE_GRACE=<seconds>, tests); never in: 6 s, as before */
#define SERVICE_GRACE_MS 60000ull
/* the relay unreachable: the waits between tries, growing (each with a quarter either way, so a relay's
   restart doesn't bring every room back in the same second), from a first of half a second to one and a half */
#define BACKOFF_CAP_MS 15000ull
/* The relay's refusals (no one hosting, the room full, the guest's place taken): asked again after 2 s,
   then 4, 8 and so on up to a minute, never every 2 s without end (each try is a request of the relay's
   day, which every player shares); no one hosting for 2 minutes, any other refusal for 10, and no more
   tries until the player's Try again. ($TTYD_SYNC_GIVE_UP=<seconds>, tests: both sooner.) */
#define RETRY_FIRST_MS 2000ull
#define RETRY_MAX_MS 60000ull
/* a host back after its own connection dropped, its old place still held by the relay: asked this often, so long */
#define OWN_PLACE_RETRY_MS 3000ull
#define OWN_PLACE_MS 45000ull
static unsigned sReplaced; /* ssNetReplaced */
#define NO_HOST_GIVE_UP_MS 120000ull
#define REFUSED_GIVE_UP_MS 600000ull

/* Which build plays (port/include/port/build_id.h): the version and its commit (the headless
 * build's too: port/settings/build_id.cpp in both), $TTYD_ONLINE_VERSION another's (tests). Sent for
 * information (the refusal shows it) and to keep the headless test build apart from the windowed one
 * (its " (headless build)"); what decides is the disc and the protocol (port/include/port/statesync.h's
 * PORT_SYNC_PROTOCOL, $TTYD_ONLINE_PROTOCOL another in tests): no program address ever crosses
 * (statesync_battle_pc.c), so two builds of one protocol play together. */
const char* portBuildVersion(void);
void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (translated) */

typedef struct Hello {
    uint32_t magic;
    uint32_t host;
    uint64_t nonce;
    uint64_t peerNonce; /* the last session this side had with the other (0 none) */
    uint32_t expect;    /* the next reliable message this side wants */
    uint32_t reset;     /* start the numbering again (the sender couldn't resend what we lack) */
    char build[48];     /* portBuildVersion */
    char game[8];       /* the disc's ID, this executable's version (G8ME01) */
    uint32_t player;    /* the host's: the guest's player number (2..4); a guest's: the one it had (0 none) */
    uint32_t full;      /* the host's: no place left (four players already) */
    /* the mods on that change the game (port/include/port/mods.h's portModsOnlineList, as lockstep
       online's hello): every player needs the same. Last: a hello from before it ends here (none) */
    char mods[256];
    /* PORT_SYNC_PROTOCOL. After the mods: a hello from before it ends there (0, older than any) */
    uint32_t proto;
    /* (the struct's 8-byte alignment, said: 0 before 0.6.0; since, the first release that plays this protocol,
       packed: portSyncPackVersion, for the other game's refusal) */
    uint32_t spare;
    /* protocol 13: what this device has linked, which only it can provide (HELLO_LINK_*): the host lets a guest
       in whose switches differ only when it can take the host's (a hello from before ends here: 0) */
    uint32_t links;
    uint32_t spare2;
    /* protocol 13, the host's: its settings every player must have the same, "key=value,..." (luigi_partners,
       pm64_partners, pixls and the Pixls' picks): a guest whose differ plays on these for the session
       (joinAdopt), its own back when it leaves */
    char match[224];
} Hello;

#define HELLO_LINK_PM64 1u  /* a Paper Mario 64 ROM linked (portPm64Linked) */
#define HELLO_LINK_SPM 2u   /* a Super Paper Mario disc linked (portSpmLinked) */
#define HELLO_LINK_LUIGI 4u /* Luigi's friends' models fit this release (portLuigiFriendsFit) */

/* the shortest hello taken (one from before the mods: its build tells it apart) */
#define HELLO_MIN offsetof(Hello, mods)

typedef struct Kept {
    uint32_t seq;
    uint32_t len; /* inner type + payload */
    uint8_t* data;
    int sacked;      /* the other side holds it already (its ack's mask): not sent again */
} Kept;

/* reliable messages that came ahead of the next one expected (UDP reorders, a lost one comes again):
   held, then taken in order once the missing ones come; an ack's mask says which (SS_MSG_ACK) */
#define HOLD 64

/* one other game: the host's guest, or a guest's host */
typedef struct Peer {
    int used;   /* a player known (its place kept while it's away) */
    int player; /* its player number: 1 the host, 2..4 the guests */
    Socket conn;
    int helloIn; /* its hello came on this connection */
    int writeFailed;
    unsigned long long lastRx, lastPing, lastResend, connectedAt, ackAt, lostAt;
    int tailAtFlush; /* the oldest not acknowledged still in the batch: the tail's wait (lastResend) from when it goes */
    unsigned long long pongAt; /* its last answer to this game's ping (a link live both ways) */
    unsigned long long pakeAt; /* a room's: when this side's key round went (startPake) */
    uint64_t peerNonce; /* its session id */
    /* reliable, out */
    uint32_t txNext, txBase; /* the next seq to give; the oldest not acknowledged */
    Kept log[LOG_CAP];
    /* reliable, in */
    uint32_t rxExpect, ackSent;
    uint8_t* hold[HOLD]; /* (seq % HOLD: [u32 seq][u8 inner type][payload], holdLen bytes) */
    uint32_t holdSeq[HOLD], holdLen[HOLD];
    uint8_t* rx;
    size_t rxLen;
    /* counts, for the log */
    unsigned sent, got, resent, dupes, gaps, reconnects;
    int rtt; /* the last ping's round trip (ms), -1 none yet (the Multiplayer page's players) */
    /* a room's: this pair's key (its own: the host agrees one with each), the frames for its next
       relay message */
    int keyed, pakeSent;
    uint8_t* out;
    size_t outLen, outCap;
    int refusedLink; /* a room's host: this link's game was removed (no new key for it until the relay says it's back) */
    int forgedSeen;  /* a room's host: a frame of the relay's kinds found inside this player's message (logged once) */
    unsigned long long hereAt; /* a room's host: since when a game holds this place without having agreed the key
                                  (0: none there, or it agreed: squatCheck) */
    int inPlace; /* a room's host: the relay says a game holds this place ("peer"/"peer N" until "gone") */
    unsigned long long strayAt, strayLast; /* a room's: since when (and when last) messages come from this
                                              place the relay said was left (0 none: placeStray) */
    /* by address: what the socket hasn't taken yet (sent as it takes it, each pump: never waited for) */
    uint8_t* q;
    size_t qHead, qLen, qCap; /* (the bytes waiting are q[qHead..qLen): sent ones skipped, compacted now and then) */
    /* the next kept message to send for the first time, or again after a resume (a few each pump) */
    uint32_t resendNext;
    /* a room's batch to this player: when it must go (each relay message is part of the relay's day). paceF:
       the frames a batch of places, lists and acknowledgements waits at most since this player's last one
       (ssNetPace; 0 every 3 frames, as everything); a reliable message or an answer goes at the next 3 */
    int paceF;
    int watchLink; /* a watcher's link: the host's to it, or the watcher's own to the host (ssNetPace) */
    int due;       /* the batch so far must go by dueFrame or dueMs, whichever comes first */
    unsigned dueFrame, flushFrame;
    unsigned long long dueMs, flushMs; /* (flush*: when its last relay message went) */
    unsigned batches;                  /* relay messages to it (the counts' log) */
    int gapSeen;                       /* a reliable message from it came after a gap: said with the next ack */
    unsigned long long gapResendAt;    /* when its gap acknowledgement last sent everything again */
    /* that player said they stepped away (their app in the background) until then: their quiet is no
       drop, and their place is kept (ssNetPeerAway); 0 not */
    unsigned long long awayUntil;
    int light;     /* a light link (ssNetLight); after each new key a normal one until its game says so again */
    int keepSteps; /* a light link's keep-alives in a row with nothing of a player's own between: each waits twice
                      the last (ROOM_KEEPALIVE_MS up to LIGHT_KEEPALIVE_MAX_MS) */
} Peer;

/* a connection to the host whose hello hasn't come yet (it says who it is) */
typedef struct Lobby {
    Socket s;
    uint8_t buf[1024];
    size_t len;
    unsigned long long at;
} Lobby;

static struct {
    int on, host, port;
    int me; /* this game's player number (1 the host; a guest's from the host's hello, 0 before) */
    char address[128];
    unsigned startAt;
    Socket listen;
    Socket pending; /* the guest's connect under way (connectPoll) */
    unsigned long long pendingAt;
    unsigned long long lastTry;
    uint64_t nonce;
    Peer peer[MAX_PEERS];
    Lobby lobby[LOBBY];
    unsigned frame;
    char summary[320];
    char refused[256]; /* the session refused (another protocol or disc, no place): why, English; "" none */
    char refusedBuild[49]; /* refused for another protocol: the other game's build (else "") */
    char refusedLowest[16]; /* 0.6.0, the same refusal: the lowest version that plays with the newer game ("" unknown) */
    int refusedMineOlder;   /*   and whether this game is the older one */
    /* a room on the relay (its one other player: peer[0]) */
    int room;
    char code[PORT_ONLINE_CODE_LENGTH + 1]; /* the room's half, then the secret one */
    int testRelay;                            /* $TTYD_SYNC_TEST_RELAY: the local stand-in, unsealed */
    int wsOpen, wsTried;
    unsigned long long wsTry;
    char ticket[48];
    char relayNote[160]; /* the relay's last word (a refusal: "No one is hosting that room") */
    unsigned long long retryWait;    /* the relay's refusals: the wait before asking again (2 s, doubling to 60) */
    unsigned long long refusedSince; /* the relay's refusals in a row: since when (0 none; in the room again) */
    int asPeer;          /* this joining game's place: a peer's (players 3 and 4, watchers), not the guest's */
    int triedGuest;      /* a watcher on a relay without peers: the guest's place tried instead */
    int everIn;          /* this session has been in the relay's room (the browser's place turns) */
    int noHello;         /* a guest's connections in a row closed before any hello came */
    uint8_t* prx;        /* what the relay sent, not yet taken */
    size_t prxLen;
    unsigned long long pipeRx, listedAt; /* the relay's last word; a listed room's last "list" */
    uint8_t* send;       /* a host's message to a peer: TO_PEER three times, its place, the frames */
    size_t sendCap;
    uint8_t* opened;
    size_t openedCap;
    char failed[160]; /* can't go on (no relay in this build, a bad code): English */
    /* the relay not reached for a while (PORT_SYNC_NO_SERVICE): since the first try after the session
       began or the relay's connection last went (a quiet drop, a close, faults), never the session's start */
    unsigned long long beganAt;
    int triesSince; /* the tries since then (the first sets beganAt: $TTYD_SYNC_AT's later start too) */
    uint64_t banned[8];         /* the host: session ids it removed (ssNetRemove) */
    int bannedN;
    unsigned long long refusedAt; /* the host: when it last turned a game away (its note shown a while) */
    int framed;                   /* a room's host: the relay wraps the guest's messages too (FROM_GUEST) */
    int oldRelay; /* a room's host: the relay has players 3 and 4 but can't frame (it needs an update) */
    /* the relay's words on this connection: its welcome (you, ticket, framed, caps) comes before any word of
       who's in the room; after one of those, a welcome's word is a garbled or replayed one, left out */
    int welcomed;
    int framedEver;   /* a room's host: this session's relay has framed (a connection without the word: lost) */
    int framedMisses; /* ...and its connections in a row since without "framed" (the room again, then old) */
    int oldRelayHeard; /* player 3 or 4: the host's "old relay" notes on connections in a row, no key between */
    int badWords;      /* relay words left out (the first few logged) */
    int keyedOnce;  /* a room's key agreed this session: the code's right (a later mismatch is a garbled round) */
    /* a guest by address the host turned away as full: since when (0 not), the next try, the wait after it */
    unsigned long long fullSince, fullRetryAt, fullWait;
    int keyMisses;  /* the key's mismatches in a row since it last agreed */
    /* a room's relay messages sent, for the log (each one in is a twentieth of a request of the relay's day):
       all of them since the first (at frame countFrom), and the last minute's (from rateFrame) */
    unsigned batches, rateBatches, countFrom, rateFrame;
    int counting;
    uint8_t* env; /* a splitting relay's host: the message for all its players (flushSplit) */
    size_t envCap;
    int split; /* a room's host: the relay splits one message into each player's part ("caps split") */
    int busy;  /* the relay said its day is mostly used ("busy"): new rooms may be refused later today */
    /* coming back (ssNetBackground, the system's network news, the relay's restarts) */
    int suspended;               /* the app in the background with its connections closed (iOS): no tries */
    unsigned long long bgAt;     /* in the background since (0 not) */
    int retryNow;                /* a room: the relay asked again at the next pump, no wait */
    unsigned long long backoff;  /* a room: the wait before the next try while the relay can't be reached */
    int restartSeen;             /* the relay's restart said (once a drop) */
    int sinceRestart;            /* the relay restarted since this game was last in its room (its place may be another's) */
    unsigned netSeen;            /* the system's network news as last seen */
    int netKnown;
    unsigned long long netLookAt;
    int blackout;                /* tests: blackout_ms (nothing in or out, the connections kept) */
    unsigned long long listenAt; /* by address, the host: the listening socket last tried */
    /* the host hand-off (ssNetHandoffHold): the relay's connection not opened again by itself; how it closed
       meanwhile (1 closed, 2 "Replaced": another game took this place with its ticket) */
    int handHold, handClosed;
} S;

/* a room's host on a relay that has players 3 and 4 but no framing (deployed before the clients): the
   two-player game goes on, players 3 and 4 are told why they can't play (R_OLD_RELAY) and so is the host */
#define OLD_RELAY_NOTE "This relay needs an update before players 3 and 4 can join: two can still play."
#define OLD_RELAY_PEER_NOTE "The host's relay needs an update before players 3 and 4 can join."

/* a guest joining the same room or address again keeps its session id (its seat and player number come
   back: the host knows it), across a Leave too; a new place another time */
static struct {
    char where[128];
    uint64_t nonce;
} sRejoin;

/* the next ssNetBegin resumes the session a game had when it closed (a crash, the system ending a phone's app
   in the background: online_resume_pc.c's file): its session id, the relay's ticket for its place, the place
   it asked for, and a host's players' session ids by place (their player numbers and seats again) */
typedef struct {
    int set;
    uint64_t nonce;
    char ticket[48];
    int asPeer;
    uint64_t peers[SS_PLAYERS - 1];
} ResumeInfo;
static ResumeInfo sResume;

#define RP (&S.peer[0]) /* a room's other player */

static void dropPlace(Peer* P, int block, const char* why);

/* ---- the relay's connection: its WebSocket, or the tests' stand-in ---- */

/* R_OLD_RELAY: a host to player 3 or 4 that its relay can't take them (unsealed, no key yet: it only
   ends that game's try with a note, which a relay could do anyway by closing) */
enum { R_PAKE1 = 1, R_PAKE2 = 2, R_SEALED = 3, R_OLD_RELAY = 4 };

typedef struct Pipe {
    int (*open)(const char* url);
    int (*state)(void);
    const char* (*error)(void);
    void (*send)(const void* data, size_t len);
    void (*sendText)(const char* text);
    size_t (*read)(void* out, size_t cap);
    int (*text)(char* out, size_t cap);
    void (*close)(void);
    size_t (*backlog)(void); /* the bytes given to send that haven't gone yet */
} Pipe;

static const Pipe kWs = {portWsOpen, portWsState, portWsError, portWsSend, portWsSendText, portWsRead, portWsText,
                         portWsClose, portWsBacklog};

static void sleepMs(int ms);

/* The stand-in (tests): TCP to $TTYD_SYNC_TEST_RELAY, frames [u32 length][u8 kind][data]: kind 0
 * a binary message, 1 a text (this side's first: "OPEN <path>"; the relay's: "open" when in the
 * room, then you/ticket/peer/gone), 2 a refusal (its words) and the end, 3 the room list's text
 * (the answer to "OPEN /rooms?..."), 4 the heartbeat (this side's ping, empty; the relay's pong, the same: as
 * online_ws_pc.c's WebSocket pings, T_PING_MS and T_DEAD_MS are its RX_PING_MS and RX_DEAD_MS). */
#define T_PING_MS 4000
#define T_DEAD_MS 12000
static struct {
    Socket s;
    int state;
    char error[128];
    uint8_t* raw;
    size_t rawLen;
    uint8_t* bin;
    size_t binLen;
    char texts[16][96];
    int textHead, textCount;
    char list[2048];
    size_t listLen;
    unsigned long long lastIn, lastPing; /* the heartbeat: when something last came, when it last asked */
    int ponged;                          /* the relay answered a ping on this connection: its silence is timed */
} T = {BAD_SOCKET};

static void tCloseWith(const char* why);
static void tPump(void);

/* the stand-in's own buffer: any frame the game could take (a message of up to RX_CAP bytes, as the real
   connection hands on: online_ws_pc.c) whole, and a read more. Only RX_CAP, a frame of the relay's biggest (a
   hostile 1 MB one) never fit once a read short of it stopped the reading: nothing more was read for good, the
   relay's words among it, and the host never heard its guest come back */
#define T_RAW_CAP (RX_CAP + 5 + 65536)

/* the 5-byte head and the body through one loop: a frame goes whole or the
 * stand-in connection closes (half a frame would garble the rest of the run) */
static void tFrame(int kind, const void* data, size_t len) {
    uint8_t head[5];
    const uint32_t n = (uint32_t)(len + 1);
    size_t sent = 0;
    const size_t total = len + 5;
    const unsigned long long start = ssNetMs();
    memcpy(head, &n, 4);
    head[4] = (uint8_t)kind;
    if (T.s == BAD_SOCKET) {
        return;
    }
    while (sent < total) {
        const char* p = sent < 5 ? (const char*)head + sent : (const char*)data + (sent - 5);
        const size_t left = sent < 5 ? 5 - sent : total - sent;
        const int k = (int)send(T.s, p, (int)left, SEND_FLAGS);
        if (k > 0) {
            sent += (size_t)k;
        } else if (k < 0 && WOULD_BLOCK() && ssNetMs() - start < 2000) {
            /* (the tests' stand-in on this computer: a moment, never forever. What the relay sends meanwhile is
               read in: a relay blocked writing to this game, its buffers full, stops reading it too, and the two
               waited on each other till this send gave up and closed the host's connection under
               load). The real WebSocket buffers both ways) */
            tPump();
            if (T.s == BAD_SOCKET) {
                return;
            }
            sleepMs(1);
        } else {
            tCloseWith("The test relay's connection failed while sending.");
            return;
        }
    }
}

static void tCloseWith(const char* why) {
    if (T.s != BAD_SOCKET) {
        closeSocket(T.s);
        T.s = BAD_SOCKET;
    }
    snprintf(T.error, sizeof(T.error), "%s", why);
    T.state = PORT_WS_CLOSED;
    /* (what came before the close stays to be read, as the real connection's does: a host's refusal or
       goodbye is often the last message before the relay closes this game's connection) */
    T.rawLen = 0;
}

static void tPump(void) {
    size_t at = 0;
    int closed = 0;
    if (T.s == BAD_SOCKET) {
        return;
    }
    for (;;) {
        int k;
        if (T.rawLen + 65536 > T_RAW_CAP) {
            break;
        }
        k = (int)recv(T.s, (char*)T.raw + T.rawLen, 65536, 0);
        if (k > 0) {
            T.rawLen += (size_t)k;
            T.lastIn = ssNetMs();
            continue;
        }
        if (k == 0 || !WOULD_BLOCK()) {
            closed = 1; /* (what came before it first: a refusal's words come just before the end) */
        }
        break;
    }
    while (T.rawLen - at >= 5) {
        uint32_t n;
        int kind;
        memcpy(&n, T.raw + at, 4);
        if (n == 0 || n - 1 > RX_CAP) {
            /* (a frame no buffer here could hold, or none at all: waited on, the reading stopped for good. The
               connection closes, as the real one does past its biggest: the room again) */
            tCloseWith("The relay sent something that isn't Paper Cut's.");
            return;
        }
        if (T.rawLen - at - 4 < n) {
            break;
        }
        kind = T.raw[at + 4];
        if (kind == 0) {
            if (T.binLen + n - 1 > RX_CAP) {
                break; /* (not read yet: the rest waits for the next pump) */
            }
            memcpy(T.bin + T.binLen, T.raw + at + 5, n - 1);
            T.binLen += n - 1;
        } else if (kind == 1) {
            char text[96];
            snprintf(text, sizeof(text), "%.*s", (int)(n - 1), (const char*)T.raw + at + 5);
            if (!strcmp(text, "open")) {
                T.state = PORT_WS_OPEN;
            } else if (T.textCount < 16) {
                snprintf(T.texts[(T.textHead + T.textCount++) % 16], sizeof(T.texts[0]), "%s", text);
            } else {
                break; /* (no room for the word: it and what follows wait for the next pump, never lost) */
            }
        } else if (kind == 4) {
            T.ponged = 1; /* (the heartbeat's answer) */
        } else if (kind == 3) {
            T.listLen = n - 1 < sizeof(T.list) - 1 ? n - 1 : sizeof(T.list) - 1;
            memcpy(T.list, T.raw + at + 5, T.listLen);
            T.list[T.listLen] = '\0';
        } else {
            char why[128];
            snprintf(why, sizeof(why), "%.*s", (int)(n - 1), (const char*)T.raw + at + 5);
            if (strncmp(why, "close ", 6) == 0) {
                /* (the stand-in's WebSocket close with its code: --restart-at, --lifetime; online_ws_pc.c's
                   words for the same codes) */
                const int code = atoi(why + 6);
                snprintf(why, sizeof(why), "%s",
                         code == 1001 || code == 1009 || code == 1011 || code == 1012 || code == 1013
                             ? PORT_WS_RESTARTED
                         : code == 4001 ? "Removed: the host removed you from the room."
                         : code == 4000 ? PORT_WS_REPLACED
                         : code == 1008 ? "The relay closed the connection: this game sent too much at once."
                                        : "The relay closed the room.");
            }
            tCloseWith(why);
            return;
        }
        at += 4 + n;
    }
    memmove(T.raw, T.raw + at, T.rawLen - at);
    T.rawLen -= at;
    if (closed) {
        tCloseWith("The connection to the relay was lost.");
    }
}

static int tOpenPath(const char* path) {
    const char* where = getenv("TTYD_SYNC_TEST_RELAY");
    char host[128], port[16], line[256];
    const char* colon;
    struct addrinfo hints, *res = NULL;
    if (T.raw == NULL) {
        T.raw = (uint8_t*)malloc(T_RAW_CAP);
        T.bin = (uint8_t*)malloc(RX_CAP);
    }
    tCloseWith("");
    /* (a new connection: nothing of the last one's. Its words too: one left unread, a "peer 0" read before
       the new connection's "framed", made a host take its relay for an old one) */
    T.binLen = 0;
    T.textHead = T.textCount = 0;
    if (T.raw == NULL || T.bin == NULL) {
        tCloseWith("no memory for the test relay");
        return 0;
    }
    colon = where != NULL ? strrchr(where, ':') : NULL;
    if (path == NULL || colon == NULL) {
        tCloseWith("bad test relay");
        return 0;
    }
    snprintf(host, sizeof(host), "%.*s", (int)(colon - where), where);
    snprintf(port, sizeof(port), "%s", colon + 1);
    memset(&hints, 0, sizeof(hints));
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port, &hints, &res) != 0) {
        tCloseWith("The relay couldn't be reached.");
        return 0;
    }
    T.s = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (T.s == BAD_SOCKET || connect(T.s, res->ai_addr, (int)res->ai_addrlen) != 0) {
        freeaddrinfo(res);
        tCloseWith("The relay couldn't be reached.");
        return 0;
    }
    freeaddrinfo(res);
    onlineNonBlocking(T.s, 1);
    T.state = PORT_WS_OPENING;
    T.error[0] = '\0';
    T.lastIn = ssNetMs();
    T.lastPing = 0;
    T.ponged = 0;
    snprintf(line, sizeof(line), "OPEN %s", path);
    tFrame(1, line, strlen(line));
    return 1;
}

static int tOpen(const char* url) {
    return tOpenPath(strstr(url, "/room/"));
}

static int tState(void) {
    tPump();
    if (T.s != BAD_SOCKET && (T.state == PORT_WS_OPEN || T.state == PORT_WS_OPENING)) {
        /* the heartbeat (online_ws_pc.c's): nothing for T_PING_MS, a ping; once one was answered, nothing at all
           for T_DEAD_MS is a dead link, said and closed, never left half-open showing the others as there */
        const unsigned long long now = ssNetMs();
        if (T.ponged && T.lastPing > T.lastIn && now - T.lastPing > T_DEAD_MS - T_PING_MS) {
            ssLog("net: nothing came from the relay for %llu ms (its pings unanswered): the connection is lost",
                  now - T.lastIn);
            tCloseWith("The connection to the relay was lost.");
        } else if (now - T.lastIn > T_PING_MS && T.lastPing <= T.lastIn) { /* (one out at a time) */
            T.lastPing = now;
            tFrame(4, NULL, 0);
        }
    }
    return T.state;
}

static const char* tError(void) {
    return T.error;
}

static void tSend(const void* data, size_t len) {
    tFrame(0, data, len);
}

static void tSendText(const char* text) {
    tFrame(1, text, strlen(text));
}

static size_t tRead(void* out, size_t cap) {
    size_t n;
    tPump();
    n = T.binLen < cap ? T.binLen : cap;
    memcpy(out, T.bin, n);
    memmove(T.bin, T.bin + n, T.binLen - n);
    T.binLen -= n;
    return n;
}

static int tText(char* out, size_t cap) {
    tPump();
    if (T.textCount == 0) {
        return 0;
    }
    snprintf(out, cap, "%s", T.texts[T.textHead]);
    T.textHead = (T.textHead + 1) % 16;
    T.textCount--;
    return 1;
}

/* ---- the last reads of the connections this game is done with ----
 * Sending is closed first (the goodbye already out), then what still comes is read and let go until
 * the other side closes too: closed with unread data, a connection is reset, and a reset loses what
 * the other side hadn't read yet (Windows drops it), the host's goodbye among it, so its guests saw a
 * drop and waited 10 seconds. The other side closes once it has read the goodbye, a frame or so but
 * maybe longer than a leave should take, so the reading goes on off the game's thread (a few seconds
 * at most); without threads, here for a moment, as before. */

#define LINGER_MAX (MAX_PEERS + 1)
#define LINGER_MS 4000

typedef struct {
    Socket s[LINGER_MAX];
    int n;
    int ms;
} Linger;

static void lingerRun(Linger* L) {
    const unsigned long long until = ssNetMs() + (unsigned long long)L->ms;
    int open = L->n, i;
    while (open > 0 && ssNetMs() < until) {
        char sink[4096];
        open = 0;
        for (i = 0; i < L->n; i++) {
            if (L->s[i] != BAD_SOCKET) {
                const int k = (int)recv(L->s[i], sink, (int)sizeof(sink), 0);
                if (k == 0 || (k < 0 && !WOULD_BLOCK())) {
                    closeSocket(L->s[i]); /* (the other side closed: nothing unread, no reset) */
                    L->s[i] = BAD_SOCKET;
                } else {
                    open = 1;
                }
            }
        }
        if (open) {
            sleepMs(5);
        }
    }
    for (i = 0; i < L->n; i++) {
        if (L->s[i] != BAD_SOCKET) {
            closeSocket(L->s[i]);
        }
    }
}

#if defined(_WIN32)
static DWORD WINAPI lingerThread(LPVOID arg) {
    lingerRun((Linger*)arg);
    free(arg);
    return 0;
}
#elif !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
#include <pthread.h>
static void* lingerThread(void* arg) {
    lingerRun((Linger*)arg);
    free(arg);
    return NULL;
}
#endif

/* sending closed on each (their last words already out), then closed once the other side has closed */
static void lingerClose(const Socket* s, int n, int inPlaceMs) {
    Linger* L = (Linger*)calloc(1, sizeof(Linger));
    int i, started = 0;
    if (L == NULL) {
        for (i = 0; i < n; i++) {
            closeSocket(s[i]);
        }
        return;
    }
    for (i = 0; i < n && L->n < LINGER_MAX; i++) {
        shutdown(s[i], 1 /* SD_SEND, SHUT_WR */);
        L->s[L->n++] = s[i];
    }
    for (; i < n; i++) {
        closeSocket(s[i]);
    }
    L->ms = LINGER_MS;
#if defined(_WIN32)
    {
        HANDLE t = CreateThread(NULL, 0, lingerThread, L, 0, NULL);
        if (t != NULL) {
            CloseHandle(t);
            started = 1;
        }
    }
#elif !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
    {
        pthread_t t;
        if (pthread_create(&t, NULL, lingerThread, L) == 0) {
            pthread_detach(t);
            started = 1;
        }
    }
#endif
    if (!started) {
        L->ms = inPlaceMs; /* (no thread: here, a moment at most) */
        lingerRun(L);
        free(L);
    }
}

static void tClose(void) {
    /* (closed here, as the real one's portWsClose leaves it: idle, and no word of the relay's, so a
       connection this game gave up on is asked for again as one that can't be reached, never as a
       refusal; "closed" here made the tests back off as from a refusal and miss the no-answer timing) */
    if (T.s != BAD_SOCKET) {
        /* the last words out first, then closed once the relay has closed too (lingerClose) */
        const Socket s = T.s;
        T.s = BAD_SOCKET;
        lingerClose(&s, 1, 150);
    }
    tCloseWith("");
    T.binLen = 0;
    T.state = PORT_WS_IDLE;
}

static size_t tBacklog(void) {
    return 0; /* (each frame goes whole before tFrame returns) */
}

static const Pipe kTest = {tOpen, tState, tError, tSend, tSendText, tRead, tText, tClose, tBacklog};

static const Pipe* pipe_(void) {
    return S.testRelay ? &kTest : &kWs;
}

/* (0.7.0) a play count for the relay's health page: "note <WORD>" (port/relay's PLAY_NOTE: shared battles begun and
   how they ended, the hellos' refusals, which the relay never sees through the sealed link). A room's game on the
   relay only; counts only, nothing about the players; a relay from before 0.7.0 ignores the words */
void ssNetRelayNote(const char* word) {
    char cmd[40];
    if (word == NULL || !S.on || !S.room || !S.wsOpen || S.testRelay || pipe_()->state() != PORT_WS_OPEN) {
        return;
    }
    snprintf(cmd, sizeof(cmd), "note %s", word);
    pipe_()->sendText(cmd);
}

static const char* buildName(void) {
    const char* env = getenv("TTYD_ONLINE_VERSION");
    return env != NULL && *env ? env : portBuildVersion();
}

/* the protocol this game plays (PORT_SYNC_PROTOCOL; $TTYD_ONLINE_PROTOCOL another, tests) */
static uint32_t protoOf(void) {
    const char* env = getenv("TTYD_ONLINE_PROTOCOL");
    return env != NULL && *env ? (uint32_t)strtoul(env, NULL, 10) : (uint32_t)PORT_SYNC_PROTOCOL;
}

/* the headless test build (its version says so: port/settings/build_id.cpp) */
static int headlessBuild(const char* build) {
    return strstr(build, "(headless build)") != NULL;
}

/* Online, the hello's mods list says whether this game has any Pixl with custom moves or gates on
   (pixlPlayChanged): every player needs the same, or the session is refused. What it said holds while
   linked to another game (a host alone in its room follows the switches), matching portPm64OnlineToken. */
static const char* pixlsOnlineToken(void) {
    static int sSaid = -1;
    if (sSaid < 0 || !portStateSyncLinked()) {
        sSaid = pixlPlayChanged();
    }
    return sSaid ? "pixls" : "";
}

/* Online, the hello's mods list says whether this game has Luigi's partners on (port/superluigi.h: members 29..34,
   their models from the disc, the same on every release): every player needs the same, or the session is refused
   (their join, their wheel set and battle rows, the models a ghost or a companion is drawn in). What it said holds
   while linked to another game, as portPm64OnlineToken's */
static const char* luigiOnlineToken(void) {
    static int sSaid = -1;
    if (sSaid < 0 || !portStateSyncLinked()) {
        sSaid = portLuigiPartnersSetting() > 0;
    }
    return sSaid ? "luigip" : "";
}

/* the mods every player needs the same of ("" none; the headless build has none); $TTYD_SYNC_MODS
   another list (tests) */
static const char* modsName(void) {
    static char sList[256];
    const char* env = getenv("TTYD_SYNC_MODS");
    const char* mods = "";
    const char* pm64 = portPm64OnlineToken(); /* the Paper Mario 64 partners: every player or none */
    const char* pixls = pixlsOnlineToken();   /* Pixls with custom moves or gates: every player or none */
    const char* luigi = luigiOnlineToken();   /* Luigi's partners: every player or none (last: stripped first) */
    size_t n = 0;
#ifdef PORT_MODS
    mods = portModsOnlineList();
#endif
    if (env != NULL) {
        mods = env;
    }
    sList[0] = '\0';
    if (*mods) {
        n += (size_t)snprintf(sList + n, sizeof(sList) - n, "%s", mods);
    }
    if (*pm64 && n < sizeof(sList)) {
        n += (size_t)snprintf(sList + n, sizeof(sList) - n, "%s%s", n > 0 ? "," : "", pm64);
    }
    if (*pixls && n < sizeof(sList)) {
        n += (size_t)snprintf(sList + n, sizeof(sList) - n, "%s%s", n > 0 ? "," : "", pixls);
    }
    if (*luigi && n < sizeof(sList)) {
        snprintf(sList + n, sizeof(sList) - n, "%s%s", n > 0 ? "," : "", luigi);
    }
    return sList;
}

/* strip a trailing token (e.g. "pixls", "pm64") from a comma-separated mods list; 1 if present */
static int stripToken(char* list, const char* tok) {
    const size_t n = strlen(list), t = strlen(tok);
    if (n >= t && !strcmp(list + n - t, tok) && (n == t || list[n - t - 1] == ',')) {
        list[n == t ? 0 : n - t - 1] = '\0';
        return 1;
    }
    return 0;
}

/* a mods list without the Paper Mario 64 partners' ("pm64"), Pixls' ("pixls") and Luigi's partners' ("luigip")
   tokens, into out (hasLuigi may be NULL) */
static void modsWithoutExtras3(const char* list, char* out, size_t cap, int* hasPm64, int* hasPixls, int* hasLuigi) {
    int p, x, l;
    snprintf(out, cap, "%s", list);
    l = stripToken(out, "luigip");
    if (hasLuigi != NULL) {
        *hasLuigi = l;
    }
    x = stripToken(out, "pixls");
    p = stripToken(out, "pm64");
    if (hasPm64 != NULL) {
        *hasPm64 = p;
    }
    if (hasPixls != NULL) {
        *hasPixls = x;
    }
}

static void modsWithoutExtras(const char* list, char* out, size_t cap, int* hasPm64, int* hasPixls) {
    modsWithoutExtras3(list, out, cap, hasPm64, hasPixls, NULL);
}

/* $TTYD_SYNC_PLACE_GRACE_MS=<ms> (tests): a dropped player's place kept that long (PLACE_GRACE_MS else) */
static unsigned long long placeGraceMs(void) {
    static int sRead;
    static unsigned long long sGrace = PLACE_GRACE_MS;
    if (!sRead) {
        const char* v = getenv("TTYD_SYNC_PLACE_GRACE_MS");
        if (v != NULL) {
            sGrace = strtoull(v, NULL, 10);
        }
        sRead = 1;
    }
    return sGrace;
}

/* $TTYD_NET_MS_OFFSET=<ms> (tests): this game's clock that far ahead, as a computer booted that much earlier
   (every game of a test runs on one computer, so their clocks agree; a player's reports on another's clock are
   what a seat changing hands meets) */
static unsigned long long netMsOffset(void) {
    static int sRead;
    static unsigned long long sOffset;
    if (!sRead) {
        const char* v = getenv("TTYD_NET_MS_OFFSET");
        sRead = 1;
        sOffset = v != NULL && strtoll(v, NULL, 10) > 0 ? (unsigned long long)strtoll(v, NULL, 10) : 0;
    }
    return sOffset;
}

unsigned long long ssNetMs(void) {
#ifdef _WIN32
    static LARGE_INTEGER sFreq;
    LARGE_INTEGER now;
    if (sFreq.QuadPart == 0) {
        QueryPerformanceFrequency(&sFreq);
    }
    QueryPerformanceCounter(&now);
    return (unsigned long long)((double)now.QuadPart * 1000.0 / (double)sFreq.QuadPart) + netMsOffset();
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (unsigned long long)ts.tv_sec * 1000ull + (unsigned long long)ts.tv_nsec / 1000000ull + netMsOffset();
#endif
}

static void sleepMs(int ms) {
#ifdef _WIN32
    Sleep((DWORD)ms);
#elif defined(__EMSCRIPTEN__)
    emscripten_sleep((unsigned)ms); /* the browser: its WebSocket's messages come in meanwhile (one thread) */
#else
    struct timespec ts = {ms / 1000, (long)(ms % 1000) * 1000000L};
    nanosleep(&ts, NULL);
#endif
}

void ssLog(const char* fmt, ...) {
    char line[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    printf("[sync] f%u %s\n", S.frame, line);
    fflush(stdout);
    portOnlineStatusLogLine(line); /* (the diagnostics' last lines: online_status_pc.c) */
}

/* the way to that game is up (its socket, or the room's key agreed) */
static int linkUp(const Peer* P) {
    return S.room ? S.wsOpen && P->keyed : P->conn != BAD_SOCKET;
}

static int peerUp(const Peer* P) {
    return P->used && linkUp(P) && P->helloIn;
}

/* the connection to a player: the host's to its guests (2..4), a guest's to the host (1) */
static Peer* peerOf(int player) {
    int i;
    for (i = 0; i < MAX_PEERS; i++) {
        if (S.peer[i].used && S.peer[i].player == player) {
            return &S.peer[i];
        }
    }
    return NULL;
}

unsigned ssNetRelMark(int player) {
    const Peer* P = peerOf(player);
    return P != NULL ? P->txNext : 0u;
}

int ssNetRelAcked(int player, unsigned mark) {
    const Peer* P = peerOf(player);
    /* (txBase: the oldest not acknowledged; a link begun again counts from 0, below the mark) */
    return P == NULL || (int32_t)(P->txBase - mark) >= 0 || (int32_t)(P->txNext - mark) < 0;
}

int ssNetConnected(void) {
    int i;
    if (!S.on) {
        return 0;
    }
    for (i = 0; i < MAX_PEERS; i++) {
        if (peerUp(&S.peer[i])) {
            return 1;
        }
    }
    return 0;
}

int ssNetLinked(int player) {
    const Peer* P = S.on ? peerOf(player) : NULL;
    return P != NULL && peerUp(P);
}

/* a room's host: a game holds that player's place on the relay, linked or not (one reconnecting, one
   stuck before its key): the host can still have it taken out (ssNetRemove) */
int ssNetPlaceHeld(int player) {
    const Peer* P = S.on && S.room && S.host && S.wsOpen ? peerOf(player) : NULL;
    return P != NULL && P->inPlace;
}

int ssNetMe(void) {
    return S.host ? 1 : S.me;
}

int ssNetIsHost(void) {
    return S.host;
}

/* ---- a room's frames: the key, then everything sealed ----
 * A room's host has a pair of keys with each of its players: the guest's (link 0, the relay's
 * stream as it is) and players 3 and 4's (links 1 and 2: the relay's "peers", their messages to the
 * host wrapped as FROM_PEER with their place, the host's to them sent with TO_PEER three times and
 * the place in front). A joining game has only the host (link 0), whichever place it took. */

#define FROM_PEER 0xF1
#define FROM_GUEST 0xF2 /* the guest's message, framed by the relay (a host that asked: &framed=1) */
#define TO_PEER 0xFE
#define RELAY_PEERS 2 /* the relay's peers' places: players 3 and 4 */

static int linkOf(const Peer* P) {
    return (int)(P - S.peer);
}

/* room for a frame of len bytes in that player's batch (1), or 0: past what the relay carries in one
   message, a backlog this big for one player, or no memory. Asked before a frame is sealed: a sealed
   frame that never goes would put the stream's count out of step (every later one fails to open) */
static int outRoom(Peer* P, size_t len) {
    if (len + 5 > FRAME_MAX || P->outLen + len + 5 > OUT_CAP) {
        ssLog("net: a frame of %u bytes for player %d not sent (%u waiting)", (unsigned)len, P->player,
              (unsigned)P->outLen);
        return 0;
    }
    if (P->outLen + len + 5 > P->outCap) {
        const size_t cap = (P->outLen + len + 5) * 2 + 4096;
        uint8_t* grown = (uint8_t*)realloc(P->out, cap);
        if (grown == NULL) {
            return 0;
        }
        P->out = grown;
        P->outCap = cap;
    }
    return 1;
}

static void outFrame(Peer* P, int kind, const void* data, size_t len) {
    const uint32_t n = (uint32_t)(len + 1);
    if (!outRoom(P, len)) {
        return; /* (lost, as a dropped message: only the key's unsealed rounds come here unchecked) */
    }
    memcpy(P->out + P->outLen, &n, 4);
    P->out[P->outLen + 4] = (uint8_t)kind;
    if (len > 0) {
        memcpy(P->out + P->outLen + 5, data, len);
    }
    P->outLen += len + 5;
}

/* when bytes last went onto the wire (a socket by address, the relay's connection in a room): the delay
   log's "out" (port/statesync.h ssNetOutMs) */
static unsigned long long sOutMs;

unsigned long long ssNetOutMs(void) {
    return sOutMs;
}

/* one relay message of frames to one player (n bytes of whole frames) */
static void sendBatch(int i, const uint8_t* frames, size_t n) {
    if (S.host && i > 0) {
        if (S.sendCap < n + 4) {
            const size_t cap = n * 2 + 4096;
            uint8_t* grown = (uint8_t*)realloc(S.send, cap);
            if (grown == NULL) {
                /* (no memory: these sealed frames lost, so the link's stream is out of step: its key
                   again, at once, rather than every later frame failing to open) */
                S.peer[i].writeFailed = 1;
                return;
            }
            S.send = grown;
            S.sendCap = cap;
        }
        S.send[0] = S.send[1] = S.send[2] = TO_PEER;
        S.send[3] = (uint8_t)(i - 1);
        memcpy(S.send + 4, frames, n);
        pipe_()->send(S.send, n + 4);
    } else {
        pipe_()->send(frames, n);
    }
    sOutMs = ssNetMs();
    S.peer[i].batches++;
    if (!S.counting) {
        S.counting = 1;
        S.countFrom = S.rateFrame = S.frame;
    }
    S.batches++;
    S.rateBatches++;
}

/* one player's frames so far, as the relay's messages: whole frames, BATCH_MAX bytes at most a message (the
   relay takes up to 1 MB: a resume's backlog of snapshots and save images goes in several) */
static void flushPeer(int i) {
    Peer* P = &S.peer[i];
    if (P->outLen == 0 && !portIcePending(i)) {
        return;
    }
    portIceFlushLink(i); /* (the direct way's messages: at the same pace as the relay's batch) */
    if (P->outLen > 0 && S.wsOpen && pipe_()->state() == PORT_WS_OPEN) {
        size_t at = 0;
        while (at < P->outLen) {
            size_t end = at;
            while (end < P->outLen) {
                uint32_t n;
                memcpy(&n, P->out + end, 4);
                if (end > at && end + 4 + n - at > BATCH_MAX) {
                    break; /* (the next message starts with this frame) */
                }
                end += 4 + n;
            }
            sendBatch(i, P->out + at, end - at);
            at = end;
        }
    }
    P->outLen = 0;
    P->due = 0;
    P->flushFrame = S.frame;
    P->flushMs = ssNetMs();
    if (P->tailAtFlush) {
        P->tailAtFlush = 0;
        P->lastResend = P->flushMs;
    }
}

/* every player's frames so far, now (the key's rounds, the last words, a drain) */
static void flushOut(void) {
    int i;
    if (!S.room || S.blackout) {
        return; /* (a blackout's: kept until it's over, as a stream holds what it can't send yet) */
    }
    for (i = 0; i < MAX_PEERS; i++) {
        flushPeer(i);
    }
}

/* ---- a room's batches: what may wait, and how long ----
 * Before 0.5.1 every player's batch went every 3 frames, whatever it held: 20 relay messages a second from
 * each game to each player, most of them a place nobody's game needed that soon. Now what a player does
 * still goes at the next 3 frames as it always did: every reliable message (the story, the pouch, a battle's
 * steps and choices, a menu's, the party games'), a co-op guest's controller and character, an answer to a
 * ping, a place whose player's state changed (a map, a battle, a menu, keys off: statesync_pc.c
 * ssNetSendToNow). What only keeps the others' pictures smooth (places, the room's lists, acknowledgements,
 * pings) waits for that player's pace (ssNetPace, from statesync_pc.c: 6 frames to a player in the same room,
 * 30 to one elsewhere, 15 to a watcher, 60 a watcher's own; 0 as before: co-op, or nothing known yet), and
 * rides along with anything going sooner. The pictures stay smooth: each place carries its game's clock and
 * is drawn interpolated (a little later the longer the batches), the room's lists are played out a list per
 * 3 frames as they were made (statesync_room_pc.c). */

static int sUrgent; /* ssNetSendToNow's: its messages go at the next 3 frames, whatever their kind */
static void put(Peer* P, int type, const void* p, size_t n, int faults);

/* the frames a message (as framed: [u32 length][u8 type][payload]) may wait in that player's batch */
static int waitFrames(const Peer* P, const uint8_t* m, size_t len) {
    if (sUrgent || len < 5) {
        return 0;
    }
    if (P->paceF <= 0) {
        /* (playing together: what a player does goes at the next 3 frames, but the host's room lists, which
           change every frame in a busy room (Rogueport's walkers), wait as a same-room player's do: the other
           game plays them out a list per 3 frames as they were made, statesync_room_pc.c. Every 3 frames they
           kept the host's world at 20 relay messages a second with nobody moving) */
        if (P->paceF == 0 && P->light && peerUp(P) && !P->watchLink) {
            /* (a light link playing together: what only says what came, the acknowledgement with no gap and the
               digests, rides the next batch going anyway, as a light link's does at a pace (LIGHT_ACK_FRAMES, which
               the other side's tail allows for). Each one at once was a relay message of its own: a guest
               watching the host's scene answered every reliable message with one) */
            if (m[4] == SS_MSG_ACK) {
                uint32_t flags = 0;
                if (len >= 17) {
                    memcpy(&flags, m + 9, 4);
                }
                if (!(flags & ACK_GAP)) {
                    return LIGHT_ACK_FRAMES;
                }
            } else if (m[4] == SS_MSG_ROOM || (m[4] == SS_MSG_REL && len >= 10 && m[9] == SS_R_DIGEST)) {
                return LIGHT_RIDE_FRAMES;
            }
        }
        return P->paceF == 0 && peerUp(P) && (m[4] == SS_MSG_NPCS || m[4] == SS_MSG_MOBJS) ? ROOM_LIST_FRAMES : 0;
    }
    switch (m[4]) {
        case SS_MSG_PLAYER:
        case SS_MSG_NPCS:
        case SS_MSG_MOBJS:
        case SS_MSG_ROOM: /* (the room's digest, every 150 frames: it waits with the lists; a light link's longer) */
            return P->light && P->paceF < LIGHT_RIDE_FRAMES ? LIGHT_RIDE_FRAMES : P->paceF;
        case SS_MSG_FWD: /* (a guest's place or room lists, passed on: the host sends a changed one at once) */
            return P->paceF;
        case SS_MSG_ACK:
            /* (a watcher's own wait for its batch: its host waits longer before it sends again) */
            if (P->light && P->paceF > 0 && !P->watchLink) {
                uint32_t flags = 0;
                if (len >= 17) {
                    memcpy(&flags, m + 9, 4);
                }
                if (!(flags & ACK_GAP)) {
                    return LIGHT_ACK_FRAMES; /* (nothing was lost: no hurry) */
                }
            }
            return P->watchLink && !S.host ? P->paceF : P->paceF < ROOM_ACK_FRAMES ? P->paceF : ROOM_ACK_FRAMES;
        case SS_MSG_PING: {
            uint32_t t[2] = {0, 0};
            if (len >= 13) {
                memcpy(t, m + 5, 8);
            }
            return t[1] != 0 ? 0 : P->paceF; /* (an answer at once: the round trip the Multiplayer page shows) */
        }
        case SS_MSG_REL:
            /* [seq][inner type]...: only the digests' (for the logs, every 5 s) wait */
            return len >= 10 && m[9] == SS_R_DIGEST
                       ? (P->light && P->paceF < LIGHT_RIDE_FRAMES ? LIGHT_RIDE_FRAMES : P->paceF)
                       : 0;
        default:
            return 0; /* (the hello, a co-op guest's controller and character) */
    }
}

/* a frame just went into that player's batch: the batch's deadline, its wait from the last batch (a stream
   gets one batch per pace; the first after a quiet goes at once) */
static void markDue(Peer* P, int waitF) {
    const unsigned long long now = ssNetMs();
    unsigned f = S.frame;
    unsigned long long ms = now;
    if (waitF > 0) {
        if ((int)(P->flushFrame + (unsigned)waitF - S.frame) > 0) {
            f = P->flushFrame + (unsigned)waitF;
        }
        if (P->flushMs + (unsigned long long)waitF * FRAME_MS > now) {
            ms = P->flushMs + (unsigned long long)waitF * FRAME_MS;
        }
    }
    if (!P->due || (int)(f - P->dueFrame) < 0) {
        P->dueFrame = f;
    }
    if (!P->due || ms < P->dueMs) {
        P->dueMs = ms;
    }
    P->due = 1;
}

static int sDrain; /* ssNetDrain: every batch at once */

/* what brought a batch forward (the log's "sooner by" with the counts: a message that couldn't wait for that
   player's pace, by its kind; a reliable one's by its inner kind, 100 up), so a test can see what spends the
   relay's day */
static unsigned sSoonBy[256];
static void noteSoon(const Peer* P, const uint8_t* m, size_t len, int waitF) {
    if (len < 5 || (P->paceF > 0 && waitF >= P->paceF) ||
        (P->due && (int)(P->dueFrame - (S.frame + (unsigned)waitF)) <= 0)) {
        return; /* (at the pace, or a batch already due as soon: it rides along) */
    }
    sSoonBy[(m[4] == SS_MSG_REL && len >= 10 ? 100 + m[9] : m[4]) & 0xFF]++;
}

/* that player's batch has something whose time has come */
static int batchDue(const Peer* P, unsigned long long now) {
    return (P->outLen > 0 || portIcePending(linkOf(P))) &&
           (sDrain || !P->due || (int)(S.frame - P->dueFrame) >= 0 || now >= P->dueMs);
}

/* (the ping rides a batch going anyway, stamped as it goes: its round trip is the link's own) */
static void pingWith(Peer* P, unsigned long long now) {
    if (peerUp(P) && now - P->lastPing > (P->light ? LIGHT_PING_MS : ROOM_PING_MS)) {
        const uint32_t t[2] = {(uint32_t)now, 0};
        P->lastPing = now;
        put(P, SS_MSG_PING, t, sizeof(t), 1);
    }
}

/* A host whose relay splits ("caps split", relay 0.5.1): every player's batch in one relay message, the
 * relay's day charged once: SPLIT four times, then for each player [u8 place: 0xFF the guest, 0 and 1 the
 * peers][u32 length][its frames]; the relay sends each part on as it sends the host's own messages to that
 * player. (No stream message starts with SPLIT: as a length it's over the relay's largest message, as with
 * TO_PEER.) A batch over BATCH_MAX (a resume's backlog) goes on its own as before */
#define SPLIT 0xFD
static void flushSplit(unsigned long long now) {
    size_t len = 4;
    int i, parts = 0, only = -1;
    for (i = 0; i < MAX_PEERS; i++) {
        Peer* P = &S.peer[i];
        if (P->outLen == 0) {
            if (portIcePending(i)) {
                pingWith(P, now);
                flushPeer(i); /* (all direct: nothing for the envelope; the ping rides it too) */
            }
            continue;
        }
        pingWith(P, now);
        portIceFlushLink(i); /* (what went direct, with its batch) */
        if (P->outLen > BATCH_MAX || !(S.wsOpen && pipe_()->state() == PORT_WS_OPEN)) {
            flushPeer(i);
            continue;
        }
        if (S.envCap < len + 5 + P->outLen) {
            const size_t cap = (len + 5 + P->outLen) * 2 + 4096;
            uint8_t* grown = (uint8_t*)realloc(S.env, cap);
            if (grown == NULL) {
                flushPeer(i); /* (no memory: on its own) */
                continue;
            }
            S.env = grown;
            S.envCap = cap;
        }
        S.env[len] = (uint8_t)(i == 0 ? 0xFF : i - 1);
        {
            const uint32_t n = (uint32_t)P->outLen;
            memcpy(S.env + len + 1, &n, 4);
        }
        memcpy(S.env + len + 5, P->out, P->outLen);
        len += 5 + P->outLen;
        parts++;
        only = i;
        P->outLen = 0;
        P->due = 0;
        P->flushFrame = S.frame;
        P->flushMs = now;
        if (P->tailAtFlush) {
            P->tailAtFlush = 0;
            P->lastResend = now;
        }
        P->batches++;
    }
    if (parts == 0) {
        return;
    }
    if (parts == 1) {
        /* (one player's alone: as before, taken back from the envelope) */
        Peer* P = &S.peer[only];
        P->batches--;
        memmove(P->out, S.env + 9, len - 9); /* (out has room: it held these bytes) */
        P->outLen = len - 9;
        flushPeer(only);
        return;
    }
    S.env[0] = S.env[1] = S.env[2] = S.env[3] = SPLIT;
    pipe_()->send(S.env, len);
    sOutMs = ssNetMs();
    if (!S.counting) {
        S.counting = 1;
        S.countFrom = S.rateFrame = S.frame;
    }
    S.batches++;
    S.rateBatches++;
}

/* the batches whose time has come (every 3 frames at the frame's end, and in a wait's pumps); a splitting
   relay's host sends every player's batch once any one's is due (the others ride along for nothing) */
static void flushDue(void) {
    const unsigned long long now = ssNetMs();
    int i, any = 0;
    if (!S.room) {
        return;
    }
    for (i = 0; i < MAX_PEERS; i++) {
        any |= batchDue(&S.peer[i], now);
    }
    if (!any) {
        return;
    }
    if (S.host && S.split) {
        flushSplit(now);
        return;
    }
    for (i = 0; i < MAX_PEERS; i++) {
        Peer* P = &S.peer[i];
        if (batchDue(P, now)) {
            pingWith(P, now);
            flushPeer(i);
        }
    }
}

/* the log's count of relay messages: every minute of play, and all of them as the session ends */
static void countLog(int all) {
    unsigned frames;
    int i;
    char per[64] = "";
    size_t k = 0;
    if (!S.room || !S.counting) {
        return;
    }
    for (i = 0; i < MAX_PEERS; i++) {
        if (S.peer[i].used && k + 16 < sizeof(per)) {
            k += (size_t)snprintf(per + k, sizeof(per) - k, "%s%d: %u", k ? ", " : "", S.peer[i].player,
                                  S.peer[i].batches);
        }
    }
    if (all) {
        frames = S.frame - S.countFrom;
        ssLog("net: relay messages: %u in all over %u frames, %.1f a minute of play (to player %s)", S.batches,
              frames, frames > 0 ? (double)S.batches * 3600.0 / (double)frames : 0.0, k ? per : "-");
        {
            char by[256] = "";
            size_t b = 0;
            for (i = 0; i < 256 && b + 16 < sizeof(by); i++) {
                if (sSoonBy[i] != 0) {
                    b += (size_t)snprintf(by + b, sizeof(by) - b, " %d:%u", i, sSoonBy[i]);
                }
            }
            ssLog("net: relay batches sooner than the pace by kind:%s", b ? by : " none");
        }
    } else {
        ssLog("net: relay messages: %u in the last minute of play, %u requests of the relay's day an hour at this "
              "rate (to player %s, in all)",
              S.rateBatches, (S.rateBatches * 60u + 19u) / 20u, k ? per : "-");
        S.rateBatches = 0;
        S.rateFrame = S.frame;
    }
}

/* the key's rounds and the seal: Mbed TLS's (online_seal_pc.c); the tests' stand-in passes them
   through as they are (the headless build has no sealing) */
static int pakeBegin(Peer* P, uint8_t* out, size_t cap, size_t* n) {
    if (S.testRelay) {
        memcpy(out, "pake1", 5); // NOLINT(bugprone-not-null-terminated-result): a 5-byte token, its length sent
        *n = 5;
        return 1;
    }
    return portPakeBeginAt(linkOf(P), S.host, S.code + PORT_ONLINE_ROOM_HALF, out, cap, n);
}

static int pakeOne(Peer* P, const uint8_t* in, size_t len, uint8_t* out, size_t cap, size_t* n) {
    if (S.testRelay) {
        memcpy(out, "pake2", 5); // NOLINT(bugprone-not-null-terminated-result): a 5-byte token, its length sent
        *n = 5;
        return len == 5 && !memcmp(in, "pake1", 5);
    }
    return portPakeRoundOneAt(linkOf(P), in, len, out, cap, n);
}

static int pakeTwo(Peer* P, const uint8_t* in, size_t len) {
    if (S.testRelay) {
        return len == 5 && !memcmp(in, "pake2", 5);
    }
    return portPakeRoundTwoAt(linkOf(P), in, len);
}

static void keyReset(Peer* P) {
    portIceStop(linkOf(P)); /* (its packets are sealed with this key: the direct way goes with it) */
    if (!S.testRelay) {
        portSealResetAt(linkOf(P));
    }
    P->keyed = P->pakeSent = 0;
}

/* this side's first round (once a session) */
static void startPake(Peer* P) {
    uint8_t m[512];
    size_t n = 0;
    if (P->pakeSent) {
        return;
    }
    P->pakeSent = 1;
    P->pakeAt = ssNetMs();
    if (!pakeBegin(P, m, sizeof(m), &n)) {
        snprintf(S.failed, sizeof(S.failed), "A secure connection couldn't be set up.");
        ssLog("net: the room's key couldn't start");
        return;
    }
    outFrame(P, R_PAKE1, m, n);
    flushOut();
}

/* one whole message sealed into the next relay message */
static int sealOut(Peer* P, const void* data, size_t len) {
    uint8_t* sealed;
    size_t n;
    if (!P->keyed) {
        return 0;
    }
    /* (checked before the seal counts it: one that can't go fails here, and the put drops the link) */
    if (!outRoom(P, len + (S.testRelay ? 0 : PORT_SEAL_TAG))) {
        return 0;
    }
    if (S.testRelay) {
        outFrame(P, R_SEALED, data, len);
        return 1;
    }
    sealed = (uint8_t*)malloc(len + PORT_SEAL_TAG);
    if (sealed == NULL) {
        return 0;
    }
    n = portSealAt(linkOf(P), PORT_SEAL_STREAM, (const unsigned char*)data, len, sealed);
    outFrame(P, R_SEALED, sealed, n);
    free(sealed);
    return 1;
}

/* ---- the sockets ---- */

/* a room: one player's link lost (its key again once it's back: the relay says so) */
static void linkLost(Peer* P, const char* why) {
    if (P->helloIn) {
        ssLog("net: connection %s (%s)", S.host ? "to a player lost" : "lost", why);
        P->reconnects++;
    }
    keyReset(P);
    P->helloIn = 0;
    P->outLen = 0;
    P->due = 0;
}

/* a room: the relay's connection gone, however it went (closed by it, a read failure, or given up on
   here when it went quiet: pipeDrop): a fresh window to reach it again, measured from now, the tries
   backing off as when it was first asked, and only SERVICE_GRACE_MS of them unanswered is "can't reach" (from the
   session's start instead, a drop late in a session was said at once, before any try) */
static int osRandom(void* out, size_t n);

/* a wait between lo and hi ms, the system's randomness choosing (rooms coming back after the same restart
   spread over a second, not all at once) */
static unsigned long long jitterMs(unsigned long long lo, unsigned long long hi) {
    uint32_t r = 0;
    if (!osRandom(&r, sizeof(r))) {
        r = (uint32_t)(ssNetMs() * 2654435761ull);
    }
    return lo + (hi > lo ? (unsigned long long)r % (hi - lo + 1) : 0);
}

/* the relay still unreachable: the next wait, twice the last (2 s at least, BACKOFF_CAP_MS at most), a quarter
   either way */
static unsigned long long backoffNext(unsigned long long last) {
    unsigned long long next = last < 1000ull ? 2000ull : last * 2;
    if (next > BACKOFF_CAP_MS) {
        next = BACKOFF_CAP_MS;
    }
    return jitterMs(next - next / 4, next + next / 4);
}

static void relayGone(unsigned long long now) {
    S.beganAt = now;
    S.triesSince = 0;
    /* (a drop of a connection that was up: asked again at once, then from half a second to one and a half,
       growing while it can't be reached: roomPump) */
    S.retryNow = 1;
    S.backoff = jitterMs(500, 1500);
}

/* a room: the relay's connection closed (and opened again: its ticket keeps this game's place) */
static void pipeDrop(void) {
    int i;
    if (S.wsOpen) {
        pipe_()->close();
        S.wsOpen = 0;
        S.wsTry = ssNetMs();
        relayGone(S.wsTry);
    }
    for (i = 0; i < MAX_PEERS; i++) {
        linkLost(&S.peer[i], "the relay's connection closed");
        S.peer[i].inPlace = 0; /* (the relay says who's there again when this game's back) */
        S.peer[i].hereAt = 0;
    }
    S.prxLen = 0;
    portNetFaultsReset();
}

static void dropConn(Peer* P, const char* why) {
    if (S.room) {
        if (S.host) {
            /* one player's: its key again at once (theirs starts over when our first round comes);
               the relay's connection only when nothing at all has come from it for a while */
            linkLost(P, why);
            portNetFaultsReset();
            if (S.wsOpen && ssNetMs() - S.pipeRx > (unsigned long long)portNetFaultsQuietMs(QUIET_MS)) {
                ssLog("net: nothing from the relay: its connection again");
                pipeDrop();
            } else if (S.wsOpen && P->used && !P->refusedLink) {
                startPake(P); /* (a removed player's: not, until the relay says it's back) */
            }
            return;
        }
        if (P->helloIn) {
            ssLog("net: connection lost (%s)", why);
            P->reconnects++;
            P->helloIn = 0;
        }
        pipeDrop();
        return;
    }
    if (P->conn != BAD_SOCKET) {
        closeSocket(P->conn);
        P->conn = BAD_SOCKET;
        if (P->helloIn) {
            ssLog("net: connection to player %d lost (%s)", P->player, why);
            P->reconnects++;
            S.noHello = 0;
        } else if (!S.host && ++S.noHello >= 3 && S.refused[0] == '\0') {
            /* a guest: the game there answers no hello of this kind, time after time (0.4's online play,
               which closes on this game's; another program): refused, not tried forever */
            snprintf(S.refused, sizeof(S.refused), "%s",
                     "The game there isn't this version's online play (an older Paper Cut, or another program). "
                     "Both need the same build.");
            ssLog("net: refused: %s", S.refused);
        }
    }
    P->helloIn = 0;
    P->writeFailed = 0;
    P->rxLen = 0;
    P->qHead = P->qLen = 0; /* (what was waiting to go: the reliable ones come again with the resume) */
    P->lostAt = ssNetMs();
    portNetFaultsReset(); /* (every connection's held messages: the reliable ones come again) */
}

/* as much as the socket takes now (never waited for): the bytes taken, -1 on a failure */
static long sendSome(Socket s, const uint8_t* p, size_t len) {
    size_t at = 0;
    while (at < len) {
        const size_t chunk = len - at < (1u << 20) ? len - at : (1u << 20);
        const int n = (int)send(s, (const char*)p + at, (int)chunk, SEND_FLAGS);
        if (n > 0) {
            at += (size_t)n;
            sOutMs = ssNetMs();
            continue;
        }
        if (n < 0 && WOULD_BLOCK()) {
            break; /* (full: the rest later) */
        }
        return -1;
    }
    return (long)at;
}

/* by address: what's waiting for that player's socket, as much as it takes now; 0 on a failure */
static size_t qWaiting(const Peer* P) {
    return P->qLen - P->qHead;
}

/* the bytes to that player still on their way out: by address its queue; in a room its batch so far
   plus what the relay's connection hasn't written yet (every player's: one connection) */
static size_t peerBacklog(const Peer* P) {
    return S.room ? P->outLen + pipe_()->backlog() : qWaiting(P);
}

static int flushQueue(Peer* P) {
    long n;
    if (qWaiting(P) == 0 || P->conn == BAD_SOCKET || S.blackout) {
        return 1;
    }
    n = sendSome(P->conn, P->q + P->qHead, qWaiting(P));
    if (n < 0) {
        return 0;
    }
    /* (the sent bytes skipped, never the whole queue copied on each message while the socket's full) */
    P->qHead += (size_t)n;
    if (P->qHead == P->qLen) {
        P->qHead = P->qLen = 0;
    }
    return 1;
}

/* by address: the bytes out to that player, the socket's now and the rest queued (sent each pump, so a
   player whose game stops reading never holds up this one or the others); 0 on a failure, or too much
   waiting (OUT_CAP: that player is dropped) */
static int sendQueued(Peer* P, const void* data, size_t len) {
    const uint8_t* p = (const uint8_t*)data;
    if (!flushQueue(P)) {
        return 0;
    }
    if (qWaiting(P) == 0 && !S.blackout) {
        const long n = sendSome(P->conn, p, len);
        if (n < 0) {
            return 0;
        }
        p += n;
        len -= (size_t)n;
    }
    if (len == 0) {
        return 1;
    }
    if (qWaiting(P) + len > OUT_CAP) {
        ssLog("net: player %d's game takes nothing (%u bytes waiting): dropped", P->player, (unsigned)qWaiting(P));
        return 0;
    }
    if (P->qHead > 0 && (P->qLen + len > P->qCap || P->qHead > P->qLen / 2)) {
        /* (compacted only when the sent part is most of it, or room's needed: each byte moves about once) */
        memmove(P->q, P->q + P->qHead, qWaiting(P));
        P->qLen -= P->qHead;
        P->qHead = 0;
    }
    if (P->qLen + len > P->qCap) {
        const size_t cap = (P->qLen + len) * 2 + 65536;
        uint8_t* grown = (uint8_t*)realloc(P->q, cap);
        if (grown == NULL) {
            return 0;
        }
        P->q = grown;
        P->qCap = cap;
    }
    memcpy(P->q + P->qLen, p, len);
    P->qLen += len;
    return 1;
}

/* the whole buffer on its way (sealed into the room's batch, or onto the socket and its queue); 0 on a
   failure */
static int writeAll(Peer* P, const void* data, size_t len) {
    if (S.room) {
        /* direct when that way's up (port/online_ice.h; a message too big for it goes by the relay), and by
           the relay as well while it looks shaky: the other side takes a reliable one once, the latest
           unreliable one wins. Either way at the player's pace: the direct way's packets go with its batch
           (flushPeer) */
        const int waitF = waitFrames(P, (const uint8_t*)data, len); /* (read before it's sealed) */
        const int link = linkOf(P);
        if (waitF == 0 && len >= 5 && ((const uint8_t*)data)[4] != SS_MSG_PING &&
            ((const uint8_t*)data)[4] != SS_MSG_ACK) {
            P->keepSteps = 0; /* (something of the player's own, at once: a light link's keep-alive from its first) */
        }
        if (portIceUp(link) && portIceSend(link, data, len) && !portIceDual(link)) {
            markDue(P, waitF);
            return 1;
        }
        /* (by the relay: what made its batch go sooner than the pace, counted for the log) */
        noteSoon(P, (const uint8_t*)data, len, waitF);
        if (!sealOut(P, data, len)) {
            return 0;
        }
        markDue(P, waitF);
        return 1;
    }
    if (P->conn == BAD_SOCKET) {
        return 0;
    }
    return sendQueued(P, data, len);
}

/* the faults' messages carry their connection's index first */
static int faultsWrite(const void* data, size_t len) {
    const uint8_t* m = (const uint8_t*)data;
    Peer* P;
    if (len < 1 || m[0] >= MAX_PEERS) {
        return 1;
    }
    P = &S.peer[m[0]];
    if (!P->used || !linkUp(P)) {
        return 1; /* (gone meanwhile: lost with it) */
    }
    if (!writeAll(P, m + 1, len - 1)) {
        P->writeFailed = 1; /* (dropped after the faults' pass, never during it) */
    }
    return 1;
}

static void dropFailed(void) {
    int i;
    for (i = 0; i < MAX_PEERS; i++) {
        if (S.peer[i].writeFailed) {
            S.peer[i].writeFailed = 0;
            dropConn(&S.peer[i], "write failed");
        }
    }
}

/* $TTYD_WIRE_CHECK=1 (tests): every message out is searched for what looks like an address of this
 * program (an 8-byte word inside its image: its code and its data, where the game's tables are; the heap's
 * addresses are too like a run of small numbers to tell apart): the games playing
 * together are other programs (other platforms, other builds), so nothing that came from a pointer may
 * cross. Each find is logged "WIRE: ..." (the test pass fails on it). Windows only (the test machine's). */
#ifdef _WIN32
extern char __ImageBase;
#endif

static void wireCheck(int type, const uint8_t* p, size_t n) {
    static int sOn = -1;
    static uintptr_t sLo[2], sHi[2];
    size_t i;
    if (sOn < 0) {
        const char* v = getenv("TTYD_WIRE_CHECK");
        sOn = v != NULL && *v != '\0' && *v != '0';
#ifdef _WIN32
        if (sOn) {
            const IMAGE_DOS_HEADER* dos = (const IMAGE_DOS_HEADER*)&__ImageBase;
            const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)((const char*)dos + dos->e_lfanew);
            sLo[0] = (uintptr_t)&__ImageBase;
            sHi[0] = sLo[0] + nt->OptionalHeader.SizeOfImage;
        }
#endif
    }
    if (!sOn) {
        return;
    }
    for (i = 0; i + 8 <= n; i += 4) {
        uint64_t w;
        int r;
        memcpy(&w, p + i, 8);
        for (r = 0; r < 2; r++) {
            if (sHi[r] > sLo[r] && w >= sLo[r] && w < sHi[r]) {
                ssLog("WIRE: message type %d (%u bytes) carries an address of this program at byte %u", type,
                      (unsigned)n, (unsigned)i);
                return;
            }
        }
    }
}

/* one message out to one game: through the faults (but the hello) */
static void put(Peer* P, int type, const void* p, size_t n, int faults) {
    uint8_t buf[6 + 65536];
    uint8_t* m = buf;
    const uint32_t len = (uint32_t)(n + 1);
    if (!linkUp(P)) {
        return;
    }
    if (n > 0) {
        wireCheck(type, (const uint8_t*)p, n);
    }
    if (n + 6 > sizeof(buf)) {
        m = (uint8_t*)malloc(n + 6);
        if (m == NULL) {
            return;
        }
    }
    m[0] = (uint8_t)(P - S.peer);
    memcpy(m + 1, &len, 4);
    m[5] = (uint8_t)type;
    if (n > 0) {
        memcpy(m + 6, p, n);
    }
    if (!faults || !portNetFaultsSend(m, n + 6, 1, ssNetMs(), faultsWrite)) {
        if (!writeAll(P, m + 1, n + 5)) {
            P->writeFailed = 1;
        }
    }
    if (m != buf) {
        free(m);
    }
    P->sent++;
    dropFailed();
}

/* ---- the settings every player must have the same (protocol 13) ----
 * Luigi's partners, the Paper Mario 64 partners and the Pixls are in the hello's mods list as tokens ("luigip",
 * "pm64", "pixls"): before, a session whose games differed there was refused. Now the host sends its values
 * (Hello.match) and a guest whose tokens differ takes them for the session (joinAdopt: settings.txt keeps the
 * player's own, portSettingsExtraSaveAs, and they come back when it leaves, ssNetJoinAdoptBack). What only the
 * guest's own device can provide stays a refusal, said plainly: the host's linked game it hasn't linked
 * (Hello.links), user mods (loaded at start, never turned on or off while the game runs). */
static const char* const kMatchKeys[] = {"luigi_partners", "pm64_partners", "pixls", "spm_pixl_partner",
                                         "spm_pixl_on_1", "spm_pixl_on_2", "spm_pixl_on_3", "spm_pixl_on_4",
                                         "spm_pixl_on_5", "spm_pixl_on_6", "spm_pixl_on_7"};

static uint32_t helloLinks(void) {
    return (portPm64Linked() != PM64_NONE ? HELLO_LINK_PM64 : 0u) | (portSpmLinked() ? HELLO_LINK_SPM : 0u) |
           (portLuigiFriendsFit() ? HELLO_LINK_LUIGI : 0u);
}

/* the host's must-match settings, "key=value,..." (a key with no value here left out) */
static void matchText(char* out, size_t cap) {
    size_t i, n = 0;
    out[0] = '\0';
    portGameplusDeclare(); /* (luigi_partners: declared on first use) */
    portSpmPixlDeclare();  /* (spm_pixl_partner, spm_pixl_on_<n>) */
    for (i = 0; i < sizeof(kMatchKeys) / sizeof(kMatchKeys[0]); i++) {
        int v;
        if (portSettingsExtraRaw(kMatchKeys[i], &v) && n + 40 < cap) {
            n += (size_t)snprintf(out + n, cap - n, "%s%s=%d", n > 0 ? "," : "", kMatchKeys[i], v);
        }
    }
}

/* key's value in a match list: 1 and *value, 0 when the list hasn't it */
static int matchValue(const char* list, const char* key, int* value) {
    const size_t k = strlen(key);
    const char* at = list;
    while (at != NULL && *at != '\0') {
        if (strncmp(at, key, k) == 0 && at[k] == '=') {
            *value = (int)strtol(at + k + 1, NULL, 10);
            return 1;
        }
        at = strchr(at, ',');
        at = at != NULL ? at + 1 : NULL;
    }
    return 0;
}

/* a guest's settings taken from the host for the session: the player's own, put back when it ends */
#define ADOPT_MAX 16
static struct {
    char key[32];
    int own, host;
    int known; /* own is the player's (else the setting's default afterwards) */
} sAdopt[ADOPT_MAX];
static int sAdoptN;
static int sAdoptTold; /* "Using the host's settings" said this session */

static int adoptKey(const char* key, int value) {
    char text[16];
    int now = 0, i;
    const int known = portSettingsExtraRaw(key, &now);
    if (known && now == value) {
        return 0;
    }
    for (i = 0; i < sAdoptN && strcmp(sAdopt[i].key, key) != 0; i++) {
    }
    if (i == sAdoptN) {
        if (sAdoptN >= ADOPT_MAX || strlen(key) >= sizeof(sAdopt[0].key)) {
            return 0;
        }
        snprintf(sAdopt[i].key, sizeof(sAdopt[0].key), "%s", key);
        sAdopt[i].own = known ? now : 0;
        sAdopt[i].known = known;
        sAdoptN++;
    }
    sAdopt[i].host = value;
    snprintf(text, sizeof(text), "%d", value);
    portSettingsExtraForce(key, text);
    /* (settings.txt: the player's own, or nothing for a value the player never had: statesync_battle_pc.c's
       field rules do the same) */
    portSettingsExtraSaveAs(key, sAdopt[i].known ? 1 : 2, sAdopt[i].own);
    ssLog("settings: %s=%d, the host's, for the session (this player's own: %d%s)", key, value, sAdopt[i].own,
          sAdopt[i].known ? "" : ", its default");
    return 1;
}

static int adoptFrom(const char* list, const char* key) {
    int v;
    return matchValue(list, key, &v) ? adoptKey(key, v) : 0;
}

void ssNetHostSettingsNotice(void) {
    if (!sAdoptTold) {
        sAdoptTold = 1;
        portCoopNotice("Using the host's settings. Online, Rules lists what changed.");
    }
}

/* a guest, the host's hello (before the refusal's look, before anything of the session is taken): where the two
   games' switches differ, the host's for the session. What still differs after is refused (refusal) */
static void joinAdopt(const Hello* h) {
    char theirs[sizeof(h->mods) + 1], ours[sizeof(h->mods) + 1], rest[sizeof(h->mods) + 1];
    char match[sizeof(h->match) + 1];
    int tPm64, tPixls, tLuigi, oPm64, oPixls, oLuigi, changed = 0;
    if (S.host || !h->host || h->proto != protoOf()) {
        return;
    }
    snprintf(match, sizeof(match), "%.*s", (int)sizeof(h->match), h->match);
    snprintf(theirs, sizeof(theirs), "%.*s", (int)sizeof(h->mods), h->mods);
    if (match[0] == '\0' || !strcmp(theirs, modsName())) {
        return;
    }
    modsWithoutExtras3(theirs, rest, sizeof(rest), &tPm64, &tPixls, &tLuigi);
    modsWithoutExtras3(modsName(), ours, sizeof(ours), &oPm64, &oPixls, &oLuigi);
    {
        /* nothing taken when the refusal comes anyway (refusal): another disc release or build kind, user mods
           that differ, or a game the host has on that only this device could provide and hasn't linked */
        char build[sizeof(h->build) + 1], game[sizeof(h->game) + 1];
        snprintf(build, sizeof(build), "%.*s", (int)sizeof(h->build), h->build);
        snprintf(game, sizeof(game), "%.*s", (int)sizeof(h->game), h->game);
        if (strlen(game) < 6 || strncmp(game, portVersionSelf()->id, 6) != 0 ||
            headlessBuild(build) != headlessBuild(buildName()) || strcmp(rest, ours) != 0 ||
            (tPm64 && !oPm64 && portPm64Linked() == PM64_NONE) || (tPixls && !oPixls && !portSpmLinked()) ||
            (tLuigi && !oLuigi && !portLuigiFriendsFit())) {
            return;
        }
    }
    if (tLuigi != oLuigi) {
        changed += adoptFrom(match, "luigi_partners");
    }
    if (tPm64 != oPm64) {
        changed += adoptFrom(match, "pm64_partners");
    }
    if (tPixls != oPixls) {
        changed += adoptFrom(match, "pixls");
    }
    if (changed > 0) {
        portSettingsApply();
    }
    if (tPixls != oPixls && portSpmLinked()) {
        /* (the switch alone may not do: which Pixl each partner has out decides whether they change play) */
        modsWithoutExtras3(modsName(), ours, sizeof(ours), &oPm64, &oPixls, &oLuigi);
        if (tPixls != oPixls) {
            size_t i;
            int more = 0;
            for (i = 3; i < sizeof(kMatchKeys) / sizeof(kMatchKeys[0]); i++) {
                more += adoptFrom(match, kMatchKeys[i]);
            }
            if (more > 0) {
                portSettingsApply();
                changed += more;
            }
        }
    }
    if (changed > 0) {
        ssLog("net: the host's settings taken for the session (%d): their mods \"%s\", this game's now \"%s\"", changed,
              theirs, modsName());
        ssNetHostSettingsNotice();
    }
}

/* the session over (statesync_battle_pc.c's rulesStop), or this guest refused: the player's own back */
void ssNetJoinAdoptBack(const char* why) {
    int i;
    char value[16];
    sAdoptTold = 0;
    if (sAdoptN == 0) {
        return;
    }
    for (i = 0; i < sAdoptN; i++) {
        portSettingsExtraSaveAs(sAdopt[i].key, 0, 0);
        if (sAdopt[i].known) {
            snprintf(value, sizeof(value), "%d", sAdopt[i].own);
            portSettingsExtraForce(sAdopt[i].key, value);
        } else {
            portSettingsExtraToDefault(sAdopt[i].key);
        }
    }
    portSettingsApply();
    ssLog("settings: this game's own %d switches back from the host's (%s)", sAdoptN, why);
    sAdoptN = 0;
}

int ssNetJoinAdoptCount(void) {
    return sAdoptN;
}

const char* ssNetJoinAdoptAt(int i, int* own, int* host) {
    if (i < 0 || i >= sAdoptN) {
        return NULL;
    }
    *own = sAdopt[i].own;
    *host = sAdopt[i].host;
    return sAdopt[i].key;
}

static void fillHello(Hello* h, const Peer* P, int reset, int full) {
    memset(h, 0, sizeof(*h));
    h->magic = SS_MAGIC;
    h->host = (uint32_t)S.host;
    h->nonce = S.nonce;
    h->peerNonce = P != NULL ? P->peerNonce : 0;
    h->expect = P != NULL ? P->rxExpect : 0;
    h->reset = (uint32_t)reset;
    h->player = (uint32_t)(S.host ? (P != NULL ? P->player : 0) : S.me);
    h->full = (uint32_t)full;
    snprintf(h->build, sizeof(h->build), "%s", buildName());
    snprintf(h->game, sizeof(h->game), "%.6s", portVersionSelf()->id);
    snprintf(h->mods, sizeof(h->mods), "%s", modsName());
    h->proto = protoOf();
    /* 0.6.0: the first release that plays this protocol (online_social_pc.c), so an older game's refusal names
       it; older games leave the word 0 and never read it */
    h->spare = portSyncPackVersion(portSyncLowestVersion(protoOf()));
    h->links = helloLinks();
    if (S.host) {
        matchText(h->match, sizeof(h->match));
    }
}

/* a hello as it came (n bytes): one from before the mods' list has none; 0 too short */
static int readHello(Hello* h, const uint8_t* p, size_t n) {
    if (n < HELLO_MIN) {
        return 0;
    }
    memset(h, 0, sizeof(*h));
    memcpy(h, p, n < sizeof(*h) ? n : sizeof(*h));
    return 1;
}

static void sendHello(Peer* P, int reset) {
    Hello h;
    fillHello(&h, P, reset, 0);
    put(P, SS_MSG_HELLO, &h, sizeof(h), 0);
}

/* the host's hello on a connection with no place (refused, or full): straight on its socket */
static void lobbyHello(Socket s, int full) {
    uint8_t m[5 + sizeof(Hello)];
    const uint32_t len = (uint32_t)(sizeof(Hello) + 1);
    Hello h;
    fillHello(&h, NULL, 0, full);
    memcpy(m, &len, 4);
    m[4] = SS_MSG_HELLO;
    memcpy(m + 5, &h, sizeof(h));
    (void)sendSome(s, m, sizeof(m)); /* (a new connection's empty buffer takes it whole; never waited for) */
}

static void socketOptions(Socket s) {
    int one = 1;
    onlineNonBlocking(s, 1);
    setsockopt(s, IPPROTO_TCP, TCP_NODELAY, (const char*)&one, sizeof(one));
}

/* a guest: connected to the host */
static void connected(Socket s) {
    Peer* P = RP;
    if (P->conn != BAD_SOCKET) {
        dropConn(P, "replaced by a new connection");
    }
    P->conn = s;
    socketOptions(s);
    P->lastRx = P->lastPing = P->connectedAt = ssNetMs();
    P->rxLen = 0;
    P->helloIn = 0;
    portNetFaultsReset();
    ssLog("net: connected to the host");
    portOnlineJoinStep(PORT_JOIN_KEY); /* (by address: reached, and no key to agree) */
    sendHello(P, 0);
}

static int splitAddress(const char* in, char* host, size_t hostSize, int* port) {
    const char* colon;
    *port = SS_DEFAULT_PORT;
    if (in[0] == '[') {
        const char* end = strchr(in, ']');
        if (end == NULL) {
            return 0;
        }
        snprintf(host, hostSize, "%.*s", (int)(end - in - 1), in + 1);
        if (end[1] == ':') {
            *port = (int)strtol(end + 2, NULL, 10);
        }
        return 1;
    }
    colon = strrchr(in, ':');
    if (colon != NULL && strchr(in, ':') == colon) {
        snprintf(host, hostSize, "%.*s", (int)(colon - in), in);
        *port = (int)strtol(colon + 1, NULL, 10);
    } else {
        snprintf(host, hostSize, "%s", in);
    }
    return 1;
}

/* ---- the host's address looked up off the game's thread (a name's lookup can take seconds) ---- */

#define RESOLVED_MAX 4
#define RESOLVE_AGAIN_MS 30000 /* a name looked up again this often (its address may change) */

typedef struct Lookup {
    char host[128], port[16];
    struct sockaddr_storage addr[RESOLVED_MAX];
    int addrLen[RESOLVED_MAX];
    int n;
    volatile long state; /* 0 under way, 1 done, 2 let go by the game (the lookup frees itself) */
} Lookup;

static struct {
    Lookup* busy;    /* the lookup under way, NULL none */
    Lookup* done;    /* the last one's answer */
    unsigned long long doneAt;
} sLook;

static long lookCas(volatile long* v, long from, long to) {
#ifdef _WIN32
    return InterlockedCompareExchange(v, to, from);
#else
    long seen = from;
    __atomic_compare_exchange_n(v, &seen, to, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
    return seen;
#endif
}

static void lookRun(Lookup* L) {
    struct addrinfo hints, *res = NULL, *ai;
    memset(&hints, 0, sizeof(hints));
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_family = AF_UNSPEC;
    if (getaddrinfo(L->host, L->port, &hints, &res) == 0) {
        for (ai = res; ai != NULL && L->n < RESOLVED_MAX; ai = ai->ai_next) {
            if (ai->ai_addrlen <= sizeof(L->addr[0])) {
                memcpy(&L->addr[L->n], ai->ai_addr, ai->ai_addrlen);
                L->addrLen[L->n++] = (int)ai->ai_addrlen;
            }
        }
        freeaddrinfo(res);
    }
}

/* the lookup's end: done, or freed here when the game let it go meanwhile */
static void lookFinish(Lookup* L) {
    if (lookCas(&L->state, 0, 1) == 2) {
        free(L);
    }
}

#if defined(_WIN32)
static DWORD WINAPI lookThread(LPVOID arg) {
    lookRun((Lookup*)arg);
    lookFinish((Lookup*)arg);
    return 0;
}
#elif !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
#include <pthread.h>
static void* lookThread(void* arg) {
    lookRun((Lookup*)arg);
    lookFinish((Lookup*)arg);
    return NULL;
}
#endif

static void lookStart(const char* host, const char* port) {
    Lookup* L = (Lookup*)calloc(1, sizeof(Lookup));
    int started = 0;
    if (L == NULL) {
        return;
    }
    snprintf(L->host, sizeof(L->host), "%s", host);
    snprintf(L->port, sizeof(L->port), "%s", port);
#if defined(_WIN32)
    {
        HANDLE t = CreateThread(NULL, 0, lookThread, L, 0, NULL);
        if (t != NULL) {
            CloseHandle(t);
            started = 1;
        }
    }
#elif !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
    {
        pthread_t t;
        if (pthread_create(&t, NULL, lookThread, L) == 0) {
            pthread_detach(t);
            started = 1;
        }
    }
#endif
    if (!started) {
        lookRun(L); /* (no thread: here, as before) */
        lookFinish(L);
    }
    sLook.busy = L;
}

/* the lookups let go (the session's end): one under way frees itself when it's done */
static void lookStop(void) {
    if (sLook.busy != NULL && lookCas(&sLook.busy->state, 0, 2) != 0) {
        free(sLook.busy); /* (it was done already) */
    }
    sLook.busy = NULL;
    free(sLook.done);
    sLook.done = NULL;
}

/* the host's addresses: the last lookup's while it's fresh, else a new one started (NULL until done) */
/* the lookup under way finished: its answer taken as the last one */
static void lookTake(unsigned long long now) {
    if (sLook.busy != NULL && lookCas(&sLook.busy->state, 1, 1) == 1) { /* (an acquire: its answer seen whole) */
        free(sLook.done);
        sLook.done = sLook.busy;
        sLook.busy = NULL;
        sLook.doneAt = now;
    }
}

static const Lookup* lookAddresses(const char* host, const char* port, unsigned long long now) {
    lookTake(now);
    if (sLook.done != NULL && (strcmp(sLook.done->host, host) != 0 || strcmp(sLook.done->port, port) != 0)) {
        free(sLook.done);
        sLook.done = NULL;
    }
    /* (looked up again now and then; no answer, again after a few seconds) */
    if (sLook.busy == NULL &&
        (sLook.done == NULL || now - sLook.doneAt > (sLook.done->n > 0 ? RESOLVE_AGAIN_MS : 3000ull))) {
        lookStart(host, port);
        lookTake(now); /* (no thread: answered at once) */
    }
    return sLook.done != NULL && sLook.done->n > 0 ? sLook.done : NULL; /* (the last answer meanwhile) */
}

static void tryConnect(void) {
    static unsigned sAddrPick;
    char host[128], port[16];
    int p, k;
    unsigned start;
    const Lookup* L;
    if (!splitAddress(S.address, host, sizeof(host), &p)) {
        return;
    }
    snprintf(port, sizeof(port), "%d", p);
    if ((L = lookAddresses(host, port, ssNetMs())) == NULL || L->n <= 0) {
        return;
    }
    start = sAddrPick++;
    for (k = 0; k < L->n; k++) {
        const int i = (int)((start + (unsigned)k) % (unsigned)L->n);
        const struct sockaddr* a = (const struct sockaddr*)&L->addr[i];
        Socket s = socket(a->sa_family, SOCK_STREAM, IPPROTO_TCP);
        if (s == BAD_SOCKET) {
            continue;
        }
        /* never waited for: the game goes on (a refused connect takes Windows about 2 seconds);
           connectPoll finishes it */
        onlineNonBlocking(s, 1);
        if (connect(s, a, L->addrLen[i]) == 0) {
            connected(s);
            return;
        }
        if (WOULD_BLOCK()) {
            S.pending = s;
            S.pendingAt = ssNetMs();
            break;
        }
        closeSocket(s);
    }
}

/* a connect that failed (the socket's error; -1 refused, -2 too slow): logged when the reason changes */
static void connectNote(int why) {
    static int sLast;
    if (why != sLast) {
        sLast = why;
        ssLog("net: can't reach the host at %s yet (%s %d): trying again", S.address,
              why == -2 ? "no answer in 3 s" : "error", why);
    }
}

/* the guest's connect under way: done (connected), failed or too slow (closed: tried again) */
static void connectPoll(void) {
    fd_set w, e;
    struct timeval none = {0, 0};
    int err = 0;
    socklen_t len = sizeof(err);
    if (S.pending == BAD_SOCKET) {
        return;
    }
    FD_ZERO(&w);
    FD_ZERO(&e);
    FD_SET(S.pending, &w);
    FD_SET(S.pending, &e);
    if (select((int)S.pending + 1, NULL, &w, &e, &none) > 0) {
        Socket s = S.pending;
        S.pending = BAD_SOCKET;
        if (FD_ISSET(s, &w) && !FD_ISSET(s, &e) &&
            getsockopt(s, SOL_SOCKET, SO_ERROR, (char*)&err, &len) == 0 && err == 0) {
            connected(s);
        } else {
            connectNote(err != 0 ? err : -1);
            closeSocket(s);
        }
        return;
    }
    if (ssNetMs() - S.pendingAt > 3000) {
        connectNote(-2);
        closeSocket(S.pending);
        S.pending = BAD_SOCKET;
    }
}

static void openListen(void) {
    struct sockaddr_in6 a6;
    int off = 0, one = 1;
    Socket s = socket(AF_INET6, SOCK_STREAM, IPPROTO_TCP);
    if (s == BAD_SOCKET) {
        ssLog("net: no socket");
        return;
    }
    setsockopt(s, IPPROTO_IPV6, IPV6_V6ONLY, (const char*)&off, sizeof(off)); /* IPv4 too */
#ifdef _WIN32
    /* (Windows' SO_REUSEADDR lets another program bind the same port as well and take connections
       meant for this one, silently: a second game hosting, another program. The port is this game's.) */
    setsockopt(s, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char*)&one, sizeof(one));
#else
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&one, sizeof(one));
#endif
    memset(&a6, 0, sizeof(a6));
    a6.sin6_family = AF_INET6;
    a6.sin6_port = htons((unsigned short)S.port);
    a6.sin6_addr = in6addr_any;
    if (bind(s, (struct sockaddr*)&a6, sizeof(a6)) != 0 || listen(s, 4) != 0) {
        ssLog("net: can't listen on port %d", S.port);
        closeSocket(s);
        return;
    }
    onlineNonBlocking(s, 1);
    S.listen = s;
    ssLog("net: listening on port %d", S.port);
}

/* ---- reliable messages ---- */

static void freeKept(Kept* k) {
    free(k->data);
    k->data = NULL;
}

static void resetReliable(Peer* P) {
    uint32_t s;
    for (s = P->txBase; s != P->txNext; s++) {
        freeKept(&P->log[s % LOG_CAP]);
    }
    P->txBase = P->txNext = P->resendNext = 0;
    P->tailAtFlush = 0;
    P->rxExpect = 0;
    P->ackSent = 0xFFFFFFFFu;
    for (s = 0; s < HOLD; s++) {
        free(P->hold[s]);
        P->hold[s] = NULL;
    }
}

static void sendKept(Peer* P, Kept* k) {
    uint8_t* m;
    if (k->data == NULL || k->len == 0) {
        return; /* (let go: acknowledged, or no memory for it) */
    }
    m = (uint8_t*)malloc(k->len + 4);
    if (m == NULL) {
        return;
    }
    memcpy(m, &k->seq, 4);
    memcpy(m + 4, k->data, k->len);
    put(P, SS_MSG_REL, m, k->len + 4, 1);
    free(m);
}

static void keepRel(Peer* P, int type, const void* p, size_t n) {
    Kept* k;
    uint8_t* data;
    if (P->txNext - P->txBase >= LOG_CAP) {
        if (linkUp(P)) {
            ssLog("net: player %d reliable log full (%u unacked): resetting link", P->player,
                  (unsigned)(P->txNext - P->txBase));
            P->writeFailed = 1;
        }
        freeKept(&P->log[P->txBase % LOG_CAP]);
        P->txBase++;
        if ((int32_t)(P->resendNext - P->txBase) < 0) {
            P->resendNext = P->txBase;
        }
    }
    data = (uint8_t*)malloc(n + 1);
    if (data == NULL) {
        P->writeFailed = 1;
        return;
    }
    if (P->txNext == P->txBase) {
        /* (the first not acknowledged: go-back-N waits from now. From the last acknowledgement instead, a
           message after a quiet while was sent again at the next pump, before any answer could come. And
           from when its batch goes: a light link's digest rides up to LIGHT_RIDE_FRAMES, 3 s, past TAIL_MS,
           and was "resent" while still in the batch, nx_onl relay_diet2/diet4/light_idle's "resent 1") */
        P->lastResend = ssNetMs();
        P->tailAtFlush = S.room; /* (by address nothing waits in a batch: it went now) */
    }
    k = &P->log[P->txNext % LOG_CAP];
    k->seq = P->txNext++;
    k->sacked = 0;
    k->len = (uint32_t)(n + 1);
    k->data = data;
    k->data[0] = (uint8_t)type;
    if (n > 0) {
        memcpy(k->data + 1, p, n);
    }
    if (P->resendNext == k->seq) {
        /* (sent now: nothing older still to go; after a resume the older ones go first, a few each pump) */
        P->resendNext = P->txNext;
        if (peerUp(P)) {
            sendKept(P, k);
        }
    }
}

/* to one player (0: every one), kept for a player away (its connection's resume sends it) */
void ssNetSendRelTo(int player, int type, const void* p, size_t n) {
    int i;
    if (!S.on) {
        return;
    }
    for (i = 0; i < MAX_PEERS; i++) {
        Peer* P = &S.peer[i];
        if (P->used && (player == SS_ALL || P->player == player)) {
            keepRel(P, type, p, n);
        }
    }
}

void ssNetSendRel(int type, const void* p, size_t n) {
    ssNetSendRelTo(SS_ALL, type, p, n);
}

void ssNetSendTo(int player, int type, const void* p, size_t n) {
    int i;
    if (!S.on) {
        return;
    }
    for (i = 0; i < MAX_PEERS; i++) {
        Peer* P = &S.peer[i];
        if (peerUp(P) && (player == SS_ALL || P->player == player)) {
            put(P, type, p, n, 1);
        }
    }
}

void ssNetSend(int type, const void* p, size_t n) {
    ssNetSendTo(SS_ALL, type, p, n);
}

void ssNetSendToNow(int player, int type, const void* p, size_t n) {
    sUrgent = 1;
    ssNetSendTo(player, type, p, n);
    sUrgent = 0;
}

void ssNetPace(int player, int frames, int watch) {
    Peer* P = S.on ? peerOf(player) : NULL;
    if (P != NULL) {
        P->paceF = frames > 0 ? frames : 0;
        P->watchLink = watch;
    }
}

void ssNetLight(int player, int on) {
    Peer* P = S.on && S.room ? peerOf(player) : NULL;
    if (P != NULL && P->keyed && P->light != (on != 0)) {
        P->light = on != 0;
        P->keepSteps = 0;
        ssLog("net: the link to player %d is %s", player,
              on ? "light (still places and the keep-alive slower)" : "normal again");
    }
}

int ssNetLightLink(int player) {
    const Peer* P = S.on && S.room ? peerOf(player) : NULL;
    return P != NULL && P->light;
}

static void acked(Peer* P, uint32_t expect) {
    /* (an ack can't be for more than was sent) */
    if ((int32_t)(expect - P->txNext) > 0 || (int32_t)(expect - P->txBase) <= 0) {
        return;
    }
    while (P->txBase != expect) {
        freeKept(&P->log[P->txBase % LOG_CAP]);
        P->txBase++;
    }
    P->lastResend = ssNetMs();
}

/* the kept messages from one on (within what's kept: txBase..txNext), max of them; the next one not sent */
static uint32_t resendFrom(Peer* P, uint32_t from, int max) {
    uint32_t s;
    int n = 0;
    if ((int32_t)(from - P->txBase) < 0 || (int32_t)(from - P->txNext) > 0) {
        from = P->txBase;
    }
    /* (only while little is still on its way: a resend never fills the queue past what the link drains,
       which would drop the player at OUT_CAP, or pile up in the relay's connection) */
    for (s = from; s != P->txNext && n < max && peerUp(P) && peerBacklog(P) < RESEND_LOW; s++, n++) {
        Kept* k = &P->log[s % LOG_CAP];
        if (!k->sacked) { /* (one the other side holds already: not again) */
            sendKept(P, k);
            P->resent++;
        }
    }
    return s;
}

/* the ack's mask (SS_MSG_ACK's third word): bit i, the other side holds expect + 1 + i already (it came
   after a gap); resendFrom leaves those out. The gap itself is the ack's ACK_GAP, the same on both ways */
static void sackedFrom(Peer* P, uint32_t expect, uint32_t mask) {
    uint32_t i;
    for (i = 0; i < 32; i++) {
        const uint32_t seq = expect + 1 + i;
        Kept* k = &P->log[seq % LOG_CAP];
        if ((mask >> i & 1u) && (int32_t)(seq - P->txBase) >= 0 && (int32_t)(seq - P->txNext) < 0 &&
            k->seq == seq) {
            k->sacked = 1;
        }
    }
}

/* the held messages' mask for an ack: bit i, expect + 1 + i is here */
static uint32_t holdMask(const Peer* P) {
    uint32_t i, mask = 0;
    for (i = 0; i < 32; i++) {
        const uint32_t seq = P->rxExpect + 1 + i;
        if (P->hold[seq % HOLD] != NULL && P->holdSeq[seq % HOLD] == seq) {
            mask |= 1u << i;
        }
    }
    return mask;
}

/* ---- in ---- */

/* the other game can't play with this one: another disc version or build (why, English); 0 none */
static int isBanned(uint64_t nonce) {
    int i;
    for (i = 0; i < S.bannedN; i++) {
        if (S.banned[i] == nonce && nonce != 0) {
            return 1;
        }
    }
    return 0;
}

/* 0.6.0: the lowest version that plays with the newer of the two games: the other's word (its hello's spare,
   0 from a game before it) when this one is older, else this one's own (online_social_pc.c's table) */
static void refusedLowestSet(const Hello* h) {
    const char* mine = portSyncLowestVersion(protoOf());
    S.refusedMineOlder = h->proto > protoOf();
    S.refusedLowest[0] = '\0';
    if (S.refusedMineOlder) {
        portSyncUnpackVersion(h->spare, S.refusedLowest, sizeof(S.refusedLowest));
    } else if (mine != NULL) {
        snprintf(S.refusedLowest, sizeof(S.refusedLowest), "%s", mine);
    }
    ssLog("net: another protocol: the newer game plays with Paper Cut %s or newer (%s)",
          S.refusedLowest[0] != '\0' ? S.refusedLowest : "(not said)",
          S.refusedMineOlder ? "this game's to update" : "the other game's to update");
}

/* another protocol's refusal, as the newer game says it (English: the menus translate it) */
static const char kFriendNewer[] =
    "Your friend has a newer Paper Cut: update yours from Settings, then Updates (or the store), and join again.";
static const char kFriendOlder[] =
    "Your friend has an older Paper Cut: they need to update from Settings, then Updates (or the store), and join "
    "again.";

/* a mods list's ids (comma-separated) in a but not in b, by name (an id's "#<maps hash>" left out; "another
   version" when b has the same name with other map edits), into out */
static void modsMissing(const char* a, const char* b, char* out, size_t cap) {
    const char* at = a;
    size_t n = 0;
    out[0] = '\0';
    while (at != NULL && *at != '\0') {
        const size_t len = strcspn(at, ",");
        const size_t name = strcspn(at, ",#");
        int found = 0, same = 0;
        const char* bt = b;
        while (bt != NULL && *bt != '\0') {
            const size_t bl = strcspn(bt, ",");
            const size_t bn = strcspn(bt, ",#");
            if (bl == len && strncmp(bt, at, len) == 0) {
                found = 1;
            } else if (bn == name && strncmp(bt, at, name) == 0) {
                same = 1;
            }
            bt = bt[bl] == ',' ? bt + bl + 1 : NULL;
        }
        if (!found && n + name + 24 < cap) {
            n += (size_t)snprintf(out + n, cap - n, "%s%.*s%s", n > 0 ? ", " : "", (int)name, at,
                                  same ? " (another version)" : "");
        }
        at = at[len] == ',' ? at + len + 1 : NULL;
    }
}

/* user mods that differ: which this game needs, which it must turn off (words with "different mods": the
   join window's kind, online_fail_pc.c) */
static void modsRefusal(const char* theirs, const char* ours, char* why, size_t cap) {
    char need[128], off[128];
    modsMissing(theirs, ours, need, sizeof(need));
    modsMissing(ours, theirs, off, sizeof(off));
    if (need[0] != '\0' && off[0] != '\0') {
        snprintf(why, cap, "Your friend has different mods on: you need %s, and %s off (both need the same).", need,
                 off);
    } else if (need[0] != '\0') {
        snprintf(why, cap, "Your friend has different mods on: you need %s too (both need the same).", need);
    } else if (off[0] != '\0') {
        snprintf(why, cap, "Your friend has different mods on: turn %s off in Mods to join (both need the same).",
                 off);
    } else {
        /* (0.4's words, translated already) */
        snprintf(why, cap, "%s", "The other player has different mods on (both need the same).");
    }
}

static int refusal(const Hello* h, char* why, size_t cap) {
    char build[sizeof(h->build) + 1] = {0}, game[sizeof(h->game) + 1] = {0};
    snprintf(build, sizeof(build), "%.*s", (int)sizeof(h->build), h->build);
    snprintf(game, sizeof(game), "%.*s", (int)sizeof(h->game), h->game);
    why[0] = '\0';
    if (strlen(game) < 6 || strncmp(game, portVersionSelf()->id, 6) != 0) {
        /* (said plainly: which release each has, US, JP or EU by the disc's ID, G8ME01; its revision too
           when only that differs) */
        const char* mine = portVersionSelf()->id;
        const char* const kRegion[] = {"US", "JP", "EU", "?"};
        const size_t glen = strlen(game);
        const int theirsAt = glen < 4 ? 3 : game[3] == 'E' ? 0 : game[3] == 'J' ? 1 : game[3] == 'P' ? 2 : 3;
        const int mineAt = mine[3] == 'E' ? 0 : mine[3] == 'J' ? 1 : mine[3] == 'P' ? 2 : 3;
        if (theirsAt != mineAt || glen < 6) {
            snprintf(why, cap, "Different disc release (yours %s, your friend's %s): both need the same release.",
                     kRegion[mineAt], kRegion[theirsAt]);
        } else {
            snprintf(why, cap,
                     "Different disc release (yours %s revision %.2s, your friend's %.2s): both need the same "
                     "release.",
                     kRegion[mineAt], mine + 4, game + 4);
        }
    } else if (h->proto != protoOf()) {
        /* another protocol (port/include/port/statesync.h): the older game must update. Fixed words (the
           menus translate them); the builds go to the log, and under the note (portStateSyncRefusedBuilds).
           (0: a build from before the protocol, which wants the very same build: older) */
        snprintf(why, cap, "%s", h->proto > protoOf() ? kFriendNewer : kFriendOlder);
        snprintf(S.refusedBuild, sizeof(S.refusedBuild), "%s", build);
        refusedLowestSet(h);
        ssLog("net: another protocol: theirs %u (Paper Cut %s), this game's %u (Paper Cut %s)", (unsigned)h->proto,
              build, (unsigned)protoOf(), buildName());
    } else if (headlessBuild(build) != headlessBuild(buildName())) {
        /* (the headless test build plays only with its own kind: $TTYD_MIX_BACKENDS lets them mix) */
        snprintf(why, cap, "%s",
                 "One of you plays the test build (headless): it plays only with other test builds.");
        ssLog("net: their build: %s, this game's: %s", build, buildName());
    } else {
        char mods[sizeof(h->mods) + 1];
        if (strcmp(build, buildName()) != 0) {
            /* (the same protocol: they play together; noted for the logs) */
            ssLog("net: their build %s, this game's %s: the same protocol (%u), played together", build,
                  buildName(), (unsigned)protoOf());
        }
        snprintf(mods, sizeof(mods), "%.*s", (int)sizeof(h->mods), h->mods);
        if (strcmp(mods, modsName()) != 0) {
            char theirs[sizeof(mods)], ours[sizeof(mods)];
            int theirPm64, ourPm64, theirPixls, ourPixls, theirLuigi, ourLuigi;
            /* (protocol 13: the other's a guest, or this game one that took the host's switches already, joinAdopt) */
            const int otherGuest = !h->host;
            modsWithoutExtras3(mods, theirs, sizeof(theirs), &theirPm64, &theirPixls, &theirLuigi);
            modsWithoutExtras3(modsName(), ours, sizeof(ours), &ourPm64, &ourPixls, &ourLuigi);
            if (strcmp(theirs, ours) != 0) {
                /* user mods: loaded at the start, never turned on or off while the game runs, so never taken from
                   the host: each one named */
                modsRefusal(theirs, ours, why, cap);
            } else if (otherGuest) {
                /* the host: the guest takes this game's switches (joinAdopt), unless it can't: a game linked here
                   that it hasn't linked itself */
                if (ourPm64 && !theirPm64 && !(h->links & HELLO_LINK_PM64)) {
                    snprintf(why, cap, "%s",
                             "A player without Paper Mario 64 linked can't join: the Paper Mario 64 partners are on "
                             "here.");
                } else if (ourPixls && !theirPixls && !(h->links & HELLO_LINK_SPM)) {
                    snprintf(why, cap, "%s",
                             "A player without Super Paper Mario linked can't join: Pixls are on here.");
                } else if (ourLuigi && !theirLuigi && !(h->links & HELLO_LINK_LUIGI)) {
                    snprintf(why, cap, "%s",
                             "Luigi's partners are on in one game only: every player needs them on, or every player "
                             "off.");
                } else {
                    ssLog("net: the guest's switches differ (theirs \"%s\", this game's \"%s\"): it plays on this "
                          "game's",
                          mods, modsName());
                }
            } else if (theirPm64 && !ourPm64 && portPm64Linked() == PM64_NONE) {
                snprintf(why, cap, "%s",
                         "Link Paper Mario 64 to join this game: the host has the Paper Mario 64 partners on, and "
                         "they need your own Paper Mario 64 linked.");
            } else if (theirPixls && !ourPixls && !portSpmLinked()) {
                snprintf(why, cap, "%s",
                         "Link Super Paper Mario to join this game: the host has Pixls on, and they need your own "
                         "Super Paper Mario linked.");
            } else if (theirLuigi != ourLuigi && theirPixls == ourPixls && theirPm64 == ourPm64) {
                /* only Luigi's partners differ (port/superluigi.h) */
                snprintf(why, cap, "%s",
                         "Luigi's partners are on in one game only: every player needs them on, or every player "
                         "off.");
            } else if (theirPixls != ourPixls && theirPm64 == ourPm64) {
                snprintf(why, cap, "%s",
                         "Pixls are on in one game only: every player needs their own Super Paper Mario "
                         "disc linked and Pixls on, or every player off.");
            } else if (theirPm64 != ourPm64 && theirPixls == ourPixls) {
                /* only the Paper Mario 64 partners differ (port/include/port/pm64.h) */
                snprintf(why, cap, "%s",
                         "The Paper Mario 64 partners are on in one game only: every player needs their own "
                         "Paper Mario ROM linked and the partners on, or every player off.");
            } else {
                snprintf(why, cap, "%s",
                         "Paper Mario 64 partners or Pixls differ between players: every player needs the same "
                         "linked games on or off.");
            }
            ssLog("net: their mods: \"%s\", this game's: \"%s\"", mods, modsName());
        }
    }
    return why[0] != '\0';
}

static void gotHello(Peer* P, const Hello* h) {
    int fresh;
    /* by address the host answers each guest's hello (with the guest's player number); a room's two
       games each send theirs when the key's agreed */
    const int answer = S.host && !S.room;
    if (h->magic != SS_MAGIC || h->nonce == 0) {
        dropConn(P, "not a sync game");
        return;
    }
    if (h->host == (uint32_t)S.host) {
        dropConn(P, S.host ? "two hosts" : "two guests");
        return;
    }
    /* the same build on the same disc, or no session (the guest stops trying; the host waits
       for another) */
    joinAdopt(h); /* (a guest: the host's switches where they differ, before the look below) */
    if (refusal(h, S.refused, sizeof(S.refused))) {
        ssLog("net: refused: %s", S.refused);
        if (!S.host) {
            ssNetJoinAdoptBack("refused");
        }
        if (S.host) {
            ssNetRelayNote(strncmp(S.refused, "Different disc", 14) == 0 ? "refused_disc"
                           : strstr(S.refused, "Paper Mario 64") != NULL ? "refused_pm64"
                           : strstr(S.refused, "mods") != NULL           ? "refused_mods"
                                                                         : "refused_version");
        }
        S.refusedAt = ssNetMs();
        dropConn(P, "another version");
        return;
    }
    if (S.host && isBanned(h->nonce)) {
        /* (a removed player's game, back: told so, never let in again this session) */
        Hello no;
        fillHello(&no, P, 0, 2);
        put(P, SS_MSG_HELLO, &no, sizeof(no), 0);
        ssLog("net: a removed player's game came back: turned away");
        if (S.room) {
            /* (the answer out before the link's dropped, which empties its batch; no new key for that
               link until the relay says a game is there again: that game stops, told why) */
            flushOut();
            dropPlace(P, 0, "a removed player's game"); /* (the relay frees its place: after the answer) */
            P->refusedLink = 1;
            linkLost(P, "removed");
            return;
        }
        flushQueue(P);
        dropConn(P, "removed");
        return;
    }
    if (S.host) {
        S.refused[0] = '\0'; /* (a game let in: an earlier refusal's note is old news) */
    }
    if (!S.host) {
        if (h->full == 1 && !S.room) {
            /* every place taken: one may be a dropped player's, kept PLACE_GRACE_MS for its reconnect, or a
               player may leave. Asked again a while (said on screen), never refused for good at once */
            const unsigned long long now = ssNetMs();
            if (S.fullSince == 0) {
                S.fullSince = now;
                S.fullWait = FULL_RETRY_FIRST_MS;
            }
            if (now - S.fullSince < FULL_GIVE_UP_MS) {
                S.fullRetryAt = now + S.fullWait;
                ssLog("net: the host's game has every place taken: trying again in %llu s (for %llu s more)",
                      S.fullWait / 1000ull, (FULL_GIVE_UP_MS - (now - S.fullSince)) / 1000ull);
                S.fullWait = S.fullWait * 2 < FULL_RETRY_MAX_MS ? S.fullWait * 2 : FULL_RETRY_MAX_MS;
                portCoopNotice("The room is full: trying again...");
                S.noHello = 0; /* (a hello came: a game of this kind is there) */
                dropConn(P, "no place yet");
                return;
            }
        }
        if (h->full) {
            /* (2: this game was removed from the room, ssNetRemove) */
            snprintf(S.refused, sizeof(S.refused), "%s",
                     h->full == 2 ? "The host removed you from the room." : "The host's game has four players already.");
            ssLog("net: refused: %s", S.refused);
            dropConn(P, "no place");
            return;
        }
        if (h->player >= 2 && h->player <= SS_PLAYERS && (int)h->player != S.me) {
            S.me = (int)h->player;
            ssLog("net: this game is player %d", S.me);
        }
        S.fullSince = 0; /* (a place: let in) */
        portOnlineJoinStep(PORT_JOIN_VERSION); /* (the hellos: the same version, a place) */
    }
    P->helloIn = 1;
    /* a new session: their game is new to us, or ours to them, or they've lost what we'd resend */
    fresh = h->nonce != P->peerNonce || h->peerNonce != S.nonce || h->reset;
    P->peerNonce = h->nonce;
    if (!fresh && ((int32_t)(h->expect - P->txBase) < 0 || (int32_t)(h->expect - P->txNext) > 0)) {
        /* what they lack is gone from our log, or they want what was never sent (not this session's
           numbering): both start the numbering again */
        fresh = 1;
        if (!answer) {
            sendHello(P, 1);
        }
    }
    if (fresh) {
        resetReliable(P);
    }
    if (answer) {
        sendHello(P, fresh); /* (their numbering starts again with ours) */
    }
    if (fresh) {
        ssLog("net: session with player %d (%s, new)", P->player, S.host ? "they joined" : "joined");
        ssOnSession(P->player, 1);
    } else {
        ssLog("net: session resumed with player %d (they want #%u, we sent up to #%u)", P->player, h->expect,
              P->txNext);
        /* (what they lack, a few each pump from now on: keepUp; never the whole backlog at once) */
        P->resendNext = resendFrom(P, h->expect, RESUME_PER_PUMP);
        ssOnSession(P->player, 0);
    }
}

/* one reliable message in its turn: the game side's, or the direct connection's own (SS_R_DIRECT) */
static void takeRel(Peer* P, const uint8_t* p, size_t n) {
    if (p[4] == SS_R_DIRECT) {
        if (S.room) {
            portIceSignalIn(linkOf(P), p + 5, n - 5);
        }
        return;
    }
    ssOnRel(P->player, p[4], p + 5, n - 5);
}

static void gotRel(Peer* P, const uint8_t* p, size_t n) {
    uint32_t seq;
    if (n < 5) {
        return;
    }
    memcpy(&seq, p, 4);
    if (seq != P->rxExpect) {
        const int32_t ahead = (int32_t)(seq - P->rxExpect);
        if (ahead < 0) {
            P->dupes++;
        } else {
            /* one before it was lost (or comes later: UDP reorders): it comes again (the sender's resend, as
               the ack says: the gap, and this one held meanwhile, if there's room) */
            const uint32_t at = seq % HOLD;
            P->gaps++;
            P->gapSeen = 1;
            if (ahead < HOLD && (P->hold[at] == NULL || P->holdSeq[at] != seq)) {
                uint8_t* copy = (uint8_t*)malloc(n);
                if (copy != NULL) {
                    free(P->hold[at]); /* (an old one taken meanwhile by its own copy) */
                    memcpy(copy, p, n);
                    P->hold[at] = copy;
                    P->holdSeq[at] = seq;
                    P->holdLen[at] = (uint32_t)n;
                }
            }
        }
        P->ackAt = 0; /* say where we are soon */
        return;
    }
    if (P->hold[seq % HOLD] != NULL && P->holdSeq[seq % HOLD] == seq) {
        free(P->hold[seq % HOLD]); /* (held already: this copy's taken) */
        P->hold[seq % HOLD] = NULL;
    }
    P->rxExpect++;
    takeRel(P, p, n);
    /* the ones held after it, in order */
    for (;;) {
        const uint32_t at = P->rxExpect % HOLD;
        uint8_t* h = P->hold[at];
        if (h == NULL || P->holdSeq[at] != P->rxExpect) {
            break;
        }
        P->hold[at] = NULL;
        P->rxExpect++;
        takeRel(P, h, P->holdLen[at]);
        free(h);
        P->ackAt = 0;
    }
}

static void gotHelloBytes(Peer* P, const uint8_t* p, size_t n) {
    Hello h;
    if (readHello(&h, p, n)) {
        gotHello(P, &h);
    }
}

static void dispatch(Peer* P, int type, const uint8_t* p, size_t n) {
    P->got++;
    FZ_SEEN(type, p, n);
    switch (type) {
        case SS_MSG_HELLO:
            gotHelloBytes(P, p, n);
            break;
        case SS_MSG_ACK:
            /* protocol 4: u32 the next reliable message wanted, u32 flags (ACK_GAP: one came after a gap), u32
               the mask of those held after it (holdMask); 4 or 8 bytes read too, the rest 0 (before it, the
               first alone). The same on a stream and on the direct way */
            if (n >= 4 && P->helloIn) {
                uint32_t e[3] = {0, 0, 0};
                const unsigned long long now = ssNetMs();
                memcpy(e, p, n >= 12 ? 12 : n >= 8 ? 8 : 4);
                acked(P, e[0]);
                if (e[2] != 0) {
                    sackedFrom(P, e[0], e[2]); /* (those it holds: not sent again) */
                }
                if ((e[1] & ACK_GAP) && P->txBase != P->txNext && P->resendNext == P->txNext &&
                    now - P->gapResendAt > (unsigned long long)(P->rtt > GAP_RESEND_MS ? P->rtt : GAP_RESEND_MS)) {
                    /* (a gap there: everything from what it wants that it doesn't hold, again, at once) */
                    P->gapResendAt = P->lastResend = now;
                    resendFrom(P, P->txBase, 256);
                }
            }
            break;
        case SS_MSG_PING:
            /* u32 the sender's clock, u32 0 asked / 1 the answer: the round trip (one from before carries
               nothing) */
            if (n >= 8) {
                uint32_t t[2];
                memcpy(t, p, 8);
                if (t[1] == 0) {
                    t[1] = 1;
                    put(P, SS_MSG_PING, t, 8, 1);
                } else {
                    const uint32_t dt = (uint32_t)ssNetMs() - t[0];
                    if (dt <= 60000u) {
                        P->rtt = (int)dt;
                        P->pongAt = ssNetMs();
                        portOnlineQualityRtt(P->player, P->rtt);
                    }
                }
            }
            break;
        case SS_MSG_REL:
            if (P->helloIn) {
                gotRel(P, p, n);
            }
            break;
        default:
            if (P->helloIn) {
                ssOnMessage(P->player, type, p, n);
            }
            break;
    }
}

/* the messages whole in a buffer handed on; the bytes used (-1: the connection dropped) */
static long takeMessages(Peer* P, const uint8_t* buf, size_t len) {
    size_t at = 0;
    while (len - at >= 5) {
        uint32_t n;
        memcpy(&n, buf + at, 4);
        if (n == 0 || n > RX_CAP - 8) {
            dropConn(P, "bad message");
            return -1;
        }
        if (len - at - 4 < n) {
            break;
        }
        dispatch(P, buf[at + 4], buf + at + 5, n - 1);
        if (P->conn == BAD_SOCKET) {
            return -1;
        }
        at += 4 + n;
    }
    return (long)at;
}

static void readSome(Peer* P) {
    for (;;) {
        int n;
        long at;
        if (P->conn == BAD_SOCKET) {
            return;
        }
        if (P->rxLen >= RX_CAP) {
            dropConn(P, "message too big");
            return;
        }
        n = (int)recv(P->conn, (char*)P->rx + P->rxLen, (int)(RX_CAP - P->rxLen), 0);
        if (n == 0) {
            dropConn(P, "closed by the other side");
            return;
        }
        if (n < 0) {
            if (!WOULD_BLOCK()) {
                /* (the socket's error said: a reset, an abort, a time-out read apart in a test's log) */
                char why[40];
#ifdef _WIN32
                snprintf(why, sizeof(why), "read failed, error %d", (int)WSAGetLastError());
#else
                snprintf(why, sizeof(why), "read failed, error %d", errno);
#endif
                dropConn(P, why);
            }
            return;
        }
        P->rxLen += (size_t)n;
        P->lastRx = ssNetMs();
        at = takeMessages(P, P->rx, P->rxLen);
        if (at < 0) {
            return;
        }
        if (at > 0) {
            memmove(P->rx, P->rx + at, P->rxLen - (size_t)at);
            P->rxLen -= (size_t)at;
        }
    }
}

/* ---- the host's new connections: who they are (their hello), then their place ---- */

static void lobbyClose(Lobby* L) {
    if (L->s != BAD_SOCKET) {
        closeSocket(L->s);
    }
    L->s = BAD_SOCKET;
    L->len = 0;
}

static void lobbyAccept(Socket s) {
    int i;
    for (i = 0; i < LOBBY; i++) {
        Lobby* L = &S.lobby[i];
        if (L->s == BAD_SOCKET) {
            L->s = s;
            L->len = 0;
            L->at = ssNetMs();
            socketOptions(s);
            return;
        }
    }
    closeSocket(s); /* (too many at once: it connects again) */
}

/* the place for a guest's session id: its own again (a reconnect), a free one, or the place of
   the player away the longest; NULL when four are playing */
static Peer* placeFor(uint64_t nonce) {
    Peer* best = NULL;
    int i, places = MAX_PEERS;
    {
        /* $TTYD_SYNC_PLACES=<1-3> (tests): the host's places for guests (a full room with fewer games) */
        const char* v = getenv("TTYD_SYNC_PLACES");
        if (v != NULL && atoi(v) >= 1 && atoi(v) < MAX_PEERS) {
            places = atoi(v);
        }
    }
    for (i = 0; i < places; i++) {
        if (S.peer[i].used && S.peer[i].peerNonce == nonce) {
            return &S.peer[i];
        }
    }
    for (i = 0; i < places; i++) {
        if (!S.peer[i].used) {
            return &S.peer[i];
        }
    }
    for (i = 0; i < places; i++) {
        Peer* P = &S.peer[i];
        /* (only a place away a while: one dropped a moment ago is kept for its reconnect, and one whose
           player said they stepped away for as long as they said) */
        if (P->conn == BAD_SOCKET && ssNetMs() - P->lostAt > placeGraceMs() && P->awayUntil <= ssNetMs() &&
            (best == NULL || P->lostAt < best->lostAt)) {
            best = P;
        }
    }
    return best;
}

static void lobbyHelloIn(Lobby* L, const Hello* h) {
    char why[256];
    Peer* P;
    if (h->magic != SS_MAGIC || h->nonce == 0 || h->host) {
        ssLog("net: a connection that isn't a guest's sync game: closed");
        lobbyClose(L);
        return;
    }
    if (refusal(h, why, sizeof(why))) {
        snprintf(S.refused, sizeof(S.refused), "%s", why);
        S.refusedAt = ssNetMs();
        ssLog("net: refused: %s", why);
        lobbyHello(L->s, 0); /* (they see why from it) */
        lobbyClose(L);
        return;
    }
    if (isBanned(h->nonce)) {
        ssLog("net: a removed player's game came back: turned away");
        lobbyHello(L->s, 2);
        lobbyClose(L);
        return;
    }
    P = placeFor(h->nonce);
    if (P == NULL) {
        ssLog("net: another player wants in: four are playing already (turned away)");
        lobbyHello(L->s, 1);
        lobbyClose(L);
        return;
    }
    if (!P->used || P->peerNonce != h->nonce) {
        if (P->used) {
            ssLog("net: player %d's place goes to a new player (theirs was away the longest)", P->player);
        }
        resetReliable(P);
        P->used = 1;
        P->peerNonce = 0;
    }
    if (P->conn != BAD_SOCKET) {
        dropConn(P, "replaced by a new connection");
    }
    P->conn = L->s;
    L->s = BAD_SOCKET;
    P->rxLen = 0;
    P->helloIn = 0;
    P->lastRx = P->lastPing = P->connectedAt = ssNetMs();
    portNetFaultsReset();
    ssLog("net: player %d connected", P->player);
    gotHello(P, h);
}

static void lobbyPump(unsigned long long now) {
    int i;
    for (i = 0; i < LOBBY; i++) {
        Lobby* L = &S.lobby[i];
        int n;
        uint32_t len;
        if (L->s == BAD_SOCKET) {
            continue;
        }
        if (now > L->at && now - L->at > 5000) { /* (accepted after this pump's now: younger) */
            ssLog("net: a connection sent no hello: closed");
            lobbyClose(L);
            continue;
        }
        n = (int)recv(L->s, (char*)L->buf + L->len, (int)(sizeof(L->buf) - L->len), 0);
        if (n == 0 || (n < 0 && !WOULD_BLOCK())) {
            lobbyClose(L);
            continue;
        }
        if (n > 0) {
            L->len += (size_t)n;
        }
        if (L->len < 5) {
            continue;
        }
        memcpy(&len, L->buf, 4);
        if (L->buf[4] != SS_MSG_HELLO || len < HELLO_MIN + 1 || len > sizeof(L->buf) - 4) {
            ssLog("net: a connection that isn't a sync game: closed");
            lobbyClose(L);
            continue;
        }
        if (L->len >= 4 + len) {
            Hello h;
            const size_t rest = L->len - 4 - len;
            uint8_t more[sizeof(L->buf)];
            int k;
            readHello(&h, L->buf + 5, len - 1);
            memcpy(more, L->buf + 4 + len, rest);
            {
                const Socket s = L->s;
                lobbyHelloIn(L, &h);
                /* what came after the hello: the place's connection's */
                for (k = 0; k < MAX_PEERS && rest > 0; k++) {
                    Peer* P = &S.peer[k];
                    if (P->conn == s && P->conn != BAD_SOCKET) {
                        memcpy(P->rx, more, rest);
                        P->rxLen = rest;
                    }
                }
            }
        }
    }
}

/* ---- a room on the relay ---- */

/* the relay a code names: a hash of its room half (FNV-1a) over the build's relays, -1 none. (0.5.0's
   codes named it by their first character, which left three random characters to guess: 29,791 rooms.
   Now all four are random, 923,521 rooms, and every game of a build has the same relays in the same
   order, so both ends pick the same one.) */
static int relayOfCode(const char* code) {
    uint32_t h = 2166136261u;
    int count = 0, i;
    while (portOnlineRelayAt(count) != NULL) {
        count++;
    }
    if (count == 0) {
        return -1;
    }
    for (i = 0; i < PORT_ONLINE_ROOM_HALF && code[i] != '\0'; i++) {
        h = (h ^ (uint8_t)code[i]) * 16777619u;
    }
    return (int)(h % (uint32_t)count);
}

/* the room list: the next room hosted is listed under this name ("" not listed) */
static char sListName[32];

void portStateSyncListAs(const char* name) {
    snprintf(sListName, sizeof(sListName), "%s", name != NULL ? name : "");
}

const char* ssNetListName(void) {
    return sListName;
}

/* the rooms listed by protocol, not build: every game that can join one finds it ("sync-p1"; the headless
   test build's "sync-p1-h", kept apart as its hello is). Never a release's number: 0.4.x lists under its
   release ("0.4.1"), and 0.5.0's first builds under "sync-" and their whole build, so neither mixes in.
   (The relay takes letters, digits and . + -, up to 24.) */
const char* portStateSyncListVersion(void) {
    static char v[32];
    snprintf(v, sizeof(v), "sync-p%u%s", (unsigned)protoOf(), headlessBuild(buildName()) ? "-h" : "");
    return v;
}

/* A list of its own (the raid's open lobbies, "-raid<WEEK>"): rooms hosted while a tag is set are listed under
   the version and the tag, so the relay's /rooms (which keeps rooms apart by their exact version) lists them
   only to games that ask for that tag, and never in the plain room list. A guest sets it too: should the
   room pass to it (succession), it lists the room the same way. "" none. Letters, digits and - only. */
static char sListTag[12];

void portStateSyncListTag(const char* tag) {
    snprintf(sListTag, sizeof(sListTag), "%s", tag != NULL ? tag : "");
}

const char* portStateSyncListVersionTagged(void) {
    static char v[48];
    snprintf(v, sizeof(v), "%s%s", portStateSyncListVersion(), sListTag);
    return v;
}

/* text into a query: letters and digits as they are, the rest %XX */
static void percentEncode(const char* in, char* out, size_t cap) {
    static const char hex[] = "0123456789ABCDEF";
    size_t n = 0;
    const unsigned char* c;
    for (c = (const unsigned char*)in; *c != '\0' && n + 4 < cap; c++) {
        if ((*c >= '0' && *c <= '9') || (*c >= 'A' && *c <= 'Z') || (*c >= 'a' && *c <= 'z') || *c == '.' ||
            *c == '-') {
            out[n++] = (char)*c;
        } else {
            out[n++] = '%';
            out[n++] = hex[*c >> 4];
            out[n++] = hex[*c & 15];
        }
    }
    out[n] = '\0';
}

static void openRoom(void) {
    char url[700];
    const char* relay = S.testRelay ? "test://" : portOnlineRelayAt(relayOfCode(S.code));
    size_t len;
    S.wsTry = ssNetMs();
    S.wsTried = 1;
    if (S.triesSince++ == 0) {
        S.beganAt = S.wsTry; /* (the window from the first try: not the session's start, nor a drop's) */
    }
    if (relay == NULL || relay[0] == '\0') {
        snprintf(S.failed, sizeof(S.failed), "%s",
                 portOnlineRelay()[0] == '\0' ? "There's no relay in this build: connect by address."
                                              : "That room code isn't from this version of Paper Cut: check it.");
        ssLog("net: %s", S.failed);
        return;
    }
    /* the room's half only: the secret one stays between the games (but for a listed room) */
    /* (a host asks for every message to it framed by the relay, the guest's too: "framed" says it does) */
    /* (and, 0.5.1, one message for all its players, split by the relay: "caps split" says it does) */
    snprintf(url, sizeof(url), "%s/room/%.*s?role=%s%s%s%s", relay, PORT_ONLINE_ROOM_HALF, S.code,
             S.host ? "host" : S.asPeer ? "peer" : "guest", S.ticket[0] != '\0' ? "&ticket=" : "", S.ticket,
             S.host ? "&framed=1&caps=1" : "");
    len = strlen(url);
    /* (the protocol, so a relay could turn another one away before any key: today's relay passes it by) */
    snprintf(url + len, sizeof(url) - len, "&p=%u", (unsigned)protoOf());
    /* (what the relay can do is learnt again on every connection, from its welcome) */
    S.framed = 0;
    S.oldRelay = 0;
    S.split = 0;
    S.welcomed = 0;
    if (S.host && sListName[0] != '\0') {
        /* listed: open to anyone, so the relay has the whole code, with the host's name and what it
           plays (the room list shows a room only to the same disc and build); up to four play */
        char name[100], v[80];
        percentEncode(sListName, name, sizeof(name));
        percentEncode(portStateSyncListVersionTagged(), v, sizeof(v));
        len = strlen(url);
        snprintf(url + len, sizeof(url) - len, "&list=%s&name=%s&game=%.6s&v=%s&max=%d",
                 S.code + PORT_ONLINE_ROOM_HALF, name, portVersionSelf()->id, v, SS_PLAYERS);
        S.listedAt = ssNetMs();
    }
    pipe_()->open(url);
}

/* the relay's link for a place it names: the guest's (or, joining, the host's), a peer's */
static Peer* placeLink(int peerPlace) {
    if (peerPlace < 0) {
        return RP;
    }
    if (!S.host || peerPlace >= RELAY_PEERS) {
        return NULL;
    }
    return &S.peer[1 + peerPlace];
}

/* both in the room (again): the key, then the hellos */
static void linkHere(Peer* P) {
    if (P->helloIn) {
        ssLog("net: connection lost (player %d came back to the room)", P->player);
        P->reconnects++;
    }
    if (!P->used) {
        P->used = 1; /* (a peer's place: player 3 or 4, kept while it's away) */
    }
    ssLog("net: player %d is in the room: the key", S.host ? P->player : 1);
    P->refusedLink = 0; /* (a game there again: its hello says whether it's a removed one) */
    P->hereAt = S.host ? ssNetMs() : 0; /* (squatCheck: its key agreed in time, or it's no game of ours) */
    P->inPlace = 1;
    P->strayAt = 0;
    keyReset(P);
    P->helloIn = 0;
    P->lastRx = ssNetMs();
    portNetFaultsReset();
    startPake(P);
    FZ_LINK_HERE(); /* (tests: $TTYD_NET_FUZZ_INJECT_AT=here, before this connection's key agrees) */
}

static void linkGone(Peer* P) {
    if (P->helloIn) {
        ssLog("net: connection lost (player %d left the room)", S.host ? P->player : 1);
        P->reconnects++;
    }
    keyReset(P);
    P->helloIn = 0;
    P->hereAt = 0;
    P->inPlace = 0;
    P->strayAt = 0;
}

#define STRAY_MS 2000

/* A room: a message from a place the relay said was left (a host's player's, a guest's host's). The relay hands on only what a connection in
   that place sent, so a game is there: a word that said otherwise was garbled or out of its place (a "gone"
   that wasn't). Believed alone, that player's key was let go here for good while their game, still linked as
   far as it could tell, never came into the room again, and the two never played together again. Messages
   still coming a while after the word (not the last few of a connection that really went, the relay's words
   and its messages coming apart) are taken as the relay's "in": the key again, theirs starting over when our
   first round comes. A removed player's place waits for the relay's own word */
static void placeStray(Peer* P) {
    const unsigned long long now = ssNetMs();
    if (P->inPlace || P->refusedLink || !P->used) {
        return;
    }
    if (P->strayAt == 0 || now - P->strayLast > 2 * ROOM_KEEPALIVE_MS) {
        /* (none for longer than a linked game's keepalive: the last of a connection that went, not a game) */
        P->strayAt = P->strayLast = now;
        return;
    }
    P->strayLast = now;
    if (now - P->strayAt >= STRAY_MS) {
        ssLog("net: player %d's messages still come from the place the relay said was left: they're in the room",
              P->player);
        linkHere(P);
    }
}

/* A room's host: the relay told to take the game in that place out of it ("drop guest" / "drop peer
   <N>"; a relay from before 0.5.1 ignores the words) and answers "gone" / "peergone <N>" as for a leave.
   Plain (a removed player): closed 4001 "Removed", its ticket refused after. block (a squatter): closed
   4002, its address refused a few minutes, its ticket not (a real game that stalled comes back after). */
static void dropPlace(Peer* P, int block, const char* why) {
    char cmd[32];
    if (!S.room || !S.host || !S.wsOpen) {
        return;
    }
    if (P == RP) {
        snprintf(cmd, sizeof(cmd), "drop guest%s", block ? " block" : "");
    } else if (P > RP && P <= &S.peer[RELAY_PEERS]) {
        snprintf(cmd, sizeof(cmd), "drop peer %d%s", (int)(P - &S.peer[1]), block ? " block" : "");
    } else {
        return;
    }
    ssLog("net: the relay asked to take player %d's place's game out (%s)%s", P->player, why,
          block ? ", its address kept out a while" : "");
    flushOut(); /* (what this side told it first: a refusal's hello goes before the close) */
    pipe_()->sendText(cmd);
    P->hereAt = 0;
}

/* a room's host: a game in a place that hasn't agreed the key in SQUAT_MS (one that never answers its
   round, or answers garbage that passes for nothing) holds the place from the players with the code:
   taken out and kept out a while. A game with the wrong code fails the key at once (wrongCode) instead. */
#define SQUAT_MS 20000ull

static void squatCheck(Peer* P, unsigned long long now) {
    if (P->keyed) {
        P->hereAt = 0;
        return;
    }
    if (P->hereAt != 0 && now - P->hereAt > SQUAT_MS) {
        ssLog("net: the game in player %d's place hasn't agreed the key in %llu s", P->player, SQUAT_MS / 1000ull);
        dropPlace(P, 1, "no key");
    }
}

/* the place a relay's word names ("peer N", "peergone N": one digit, a peer's place), NULL none (a number
   that isn't one: never the guest's link, placeLink's -1) */
static Peer* wordPlace(const char* n) {
    return n[0] >= '0' && n[0] < '0' + RELAY_PEERS && n[1] == '\0' ? placeLink(n[0] - '0') : NULL;
}

/* a relay's ticket as the relays make them: lowercase hex, 16 (the stand-in's) to 32 (port/relay's) digits.
   Anything else is a garbled word: kept, the next connection would ask for a place no relay gave */
static int ticketShape(const char* t) {
    size_t n = 0;
    for (; t[n] != '\0'; n++) {
        if (!((t[n] >= '0' && t[n] <= '9') || (t[n] >= 'a' && t[n] <= 'f'))) {
            return 0;
        }
    }
    return n >= 16 && n <= 32;
}

/* a relay word that can't be one here (garbled, replayed, out of its place): left out, the first few said */
static void badWord(const char* t, const char* why) {
    if (S.badWords++ < 4) {
        ssLog("net: a relay word left out (%s): \"%.24s\"", why, t);
    }
}

/* the relay's own words */
static void roomText(const char* t) {
    Peer* P;
    const int link = strcmp(t, "peer") == 0 || strcmp(t, "gone") == 0 || strncmp(t, "peer ", 5) == 0 ||
                     strncmp(t, "peergone ", 9) == 0;
    if (strncmp(t, "you ", 4) == 0) {
        ssLog("net: in the room (the relay sees an %s address)", strchr(t + 4, ':') != NULL ? "IPv6" : "IPv4");
    } else if (strncmp(t, "ticket ", 7) == 0) {
        /* this side's place, after a drop: one ticket a connection, in the relay's welcome */
        if (S.welcomed || !ticketShape(t + 7)) {
            badWord(t, S.welcomed ? "a ticket after the welcome" : "not a ticket");
            return;
        }
        snprintf(S.ticket, sizeof(S.ticket), "%s", t + 7);
    } else if (strcmp(t, "framed") == 0) {
        /* (the relay wraps the guest's messages to this host too: FROM_GUEST) */
        if (!S.host || S.welcomed) {
            badWord(t, "framed out of its place");
            return;
        }
        S.framed = 1;
        S.framedEver = 1;
        S.framedMisses = 0;
    } else if (strncmp(t, "where ", 6) == 0) {
        /* (0.5.1's relay: Cloudflare's edge this host came in by and where it asked the room made; a room
           made before keeps its place) */
        ssLog("net: the relay: this host came in at %.3s; the room asked for near \"%.4s\"", t + 6,
              strlen(t) > 10 ? t + 10 : "?");
    } else if (strcmp(t, "caps split") == 0) {
        /* (one message for all its players' batches: SPLIT, flushSplit; a relay that doesn't split would
           pass such a message on whole, so only the welcome's word counts) */
        if (!S.host || S.welcomed) {
            badWord(t, "caps out of its place");
            return;
        }
        if (!S.split) {
            ssLog("net: the relay takes one message for every player (it splits it)");
        }
        S.split = 1;
    } else if (strcmp(t, "busy") == 0) {
        if (!S.busy) {
            ssLog("net: the relay says its day is mostly used (new rooms may be turned away later today)");
        }
        S.busy = 1;
    } else if (!link) {
        if (strncmp(t, "watch ", 6) != 0) { /* (the room's watchers, for a host: not this game's business) */
            badWord(t, "no such word");
        }
    } else if (strcmp(t, "peer") == 0) {
        S.welcomed = 1;
        S.sinceRestart = 0;
        linkHere(RP);
    } else if (strcmp(t, "gone") == 0) {
        S.welcomed = 1;
        S.sinceRestart = 0;
        linkGone(RP);
    } else if (strncmp(t, "peer ", 5) == 0 && (P = wordPlace(t + 5)) != NULL) {
        S.welcomed = 1;
        S.sinceRestart = 0;
        if (!S.framed && S.framedEver && S.framedMisses < 2) {
            /* this session's relay framed before, so it does: its word was lost on the way (never one
               connection's missing word makes it an old relay). Into the room again, where the welcome says
               it anew; twice in a row without it, it's taken at its word (a relay put back to an older one) */
            S.framedMisses++;
            ssLog("net: the relay framed before but didn't say so on this connection: into the room again");
            pipeDrop();
            return;
        }
        if (!S.framed) {
            /* (a relay with players 3 and 4 but from before the framing: "framed" comes before any "peer N"
               on one that frames. Without it a guest's frame could pass for a peer's, so no peer is keyed:
               the peer's told why, the host too, and the two-player game goes on) */
            if (!S.oldRelay) {
                S.oldRelay = 1;
                ssLog("net: the relay has players 3 and 4 but doesn't frame the guest's messages (an older "
                      "relay): two players only until it's updated");
            }
            snprintf(S.relayNote, sizeof(S.relayNote), "%s", OLD_RELAY_NOTE);
            outFrame(P, R_OLD_RELAY, NULL, 0);
            flushOut();
            return;
        }
        linkHere(P);
    } else if (strncmp(t, "peergone ", 9) == 0 && (P = wordPlace(t + 9)) != NULL) {
        S.welcomed = 1;
        S.sinceRestart = 0;
        linkGone(P);
    } else {
        badWord(t, "no such place");
    }
}

/* the code's second half differs (the keys don't match): the joining game stops, the host
   waits for another try */
static void wrongCode(Peer* P) {
    if (S.keyedOnce && ++S.keyMisses <= 5 * 6) {
        /* (the same code agreed before: this round was garbled or crossed with an older one's, not another
           code: the key again, as after a drop, never "that code isn't right" for good. Every sixth in a row
           a joining game comes into the room afresh, its connection new: only thirty in a row, five rooms'
           worth, are taken as the code no longer being this room's) */
        ssLog("net: the room's key didn't agree this time (it did before with this code): again (%d)", S.keyMisses);
        if (!S.host && S.keyMisses % 6 == 0) {
            ssLog("net: the key didn't agree %d times in a row: into the room again", S.keyMisses);
            pipeDrop();
            return;
        }
        dropConn(P, "the key didn't agree");
        return;
    }
    ssLog("net: the room's key didn't match: another code's second half");
    /* (the host never takes the game out for this: a key round crossing a reconnect fails so too, and a
       joining game with the wrong code stops by itself; one that stays without the key is squatCheck's) */
    keyReset(P);
    P->helloIn = 0;
    if (!S.host) {
        snprintf(S.failed, sizeof(S.failed), "That code isn't right: check its second half.");
        pipe_()->close();
        S.wsOpen = 0;
    }
}

static void roomFrame(Peer* P, int kind, const uint8_t* p, size_t n) {
    P->lastRx = ssNetMs();
    if (kind == R_OLD_RELAY) {
        /* (the host's note is the kind alone: one with bytes is another frame garbled on the way) */
        if (n != 0) {
            badWord("old relay", "a garbled frame");
            return;
        }
        if (!S.host && S.asPeer && !P->keyed && S.failed[0] == '\0') {
            /* (player 3 or 4: the host's relay can't take them yet; said, not waited on for ever. Unsealed
               and so open to garbling on the way: believed when it comes again on the next connection,
               before any key) */
            if (++S.oldRelayHeard < 2) {
                ssLog("net: the host says its relay can't take players 3 and 4: into the room again to be sure");
                pipeDrop();
                return;
            }
            snprintf(S.failed, sizeof(S.failed), "%s", OLD_RELAY_PEER_NOTE);
            ssLog("net: %s", S.failed);
            pipe_()->close();
            S.wsOpen = 0;
        }
        return;
    }
    if (S.host && !P->used && kind != R_PAKE1) {
        return;
    }
    if (kind == R_PAKE1) {
        uint8_t m[512];
        size_t k = 0;
        if (S.host && !P->refusedLink && !P->used) {
            linkHere(P);
        }
        if (P->keyed) {
            /* they started again (a drop this side didn't see: this game stood still while the other's link
               timed out and it came into the room again). Said as any lost connection: after a stall the
               relay's binary queue is read before its words, so this round comes before the "gone"/"peer"
               that would have said it, and those then find the session already let go, silently */
            if (P->helloIn) {
                ssLog("net: connection %s (player %d started the key again)", S.host ? "to a player lost" : "lost",
                      S.host ? P->player : 1);
                P->reconnects++;
            }
            keyReset(P);
            P->helloIn = 0;
        }
        startPake(P);
        if (!pakeOne(P, p, n, m, sizeof(m), &k)) {
            wrongCode(P);
            return;
        }
        outFrame(P, R_PAKE2, m, k);
        flushOut();
    } else if (kind == R_PAKE2) {
        if (!pakeTwo(P, p, n)) {
            wrongCode(P);
            return;
        }
        P->keyed = 1;
        P->helloIn = 0;
        P->light = 0; /* (whoever this is: a normal link until its PLAYER word says otherwise) */
        P->keepSteps = 0;
        S.keyedOnce = 1;
        S.keyMisses = 0;
        S.oldRelayHeard = 0;
        P->connectedAt = P->lastPing = ssNetMs();
        portNetFaultsReset();
        ssLog("net: the room's key agreed with player %d%s", S.host ? P->player : 1,
              S.testRelay ? " (the test relay: not sealed)" : "");
        portOnlineJoinStep(PORT_JOIN_KEY);
        sendHello(P, 0);
        flushOut();
    } else if (kind == R_SEALED && P->keyed) {
        const uint8_t* q = p;
        size_t m = n;
        uint32_t len;
        if (!S.testRelay) {
            if (S.openedCap < n) {
                uint8_t* grown = (uint8_t*)realloc(S.opened, n);
                if (grown == NULL) {
                    return; /* (no memory: the message dropped) */
                }
                S.opened = grown;
                S.openedCap = n;
            }
            if (!portOpenAt(linkOf(P), PORT_SEAL_STREAM, p, n, S.opened, &m)) {
                if (!P->helloIn) {
                    wrongCode(P);
                } else {
                    dropConn(P, "a sealed message didn't open");
                }
                return;
            }
            q = S.opened;
        }
        if (m >= 5) {
            memcpy(&len, q, 4);
            if (len == m - 4) {
                dispatch(P, q[4], q + 5, len - 1);
            }
        }
    }
}

/* a peer's message, wrapped by the relay (FROM_PEER): its own frames */
static void peerFrames(Peer* P, const uint8_t* p, size_t n) {
    size_t at = 0;
    placeStray(P);
    while (n - at >= 5) {
        uint32_t len;
        memcpy(&len, p + at, 4);
        if (len == 0 || n - at - 4 < len) {
            return;
        }
        if (p[at + 4] >= 0xF0) {
            /* (a frame of the relay's own kinds can only be this player's, passing for another's) */
            if (!P->forgedSeen) {
                P->forgedSeen = 1;
                ssLog("net: player %d's message carried a frame of the relay's kind %d: left out", P->player,
                      p[at + 4]);
            }
            at += 4 + len;
            continue;
        }
        roomFrame(P, p[at + 4], p + at + 5, len - 1);
        if (!S.wsOpen) {
            return;
        }
        at += 4 + len;
    }
}

/* the relay turned this game away: another place to ask for, or why it can't (English) */
static int roomRefused(const char* why) {
    /* (the relay's words, or online_ws_pc.c's for them) */
    const int guestTaken = strstr(why, "room is full") != NULL || strstr(why, "second player") != NULL;
    const int noPeers = strncmp(why, "role:", 5) == 0 || strstr(why, "can't do that yet") != NULL;
    /* (a place someone has: the guest's, every peer's, the host's; the stand-in's words and port/relay's) */
    const int placeTaken = guestTaken || strstr(why, "as many players") != NULL || strstr(why, "has a host") != NULL ||
                           strstr(why, "code is taken") != NULL || strstr(why, "refused the connection") != NULL;
    if (S.ticket[0] != '\0' && placeTaken) {
        /* this game asked with its ticket and was turned away as a new game: the relay doesn't know it (its
           place would have been given back), so asking with it again only gets the same answer. Joined
           afresh, in the same place it asked for (its session id keeps its player number with the host) */
        ssLog("net: the relay didn't take this game's ticket (%s): joining afresh", why);
        S.ticket[0] = '\0';
        return 1;
    }
    if (S.host) {
        return 0;
    }
    if (!S.asPeer && guestTaken && !S.triedGuest && S.everIn && S.sinceRestart) {
        /* (back after the relay restarted, its own place taken: another game's, never its old connection (a restart
           cuts every one and forgets the rooms; a new player came in first). It asked for that place alone, its
           waits growing to a minute, and was never seated again, c61-003. A relay that only forgot its ticket keeps
           the old connection a while: that one waits for its own place, online_relay_ticket_forgotten) */
        ssLog("net: after the relay's restart this game's place is another player's: it asks for player 3 or 4's "
              "place");
        S.asPeer = 1;
        S.ticket[0] = 0;
        return 1;
    }
    if (!S.asPeer && guestTaken && !S.triedGuest && !S.everIn) {
        /* (a game that was in the room as the guest asks for its own place again: the place's old
           connection, still there a moment, is its own) */
        ssLog("net: the room's second player is there: this game asks for player 3 or 4's place");
        S.asPeer = 1;
        S.ticket[0] = '\0';
        return 1;
    }
    if (S.asPeer && noPeers) {
        if (ssWatchChosen() && !S.triedGuest) {
            /* a relay from before players 3 and 4 in these rooms: a watcher takes the guest's place */
            ssLog("net: this relay has no places for players 3 and 4: watching from the guest's place");
            S.asPeer = 0;
            S.triedGuest = 1;
            S.ticket[0] = '\0';
            return 1;
        }
        snprintf(S.failed, sizeof(S.failed),
                 "That room has its second player, and this relay can't take a third yet (it needs an update).");
        ssLog("net: %s", S.failed);
    }
    return 0;
}

static int roomBinary(const Pipe* P, unsigned long long now);
static Peer* sKeyStop; /* roomBinary reads up to this link's new key round (its "peer" word next), not past it */

static void roomPump(unsigned long long now) {
    const Pipe* P = pipe_();
    const int st = S.wsTried ? P->state() : PORT_WS_IDLE;
    char text[128];
    int i;
    if (st != PORT_WS_OPEN && st != PORT_WS_OPENING) {
        int refusal = 0; /* the relay answered, and said no (not one it can't be reached for) */
        if (S.wsOpen) {
            /* what came before the close first, under the key it came with: the last words (a host's
               refusal of a removed player, its goodbye) are often the message right before the relay closes
               the connection, and were left in the buffer */
            roomBinary(P, now);
        }
        if (S.wsOpen) {
            relayGone(now); /* (since when the relay's gone: PORT_SYNC_NO_SERVICE below) */
            S.wsOpen = 0;
            for (i = 0; i < MAX_PEERS; i++) {
                linkLost(&S.peer[i], "the relay's connection closed");
                S.peer[i].inPlace = 0; /* (the relay says who's there again when this game's back) */
                S.peer[i].hereAt = 0;
            }
            S.prxLen = 0;
        }
        if (S.handHold && S.wsTried) {
            /* (the host hand-off, statesync_handoff_pc.inc: this place may be another game's now, by its ticket;
               opened again only if the game side says so, never by itself, or the two would take it in turns) */
            if (!S.handClosed) {
                S.handClosed = strcmp(P->error(), PORT_WS_REPLACED) == 0 ? 2 : 1;
                ssLog("net: the relay's connection closed during the hand-off (%s): not opened again by itself",
                      S.handClosed == 2 ? "another game took this place" : P->error()[0] ? P->error() : "closed");
            }
            return;
        }
        if (S.wsTried && !S.restartSeen && strcmp(P->error(), PORT_WS_RESTARTED) == 0) {
            /* the relay restarted (a deploy) or cut a long session: no loss, back in with the ticket after a
               moment (from half a second to one and a half: every room the restart closed comes back spread
               over that second, not all at once); a room with no host yet then is asked again as soon */
            S.restartSeen = 1;
            S.sinceRestart = 1;
            S.retryNow = 0;
            S.wsTry = now;
            S.backoff = jitterMs(500, 1500);
            S.retryWait = jitterMs(500, 1000);
            ssLog("net: the relay restarted the connection: back in %llu ms (nothing lost)", S.backoff);
        }
        if (S.wsTried && P->error()[0] != '\0' && strcmp(S.relayNote, P->error()) != 0) {
            snprintf(S.relayNote, sizeof(S.relayNote), "%s", P->error());
            ssLog("net: the relay: %s", S.relayNote);
            if (strcmp(S.relayNote, PORT_WS_REPLACED) == 0) {
                sReplaced++; /* (another game in this place by its ticket: ssNetReplaced) */
            }
            if (roomRefused(S.relayNote)) {
                S.relayNote[0] = '\0';
                openRoom(); /* (the other place at once) */
                return;
            }
            if (!S.host && strncmp(S.relayNote, "Removed", 7) == 0 && S.failed[0] == '\0' && S.refused[0] == '\0') {
                /* (the host had the relay take this game out, 0.5.1's relay: closed 4001, or its ticket
                   refused after; online_ws_pc.c's words. Never tried again: the host doesn't want it) */
                snprintf(S.failed, sizeof(S.failed), "The host removed you from the room.");
                ssLog("net: the relay took this game out of the room for the host: no more tries");
            }
        }
        if (S.failed[0] != '\0' || (!S.host && S.refused[0] != '\0')) {
            return;
        }
        {
            /* the online service not there: never reached in 6 seconds, or gone a minute after being in
               (SERVICE_GRACE_MS: a phone in a tunnel comes back; the relay's own answers, a full room or a
               code no one hosts, are its words instead): said plainly, and no more tries until the player's
               Try again (portStateSyncRetry) */
            const char* e = S.relayNote;
            const char* grace = getenv("TTYD_SYNC_SERVICE_GRACE");
            const unsigned long long after =
                grace != NULL && atoi(grace) > 0 ? (unsigned long long)atoi(grace) * 1000ull : SERVICE_GRACE_MS;
            const int unreachable = e[0] == '\0' || strstr(e, "reached") != NULL || strstr(e, "found") != NULL ||
                                    strstr(e, "answer") != NULL || strstr(e, "secure") != NULL ||
                                    strstr(e, "was lost") != NULL || strstr(e, "restarted") != NULL ||
                                    strstr(e, "sent something") != NULL; /* (a garbled frame: a drop, no "no") */
            if (unreachable && S.triesSince > 0 && now - S.beganAt > (S.everIn ? after : 6000ull)) {
                snprintf(S.failed, sizeof(S.failed), "%s", PORT_SYNC_NO_SERVICE);
                ssLog("net: %s (the relay: %s)", S.failed, e[0] != '\0' ? e : "no answer");
                return;
            }
            refusal = !unreachable;
        }
        if (refusal) {
            /* the relay answered no: asked again later and later (RETRY_FIRST_MS), and not for ever */
            const char* e = S.relayNote;
            const char* test = getenv("TTYD_SYNC_GIVE_UP");
            const int testSeconds = test != NULL ? atoi(test) : 0;
            const unsigned long long giveUp = testSeconds > 0                ? (unsigned long long)testSeconds * 1000ull
                                              : strstr(e, "hosting") != NULL ? NO_HOST_GIVE_UP_MS
                                                                             : REFUSED_GIVE_UP_MS;
            if (S.refusedSince == 0) {
                S.refusedSince = now;
            }
            if (strstr(e, "full for today") != NULL) {
                /* the relay's day is used up (a 429): every try now only keeps it so; the player's
                   Try again asks once more */
                snprintf(S.failed, sizeof(S.failed), "%s", e);
                ssLog("net: the relay is full for today: no more tries until Try again");
                return;
            }
            if (now - S.refusedSince > giveUp) {
                snprintf(S.failed, sizeof(S.failed), "%s", e);
                ssLog("net: the relay said no for %llu s (%s): no more tries until Try again",
                      (now - S.refusedSince) / 1000ull, e);
                return;
            }
        }
        /* (a drop, the system's network news, coming back from the background: at once; the relay not
           reached: S.backoff, growing; its refusals: S.retryWait, growing) */
        if (!S.wsTried || S.retryNow || now - S.wsTry > (refusal ? S.retryWait : S.backoff)) {
            if (S.wsTried && refusal && !S.retryNow) {
                /* (a host that was in its room and lost its connection is turned away while the relay still
                   holds its old place (15 s): asked every OWN_PLACE_RETRY_MS through that, not later and later,
                   so it's back as the place frees, before a guest's succession takes the room 15 s after.
                   The same for a guest that was in the room and finds no host: its host is most likely
                   reconnecting after the same drop (a stalled relay, a quiet link), so it's back at the host's
                   pace, not 2, 4, 8, 16 s later) */
                const int ownPlace = S.everIn && now - S.refusedSince < OWN_PLACE_MS &&
                                     (S.host ? strstr(S.relayNote, "has a host") != NULL
                                             : !S.asPeer && strstr(S.relayNote, "hosting") != NULL);
                S.retryWait = ownPlace                       ? OWN_PLACE_RETRY_MS
                              : S.retryWait * 2 < RETRY_MAX_MS ? S.retryWait * 2
                                                               : RETRY_MAX_MS;
                ssLog("net: asking the relay again (it said: %s); the next try waits %llu s", S.relayNote,
                      S.retryWait / 1000ull);
            } else if (S.wsTried && !S.retryNow) {
                S.backoff = backoffNext(S.backoff);
                ssLog("net: the relay not reached yet: asking again (the next try in %llu ms)", S.backoff);
            }
            S.retryNow = 0;
#ifdef __EMSCRIPTEN__
            /* the browser is never told why the relay said no (its answer comes before the WebSocket:
               online_ws_pc.c), so a joining game never in the room yet asks for the other place in
               turn: the guest's taken, player 3 or 4's (roomRefused's turn on the desktop) */
            if (S.wsTried && !S.host && !S.everIn && S.ticket[0] == '\0') {
                S.asPeer = !S.asPeer;
                ssLog("net: the relay said no (not why, in the browser): asking for %s place next",
                      S.asPeer ? "player 3 or 4's" : "the guest's");
            }
#endif
            openRoom();
        }
        return;
    }
    if (st == PORT_WS_OPENING) {
        if (!S.handHold && now - S.wsTry > (S.everIn ? 10000ull : 6000ull)) {
            P->close();
            snprintf(S.relayNote, sizeof(S.relayNote), "The relay didn't answer.");
            ssLog("net: the relay didn't answer in time");
        }
        return;
    }
    if (!S.wsOpen) {
        S.everIn = 1;
        S.wsOpen = 1;
        S.retryWait = RETRY_FIRST_MS;
        S.refusedSince = 0;
        S.restartSeen = 0;
        S.backoff = jitterMs(500, 1500);
        S.pipeRx = now;
        RP->lastRx = now;
        S.relayNote[0] = '\0';
        ssLog("net: in the relay's room %.4s as the %s", S.code,
              S.host ? "host" : S.asPeer ? "player 3 or 4 (a peer)" : "guest");
        portOnlineJoinStep(PORT_JOIN_CONNECT);
    }
    /* a listed room: the relay told again now and then, or the listing goes */
    if (S.host && sListName[0] != '\0' && now - S.listedAt > 10 * 60 * 1000) {
        S.listedAt = now;
        P->sendText("list");
    }
    while (P->text(text, sizeof(text))) {
        S.pipeRx = now;
        if ((strcmp(text, "gone") == 0 || strncmp(text, "peergone ", 9) == 0) && !roomBinary(P, now)) {
            /* (the relay's words and its messages come apart (two queues): what came before the gone is
               read first, under the key it came with. Read after, the host's goodbye that came just
               before it was left out, the key let go, and its guests waited 10 seconds for it) */
            return;
        }
        if (strcmp(text, "peer") == 0 || strncmp(text, "peer ", 5) == 0) {
            /* (a linked player in its place again: a host hand-off's new host, a game that came back. What
               the one before sent just before it, under the key it came with, is read first, up to the new
               one's key round: a hand-off's go to the other guests ("the room is moving") came just before
               the new host's "peer" and was let go with the old key, so they took the new host for their
               old one coming back, online_handoff_relay3) */
            Peer* L = text[4] == '\0' ? RP : wordPlace(text + 5);
            if (L != NULL && L->helloIn) {
                int ok;
                sKeyStop = L;
                ok = roomBinary(P, now);
                sKeyStop = NULL;
                if (!ok) {
                    return;
                }
            }
        }
        roomText(text);
        if (!S.wsOpen) {
            return; /* (the room again: what's left was that connection's) */
        }
    }
    roomBinary(P, now);
}

/* a relay message's link and its first frame's kind (-1: none to read) */
static int relayMsgFirst(size_t at, uint32_t len, Peer** link) {
    const uint8_t* in = S.prx + at + 5;
    size_t n = len - 1;
    *link = RP;
    if (S.host && S.framed) {
        const int kind = S.prx[at + 4];
        if (kind == FROM_PEER && len >= 2) {
            *link = placeLink(S.prx[at + 5]);
            in = S.prx + at + 6;
            n = len - 2;
        } else if (kind != FROM_GUEST) {
            return -1;
        }
        return n >= 5 ? in[4] : -1;
    }
    return S.prx[at + 4];
}

/* the relay's messages so far, each to its player's connection: 0 when the connection closed meanwhile */
static int roomBinary(const Pipe* P, unsigned long long now) {
    size_t at = 0;
    for (;;) {
        const size_t n = S.prxLen < RX_CAP ? P->read(S.prx + S.prxLen, RX_CAP - S.prxLen) : 0;
        if (n == 0) {
            break;
        }
        S.prxLen += n;
        S.pipeRx = now;
    }
    if (S.prxLen < RX_CAP) {
        /* everything the relay sent so far is here, and it sends whole messages of whole frames (both pipes
           hand on only whole ones): one that runs on past what came is a length that lies (garbled on the
           way), not one still coming. Waited on, it swallowed every later message for good: a host, whose
           connection never goes quiet, never heard its guest's key again. The connection again instead */
        size_t k = 0;
        while (S.prxLen - k >= 5) {
            uint32_t len;
            memcpy(&len, S.prx + k, 4);
            if (len == 0 || S.prxLen - k - 4 < len) {
                break;
            }
            k += 4 + len;
        }
        if (k != S.prxLen) {
            ssLog("net: a bad message from the relay (its length runs past its end)");
            pipeDrop();
            return 0;
        }
    }
    while (S.prxLen - at >= 5) {
        uint32_t len;
        memcpy(&len, S.prx + at, 4);
        if (len == 0 || len > RX_CAP - 8) {
            ssLog("net: a bad message from the relay");
            pipeDrop();
            return 0;
        }
        if (S.prxLen - at - 4 < len) {
            break;
        }
        if (sKeyStop != NULL) {
            Peer* L;
            if (relayMsgFirst(at, len, &L) == R_PAKE1 && L == sKeyStop) {
                break; /* (the new one's key round: read after its "peer" word, which starts the key) */
            }
        }
        if (S.host && S.framed) {
            /* every message here is framed by the relay (its length, FROM_GUEST or FROM_PEER and the
               place): the players' own frames are read inside their message alone, so none can pass for
               another player's, nor run on into the next message */
            const int kind = S.prx[at + 4];
            if (kind == FROM_PEER && len >= 2) {
                Peer* Q = placeLink(S.prx[at + 5]);
                if (Q != NULL) {
                    peerFrames(Q, S.prx + at + 6, len - 2);
                }
            } else if (kind == FROM_GUEST) {
                peerFrames(RP, S.prx + at + 5, len - 1);
            } else {
                ssLog("net: a message from the relay not framed by it (kind %d): left out", kind);
            }
        } else if (S.host && S.prx[at + 4] >= 0xF0) {
            /* (a relay from before the framing: no players 3 and 4 on it, so the guest's stream is the
               only one; a frame of the relay's kinds can only be the guest's own, passing for another's) */
            ssLog("net: the guest's message of the relay's kind %d: left out", S.prx[at + 4]);
        } else {
            placeStray(RP); /* (a guest's host; a host's guest on a relay from before the framing) */
            roomFrame(RP, S.prx[at + 4], S.prx + at + 5, len - 1);
        }
        if (!S.wsOpen) {
            return 0; /* (closed meanwhile: its buffer emptied) */
        }
        at += 4 + len;
    }
    if (at > 0) {
        memmove(S.prx, S.prx + at, S.prxLen - at);
        S.prxLen -= at;
    }
    return 1;
}


/* The stand-in relay's room list under a version (tests, $TTYD_SYNC_TEST_RELAY; the raid's lobbies): its text as
   the relay's /rooms answers it ("rooms <online>" then "<CODE> <PLAYING>/<MAX> <NAME>" lines). Blocks up to 3 s
   (the headless test build's only way: it has no https). 1 when it answered. */
int portStateSyncTestRoomList(const char* version, char* text, size_t cap) {
    char path[200], v[80];
    const unsigned long long until = ssNetMs() + 3000;
    if (cap > 0) {
        text[0] = '\0';
    }
    if (getenv("TTYD_SYNC_TEST_RELAY") == NULL || version == NULL || cap == 0) {
        return 0;
    }
    percentEncode(version, v, sizeof(v));
    snprintf(path, sizeof(path), "/rooms?game=%.6s&v=%s", portVersionSelf()->id, v);
    T.listLen = 0;
    if (!onlineNetStart() || !tOpenPath(path)) {
        return 0;
    }
    while (ssNetMs() < until && T.listLen == 0 && T.state != PORT_WS_CLOSED) {
        tPump();
        if (T.listLen == 0) {
            sleepMs(10);
        }
    }
    snprintf(text, cap, "%.*s", (int)T.listLen, T.list);
    tCloseWith("");
    ssLog("net: test: the room list under %s: %s", version, T.listLen > 0 ? "answered" : "no answer");
    return T.listLen > 0;
}

/* tests ($TTYD_SYNC_JOIN_ROOM=listed): the stand-in relay's room list ("OPEN /rooms?..." answered
   with one frame of kind 3, the list's text): its first room's code; 0 none */
static int testListFirst(char* code, size_t cap) {
    char path[200], v[80];
    const unsigned long long until = ssNetMs() + 3000;
    code[0] = '\0';
    percentEncode(portStateSyncListVersion(), v, sizeof(v));
    snprintf(path, sizeof(path), "/rooms?game=%.6s&v=%s", portVersionSelf()->id, v);
    T.listLen = 0;
    if (!onlineNetStart() || !tOpenPath(path)) {
        return 0;
    }
    while (ssNetMs() < until && T.listLen == 0 && T.state != PORT_WS_CLOSED) {
        tPump();
        if (T.listLen == 0) {
            sleepMs(10);
        }
    }
    if (T.listLen > 0) {
        const char* nl = strchr(T.list, '\n');
        const int online = strncmp(T.list, "rooms ", 6) == 0 ? (int)strtol(T.list + 6, NULL, 10) : -1;
        if (nl != NULL && nl[1] != '\0') {
            const char* sp = strchr(nl + 1, ' ');
            if (sp != NULL && (size_t)(sp - nl - 1) < cap) {
                snprintf(code, cap, "%.*s", (int)(sp - nl - 1), nl + 1);
            }
        }
        ssLog("net: test: the room list: %d online, its first room %s", online, code[0] != '\0' ? "taken" : "none");
    }
    tCloseWith("");
    return code[0] != '\0';
}

/* tests: one request of the relay's web side on the stand-in ($TTYD_SYNC_TEST_RELAY), on a connection of its own
   (never the room's): "OPEN <path>", the body as a text frame, then its answer, one frame of kind 3
   ("<STATUS> <text>", as sync_test_relay.py's /mail answers). Blocks up to 3 s (the tests' only). The status
   (0: no answer) and the text in out. */
int ssNetTestAsk(const char* path, const char* body, char* out, size_t cap) {
    const char* where = getenv("TTYD_SYNC_TEST_RELAY");
    const char* colon = where != NULL ? strrchr(where, ':') : NULL;
    char host[128], port[16], line[256];
    struct addrinfo hints, *res = NULL;
    static uint8_t raw[8192];
    size_t rawLen = 0;
    int status = 0;
    Socket s;
    const unsigned long long until = ssNetMs() + 3000;
    if (cap > 0) {
        out[0] = '\0';
    }
    if (colon == NULL || path == NULL || body == NULL || !onlineNetStart()) {
        return 0;
    }
    snprintf(host, sizeof(host), "%.*s", (int)(colon - where), where);
    snprintf(port, sizeof(port), "%s", colon + 1);
    memset(&hints, 0, sizeof(hints));
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port, &hints, &res) != 0) {
        return 0;
    }
    s = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (s == BAD_SOCKET || connect(s, res->ai_addr, (int)res->ai_addrlen) != 0) {
        freeaddrinfo(res);
        if (s != BAD_SOCKET) {
            closeSocket(s);
        }
        return 0;
    }
    freeaddrinfo(res);
    {
        /* the two frames, [u32 length][u8 kind 1][text] each, in one go (a paper echo's path at most: a
           blocking send) */
        uint8_t frames[1600];
        size_t n = 0, sent = 0;
        const char* texts[2];
        int i;
        snprintf(line, sizeof(line), "OPEN %s", path);
        texts[0] = line;
        texts[1] = body;
        for (i = 0; i < 2; i++) {
            const size_t len = strlen(texts[i]);
            const uint32_t total = (uint32_t)(len + 1);
            if (n + 5 + len > sizeof(frames)) {
                closeSocket(s);
                return 0;
            }
            memcpy(frames + n, &total, 4);
            frames[n + 4] = 1;
            memcpy(frames + n + 5, texts[i], len);
            n += 5 + len;
        }
        while (sent < n) {
            const int k = (int)send(s, (const char*)frames + sent, (int)(n - sent), SEND_FLAGS);
            if (k <= 0) {
                closeSocket(s);
                return 0;
            }
            sent += (size_t)k;
        }
    }
    onlineNonBlocking(s, 1);
    while (ssNetMs() < until && status == 0) {
        const int k = rawLen < sizeof(raw) ? (int)recv(s, (char*)raw + rawLen, (int)(sizeof(raw) - rawLen), 0) : 0;
        if (k > 0) {
            uint32_t n;
            rawLen += (size_t)k;
            memcpy(&n, raw, 4);
            if (rawLen >= 5 && n >= 1 && rawLen - 4 >= n) {
                if (raw[4] == 3) {
                    const size_t len = n - 1 < cap - 1 ? n - 1 : cap - 1;
                    memcpy(out, raw + 5, len);
                    out[len] = '\0';
                    status = atoi(out);
                    if (status == 0) {
                        status = -1; /* (an answer without a status: not one of the stand-in's) */
                    }
                } else {
                    status = -1;
                }
            }
        } else if (k == 0 || !WOULD_BLOCK()) {
            break;
        } else {
            sleepMs(5);
        }
    }
    closeSocket(s);
    if (status > 0) {
        /* (the status off its text: "200 ok 1a2b..." -> "ok 1a2b...") */
        const char* sp = strchr(out, ' ');
        memmove(out, sp != NULL ? sp + 1 : out + strlen(out), strlen(sp != NULL ? sp + 1 : "") + 1);
    }
    return status < 0 ? 0 : status;
}

/* a room's code typed (with or without its dash, any case) as the code: 0 when it isn't one */
static int takeCode(const char* typed, char* out) {
    int n = 0;
    for (; *typed != '\0'; typed++) {
        char c = *typed;
        if (c == '-' || c == ' ') {
            continue;
        }
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        if (n >= PORT_ONLINE_CODE_LENGTH || strchr(PORT_ONLINE_CODE_CHARS, c) == NULL) {
            return 0;
        }
        out[n++] = c;
    }
    out[n] = '\0';
    return n == PORT_ONLINE_CODE_LENGTH;
}

/* n bytes of the system's randomness (the secret half of a room's code is the key's only secret); 0 none */
static int osRandom(void* out, size_t n) {
#if defined(_WIN32)
    /* (RtlGenRandom: advapi32, in every program's libraries) */
    extern BOOLEAN NTAPI SystemFunction036(PVOID buffer, ULONG length);
    return SystemFunction036(out, (ULONG)n) != 0;
#elif defined(__APPLE__) || defined(__ANDROID__) || defined(__FreeBSD__) || defined(__OpenBSD__)
    arc4random_buf(out, n);
    return 1;
#else
    FILE* f = fopen("/dev/urandom", "rb");
    size_t got = 0;
    if (f != NULL) {
        got = fread(out, 1, n, f);
        fclose(f);
    }
    return got == n;
#endif
}

/* a new room's code: every character the system's randomness (each unbiased: bytes past the last whole
   run of the characters are drawn again); its relay is its room half's hash (relayOfCode) */
static void newCode(char* out) {
    uint64_t x = S.nonce ^ ((uint64_t)ssNetMs() << 17) ^ 0x9E3779B97F4A7C15ull;
    const int chars = (int)strlen(PORT_ONLINE_CODE_CHARS);
    const int top = 256 - 256 % chars;
    int i;
    for (i = 0; i < PORT_ONLINE_CODE_LENGTH; i++) {
        unsigned char b = 0;
        int ok = 0, tries;
        for (tries = 0; tries < 64 && !ok; tries++) {
            if (!osRandom(&b, 1)) {
                break;
            }
            ok = b < top;
        }
        if (ok) {
            out[i] = PORT_ONLINE_CODE_CHARS[b % chars];
            continue;
        }
        /* (no system randomness: the old mix) */
        x ^= x << 13;
        x ^= x >> 7;
        x ^= x << 17;
        out[i] = PORT_ONLINE_CODE_CHARS[x % (uint64_t)chars];
    }
    out[PORT_ONLINE_CODE_LENGTH] = '\0';
}

/* ---- (0.7.0) the room code says which games can play in it: the check before joining ----
 * The room half's last character (PORT_ONLINE_CODE_CHECK_AT) is a hash of what the hello must match (the
 * protocol, the disc's ID, the mods and the Paper Mario 64 partners), not random, in a code this game makes. A
 * code given to host (a saved friend's) keeps its own, and codes from before 0.7.0 have a random one there: so
 * the check is a hint in the log, never a refusal; the hello's refusal says exactly what differs. The secret
 * half (the key) stays all random. */
static char matchCheckChar(void) {
    char what[320];
    uint32_t h = 2166136261u;
    const char* p;
    snprintf(what, sizeof(what), "%u|%.6s|%s", (unsigned)protoOf(), portVersionSelf()->id, modsName());
    for (p = what; *p != '\0'; p++) {
        h = (h ^ (unsigned char)*p) * 16777619u;
    }
    return PORT_ONLINE_CODE_CHARS[h % (uint32_t)strlen(PORT_ONLINE_CODE_CHARS)];
}

/* this game's release, disc and mods, as the check's refusal and the Online page say them */
void portStateSyncMatchLine(char* out, size_t cap) {
    const char* id = portVersionSelf()->id;
    char mods[256];
    modsWithoutExtras(modsName(), mods, sizeof(mods), NULL, NULL);
    snprintf(out, cap, "Paper Cut %s, %s disc, mods: %s, Paper Mario 64 partners: %s, Pixls: %s", buildName(),
             id[3] == 'E' ? "US" : id[3] == 'J' ? "JP" : id[3] == 'P' ? "EU" : "?", mods[0] != '\0' ? mods : "none",
             portPm64OnlineToken()[0] != '\0' ? "on" : "off", pixlsOnlineToken()[0] != '\0' ? "on" : "off");
}

/* ---- the direct connection's hooks (port/online_ice.h) ---- */

static void directSignal(int link, const void* p, size_t n) {
    if (link >= 0 && link < MAX_PEERS && S.peer[link].used) {
        keepRel(&S.peer[link], SS_R_DIRECT, p, n);
    }
}

/* a message that came direct: as one from the relay (and the link's not quiet) */
static void directIn(int link, int type, const uint8_t* p, size_t n) {
    Peer* P = link >= 0 && link < MAX_PEERS ? &S.peer[link] : NULL;
    if (P == NULL || !P->used || !linkUp(P)) {
        return;
    }
    P->lastRx = ssNetMs();
    dispatch(P, type, p, n);
}

/* the direct way went: what it didn't get acknowledged goes again by the relay at once (a few each
   pump, as a resume's: in order before anything new; the other side takes each once) */
static void directFellBack(int link) {
    Peer* P = link >= 0 && link < MAX_PEERS ? &S.peer[link] : NULL;
    if (P != NULL && P->used && P->txBase != P->txNext) {
        P->resendNext = P->txBase; /* (those the other side holds, from the ack's mask: not again) */
    }
}

static void directLog(const char* line) {
    ssLog("%s", line);
}

static const PortIceHooks kIceHooks = {directSignal, directIn, directFellBack, directLog};

int ssNetDirect(int player) {
    const Peer* P = S.on && S.room ? peerOf(player) : NULL;
    return P != NULL && peerUp(P) && portIceUp(linkOf(P));
}

/* a name or address on this computer or this network: 127/8, ::1, localhost, 10/8, 172.16/12, 192.168/16,
   169.254/16 (text: a relay's URL's host, or a numeric address) */
static int localHost(const char* host) {
    unsigned a = 0, b = 0;
    if (strncmp(host, "localhost", 9) == 0 || strncmp(host, "[::1]", 5) == 0 || strncmp(host, "::1", 3) == 0) {
        return 1;
    }
    if (sscanf(host, "%u.%u.", &a, &b) != 2) {
        return 0;
    }
    return a == 127 || a == 10 || (a == 172 && b >= 16 && b < 32) || (a == 192 && b == 168) ||
           (a == 169 && b == 254);
}

int ssNetLocal(int player) {
    const Peer* P = S.on ? peerOf(player) : NULL;
    if (P == NULL) {
        return 0;
    }
    if (S.room) {
        /* a room on a relay of this computer or network (the tests' stand-in relay), or test:// */
        const char* relay = S.testRelay ? "test://" : portOnlineRelayAt(relayOfCode(S.code));
        const char* host = relay != NULL ? strstr(relay, "://") : NULL;
        return host != NULL && (S.testRelay || localHost(host + 3));
    }
    if (P->conn != BAD_SOCKET) {
        struct sockaddr_storage at;
        socklen_t size = sizeof(at);
        char text[64];
        memset(&at, 0, sizeof(at));
        if (getpeername(P->conn, (struct sockaddr*)&at, &size) != 0) {
            return 0;
        }
        if (at.ss_family == AF_INET) {
            const struct sockaddr_in* a4 = (const struct sockaddr_in*)&at;
            return inet_ntop(AF_INET, &a4->sin_addr, text, sizeof(text)) != NULL && localHost(text);
        }
        if (at.ss_family == AF_INET6) {
            const struct sockaddr_in6* a6 = (const struct sockaddr_in6*)&at;
            if (inet_ntop(AF_INET6, &a6->sin6_addr, text, sizeof(text)) == NULL) {
                return 0;
            }
            /* (::1, or a v4 address mapped into v6: ::ffff:127.0.0.1) */
            return strcmp(text, "::1") == 0 || (strncmp(text, "::ffff:", 7) == 0 && localHost(text + 7)) ||
                   strncmp(text, "fe80:", 5) == 0;
        }
    }
    return 0;
}

/* tests ($TTYD_SYNC_CODE_DRAWS=<N>): N new codes drawn, each place's characters counted (the room half's
   first among them: 0.5.0 always put the relay's character there) and the relays the room halves name;
   logged as the most and fewest any character got against the even share, and a known room half's relay */
static void testCodeDraws(void) {
    const char* v = getenv("TTYD_SYNC_CODE_DRAWS");
    const int n = v != NULL ? (int)strtol(v, NULL, 10) : 0;
    const int chars = (int)strlen(PORT_ONLINE_CODE_CHARS);
    static int counts[PORT_ONLINE_CODE_LENGTH][64];
    int relays[8] = {0};
    int i, k, lo = 0x7FFFFFFF, hi = 0, lo0 = 0x7FFFFFFF, hi0 = 0;
    char code[PORT_ONLINE_CODE_LENGTH + 1];
    if (n <= 0) {
        return;
    }
    memset(counts, 0, sizeof(counts));
    for (i = 0; i < n; i++) {
        newCode(code);
        for (k = 0; k < PORT_ONLINE_CODE_LENGTH; k++) {
            const char* at = strchr(PORT_ONLINE_CODE_CHARS, code[k]);
            if (at != NULL) {
                counts[k][at - PORT_ONLINE_CODE_CHARS]++;
            }
        }
        k = relayOfCode(code);
        if (k >= 0 && k < 8) {
            relays[k]++;
        }
    }
    for (k = 0; k < PORT_ONLINE_CODE_LENGTH; k++) {
        int c;
        for (c = 0; c < chars; c++) {
            lo = counts[k][c] < lo ? counts[k][c] : lo;
            hi = counts[k][c] > hi ? counts[k][c] : hi;
            if (k == 0) {
                lo0 = counts[k][c] < lo0 ? counts[k][c] : lo0;
                hi0 = counts[k][c] > hi0 ? counts[k][c] : hi0;
            }
        }
    }
    ssLog("net: test: %d codes drawn: each character %d..%d times in a place (even: %d), the first place's %d..%d; "
          "rooms on relays 0-3: %d %d %d %d; \"2TST\" is relay %d's", n, lo, hi, n / chars, lo0, hi0, relays[0],
          relays[1], relays[2], relays[3], relayOfCode("2TST"));
}

/* ---- the frame ---- */

static void clearSockets(void) {
    int i;
    S.listen = S.pending = BAD_SOCKET;
    for (i = 0; i < MAX_PEERS; i++) {
        S.peer[i].conn = BAD_SOCKET;
        S.peer[i].player = i + 2;
        S.peer[i].rtt = -1;
    }
    for (i = 0; i < LOBBY; i++) {
        S.lobby[i].s = BAD_SOCKET;
    }
}

int ssNetBegin(int host, int room, const char* where, int port) {
    const char* at = getenv("TTYD_SYNC_AT");
    const char* test = getenv("TTYD_SYNC_TEST_RELAY");
    ResumeInfo resume;
    int i;
    if (S.on) {
        return 1;
    }
    resume = sResume;
    memset(&sResume, 0, sizeof(sResume));
    S.refused[0] = S.failed[0] = S.relayNote[0] = S.ticket[0] = '\0';
    if (!onlineNetStart()) {
        snprintf(S.failed, sizeof(S.failed), "The network couldn't be started.");
        return 0;
    }
    clearSockets();
    S.host = host;
    S.me = host ? 1 : 0;
    S.room = room;
    S.testRelay = room && test != NULL && *test != '\0';
    S.port = port > 0 ? port : SS_DEFAULT_PORT;
    if (!osRandom(&S.nonce, sizeof(S.nonce)) || S.nonce == 0) {
        /* (no system randomness: as before) */
        S.nonce = ((uint64_t)ssNetMs() << 20) ^ (uint64_t)(uintptr_t)&S ^ ((uint64_t)rand() << 40) ^ 0x5EED5EEDull;
#ifdef _WIN32
        S.nonce ^= (uint64_t)GetCurrentProcessId() << 32;
#else
        S.nonce ^= (uint64_t)getpid() << 32;
#endif
    }
    if (room) {
        if (where != NULL && *where != '\0' && strcmp(where, "new") != 0) {
            if (!takeCode(where, S.code)) {
                snprintf(S.failed, sizeof(S.failed), "That isn't a room code: 8 letters and numbers, like K7P2-QX9M.");
                return 0;
            }
            /* A code given (a saved friend's, a hand-off's, a resumed room's) is the room's as it is: never
               stamped with this build's check (that moved the room away from the code its friends saved).
               Its check is only a hint: a code from before 0.7.0 (or another mod's) has a random character
               there, so a mismatch isn't a refusal; the hello says exactly what differs if anything does */
            if (!host && !S.testRelay && S.code[PORT_ONLINE_CODE_CHECK_AT] != matchCheckChar()) {
                char mine[200];
                portStateSyncMatchLine(mine, sizeof(mine));
                ssLog("net: the room code's check isn't this game's (an older code, or another game: %s): joining; "
                      "the hello tells",
                      mine);
            }
        } else if (host) {
            newCode(S.code);
            S.code[PORT_ONLINE_CODE_CHECK_AT] = matchCheckChar(); /* (0.7.0: the check before joining) */
        } else {
            return 0;
        }
    } else if (!host) {
        if (where == NULL || *where == '\0') {
            return 0;
        }
        snprintf(S.address, sizeof(S.address), "%s", where);
    }
    if (!host && sRejoin.nonce != 0) {
        char again[sizeof(sRejoin.where)];
        snprintf(again, sizeof(again), "%s%s", room ? "room:" : "addr:", room ? S.code : S.address);
        if (strcmp(again, sRejoin.where) == 0) {
            S.nonce = sRejoin.nonce;
            ssLog("net: the same room as last time: this game's session id again (its place comes back)");
        }
    }
    S.beganAt = ssNetMs();
    /* a guest's one other game is the host; a room's host has its one guest */
    if (!host || room) {
        RP->used = 1;
        RP->player = host ? 2 : 1;
    }
    /* a room's watcher asks for a peer's place (players 3 and 4's), never taking the guest's from
       a player; a player asks for the guest's, then a peer's when it's taken (roomRefused) */
    S.asPeer = room && !host && ssWatchChosen();
    S.everIn = S.triedGuest = S.noHello = S.sinceRestart = 0;
    S.retryWait = RETRY_FIRST_MS;
    S.backoff = jitterMs(500, 1500);
    S.refusedSince = 0;
    if (resume.set) {
        /* the session this game had when it closed (online_resume_pc.c): the same session id (the others know
           it: the same player number, seat and place), the relay's ticket (its place back even before the
           relay sees the old connection's gone) and, a host's, its players' ids by place */
        S.nonce = resume.nonce != 0 ? resume.nonce : S.nonce;
        /* (a ticket as the relays make them, or none: the file could be another build's or damaged) */
        snprintf(S.ticket, sizeof(S.ticket), "%s", ticketShape(resume.ticket) ? resume.ticket : "");
        if (room && !host) {
            S.asPeer = resume.asPeer;
        }
        for (i = 0; host && i < MAX_PEERS; i++) {
            if (resume.peers[i] != 0) {
                S.peer[i].used = 1;
                S.peer[i].peerNonce = resume.peers[i];
                S.peer[i].lostAt = ssNetMs(); /* (their place kept for their reconnect) */
            }
        }
        ssLog("net: resuming the session this game had when it closed (its session id%s)",
              S.ticket[0] != '\0' ? " and the relay's ticket" : "");
    }
    S.on = 1;
    S.startAt = at != NULL ? (unsigned)(int)strtol(at, NULL, 10) : 0;
    for (i = 0; i < MAX_PEERS; i++) {
        S.peer[i].rx = (uint8_t*)malloc(RX_CAP);
        S.peer[i].ackSent = 0xFFFFFFFFu;
        if (S.peer[i].rx == NULL) {
            ssNetStop();
            snprintf(S.failed, sizeof(S.failed), "The network couldn't be started.");
            return 0;
        }
    }
    if (room) {
        S.prx = (uint8_t*)malloc(RX_CAP);
        if (S.prx == NULL) {
            ssNetStop();
            snprintf(S.failed, sizeof(S.failed), "The network couldn't be started.");
            return 0;
        }
    }
    portNetFaultsSide(S.host);
    if (room) {
        portIceBegin(S.host, !S.testRelay, &kIceHooks); /* (the direct way, when both games want it) */
    }
    if (room) {
        ssLog("on: %s room %.4s-%s%s%s%s", S.host ? "host of" : "guest in", S.code, "****",
              S.host && sListName[0] != '\0' ? " (listed)" : S.asPeer ? " (a watcher: a peer's place)" : "",
              S.testRelay ? " (the test relay)" : "", portNetFaultsOn() ? " (network faults on)" : "");
    } else {
        if (S.host) {
            ssLog("on: host, port %d (up to %d players)%s", S.port, SS_PLAYERS,
                  portNetFaultsOn() ? " (network faults on)" : "");
        } else {
            ssLog("on: guest of %s%s", S.address, portNetFaultsOn() ? " (network faults on)" : "");
        }
    }
    portOnlineJoinBegin(S.host, S.room, !S.host && ssWatchChosen());
    return 1;
}

/* the environment's (tests) */
int ssNetStart(void) {
    const char* host = getenv("TTYD_SYNC_HOST");
    const char* join = getenv("TTYD_SYNC_JOIN");
    const char* hostRoom = getenv("TTYD_SYNC_HOST_ROOM");
    const char* joinRoom = getenv("TTYD_SYNC_JOIN_ROOM");
    if (S.on) {
        return 1;
    }
    testCodeDraws();
    if (hostRoom != NULL && *hostRoom) {
        portStateSyncListAs(getenv("TTYD_SYNC_LIST")); /* (tests: listed under that name) */
        return ssNetBegin(1, 1, hostRoom, 0);
    }
    if (joinRoom != NULL && strcmp(joinRoom, "listed") == 0) {
        /* tests: the first room in the stand-in relay's list (the host may not have listed it yet) */
        char code[32];
        int tries;
        for (tries = 0; tries < 100; tries++) {
            if (testListFirst(code, sizeof(code))) {
                return ssNetBegin(0, 1, code, 0);
            }
            sleepMs(200);
        }
        ssLog("net: test: no room in the list");
        return 0;
    }
    if (joinRoom != NULL && *joinRoom) {
        return ssNetBegin(0, 1, joinRoom, 0);
    }
    if (host != NULL && *host) {
        return ssNetBegin(1, 0, NULL, (int)strtol(host, NULL, 10));
    }
    if (join != NULL && *join) {
        return ssNetBegin(0, 0, join, 0);
    }
    return 0;
}

void ssNetStop(void) {
    int i;
    if (!S.on) {
        return;
    }
    portOnlineJoinEnd();
    if (!S.host) {
        /* (the same room or address again: the same session id, so the same place and seat) */
        snprintf(sRejoin.where, sizeof(sRejoin.where), "%s%s", S.room ? "room:" : "addr:", S.room ? S.code : S.address);
        sRejoin.nonce = S.nonce;
    }
    if (S.room) {
        /* the direct way ends first, so the last words (the host's goodbye among them) go by the relay too:
           what wasn't acknowledged yet goes again there, below (the other side takes each once) */
        for (i = 0; i < MAX_PEERS; i++) {
            if (portIceUp(i) && S.peer[i].txBase != S.peer[i].txNext) {
                S.peer[i].resendNext = S.peer[i].txBase;
            }
        }
        portIceFlush();
        portIceEnd();
    }
    for (i = 0; i < MAX_PEERS; i++) {
        /* the last words that hadn't gone yet (a resume's backlog: the host's goodbye kept behind it,
           keepRel) out now, in order after what has gone; closed with them still here, a host's Leave
           reached its guests as a drop and they waited 10 seconds for it */
        Peer* P = &S.peer[i];
        int n = 0;
        while (peerUp(P) && P->resendNext != P->txNext && n++ < 64) {
            sendKept(P, &P->log[P->resendNext % LOG_CAP]);
            P->resendNext++;
        }
    }
    if (S.room && S.wsOpen) {
        flushOut(); /* (the last words, the host's goodbye among them, before the relay's connection closes) */
    }
    countLog(1);
    if (S.room) {
        if (S.wsTried) {
            pipe_()->close();
        }
    } else {
        /* the last words out first (the host's goodbye), then sending closed and each connection closed
           once the other side has read them and closed too (lingerClose: closed with unread data, the
           connection is reset and the last words lost on the way) */
        unsigned long long until = ssNetMs() + 250;
        Socket done[MAX_PEERS];
        int n = 0, waiting = 1;
        while (waiting && ssNetMs() < until) {
            /* (what's still queued for each, a moment at most for all of them together) */
            waiting = 0;
            for (i = 0; i < MAX_PEERS; i++) {
                if (S.peer[i].conn != BAD_SOCKET && S.peer[i].qLen > S.peer[i].qHead) {
                    waiting |= flushQueue(&S.peer[i]) && S.peer[i].qLen > S.peer[i].qHead;
                }
            }
            if (waiting) {
                sleepMs(2);
            }
        }
        for (i = 0; i < MAX_PEERS; i++) {
            if (S.peer[i].conn != BAD_SOCKET) {
                if (S.peer[i].helloIn) {
                    done[n++] = S.peer[i].conn;
                } else {
                    closeSocket(S.peer[i].conn);
                }
                S.peer[i].conn = BAD_SOCKET;
            }
        }
        if (n > 0) {
            lingerClose(done, n, 250);
        }
        for (i = 0; i < LOBBY; i++) {
            lobbyClose(&S.lobby[i]);
        }
        if (S.listen != BAD_SOCKET) {
            closeSocket(S.listen);
        }
        if (S.pending != BAD_SOCKET) {
            closeSocket(S.pending);
        }
    }
    ssLog("net: off (this player left)");
    for (i = 0; i < MAX_PEERS; i++) {
        resetReliable(&S.peer[i]);
        free(S.peer[i].rx);
        if (S.room) {
            keyReset(&S.peer[i]);
        }
        free(S.peer[i].out);
        free(S.peer[i].q);
    }
    lookStop();
    portNetFaultsReset();
    free(S.prx);
    free(S.send);
    free(S.env);
    free(S.opened);
    memset(&S, 0, sizeof(S));
    clearSockets();
}

int ssNetRoom(void) {
    return S.on && S.room;
}

int ssNetHostGoneWord(void) {
    /* (a guest in a relay room: its own connection up, the relay's last word on the host's place "gone") */
    return S.on && S.room && !S.host && S.wsOpen && S.welcomed && !RP->inPlace;
}

const char* ssNetCode(void) {
    static char shown[PORT_ONLINE_CODE_LENGTH + 2];
    if (!S.on || !S.room || S.code[0] == '\0') {
        return "";
    }
    snprintf(shown, sizeof(shown), "%.4s-%s", S.code, S.code + PORT_ONLINE_ROOM_HALF);
    return shown;
}

/* the host's only: a guest by address had its link's port too, and its Online page said "Your address" over
   the host's (review, lan_find joined) */
int ssNetPort(void) {
    return S.on && !S.room && S.host ? S.port : 0;
}

int ssNetRttMs(int player) {
    const Peer* P = S.on ? peerOf(player) : NULL;
    return P != NULL && peerUp(P) ? P->rtt : -1;
}

long long ssNetQuietMs(int player) {
    const Peer* P = S.on ? peerOf(player) : NULL;
    const unsigned long long now = ssNetMs();
    if (P == NULL || !peerUp(P)) {
        return -1;
    }
    return now > P->lastRx ? (long long)(now - P->lastRx) : 0;
}

long long ssNetPongMs(int player) {
    const Peer* P = S.on ? peerOf(player) : NULL;
    const unsigned long long now = ssNetMs();
    if (P == NULL || !peerUp(P) || P->pongAt == 0) {
        return -1;
    }
    return now > P->pongAt ? (long long)(now - P->pongAt) : 0;
}

unsigned ssNetProtocol(void) {
    return (unsigned)protoOf();
}

/* the host: that player's game out of the room (the co-op side told it first), and turned away if it comes
   back this session (its hello's id) */
void ssNetBan(int player) {
    const Peer* P = S.on && S.host ? peerOf(player) : NULL;
    if (P != NULL && P->peerNonce != 0 && S.bannedN < (int)(sizeof(S.banned) / sizeof(S.banned[0])) &&
        !isBanned(P->peerNonce)) {
        S.banned[S.bannedN++] = P->peerNonce;
    }
}

void ssNetRemove(int player) {
    Peer* P = S.on && S.host ? peerOf(player) : NULL;
    if (P == NULL) {
        return;
    }
    ssNetBan(player);
    ssLog("net: player %d removed from the room", player);
    if (S.room) {
        /* (its game leaves by itself; a hello again is turned away. The relay told too: its place freed
           for another, its ticket refused, whatever that game does) */
        dropPlace(P, 0, "removed");
        linkLost(P, "removed");
        return;
    }
    dropConn(P, "removed");
    resetReliable(P);
    P->used = 0;
    P->peerNonce = 0;
}

/* it can't go on: a failure, or the joining game refused (a host waits for another) */
int ssNetFailed(void) {
    return S.failed[0] != '\0' || (!S.host && S.refused[0] != '\0');
}

/* why it can't go on (English): refused, failed, or the relay's last refusal; "" none */
const char* ssNetNote(void) {
    /* (the host's refusal of one game is shown a while, and goes when a game's let in: the host plays on) */
    const int refused = S.refused[0] != '\0' && (!S.host || ssNetMs() - S.refusedAt < 20000);
    return refused ? S.refused : S.failed[0] ? S.failed : S.relayNote;
}

const char* portStateSyncRelayBusy(void) {
    return S.on && S.room && S.busy ? PORT_SYNC_RELAY_BUSY : "";
}

/* 0.6.0: refused for another protocol, the lowest version that plays with the newer game (1), and whether that
   is this game's update to make; 0 when not refused so, or the other game didn't say */
int portStateSyncRefusedLowest(char* out, size_t size, int* mineOlder) {
    const char *theirs, *mine;
    if (!portStateSyncRefusedBuilds(&theirs, &mine) || S.refusedLowest[0] == '\0') {
        return 0;
    }
    snprintf(out, size, "%s", S.refusedLowest);
    *mineOlder = S.refusedMineOlder;
    return 1;
}

int portStateSyncRefusedBuilds(const char** theirs, const char** mine) {
    const char* note = ssNetNote();
    if (note != S.refused || S.refusedBuild[0] == '\0' ||
        (strcmp(note, kFriendNewer) != 0 && strcmp(note, kFriendOlder) != 0)) {
        return 0;
    }
    *theirs = S.refusedBuild;
    *mine = buildName();
    return 1;
}

/* the direct way's wait before what isn't acknowledged goes again (the only timer resends: a stream's
   aren't, keepUp): the measured round trip's (port/online_ice.h portIceRtoMs: 1.25 x smoothed + 4 x its
   variance, 200 ms to 2 s) */
static unsigned long long resendAfterMs(const Peer* P) {
    return (unsigned long long)portIceRtoMs(linkOf(P));
}

/* a room's keep-alive wait on that link: ROOM_KEEPALIVE_MS; a light one's doubling with each in a row, up to
   LIGHT_KEEPALIVE_MAX_MS */
static unsigned long long keepAliveMs(const Peer* P) {
    unsigned long long ms = ROOM_KEEPALIVE_MS;
    int k;
    if (!P->light) {
        return ms;
    }
    for (k = 0; k < P->keepSteps && ms < LIGHT_KEEPALIVE_MAX_MS; k++) {
        ms *= 2;
    }
    return ms < LIGHT_KEEPALIVE_MAX_MS ? ms : LIGHT_KEEPALIVE_MAX_MS;
}

/* one connection's upkeep: quiet too long, no hello, the ping, the acknowledgement, resends */
static void keepUp(Peer* P, unsigned long long now) {
    /* (a player who said they stepped away is quiet on purpose, their game held by their phone: their link
       stays as long as it does, and their place with it) */
    if (now - P->lastRx > (unsigned long long)portNetFaultsQuietMs(QUIET_MS) && P->awayUntil <= now) {
        dropConn(P, "quiet");
        return;
    }
    if (!P->helloIn) {
        if (now - P->connectedAt > 5000) {
            dropConn(P, "no hello");
        }
        return;
    }
    if (!S.room && now - P->lastPing > PING_MS) {
        const uint32_t t[2] = {(uint32_t)now, 0};
        P->lastPing = now;
        put(P, SS_MSG_PING, t, sizeof(t), 1);
    }
    if (S.room && P->outLen == 0 && now - P->flushMs > keepAliveMs(P) && now - P->lastPing > keepAliveMs(P)) {
        /* (a room's pings ride the batches, flushDue; nothing at all for a while: one on its own, so the
           other game never takes the link for a quiet one; a light link's, idle, each one later) */
        const uint32_t t[2] = {(uint32_t)now, 0};
        P->lastPing = now;
        if (P->light && P->keepSteps < 8) {
            P->keepSteps++;
        }
        put(P, SS_MSG_PING, t, sizeof(t), 1);
    }
    /* the acknowledgement: when it changed, and again now and then (it may be lost; in a room, with a batch
       going anyway) */
    if (peerUp(P) && (P->rxExpect != P->ackSent ||
                      (S.room ? P->ackAt == 0 || ((P->outLen > 0 || portIcePending(linkOf(P))) &&
                                                   now - P->ackAt > ROOM_ACK_REFRESH_MS)
                              : now - P->ackAt > 200))) {
        /* (protocol 4: u32 the next wanted, u32 flags (ACK_GAP), u32 the held ones' mask: holdMask) */
        const uint32_t a[3] = {P->rxExpect, P->gapSeen ? (uint32_t)ACK_GAP : 0u, holdMask(P)};
        P->ackSent = P->rxExpect;
        P->ackAt = now;
        P->gapSeen = 0;
        put(P, SS_MSG_ACK, a, sizeof(a), 1);
    }
    /* a resume's backlog: a few more each pump */
    if (peerUp(P) && P->resendNext != P->txNext) {
        P->resendNext = resendFrom(P, P->resendNext, RESUME_PER_PUMP);
    }
    /* resends on a timer: only on the direct way (UDP loses packets): the measured round trip's wait
       (resendAfterMs). On a stream, the tail: the oldest not acknowledged long after it went (TAIL_MS, or
       four round trips; a light link's plus its acknowledgement's own wait, LIGHT_ACK_FRAMES, which TAIL_MS
       barely covered), while the other side's words still come (a live stream: only a gap with nothing
       after it to show it, tests' drops), everything from it again (not while a resume's backlog goes;
       resendFrom stops while much is on its way, and skips what the other side holds). No timer otherwise:
       see GAP_RESEND_MS */
    if (peerUp(P) && P->txBase != P->txNext && P->resendNext == P->txNext &&
        (S.room && portIceUp(linkOf(P))
             ? now - P->lastResend > resendAfterMs(P)
             : !P->tailAtFlush && P->lastRx > P->lastResend &&
                   now - P->lastResend > (unsigned long long)(P->rtt * 4 > TAIL_MS ? P->rtt * 4 : TAIL_MS) +
                                             (P->light ? LIGHT_ACK_FRAMES * FRAME_MS : 0))) {
        P->lastResend = now;
        resendFrom(P, P->txBase, 256);
    }
}

/* ---- coming back: the system's network news, the app's background, a session resumed ---- */

/* The system's word that the network changed (another Wi-Fi, Wi-Fi to cellular, the connection lost or
 * back): a count, one more each time. Android: TtydActivity's default network callback
 * (android_pc.c); Apple: Network.framework's path monitor (port/apple/netpath_apple.m); elsewhere none
 * (the desktop's network rarely changes under a game: the quiet time covers it). */
#if defined(__ANDROID__) && defined(TTYD_BACKEND_AURORA)
unsigned portAndroidNetChanges(void);
static unsigned osNetChanges(void) {
    return portAndroidNetChanges();
}
#elif defined(__APPLE__) && defined(TTYD_BACKEND_AURORA)
unsigned portAppleNetChanges(void);
static unsigned osNetChanges(void) {
    return portAppleNetChanges();
}
#else
static unsigned osNetChanges(void) {
    return 0;
}
#endif

/* the connections made again at once (the old ones may be dead without a word: a new network, a phone
   back from the background), each with what keeps this game's place: the ticket, the session id */
static void reconnectNow(const char* why) {
    int i;
    if (S.room) {
        if (S.wsOpen) {
            pipeDrop();
        } else if (S.wsTried) {
            pipe_()->close(); /* (a try under way: from the start again, on the new network) */
        }
        S.retryNow = 1;
        ssLog("net: %s: the relay asked again at once", why);
        return;
    }
    for (i = 0; i < MAX_PEERS; i++) {
        if (S.peer[i].conn != BAD_SOCKET) {
            dropConn(&S.peer[i], why);
        }
    }
    if (S.pending != BAD_SOCKET) {
        closeSocket(S.pending);
        S.pending = BAD_SOCKET;
    }
    if (S.host && S.listen != BAD_SOCKET) {
        closeSocket(S.listen); /* (listened for again at once, on the new network's address) */
        S.listen = BAD_SOCKET;
    }
    S.lastTry = S.listenAt = 0;
    ssLog("net: %s: connecting again at once", why);
}

/* each pump: the system's network news (a look every quarter second; $TTYD_NET_FAULTS's netchange_at too) */
static void netNewsFrame(unsigned frame, unsigned long long now) {
    unsigned n;
    const unsigned fake = portNetFaultsOn() ? portNetFaultsNetChanges(frame) : 0;
    if (S.netKnown && fake == 0 && now - S.netLookAt < 250) {
        return;
    }
    S.netLookAt = now;
    n = osNetChanges() + fake;
    if (!S.netKnown) {
        S.netKnown = 1; /* (the network as the session began) */
        S.netSeen = n;
        return;
    }
    if (n != S.netSeen) {
        S.netSeen = n;
        reconnectNow("the system says the network changed");
    }
}

/* what's waiting to go, out now, waiting at most ms for it to leave this computer (a phone about to be held
   in the background: its "stepped away" must get there first) */
static void flushNow(int ms) {
    const unsigned long long until = ssNetMs() + (unsigned long long)ms;
    int i, waiting;
    if (S.blackout) {
        return;
    }
    portNetFaultsPoll(ssNetMs(), faultsWrite); /* (a test's held messages whose time came) */
    if (S.room) {
        flushOut();
        while (S.wsOpen && pipe_()->backlog() > 0 && ssNetMs() < until) {
            sleepMs(2);
        }
        return;
    }
    do {
        waiting = 0;
        for (i = 0; i < MAX_PEERS; i++) {
            if (S.peer[i].conn != BAD_SOCKET && qWaiting(&S.peer[i]) > 0 && flushQueue(&S.peer[i])) {
                waiting |= qWaiting(&S.peer[i]) > 0;
            }
        }
        if (waiting) {
            sleepMs(2);
        }
    } while (waiting && ssNetMs() < until);
}

void ssNetBackground(int bg, int closeConns) {
    const unsigned long long now = ssNetMs();
    int i;
    if (!S.on) {
        return;
    }
    if (bg) {
        if (S.bgAt == 0) {
            S.bgAt = now | 1;
        }
        flushNow(100);
        if (closeConns && !S.suspended) {
            /* (iOS: the system takes the sockets of a suspended app without a word; closed cleanly now, the
               others are told at once, and this game's place stays its: the relay's ticket, its session id) */
            S.suspended = 1;
            ssLog("net: the app goes to the background: its connections closed, its place kept");
            if (S.room) {
                if (S.wsOpen) {
                    pipeDrop();
                } else if (S.wsTried) {
                    pipe_()->close();
                }
            } else {
                for (i = 0; i < MAX_PEERS; i++) {
                    if (S.peer[i].conn != BAD_SOCKET) {
                        dropConn(&S.peer[i], "this app went to the background");
                    }
                }
                if (S.listen != BAD_SOCKET) {
                    closeSocket(S.listen);
                    S.listen = BAD_SOCKET;
                }
            }
        }
        return;
    }
    {
        const unsigned long long away = S.bgAt != 0 && now > S.bgAt ? now - S.bgAt : 0;
        const int closed = S.suspended;
        S.bgAt = 0;
        S.suspended = 0;
        /* (nothing was read meanwhile: what came waits in the buffers, never a quiet the others caused) */
        for (i = 0; i < MAX_PEERS; i++) {
            S.peer[i].lastRx = now;
        }
        S.pipeRx = now;
        if (S.handHold) {
            /* (a host hand-off under way: its place may be the new host's now; the game side looks first) */
            ssLog("net: back from the background after %llu ms during a hand-off: nothing opened again yet", away);
        } else if (closed || away > QUIET_MS) {
            /* (long enough that the others may have let the old connection go, or this one's closed:
               connected again now, not after a quiet or a backoff) */
            char why[64];
            snprintf(why, sizeof(why), "back from the background after %llu s", away / 1000ull);
            reconnectNow(why);
        } else {
            ssLog("net: back from the background after %llu ms: the connections kept", away);
        }
    }
}

void ssNetPeerAway(int player, int seconds) {
    Peer* P = S.on ? peerOf(player) : NULL;
    if (P == NULL) {
        return;
    }
    P->awayUntil = seconds > 0 ? ssNetMs() + (unsigned long long)seconds * 1000ull : 0;
    if (seconds <= 0) {
        P->lastRx = ssNetMs(); /* (back: its quiet counts from now) */
    }
}

/* this game's own way to the others is down now (a room: the relay's connection; a guest by address: its
   connection to the host): it's reconnecting, the others aren't gone */
int ssNetSelfDown(void) {
    if (!S.on) {
        return 0;
    }
    if (S.room) {
        return !S.wsOpen;
    }
    return !S.host && RP->conn == BAD_SOCKET;
}

void ssNetResumeSet(uint64_t nonce, const char* ticket, int asPeer, const uint64_t* peers) {
    int i;
    memset(&sResume, 0, sizeof(sResume));
    sResume.set = 1;
    sResume.nonce = nonce;
    snprintf(sResume.ticket, sizeof(sResume.ticket), "%s", ticket != NULL ? ticket : "");
    sResume.asPeer = asPeer;
    for (i = 0; peers != NULL && i < MAX_PEERS; i++) {
        sResume.peers[i] = peers[i];
    }
}

void ssNetHandoffHold(int on) {
    if (!S.on || S.handHold == (on != 0)) {
        return;
    }
    S.handHold = on != 0;
    if (!on && S.handClosed) {
        S.retryNow = 1; /* (closed meanwhile: in again at once, as after a drop) */
    }
    S.handClosed = 0;
    ssLog("net: the hand-off %s", on ? "holds the relay's connection: never opened again by itself"
                                     : "lets the relay's connection go back to its own ways");
}

/* how often the relay put another game in this game's place by its ticket ("Replaced") outside a hand-off's hold:
   a host that took the room (a hand-off, succession) and sees it has its old host back in that place */
unsigned ssNetReplaced(void) {
    return sReplaced;
}

int ssNetHandoffClosed(void) {
    return S.on && S.handHold ? S.handClosed : 0;
}

int ssNetResumeInfo(SsNetResume* r) {
    int i;
    memset(r, 0, sizeof(*r));
    if (!S.on) {
        return 0;
    }
    r->host = S.host;
    r->room = S.room;
    r->port = S.port;
    r->nonce = S.nonce;
    r->asPeer = S.asPeer;
    snprintf(r->where, sizeof(r->where), "%s", S.room ? S.code : S.address);
    snprintf(r->ticket, sizeof(r->ticket), "%s", S.ticket);
    for (i = 0; S.host && i < MAX_PEERS; i++) {
        r->peers[i] = S.peer[i].used ? S.peer[i].peerNonce : 0;
    }
    return 1;
}

/* tests (the input step "online stall MS"): this game stands still that long at a step of its script, nothing read
   or sent, as a loaded machine's game held up ($TTYD_SYNC_STALL_AT's, at a step instead of a fixed frame) */
void portStateSyncTestStall(int ms) {
    if (ms <= 0 || ms > 60000) {
        return;
    }
    ssLog("test: this game stands still %d ms", ms);
    sleepMs(ms);
}

static int sPolling;        /* ssNetPoll's pump: no batch flushed */
static unsigned sFlushFrame; /* the frame a room's batch last went (ssNetFrameEnd) */

void ssNetPump(unsigned frame) {
    unsigned long long now = ssNetMs();
    int i, any = 0;
    if (frame != 0xFFFFFFFFu) {
        S.frame = frame; /* (a battle's wait pumps with no frame) */
    }
    if (!S.on || (frame != 0xFFFFFFFFu && frame < S.startAt)) {
        return;
    }
    {
        /* (tests: $TTYD_SYNC_STALL_AT=<frame>:<ms>: this game stands still that long there, nothing read
           or sent, as a game hung or held in a debugger; $TTYD_SYNC_HITCH_MS=<ms>: a pump that long after
           the one before it is logged, as this game frozen meanwhile: another's stall must never do that) */
        static int sRead, sStallAt = -1, sStallMs, sHitchMs;
        static unsigned long long sLast;
        if (!sRead) {
            const char* v = getenv("TTYD_SYNC_STALL_AT");
            sRead = 1;
            if (v != NULL && strchr(v, ':') != NULL) {
                sStallAt = (int)strtol(v, NULL, 10);
                sStallMs = (int)strtol(strchr(v, ':') + 1, NULL, 10);
            }
            v = getenv("TTYD_SYNC_HITCH_MS");
            sHitchMs = v != NULL ? (int)strtol(v, NULL, 10) : 0;
        }
        if (sHitchMs > 0 && sLast != 0 && now - sLast > (unsigned long long)sHitchMs) {
            ssLog("test: a frame took %llu ms", now - sLast);
        }
        if (frame != 0xFFFFFFFFu && (int)frame == sStallAt && sStallMs > 0) {
            ssLog("test: this game stands still %d ms", sStallMs);
            sleepMs(sStallMs);
            now = ssNetMs();
        }
        /* this game's own stall (a first room's pipelines built in one frame: 16 s on a PC, a fresh install with
           the remake look) is no time the host took to answer: the key round's wait leaves it out, so an answer
           that came meanwhile is read before the wait is judged. Before, a joining game woke from its stall, found
           its key round 24 s old and went into the room again with the host's answer unread: two guests stalled
           together came back in either order and took each other's seats (reg070rr2 mp_online_colours_3p:
           player 3 on Goombella, player 2 on Flurrie, each in the right colours for the wrong seat) */
        if (sLast != 0 && now - sLast > 1000ull && S.room && RP->pakeSent && !RP->keyed) {
            RP->pakeAt += now - sLast;
            if (RP->pakeAt > now) {
                RP->pakeAt = now;
            }
        }
        sLast = now;
    }
    {
        /* (tests: offline a while, the connections kept down; a wait's pumps keep the last frame's word) */
        static int sOffline;
        if (frame != 0xFFFFFFFFu) {
            sOffline = portNetFaultsOffline(frame, ssNetMs());
        }
        if (sOffline) {
            if (S.room) {
                pipeDrop();
            } else {
                for (i = 0; i < MAX_PEERS; i++) {
                    if (S.peer[i].used && linkUp(&S.peer[i])) {
                        dropConn(&S.peer[i], "faults");
                    }
                }
            }
            return;
        }
    }
    if (S.suspended) {
        return; /* (the app in the background, its connections closed: nothing tried until it's back) */
    }
    {
        /* (tests: blackout_ms, nothing read or sent while the connections stay; after it, what waited is read
           as anything late is, never taken for a quiet the other side caused) */
        const int black = portNetFaultsOn() && frame != 0xFFFFFFFFu ? portNetFaultsBlackout(frame, now) : S.blackout;
        if (S.blackout && !black) {
            S.blackout = 0;
            for (i = 0; i < MAX_PEERS; i++) {
                S.peer[i].lastRx = now;
            }
            S.pipeRx = now;
        }
        S.blackout = black;
        if (black) {
            return;
        }
    }
    netNewsFrame(frame, now);
    if (S.room && !S.host && S.wsOpen && RP->pakeSent && !RP->keyed && now - RP->pakeAt > KEY_WAIT_MS) {
        /* the key's round sent, no answer: one lost as the relay's connection of either side came back (its
           messages on the way are lost with it). Into the room again: the relay's "peer" starts the key afresh
           on both sides (only a joining game does it: a host's lone restart would cross the other's half-made
           one) */
        ssLog("net: no answer to the room's key in %llu s: into the room again", KEY_WAIT_MS / 1000ull);
        RP->pakeSent = 0;
        pipeDrop();
    }
    if (S.room) {
        roomPump(now);
    } else if (S.host) {
        if (S.listen == BAD_SOCKET) {
            if (S.listenAt == 0 || now - S.listenAt > 2000) {
                S.listenAt = now;
                openListen();
            }
        }
        if (S.listen != BAD_SOCKET) {
            Socket s;
            while ((s = accept(S.listen, NULL, NULL)) != BAD_SOCKET) {
                lobbyAccept(s);
            }
        }
        lobbyPump(now);
    } else {
        connectPoll();
        if (RP->conn != BAD_SOCKET && !RP->helloIn && now > RP->connectedAt && now - RP->connectedAt > 10000) {
            /* connected, and no hello in 10 s: not a game of this kind there (0.4's waits silently) */
            dropConn(RP, "no hello");
        }
        if (RP->conn == BAD_SOCKET && S.pending == BAD_SOCKET && S.refused[0] == '\0' &&
            (S.lastTry == 0 || now - S.lastTry > 1000) && now >= S.fullRetryAt) {
            S.lastTry = now;
            tryConnect();
            if (sLook.busy != NULL) {
                S.lastTry = 0; /* (the address being looked up: tried again next pump, not a second later) */
            }
        }
    }
    for (i = 0; i < MAX_PEERS; i++) {
        any |= S.peer[i].used && linkUp(&S.peer[i]);
        if (S.room && S.host && S.wsOpen) {
            /* a place held without the key (needs no link up: a squatter alone in the room is never linked,
               and waiting for a real player's link to look let it hold the guest's place without end) */
            squatCheck(&S.peer[i], ssNetMs());
        }
    }
    if (!any) {
        return;
    }
    if (frame != 0xFFFFFFFFu && portNetFaultsDisconnectAt(frame)) { /* (a wait's pumps have no frame) */
        ssLog("net: test: the connection%s dropped on purpose", S.host && !S.room ? "s" : "");
        if (S.room) {
            pipeDrop(); /* (a room's: the relay's one connection) */
            return;
        }
        for (i = 0; i < MAX_PEERS; i++) {
            if (S.peer[i].used && linkUp(&S.peer[i])) {
                dropConn(&S.peer[i], "faults");
            }
        }
        return;
    }
    portNetFaultsPoll(now, faultsWrite);
    dropFailed();
    if (S.room) {
        /* the direct connection: its packets in (before each link's quiet check), its tries */
        for (i = 0; i < MAX_PEERS; i++) {
            portIceTick(i, S.peer[i].player, S.peer[i].used && peerUp(&S.peer[i]), S.frame, ssNetMs());
        }
    }
    for (i = 0; i < MAX_PEERS; i++) {
        Peer* P = &S.peer[i];
        if (!P->used || !linkUp(P)) {
            continue;
        }
        if (!S.room) {
            if (!flushQueue(P)) { /* (what the socket didn't take last time first) */
                dropConn(P, "write failed");
                continue;
            }
            readSome(P);
        }
        if (!linkUp(P)) {
            continue;
        }
        keepUp(P, ssNetMs()); /* (after the connection's times: never before them) */
    }
    FZ_PUMP(frame);
    /* a room's batches: those due, every 3 frames (the relay counts messages) at the frame's end, after the
       frame's own messages (ssNetFrameEnd; here only when no frame's end came lately), and at once while this
       game waits for the other (not the host's poll before its controllers are read: ssNetPoll) */
    if (S.room && ((frame == 0xFFFFFFFFu && !sPolling) || (frame != 0xFFFFFFFFu && frame - sFlushFrame >= 6))) {
        flushDue();
        sFlushFrame = S.frame;
    }
    if (S.room && S.counting && frame != 0xFFFFFFFFu && frame - S.rateFrame >= 3600) {
        countLog(0); /* (a minute of play's relay messages) */
    }
}

/* the host, as the controllers are read: what came since the frame's pump (a guest's controller frames, played
   this frame rather than the next), nothing flushed */
void ssNetPoll(void) {
    sPolling = 1;
    ssNetPump(0xFFFFFFFFu);
    sPolling = 0;
}

/* the frame's end, after its messages: flush every frame on direct UDP, or every 3 frames on metered relay */
void ssNetFrameEnd(void) {
    if (S.on && S.room) {
        int direct = 0, i;
        for (i = 0; i < MAX_PEERS; i++) {
            if (peerUp(&S.peer[i]) && portIceUp(i)) {
                direct = 1;
                break;
            }
        }
        if (direct || S.frame % 3 == 0) {
            flushDue();
            sFlushFrame = S.frame;
        }
    }
}

/* the tests' pace: a plain sleep */
/* the system's randomness, as a room's code is drawn from (osRandom), for others' codes (race rooms) */
int ssNetRandom(void* out, size_t n) {
    return osRandom(out, n);
}

void ssNetSleep(int ms) {
    sleepMs(ms);
}

void ssNetWait(int ms) {
    fd_set r;
    struct timeval wait;
    Socket top = 0;
    int i, n = 0;
    if (S.room) {
        flushDue();
        sleepMs(ms);
        return;
    }
    FD_ZERO(&r);
    for (i = 0; i < MAX_PEERS; i++) {
        if (S.peer[i].conn != BAD_SOCKET) {
            FD_SET(S.peer[i].conn, &r);
            top = S.peer[i].conn > top ? S.peer[i].conn : top;
            n++;
        }
    }
    if (n == 0) {
        sleepMs(ms);
        return;
    }
    wait.tv_sec = ms / 1000;
    wait.tv_usec = (ms % 1000) * 1000;
    select((int)top + 1, &r, NULL, NULL, &wait);
}

/* the reliable messages not acknowledged yet, over every connection */
static unsigned unacked(void) {
    unsigned n = 0;
    int i;
    for (i = 0; i < MAX_PEERS; i++) {
        if (S.peer[i].used) {
            n += S.peer[i].txNext - S.peer[i].txBase;
        }
    }
    return n;
}

/* A game ending (a test's last frame): its reliable messages out before it goes. A change made in the last
 * moments of a session, a drop or two just before the end, could otherwise be lost with the program: the
 * reliable layer resends until acknowledged, but only while the program runs. Pumps (receiving, acknowledging,
 * resending, reconnecting) until every message is acknowledged and nothing has come for a short while, at
 * most ms. */
void ssNetDrain(int ms) {
    const unsigned long long start = ssNetMs();
    unsigned long long quietSince = start;
    unsigned gotBefore = 0;
    int i;
    if (!S.on) {
        return;
    }
    sDrain = 1; /* (every batch at once: the end's acknowledgements never wait for a pace) */
    while (ssNetMs() - start < (unsigned long long)ms) {
        unsigned got = 0;
        ssNetPump(0xFFFFFFFFu);
        for (i = 0; i < MAX_PEERS; i++) {
            got += S.peer[i].rxExpect; /* (reliable ones taken: pings and places don't count) */
        }
        if (got != gotBefore) {
            gotBefore = got;
            quietSince = ssNetMs();
        }
        /* (everything of ours acknowledged, and the others quiet for half a second: theirs are in too) */
        if (unacked() == 0 && ssNetMs() - quietSince > 500 && ssNetMs() - start > 600) {
            break;
        }
        ssNetWait(5);
    }
    sDrain = 0;
    ssLog("net: at the end, %u reliable messages not acknowledged after %llu ms", unacked(), ssNetMs() - start);
}

const char* portStateSyncRefused(void) {
    return S.refused;
}

const char* ssNetSummary(void) {
    unsigned sent = 0, got = 0, resent = 0, dupes = 0, gaps = 0, reconnects = 0, unacked = 0;
    char players[32] = "";
    size_t k = 0;
    int i;
    for (i = 0; i < MAX_PEERS; i++) {
        const Peer* P = &S.peer[i];
        if (!P->used) {
            continue;
        }
        sent += P->sent;
        got += P->got;
        resent += P->resent;
        dupes += P->dupes;
        gaps += P->gaps;
        reconnects += P->reconnects;
        unacked += P->txNext - P->txBase;
        if (peerUp(P) && k + 3 < sizeof(players)) {
            k += (size_t)snprintf(players + k, sizeof(players) - k, "%s%d", k ? "," : "", P->player);
        }
    }
    snprintf(S.summary, sizeof(S.summary),
             "me %d with %s | sent %u got %u resent %u dupes %u gaps %u reconnects %u unacked %u faults: %s",
             ssNetMe(), k ? players : "-", sent, got, resent, dupes, gaps, reconnects, unacked,
             portNetFaultsOn() ? portNetFaultsSummary() : "off");
    return S.summary;
}

/* every message's size, the same in every build (port/statesync.h WIRE_SIZE) */
WIRE_SIZE(Hello, 592);

#include "statesync_fuzz_pc.inc"
