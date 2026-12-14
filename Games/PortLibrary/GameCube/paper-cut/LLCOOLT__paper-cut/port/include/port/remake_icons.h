#ifndef PORT_REMAKE_ICONS_H
#define PORT_REMAKE_ICONS_H
/* Remake icons (Experimental "remake_icons", docs/REMAKE_ICONS.md, port/settings/features/remake_icons.cpp): the
 * game's item and badge icons drawn as the Switch remake draws them, made once on the player's device, in the
 * launcher, from the folder they extracted from their own copy of the remake (the same folder as the remake's
 * music: port/include/port/remake_music.h) into <user>/textures/_remake/<set>/ under texture-pack names. The game
 * loads the set as a texture pack below the player's own packs and mods, above HD textures. Nothing is decrypted,
 * downloaded, shipped or exported. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The game starts (port/mods/mods.cpp, after portHdTexturesRegister): a set being made stops (what is made
 * stays), and the set is registered (or none: the Lab off, the setting off, or no set made). */
void portRemakeIconsRegister(void);
/* The same for the remake's menus and windows (port/settings/features/remake_ui.cpp, <user>/textures/_remake/ui-t*) */
void portRemakeUiRegister(void);
/* The live remake toggle (port/include/port/remake_toggle.h): the sets the last Register wanted (Chosen), and those
 * registered again after a flip (Again: none while it holds the GameCube look; no job stopped, nothing re-read from
 * the settings, so a setting that waits for the next start still waits) */
int portRemakeIconsChosen(void);
void portRemakeIconsAgain(void);
int portRemakeUiChosen(void);
void portRemakeUiAgain(void);
/* tests ($TTYD_REMAKE_PREPARE=exit): a launcher job ended (a worker thread); once both have (icons, windows), the
 * launcher ends, as nothing else would stop it */
void portRemakePrepareEnded(void);
/* The Tattle card's picture (src/window/win_log.c, capture): the remake's picture of enemy kind 'kind' drawn into
 * the capture's tw x th viewport, framed as the card frames a model; 0 (nothing drawn) when Remake icons or Remake
 * Tattle pictures is off or that kind has none. */
int portRemakeTattleCapture(int kind, unsigned tw, unsigned th);
/* Remake menus and windows: the word to draw over a Start menu label whose picture (its texels at 'texels', w x h,
 * GX format) the remake set replaced with a blank one (the game's had its word painted in), in the player's
 * language; its outline colour in dark (0xRRGGBB). NULL: not one of those, or not replaced (the game's own picture
 * with its own word is drawn). */
const char* portRemakeUiLabel(const void* texels, int w, int h, int format, unsigned* dark);
/* Remake menus and windows: the picture the set made for the game's picture at 'texels' (w x h, GX format), back
 * at the game's size, into rgba (w * h * 4, RGBA8; for Paper Cut's own pictures made from the game's: its Start
 * menu tabs); 0 when the set isn't on or has none for it. Reads a file: call it when the picture is made, not
 * every frame. */
int portRemakeUiPicture(const void* texels, int w, int h, int format, unsigned char* rgba);
/* Remake menus and windows: 1 when the set is on and replaced the game's picture at 'texels' (w x h, GX format)
 * with the remake's (a draw that only took the game picture's shape then takes the remake's light too); cheap
 * enough for every frame. portRemakeUiHasTex: the same for picture 'id' of a loaded TPL (a TEXPalette*) */
int portRemakeUiHas(const void* texels, int w, int h, int format);
int portRemakeUiHasTex(void* tpl, unsigned id);
/* the same for an icon's (icon.bin's iconId, its first frame's picture in icon.tpl; src/driver/icondrv.c): a draw
 * the game makes see-through because its own picture is a blur (the Pianta Parlor's counter, the Puni counter)
 * draws the remake's solid */
