#ifndef PORT_BADGE_BUILDER_H
#define PORT_BADGE_BUILDER_H

#include "port/battlex.h" /* PORT_BADGE_COMBO_MIN, _COUNT */

/* The badge builder ("badge_builder", off by default; a rule change Console-accurate locks): two badges Mario
 * owns combined into one that carries both effects, at a fee, and split back into the two any time.
 *
 * - A combined badge is one of PORT_BADGE_COMBO_COUNT items from PORT_BADGE_COMBO_MIN (port/battlex.h), each a
 *   slot whose pair is kept in the save (save_words.h's GSW BADGE_BUILDER: two bytes a slot, each the badge's
 *   index past BADGE_MIN + 1; 0 none), so the save carries what each one is; a vanilla save has none. Its effects
 *   are the two badges' (portBadgeGrants, as the Paper Cut badge set's), its BP both badges' a quarter off
 *   (never under the dearer one's), its name "<first> + <second>" from the game's own names, its icon both
 *   badges' pictures cut on the diagonal (badge_builder_aurora.c).
 * - What combines: two different badges of the game's own (not Paper Cut's, Paper Mario 64's, another combined
 *   one, nor the game's unused ones), never two that undo each other (Simplifier and Unsimplifier, P-Up D-Down
 *   and P-Down D-Up). Worn: at most PORT_BADGE_COMBO_WORN_MAX combined badges at once, and an effect that
 *   works once (Spike Shield, Timing Tutor, ...) never twice through a combined badge.
 * - The fee: 10 coins a BP of the result, or a Star Piece for every two. Splitting is free (it needs a free
 *   place in the badge list).
 * - Off (the player's own setting, outside online play and replays): every combined badge is split back.
 *   Online play: off in every game (the builder closed, the combined badges resting: they do nothing). Each
 *   game's pairs are its own (statesync_pc.c's ownWord), and a combined badge never crosses to another game
 *   (its itemOk): another game's slot would hold another pair.
 *
 * The page is Aurora's (badge_builder_aurora.c): the Start menu's Badges page (X, its last row) and the
 * Settings tab's Enhancements. Tests: $TTYD_BADGE_BUILD (below). */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_BADGE_COMBO_WORN_MAX 3
/* the combined badges' icons: one a slot, and one more for the builder's preview of the pair chosen */
#define PORT_ICON_BADGE_COMBO_BASE 0x7B00
#define PORT_ICON_BADGE_COMBO_PREVIEW (PORT_ICON_BADGE_COMBO_BASE + PORT_BADGE_COMBO_COUNT)

enum {
    PORT_COMBO_OK = 0,
    PORT_COMBO_OFF,         /* the setting is off */
    PORT_COMBO_ONLINE,      /* online play */
    PORT_COMBO_NO_GAME,     /* no file being played (or a battle) */
    PORT_COMBO_NOT_OWNED,   /* a badge isn't in the bag */
    PORT_COMBO_SAME,        /* two of one badge */
    PORT_COMBO_NOT_ALLOWED, /* not one of the game's own (or an unused one, or a combined one) */
    PORT_COMBO_OPPOSITES,   /* two that undo each other */
    PORT_COMBO_FULL,        /* every combined badge's slot taken */
    PORT_COMBO_NO_COINS,
    PORT_COMBO_NO_PIECES,
    PORT_COMBO_BAG_FULL,    /* split: no room for the second badge */
    PORT_COMBO_EMPTY,       /* split: a combined badge whose pair the save doesn't have */
};
/* the wear checks (pouchEquipBadgeIndex, win_badge.c) */
/* (PORT_COMBO_WEAR_RULE: the run rule No badges is on, port/run_rules.h: no badge at all) */
enum { PORT_COMBO_WEAR_OK = 0, PORT_COMBO_WEAR_CAP, PORT_COMBO_WEAR_TWICE, PORT_COMBO_WEAR_RULE };

/* the setting on (the page's rows show; online it says why it's closed) */
int portBadgeComboSettingOn(void);
/* the setting on, outside online play: the combined badges work and the builder is open */
int portBadgeComboActive(void);
/* id is one of the combined badges' items; its slot (-1 none) */
int portBadgeComboIs(int id);
/* a slot's pair (0 when it's empty; *a, *b the two badges' item ids) */
int portBadgeComboPair(int slot, int* a, int* b);
/* the effects (portBadgeGrants): the pair while active, else none */
int portBadgeComboGrants(int id, const short** grants);
/* the slots read from the save again, their item table entries (BP, icon, prices) refilled; a count that
 * changes when a pair did */
unsigned portBadgeComboRefresh(void);
/* a combination's BP, and its fee (coins, Star Pieces) */
int portBadgeComboCost(int a, int b);
int portBadgeComboCoins(int bp);
int portBadgeComboPieces(int bp);
/* why a and b can't be combined (PORT_COMBO_SAME, _NOT_ALLOWED, _OPPOSITES), or PORT_COMBO_OK: the rules alone */
int portBadgeComboRule(int a, int b);
/* a badge the builder takes: one of the game's own */
int portBadgeComboUsable(int id);
/* combines a and b (item ids) from the bag, paid in coins (pieces 0) or Star Pieces (1): PORT_COMBO_*, and the
 * new badge's item id in *made */
