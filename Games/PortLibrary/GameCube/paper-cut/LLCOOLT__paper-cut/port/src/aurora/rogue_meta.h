/* The roguelike's later pieces (docs/ROGUELIKE.md): R5 shops and events (rogue_shop_aurora.c), R6 partners in the
 * run and R12 Paper Mario 64 floors (rogue_pm64_aurora.c), R7 the run profile and its unlocks
 * (rogue_meta_aurora.c). The run itself (rogue_aurora.c) and the draft (rogue_draft_aurora.c) call the hooks below,
 * a line each; the rest stays in these files. */
#ifndef ROGUE_META_H
#define ROGUE_META_H

#include "port/rogue.h"
#include "port/rogue_meta.h"
#include "port/date_seed.h"

struct RoguePick;
struct NpcEntry;

/* a pick of the later pieces' own (RoguePick.kind; the draft's are 0-3) */
enum { PICK_PM64 = 8 }; /* a Paper Mario 64 partner (id: 1 Goombario .. 8 Bow), in its TTYD host's place */
#define PICK_META_MIN 8

/* the events (an event floor's) */
enum {
    EVENT_FOUNTAIN, /* a heal fountain */
    EVENT_GAMBLE,   /* a bet: double or nothing */
    EVENT_SELLER,   /* a travelling merchant's one rare ware, dear */
    EVENT_TROUBLE,  /* someone's Trouble: an item (or coins) for a badge */
    EVENT_CURSED,   /* a cursed chest: a strong badge and a curse */
    EVENT_PARTNER,  /* a partner asks to join (or one trains) */
    EVENT_DOJO,     /* (unlock: new events) a partner's next rank for coins */
    EVENT_BARGAIN,  /* (unlock: new events) an item swapped for a better one */
    EVENTS
};
#define EVENT_INN EVENTS /* a Toad inn (the tour's inn stops, the rest before a boss): stay the night or train */

/* The run's own part of the run file (RogueSave.meta): what the floors are beyond the plan, and what the run holds */
typedef struct RogueMetaRun {
    unsigned char kind[ROGUE_MAX_FLOORS + 1];  /* 0 the plan's, ROGUE_SHOP, ROGUE_EVENT */
    unsigned char event[ROGUE_MAX_FLOORS + 1]; /* EVENT_* of an event floor */
    unsigned char pm64[ROGUE_MAX_FLOORS + 1];  /* a Paper Mario 64 floor */
    unsigned char worn[8];                     /* the PM64 partners on their hosts in the run (portPm64WornGet's) */
    int revives;                               /* revives left */
    int unlocks;                               /* the unlocks this run has (bits of ROGUE_UNLOCK_*) */
    int coins;                                 /* coins earned in the run */
    int bosses;                                /* bosses beaten */
    int bossReward;                            /* a boss just beaten: its reward first in the draft */
    unsigned char lane[ROGUE_MAX_FLOORS + 1];  /* the tour's route: the lane taken on each floor + 1 (0: not yet) */
    int encore;                                /* the run's encore level (0 none) */
    int elites, skipped;                       /* tough fights won, picks skipped (the end's summary) */
} RogueMetaRun;

RogueMetaRun* rogueMetaRun(void);

/* --- rogue_aurora.c's (the run) --- */
/* the run's floors (rogue_aurora.c): a floor's kind as planned, and a floor made a shop or an event (on its rest
   room) */
int rogueFloorKindAt(int floor);
int rogueFloorBaseKindAt(int floor); /* (as planned, before a stop of the tour made it another) */
void rogueFloorSetKind(int floor, int kind);

/* an elite floor's battle (the Pit's set two deeper) in place of its own */
void rogueFloorMakeElite(int floor);

/* --- rogue_route_aurora.c: the tour map --- */
void rogueRoutePlan(unsigned seed, int floors, int difficulty); /* after rogueMetaPlan */
int rogueRouteChosen(int floor);         /* the stop of floor is chosen (always for a fixed one) */
void rogueRouteOpen(int floor);          /* the map up, on floor's column (chosen already: to look and go on) */
int rogueRouteUp(void);
void rogueRouteClose(void);
void rogueRouteFrame(void);
int rogueRouteChoiceAt(int i, float* gx, float* gy); /* tests: reachable stop i (-1 the last) */