int portRemakeUiHasIcon(int iconId);
/* the Pianta Parlor's windows (evt_yuuranking.c: ranking 0 a game's result, 1 its top five; the game's window w x h,
 * its top left at (x, y)) from the remake set's sheets, their title tab above; *tabY the tab's middle (the title
 * goes there, the game's own title pill not drawn); 0 when there is none (the game's is drawn) */
int portRemakeParlorWindowDisp(int ranking, float x, float y, float w, float h, float* tabY);
/* the Glitz Pit's ranking board (rels/tou/src/tou.c disp_proc) from the remake set's arena window, drawn w x h with
 * its top left at (x, y) (the remake's is wider than the game's: about 1.4 times its height); *tabY its title tab's
 * middle; 0 when there is none */
int portRemakeArenaRankDisp(float x, float y, float w, float h, float* tabY);
/* the Glitz Pit's bonus condition banner (src/battle/battle_seq.c _rule_disp) from the remake set's arena banner,
 * nine parts, w x h with its top left at (x, y); 0 when there is none (the game's white frame is drawn) */
int portRemakeArenaRuleDisp(float x, float y, float w, float h);
/* the action command gauge (src/battle/battle_ac.c BattleAcDrawGauge, the same arguments: its bar 'width' wide from
 * x - 289, y + 32 to y + 50) drawn from the remake set's meter; 0 when there is none (the game's is drawn). tint: the
 * command's display colour (RGBA) the game tints a flags 1 fill with, the remake's fill tinted the same */
int portRemakeAcGaugeDisp(int x, int y, int width, float ratio, int level, int a, int b, int c, int flags,
                          const unsigned char* tint);
/* the battle's target name plate (src/battle/battle_seq_command.c, where the game draws its white window: top left
 * (x, y), w x h) from the remake set's (party: one of Mario's side); 0 when there is none */
int portRemakeTargetNameDisp(int party, float x, float y, float w, float h);
/* the strip behind the Star Points won after a battle (src/battle/battle_seq_end.c _GetExpIcon_Disp, the game's
 * half see-through white window: top left (x, y), w x h) from the remake set's; 0 when there is none */
int portRemakeStarPointsStripDisp(float x, float y, float w, float h);
/* a Star Power move's bar from the remake set's (src/battle/sac: kind 0 Earth Tremor's timing bar, sac_deka.c; 1 and
 * 2 Power Lift's attack and defense gauges, sac_muki.c): the game's fill box from (x0, y0) top left to (x1, y1)
 * bottom right, filled to ratio (0-1); rgba the colour the fill takes (NULL: the remake's own), alpha the whole
 * bar's; 0 when there is none (the game's frame and fill are drawn) */
int portRemakeSpBarDisp(int kind, float x0, float y0, float x1, float y1, float ratio, const unsigned char* rgba,
                        int alpha);
/* Power Lift's arrow beside a gauge (sac_muki.c, the game's tinted arrow) from the remake set's, centred on (x, y),
 * h tall; 0 when there is none */
int portRemakeSpArrowDisp(int defense, float x, float y, float h, int alpha);
/* the icons drawn until it is set back to -1 take the remake set's picture for a Star Power move instead of their
 * own (src/driver/icondrv.c iconGX asks portRemakeSpIconTex, after the Play as faces): Art Attack's star
 * (sac_scissor.c) and Supernova's cursor (sac_zubastar.c) are the Crystal Star icons on the GameCube, Sweet Treat's
 * targets the HUD's faces; the remake draws its own */
#define PORT_REMAKE_SP_ART_STAR 0
#define PORT_REMAKE_SP_NOVA_STAR 1
/* Sweet Treat's targets (sac_genki.c, the HUD's faces on the GameCube): the remake's sticker n (1-15: Mario, Goombella,
 * Koops, Flurrie, Yoshi green, pink, orange, black, white, red, blue, Vivian, Bobbery, Ms. Mowz, the FP flower) is
 * PORT_REMAKE_SP_TREAT + n - 1 */
