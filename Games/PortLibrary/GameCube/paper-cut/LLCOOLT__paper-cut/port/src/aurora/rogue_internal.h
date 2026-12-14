/* The roguelike's own files' shared parts (port/src/aurora/rogue_*.c; port/include/port/rogue.h, docs/ROGUELIKE.md) */
#ifndef ROGUE_INTERNAL_H
#define ROGUE_INTERNAL_H

#include "port/rogue.h"
#include "mario/mario_pouch.h"
#include "rogue_meta.h" /* R5-R7, R12: shops, events, partners, the profile, PM64 floors */

/* a reward of the draft */
enum { PICK_ITEM, PICK_BADGE, PICK_PARTNER, PICK_UPGRADE };
enum {
    UPGRADE_HP,     /* +5 max HP */
    UPGRADE_FP,     /* +5 max FP */
    UPGRADE_BP,     /* +3 BP */
    UPGRADE_BOOTS,  /* the next boots */
    UPGRADE_HAMMER, /* the next hammer */
    UPGRADE_RANK,   /* a partner's rank (id: the partner) */
};
#define UPGRADE_ID(kind, partner) ((kind) | ((partner) << 4))

/* A window of the run's (the draft, a shop, an event) takes no keys, clicks or taps for its first frames, while it
   opens: an A mashed through a battle's end took the reward under the cursor unseen (r49: floor 3's draft taken
   on its first frame) */
#define ROGUE_OPEN_GUARD 12

typedef struct RoguePick {
    short kind; /* PICK_* */
    short id;   /* the item or badge, the partner (PartyId), the upgrade (UPGRADE_ID) */
} RoguePick;

/* The run as kept in roguelike_run.bin (rogue_save_aurora.c): written after each floor's pick, read to continue */
#define ROGUE_SAVE_MAGIC 0x52474C31u /* "RGL1" */
#define ROGUE_SAVE_VERSION 4 /* (4: the tour's route, the encore) */
typedef struct RogueSave {
    unsigned magic, version, size; /* size: sizeof(RogueSave) (another build's layout is refused) */
    unsigned seed;
    int difficulty, floors;
    int next;                      /* the floor to play next */
    int pickCount;
    RoguePick picks[ROGUE_MAX_PICKS];
    unsigned long long ms;         /* time played so far */
    PouchData pouch;               /* the run's pouch */
    RogueMetaRun meta;             /* the shops, events, PM64 floors, revives (rogue_meta.h) */
} RogueSave;

/* rogue_save_aurora.c */
void rogueSaveInit(void); /* the history's lock, at start */
int rogueSaveWrite(const RogueSave* s);
int rogueSaveRead(RogueSave* s); /* 1: a valid one */
void rogueSaveRemove(void);
/* a run that ended added to the history, with what only the file keeps: the cause's message tag and the picks */
void rogueHistoryWrite(const PortRogueRun* r, const char* causeTag, const RoguePick* picks, int pickCount);

/* rogue_draft_aurora.c: the pick of one of three, over the room, on the game's frame */
void rogueDraftOpen(unsigned seed, int floor, int floors, int difficulty, int wantPartner);
int rogueDraftUp(void);       /* shown, waiting for a pick */
void rogueDraftClose(void);   /* taken down unpicked (the run ended) */
void rogueDraftFrame(void);   /* each frame: input and drawing */
/* tests: pick i's middle (-1 the last) as the pointer test reads it (2D units); 0 when none is up */
int rogueDraftChoiceAt(int i, float* gx, float* gy);
/* the pick just taken (once, then cleared): 1 and it in out */
int rogueDraftTaken(RoguePick* out);
/* gives a pick to the run's pouch (also for a continued run's log: never, the pouch is kept whole) */
void rogueGive(const RoguePick* p);
/* the name of a pick, in the game's encoding (a short line), into out */
void roguePickName(const RoguePick* p, char* out, int size);

/* rogue_end_aurora.c: the curtain call (the run's end, once Mario is back in the field) */
void rogueEndAsk(void); /* a run ended: the results screen posted, shown once the field is back */
/* (rogue_aurora.c) a floor's own time this sitting (0: not timed), the picks the run took */
unsigned long long rogueFloorSplit(int floor);
int portRogueRunPicks(void);

/* rogue_chapters_aurora.c: R3, the chapter areas */
void rogueAreasInit(void); /* the rooms' maps, at start */
/* the plan (each floor in order from 1): floor f (its kind and depth, the Pit's set 0-9) made one of a chapter's
   stretches: 1 and its first room's map, its boss's battle and its name for the log */
int rogueAreaPlan(unsigned seed, int f, int floors, int kind, int depth, const char** map, int* battle,
                  const char** name);
/* an area floor begun: its first room and the way in (NULL: not an area floor) */
const char* rogueAreaEnter(int floor, const char** bero);
/* an area floor's boss's map (the run's boss floor map) */
const char* rogueAreaBossMap(int floor);
/* a map of the areas' rooms */
int rogueAreaMap(const char* map);

/* the draft online (rogue_draft_aurora.c, its end; rogue_net_aurora.c) */
#define ROGUE_DRAFT_MAX 4 /* (3, or 4 with the unlock: the draft's CHOICES_MAX) */
/* the draft up here: its choices, and how many (0: none up) */
int rogueDraftShown(RoguePick out[ROGUE_DRAFT_MAX], int* cursor, int* floor);
void rogueDraftTakeRemote(int i); /* Mario's player's pick from another game */
/* a co-op guest: the host's draft (count choices) shown here (up 0: taken down; in NULL: only the cursor and
   floor) */
void rogueDraftMirror(const RoguePick* in, int count, int floor, int cursor, int up);
int rogueDraftMirrorFrame(void); /* each frame while mirrored: drawn; a click or tap's pick, or -1 */
/* With three or four players the picks take turns (docs/ROGUELIKE.md): the controller port (0-3) whose player picks
   the draft up now (0: Mario's); a co-op guest's mirror: that seat's (1-4) player picks (mine: this guest, whose own
   controller then moves the cursor and picks too) */
int rogueDraftPicker(void);
void rogueDraftMirrorPicker(int seat, int mine);

/* rogue_net_aurora.c: seeds, the daily run and online runs */
void rogueNetInit(void);
const char* rogueNetRefusal(void); /* online or in a replay: why a run can't start here, or NULL */
int rogueNetTakeStart(unsigned* seed, int* difficulty, int* floors); /* the start's own parameters (kept as given) */
int rogueNetLending(void);         /* a co-op guest's mirror: PORT_LEND_* */
int rogueNetPlain(void); /* the run starting is one everyone plays the same (today's, versus, race): no unlocks */

#endif
