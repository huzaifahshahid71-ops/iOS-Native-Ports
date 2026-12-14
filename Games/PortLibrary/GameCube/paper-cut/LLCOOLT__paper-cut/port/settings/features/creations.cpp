// Your creations as a mod, and a starter mod (idea ballot 2; port/settings/creations.h).
//
// Bundling: what the player made in Paper Cut's makers (the level editor's levels, the Trouble editor's Troubles,
// the Battle maker's battles, the Enemy maker's enemies) goes into one mod folder with a name and a picture, to
// share as one thing instead of many codes. Each is copied as it is: a code a line (troubles.txt, battles.txt,
// enemies.txt) and the level files, under creations/.
//
// A creations mod turned on (one the player was sent): what it holds joins the player's own lists, once (by its
// content: a newer version of the same mod adds what's new), the codes already there left alone and each list's
// limit kept; the makers' lists read again so they show at once. Turned off later, what joined stays (it is the
// player's now, to keep or delete in its maker). A notice says what joined and where.
//
// New mod (Mods > New mod): a folder that works at once, with one example of each kind and a README.
#include "../creations.h"
#include "../file_util.h"
#include "../hd/hd_core.h"

#include "port/discover.h"
#include "port/mods.h"
#include "port/photo.h"
#include "port/png_read.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/tr.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <vector>

// the makers' lists, read again after creations joined (battle_maker.cpp, battlex.cpp)
void portBattleMakerReload();
void portEnemyMakerReload();

namespace {

constexpr int kTroublesMax = 64; // (player_trouble_pc.c LIST_MAX)
constexpr int kBattlesMax = 64;  // (battle_maker.cpp kListMax)
constexpr int kEnemiesMax = 8;   // (PORT_VARIANT_ARMED_MAX)
constexpr const char* kLists[3][2] = {
    {"troubles.txt", "PCTROUBLE"}, {"battles.txt", "PCBATTLE"}, {"enemies.txt", "PCFOE"}};
constexpr int kListMax[3] = {kTroublesMax, kBattlesMax, kEnemiesMax};

std::string userPath(const char* name) { return portfile::join(portSettingsUserPath(), name); }

// a list file's codes (its comments and blank lines left out), those starting with prefix
std::vector<std::string> codes(const std::string& text, const char* prefix) {
  std::vector<std::string> out;
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string::npos) {
      end = text.size();
    }
    std::string line = text.substr(at, end - at);
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
      line.pop_back();
    }
    if (line.compare(0, std::strlen(prefix), prefix) == 0) {
      out.push_back(line);
    }
    at = end + 1;
  }
  return out;
}

std::vector<std::string> levelFiles(const std::string& dir) {
  std::vector<std::string> out;
  int n = 0;
  char** names = SDL_GlobDirectory(dir.c_str(), "*.pclevel", 0, &n);
  for (int i = 0; names != nullptr && i < n && i < 1000; i++) {
    out.push_back(names[i]);
  }
  SDL_free(names);
  std::sort(out.begin(), out.end());
  return out;
}

std::string jsonText(const std::string& s) {
  std::string out;
  for (const char c : s) {
    if (c == '"' || c == '\\') {
      out += '\\';
      out += c;
    } else if (static_cast<unsigned char>(c) >= 0x20) {
      out += c;
    }
  }
  return out;
}

// a folder's name from the mod's name: letters, digits and dashes, lower case
std::string slug(const std::string& name) {
  std::string out;
  for (const char c : name) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (std::isalnum(u) && u < 0x80) {
      out += char(std::tolower(u));
    } else if (!out.empty() && out.back() != '-') {
      out += '-';
    }
  }
  while (!out.empty() && out.back() == '-') {
    out.pop_back();
  }
  if (out.size() > 40) {
    out.resize(40);
  }
  return out.empty() ? "my-creations" : out;
}

// a mod.json's "id" (no JSON reader needed for our own and simple ones: the first "id": "...")
std::string manifestId(const std::string& json) {
  const size_t key = json.find("\"id\"");
  const size_t open = key == std::string::npos ? key : json.find('"', json.find(':', key) + 1);
  const size_t close = open == std::string::npos ? open : json.find('"', open + 1);
  return close == std::string::npos ? std::string() : json.substr(open + 1, close - open - 1);
}

