#ifndef PORT_PM64_MEDIA_H
#define PORT_PM64_MEDIA_H

/* More of the linked Paper Mario 64 ROM (docs/ROM_EXTRAS.md): the Journal's
 * Paper Mario 64 Tattle Log, its badges and the second merchant, the Star
 * Spirits' cameo and Mario's Paper Mario look in the Wardrobe. Everything read from the player's own ROM's cache while the
 * game runs; with no ROM linked none of it is there. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- Paper Mario 64's badges (port/src/common/pm64_badges_pc.c): items PORT_PM64_BADGE_MIN + i
 * (port/include/port/battlex.h), their icons PORT_ICON_PM64_BASE + i (icondrv.c draws a badge's frame,
 * portIconTexOverride their picture). Setting "pm64_badges". Past the first PORT_PM64_BADGE_COUNT, badge i is
 * item PORT_PM64_BADGE2_MIN + (i - PORT_PM64_BADGE_COUNT), its icon PORT_ICON_PM64_BADGE2_BASE + the same
 * (portPm64BadgeId, portPm64BadgeIndex). */
#define PORT_ICON_PM64_BASE 0x7E00
#define PORT_ICON_PM64_BADGE2_BASE (PORT_ICON_PM64_BASE + 0x30) /* (past the recipes' icons) */
enum {
    PORT_PM64_BADGE_DIZZY_STOMP = 0x1A0 + 5,
    PORT_PM64_BADGE_TRIPLE_DIP = 0x1A0 + 10,
    PORT_PM64_BADGE_PEEKABOO = 0x1A0 + 12,
    PORT_PM64_BADGE_PAY_OFF = 0x1A0 + 13,
    /* the spin badges (0.5.1): the Spin Dash's (port/include/port/pm64_spin.h) */
    PORT_PM64_BADGE_SPEEDY_SPIN = 0x1A0 + 14,
    PORT_PM64_BADGE_SPIN_ATTACK = 0x1A0 + 15,
    PORT_PM64_BADGE_DIZZY_ATTACK = 0x19C, /* (PORT_PM64_BADGE2_MIN) */
    /* the badges before the spin ones (indices 0..13): Rowf's always, the "Rowf's Best Customer" achievement's */
    PORT_PM64_BADGES_BEFORE_SPIN = 14,
};
int portPm64BadgesActive(void);
int portPm64BadgeCount(void);
/* badge i's item (i < portPm64BadgeCount()); an item's badge index, -1 when it isn't one of these */
int portPm64BadgeId(int i);
int portPm64BadgeIndex(int id);
/* the badge index whose move is gMoveTable's move (a Paper Mario 64 item's moveId), -1 none */
int portPm64BadgeByMove(int move);
int portPm64BadgeGrants(int id, const short** grants);
const char* portPm64BadgeEnglish(int id);
int portPm64BadgeText(int id, char* name, size_t nameSize, char* desc, size_t descSize);
int portPm64BadgeWorn(int id);
/* 0.6.0: a PM64 badge's move charges Paper Mario 64's own FP (the ROM's move table, as its text says), not its
 * TTYD look-alike copies' stacked cost. For the battle weapon of item itemId whose cost TTYD scales by the copies
 * worn (count, pouchEquipCheckBadge's): 1 when PM64 badges take part, *ttydCount the copies left that are TTYD's
 * own (scaled as TTYD scales them), *fp the PM64 badges' own FP summed (added after; Flower Saver after both);
 * Triple Dip's (ITEM_TRIPLE_DIP) the PM64 badge's FP when no TTYD badge gives it. 0: TTYD's cost as it is.
 * unit: the BattleUnit paying (Brothers mode's Luigi pays his own way: port/brothers.h) */
int portPm64BadgeWeaponFp(const void* unit, int itemId, int count, int* ttydCount, int* fp);
/* a PM64 badge's move's FP (the ROM's, else the move table's as the decomp has it), 0 when it has no move */
int portPm64BadgeMoveFp(int id);
int portPm64Peekaboo(void);
int portPm64PayOff(void);
/* the item table's entries (BP, price, icon), again after a link or unlink */
void portPm64BadgesFill(void);
/* Rowf's stock (gPortMerchantStockHook) */
int portPm64MerchantStock(int* out, int max);
/* An icon id's picture from the ROM (GX RGBA8, kept), NULL when it isn't one of these or there's none;
 * and the game's icon whose frame (icon.bin) a PM64 icon is drawn in (id itself for the rest). */
