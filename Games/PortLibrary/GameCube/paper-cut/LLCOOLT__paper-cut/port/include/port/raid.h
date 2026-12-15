#ifndef PORT_RAID_H
#define PORT_RAID_H

/* The raid boss (port/src/aurora/raid_aurora.c, docs/RAID.md): one of the
 * game's bosses, scaled up for a full party (two to four players: online,
 * local controllers, Brothers mode's Luigi), in four phases that borrow
 * other bosses' attacks and need everyone's Superguards and the duo moves.
 * One boss a week, the same for everyone: the week (Monday to Sunday, UTC)
 * names the boss and the bosses whose attacks its phases borrow, so it needs
 * no network. The relay keeps each week's clears (port/relay/src/index.js,
 * /raid/<WEEK>), and says which boss its week has.
 *
 * Lockstep: everything that changes play comes from the game's own state
 * (the file, the party, the players present as played) and the week, which
 * online is read from the game clock (the host's start: the same in every
 * game of a session), offline from the date; its timers count frames. Draw
 * and board code only read. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_RAID_PHASES 4
#define PORT_RAID_NAMES 4

/* the bosses of the rotation, and the attacks phases can borrow */
int portRaidBossCount(void);
const char* portRaidBossName(int boss);  /* English */
int portRaidBorrowCount(void);
const char* portRaidBorrowName(int borrow); /* English: "Gloomtail's poison breath" */

/* The week now: weeks since the Monday 1969-12-29, UTC (online and in
 * replays from the game clock, so the host's). */
int portRaidWeek(void);
/* That week's Monday, "YYYY-MM-DD". */
void portRaidWeekText(int week, char* out, int size);
/* A week's raid: its boss, and the two attacks its phases borrow. */
int portRaidOfWeek(int week, int* borrowA, int* borrowB);
/* The raid HP of a week's boss for a party of players (2 to 4). */
int portRaidHp(int boss, int players);

/* Starts this week's raid once Mario is free in the field (the Start menu's
 * forms, in the game's frame: the same in every game online); 0 and why when
 * it can't now. */
int portRaidStart(const char** why);
/* The same with a past week's boss (boss: 0 to portRaidBossCount() - 1; this week's: as portRaidStart): its
 * latest week up to this one, so a refight counts for "Every Boss in Turn" and the Raid rank as that week's did.
 * Not online (a lobby plays the week's boss); 0 and why. */
int portRaidStartBoss(int boss, const char** why);
/* why portRaidStart would refuse now (English), or NULL; no side effects */
const char* portRaidRefusal(void);
/* The same from the settings page's thread (not online: one player's button). */
void portRaidAsk(void);
/* That ask's answer once the game's frame has tried it: why it was refused (English), or NULL (begun, or not
   tried yet); a new ask clears it. The page shows it: a refusal is never only a log line. */
const char* portRaidAskRefusal(void);
/* A raid runs (its map, its fight). */
int portRaidActive(void);

typedef struct PortRaidStatus {
    int active;          /* a raid runs */
    int inFight;         /* its battle is on */
    int week, boss, borrowA, borrowB, players;
    int phase;           /* 1 to PORT_RAID_PHASES */
    int hp, maxHp;       /* the boss's */
    int line;            /* the HP its phase ends at (0 the last) */
    int gateOpen;        /* the phase's condition is met (the shell broken, the fury stopped) */
    int shellHits;       /* phase 2 without duo moves: hits on the shell so far, of shellNeeded */
    int shellNeeded;
    int guards, guardsNeeded; /* phase 3: the heroes who Superguarded, of those standing */
    unsigned frames;     /* the fight's, counted */
    int turns;
    /* Raid 2.0, "Showdown" (the Lab raid_v2, latched as the raid starts): three acts
       (phase 1..3) with no gates, a cue each turn, the applause meter */
    int v2;
    int cue;             /* PORT_RAID_CUE_*: the boss's next attack, shown on its box */
    int applause, applauseNeed; /* the meter: Stylish, guards, Superguards and duo moves fill it */
    int ovation;         /* a standing ovation now: the boss dazed */
    int ovations;        /* how many this fight */
    int stylish, superguards; /* this fight's, for the results */
    int par;             /* the turns a rave review needs */
    int restless;        /* the final curtain: what each boss hit has added (0: not yet) */
} PortRaidStatus;