#define PORT_REMAKE_SP_TREAT 2
void portRemakeSpIconNext(int which);
int portRemakeSpIconTex(void* texObj);
/* Supernova's line (sac_zubastar.c, the game's GX line) from the remake set's, width units wide, grey the game's
 * line brightness; 0 when there is none */
int portRemakeSpLineDisp(float x0, float y0, float x1, float y1, float width, int grey);
/* a guard's or a Superguard's rating is being drawn (src/effect/eff_nice.c; on, then 0 after): its letters' textures
 * (src/driver/animdrv.c ANIM_TEX_TINT asks portRemakeGuardTex) are the guards' copies, which the set has in the
 * remake's guard colours (port/settings/hd/remake_guard_mark.h); data itself otherwise */
void portRemakeGuardDraw(int on);
/* the remake's panel behind a big bingo reel (src/battle/battle_break_slot.c: the game's reels have none), centred on
 * the reel's matrix (an Mtx), w x h; 0 when there is none */
int portRemakeSlotBaseDisp(const void* mtx, float w, float h, int alpha);
/* the remake's BINGO glow round a big reel (battle_break_slot.c, a BINGO: the game's reels only grow and fade), on the
 * reel's matrix like the panel, added on; and a small card's glow centred on (x, y), size square. 0 when there is none
 * or TTYD_REMAKE_GC_SLOTGLOW asks for the game's look */
int portRemakeSlotGlowDisp(const void* mtx, float w, float h, int alpha);
int portRemakeMiniSlotGlowDisp(float x, float y, float size, int alpha);
/* the battle results' frames the GameCube draws none of (battle_seq_end.c): which 0 the remake's Star Points balloon,
 * 1 its boss bonus frame, centred on (x, y), w x h, times alpha; 0 when there is none or TTYD_REMAKE_GC_RESULTS asks
 * for the game's screen */
int portRemakeResultFrameDisp(int which, float x, float y, float w, float h, int alpha);
/* what is behind Showstopper's and Clock Out's buttons (the buttons stay the game's: controller prompts): Showstopper's
 * row of count (3-7) holes centred on (x, y), holes spacing apart, in place of the game's panel (count 0: 1 when the
 * rows are there); a blue disc size across under a Clock Out button. 0 when there is none or TTYD_REMAKE_GC_SPKEYS
 * asks for the game's look */
int portRemakeSpKeyRowDisp(int count, float x, float y, float spacing, int alpha);
int portRemakeSpKeyBaseDisp(float x, float y, float size, int alpha);
/* a word the game has no picture of, in the remake's lettering and wording (remake_ui_words.inc's own words, in the
 * game's text language, else English), centred on (x, y),
 * w x h, times alpha: PORT_REMAKE_WORD_BOSS_BONUS the results' title (off with TTYD_REMAKE_GC_RESULTS), then Clock
 * Out's labels over its buttons, PORT_REMAKE_WORD_SP3 + target (0 Mario's side, 1 the enemies, 2 the audience; off
 * with TTYD_REMAKE_GC_SPLABELS). 0 when there is none */
#define PORT_REMAKE_WORD_BOSS_BONUS 0
#define PORT_REMAKE_WORD_SP3 1
int portRemakeOwnWordDisp(int which, float x, float y, float w, float h, int alpha);
/* the heart block's price balloon (eff_batfukidashi.c) as the remake's Info_HealBlock, the price in its digits: mtx
 * (an Mtx) the model-view at the balloon's foot facing the camera, frame 0-8 of its In animation (Out: 8 down to 0),
 * times alpha. 1 when the remake's balloon took the draw (frame 0 draws nothing), 0 for the game's
 * (TTYD_REMAKE_GC_HEALBLOCK, or no set) */
int portRemakeHealBlockDisp(const void* mtx, int number, int frame, int alpha);
/* the shops and the Pianta token counter: port/remake_shop.h */
const void* portRemakeGuardTex(const void* data, int width, int height, int fmt);
/* the same for a picture the set made under its own name (not a game picture's: "page", the Start menu's page) */
int portRemakeUiOwn(const char* name, int w, int h, unsigned char* rgba);
/* pictures Paper Cut makes for the remake's look from the player's other games' files (the remake partner ring's
 * stickers), kept in the user folder by name (port/settings/features/remake_ui.cpp): read one made before (w x h straight
 * RGBA8; 0 none, or another size), and keep one */
