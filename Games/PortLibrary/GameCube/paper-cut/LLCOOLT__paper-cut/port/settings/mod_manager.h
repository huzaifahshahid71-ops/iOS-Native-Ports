// The mod manager's logic (port/settings/features/mods_install.cpp), apart
// from its drawing (port/settings/features/mods_manager.cpp: the launcher's
// Mods tab, the settings page's, the Start menu's): installs from a file or
// folder dropped on the window or picked, their progress and results, and
// the drop being dragged over the window. Only the player's own files: nothing
// is ever downloaded. The list itself is port/include/port/mods.h's.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace modmgr {

// A file or folder to install, as given (a dropped path, a picked one, an
// Android content:// URI): queued, installed on a worker thread in order.
// What it can be: a mod folder or .ttydmod/.zip (mod.json), a character pack (character.txt), a language pack
// (a folder or zip with lang/pack.txt), a folder or zip of mods, a Dolphin
// texture pack's folder or zip (made a mod of its own), a .lua file (made a
// Lua mod), or a texture file (to the textures folder). A mod with the id
// of one installed replaces it; the one replaced goes to <user>/mods_old.
void install(const std::string& path);

// The system's file or folder dialog, its choices installed. The desktop has
// both; Android both (content URIs; a folder from its own folder picker, its
// files copied in); iOS the document picker's.
bool canPickFiles();
bool canPickFolder();
void pickFiles();
void pickFolder();

struct Progress {
  bool busy = false;
  std::string item;     // the file or folder being installed (its name)
  uint64_t done = 0;    // bytes copied of it so far
  uint64_t total = 0;   // and in all (0: not known yet)
  int waiting = 0;      // more queued after it
};
Progress progress();

// One install's outcome, newest last: what was installed, updated, or why not.
struct Result {
  bool ok = false;
  std::string text; // English, with the mod's name in it: shown as it is
  uint64_t ticks = 0;
};
std::vector<Result> results();
void clearResults();

// Each UI frame: an install that finished reads the mods folder again (and the
// language packs, for a pack); true when the list changed.
bool poll();

// Files being dragged over the window now (SDL's drop events), and when a drop
// came in (SDL ticks, 0 never): the launcher shows its Mods tab then.
bool dragging();
uint64_t droppedAt();

// After a change from the list (on, off, the order, removed): the language
// packs read again when a pack is involved, so the menus follow at once.
void listChanged(unsigned kinds);

// What install(path) would make of path, read without copying, unpacking or moving anything (the mod browser's
// Downloads pickup); safe off the main thread. A folder, .zip/.ttydmod, .lua or texture file, a disc patch or a plain
// disc image of the game (the player's own discs excluded); a compressed image, a .7z or .rar (not unpacked: the
// player unpacks it and adds the folder) is ok = false with why (English).
enum RecognisedKind : unsigned {
  kRecognisedNone,
  kRecognisedMod,         // mod.json
  kRecognisedLangPack,    // lang/pack.txt
  kRecognisedModFolder,   // a folder of mods (each installed)
  kRecognisedTexturePack, // Dolphin's tex1_ names (made a mod)
  kRecognisedTexture,     // one texture file (to the textures folder)
  kRecognisedLua,         // one .lua (made a Lua mod)
  kRecognisedDiscFiles,   // an extracted disc's files, a mod made for Dolphin (made a mod: overlay/)
  kRecognisedRiivolution, // the same with a Riivolution XML (its files only)
  kRecognisedDiscPatch,   // a patch for the disc image (xdelta, BPS, IPS, PPF): the files it changes made a mod
  kRecognisedDiscImage,   // a modded plain disc image: the files it changes from the player's disc made a mod
  kRecognisedCodes,       // a cheat code list (Dolphin's .ini, a Gecko .txt): known codes made a Lua mod or settings
  kRecognisedCharPack,    // character.txt: a Play as look (kept as it is; the game reads it at its start)
};
struct Recognised {
  bool ok = false;
  unsigned kind = kRecognisedNone;
  std::string name, id; // as installed (the id a mod.json's, or the one the install would give it)
  std::string why;      // not ok: why not
};
Recognised recognise(const std::string& path);

// How much of a mod made from a GameCube code mod applies (PortModInfo.applies), in the menu language: "Applies
// fully", or "Partly applies: N changes don't run"; "" for any other mod. *full: it applies fully.
std::string appliesWords(int index, bool* full = nullptr);

} // namespace modmgr
