// The mod browser and the Downloads pickup (Mods > Browse, Experimental: lab "mod_browser").
//
// Browse (port/settings/features/mods_browse.cpp) LISTS the game's mods on GameBanana from its public
// listing API: name, author, preview picture, category, likes, last update, version and region where the
// listing states them. "Get" opens the mod's own page in the player's web browser (a phone's own open-URL
// path); the player downloads the file there, themselves. Paper Cut never downloads a mod: no mod file and
// no download address is ever fetched, and nothing about the player is sent (the requests carry no more
// than a web page's: the listing's address, and its preview pictures'). The listing is kept a little while
// (mods_browse_cache.json in the user folder) and shown from there, said so, when there is no connection.
//
// Pickup (port/settings/features/mods_pickup.cpp), on computers only: the player's Downloads folder is
// looked at every few seconds while Paper Cut runs (the "Watch the Downloads folder" switch, on by default).
// A new .zip, .7z, .rar, .ttydmod, .lua, tex1_ texture or folder there that the installer recognises (a mod, a
// texture pack, a language pack, a character pack, a mod made for Dolphin) is offered: "Install <name>?"
// as a notice over the game, a banner on the Mods page and rows in the Start menu's Mods. One press installs
// it (modmgr::install: a copy; the file in Downloads stays where it is, never moved or deleted). Never a disc
// image, a disc patch or a cheat file. One that came from a mod the player opened with Get is shown by that mod's title.
//
// Tests: $TTYD_MODBROWSE_API=<file> reads the listing from a file (GameBanana's shape) instead of the
// network; a missing file is "no connection". Under $TTYD_FAST without it nothing goes out at all (the
// listing is "no connection"): tests never reach GameBanana. $TTYD_MODS_DOWNLOADS=<dir> is the Downloads
// folder. $TTYD_MODS_VIEW=browse opens the Mods tab on Browse. Logs "[modbrowse] ..." and "[pickup] ...".
#pragma once

#include <cstdint>
#include <string>
#include <vector>

struct PortPauseRow;

namespace modbrowse {

// The lab's switch: the Browse view and the pickup exist at all (portLabOn("mod_browser")).
bool available();

// The Mods tab's two views, Installed and Browse, as a row of tabs (the launcher's own, or the page's);
// true when Browse is the one shown. Call where the manager starts drawing.
bool viewSwitch(bool inLauncher, float scale);
// The Browse view, in the space left.
void draw(bool inGame, bool inLauncher, float scale);
// The way back on Browse (B, Escape): to Installed; false when Installed was shown already.
bool back();
// Browse's list is on screen (drawn last frame): the triggers page it, so the settings page's tabs leave them
// (L1 and R1 still step those). A short page (a phone on its side, a 16:9 window) puts the switch and the
// filters in a column beside the list, its rows one line tall; the list's scroll bar is wide enough for a
// finger. Tests: $TTYD_MODBROWSE_SCROLL_TEST=pad|keys|mouse|touch scrolls it by each, logs "[modbrowse] scroll".
bool takesTriggers();
// Browse is shown on a short page (its filters in a column): the page around it may keep its margins small.
bool shortPage();

// Browse shown, its search the text given (the makers' shelf's "More by them": a maker's name; the listing is
// searched here, by name, author and category, never sent anywhere).
void showSearch(const std::string& text);

// The title of a mod the player opened with Get in the last week that these names (a file's, its
// mod.json's) match, else "".
std::string openedTitle(const std::vector<std::string>& names);

// --- pickup ---

struct Offer {
  std::string path;  // the file or folder in Downloads
  std::string name;  // as shown: the matched mod's title, else its mod.json name, else the file's
  std::string kind;  // English: "a mod", "a texture pack", "a language pack", "a Lua mod"...
  bool fromBrowser = false; // name is a mod's opened with Get
  bool canInstall = true;   // false: shown so the player knows what to do (none today: every offer installs)
};
// The offers now, oldest first.
std::vector<Offer> offers();
// Installs the offer at path (a copy), or puts it aside without installing; either way it isn't offered again.
void installOffer(const std::string& path);
void dismissOffer(const std::string& path);

// Each UI frame (the launcher's Mods tab, the settings page): the watcher started or stopped as its switch says.
void pickupTick();
// The offers as a banner (the Mods page, both views): Install, Not now.
void pickupBanner(bool inLauncher, float scale);
// The Start menu's Mods form: a row per offer (Install <name>) and Browse mods..., from id base on; and
// what a row's A does (nullptr when id isn't one of these, with *handled false).
int formRows(PortPauseRow* out, int max, int base);
const char* formAct(int id, int dir, int base, bool* handled);

} // namespace modbrowse

// Platform parts (port/settings/features/mods_browse_os.cpp).
namespace modbrowse_os {
// A preview picture (JPEG, WebP, PNG...) decoded to RGBA, at most maxSide across (scaled down); false when
// this platform has no decoder for it (the row shows a tile instead).
bool decode(const std::vector<uint8_t>& bytes, int maxSide, int& w, int& h, std::vector<uint8_t>& rgba);
// The player's Downloads folder ("" on a phone, a tablet or the browser build: no pickup there).
std::string downloadsDir();
} // namespace modbrowse_os