int portBadgeComboMake(int a, int b, int pieces, int* made);
/* called after each badge made (the page's, the stall's): set by the Playbill on Aurora (playbill_aurora.c; common
 * code can't call it), NULL elsewhere */
extern void (*gPortBadgeComboMade)(void);
/* the same checks, nothing done (the page's first A) */
int portBadgeComboCheck(int a, int b, int pieces);
/* splits combined badge id back into its two (PORT_COMBO_*) */
int portBadgeComboSplit(int id);
/* whether badge id may be worn now beside the badges worn (PORT_COMBO_WEAR_*) */
int portBadgeComboWearCheck(int id);
/* the Badges page's A on a badge not worn: 1 when the wear checks refuse it (the reason kept for the help box) */
int portBadgeComboWearRefused(int id);
/* the reason (PORT_COMBO_WEAR_*), while selected is the badge just refused (about two seconds), else _OK */
int portBadgeComboWearWhy(int selected);
/* Aurora: that reason as the help box's message tag ("pc_combo_wear_cap", "pc_combo_wear_twice"), or NULL */
const char* portBadgeComboWearMsg(int selected);
/* the game's frame: the setting turned off splits them all back; $TTYD_BADGE_BUILD's steps */
void portBadgeComboFrame(void);
/* a save word each game keeps its own online (statesync_pc.c) */
int portBadgeComboGswOwn(int i);
/* icons: an id of the combined badges' (slot, or PORT_BADGE_COMBO_COUNT the preview; -1 none), and the
 * game's icon whose frame it borrows (icondrv.c) */
int portBadgeComboIconSlot(unsigned iconId);
unsigned portBadgeComboIconBin(unsigned iconId);
/* the builder's preview: the pair the page has chosen (0, 0: none) */
void portBadgeComboPreview(int a, int b);
/* the pair an icon slot shows (the preview's or a slot's): 0 none */
int portBadgeComboIconPair(int iconSlot, int* a, int* b);

/* a game icon's texture (GX RGB5A3, RGBA8, IA8, I8 or CMPR, at most 128 x 128) as RGBA rows, top first, into out
 * (w * h * 4): 1, or 0 for another format (pm64_partner_pc.c's, for the HUD's faces) */
int portDecodeGameIcon(const void* src, int fmt, int w, int h, unsigned char* out);

/* Aurora (badge_builder_aurora.c): the page, the texts and icons, the frame hook */
struct PortPausePage;
extern const struct PortPausePage gPortBadgeBuilder;
void portBadgeBuilderInit(void);

/* The badge folder's stall (Lab badge_stall): badges are folded (combined) at the
 * badge folder's stall in Rogueport's plaza (battlex_aurora.c's merchant); the Badges page's builder still splits
 * them back anywhere. Opened with arg PORT_BADGE_BUILDER_AT_STALL, the page is the stall's and Combine works;
 * opened from the Badges page with the Lab on, Combine says where the stall is. */
#define PORT_BADGE_BUILDER_AT_STALL 1
/* the Lab on */
int portBadgeStallLab(void);
/* settings_aurora.c's portSettingsLoad, once settings.txt is read: a file from before the stall's switch went (mark
 * badge_stall_060) whose switch was off keeps the stall off once (badge_presets.cpp, settings merge 12) */
void portBadgeStallCarryOver(void);
/* the Lab on and combining open (portBadgeComboActive): the stall offers folding */
int portBadgeStallOn(void);
/* the stall's "Fold two badges into one": once Mario is free again the Start menu opens on the Badges tab
 * (win_main.c: portBadgeStallPoll, 1 when it should open now) with the builder over the list (win_badge.c:
 * portBadgeStallOpen, 1 when it opened the page) */
void portBadgeStallRequest(void);
int portBadgeStallPoll(void);
int portBadgeStallOpen(void);
/* tests: a row of the page by its English label, its middle in game units (flows_pc.c's "prow:NAME") */
int portBadgeBuilderRowAt(const char* want, float* gx, float* gy);
/* a combined badge's picture (GX RGBA8), or NULL: the game's own of its first badge (luigi_faces_aurora.c) */
const void* portBadgeComboIcon(unsigned iconId, int* w, int* h);

/* Tests: $TTYD_BADGE_BUILD=<step>,... run once, in the field: "c:<a>:<b>" combines two badges (paid with
 * coins; "C:" free), "p:<a>:<b>" combines paid with Star Pieces, "w:<slot>" wears a slot's combined badge
 * (the wear checks), "W:<item>" one of the game's badges, "s:<slot>" splits it, "$:<coins>:<pieces>[:<bp>]" sets the bag's coins,
 * Star Pieces and Mario's BP, "o" turns the setting off (all split back on the next frame). Each
 * step logs "[badgebuild] ...". */

#ifdef __cplusplus
}
#endif

#endif