// the newest picture of the player's (photo mode's, a screenshot), or ""
std::string newestPicture() {
  std::string best;
  SDL_Time bestAt = 0;
  for (const char* dir : {portPhotoFolder(), portPhotoOldFolder()}) {
    int n = 0;
    char** names = SDL_GlobDirectory(dir, "*.png", 0, &n);
    for (int i = 0; names != nullptr && i < n; i++) {
      const std::string path = portfile::join(dir, names[i]);
      SDL_PathInfo info{};
      if (SDL_GetPathInfo(path.c_str(), &info) && info.modify_time >= bestAt) {
        bestAt = info.modify_time;
        best = path;
      }
    }
    SDL_free(names);
  }
  return best;
}

// a picture cut square from its middle and made 128 x 128 (a box filter: each texel the average of its square)
bool iconFrom(const std::string& path, std::vector<uint8_t>& png) {
  const std::vector<uint8_t> bytes = portfile::readAll(path);
  int w = 0, h = 0;
  uint8_t* px = nullptr;
  if (bytes.empty() || !portPngRead(bytes.data(), bytes.size(), &w, &h, &px) || w <= 0 || h <= 0) {
    return false;
  }
  const int side = std::min(w, h), x0 = (w - side) / 2, y0 = (h - side) / 2;
  constexpr int kSize = 128;
  hd::Image img;
  img.resize(kSize, kSize);
  for (int y = 0; y < kSize; y++) {
    for (int x = 0; x < kSize; x++) {
      const int sx0 = x0 + x * side / kSize, sx1 = std::max(sx0 + 1, x0 + (x + 1) * side / kSize);
      const int sy0 = y0 + y * side / kSize, sy1 = std::max(sy0 + 1, y0 + (y + 1) * side / kSize);
      unsigned sum[4] = {}, count = 0;
      for (int sy = sy0; sy < sy1; sy++) {
        for (int sx = sx0; sx < sx1; sx++) {
          const uint8_t* p = px + (size_t(sy) * size_t(w) + size_t(sx)) * 4;
          for (int c = 0; c < 4; c++) {
            sum[c] += p[c];
          }
          count++;
        }
      }
      uint8_t* out = img.at(x, y);
      for (int c = 0; c < 4; c++) {
        out[c] = uint8_t(count != 0 ? sum[c] / count : 0);
      }
      out[3] = 255;
    }
  }
  std::free(px);
  png = hd::encodePng(img);
  return !png.empty();
}

// --- joining a creations mod's lists ---

uint32_t fnv(const std::vector<uint8_t>& bytes, uint32_t h) {
  for (const uint8_t b : bytes) {
    h = (h ^ b) * 16777619u;
  }
  return h;
}

std::string joinedPath() { return portfile::join(portModsDir(), "creations_joined.txt"); }

