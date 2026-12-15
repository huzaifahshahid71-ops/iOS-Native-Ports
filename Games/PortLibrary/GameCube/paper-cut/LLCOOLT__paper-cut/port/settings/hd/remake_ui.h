// Remake menus and windows (docs/REMAKE_ICONS.md, "Menus and windows"): the game's message balloons and window
// frames drawn from the Switch remake's own, made once on the player's device from the folder they extracted from
// their own copy of the remake, into the remake texture set (<user>/textures/_remake/ui-t<table>/). Beside the icons
// (remake_icons.h), with the same reader (remake_tex.h).
//
// The game's frames are pieces its own drawing code places at fixed sizes (a balloon is a 560 x 176 design cut into
// a left and a right end, a top that is stretched down over the middle and a bottom; a menu frame is a 72 x 72
// picture drawn as nine parts by thirds). So each piece is rebuilt here, at run time, from the remake's whole
// picture by a recipe: the remake's frame is fitted to the game piece's own outline (its solid parts' box), then
// cut where the game cuts. Text stays where the game's layout code puts it, inside the same outline.
// The table (remake_ui_table.inc) names pieces and textures only: no pixels, no colours taken from the remake.
#pragma once

#include "hd_core.h"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace rtex {

// the table's version: part of the set's folder name, so a changed table or recipe makes a new set
// 31: Showstopper's button rows and Clock Out's button bases (sp7_row3-7, sp3_key)
// 32: own words: BOSS BONUS, Clock Out's Party / Enemy / Audience
// 33: own words in the remake's wording, read from its message files (the boss bonus title is its "Clear Bonus!")
// 34: the own words in French, German, Italian, Spanish and Japanese (boss_bonus_fr, sp3_party_ja, ...)
// 35: the boss bonus title's shadow (boss_bonus_sdw[_<lang>], the remake's shadow pane)
// 36: the heart block's price balloon (heal_block, the remake's Info_HealBlock) and its digits (heal_price)
// 37: the shops (evt_shop.c): shelf price plates (Unit_Price), the item name banner (Shop_Normal's), the
//     points plate (Info_Shop's) with its title (shop_pts[_<lang>]) and digits (shop_digits), the Pianta
//     token counter (Info_Token: token_base, token_icon)
// 38: the status bar in the remake's layout (hud_*: its two status plates, shadows, band, orbs, ring)
// 39: the choice in the remake's layout (sel_*: its choice windows, buttons and finger)
// 40: the Start menu's tabs in the remake's layout (tab_1-6: ui/menu/Tab's cards, tab_key: the remake's L / R key)
// 41: the shops' prize list (shop_list: ui/shop Wdw_ShopPoint)
// 42: the shops' item lists and coin counter (shops / Journal block); the battle command menu and item get (battle 2D block)
// 43: the Start menu's Mario page in the remake's layout (mar_*: ui/menu/MainMenu_MAR)
// 44: the Journal's front page, Crystal Stars page and badge / recipe logs (shops / Journal rows)
// 45: the Journal's Tattle log and the logs' sheets and titles (shops / Journal rows)
// 46: the Start menu's Party page in the remake's layout (party_*: ui/menu/MainMenu_Party)
// 47: the Start menu's Gear and Badges pages in the remake's layouts (shops / Journal rows)
// 48: the Start menu's help box as the remake's explain window (exp_*)
// 49: the Journal's pages at the Start menu pages' scale on the remake's Journal sheet (log_sheet)
// 50: the file select's prompt window, faces, cleared medal and copy arrows (fs_*: ui/demo, SaveSlot)
// 51: the name entry in the remake's keyboard (kb_*: its window, keys and buttons)
// 52: the hand cursors (win.tpl's hand, the lists' turning hand) as the remake's finger; the spinning
//     Star Point (icon.tpl 418-421) as the remake's (ui/battle/Sp StarPoint.1-4)
// 53: the battle's target hand (icon.tpl 523-532: the down-pointing finger) and the spinning coin (icon.tpl 414-417: ui/event's
//     four coin frames)
// 54: the action commands' light track and timing lights (remake_ui_table_w3b.inc: ac_track, the timing light)
// 55: the area name banner's scroll whole (place_wdw: ui/cmn's place scroll)
// 56: Peach's dance button bubbles (tec_*: ui/event's dance balloon); kUiOwn flat -1 to -4: a one-channel mask made white
// 57: the action commands' own plates: the stick held left as the remake's Hammer plates (remake_ui_table_p1.inc: ac_ham*)
// 58: the signal timing as the remake's VVA1, CLDA4 and BOMB3 plates (remake_ui_table_p1.inc: ac_vva1, ac_clda4, ac_bomb3)
// 59: the Tattle log's sheet without the dark strokes painted into it (log_enemy_sheet: cleanTattleSheet)
// 60: the title's credit line (title_dev1/2: the remake's credit words, a line each) and its whole logo
//     (title_logo*: kUiOwn)
// 61: the partner wheel in the remake's partner ring (pw_*: ui/cmn's ring and faces)
constexpr int kUiTableVersion = 61;
// the Journal's world map's pictures (remake_worldmap.inc, made after the table's rows): "wm_" and the row's id
constexpr const char* kUiWorldMapPrefix = "wm_";
// a file of the remake's the table uses, to tell whether a folder has the remake's UI (relative to the RomFS root)
constexpr const char* kUiProbeFile = "ui/cmn/#h47ea7d1be02bbab0.bfres.zst";