int portRemakeGenRead(const char* name, int w, int h, unsigned char* rgba);
void portRemakeGenWrite(const char* name, int w, int h, const unsigned char* rgba);
/* 1 when the set registered now made a picture by that name (nothing read: cheap enough each frame) */
int portRemakeUiHasNamed(const char* name);
/* changes each time the set is registered again (Remake menus and windows turned on or off, the set made again):
 * pictures made with portRemakeUiPicture/portRemakeUiOwn are made again when it does */
int portRemakeUiGeneration(void);
/* the Start menu's page (src/window/win_root.c winBgGX, its tab's three shades already in TEV colours 0-2) drawn from
 * the remake set's page at (x, y) as the game's panel and pattern; 0 when there is none (the game's is drawn) */
int portRemakePageDisp(float x, float y);
/* the next portRemakePageDisp draws over box (x0, y0, x1, y1 on the 2D camera) in place of the game's page: Paper
 * Cut's own pages at the remake pages' place (port/include/port/remake_explain.h portRemakePaperPageBox); NULL none */
void portRemakePageNextBox(const float* box);
/* the bottom (y on the 2D camera) of the page portRemakePageDisp drew last, when it drew one this frame or the one
 * before; 0 when none (the remake explain window keeps off a page's rows with it) */
int portRemakePageBottom(float* y);
/* winBgGX sets a page's shade 'reg' (0 its colour, 1 its middle, 2 its light one) to rgb (0xRRGGBB): the boxes
 * drawn on that page next take a pale shade of it */
void portRemakePageShade(int reg, unsigned rgb);
/* the boxes on the pages (src/window/win_root.c winKirinukiGX): 1 when the remake set has its boxes and a page was
 * drawn this frame; then each of the game's pieces goes to portRemakeBoxQuad (tex: its GXTexObj, its shape kept)
 * instead of being drawn, the box's top left at (x, y), and portRemakeBoxEnd puts GX back */
int portRemakeBoxBegin(float x, float y);
void portRemakeBoxQuad(const void* tex, float x, float y, float w, float h);
void portRemakeBoxEnd(void);
/* the panel behind a moves list (src/window/win_root.c winWazaGX: w x h, its top left at (x, y)) from the remake
 * set's moves window, in the colour of the page drawn this frame; 0 when there is none (the game's is drawn) */
int portRemakeWazaDisp(float x, float y, float w, float h);
/* the sort window (src/window/win_root.c winSortGX: w x h, its top left at (x, y)) from the remake set's; 0 when
 * there is none (the game's is drawn) */
int portRemakeSortDisp(float x, float y, float w, float h);
/* the help box's name plate (src/window/win_root.c winNameGX type 1: w x h, its top left at (x, y)) from the remake
 * set's; 0 when there is none (the game's is drawn). portRemakeNameText: 1 when the last plate drawn was the remake's,
 * with the colour its name is written in (0xRRGGBB, the remake's; plain, not the game's white on an outline) */
int portRemakeNameDisp(float x, float y, float w, float h);
int portRemakeNameText(unsigned* rgb);
/* the word over a remake label as the game's labels get theirs (src/aurora/remake_labels_aurora.c): centred on
 * (x, y) of a w x h label, pale on an outline in dark (0xRRGGBB), both times c (0xRRGGBBAA, the label's tint); for
 * Paper Cut's own tabs beside the game's */
void portRemakeLabelWord(const char* word, unsigned dark, float x, float y, float w, float h, unsigned c);
/* <user>/textures/_remake: the texture packs' walk leaves it to portRemakeIconsRegister */
#define PORT_REMAKE_FOLDER "_remake"