const void* portPm64BadgeIcon(int iconId, int* w, int* h);
unsigned portPm64IconBinId(unsigned iconId);
/* One of these icons' drawn size: its frame's (the game's icon's texture), not its picture's own (icondrv.c;
 * winIconSet sizes its quad by it, iconGX alike). 0, sizes left alone, for the game's own icons. */
int portIconFrameSize(unsigned iconId, unsigned short* width, unsigned short* height);
/* Each frame: Dizzy Stomp's weapon (Sleepy Stomp's, swapped and back). */
void portPm64BadgesBattleFrame(void);
/* Aurora, once (portPm64MediaInit): the texts, Rowf, the frame (pm64_badges_aurora.c). */
void portPm64BadgesInit(void);
/* Aurora, once (portPm64MediaInit): the Paper Mario 64 boss list's board at the Star Haven corner of Rogueport's
 * plaza, beside Rowf (pm64_board_aurora.c; with a ROM linked, not online or in a replay). */
void portPm64BoardInit(void);
/* The story bosses' badge (pm64_story_aurora.c: a partner's face in the game's emote bubble, bobbing over the head of
 * the boss whose win frees it), for another feature's bosses (spm_bosses_aurora.c: a Pixl's): drawn now, from a
 * dispEntry on the 3D camera (camId), its tail's tip at headTop + bob (0..3), face a size x size GX RGBA8 texture,
 * fade 0..1. portBossBadgesShown: whether such badges show now (Mario free in the field, the HUD up, no replay). */
void portBossBadgeDraw(int camId, const float headTop[3], const void* face, int size, float fade, float bob);
int portBossBadgesShown(void);
/* Star Haven (pm64_haven_aurora.c): a room of its own, "tik_hv", where the PM64 partners wait (the Lab
 * "pm64_integration", with a ROM linked) and Super Paper Mario's bosses are fought again (spm_bosses_aurora.c, with
 * the player's SPM disc; no ROM needed): its map and the plaza's sign, once (portPm64MediaInit); it is open now
 * (either of those, past the prologue, no replay, its room made); the map Rowf and the board stand in (it, or the
 * plaza gor_01); Mario is in it; Rowf's and the board's places there. */
void portPm64HavenInit(void);
/* Star Haven's room, its files made from the player's disc and handed to the game as m/PORT_PM64_HAVEN_FILES/{d,t,c}
 * (haven_room_aurora.c, once: the first call; tools/port/gen_haven_room.py writes its map): 1 made, 0 not (the
 * disc lacks a texture's source; Star Haven stays closed). */
#define PORT_PM64_HAVEN_FILES "tik_hvp"
int portPm64HavenRoomMake(void);
int portPm64HavenOn(void);
const char* portPm64HavenMap(void);
int portPm64HavenHere(void);
void portPm64HavenRowfAt(float* x, float* y, float* z, float* ry);
void portPm64HavenBoardAt(float* x, float* y, float* z);
/* Fast travel to Star Haven (the Journal map's Special places, warp_map_aurora.c): its row is shown while it is open
 * and Mario has been there (GSW PM64_HAVEN b0); asking for the trip gives NULL (made once Mario has his controls in
 * the field, to the room's east way in) or why not (English, for portTrGame). */
int portPm64HavenTravelShown(void);
const char* portPm64HavenTravel(void);
/* Aurora, once: the Star Spirits over a Special move (pm64_touches_aurora.c, setting "pm64_star_spirits"). */
void portPm64TouchesInit(void);

/* --- Tayce T.'s recipes (port/src/common/pm64_food_pc.c): Paper Mario 64's dishes and Rowf's ingredients for
 * them, items PORT_PM64_FOOD_MIN + i (port/include/port/battlex.h), their icons PORT_ICON_PM64_FOOD_BASE + i
 * (drawn as the badges' are). Setting "pm64_recipes"; their texts and battle frame in pm64_badges_aurora.c. */