/* Raid 2.0's acts and cues */
#define PORT_RAID_ACTS 3
#define PORT_RAID_CUE_NONE 0
#define PORT_RAID_CUE_HEAVY 1   /* +2 attack: Superguard it */
#define PORT_RAID_CUE_BORROW_A 2 /* the week's first borrowed attack: Guard it */
#define PORT_RAID_CUE_BORROW_B 3 /* the second */
#define PORT_RAID_CUE_PIERCE 4  /* pierces defence */
#define PORT_RAID_CUE_WINDED 5  /* its hits do 1 less: a calm turn */
#define PORT_RAID_CUE_COMBO 6   /* both borrowed attacks at once (the finale) */
/* the Lab raid_v2 is on now (the next raid is a Showdown) */
int portRaidV2On(void);
/* a week's boss's raid HP for players (1 to 4) as Raid 2.0 has it */
int portRaidHpV2(int boss, int players);
/* Raid 2.0's par (turns for three stars) */
int portRaidParV2(void);
/* stars (0..3) for a won Showdown in turns */
int portRaidStarsV2(int turns, int par);

/* Showdown's lobbies: online is the main way to play. A lobby is a room of online play's (state sync, the
 * relay's rooms: up to four players, watchers, the room passed on when its host leaves), listed for anyone
 * under this week's tag (portStateSyncListTag "-raid<WEEK>": the relay's /rooms keeps it apart from the plain
 * room list, so today's relay needs nothing new), or friends only (not listed: friends join by its code from
 * the Multiplayer tab). The host's game starts the raid when four are in, when the host says, or when the
 * lobby's clock runs out (with whoever is there: alone it is a solo raid). Everything here runs in the game's
 * frame (the Start menu's forms call it). */
#define PORT_RAID_LOBBY_SECONDS 90
enum {
    PORT_RAID_LOBBY_OFF,
    PORT_RAID_LOBBY_SEARCHING, /* quick join: the week's lobbies asked for */
    PORT_RAID_LOBBY_OPEN,      /* in a lobby, the raid not begun yet */
    PORT_RAID_LOBBY_PLAYING,   /* its raid on */
    PORT_RAID_LOBBY_DONE,      /* its raid over: the host may start another */
};
typedef struct PortRaidLobby {
    int state;       /* PORT_RAID_LOBBY_* */
    int host;        /* this game hosts it (or took it on) */
    int listed;      /* open to anyone (else friends only) */
    int watch;       /* this game watches */
    int players;     /* in it now, this one too */
    int secondsLeft; /* the host's clock to the start (-1: no clock: the guest's, after a raid) */
    char code[16];   /* the room's code as shown */
} PortRaidLobby;
const PortRaidLobby* portRaidLobby(void);
/* host this week's lobby, listed (anyone) or friends only; 0 and why (English) when it can't */
int portRaidLobbyOpen(int listed, const char** why);
/* quick join: the week's open lobbies asked for, the first with a place joined (watch: to watch one); none
   open: a listed lobby of this player's own opens instead (watching: nothing to watch, said). 0 and why. */
int portRaidLobbyQuick(int watch, const char** why);
/* The raid board (the Start menu's Raid boss form, and the hubs: its count over the picture in a hub): this
 * week's open lobbies as the relay lists them. Refresh asks again (once: it is never polled, every ask is a
 * request of the relay's day); Count -1 before any answer this week. Join: one of them (watch: as a spectator).
 * A step taken in a hub leaves the hub first (one relay connection at a time). */
#define PORT_RAID_BOARD_MAX 8
typedef struct PortRaidBoardEntry {
    char code[16];
    char name[32]; /* the host's (UTF-8) */
    int players, max;
} PortRaidBoardEntry;
int portRaidBoardRefresh(const char** why);
int portRaidBoardCount(void);
const PortRaidBoardEntry* portRaidBoardAt(int i);
int portRaidLobbyJoin(const char* code, int watch, const char** why);
/* the host: start now (with whoever is in) */
void portRaidLobbyStartNow(void);
void portRaidLobbyLeave(void);
/* why the last lobby step failed or stopped (English), "" none; a new step clears it */
const char* portRaidLobbyNote(void);
/* raid.cpp (Aurora): the week's lobby list fetched off the game's thread (https); Fetched: 1 the text is in
   out, -1 it failed, 0 not yet */
void portRaidLobbyFetch(const char* version);
int portRaidLobbyFetched(char* out, int cap);
const PortRaidStatus* portRaidStatus(void);

/* The last raid that ended this run: 1 won, 2 lost or fled (0: none yet); its
 * week, boss, frames, turns and players; and the names of its players
 * (online: the session's; else ""), for the board. */
typedef struct PortRaidResult {
    int result;
    int week, boss, players, turns;
    int phase; /* the phase it ended in */
    unsigned frames;
    unsigned serial; /* counts up with each result */
    char names[PORT_RAID_NAMES][32];
    /* Raid 2.0 */
    int v2;
    int stars;       /* 0..3 (0: lost) */
    int ovations, stylish, superguards;
    int coins;       /* paid out after */
    int starPiece;   /* the week's first win paid a Star Piece */
    int par;
} PortRaidResult;
const PortRaidResult* portRaidLast(void);

/* Once at start (modes_aurora.c's portModesRegisterMaps): the maps and hooks. */
void portRaidInit(void);

#ifdef __cplusplus
}
#endif

#endif
