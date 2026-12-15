// Archipelago setup in the game: the YAML file (port/archipelago/ap_yaml.h).
#include "ap_yaml.h"
#include "ttyd_ap_options.h"
#include "ttyd_ap.h"

#include "port/json.h"
#include "port/discover.h"
#include "port/settings.h"

#include <SDL3/SDL.h>
#include "../settings/file_util.h"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <map>

namespace port_ap_yaml {
namespace {

const TtydApOption* option(const char* key) {
  for (const TtydApOption& o : kTtydApOptions) {
    if (std::strcmp(o.key, key) == 0) return &o;
  }
  return nullptr;
}

std::string sName;
std::map<std::string, int> sValues; // the player's choices (the rest: the apworld's defaults)
std::string sSaved;
bool sRead = false;

std::string userPath() {
  const char* p = portSettingsUserPath();
  return p != nullptr ? p : "";
}

std::string choicesFile() { return folder() + "/yaml_choices.json"; }

void read() {
  if (sRead) return;
  sRead = true;
  sName = portApSlot()[0] != '\0' ? portApSlot() : "";
  const std::vector<uint8_t> bytes = portfile::readAll(choicesFile());
  port_json::Json j;
  std::string why;
  if (bytes.empty() || !port_json::parseJson(bytes, j, why)) return;
  if (const port_json::Json* n = j.get("name"); n != nullptr && n->type == port_json::Json::String) sName = n->s;
  if (const port_json::Json* v = j.get("values"); v != nullptr && v->type == port_json::Json::Object) {
    for (const auto& [key, val] : v->fields) {
      const TtydApOption* o = option(key.c_str());
      if (o != nullptr && val.type == port_json::Json::Number) sValues[key] = int(val.n);
    }
  }
}

void write() {
  std::vector<port_json::JsonField> values;
  for (const auto& [key, v] : sValues) values.push_back({key, port_json::number(v)});
  const std::string text =
      port_json::dump(port_json::object({{"name", port_json::string(sName)}, {"values", port_json::object(values)}}));
  SDL_CreateDirectory(folder().c_str());
  portfile::writeAll(choicesFile(), text.data(), text.size());
}

// a choice's value as the YAML names it, and the page's English for it
const char* choiceName(const TtydApOption& o, int v) {
  for (int k = 0; k < o.choiceCount; k++) {
    if (kTtydApChoices[o.firstChoice + k].value == v) return kTtydApChoices[o.firstChoice + k].name;
  }
  return nullptr;
}

std::string shownChoice(const char* name) {
  static const std::pair<const char*, const char*> kNames[] = {
      {"shadow_queen", "The Shadow Queen"}, {"crystal_stars", "Crystal Stars"}, {"bonetail", "Bonetail"},
      {"recipes", "Recipes"}, {"ms_mowz", "Ms. Mowz"},
  };
  for (const auto& [k, v] : kNames) {
    if (std::strcmp(k, name) == 0) return v;
  }
  std::string out = name; // ("goombella": "Goombella")
  for (size_t i = 0; i < out.size(); i++) {
    if (out[i] == '_') out[i] = ' ';
    if (i == 0 || out[i - 1] == ' ') out[i] = char(std::toupper(static_cast<unsigned char>(out[i])));
  }
  return out;
}

// a YAML double-quoted scalar
std::string quoted(const std::string& s) {
  std::string out = "\"";
  for (char c : s) {
    if (c == '"' || c == '\\') out += '\\';
    out += c;
  }
  return out + "\"";
}

// the file's name for a player's name: letters, digits, '-' and '_' (a space as '_')
std::string fileName(const std::string& name) {
  std::string out;
  for (unsigned char c : name) {
    if (std::isalnum(c) || c == '-' || c == '_') out += char(c);
    else if (c == ' ') out += '_';
  }
  return out.empty() ? std::string("Player") : out;
}

} // namespace

const std::vector<Pick>& picks() {
  static const std::vector<Pick> all = [] {
    const Pick kAll[] = {
        {"goal", "Goal", "What finishes your game: the Shadow Queen, Crystal Stars, Bonetail or Zess T.'s recipes."},
        {"goal_stars", "Crystal Stars", "How many Crystal Stars finish your game."},
        {"goal_recipes_range", "Recipes", "How many of Zess T.'s recipes cooked finish your game."},
        {"palace_stars", "Stars for the door", "The Crystal Stars the Thousand-Year Door asks for."},
        {"starting_partner", "First partner", "The partner who is with Mario from the start."},
        {"tattlesanity", "Tattlesanity", "Each enemy's first Tattle is a check too."},
        {"open_westside", "Open West Side", "Rogueport's west side is open from the start."},
        {"palace_skip", "Palace Skip", "The Thousand-Year Door leads straight to the Shadow Queen."},
    };
    std::vector<Pick> v;
    for (const Pick& p : kAll) {
      if (option(p.key) != nullptr) v.push_back(p); // (an option the apworld no longer has isn't offered)
    }
    return v;
  }();
  return all;
}

bool shown(const char* key) {
  if (option(key) == nullptr) return false;
  const int goal = value("goal");
  if (std::strcmp(key, "goal_stars") == 0) return goal == 2;         // (crystal_stars)
  if (std::strcmp(key, "goal_recipes_range") == 0) return goal == 4; // (recipes)
  if (std::strcmp(key, "palace_stars") == 0) return goal == 1;       // (shadow_queen)
  return true;
}

const std::string& name() {
  read();
  return sName;
}

void setName(const std::string& utf8) {
  read();
  // (16 bytes at most, never a letter's UTF-8 cut in two: a half letter made the YAML's name invalid UTF-8)
  size_t end = utf8.size() < 16 ? utf8.size() : 16;
  while (end > 0 && end < utf8.size() && (static_cast<unsigned char>(utf8[end]) & 0xC0) == 0x80) end--;
  sName = utf8.substr(0, end);
  write();
}

int value(const char* key) {
  read();
  const TtydApOption* o = option(key);
  if (o == nullptr) return 0;
  const auto it = sValues.find(key);
  return it != sValues.end() ? it->second : o->def;
}

std::string valueText(const char* key) {
  const TtydApOption* o = option(key);
  if (o == nullptr) return "";
  const int v = value(key);
  switch (o->kind) {
  case TTYD_AP_OPT_TOGGLE: return v ? "On" : "Off";
  case TTYD_AP_OPT_CHOICE: {
    const char* n = choiceName(*o, v);
    return n != nullptr ? shownChoice(n) : std::to_string(v);
  }
  default: return std::to_string(v);
  }
}

void step(const char* key, int dir) {
  read();
  const TtydApOption* o = option(key);
  if (o == nullptr) return;
  const int v = value(key);
  int next = v;
  const int d = dir < 0 ? -1 : 1;
  switch (o->kind) {
  case TTYD_AP_OPT_TOGGLE: next = v ? 0 : 1; break;
  case TTYD_AP_OPT_RANGE: next = v + d > o->hi ? o->lo : v + d < o->lo ? o->hi : v + d; break;
  case TTYD_AP_OPT_CHOICE: {
    int at = 0;
    for (int k = 0; k < o->choiceCount; k++) {
      if (kTtydApChoices[o->firstChoice + k].value == v) at = k;
    }
    at = (at + d + o->choiceCount) % o->choiceCount;
    next = kTtydApChoices[o->firstChoice + at].value;
    break;
  }
  default: return;
  }
  if (next == o->def) sValues.erase(key);
  else sValues[key] = next;
  write();
}

std::string text() {
  read();
  const std::string game = "Paper Mario: The Thousand-Year Door";
  std::string t;
  t += "# Made by Paper Cut's Archipelago page. Give this file to the room's host, or put it in your\n";
  t += "# Archipelago's Players folder and generate. Every option of the TTYD apworld is here, at its own\n";
  t += "# default unless you chose it in the game; any of them can be changed by hand.\n";
  t += "name: " + quoted(sName.empty() ? std::string("Player") : sName) + "\n";
  t += "description: " + quoted("Paper Cut") + "\n";
  t += "game: " + quoted(game) + "\n";
  t += quoted(game) + ":\n";
  for (const TtydApOption& o : kTtydApOptions) {
    const int v = value(o.key);
    std::string line;
    switch (o.kind) {
    case TTYD_AP_OPT_TOGGLE: line = v ? "true" : "false"; break;
    case TTYD_AP_OPT_CHOICE: {
      const char* n = choiceName(o, v);
      line = n != nullptr ? n : std::to_string(v);
      break;
    }
    case TTYD_AP_OPT_RANGE: line = std::to_string(v); break;
    case TTYD_AP_OPT_TEXT: line = quoted(o.text != nullptr ? o.text : ""); break;
    case TTYD_AP_OPT_LIST: {
      line = "[";
      std::string items = o.text != nullptr ? o.text : "";
      size_t at = 0;
      bool first = true;
      while (at <= items.size() && !items.empty()) {
        const size_t comma = items.find(", ", at);
        const std::string item = items.substr(at, comma == std::string::npos ? std::string::npos : comma - at);
        line += (first ? "" : ", ") + quoted(item);
        first = false;
        if (comma == std::string::npos) break;
        at = comma + 2;
      }
      line += "]";
      break;
    }
    }
    t += std::string("  ") + o.key + ": " + line + "\n";
  }
  return t;
}

std::string folder() { return userPath() + "/archipelago"; }

std::string path() {
  read();
  return folder() + "/" + fileName(sName) + ".yaml";
}

bool save(std::string& out, std::string& why) {
  read();
  if (sName.empty()) {
    why = "Type your name first.";
    return false;
  }
  SDL_CreateDirectory(folder().c_str());
  const std::string t = text();
  out = path();
  if (!portfile::writeAll(out, t.data(), t.size())) {
    why = "The file couldn't be written.";
    return false;
  }
  sSaved = out;
  portDiscoverUsed("ap_yaml");
  SDL_Log("archipelago: YAML written to %s", out.c_str());
  return true;
}

const std::string& saved() { return sSaved; }

} // namespace port_ap_yaml