#define PORT_ICON_PM64_FOOD_BASE (PORT_ICON_PM64_BASE + 0x10)
int portPm64FoodActive(void);
int portPm64FoodCount(void); /* the items: dishes first */
int portPm64DishCount(void);
int portPm64FoodIs(int id);
const char* portPm64FoodEnglish(int id);
/* the name and description from the ROM (UTF-8); 0 without them */
int portPm64FoodText(int id, char* name, size_t nameSize, char* desc, size_t descSize);
/* what it restores; its kind (0 food, 1 Super Soda's cure, 2 thrown, 3 a random effect), -1 not one */
int portPm64FoodRestores(int id, int* hp, int* fp);
/* the item table's entries, again after a link or unlink (portItemsInit's too) */
void portPm64FoodFill(void);
/* Each frame: the Kooky Cookie's and Strange Cake's effect for the battle's turn. */
void portPm64FoodBattleFrame(void);
/* gor_01.c's cooking: a pair Paper Mario's recipe takes before the game's (cook_chk2's start), a pair with no
 * recipe of the game's or Paper Cut's (portRecipeCook), one ingredient with none (portRecipeCook1); 0 none */
int portPm64RecipeFirst(int a, int b);
int portPm64RecipeCook(int a, int b);
int portPm64RecipeCook1(int a);
/* the recipe book: a dish's first recipe (b 0: on its own), 0 none; cooked so far by this save file (the user
 * folder's Recipes/<game id>/file<n>.txt, read as a file is loaded), and marking one (gor_01.c cooking_flag) */
int portPm64RecipeHint(int dish, int* a, int* b);
void portPm64FoodFileLoaded(void);
int portPm64FoodCooked(int id);
void portPm64FoodMarkCooked(int id);
/* Rowf's ingredients while it's on (portPm64MerchantStock adds them) */
int portPm64FoodStock(int* out, int max);
/* a food icon id's picture in the icon archive and the game's item whose frame it's drawn in; 0 not one */
int portPm64FoodIcon(int iconId, unsigned* offset, int* looks);

/* --- other PM64 sprites in the game's models' places (pm64_enemy_pc.c; luigi_pc.c's draw) */
#define PM64_SPR_ROWF 166
extern int gPortPm64RowfPose; /* the second merchant's pose (drawn as Rowf), or -1 */
int portPm64MediaDrawPose(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale);
/* The check that a Paper Mario 64 look never shows its host's model (pm64_enemy_pc.c; luigi_pc.c's draw calls
 * them): a pose drawn as Paper Mario 64, a pose freed, and a pose about to be drawn as its own model (logged
 * "[pm64] host model shown: ..." when it was Paper Mario 64 just before, or is one of Paper Cut's pc_pm64_ NPCs) */
void portPm64NoteDrawn(int poseId);
void portPm64NoteReleased(int poseId);
/* Whether a Paper Mario 64 look (a sprite in a pose's place, or what it adds over a model) draws in this call of
 * the pose's draw, stage xluMode (pm64_enemy_pc.c). The field and the battle draw a pose in stages 1, 2 and 3 (or
 * 2 then 1, party.c): the look draws once, in stage 1. The menus draw their figures in stage 2 alone (win_mario.c's
 * Mario and badge pages, the Wardrobe's stage): there it draws in stage 2, from the pose's second frame drawn so,
 * when no stage 1 came (never nothing: PM64-look Mario was missing from the Start menu). 0 for stage 3. */
int portPm64LookStage(int poseId, int xluMode);
void portPm64HostDrawCheck(int poseId, int xluMode);
/* Paper Mario 64's bosses standing in Rogueport (pm64_story_aurora.c): each one's NPC pose drawn as the boss's
 * sprite, set each frame (pose -1: none). sprite, palette, its row; layer: rows drawn over it (-1 none); vineA/B:
 * a vine's segment rows (-1 none) and its height in PM64 units; scale: the boss's own size. */
