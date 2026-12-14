// Cheat codes and GameCube code mods dropped as mods (port/settings/features/mods_codes.cpp): Paper Cut runs its
// own build of the game, not the GameCube's code, so no Gecko or Action Replay code and no REL mod can run as it
// is. Instead the popular ones are known by their names and mapped to what Paper Cut has: a setting, a small Lua
// mod, or a pointer to its own feature; everything else is said plainly. No PowerPC is translated or run.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace modcode {

enum Kind {
  kLua,     // made into a Lua mod (lua: its code, run every frame)
  kSetting, // a setting turned on (key=value)
  kPointer, // Paper Cut's own feature for it (where)
};

struct Known {
  const char* what;  // English, through portTr: what the code does
  Kind kind;
  const char* key;   // kSetting
  const char* value;
  const char* lua;   // kLua: a Lua chunk
  const char* where; // English, through portTr: kSetting's setting, kPointer's feature
};

struct Code {
  std::string name;
  const Known* known = nullptr;
  std::string lines; // its code lines ("04xxxxxx yyyyyyyy", one per line): a code Paper Cut doesn't know may be
                     // plain writes a code mod's import can match (port/include/port/code_import.h)
};

struct CodeFile {
  bool codes = false;   // a code list at all (Dolphin's .ini sections, a Gecko .txt)
  bool compiled = false; // a .gct: compiled codes, no names
  std::vector<Code> list; // the codes (the enabled ones when the .ini names them)
};

// A code list by its text (name: the file's, for .gct/.ini/.txt).
CodeFile readCodes(const std::string& name, const std::string& text);

// A Lua mod's main.lua for the codes kLua matched ("" none).
std::string luaFor(const CodeFile& codes);

// A memory card file (.gci) of the game that holds a REL loader's mod (Infinite Pit, Practice Codes...), not a save.
struct RelGci {
  std::string file, comment; // the card file's name, its comment lines
  const char* what = nullptr;  // English: the mod it seems to be
  const char* where = nullptr; // English: Paper Cut's own feature for it, nullptr none
};
bool readRelGci(const std::string& path, RelGci& out);

} // namespace modcode
