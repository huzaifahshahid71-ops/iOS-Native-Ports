// Remake icons (docs/REMAKE_ICONS.md): the game's item and badge icons replaced by the Switch remake's, made once
// on the player's device from the folder they extracted from their own copy of the remake, into a texture-pack set
// (<user>/textures/_remake/<set>/). The parts that need no game: the icon table (which of the game's icon pictures
// becomes which of the remake's, names only: remake_icons_table.inc), the fit, and the set writer. Shared by the
// launcher's job (port/settings/features/remake_icons.cpp) and the test tool (tests/port/remake_tool.cpp).
#pragma once

#include "hd_core.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace rtex {

// the table's version: part of the set's folder name, so a changed table makes a new set
constexpr int kIconTableVersion = 10;
// where the icons are in an extracted remake folder (the RomFS root)
constexpr const char* kIconFile = "ui/icon/icon.bntx.zst";
// the Tattle pictures (ASTC 8x8, one per Tattle Log entry, named by the remake's own log number)
constexpr const char* kTattleFile = "ui/icon/monosiri.bntx.zst";
// the disc's picture files the table's rows come from (the root's icon.tpl, battle's shared pictures)
constexpr const char* kDiscFiles[] = {"/icon.tpl", "/battle/common/battle_common.tpl"};

// the set's parts, each its own folder and setting: items and badges (icon.tpl's item pictures), the status bar
// and other pictures shown outside menus (HP, FP, coins, Star Points, Star Power, crystal stars), battle (the
// command menu, the status bubbles, the partners' pictures, the bingo reels)
enum IconCat { kCatItems = 0, kCatHud = 1, kCatBattle = 2, kCatCount = 3 };
const char* catFolder(int cat);

// icon.bin (the disc's): each icon id with the icon.tpl images its frames draw
std::vector<std::pair<int, std::vector<int>>> iconUsers(const uint8_t* bin, size_t size, int tplCount);

// one row of the table: a picture of the game's icon.tpl (its texture-pack name, the same on every release that
// has that picture) and the remake's icon texture that stands in for it
struct IconRow {
  const char* key;    // tex1_..., without extension
  const char* remake; // the texture's name in the remake's icon set
  const char* what;   // the items and badges that show it (their internal names, for logs and the report)
  int stretch;        // 1: stretched to the frame's subject box (a spinning icon's frames), 0: its shape kept
  int cat = kCatItems;
  const char* file = nullptr;  // the remake file it is in (nullptr: kIconFile)
  const char* under = nullptr; // a picture of the same file drawn under it, filling the game's subject box (the
                               // status bubbles: the remake draws its bubble and icon apart)
  int rim = 0;                 // 1: a paper cut-out rim round it, as the game's HP faces have (withRim), its tone
                               // first brought to the game's picture's (toneLike)
};
const IconRow* iconTable(int& count);

// per-item picks: items whose game picture other items share (one row of the table above stands for them all) but
// whose remake icon is their own (the remake's item table: item.icon_id -> the UI data's icon texture). Pick i is
// written as <set>/picks/<i>.png, fitted to the game picture `key` as its row is; while the set is on the game draws
// that item through port icon PORT_ICON_REMAKE_PICK_BASE + i (port/include/port/remake_icons.h)
struct ItemPickRow {
  const char* item;   // the item's internal name (ItemData.name: "in_key_gon_03")
  const char* key;    // the game picture it shows (the table row's key)
  const char* remake; // its own icon in the remake's set
};
const ItemPickRow* itemPicks(int& count);

// the remake's icon placed as the game frames its own: the subject's box (alpha) of the remake icon scaled into the
// game icon's subject box (its centre and longest side), at scale x the game icon's size
// (stretch: filling the subject box instead, a coin's spin frames)
hd::Image fitIcon(const hd::Image& game, const hd::Image& remake, int scale, bool stretch = false);
// the scale the set uses for a game icon of this size (the remake's art is about 4x the game's)
int iconScale(int w, int h);

// a remake file by its path in the folder (kIconFile, ...), unpacked; false if it isn't there
using RemakeReader = std::function<bool(const std::string& path, std::vector<uint8_t>& out)>;

// Making the set. Inputs: the disc's picture files (kDiscFiles, those found), the remake's files (through read).
// Writes <dir>/<catFolder>/<key>.dds (BC7 with mips) or .png, and <dir>/manifest.txt (a line per row:
// "<key> done <remake>", "<key> missing <remake>" or "<key> fail <remake>"). The game's pictures the table
// doesn't name stay the game's own.
struct IconSetResult {
  int made = 0, missing = 0, notOnDisc = 0, failed = 0;
  std::string error;
};
// progress(done, total) after each icon; return false to stop
IconSetResult makeIconSet(const std::vector<std::vector<uint8_t>>& discTpls, const RemakeReader& read,
                          const std::string& dir, bool dds,
                          const std::function<bool(int, int)>& progress = {});

// The Tattle pictures: the remake's picture of each Tattle Log entry for the game's enemy kinds that are that
// entry (names only: remake_tattle_table.inc). Written as <dir>/<kind>.png, cropped to the enemy (the game frames
// it as it frames its own model) and no larger than kTattleSide; <dir>/manifest.txt as above.
constexpr int kTattleSide = 384;
struct TattleRow {
  int picture;      // the remake's picture (its log number)
  int kind;         // the game's enemy kind (BattleUnitType)
  const char* what; // the kind's name, for logs
};
const TattleRow* tattleTable(int& count);
IconSetResult makeTattleSet(const RemakeReader& read, const std::string& dir,
                            const std::function<bool(int, int)>& progress = {});

} // namespace rtex