typedef struct Pm64FieldLook {
    int pose, sprite, palette, anim, layer[2], vineA, vineB;
    float vine, scale;
    float hover; /* how high it floats over the floor, the field's units (Huff N. Puff: as in its battle) */
} Pm64FieldLook;
#define PM64_FIELD_LOOKS_STORY 36 /* (the story bosses: Rogueport's, their chapters' and Star Haven's) */
#define PM64_FIELD_LOOK_DOJO 36    /* (then the dojo's three in Star Haven: Chan, Lee, The Master; pm64_dojo_aurora.c) */
#define PM64_FIELD_LOOKS 39
extern Pm64FieldLook gPortPm64FieldLooks[PM64_FIELD_LOOKS];
/* a Paper Mario 64 boss fight's own boss as it stands in the field (pm64_bosses_aurora.c): its look, pose -1;
 * talking: its talk row. 0 none (no ROM, no such fight). */
int portPm64BossFieldLook(int fight, int talking, Pm64FieldLook* out);
/* look i's head as last drawn (gPortPm64FieldLooks[i]): the top centre of its sprite's visible pixels, in the
 * world; 0 not drawn yet as it stands now (its pose) */
int portPm64FieldLookHead(int i, float out[3]);
/* look i as drawn (its visible pixels, its parts over it included): half its width, and its lowest and highest
 * visible pixel over its NPC's feet, the field's units; 0 not drawn yet as it stands now */
int portPm64FieldLookBounds(int i, float* halfWidth, float* bottom, float* top);
/* the visible pixels (alpha) of a GX RGBA8 texture texW wide, within its w x h: their bounds, rows from the top;
 * 0 none */
int portPm64TexOpaqueBounds(const void* tex, int texW, int w, int h, int* x0, int* y0, int* x1, int* y1);
/* The story's encounters with Paper Mario 64's bosses in Rogueport (pm64_story_aurora.c): its hooks. */
void portPm64StoryInit(void);
/* The dojo from Paper Mario 64 in Star Haven (pm64_dojo_aurora.c; setting "pm64_dojo"): its hooks and texts. */
void portPm64DojoInit(void);
/* The PM64 partners standing about the world while not in the party (pm64_npcs_aurora.c, GitHub #82): its hooks. */
void portPm64NpcsInit(void);

/* --- Mario's Paper Mario 64 look (pm64_player_pc.c; the Wardrobe's row, setting "pm64_mario_look") */
/* The player's sprites (0 Mario1, 1 its back, 2.. MarioB1.. as the decomp's player_sprite_names.yaml), made
 * on first use and kept; NULL without a ROM. */
struct Pm64Sprite;
const struct Pm64Sprite* portPm64PlayerSprite(int index);
int portPm64MarioLookOn(void);
void portPm64MarioLookSet(int on);
/* TTYD Mario's animation name to Mario1's animation */
int portPm64MarioAnim(const char* ttyd);
/* The player sprites the look draws from (indices into portPm64PlayerSprite) */
#define PM64_PLAYER_MARIO1 0
#define PM64_PLAYER_MARIOB1 2 /* battle: the hammer's swings (Smash1..3), Stomp */
#define PM64_PLAYER_MARIOB2 3 /* battle: Spin Smash, Hammer Throw */
#define PM64_PLAYER_MARIOB3 4 /* battle: Hustled, Petrified, the burns, the hammer's charge */
#define PM64_PLAYER_MARIOW1 5 /* field: the hammer's swings (Smash1..3 Miss / Hit), carrying, pushing */
#define PM64_PLAYER_MARIOW2 7 /* field: riding, the story's poses (Surprise, Panic, NodYesTwice...) */
#define PM64_PLAYER_MARIOW3 8 /* field: ShakeHead, ShakeHeadHard (and the 8-bit Mario) */
/* Mario1's spins (player_sprite_names.yaml; src/world/action/spin.c plays them): the field's Spin Dash */
#define PM64_MARIO1_SPIN 16
#define PM64_MARIO1_SPEEDY_SPIN 17
#define PM64_MARIO1_SPIN_ATTACK 18
/* TTYD Mario's animation name (M_H_1A, M_S_1...) in the field or in battle, played for frames so far, as the
 * player sprite and its animation the look draws it with: the hammer's moves PM64's own swings with the hammer in
 * his hands, at the hammer's level (TTYD's Hammer, Super, Ultra as PM64's Smash1, 2, 3) and PM64's own steps and
 * timing (pm64_player_pc.c); the rest Mario1's (portPm64MarioAnim) */