/* The 2D sets prepare themselves (port/settings/features/remake_art_auto.cpp): no Prepare for the player. Each set's
 * state (done, total: the run's progress and its size), how many pieces are made, why the last run stopped or what
 * the folder lacks (translated, into out), a run started (Prepare: the background maker's, never while the game has the
 * set registered) or stopped, each frame's step (a disc file read while the game runs, an ended run joined), Forget
 * (Rebuild: made again), and the background maker's registration: Wanted (what Choose would pick now: the row on, the set
 * whole), Choose (sChosen set; the caller registers again, portModsRemakeTexturesAgain, at a quiet frame). */
enum {
    PORT_REMAKE_PREP_NO_FILES, /* the folder linked hasn't the files the set is made from (or none is linked) */
    PORT_REMAKE_PREP_NOT_MADE, /* the files are there: the set is about to make itself */
    PORT_REMAKE_PREP_RUNNING,
    PORT_REMAKE_PREP_READY,
    PORT_REMAKE_PREP_FAILED /* the last run for this folder stopped (the note says why): not tried again by itself */
};
int portRemakeIconsPrepState(int* done, int* total);
int portRemakeIconsMade(void);
void portRemakeIconsPrepNote(char* out, size_t size);
void portRemakeIconsPrepare(void);
void portRemakeIconsPrepCancel(void);
void portRemakeIconsStep(void);
void portRemakeIconsForget(void);
int portRemakeIconsWanted(void);
void portRemakeIconsChoose(int want);
int portRemakeUiPrepState(int* done, int* total);
int portRemakeUiMade(void);
void portRemakeUiPrepNote(char* out, size_t size);
void portRemakeUiPrepare(void);
void portRemakeUiPrepCancel(void);
void portRemakeUiStep(void);
void portRemakeUiForget(void);
int portRemakeUiWanted(void);
void portRemakeUiChoose(int want);
/* both sets together (remake_art_auto.cpp): the run's percent (-1: none running), and the Remake look row's
 * troubleshooting Rebuild (Dear ImGui, under the windows' lines) */
int portRemakeArtProgress(void);
/* 1: nothing being made or waiting to be, and the game's registration what each set wants ("until remake art") */
int portRemakeArtSettled(void);
/* 1: a set is being made, waits to be, or Rebuild let go of them: no set is registered meanwhile (both arrive
 * together; the sets' Register and Again read it) */
int portRemakeArtBusy(void);
/* the launcher's frame (launcher_ui.cpp): its loop draws no overlays, so the sets start and step from here there */
void portRemakeArtFrame(void);
void portRemakeArtRebuildPanel(int inGame);

/* Per-item picks (port/settings/hd/remake_icons.h itemPicks): items that share one game picture but have icons of
 * their own in the remake (Hooktail's castle keys, the Glitz Pit's keys, the palace keys). While the items part of
 * the set is on and pick i was made, item i's itemDataTable icon_id is PORT_ICON_REMAKE_PICK_BASE + i: icondrv.c
 * draws that icon with the item's own game frame (portRemakeIconPickBin) and portIconTexOverride gives it the
 * remake's picture (portRemakeIconPickTex). Off, the items' own icons are back. */
#define PORT_ICON_REMAKE_PICK_BASE 0x7A00
#define PORT_ICON_REMAKE_PICK_COUNT 16
/* port/src/common/remake_3d_pc.c: each pick that is on gets its port icon (on: 1 bit per pick, bit i pick i's
 * item, by internal name; 0 all back) */
void portRemakeIconPicksApply(const char* const* items, int count, unsigned on);
/* the game icon whose frame a pick's port icon draws with (its item's own icon); -1: not a pick that is on */
int portRemakeIconPickBin(unsigned iconId);
/* port/settings/features/remake_icons.cpp: a pick's picture (GX RGBA8 tiles, w x h); NULL: not a pick, or none */
const void* portRemakeIconPickTex(unsigned iconId, int* w, int* h);