enum UiRecipe {
  kUiBalloon, // four keys (left end, right end, top, bottom) of one 560 x 176 balloon layer
  kUiStretch, // one key: the remake picture's outline stretched onto the game piece's
  kUiPill,    // one key: a rounded bar, its ends kept round, its middle stretched (drawn at any width)
  kUiNine,    // one key: a 72 x 72 frame drawn by thirds; the remake frame's corners into each corner third
  // one key: a plate or label (the status bar's HP/FP/Star Power/coin bars, the Start menu's tabs and buttons): the
  // remake's picture, cut to crop, its baked-in words or icons painted out (paint), fitted to the game piece's
  // outline. Where the game's piece had words in it, Paper Cut draws them in the game's font (portRemakeUiLabel).
  kUiPlate,
  // one key: a label's cut-out shape (the I4 masks the Start menu's labels and their shadows are drawn through):
  // the remake picture's outline, fitted to the whole piece, written white with that alpha
  kUiMask,
  // one key: the TEC window (a 24-wide strip: the game draws its left 24 px, its last column stretched to 536, and the
  // strip mirrored at the right): the remake's window fitted to that 560 x 176, its inside made one colour per row
  // (its gradient and lines kept down the rows), its left 24 px kept
  kUiTec,
  // one key: the diary page (one 560 x 176 picture drawn whole): the remake's page fitted, its rules taken out and
  // drawn back where the game's are (under the game's three rows of text), in the remake's rule paint
  kUiDiary,
  // the system window (windowDispGX_System): a tile repeated and scrolled inside, cut out by the corners' shapes, the
  // frame drawn over it; each corner 32 x 32 at the game's size, the edges between them its inner row or column
  // clamped. kUiSysTile: one key, the tile: one period of the remake's pattern, its light taken out so it repeats.
  // kUiSysShape: four keys (top left, bottom left, top right, bottom right), the remake window's outline in each
  // corner, its frame as thick as the game's. kUiSysFrame: the same four corners' frame (the remake's, its rounding;
  // the straight edges as the middle of that side, so the clamped edges meet the next corner in the same paint)
  kUiSysTile,
  kUiSysShape,
  kUiSysFrame,
  // one key (the page's panel shape, win.tpl 7, for the disc check): the Start menu's page, 570 x 320, from the
  // remake's plain Journal sheet, written as "page" (not a game picture: Paper Cut draws it, remake_labels_aurora.c):
  // its light as two ramps, red the dark band to the light paper, green the gloss past it, so each tab's page is
  // drawn in that tab's own three shades (its colour, a Wardrobe theme's)
  kUiPage,
  // one key: a picture fitted whole into the game piece's outline, its shape kept (the title's logo: the remake's is
  // taller; stretched, its letters would be squashed)
  kUiContain,
  // one key (the boxes' fill piece, win.tpl 8, for the disc check): the boxes on the Start menu's pages
  // (winKirinukiGX), from the remake's inset panel; two of Paper Cut's own pictures (remake_labels_aurora.c draws
  // the game's pieces' shapes in them, in a pale shade of the page): "box", the panel's inner shadow as a corner
  // field (64 x 64 of the remake's pixels from its top left corner; the light, 255 inside), and "boxdots", one
  // repeat of its dots (32 x 32; the light against the cloth's, 128 the same)
  kUiBox,
  // one key (the moves panel's header piece, win.tpl 152, for the disc check): the panel behind a moves list
  // (winWazaGX: Mario's special moves, a partner's moves) from the remake's moves window, written as "waza" (Paper
  // Cut draws it, remake_labels_aurora.c, as nine parts at the game's size): kUiWazaW x kUiWazaH, its header band
  // to row kUiWazaHead, its foot band from kUiWazaFoot to kUiWazaEnd, its shadow below; its light as two ramps, red
  // black to the band at 128 (doubled at run time), green the band to white, so it takes the page's own colour
  kUiWaza,
  // one key (the sort window's top piece, win.tpl 165, for the disc check): the sort window (winSortGX, Z on the
  // Items, Badges and Journal pages) from the remake's, written as "sort" in its own colours (Paper Cut draws it,
  // remake_labels_aurora.c, as nine parts at the game's size): kUiSortW x kUiSortH, its rounded corner from column
  // kUiSortCorner to kUiSortRight and its shadow past it; its top kUiSortTop rows, its foot band from kUiSortFoot to
  // kUiSortEnd, its shadow below
  kUiSort,
  // one key: a strip the game draws widened (flat: how many times; the Crystal Stars' sky, win.tpl 36, an 8-wide
  // gradient drawn 60 times as wide): the remake's picture's outline stretched onto the shape as drawn, the made
  // picture that many times as wide (a replacement is drawn over the game piece's quad whatever its size)
  kUiWide,
  // one key (the help box's name plate's body, win.tpl 21, for the disc check; winNameGX type 1: the Journal's
  // names): the remake's name pill, cut from its page (crop: the box round it; the pill is the paper lighter than
  // the page), written as "nameplate" (kUiNameW x kUiNameH, the pill filling it; Paper Cut draws it,
  // remake_labels_aurora.c), and the colour the remake writes the name in (fill: its text material, whose "diffuse"
  // it is), written as "nametext" (4 x 4 of that colour)
  kUiNamePlate,
  // one key: an intensity mask (the screen wipes' shapes, fade.tpl: dark inside, white outside) from a remake mask
  // whose shape is in one channel (flat: 0 red, 1 green, 2 blue, 3 alpha; dark inside too): the remake's dark shape
  // fitted onto the game's, written as that intensity in all four channels (an I4 piece's draw reads either)
  kUiChannel,
  // one key: one of a set of pieces drawn in the same cell (a digit of a counter: each lights its own segments, so
  // its own outline differs from the next one's): the remake picture's outline stretched onto the box crop gives, in
  // the game piece's pixels (the set's widest outline), not onto this piece's own; flat -1: the remake's picture
  // turned to face the other way first (a piece the game draws mirrored)
  kUiCell,
  // one key (a game piece the window stands in for, for the disc check): a whole window of the remake's written
  // under its own name (own; not a game picture's), cut to crop, at the remake's size; Paper Cut draws it where the
  // game draws its window (remake_labels_aurora.c), the numbers of where its parts are kept there. Rows paint[0][1]
  // to paint[0][3] of the cut (when set) taken out, the rows either side joined (a panel the game hasn't); fill (a
  // texture of the same file), when set, drawn into the window's see-through insides (its panel's backdrop)
  kUiOwn,
};
// the made page's name in the set
constexpr const char* kUiPageName = "page";
// the boxes' two pictures (kUiBox)
constexpr const char* kUiBoxName = "box";
constexpr const char* kUiBoxDotsName = "boxdots";
constexpr int kUiBoxField = 64, kUiBoxDots = 32;
// the moves panel's picture (kUiWaza): its size and rows (remake_labels_aurora.c keeps the same numbers)
constexpr const char* kUiWazaName = "waza";
constexpr int kUiWazaW = 336, kUiWazaH = 376, kUiWazaSide = 12, kUiWazaHead = 30, kUiWazaFoot = 346, kUiWazaEnd = 366;
// the sort window's picture (kUiSort): the same numbers in remake_labels_aurora.c
constexpr const char* kUiSortName = "sort";
// the name plate's pictures (kUiNamePlate): the same numbers in remake_labels_aurora.c
constexpr const char* kUiNameName = "nameplate";
constexpr const char* kUiNameTextName = "nametext";
constexpr int kUiNameW = 480, kUiNameH = 64;
constexpr int kUiSortW = 276, kUiSortH = 308, kUiSortCorner = 236, kUiSortRight = 256, kUiSortTop = 20,
              kUiSortFoot = 254, kUiSortEnd = 286;

