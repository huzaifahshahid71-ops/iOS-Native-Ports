#ifndef PORT_PLAYBILL_H
#define PORT_PLAYBILL_H

/* The Playbill (Lab "playbill"; port/src/aurora/playbill_aurora.c, the Box Office form
 * port/settings/features/playbill.cpp): what ties Paper Cut's modes together and back to the adventure.
 *
 *  - Tickets: one currency for every mode, kept for the device (the user folder's playbill.txt, apart from
 *    the save files, which never change shape). Earned mostly by FIRSTS (a goal met, a rank reached, this
 *    week's bill), a little by playing (a finished run pays a couple, the first few a day per mode), never by
 *    repeating one thing for hours. Spent at the Box Office (Start menu > Settings > Modes > Every day).
 *  - Ranks: each mode's mastery, 0 to 5 (Understudy, Bit player, Featured, Headliner, Superstar). The MODE
 *    decides what a rank means (its stars, medals, stamps, floors) and says so with portModeRank; a rank newly
 *    reached pays once and gives the mode's title for it.
 *  - Goals: each mode's checklist (the Playbill's pages, a collection to complete): a named goal met pays its
 *    tickets once (portModeGoal). Goals are listed in playbill_goals.inc, one row each, so the Box Office can
 *    show what is left even for a mode never played.
 *  - This week's bill: three modes featured each UTC week (the same for everyone, the lockstep clock): a run
 *    finished in each pays a bonus once that week, all three a little more. No streaks; nothing is lost by
 *    missing a week; tickets never expire.
 *  - Unlocks (the registry, playbill_unlocks.inc): what tickets buy, each once: titles, gifts for a save file
 *    (claimed once per file: the cosmetic Attack FX badges, Timing Tutor, a Life Shroom...), and what the modes
 *    and the Wardrobe add (a mode's extra start, a theme): an owner asks portUnlockOwned("<id>") and offers it.
 *    Nothing bought makes the adventure stronger than the game itself allows; the gifts are things the game
 *    already gives, cosmetic or a single consumable.
 *
 * Online-safe: earning writes only this device's playbill.txt, never the game's state, so a co-op or versus
 * session can't drift; each player earns on their own device. Nothing is paid in a replay played back, nor
 * after the practice tools changed the game (as achievements). The gifts go into the loaded file only from the
 * Box Office, which is a device form (shown dimmed online and in replays).
 *
 * Every call is plain C, safe from the game's thread and the settings page's (one lock). Mode ids are the
 * short names below ("rogue"), so a mode needn't include an enum. */