// one creations mod's contents joined into the player's lists; the counts added in *added
void join(int index, int added[4]) {
  // levels: each file not already there (by name, or by the same contents under another name)
  const std::string levels = userPath("levels");
  SDL_CreateDirectory(levels.c_str());
  std::set<std::string> have;
  for (const std::string& f : levelFiles(levels)) {
    have.insert(portfile::readFile(portfile::join(levels, f)));
  }
  for (const std::string& rel : portModsFiles(index, "creations/levels/")) {
    if (rel.size() < 9 || rel.compare(rel.size() - 8, 8, ".pclevel") != 0) {
      continue;
    }
    std::vector<uint8_t> bytes;
    if (!portModsReadFile(index, rel, bytes)) {
      continue;
    }
    const std::string text(bytes.begin(), bytes.end());
    if (have.count(text) != 0) {
      continue;
    }
    std::string base = rel.substr(rel.find_last_of('/') + 1);
    base.resize(base.size() - 8);
    if (base.size() > 32) {
      base.resize(32);
    }
    std::string name = base;
    for (int k = 2; SDL_GetPathInfo(portfile::join(levels, name + ".pclevel").c_str(), nullptr) && k < 100; k++) {
      name = base + "-" + std::to_string(k);
    }
    if (portfile::writeAll(portfile::join(levels, name + ".pclevel"), text.data(), text.size())) {
      have.insert(text);
      added[0]++;
    }
  }
  // the code lists: each code not already there, up to the list's limit
  for (int l = 0; l < 3; l++) {
    std::vector<uint8_t> bytes;
    if (!portModsReadFile(index, std::string("creations/") + kLists[l][0], bytes)) {
      continue;
    }
    const std::string path = userPath(kLists[l][0]);
    std::string mine = portfile::readFile(path);
    std::vector<std::string> now = codes(mine, kLists[l][1]);
    bool changed = false;
    for (const std::string& code : codes(std::string(bytes.begin(), bytes.end()), kLists[l][1])) {
      if (int(now.size()) >= kListMax[l]) {
        break;
      }
      if (std::find(now.begin(), now.end(), code) != now.end()) {
        continue;
      }
      if (!mine.empty() && mine.back() != '\n') {
        mine += '\n';
      }
      mine += code + "\n";
      now.push_back(code);
      added[l + 1]++;
      changed = true;
    }
    if (changed) {
      portfile::writeAll(path, mine.data(), mine.size());
    }
  }
}

// the creations mods on now, and their contents' marks ("id hash"), joined once each
void joinAll() {
  std::string joined = portfile::readFile(joinedPath());
  int added[4] = {};
  std::string names;
  bool any = false;
  for (int i = 0; i < portModsCount(); i++) {
    const PortModInfo* mod = portModsGet(i);
    if (mod == nullptr || !mod->enabled || mod->error != nullptr || !(mod->kinds & PORT_MOD_KIND_CREATIONS)) {
      continue;
    }
    uint32_t h = 2166136261u;
    for (const std::string& rel : portModsFiles(i, "creations/")) {
      std::vector<uint8_t> bytes;
      portModsReadFile(i, rel, bytes);
      h = fnv(std::vector<uint8_t>(rel.begin(), rel.end()), h);
      h = fnv(bytes, h);
    }
    char mark[160];
    std::snprintf(mark, sizeof(mark), "%s %08x", mod->id, h);
    if (joined.find(std::string(mark) + "\n") != std::string::npos) {
      continue;
    }
    const int before = added[0] + added[1] + added[2] + added[3];
    join(i, added);
    joined += std::string(mark) + "\n";
    any = true;
    if (added[0] + added[1] + added[2] + added[3] > before) {
      names += names.empty() ? mod->name : std::string(", ") + mod->name;
    }
    std::printf("[creations] joined %s: %d levels, %d Troubles, %d battles, %d enemies so far\n", mod->id, added[0],
                added[1], added[2], added[3]);
    std::fflush(stdout);
  }
  if (!any) {
    return;
  }
  portfile::writeAll(joinedPath(), joined.data(), joined.size());
  if (added[2] > 0) {
    portBattleMakerReload();
  }
  if (added[3] > 0) {
    portEnemyMakerReload();
  }
  const int total = added[0] + added[1] + added[2] + added[3];
  if (total > 0) {
    char english[256];
    std::snprintf(english, sizeof(english),
                  "From %s: %d levels, %d Troubles, %d battles and %d enemies joined your own, in their makers.",
                  names.c_str(), added[0], added[1], added[2], added[3]);
    const char* shown = portTrf("From %s: %d levels, %d Troubles, %d battles and %d enemies joined your own, in their "
                                "makers.",
                                names.c_str(), added[0], added[1], added[2], added[3]);
    portSaveStateNoticeMade(shown, english);
  }
}