int portPm64MarioLookAnim(const char* ttyd, int battle, int frames, int* sprite);
/* The same, every one of TTYD Mario's animations from the look's table (pm64_player_pc.c kLook: anim_parity.py
 * check fails on a name of his it lacks), with how the sprite moves for it: the Stylishes PM64 never had are his own,
 * his sprites turned through the air on eased curves (roll: degrees about his middle, + backwards; spin: about his up
 * axis), a hop (lift: sprite pixels up), a squash (sx, sy), a tip over backwards about his feet (tip: degrees, his
 * death), and from: frames into the sprite animation it starts at (a pose taken from the middle of one of PM64's).
 * mv NULL: the animation alone. */
typedef struct Pm64LookMove {
    float roll, spin, lift, sx, sy, tip;
    int from;
} Pm64LookMove;
int portPm64MarioLookAnimMove(const char* ttyd, int battle, int frames, int* sprite, Pm64LookMove* mv);
/* Mario's paper forms the look draws as PM64's sprites, not TTYD's folded model: the Spring Jump (paperFile
 * "p_jyabara", paperAnim its PM_J_* animation; or, both NULL, the field's hang from a spring hook, poseAnim M_J_5A),
 * the pipes ("p_dokan_x" / "p_dokan_y"), the effects over his pose (portPm64MarioPaperOver: a miss's dodge as PM64's
 * Lucky, the status flickers and the Veil's shimmer his own pose's look), played for frames so far; -1 for any other (the plane, boat, tube and paper-thin
 * side, which PM64 has no frames of: TTYD's folded model, anim_parity.py's PM64_PAPER_DELIBERATE) */
/* the field's paper animation Mario's motion last set (marioChgPaper), NULL with no paper form on */
const char* portPm64MarioFieldPaper(void);
int portPm64MarioPaperLook(const char* paperFile, const char* paperAnim, const char* poseAnim, int battle,
                           int frames, int* sprite, Pm64LookMove* mv);
/* 1 for a paper effect played over Mario's pose (battle's "p_b_st", the Veil's "p_bibi"), which the look draws as his
 * pose's own look (its clock his pose's), never a fold of his paper */
int portPm64MarioPaperOver(const char* paperFile);
/* the palette of the look's last pick (portPm64MarioLookAnimMove): -1 the sprite's own, else a status's (MarioB3's
 * Burnt while he is burnt) */
int portPm64MarioLookPalette(void);
/* tests (TTYD_PM64_LOG), once a ROM is linked: each of the table's animations is in the ROM's sprites
 * ("[pm64] mario look table: ...") */
void portPm64MarioLookTableCheck(void);

/* --- drawing (Aurora): an RGBA8 GX texture made from the ROM, on the 2D camera,
 * centred at (x, y), w x h; u, v the part of the texture used (its size over the
 * tiles' rounded-up size); tinted by rgba (0xRRGGBBAA). */
void portPm64Quad2D(const void* tex, int texW, int texH, float u, float v, float x, float y, float w, float h,
                    unsigned rgba);
/* A sprite's animation drawn on the 2D camera with its feet at (x, y), scale a
 * sprite pixel; anim stepped by the caller. */
struct Pm64Anim;
void portPm64AnimDraw2D(const struct Pm64Anim* a, int palette, float x, float y, float scale, unsigned rgba);

/* --- the Journal's Paper Mario 64 Tattle Log (pm64_journal_aurora.c) */

struct WindowWork;
int portPm64JournalEntry(void);
void portPm64JournalButton(struct WindowWork* wp, float x, float y, int selected); /* pause_settings_aurora.c */
void portPm64JournalOpen(struct WindowWork* wp);
int portPm64JournalMain(struct WindowWork* wp); /* 0 stay, -1 back to the entries, -2 the menu closed */
void portPm64JournalDisp(struct WindowWork* wp, float x, float y);
const char* portPm64JournalMsg(const char* tag);

#ifdef __cplusplus
}
#endif

#endif