struct UiRow {
  int recipe;
  const char* keys[4]; // the game's pieces by texture-pack name (tex1_..., no extension); unused ones null
  const char* disc;    // the disc file that holds them ("f/msgWindow.tpl")
  const char* file;    // the remake's file (relative to its RomFS root)
  const char* tex;     // the texture in it
  // the colour: null keeps the remake's; "~game" keeps its shading, its colour moved to the game piece's own;
  // "=game" fills the shape with the game piece's own average colour (its
  // shadow layers); another texture's name in the same file fills it with that texture's average colour; "^" and a
  // texture's name: the average colour inside that one's outline (a balloon tail as its balloon's evened inside)
  const char* fill;
  // 1: the inside made one even colour (the game stretches it; grain would streak); 2 (kUiBalloon): only the
  // inside's own paper (the colour in its middle) made even, a frame of another colour round it kept (signs); 1
  // (kUiContain): the picture's painted shadow taken out and the picture mirrored (the game mirrors it for one side)
  // -1 (kUiStretch): the picture turned to face the other way (a balloon's tail on the game's side); kUiChannel: the
  // channel the shape is in
  int flat;
  const char* what;    // what the game draws with it (for logs and the report)
  // kUiPlate, kUiOwn: the part of the remake's picture used (x0, y0, x1, y1 in its pixels; all 0: the whole
  // picture; kUiCell: the box in the game piece's pixels the remake's outline goes onto), and
  // up to two boxes painted out first (each row filled from the colours either side of the box: a slash, an icon)
  int crop[4];
  int paint[2][4];
  const char* own = nullptr; // kUiOwn: the picture's own name in the set
};
const UiRow* uiTable(int& count);
// the disc files the table needs
std::vector<std::string> uiDiscFiles();
// a committed name (the tables keep the remake's names as keys, port/remake_names.h) as the player's files name it:
// its keys made names again (kept as keys while unknown, so its lookups miss). Safe for a string that lives anywhere
std::string uiName(const char* s);
inline std::string uiName(const std::string& s) { return uiName(s.c_str()); }
// the scale of the made pieces (the remake's frames are about twice the game's size)
constexpr int kUiScale = 2;