// --- the starter mod's texture: a HUD bar's (the field's HP and FP bar, tex1_168x32_74d66d42680fcdc4_14: one name on
// every release, icon.tpl's two 168x32 pictures being the same data on the JP, US and EU discs, checked 11-30), drawn
// here: a rounded bar in two greens, its edge darker, the outside clear ---
std::vector<uint8_t> starterTexture() {
  constexpr int kW = 168, kH = 32;
  hd::Image img;
  img.resize(kW, kH);
  const float r = 14.f;
  for (int y = 0; y < kH; y++) {
    for (int x = 0; x < kW; x++) {
      // the distance outside the rounded rectangle (negative inside)
      const float cx = std::clamp(float(x) + 0.5f, r + 1.f, float(kW) - r - 1.f);
      const float cy = std::clamp(float(y) + 0.5f, r + 1.f, float(kH) - r - 1.f);
      const float d = std::hypot(float(x) + 0.5f - cx, float(y) + 0.5f - cy) - r;
      uint8_t* p = img.at(x, y);
      if (d > 1.f) {
        p[0] = p[1] = p[2] = p[3] = 0;
        continue;
      }
      const float edge = d > -2.5f ? 1.f : 0.f;
      const float t = float(y) / float(kH - 1);
      p[0] = uint8_t(edge ? 20 : 60 + 40 * (1.f - t));
      p[1] = uint8_t(edge ? 90 : 170 + 50 * (1.f - t));
      p[2] = uint8_t(edge ? 40 : 90 + 30 * (1.f - t));
      p[3] = uint8_t(d > 0.f ? 255.f * (1.f - d) : 255.f);
    }
  }
  return hd::encodePng(img);
}

constexpr const char* kStarterJson = R"({
  "id": "my.first-mod",
  "name": "My first mod",
  "version": "1.0",
  "author": "You",
  "description": "A starter mod made by Mods > New mod: one example of each kind. README.txt says what each file does.",
  "options": [
    {"key": "show_hello", "label": "Show the hello line", "type": "bool", "default": true,
     "note": "An option of this mod's own: lua/main.lua reads it with ttyd.option."}
  ]
}
)";

constexpr const char* kStarterLua = R"(-- My first mod's script (docs/LUA_MODDING.md). It runs while the mod is on.
-- ttyd.option reads one of the mod's own settings (mod.json "options"; they show under the mod's name on the
-- Mods page and in the Start menu's Mods page).

ttyd.log("My first mod is running")

ttyd.on("hud", function()
  if ttyd.option("show_hello", 1) ~= 0 then
    hud.text(16, 440, "Hello from my first mod!", 16, 0xFFFFFFFF)
  end
end)
)";

constexpr const char* kStarterText = R"(A messages file (docs/MODDING.md, "messages/: text"): each [tag] line starts a
message, and its text runs to the next tag. Lines before the first tag, like these, are comments.
This one renames the Mushroom: open the Items menu to see it.

[in_kinoko]
My Mushroom
)";

constexpr const char* kStarterReadme = R"(My first mod
============

