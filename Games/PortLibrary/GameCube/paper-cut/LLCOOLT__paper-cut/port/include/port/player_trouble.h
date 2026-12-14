#ifndef PORT_PLAYER_TROUBLE_H
#define PORT_PLAYER_TROUBLE_H
/* Player Troubles (docs/MODES.md): Trouble Center requests players make themselves, from fixed lists only, and
 * share as codes, as the Challenges tab's rule sets are (port/settings/features/challenge_editor.cpp):
 *
 *   PCTROUBLE1:<base64url of the Trouble's 18 bytes and their CRC-16>
 *
 * A Trouble is a requester (one of the game's townsfolk, at a spot of their town), a goal (bring an item,
 * defeat an enemy kind a number of times, reach a place, or find an item hidden at a spot of a place), a
 * reward (coins, an item or a badge, within bounds) and three set phrases (a greeting, a reason, thanks):
 * no free text anywhere, so there's nothing to moderate and no accounts. The lists only ever grow at their
 * ends (a code keeps indices into them).
 *
 * The editor (port/settings/features/trouble_editor.cpp, the Modes tab) keeps your Troubles in
 * <user>/troubles.txt, a code a line; the Trouble Center's board in Rogueport (rels/gor/src/gor_irai.c) lists
 * them as "Player Troubles" while "player_troubles" is on. The one taken is kept in the save itself
 * (PORT_GSW_PLAYER_TROUBLE: the whole Trouble, its progress, and the rewards paid), so it goes with the file
 * to any device. It never touches the story: its NPC and item are Paper Cut's own, set beside the game's, and
 * each Trouble pays once per file, for at most PORT_TROUBLE_PAID_MAX of them. Off online and in replays. */
#include "port/save_words.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_TROUBLE_DELIVER, PORT_TROUBLE_DEFEAT, PORT_TROUBLE_REACH, PORT_TROUBLE_FIND, PORT_TROUBLE_GOALS };
enum { PORT_TROUBLE_COINS, PORT_TROUBLE_ITEM, PORT_TROUBLE_BADGE, PORT_TROUBLE_REWARDS };

/* the fixed lists */
enum {
    PORT_TROUBLE_LIST_REQUESTERS,
    PORT_TROUBLE_LIST_ITEMS,
    PORT_TROUBLE_LIST_ENEMIES,
    PORT_TROUBLE_LIST_PLACES,
    PORT_TROUBLE_LIST_BADGES,
    PORT_TROUBLE_LIST_GREETINGS,
    PORT_TROUBLE_LIST_REASONS,
    PORT_TROUBLE_LIST_THANKS,
    PORT_TROUBLE_LIST_GOALS,
    PORT_TROUBLE_LIST_REWARDS,
    PORT_TROUBLE_LISTS
};

#define PORT_TROUBLE_COINS_MIN 1
#define PORT_TROUBLE_COINS_MAX 100
#define PORT_TROUBLE_COUNT_MAX 20 /* defeats asked for */
#define PORT_TROUBLE_SPOT_MAX 4000 /* a hidden item's coordinates, either way */
#define PORT_TROUBLE_PAID_MAX 26  /* Troubles a file is ever paid for */

typedef struct PortTrouble {
    int requester;
    int goal;
    int target; /* the item (deliver, find), enemy (defeat) or place (reach) */
    int count;  /* defeat: how many */
    int place;  /* find: where it's hidden */
    int spot;   /* find: 0 the place's own spot, 1 x, y, z */
    int x, y, z;
    int reward;
    int value; /* coins, or the item's or badge's index */
    int greet, reason, thanks;
} PortTrouble;

/* the lists' sizes and their entries' English names (portTr them for the page) */
int portTroubleListCount(int list);
const char* portTroubleListName(int list, int i);
/* a place's map, and whether it has a spot of its own for a hidden item */
const char* portTroublePlaceMap(int place);
int portTroublePlaceHasSpot(int place);
/* the place a map is (-1: none of them) */
int portTroublePlaceOfMap(const char* map);

/* the Trouble made sound: every index in its list, every number in bounds, the fields its goal doesn't use
 * zeroed (1); 0 when it can't be (a field out of its list) */
