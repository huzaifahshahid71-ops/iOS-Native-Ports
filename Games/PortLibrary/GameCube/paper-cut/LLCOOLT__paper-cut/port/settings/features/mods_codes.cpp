// Cheat codes and GameCube code mods dropped as mods (port/settings/mods_codes.h): known by their names, mapped to
// Paper Cut's own settings, Lua or features. Nothing of the codes themselves is run or translated.
#include "../mods_codes.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cstring>
#include <map>
#include <set>

namespace modcode {

namespace {

std::string lower(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

std::string trim(const std::string& s) {
  size_t a = 0, b = s.size();
  while (a < b && static_cast<unsigned char>(s[a]) <= ' ') {
    a++;
  }
  while (b > a && static_cast<unsigned char>(s[b - 1]) <= ' ') {
    b--;
  }
  return s.substr(a, b - a);
}

// The known codes, first match wins (so "partner infinite HP" is the partner's, not Mario's). Each is known by
// words in its name as the popular code lists name them.
struct Entry {
  const char* words[10];
  Known known;
};

const Entry kTable[] = {
    {{"partner hp", "partner's hp", "partners hp", "infinite partner", "partner infinite"},
     {"Infinite partner HP: the partner's HP stays full", kLua, nullptr, nullptr,
      "ttyd.on(\"frame\", function()\n  local p = player.partner_stats()\n"
      "  if p and p.id and p.hp < p.max_hp then player.set_partner_hp(p.id, p.max_hp) end\nend)\n",
      nullptr}},
    {{"infinite hp", "inf hp", "infinite health", "always max hp", "max hp always", "god mode", "invincib",
      "never die", "no damage", "hp never"},
     {"Infinite HP: Mario's HP stays full", kLua, nullptr, nullptr,
      "ttyd.on(\"frame\", function()\n  local s = player.stats()\n"
      "  if s and s.hp < s.max_hp then player.set_hp(s.max_hp) end\nend)\n",
      nullptr}},
    {{"infinite fp", "inf fp", "infinite flower", "always max fp", "max fp always", "fp never"},
     {"Infinite FP: Mario's FP stays full", kLua, nullptr, nullptr,
      "ttyd.on(\"frame\", function()\n  local s = player.stats()\n"
      "  if s and s.fp < s.max_fp then player.set_fp(s.max_fp) end\nend)\n",
      nullptr}},
    {{"max coins", "infinite coins", "inf coins", "999 coins", "coins 999", "always 999", "coin modifier"},
     {"Max coins: Mario keeps 999 coins", kLua, nullptr, nullptr,
      "ttyd.on(\"frame\", function()\n  local s = player.stats()\n"
      "  if s and s.coins < 999 then player.set_coins(999) end\nend)\n",
      nullptr}},
    {{"moon jump", "levitate", "fly ", "flying", "float", "high jump", "super jump"},
     {"Moon jump", kSetting, "fun_moon_gravity", "1", nullptr, "Moon gravity (Settings > Extras)"}},
    {{"walk speed", "run speed", "speed hack", "super speed", "move faster", "speed modifier", "fast walk",
      "faster walk", "speed boost", "turbo"},
     {"Faster walking", kSetting, "walk_boost", "1", nullptr,
      "Walk-speed boost: hold the Boost key or button (Settings > Helpers)"}},
    {{"text speed", "fast text", "instant text", "text skip", "faster text", "quick text"},
     {"Faster text", kSetting, "fast_field_text", "1", nullptr, "Faster text outside battle (Settings > Helpers)"}},
    {{"walk through walls", "no clip", "noclip", "wall clip", "collision off", "no collision"},
     {"Walk through walls", kPointer, nullptr, nullptr, nullptr, "Noclip, in Tools > Developer tools"}},
    {{"widescreen", "16:9", "16x9", "wide screen"},
     {"Widescreen", kPointer, nullptr, nullptr, nullptr,
      "Paper Cut draws widescreen itself: Settings > Display > Aspect ratio"}},
    {{"60fps", "60 fps", "60hz", "60 hz", "frame rate", "framerate", "fps"},
     {"60 FPS", kPointer, nullptr, nullptr, nullptr, "Settings > Display > Frame rate (60 and more)"}},
    {{"skip intro", "skip opening", "skip prologue", "skip cutscene", "cutscene skip", "skip scene", "skip the intro"},
     {"Skipping scenes", kPointer, nullptr, nullptr, nullptr,
      "Skip any scene (Settings > Helpers) and Start in Rogueport (Settings > Adventure)"}},
    {{"auto action", "action commands always", "always succeed", "perfect action", "auto guard", "auto superguard",
      "always superguard", "always guard", "auto stylish", "always stylish"},
     {"Action commands done for you", kPointer, nullptr, nullptr, nullptr,
      "Action commands: attacks and guards (Settings > Accessibility)"}},
    {{"star point", "experience", " exp", "exp ", "level 99", "max level", "level up"},
     {"Star Points and levels", kPointer, nullptr, nullptr, nullptr,
      "Star Points from battles (Settings > Adventure), and Tools > Stats"}},
    {{"star power", "infinite sp", "max sp", "inf sp", "special moves", "badge point", "infinite bp", "max bp",
      "star piece", "shine sprite"},
     {"Star Power, Badge Points, Star Pieces or Shine Sprites", kPointer, nullptr, nullptr, nullptr,
      "Tools > Stats sets each of them"}},
    {{"all badges", "have all badges", "all items", "item modifier", "badge modifier", "inventory", "infinite items",
      "item slot", "badge slot", "key items"},
     {"Items and badges", kPointer, nullptr, nullptr, nullptr, "Tools > Items gives any item or badge"}},
    {{"warp", "map select", "room select", "level select", "stage select", "map modifier", "debug menu",
      "teleport"},
     {"Warps and map select", kPointer, nullptr, nullptr, nullptr, "Tools > Warp to a room"}},
    {{"enemy hp", "enemies have", "one hit kill", "1 hit kill", "ohko", "hard mode", "enemy attack", "enemies deal",
      "difficulty", "enemy damage"},
     {"Enemy strength", kPointer, nullptr, nullptr, nullptr,
      "Enemy HP and Enemy attack (Settings > Adventure), and the Challenges tab"}},
    {{"rng", "random"},
     {"Random numbers", kPointer, nullptr, nullptr, nullptr, "Fixed random numbers, in Tools"}},
    {{"timer", "igt", "in-game time", "frame advance", "frame counter"},
     {"Timers and frame advance", kPointer, nullptr, nullptr, nullptr,
      "The speedrun timer and frame advance, in Tools"}},
    {{"pit of 100", "pit floor", "pit 100", "100 trials"},
     {"The Pit of 100 Trials", kPointer, nullptr, nullptr, nullptr,
      "The Endless Pit and Pit of 1000 modes (Modes), and Tools > Warp to a room for any floor"}},
    {{"collision", "hitbox", "debug", "show position", "coordinates"},
     {"Debug views", kPointer, nullptr, nullptr, nullptr, "The developer view, in Tools > Developer tools"}},
};

bool hexWord(const std::string& s, size_t at, size_t len) {
  if (s.size() < at + len) {
    return false;
  }
  for (size_t i = at; i < at + len; i++) {
    if (!std::isxdigit(static_cast<unsigned char>(s[i]))) {
      return false;
    }
  }
  return true;
}

// a line of a code: Gecko's "04XXXXXX YYYYYYYY", or Action Replay's "XXXX-XXXX-XXXXX"
bool codeLine(const std::string& l) {
  if (l.size() == 17 && hexWord(l, 0, 8) && (l[8] == ' ' || l[8] == '\t') && hexWord(l, 9, 8)) {
    return true;
  }
  return l.size() == 15 && hexWord(l, 0, 4) && l[4] == '-' && hexWord(l, 5, 4) && l[9] == '-' &&
         std::all_of(l.begin() + 10, l.end(), [](char c) { return std::isalnum(static_cast<unsigned char>(c)); });
}

// "$Infinite HP [someone]" -> "Infinite HP"
std::string codeName(std::string l) {
  l = trim(l);
  if (!l.empty() && l[0] == '$') {
    l = trim(l.substr(1));
  }
  if (!l.empty() && l.back() == ']') {
    const size_t open = l.rfind('[');
    if (open != std::string::npos && open > 0) {
      l = trim(l.substr(0, open));
    }
  }
  return l;
}

const Known* match(const std::string& name) {
  const std::string l = " " + lower(name) + " ";
  for (const Entry& e : kTable) {
    for (const char* w : e.words) {
      if (w != nullptr && l.find(w) != std::string::npos) {
        return &e.known;
      }
    }
  }
  return nullptr;
}

std::vector<std::string> lines(const std::string& text) {
  std::vector<std::string> out;
  size_t at = 0;
  while (at <= text.size()) {
    const size_t end = std::min(text.find('\n', at), text.size());
    out.push_back(trim(text.substr(at, end - at)));
    at = end + 1;
  }
  return out;
}

} // namespace

CodeFile readCodes(const std::string& name, const std::string& text) {
  CodeFile out;
  static const unsigned char kGct[8] = {0x00, 0xD0, 0xC0, 0xDE, 0x00, 0xD0, 0xC0, 0xDE};
  if (text.size() >= 8 && std::memcmp(text.data(), kGct, 8) == 0) {
    out.codes = out.compiled = true;
    return out;
  }
  const std::string lname = lower(name);
  const bool ini = text.find("[Gecko") != std::string::npos || text.find("[ActionReplay") != std::string::npos;
  if (ini) {
    // Dolphin's game settings: [Gecko] and [ActionReplay] name each code with "$"; [*_Enabled] the ones turned on
    std::vector<std::string> all;
    std::map<std::string, std::string> body;
    std::set<std::string> enabled;
    std::string section;
    for (const std::string& l : lines(text)) {
      if (!l.empty() && l[0] == '[' && l.back() == ']') {
        section = lower(l);
        continue;
      }
      if (!l.empty() && l[0] != '$' && section == "[gecko]" && !all.empty() && codeLine(l)) {
        body[all.back()] += l + "\n";
        continue;
      }
      if (l.empty() || l[0] != '$') {
        continue;
      }
      if (section == "[gecko]" || section == "[actionreplay]") {
        all.push_back(codeName(l));
      } else if (section == "[gecko_enabled]" || section == "[actionreplay_enabled]") {
        enabled.insert(codeName(l));
      }
    }
    out.codes = !all.empty();
    for (const std::string& n : all) {
      if (enabled.empty() || enabled.count(n) != 0) {
        out.list.push_back({n, match(n), body[n]});
      }
    }
    return out;
  }
  if (lname.size() < 4 || (lname.compare(lname.size() - 4, 4, ".txt") != 0 &&
                           lname.compare(lname.size() - 4, 4, ".ini") != 0)) {
    return out;
  }
  // a code list as text (Nintendont's and Swiss's G8ME01.txt, a code site's list): a name, then its code lines
  std::string last;
  bool inCode = false;
  for (const std::string& l : lines(text)) {
    if (codeLine(l)) {
      if (!inCode && !last.empty()) {
        const std::string n = codeName(last);
        out.list.push_back({n, match(n)});
      }
      if (!out.list.empty()) {
        out.list.back().lines += l + "\n";
      }
      inCode = true;
      out.codes = true;
      continue;
    }
    inCode = false;
    if (!l.empty() && l[0] != '*' && l[0] != '#') {
      last = l;
    }
  }
  return out;
}

std::string luaFor(const CodeFile& codes) {
  std::string lua;
  std::set<const Known*> done;
  for (const Code& c : codes.list) {
    if (c.known != nullptr && c.known->kind == kLua && done.insert(c.known).second) {
      lua += "-- " + c.name + "\n" + c.known->lua + "\n";
    }
  }
  if (lua.empty()) {
    return lua;
  }
  return "-- Made by Paper Cut from a cheat code list: the codes it knows, done in Lua (docs/LUA_MODDING.md).\n\n" +
         lua;
}

bool readRelGci(const std::string& path, RelGci& out) {
  SDL_IOStream* io = SDL_IOFromFile(path.c_str(), "rb");
  if (io == nullptr) {
    return false;
  }
  uint8_t h[0x40] = {};
  const bool ok = SDL_ReadIO(io, h, sizeof(h)) == sizeof(h);
  char comment[65] = {};
  if (ok) {
    const uint32_t at = (static_cast<uint32_t>(h[0x3C]) << 24) | (h[0x3D] << 16) | (h[0x3E] << 8) | h[0x3F];
    if (SDL_SeekIO(io, 0x40 + static_cast<Sint64>(at), SDL_IO_SEEK_SET) >= 0) {
      SDL_ReadIO(io, comment, 64);
    }
  }
  SDL_CloseIO(io);
  if (!ok || std::memcmp(h, "G8M", 3) != 0) {
    return false;
  }
  char file[33] = {};
  std::memcpy(file, h + 8, 32);
  out.file = file;
  for (char& c : comment) {
    if (c == '\0') {
      c = ' ';
    }
  }
  comment[64] = '\0';
  out.comment = trim(comment);
  // the game's own saves are "mariost_save_file"; a REL loader's mod is the card file "rel" (or names itself so)
  const std::string f = lower(out.file);
  if (f.find("rel") == std::string::npos || f.find("mariost") != std::string::npos) {
    return false;
  }
  const std::string all = lower(out.file + " " + out.comment + " " + path);
  if (all.find("pit") != std::string::npos) {
    out.what = "Infinite Pit";
    out.where = "the Endless Pit and Pit of 1000 modes (Modes)";
  } else if (all.find("practice") != std::string::npos) {
    out.what = "Practice Codes";
    out.where = "the Tools tab: warps, practice states, timers, frame advance";
  } else if (all.find("shuffl") != std::string::npos || all.find("random") != std::string::npos) {
    out.what = "a randomizer";
    out.where = "the Randomizer mode (Modes)";
  } else {
    out.what = "a REL mod";
  }
  return true;
}

} // namespace modcode