/* The status bar (src/statuswindow.c) in the remake's own layout (its status plates): one row along the
 * screen's top, HP Mario, HP partner and FP from the left, Star Power, Star Points and coins to the right, each on
 * its remake plate with its numbers in the remake's lettering, the Star Power as one orb per crystal star.
 * portRemakeHudDisp draws it (all but the faces) on the 2D camera, the row dy units above where it stands open (the
 * game's slide), and gives back where the faces go (their middle and size, 2D units; the caller draws them with the
 * game's face icons, so Play-as and Yoshi's colour keep theirs) and the row's middle and scale. 0 when the game's
 * bar is drawn (TTYD_REMAKE_GC_HUD set, or no set made with it) */
typedef struct PortRemakeHud {
    int hp, maxHp, fp, maxFp;
    int party, partyHp, partyMaxHp; /* party 0: no partner row */
    int starPoints, coins;
    int stars; /* crystal stars' slots (0: no Star Power plate) */
    int ap;    /* Star Power, 100 a slot */
    int hide;  /* the game's blink bits: 1 Mario's HP, 2 FP, 4 Star Power, 8 the partner's HP, 0x10 coins */
    /* out */
    float faceX[2], faceY[2], faceSize; /* 0 Mario's, 1 the partner's */
    float rowY, k;                      /* the row's middle; 2D units a remake unit */
    float low;                          /* the lowest edge drawn (the plates, the band, the orbs; 2D units) */
} PortRemakeHud;
int portRemakeHudOn(void);
int portRemakeHudDisp(PortRemakeHud* hud, float dy);

/* The choice (msgdrv.c selectWindow_Disp) in the remake's own layout (its choice window, buttons and
 * finger): a window of the remake's three widths (S/M/L by the widest row) and 2-6 rows, a button per row
 * 100 remake units apart (the chosen one's face lit), the text on the buttons, the finger at the chosen button's left.
 * The caller fills rows, textW (the widest row's letters, 2D units) and cx, cy (the window's middle, 2D units);
 * portRemakeChoiceLayout fills the rest (0: the game's window: TTYD_REMAKE_GC_CHOICE set, no set made with it, or
 * rows out of 2-6). portRemakeChoiceDisp draws the window and buttons (the text goes on after), portRemakeChoiceFinger
 * the finger pointing at y */
typedef struct PortRemakeChoice {
    int rows;
    float textW;
    float cx, cy;
    /* out */
    int size;            /* 0 S, 1 M, 2 L */
    float rowY[6];       /* each row's middle (2D units) */
    float textY[6];      /* each row's letters' middle (its button's face) */
    float textX, textBoxW; /* the rows' text box (each row centred in it) */
    float fingerX;       /* the finger's tip */
    float x0, x1, y0, y1; /* the window */
    float btnX0, btnX1;  /* the buttons' sides */
    float keyX, keySize; /* the cancel row's key mark: its middle across, its size */
} PortRemakeChoice;
int portRemakeChoiceLayout(PortRemakeChoice* c);
/* push: the chosen button's push (0-1 as it is picked; < 0 none) */
int portRemakeChoiceDisp(const PortRemakeChoice* c, int sel, int alpha, float push);
void portRemakeChoiceFinger(const PortRemakeChoice* c, float y, int alpha);

/* The Start menu's tabs in the remake's layout (src/window/win_root.c winTabDisp; the places read at run time from
 * the remake's tab cards and its menus' common layout, port/include/port/remake_layout.h): cards hanging from the frame's
 * top, the chosen one lower. A tab's kind: 0-4 the game's (Mario, Party, Gear, Badges, Journal: the remake's own
 * cards), 5 Paper Cut's Settings (the remake's gear card), 6 Wardrobe and 7 Multiplayer (the first card in their
 * colours). portRemakeTabsOn: drawn so (not with TTYD_REMAKE_GC_MENU set, nor without the set's tabs or the
 * remake's layouts); portRemakeTabPlace: tab i of the row's n (kinds) as drawn, its middle x and half width and its
 * top and bottom (2D units; gameY the game's tab y, 185 settled, its drop as the menu opens), for the mouse's and
 * a finger's hit; portRemakeTabsDisp draws the row and the L / R keys (words: each tab's word, NULL or "" none). */