#ifdef __cplusplus
extern "C" {
#endif

/* --- the modes ---------------------------------------------------------------------------------------- */
/* (the ids a mode passes; their names and what each is FOR: portPlaybillModeName/Purpose) */
#define PB_STORY "story"         /* the adventure itself (chapters cleared, the first time on this device) */
#define PB_ROGUE "rogue"         /* the roguelike tour */
#define PB_CAREER "career"       /* the Glitz Pit career */
#define PB_PUZZLES "puzzles"     /* battle puzzles and Today's puzzle */
#define PB_CARDS "cards"         /* Tattle cards */
#define PB_TOWER "tower"         /* the Paper Tower */
#define PB_RAID "raid"           /* the raid boss */
#define PB_BOSSES "bosses"       /* the boss rush and refights */
#define PB_PIT "pit"             /* the endless Pit, the Pit in co-op, the Pit of 1000 */
#define PB_QUIZ "quiz"           /* the quiz party */
#define PB_VERSUS "versus"       /* versus battles and exhibitions */
#define PB_CHAPTERS "chapters"   /* chapter select */
#define PB_REMIX "remix"         /* Master Quest and Remix */
#define PB_RACES "races"         /* ghost races and race rooms */
#define PB_TROUBLES "troubles"   /* your own Troubles (made and played) */
#define PB_EDITOR "editor"       /* the map and level editors */
#define PB_BADGES "badges"       /* the badge features (loadouts, the builder, the draft) */

int portPlaybillModeCount(void);
const char* portPlaybillModeId(int i);      /* "rogue" */
const char* portPlaybillModeName(int i);    /* English, for portTr */
const char* portPlaybillModePurpose(int i); /* English: what it is for, one line */
int portPlaybillModeIndex(const char* mode); /* -1: none */
int portPlaybillModeOpen(int i); /* playable now: its Lab on and one of its own mode switches on (labs.h portModeOn) */

/* --- earning (the modes call these) ------------------------------------------------------------------- */
/* What a reward is (portModeReward's kind) */
enum {
    PB_REWARD_PLAYED = 0, /* a run, match, climb or puzzle FINISHED (won or not): the small pay, first few a day */
    PB_REWARD_GOAL = 1,   /* a goal (key) met: its tickets once (playbill_goals.inc), amount ignored */
    PB_REWARD_RANK = 2,   /* mastery rank amount (1..5) reached: each new rank pays once */
    PB_REWARD_BONUS = 3,  /* a one-off of amount tickets, once per key (key required: never repeats) */
};
/* The one entry point: returns the tickets paid now (0: none, already had, not allowed now). key: the goal's
 * name (PB_REWARD_GOAL) or the one-off's (PB_REWARD_BONUS), else NULL. */
int portModeReward(const char* mode, int kind, int amount, const char* key);
/* the same, shorter */
int portModePlayed(const char* mode);
int portModeGoal(const char* mode, const char* goal);
int portModeRank(const char* mode, int rank);

/* --- reading (the Box Office, the shared results screen, the progress hub) ---------------------------- */
int portPlaybillTickets(void);       /* to spend */
int portPlaybillTicketsEarned(void); /* in all */
int portPlaybillRankOf(const char* mode); /* 0..5 */
const char* portPlaybillRankName(int rank); /* English: "Understudy" .. "Superstar" ("" for 0) */
/* goals: how many a mode has, and goal i's key, name (English), note, tickets, met */
int portPlaybillGoalCount(const char* mode);
const char* portPlaybillGoalKey(const char* mode, int i);
const char* portPlaybillGoalName(const char* mode, int i);
const char* portPlaybillGoalNote(const char* mode, int i);
int portPlaybillGoalTickets(const char* mode, int i);
int portPlaybillGoalMet(const char* mode, const char* goal);
int portPlaybillGoalsMet(const char* mode);
/* the whole collection: goals met over all goals, ranks over 5 x modes, as 0..100 */
int portPlaybillPercent(void);

/* This week's bill: its three modes (index into the modes), whether each was played this week, the bonus */
#define PB_WEEK_ACTS 3
void portPlaybillWeek(int modes[PB_WEEK_ACTS], int played[PB_WEEK_ACTS]);
int portPlaybillWeekBonus(void);     /* per act */
int portPlaybillWeekFullHouse(void); /* all three */

/* What to play next: a mode index and why (English, a constant),
 * the goal (English name) when the nudge is a goal; -1 when nothing is waiting. Looks at this week's bill
 * first, then the nearest goal of a mode played lately, then a mode never tried. */
int portPlaybillNext(const char** why, const char** goal);

/* The Box Office's usher in the Pianta Parlor (playbill_usher_aurora.c): set or taken away, each game frame */
void portPlaybillUsherFrame(void);

/* The payouts lately (for the results screen and the notice): a serial that counts up with each, and the
 * last ones after a serial. line: English pieces already put together through tr (portTr or portTrGame). */
typedef struct PortPlaybillPay {
    unsigned serial;
    int mode;     /* index */
    int kind;     /* PB_REWARD_* */
    int tickets;
    int rank;     /* PB_REWARD_RANK: the rank reached */
    char what[48]; /* the goal's or one-off's key */
} PortPlaybillPay;
unsigned portPlaybillSerial(void);
int portPlaybillPaysSince(unsigned serial, PortPlaybillPay* out, int max);
/* the pay as one line through tr ("+5 tickets: Opening night"); returns out */
const char* portPlaybillPayText(const PortPlaybillPay* p, const char* (*tr)(const char*), char* out, int size);
/* The shared results screen shows the pays itself while a result is up: the notice keeps quiet until then */
void portPlaybillQuiet(int frames);

/* --- unlocks (the registry) --------------------------------------------------------------------------- */
enum {
    PB_UNLOCK_TITLE = 0,  /* a title to wear (the Box Office, the results screen, a room's name card) */
    PB_UNLOCK_GIFT = 1,   /* something for a save file, claimed once per file at the Box Office */
    PB_UNLOCK_LOOK = 2,   /* the Wardrobe's (a theme, a colour set): its owner offers it once owned */
    PB_UNLOCK_OPTION = 3, /* a mode's option (a new start, a variant): its owner offers it once owned */
    PB_UNLOCK_KINDS
};
int portUnlockCount(void);
const char* portUnlockId(int i);
const char* portUnlockName(int i); /* English */
const char* portUnlockNote(int i); /* English */
int portUnlockKind(int i);
int portUnlockCost(int i);       /* tickets; 0: not sold, earned (a rank's title) */
int portUnlockMode(int i);       /* the mode it belongs to (index), -1 the Box Office's own */
int portUnlockShown(int i);      /* 1: on sale now (its owner has wired it, its Lab is on) */
int portUnlockIndex(const char* id);
/* a gift's item as the game names it (its own text, in the game's encoding and language), or NULL (not an item) */
const char* portUnlockGameName(int i);
/* owned on this device (bought, or earned) */
int portUnlockOwned(const char* id);
/* buys it with tickets: 1, or 0 and why (English) */
int portUnlockBuy(const char* id, const char** why);
/* an owner gives it, earned in play (the career's belt gives its theme): 1 newly owned, 0 had it or no such */
int portUnlockGrant(const char* id);
/* a gift: already claimed by the save file loaded now */
int portUnlockClaimed(const char* id);
/* a gift claimed into the loaded file (its item in the bag): 1, or 0 and why (English) */
int portUnlockClaim(const char* id, const char** why);

/* Titles: the one worn (an unlock id, "" none), and wearing one (owned: 1) */
const char* portPlaybillTitle(void);
int portPlaybillWear(const char* id);
/* the title worn's name through tr (English "" when none) */
const char* portPlaybillTitleName(const char* (*tr)(const char*));
/* any title id's name through tr ("" an unknown id: another game's newer one), as another player's comes online
 * (port/statesync.h portStateSyncPlayerTitle); valid until 4 more calls */
const char* portPlaybillTitleNameOf(const char* id, const char* (*tr)(const char*));
/* the game-side hooks (Troubles, the online title) set: the Box Office's registration calls it once */
void portPlaybillHooks(void);

/* Tests: $TTYD_PLAYBILL_FILE=<name> keeps the profile under that name in the user folder instead of
 * playbill.txt; $TTYD_PLAYBILL_TICKETS=<n> starts it with n tickets (a fresh profile only); $TTYD_PLAYBILL_WEEK
 * =<n> the week number used; $TTYD_PLAYBILL_TITLE=<id> owns and wears that title (a fresh profile only). Logs
 * "[playbill] ...". */

#ifdef __cplusplus
}
#endif

#endif
