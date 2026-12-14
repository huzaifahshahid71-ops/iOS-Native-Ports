// The mod formats the mod manager's installs recognise beyond Paper Cut's own (mod.json): the shapes mods for the
// GameCube game ship in for Dolphin (port/settings/features/mods_formats.cpp). Each is read for what it holds and
// made a Paper Cut mod around it by port/settings/features/mods_install.cpp. Only the player's own files: nothing
// is downloaded, and nothing of the disc is kept but what a mod changes.
#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace modfmt {

// A dropped zip's or folder's files: '/' paths from its top (no folders), with their sizes.
using FileList = std::vector<std::pair<std::string, uint64_t>>;

// The player's disc's files (lower-case disc path "/a/x.tpl" and size), read from the disc the game has open, else
// the plain disc image played last (last_disc.txt; a compressed image's file table can't be read). known: false
// when neither could be read (then only the game's own top-level folder names are known).
struct DiscIndex {
  bool known = false;
  std::vector<std::pair<std::string, uint64_t>> files; // sorted by path
  std::vector<std::string> tops;                       // its top-level folders, lower case
  std::map<std::string, std::string> cased;            // lower-case path -> as the disc writes it ("/msg/US/x")
  bool has(const std::string& lowerPath) const;
  bool hasTop(const std::string& lowerName) const;
};
DiscIndex readDiscIndex(const std::string& userDir);

// An extracted disc's file tree (a "disc-file mod", as GameBanana's mods for Dolphin come: the files to put in the
// disc with GC Rebuilder): its root under a top folder named root/ (GC Rebuilder), files/ or DATA/files/
// (Dolphin's Extract Entire Disc, Riivolution's packs), maybe in one wrapper folder; or the disc's own top-level
// folders (a/, msg/, sound/...) or files at the top, or in one wrapper folder.
// Up to 4 folders deep; when a zip holds several trees (a main one and options beside it: "Mario Fix/a/..."), the
// one with most files is the mod and each other is an option (options), installed as a mod of its own, off.
// Files at a root's top that the disc has elsewhere by name (one of that name, else one of that name and size)
// go where the disc has them.
struct DiscTree {
  bool found = false;
  std::string prefix;               // where the disc's root is in the list ("Rosalina/root/", "")
  std::string label;                // an option's name (its folder: "Mario Fix"); "" for the main tree
  std::vector<std::pair<std::string, std::string>> map; // each file: its path in the list -> its disc path (no '/'
                                                        // in front)
  std::vector<DiscTree> options;    // the other trees beside the main one
  std::vector<std::string> skipped; // paths under prefix that aren't disc files (a readme, GC Rebuilder's
                                    // &&SystemData): left out of the overlay
  std::string riivolution;          // a Riivolution XML's path in the list, or ""
  std::vector<std::string> games;   // the versions its msg/ folders are for (G8ME01...); empty: any
  std::vector<std::string> unknown; // disc paths not on the player's disc (added files, or a typo)
  int files = 0;                    // files going to the overlay
  bool checked = false;             // checked against the player's disc's file list
  int memoryPatches = 0;            // a Riivolution XML's <memory> patches (code: not applied)
};
DiscTree detectDiscTree(const FileList& list, const DiscIndex& disc);

// A Riivolution pack by its XML (xml: the text of the list's file xmlPath, under riivolution/): its patches'
// <folder> and <file> entries mapped onto the disc from the SD card's root (the folder holding riivolution/),
// by path, or by name where the XML names only a file; the <memory> patches counted. Each choice of its options is
// a tree (the patches no choice names together are one): the largest the mod, the others its options. Not found
// when no file maps (then the files/ tree, if any, is used as a plain disc tree).
DiscTree detectRiivolution(const FileList& list, const std::string& xmlPath, const std::string& xml,
                           const DiscIndex& disc);

// A folder's files as a FileList (links and junctions left out, as the installs' copies leave them).
FileList listFolder(const std::string& dir);

// The mod.json description of a disc-file mod (in the player's language as installed): its file count, the
// Riivolution note, the unknown files.
std::string discTreeDescription(const DiscTree& tree);

} // namespace modfmt