int portRemakeTabsOn(void);
int portRemakeTabPlace(int n, const int* kinds, int i, float gameY, int selected, float* x, float* halfW, float* top,
                       float* bottom);
void portRemakeTabsDisp(int n, const int* kinds, const char* const* words, const float* gameY, int sel);
/* The Start menu's pages in the remake's layouts (src/window/win_mario.c; port/src/aurora/remake_labels_aurora.c):
 * portRemakeMarioPageOn: the Mario page drawn so (its pictures and layout there; not with TTYD_REMAKE_GC_MENU);
 * portRemakeMenuK: 2D units a remake unit; portRemakeMenuBox: page 0 (MainMenu_MAR)'s bone's first shape's box in
 * 2D units, the page slid px across (no shape: the bone's point); portRemakeMenuColour: a material's diffuse
 * (RGBA); portRemakeMenuPicture: the page's picture which (0 sheet, 1 moves window, 2-4 HP / FP / BP icons, 5-8
 * Star Points / coin / Star Piece / Shine Sprite icons, 9 rank ribbon, 10 Star Power icon, 11-18 the eight Star
 * Power orbs, 19 an empty one) over a box. */
int portRemakeMarioPageOn(void);
/* the Party page so (page 1, MainMenu_Party; pictures 20 sheet, 21 stage backdrop, 22 spotlight, 23 HP icon, 24 rank
 * mark, 25 swap plate, 26 arrow) */
int portRemakePartyPageOn(void);
float portRemakeMenuK(void);
int portRemakeMenuBox(int page, const char* bone, float px, float* x0, float* y0, float* x1, float* y1);
int portRemakeMenuColour(int page, const char* material, unsigned char* rgba);
void portRemakeMenuPicture(int which, float x0, float y0, float x1, float y1);
/* text in a page's bone's box (align -1 left, 0 middle, 1 right; h its letters' height in the remake's units; sdw a
 * shadow) in the material's colour, and a picture over a bone's box */
void portRemakeMenuText(int page, const char* bone, const char* material, float px, int align, float h, int sdw,
                        const char* s);
void portRemakeMenuPic(int page, int which, const char* bone, float px);
/* the Gear page so (page 2, MainMenu_Item with Btn_Select_Item rows; pictures 27 sheet, 28-29 the Items and
 * Important Things panels, 30 the categories' column, 31 the chosen category's card, 32 its nob, 33 the lock, 34-35
 * the foot bars, 36-39 a row's button: plain, chosen, greyed, chosen greyed; 40 a panel's top shadow) and the Badges
 * page so (page 3, MainMenu_Badge with Btn_Select_Badge rows and Badge_BP_On pips; 40 shadow, 41 sheet, 42 panel, 43
 * foot bar, 44-49 a row's button: plain, worn, greyed, chosen, chosen worn, chosen greyed; 50-51 a BP pip lit and
 * spent) */
int portRemakeItemPageOn(void);
int portRemakeBadgePageOn(void);
/* a unit's (a row's own layout file) bone's box in 2D units, its origin at (cx, cy); a unit's material's diffuse */
int portRemakeUnitBox(const char* rel, const char* bone, float cx, float cy, float* x0, float* y0, float* x1,
                      float* y1);
int portRemakeUnitColour(const char* rel, const char* material, unsigned char* rgba);
/* picture which over a box in three parts (end of its width each side kept, the middle stretched) */
void portRemakeMenuPicture3(int which, float x0, float y0, float x1, float y1, float end);
/* text in a box (2D units), h its letters' height in the remake's units, align -1 / 0 / 1, rgba its colour */
void portRemakeMenuBoxText(float x0, float y0, float x1, float y1, int align, float h, int sdw,
                           const unsigned char* rgba, const char* s);