Paper Cut made this folder with Mods > New mod. It is a working mod: it is on now, and each part does
something you can see. Change any file, then Reload mods (the Mods page, or the Start menu's Mods page).

mod.json
  The mod's name, version, author and description, and its own settings ("options"): the switch
  "Show the hello line" shows under the mod's name on the Mods page and in the Start menu's Mods page.
  Give it an "id" of your own before you share it (your name, a dot, the mod's name).

messages/my_text.txt
  A text line: the Mushroom is called "My Mushroom". Add a [tag] and its text for any of the game's
  messages. Message log (Settings > Accessibility) shows the text of what you read; docs/MODDING.md lists
  more.

lua/main.lua
  A Lua script: a hello line at the bottom of the picture, on while the option above is on. Lua mods can
  read the game and change it: docs/LUA_MODDING.md. Settings > Games and mods > Lua mods opens the console.

textures/tex1_168x32_74d66d42680fcdc4_14.png
  A texture: the field's HP and FP bar, drawn green. A file named as the game's texture replaces it.
  Press T in the field (Dump the scene's textures) to save every texture on screen with its name, then
  copy one here and paint over it.

sounds/
  A sound pack: a WAV named as one of the game's sounds (SFX_MARIO_JUMP1.wav) plays in its place. The
  randomizer's sound editor lists the names. See docs/MODDING.md, "Sound packs".

Sharing it
  Zip the folder (or rename the zip .ttydmod) and send it. Paper Cut never downloads mods for you: the
  player you send it to adds it with Mods > Add a mod..., or drops it on the window.
)";

bool writeText(const std::string& path, const char* text) {
  return portfile::writeAll(path, text, std::strlen(text));
}

} // namespace

namespace creations {

Counts mine() {
  // (the Mods page asks each frame: counted again at most twice a second)
  static Counts sCounts;
  static Uint64 sAt;
  const Uint64 now = SDL_GetTicks();
  if (sAt != 0 && now - sAt < 500) {
    return sCounts;
  }
  sAt = now;
  Counts& c = sCounts;
  c = Counts{};
  c.levels = int(levelFiles(userPath("levels")).size());
  c.troubles = int(codes(portfile::readFile(userPath("troubles.txt")), "PCTROUBLE").size());
  c.battles = int(codes(portfile::readFile(userPath("battles.txt")), "PCBATTLE").size());
  c.enemies = int(codes(portfile::readFile(userPath("enemies.txt")), "PCFOE").size());
  return c;
}

bool havePicture() { return !newestPicture().empty(); }

bool bundle(const std::string& name, const std::string& author, bool picture, std::string& folder, std::string& why) {
  const Counts c = mine();
  if (c.total() == 0) {
    why = "Nothing to bundle yet: make a level, a Trouble, a battle or an enemy first.";
    return false;
  }
  const std::string shown = name.empty() ? std::string("My creations") : name;
  folder = slug(shown);
  const std::string dir = portfile::join(portModsDir(), folder);
  const std::string manifest = portfile::join(dir, "mod.json");
  const std::string id = "creations." + folder;
  const std::string existing = portfile::readFile(manifest);
  if (!existing.empty() && manifestId(existing) != id) {
    why = "A mod of that name is there already: choose another name.";
    return false;
  }
  SDL_CreateDirectory(dir.c_str());
  const std::string out = portfile::join(dir, "creations");
  SDL_CreateDirectory(out.c_str());
  SDL_CreateDirectory(portfile::join(out, "levels").c_str());
  // (a bundle made again: brought up to date, the levels deleted since left out)
  for (const std::string& f : levelFiles(portfile::join(out, "levels"))) {
    SDL_RemovePath(portfile::join(portfile::join(out, "levels"), f).c_str());
  }
  bool ok = true;
  for (const std::string& f : levelFiles(userPath("levels"))) {
    const std::string text = portfile::readFile(portfile::join(userPath("levels"), f));
    ok = ok && portfile::writeAll(portfile::join(portfile::join(out, "levels"), f), text.data(), text.size());
  }
  for (const auto& list : kLists) {
    std::string text = std::string("# Paper Cut creations: a code a line (") + list[0] + ")\n";
    for (const std::string& code : codes(portfile::readFile(userPath(list[0])), list[1])) {
      text += code + "\n";
    }
    ok = ok && portfile::writeAll(portfile::join(out, list[0]), text.data(), text.size());
  }
  std::vector<uint8_t> icon;
  const bool hasIcon = picture && iconFrom(newestPicture(), icon) &&
                       portfile::writeAll(portfile::join(dir, "icon.png"), icon.data(), icon.size());
  char description[256];
  std::snprintf(description, sizeof(description), "%d levels, %d Troubles, %d battles and %d enemies, made in Paper Cut.",
                c.levels, c.troubles, c.battles, c.enemies);
  std::string json = "{\n  \"id\": \"" + jsonText(id) + "\",\n  \"name\": \"" + jsonText(shown) +
                     "\",\n  \"version\": \"1.0\",\n";
  if (!author.empty()) {
    json += "  \"author\": \"" + jsonText(author) + "\",\n";
  }
  json += "  \"description\": \"" + std::string(description) + "\"" + (hasIcon ? ",\n  \"icon\": \"icon.png\"" : "") +
          "\n}\n";
  ok = ok && portfile::writeAll(manifest, json.data(), json.size());
  const std::string readme =
      shown + "\n\nCreations made in Paper Cut, bundled with Mods > Bundle your creations: " + description +
      "\n\nTo play them: add this folder (or a zip of it) with Mods > Add a mod..., and turn it on. Its levels, "
      "Troubles, battles and enemies join your own, in the level list, the Trouble Center, the Battle maker and the "
      "Enemy maker.\n";
  ok = ok && portfile::writeAll(portfile::join(dir, "README.txt"), readme.data(), readme.size());
  if (!ok) {
    why = "Couldn't write the mod's folder.";
    return false;
  }
  std::printf("[creations] bundled %d levels, %d Troubles, %d battles, %d enemies into mods/%s%s\n", c.levels,
              c.troubles, c.battles, c.enemies, folder.c_str(), hasIcon ? " with a picture" : "");
  std::fflush(stdout);
  portModsReload();
  return true;
}

bool newMod(std::string& folder, std::string& why) {
  folder = "my-first-mod";
  for (int k = 2; SDL_GetPathInfo(portfile::join(portModsDir(), folder).c_str(), nullptr) && k < 100; k++) {
    folder = "my-first-mod-" + std::to_string(k);
  }
  const std::string dir = portfile::join(portModsDir(), folder);
  bool ok = SDL_CreateDirectory(dir.c_str());
  for (const char* sub : {"messages", "lua", "textures", "sounds"}) {
    ok = ok && SDL_CreateDirectory(portfile::join(dir, sub).c_str());
  }
  std::string json = kStarterJson;
  if (folder != "my-first-mod") { // (its own id, as a second one is its own mod)
    const std::string suffix = folder.substr(std::strlen("my-first-mod"));
    json.replace(json.find("my.first-mod"), std::strlen("my.first-mod"), "my.first-mod" + suffix);
    json.replace(json.find("My first mod"), std::strlen("My first mod"), "My first mod " + suffix.substr(1));
  }
  ok = ok && portfile::writeAll(portfile::join(dir, "mod.json"), json.data(), json.size());
  ok = ok && writeText(portfile::join(dir, "lua/main.lua"), kStarterLua);
  ok = ok && writeText(portfile::join(dir, "messages/my_text.txt"), kStarterText);
  ok = ok && writeText(portfile::join(dir, "README.txt"), kStarterReadme);
  ok = ok && writeText(portfile::join(dir, "sounds/README.txt"),
                       "Put a WAV here named as one of the game's sounds (SFX_MARIO_JUMP1.wav) to play it in its "
                       "place.\n");
  const std::vector<uint8_t> png = starterTexture();
  ok = ok && !png.empty() &&
       portfile::writeAll(portfile::join(dir, "textures/tex1_168x32_74d66d42680fcdc4_14.png"), png.data(), png.size());
  if (!ok) {
    why = "Couldn't write the new mod's folder.";
    return false;
  }
  std::printf("[creations] new mod: mods/%s\n", folder.c_str());
  std::fflush(stdout);
  portModsReload();
  return true;
}

void tick() {
  // (a cheap mark of the list: the mods on and what they hold; joined when it changes)
  static std::string sLast;
  static unsigned sFrame;
  if (sFrame++ % 30 != 0) {
    return;
  }
  if (sFrame % 600 == 1) { // (Things to try, now and then)
    portDiscoverReady("new_mod");
    if (mine().total() > 0) {
      portDiscoverReady("bundle_creations");
    }
  }
  std::string mark;
  for (int i = 0; i < portModsCount(); i++) {
    const PortModInfo* mod = portModsGet(i);
    if (mod != nullptr && mod->enabled && (mod->kinds & PORT_MOD_KIND_CREATIONS)) {
      mark += std::string(mod->id) + "|" + portModsPath(i) + ";";
    }
  }
  if (mark != sLast) {
    sLast = mark;
    if (!mark.empty()) {
      joinAll();
    }
  }
}

} // namespace creations

namespace {
const bool sAdded = [] {
  portSettingsAddOverlay([](int) { creations::tick(); }, nullptr);
  return true;
}();
} // namespace