/* --- the hooks --- */
int rogueEncore(void);     /* the run's encore level (0: none) */
int rogueMetaEventCount(void); /* the events a stop draws from (the unlock adds two) */
int rogueMetaForced(int floor);  /* tests: $TTYD_ROGUE_FLOORS made the floor so (a battle among them) */
int rogueMetaTestNamed(int floor); /* tests: $TTYD_ROGUE_FLOORS names the floor (read before the plan: no area there) */
void rogueMetaInit(void);
/* a new run, its pouch given: the unlocks' starts (coins, badges, a partner, revives) */
void rogueMetaStart(unsigned seed, int floors, int difficulty);
/* a run continued: its part of the run file */
void rogueMetaResume(const RogueMetaRun* m);
/* after the plan: shops, events and Paper Mario 64 floors (a continued run's as they were) */
void rogueMetaPlan(unsigned seed, int floors, int difficulty);
/* into the run file */
void rogueMetaKeep(RogueMetaRun* out);
/* the run ended: medals for the profile */
void rogueMetaEnded(int result, int reached, int floors, int difficulty);
/* the run over or suspended: windows down, the file's PM64 partners' looks back */
void rogueMetaRestore(void);
/* a floor's start: 1 if it is a shop or an event (its window up; the run waits as for a pick) */
int rogueMetaFloorOpen(int floor);
int rogueMetaUp(void);
void rogueMetaFrame(void);
/* the floor's battle about to start (its stand-in NPC): a lost battle isn't a Game Over while a revive is held */
void rogueMetaBattleArm(struct NpcEntry* npc);
/* a battle won: the run's coins, a boss counted */
void rogueMetaBattleWon(int floor, int kind);
/* a battle lost: 1 if a revive was taken (the floor again, the run's HP and FP full) */
int rogueMetaRevive(int floor);

/* --- the draft's (rogue_draft_aurora.c) --- */
int rogueMetaDraftChoices(void); /* 3, or 4 with the unlock (encore 7: one fewer) */
/* the next draft's kind (rogue_draft_aurora.c): any reward, badges only (a chest), training (an inn: partners and
   upgrades); tiers up (a tough fight, a chest). Reset by each draft's open. */
enum { DRAFT_ANY, DRAFT_BADGES, DRAFT_TRAIN };
void rogueDraftMode(int mode, int tierUp);
int rogueMetaDraftFirst(struct RoguePick* out); /* a boss's reward: a partner's next rank; 1 if there is one */
/* a partner pick: with the PM64 partners on, one of theirs in a free host's place, by chance; 1 if drawn */
int rogueMetaPartnerDraw(PortSeedRand* r, struct RoguePick* out);
/* the later pieces' picks (kind >= PICK_META_MIN) */
void rogueMetaPickName(const struct RoguePick* p, char* out, int size);
const char* rogueMetaPickDescription(const struct RoguePick* p);
void rogueMetaGive(const struct RoguePick* p);
int rogueMetaPickHost(const struct RoguePick* p); /* the TTYD partner whose place it takes */

/* the draft's pools and words, for the shops and events */
int rogueTierOf(int floor);
short rogueItemOf(PortSeedRand* r, int tier);
short rogueBadgeOf(PortSeedRand* r, int tier);
unsigned short roguePickIcon(const struct RoguePick* p);
void roguePickKind(const struct RoguePick* p, char* out, int size);
const char* roguePickDescription(const struct RoguePick* p);

/* --- rogue_shop_aurora.c --- */
void rogueShopOpen(unsigned seed, int floor, int kind, int event);
int rogueShopUp(void);
/* tests: choice i's middle (a ware, then Leave; an event's choice; -1 the last) as the pointer test reads it */
int rogueShopChoiceAt(int i, float* gx, float* gy);
void rogueShopClose(void);
void rogueShopFrame(void);
/* the coins a battle won on floor (of kind) brings */
int rogueCoinsFor(unsigned seed, int floor, int kind);

/* --- rogue_pm64_aurora.c --- */
void roguePm64Init(void);
int roguePm64Ready(void); /* a ROM linked, the run's PM64 floors can be (not online or in a replay) */
int roguePm64PartnersReady(void);
/* the run's start and end: the file's PM64 partners' looks kept and cleared, then given back */
void roguePm64Lend(void);
void roguePm64Return(void);

/* --- tests --- */
int rogueTestPick(void); /* $TTYD_ROGUE_PICK: frames before a window takes its own choice, -1 never */

#endif