/* the field dimmed behind the remake's menu (Fade_Thin_Black), t the share of it (0-1 as the menu comes in) */
void portRemakeMenuDim(float t);
/* ---- battle 2D (port/src/aurora/remake_battle2d_aurora.c, Aurora only; callers guard with TTYD_BACKEND_AURORA):
 * the battle command menu and the item get in the remake's layouts, read at run time. Each Disp returns 0 when the
 * game's own drawing should run (no set, or TTYD_REMAKE_GC_CMDMENU / TTYD_REMAKE_GC_GETITEM set). ---- */
int portRemakeCmdOn(void);
/* the command ring's half height in 2D units: the remake's, or gcHalf when the game's menu is drawn */
float portRemakeCmdRingHeight(float gcHalf);
/* one ring button through m (the game's button matrix, no camera; its disc's middle at (0, 20)), turned turn
 * degrees about y; depth 0 the ring's front .. 1 its back; chosen: the balloon with name; move01 its way (0-1) to
 * where it waits while its list is up (the button's move-away motion; 1 parked there, at the list's size), < 0 on the ring */
int portRemakeCmdButtonDisp(float (*m)[4], float turn, float depth, int chosen, int enabled, int icon,
                            const char* name, float move01);
/* the button's box for the mouse and touch: half its width and height and its middle's height over the game's
 * place (the chosen one's balloon, or a disc at the ring's front) */
int portRemakeCmdButtonRect(int chosen, float* halfW, float* halfH, float* centreY);
/* where the chosen command waits while its list is up (Command_Layout Lct_Btn_Main_Moved), 2D units */
int portRemakeCmdMovedPlace(float* x, float* y);
/* the list's row i (of the visible ones) in the remake's place, frac the scroll's fraction, in01 its way in: m gets
 * the game's row matrix (no camera; the row's y 0..24), rect the row on screen (x0, y0, x1, y1) */
int portRemakeCmdRowPlace(int i, float frac, float in01, float (*m)[4], float rect[4]);
/* the remake's finger on visible row n of the list (list: the list, for its slide in) */
int portRemakeCmdFingerDisp(const void* list, int n);
/* a list row's bar through m (the game's row matrix, no camera; the row spans y 0..24); kind 0 plain, 1 FP cost,
 * 2 Star Power cost; alpha the row's fade */
int portRemakeCmdRowDisp(float (*m)[4], int kind, int chosen, int enabled, int alpha);
/* where a row's parts go in the remake's row: what 0 the icon's middle, 1 the name's left; gcX when the game's */
float portRemakeCmdRowX(int what, float gcX);
/* the help window: moves (x, y) (the game's window's top left) to the remake's text place; 1 = the remake's balloon
 * is drawn by portRemakeCmdHelpDisp instead of the game's window */
int portRemakeCmdHelpPlace(float* x, float* y);
int portRemakeCmdHelpDisp(void);
/* the balloon this much taller (game units, down) at its next portRemakeCmdHelpDisp: Exact numbers' line under a
 * help of two lines (port/include/port/badge_numbers.h); 0 its own size */
void portRemakeCmdHelpGrow(float h);
/* the list's scroll arrow (up or down) at the remake's place, bobbing */
int portRemakeCmdScrollDisp(int up);
int portRemakeGetItemOn(void);
/* the item get's name plate (who: the window, for its In animation; badge: the badge plate); textTop gets the top of
 * the game's lines; returns 1 once the plate has come in (the text may be drawn) */
int portRemakeGetItemDisp(const void* who, int badge, int alpha, float textW, int lines, float* textTop);
/* the burst behind the got item and the item's icon on it, the item's middle at (x, y) of the 2D camera; kind 0
 * item, 1 badge, 2 key item, 3 map, 4 Shine Sprite, 5 Star Piece */
int portRemakeGetItemIconDisp(const void* who, int kind, float x, float y, int icon, int alpha);

#ifdef __cplusplus
}
#endif

#endif