int portTroubleNormalize(PortTrouble* t);
/* its code ("PCTROUBLE1:..."), into out; the length, or 0 when out is too small or the Trouble isn't sound */
int portTroubleEncode(const PortTrouble* t, char* out, int size);
/* a code typed or pasted (spaces and line breaks anywhere, other text around it) read: 1 and the Trouble,
 * or 0 when it isn't one (the prefix, the letters, the length, the check or a field out of bounds) */
int portTroubleDecode(const char* text, PortTrouble* out);
int portTroubleEqual(const PortTrouble* a, const PortTrouble* b);

/* English summaries for the page: "Bring Mushroom", "Defeat Goomba x5"... and "10 coins", "Close Call"
 * (the parts portTr'd; out is UTF-8) */
void portTroubleGoalText(const PortTrouble* t, char* out, int size);
void portTroubleRewardText(const PortTrouble* t, char* out, int size);

/* <user>/troubles.txt: a code a line ("#" lines are comments). Read: up to max Troubles, how many. Write:
 * 1 when written. */
int portTroubleFileRead(PortTrouble* out, int max);
int portTroubleFileWrite(const PortTrouble* list, int count);

/* Where Mario stands now, for the editor's "place it here" (the game's frame keeps it; any thread may ask):
 * 1, the place (-1 none of them) and his spot, while he's free in the field of a game */
int portTroubleHere(int* place, int* x, int* y, int* z);

/* The Playbill's hook (port/include/port/playbill.h; the Aurora build's playbill_aurora.c sets it, NULL in builds
 * without the Playbill, so headless links): what happened to a Trouble, and its hash (its 18 bytes' CRC-16, the
 * one the save's paid list keeps). MADE: posted at the board; SHARED: its code copied; ADDED: a code typed or
 * pasted onto this device's list; FINISHED: played to its end at its requester's (paid or not). */
enum { PORT_TROUBLE_EV_MADE, PORT_TROUBLE_EV_SHARED, PORT_TROUBLE_EV_ADDED, PORT_TROUBLE_EV_FINISHED };
extern void (*gPortTroublePlaybill)(int ev, unsigned hash);
unsigned portTroubleHash(const PortTrouble* t);
void portTroubleTell(int ev, const PortTrouble* t); /* (calls the hook, when set) */

/* the game side (port/src/common/player_trouble_pc.c) */
void portPlayerTroubleFrame(void);         /* gameplus_pc.c's frame */
void portPlayerTroubleDefeated(int kind);  /* battlex_pc.c: an enemy of kind defeated */
/* gor_irai.c's board runs the script portPlayerTroubleBoard (an EvtWord array) before the game's list: LW(0)
 * 1 when the Player Troubles took the visit, 0 to show the game's requests */

/* The save's words: the taken Trouble, its progress, and the Troubles paid for (hashes) */
enum {
    PORT_GSW_TROUBLE_STATE = PORT_GSW_PLAYER_TROUBLE_FIRST, /* 0 none, 1 taken */
    PORT_GSW_TROUBLE_FLAGS,                                 /* bit 0: the place reached */
    PORT_GSW_TROUBLE_DEFEATS,                               /* defeats so far */
    PORT_GSW_TROUBLE_PAID,                                  /* how many paid for (the list below) */
    PORT_GSW_TROUBLE_DEF,                                   /* the Trouble's 18 bytes */
    PORT_GSW_TROUBLE_PAID_LIST = PORT_GSW_PLAYER_TROUBLE_FIRST + 22, /* PAID_MAX hashes, 2 bytes each */
};
#define PORT_TROUBLE_DEF_BYTES 18
#ifdef __cplusplus
static_assert(PORT_GSW_TROUBLE_DEF + PORT_TROUBLE_DEF_BYTES <= PORT_GSW_TROUBLE_PAID_LIST, "def fits");
static_assert(PORT_GSW_TROUBLE_PAID_LIST + 2 * PORT_TROUBLE_PAID_MAX - 1 <= PORT_GSW_PLAYER_TROUBLE_LAST,
              "paid list fits");
#else
_Static_assert(PORT_GSW_TROUBLE_DEF + PORT_TROUBLE_DEF_BYTES <= PORT_GSW_TROUBLE_PAID_LIST, "def fits");
_Static_assert(PORT_GSW_TROUBLE_PAID_LIST + 2 * PORT_TROUBLE_PAID_MAX - 1 <= PORT_GSW_PLAYER_TROUBLE_LAST,
               "paid list fits");
#endif

#ifdef __cplusplus
}
#endif

#endif