// The remake's lettering (remake_ui_words.inc): the game's own words and digits (the status bar's digits, Danger!
// and Peril!, Press Start, the action command ratings' letters) written again in the remake's fonts (font/*.bffnt,
// remake_font.h), made at Prepare like the rest. A style says how a set of them is drawn.
enum UiWordStyleId { kWsDigits, kWsNice, kWsGood, kWsGreat, kWsWonderful, kWsExcellent, kWsLucky, kWsDanger, kWsPeril,
                     kWsStart,
                     // the level-up stat letters (HP, FP, BP on their blocks), LEVEL UP!, the Star Points won
                     kWsLvHp, kWsLvFp, kWsLvBp, kWsLvup, kWsSpGet,
                     // Stylish, BINGO!, END OF CHAPTER (white face, dark edge: the game lays its rainbow over them)
                     kWsStylish, kWsBingo, kWsStage,
                     // the countdown and calls of the Pianta Parlor's games (3 2 1 START, FINISH, RETIRE)
                     kWsCount3, kWsCount2, kWsCount1, kWsCountStart, kWsCountFinish, kWsCountRetire,
                     // a word's drop-shadow mask (the game draws it black, half see-through, under the word): the
                     // same lettering, white, its alpha the shape
                     kWsMask,
                     // a guard's and a Superguard's rating (Nice's and Great's letters again, under their guards'
                     // copies' names: remake_guard_mark.h)
                     kWsGuard, kWsSuperguard,
                     // words the game has no picture of (UiWord.ownW: made under their own names, drawn by Paper Cut):
                     // the results' BOSS BONUS, Clock Out's labels over its buttons (Party, Enemy, Audience)
                     kWsBossBonus, kWsSp3Party, kWsSp3Enemy, kWsSp3Audience,
                     // the boss bonus title's shadow (the remake's shadow pane): the same letters, black
                     kWsBossBonusSdw,
                     // the heart block's price digits (the price pane on the remake's Info_HealBlock balloon)
                     kWsHealPrice,
                     // the shops' digits (its price and number panes: near-white, their shadow's grey as the edge) and the
                     // points plate's title (Txt_Title: white)
                     kWsShopNum, kWsShopTitle,
                     // the title's credit line under the logo (its pane's material plain white), a line a word
                     kWsTitleDev,
                     kWsCount };
