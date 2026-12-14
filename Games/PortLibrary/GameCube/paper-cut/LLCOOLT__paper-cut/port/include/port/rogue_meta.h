#ifndef PORT_ROGUE_META_H
#define PORT_ROGUE_META_H

/* The roguelike's run profile and the rest of a run (docs/ROGUELIKE.md): R5 shops and events (the run's coins), R6
 * partners in the run (Paper Mario 64's with a linked ROM), R7 the run profile (medals earned per run, spent on
 * unlocks), R12 Paper Mario 64 floors. Aurora only (port/src/aurora/rogue_meta_aurora.c and its neighbours); the
 * settings page and the Start menu's form (port/settings/features/rogue_meta.cpp) ask through these calls, which are
 * safe from their threads. */

#ifdef __cplusplus
extern "C" {
#endif

/* floor kinds beyond rogue.h's ROGUE_BATTLE, _REST, _BOSS (portRogueFloorKind) */
enum { ROGUE_SHOP = 8, ROGUE_EVENT = 9 };

/* The unlocks, in the profile by their keys (roguelike_profile.txt); bought with medals, each once */
enum {
    ROGUE_UNLOCK_COINS,   /* a coin purse: 20 coins to start */
    ROGUE_UNLOCK_BADGE,   /* a badge to start (1 BP, worn) */
    ROGUE_UNLOCK_BADGE2,  /* a second badge to start (needs the first) */
    ROGUE_UNLOCK_PARTNER, /* a partner to start */
    ROGUE_UNLOCK_REVIVE,  /* a revive: a battle lost is fought again with HP and FP full, once a run */
    ROGUE_UNLOCK_REVIVE2, /* a second revive (needs the first) */
    ROGUE_UNLOCK_CHOICE,  /* a fourth choice in every pick */
    ROGUE_UNLOCK_EVENTS,  /* new events: the dojo and the bargain bin */
    ROGUE_UNLOCKS
};

/* The profile: medals to spend and earned in all; an unlock's state, cost (medals), the unlock it needs (-1 none),
 * its name and what it does (English, for portTr) */
int portRogueMedals(void);
int portRogueMedalsEarned(void);
int portRogueUnlockOwned(int unlock);
int portRogueUnlockCost(int unlock);
int portRogueUnlockNeeds(int unlock);
const char* portRogueUnlockName(int unlock);
const char* portRogueUnlockNote(int unlock);
/* Buys it (kept in the profile at once; the next run has it); 0 and why (English) when it can't. */
int portRogueUnlockBuy(int unlock, const char** why);

/* The run now: its coins, its revives left, whether this floor is a Paper Mario 64 one */
int portRogueCoins(void);
int portRogueRevives(void);
int portRogueFloorPm64(void);
/* The last run's medals (and the medals now): a count that changes as each run ends */
int portRogueLastMedals(int* medals, int* total);
/* the unlocks' currency: the Playbill's tickets while its Lab is on (1), else the medals; what there is to spend */
int portRogueTickets(void);
int portRogueWallet(void);
/* A revive just taken: a count that changes with each */
int portRogueRevived(void);

#ifdef __cplusplus
}
#endif

#endif