struct UiWordStyle {
  const char* font; // the remake's font file (relative to its RomFS root)
  const char* file; // the remake file the colours and the picture behind are in (null: none)
  // the letters' face and outline: a texture in file (a colour ramp, sampled across the word and down the letters),
  // "=light" or "=dark" (the game piece's own light or dark colour), "=back" (the picture behind's colour, darkened)
  // or "#rrggbb" (Paper Cut's own)
  const char* fill;
  const char* edge;
  int thick;        // the letters' side (the remake's words are solid): in hundredths of their height
  const char* back; // a texture in file drawn behind the word (null: none), the word fitted inside it
  int pad;          // with back: the word's margin inside it, in hundredths of its size
};
const UiWordStyle& uiWordStyle(int style);
struct UiWord {
  int style;        // UiWordStyleId
  const char* key;  // the game's picture by texture-pack name
  const char* disc; // the disc file that holds it
  // what it says (UTF-8), or "@<file under the remake's msg/>#<label>": the remake's own text, read from its message
  // file at Prepare (not kept in Paper Cut)
  const char* text;
  // 0: the word fitted whole; n: the piece is n even cells side by side (a strip the game draws a tenth of at a
  // time, its digits 0-9), each character fitted into its own cell
  int cells = 0;
  // a word the game has no picture of: key is its own name in the set, made as if a game piece ownW x ownH (disc
  // is then any file the table reads anyway)
  int ownW = 0, ownH = 0;
};
const UiWord* uiWords(int& count);

struct UiSetResult {
  int made = 0, missing = 0, notOnDisc = 0, failed = 0;
  std::string error;
};
// reads a disc file by its path ("f/msgWindow.tpl") or a remake file by its RomFS path; false if missing
using UiReader = std::function<bool(const std::string& path, std::vector<uint8_t>& out)>;
// Makes the set into dir: <key>.dds (BC7 with mips) or .png per piece, and manifest.txt ("<key> done <tex>",
// "<key> missing <tex>", "<key> fail <tex>"). Pieces the table doesn't name stay the game's own.
// progress(done, total) after each row; false stops.
UiSetResult makeUiSet(const UiReader& disc, const UiReader& remake, const std::string& dir, bool dds,
                      const std::function<bool(int, int)>& progress = {});

// the recipes (for the test tool too): out has the game pieces' sizes times scale
// a balloon layer from the remake's whole picture: game = the four game pieces, out = the four made
bool fitBalloon(const hd::Image game[4], const hd::Image& remake, int scale, int flat, hd::Image out[4]);
hd::Image fitTec(const hd::Image& game, const hd::Image& remake, int scale);
hd::Image fitDiary(const hd::Image& game, const hd::Image& remake, int scale);
hd::Image fitSysTile(const hd::Image& game, const hd::Image& remake, int scale);
// the system window's four corners (top left, bottom left, top right, bottom right): shape (frame false) or frame
bool fitSysCorners(const hd::Image& remake, int scale, bool frame, hd::Image out[4]);
hd::Image fitPage(const hd::Image& remake, int scale);
// kUiBox: the inset panel's inner shadow (field) and one repeat of its dots; false when its dots don't repeat
bool fitBox(const hd::Image& remake, hd::Image& field, hd::Image& dots);
// kUiWaza: the moves panel (empty when the remake's window has no header and foot bands)
hd::Image fitWaza(const hd::Image& remake);
// kUiSort: the sort window (empty when the remake's has no foot band)
hd::Image fitSort(const hd::Image& remake);
// kUiNamePlate: the pill (lighter than the page round it) in remake, fitted to kUiNameW x kUiNameH; empty if none
hd::Image fitNamePlate(const hd::Image& remake);
// a material's shader parameter (a float3/float4 colour) from a remake UI file (its FRES), as 0-255; false if absent
bool materialColour(const uint8_t* fres, size_t size, const char* material, const char* param, uint8_t rgb[3]);
hd::Image fitContain(const hd::Image& game, const hd::Image& remake, int scale);
hd::Image fitStretch(const hd::Image& game, const hd::Image& remake, int scale);
// kUiWide: as fitStretch, the made picture 'wide' times as wide as the game piece
hd::Image fitWide(const hd::Image& game, const hd::Image& remake, int scale, int wide);
hd::Image fitPill(const hd::Image& game, const hd::Image& remake, int scale);
hd::Image fitNine(const hd::Image& game, const hd::Image& remake, int scale);
// kUiPlate: crop, paint-outs (UiRow) applied to remake first (paintOut, cropTo), then fitted to the game's outline
hd::Image fitPlate(const hd::Image& game, const hd::Image& remake, int scale);
hd::Image fitMask(const hd::Image& game, const hd::Image& remake, int scale);
// kUiChannel: the dark shape of remake's channel onto the game piece's dark shape (its intensity, I4)
hd::Image fitChannel(const hd::Image& game, const hd::Image& remake, int channel, int scale);
// kUiCell: the remake's outline onto box (x0, y0, x1, y1 in the game piece's pixels)
hd::Image fitCell(const hd::Image& game, const hd::Image& remake, const int box[4], int scale);
// a box's rows filled from the colours left and right of it (alpha kept)
void paintOut(hd::Image& img, const int box[4]);
// the remake's colours moved so their average is rgb (its shading kept)
void recolour(hd::Image& img, const uint8_t rgb[3]);
// the shape filled with one colour (alpha kept)
void fillShape(hd::Image& img, const uint8_t rgb[3]);
// the average colour of the solid parts
void meanColour(const hd::Image& img, uint8_t rgb[3]);
// the inside (further than radius from the outline) made one even colour, blended over radius / 2
void flattenInside(hd::Image& img, int radius);
// the paper in the middle (the colour there, and what is near it) made that one colour, further than inset from
// anything else; a frame of another colour round it kept
void flattenPaper(hd::Image& img, int inset);

} // namespace rtex
