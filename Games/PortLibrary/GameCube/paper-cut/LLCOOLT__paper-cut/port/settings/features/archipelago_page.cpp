// Archipelago's page in the Start menu (docs/ARCHIPELAGO.md): the server, the
// slot and the password, typed on the game's on-screen keyboard
// (portPauseTextOpen: the controller, a tap, the mouse or the keyboard), DeathLink,
// Connect or Disconnect, and how it stands. A Start menu form
// (port/include/port/pause_forms.h) standing for the settings page's
// Archipelago section, in the Settings tab and on the second screen's copy of the
// menu (gPortCompanionMenu: the same forms).
//
// Your YAML (port/archipelago/ap_yaml.h): before a room exists, the page writes the YAML file the room's host
// needs from a few choices (the name, the goal, the first partner...), every other option of the TTYD apworld at
// its own default; then it says where the file is and what to do next. Copy puts the file's text on the
// clipboard (a phone's way to send it).
//
// Connected, it is also the tracker and the server's commands: each region's
// checks found and still to find (A on a region lists them), the hints about this
// slot, asking for a hint, !getitem and !release (Say, as Archipelago's text
// client sends them), and the server's lines. Every row is a form row: A, a tap or
// a click opens or does it, as any other.
#include "port/pause_forms.h"
#include "../../archipelago/ap_native_session.h"
#include "../../archipelago/ttyd_ap.h"
#include "../../archipelago/ap_yaml.h"
#include "port/offscreen.h"
#include "port/settings.h"
#include "port/tr.h"

#include <SDL3/SDL.h>
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <vector>

namespace {

enum {
  kServer = 1,
  kSlot,
  kPassword,
  kDeathLink,
  kConnect,
  kStatus,
  kChecksHeading,
  kHintsHeading,
  kHints,
  kAskHint,
  kGetItem,
  kRelease,
  kMessages,
  kYamlName,
  kYamlSave,
  kYamlSaved,
  kYamlCopy,
  kYamlFolder,
  kRegionFirst = 100, // the tracker's regions: kRegionFirst + their index in kRegions
  kYamlPickFirst = 200, // Your YAML's choices: kYamlPickFirst + their index in port_ap_yaml::picks()
};

#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
#define YAML_OPEN_FOLDER 1 // (a desktop's file manager: phones have none to show a folder in)
#endif

// what's typed, kept until Connect (the settings' own until then)
char sServer[128], sSlot[64], sPassword[64];
char sHintFor[64], sGetItem[64];
bool sFilled;

// the slot and the password: every printable letter but the game text's tag marks
constexpr const char* kCharsAny =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 .-_'!?&+#$%()*,/:;=@[]^{|}~";

void fill() {
  if (sFilled) return;
  sFilled = true;
  snprintf(sServer, sizeof(sServer), "%s", portApServer());
  snprintf(sSlot, sizeof(sSlot), "%s", portApSlot()[0] != '\0' ? portApSlot() : portApSlotName());
  snprintf(sPassword, sizeof(sPassword), "%s", portApPassword());
}

void serverTyped(const char* text) { snprintf(sServer, sizeof(sServer), "%s", text); }
void yamlNameTyped(const char* text) {
  char utf8[64];
  portTextFromGame(text, utf8, sizeof(utf8)); // (the game's encoding as typed: the file is UTF-8)
  port_ap_yaml::setName(utf8);
}
void slotTyped(const char* text) { snprintf(sSlot, sizeof(sSlot), "%s", text); }
void passwordTyped(const char* text) { snprintf(sPassword, sizeof(sPassword), "%s", text); }

const char* deathLinkValue() {
  const int mode = portApDeathLink();
  return mode < 0 ? "Slot's" : mode > 0 ? "On" : "Off"; // (short: on the row's own line; the help box says more)
}

// --- the server's commands (Say) ---

port_ap::Client* connectedClient() {
  port_ap::Client* c = port_ap_native::sessionClient();
  return c != nullptr && c->status() == port_ap::Status::Connected ? c : nullptr;
}

// a typed name (the game's encoding) as the server reads it (UTF-8)
std::string typedText(const char* game) {
  char utf8[128];
  portTextFromGame(game, utf8, sizeof(utf8));
  return utf8;
}

void hintTyped(const char* text) {
  snprintf(sHintFor, sizeof(sHintFor), "%s", text);
  if (port_ap::Client* c = connectedClient(); c != nullptr && text[0] != '\0') {
    c->say("!hint " + typedText(text));
  }
}

void getItemTyped(const char* text) {
  snprintf(sGetItem, sizeof(sGetItem), "%s", text);
  if (port_ap::Client* c = connectedClient(); c != nullptr && text[0] != '\0') {
    c->say("!getitem " + typedText(text));
  }
}

// --- the tracker: this slot's locations by region ---

// the apworld's regions, by the start of its location names (longest first where one starts another)
const char* const kRegions[] = {
    "Rogueport Sewers", "Rogueport", "Petal Meadows", "Petalburg", "Hooktail's Castle", "Boggly Woods",
    "Great Tree", "Glitzville", "Twilight Town", "Twilight Trail", "Creepy Steeple", "Keelhaul Key",
    "Pirate's Grotto", "Excess Express", "Riverside Station", "Poshley Heights", "Fahr Outpost", "Moon",
    "X-Naut Fortress", "Palace of Shadow", "Riddle Tower", "Pit of 100 Trials",
};
constexpr int kRegionCount = int(sizeof(kRegions) / sizeof(kRegions[0]));
constexpr int kOther = kRegionCount; // ("Other": tattles and the rest)

int regionOf(const std::string& name) {
  for (int r = 0; r < kRegionCount; r++) {
    const size_t n = std::strlen(kRegions[r]);
    if (name.compare(0, n, kRegions[r]) == 0) return r;
  }
  return kOther;
}

struct Check {
  int64_t id;
  std::string name;
  bool found;
};

// this slot's locations (the server's: checked and not), by name
std::vector<Check> checks() {
  std::vector<Check> out;
  port_ap::Client* c = connectedClient();
  if (c == nullptr) return out;
  const std::set<int64_t>& done = port_ap_native::sessionChecked();
  std::set<int64_t> all(c->missingLocations().begin(), c->missingLocations().end());
  all.insert(c->checkedLocations().begin(), c->checkedLocations().end());
  all.insert(done.begin(), done.end());
  for (int64_t id : all) {
    out.push_back({id, port_ap_native::locationName(id), done.count(id) != 0 || c->checkedLocations().count(id) != 0});
  }
  std::sort(out.begin(), out.end(), [](const Check& a, const Check& b) { return a.name < b.name; });
  return out;
}

int sRegionShown = -1; // the region its lines page shows

void line(char (*out)[PORT_PAUSE_LINE], int& n, int max, const std::string& utf8) {
  if (n < max) portTextForGame(utf8.c_str(), out[n++], PORT_PAUSE_LINE);
}

int regionLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  port_ap::Client* c = connectedClient();
  for (const Check& k : checks()) {
    if (regionOf(k.name) != sRegionShown) continue;
    std::string text = std::string(k.found ? "[x] " : "[ ] ") + k.name;
    int64_t item = 0;
    int player = 0;
    if (k.found && c != nullptr && port_ap_native::sessionPlacement(k.id, item, player)) {
      text += " - " + (player == c->slot() ? c->itemName(item, player)
                                            : portTrf("%s's %s", c->playerName(player).c_str(),
                                                      c->itemName(item, player).c_str()));
    }
    line(out, n, max, text);
  }
  if (n == 0) line(out, n, max, portTr("No checks here."));
  return n;
}

const char* regionHelp() { return "[x]: found. Up and down scroll; left and right turn a page; {B}: back."; }

const PortPauseInfo kRegionInfo = {"Checks", regionLines, nullptr, regionHelp, nullptr, nullptr, 0};

int hintLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  for (const auto& h : port_ap_native::sessionHints()) {
    line(out, n, max, std::string(h.found ? "[x] " : "[ ] ") + h.text);
  }
  if (n == 0) line(out, n, max, portTr("No hints yet: ask for one from the Archipelago page."));
  return n;
}

const char* hintHelp() { return "[x]: found already. {B}: back."; }

const PortPauseInfo kHintInfo = {"Hints", hintLines, nullptr, hintHelp, nullptr, nullptr, 0};

int messageLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  const std::vector<std::string> all = port_ap_native::sessionMessages();
  for (size_t i = all.size() > size_t(max) ? all.size() - size_t(max) : 0; i < all.size(); i++) {
    line(out, n, max, all[i]);
  }
  if (n == 0) line(out, n, max, portTr("Nothing from the server yet."));
  return n;
}

const PortPauseInfo kMessageInfo = {"Server messages", messageLines, nullptr, nullptr, nullptr, nullptr, 1};

int rows(PortPauseRow* out, int max) {
  fill();
  int n = 0;
  auto add = [&](const PortPauseRow& r) {
    if (n < max) out[n++] = r;
  };
  PortPauseRow r = portPauseRow("Server", "The Archipelago server's address and port (archipelago.gg:38281).", nullptr,
                                kServer);
  snprintf(r.value, sizeof(r.value), "%s", sServer[0] != '\0' ? sServer : "-");
  add(r);
  r = portPauseRow("Slot", "Your name in the multiworld, as the room's host gave it.", nullptr, kSlot);
  portTextForGame(sSlot[0] != '\0' ? sSlot : "-", r.value, sizeof(r.value)); // (the slot's name: UTF-8)
  add(r);
  r = portPauseRow("Password", "The room's password, when it has one.", nullptr, kPassword);
  snprintf(r.value, sizeof(r.value), "%s", sPassword[0] != '\0' ? "****" : "-");
  add(r);
  add(portPauseRow("DeathLink", "When one player falls, everyone does: as the slot's options say, on or off.",
                   deathLinkValue(), kDeathLink));
  // A connection that failed: a short line under Connect that fits its row, what to do in Connect's help box (the
  // hand is on it), and the client's whole error in the log (it was cut off on the row, at a tiny size)
  const port_ap::Client* session = port_ap_native::sessionClient();
  const bool failed = session != nullptr && session->status() == port_ap::Status::Failed;
  const bool refused = failed && session->refused();
  if (failed) {
    static std::string sLogged;
    if (session->message() != sLogged) {
      sLogged = session->message();
      SDL_Log("archipelago: the connection failed: %s", sLogged.c_str());
    }
  }
  add(portPauseRow(portApConnected() ? "Disconnect" : "Connect",
                   refused  ? "The server turned the slot away: check the slot's name and the password, then Connect "
                              "again. The server's whole answer is in the log."
                   : failed ? "The server didn't answer: check the address and its port (archipelago.gg:38281), then "
                              "Connect again. The whole error is in the log."
                            : "Items others find for you arrive in the field; what you find goes to them.",
                   nullptr, kConnect, sServer[0] == '\0' || sSlot[0] == '\0' ? unsigned(PORT_PAUSE_ROW_DIM) : 0u));
  r = portPauseRow(nullptr, nullptr, nullptr, kStatus, PORT_PAUSE_ROW_DIM);
  // (the game's font: on JP its own kana, from ja_game; the server's words, the slot's name made its encoding)
  std::snprintf(r.text, sizeof(r.text), "%s",
                refused  ? portTrGame("Refused: check the slot and password")
                : failed ? portTrGame("Can't connect: check the address")
                         : portApStatusGame());
  add(r);

  port_ap::Client* c = connectedClient();
  if (c == nullptr) {
    // Your YAML: the file the room's host needs, made here (not while connected: the room is made already)
    add(portPauseRow("Your YAML", nullptr, nullptr, 0, PORT_PAUSE_ROW_HEADING));
    r = portPauseRow("Name", "Your name in the multiworld (16 letters at most). {A}: type it.", nullptr, kYamlName);
    portTextForGame(port_ap_yaml::name().empty() ? "-" : port_ap_yaml::name().c_str(), r.value, sizeof(r.value));
    add(r);
    const std::vector<port_ap_yaml::Pick>& picks = port_ap_yaml::picks();
    for (size_t i = 0; i < picks.size(); i++) {
      if (!port_ap_yaml::shown(picks[i].key)) continue;
      r = portPauseRow(picks[i].label, picks[i].note, nullptr, kYamlPickFirst + int(i));
      snprintf(r.value, sizeof(r.value), "%s", portTrGame(port_ap_yaml::valueText(picks[i].key).c_str()));
      add(r);
    }
    add(portPauseRow("Save the YAML",
                     "Writes your YAML, with every other option at the apworld's default, to the archipelago folder "
                     "in the user folder.",
                     nullptr, kYamlSave, port_ap_yaml::name().empty() ? unsigned(PORT_PAUSE_ROW_DIM) : 0u));
    if (!port_ap_yaml::saved().empty()) {
      r = portPauseRow(nullptr,
                       "Next: give this file to the room's host (or put it in your Archipelago's Players folder and "
                       "generate), then type the room's server and your name above and Connect.",
                       nullptr, kYamlSaved, PORT_PAUSE_ROW_DIM);
      const std::string& path = port_ap_yaml::saved();
      const size_t slash = path.find_last_of("/\\");
      portTextForGame(portTrf("Saved: %s", (slash == std::string::npos ? path : path.substr(slash + 1)).c_str()),
                      r.text, sizeof(r.text));
      add(r);
    }
    add(portPauseRow("Copy the YAML", "Puts the YAML's text on the clipboard, to paste into a message to the host.",
                     nullptr, kYamlCopy, port_ap_yaml::name().empty() ? unsigned(PORT_PAUSE_ROW_DIM) : 0u));
#ifdef YAML_OPEN_FOLDER
    add(portPauseRow("Open the YAML folder", "Shows the archipelago folder in the user folder, where the YAML is.",
                     nullptr, kYamlFolder));
#endif
    return n;
  }
  // the tracker: each region's checks found and to find
  const std::vector<Check> all = checks();
  int found = 0;
  int regionFound[kRegionCount + 1] = {}, regionAll[kRegionCount + 1] = {};
  for (const Check& k : all) {
    const int g = regionOf(k.name);
    regionAll[g]++;
    regionFound[g] += k.found;
    found += k.found;
  }
  r = portPauseRow("Checks", nullptr, nullptr, kChecksHeading, PORT_PAUSE_ROW_HEADING);
  snprintf(r.value, sizeof(r.value), "%d/%d", found, int(all.size()));
  add(r);
  for (int g = 0; g <= kRegionCount; g++) {
    if (regionAll[g] == 0) continue;
    r = portPauseRow(g == kOther ? "Other" : nullptr,
                     "Its checks: found and still to find. A, a tap or a click lists them.", nullptr,
                     kRegionFirst + g);
    if (g != kOther) snprintf(r.text, sizeof(r.text), "%s", kRegions[g]);
    snprintf(r.value, sizeof(r.value), "%d/%d", regionFound[g], regionAll[g]);
    add(r);
  }
  // hints and the server's commands
  r = portPauseRow("Hints", nullptr, nullptr, kHintsHeading, PORT_PAUSE_ROW_HEADING);
  add(r);
  r = portPauseRow("Hints", "What the server has told you: where your items are, and what's in your places.",
                   nullptr, kHints);
  snprintf(r.value, sizeof(r.value), "%d", int(port_ap_native::sessionHints().size()));
  add(r);
  r = portPauseRow("Ask for a hint", "Type an item's name: the server says where it is (it costs hint points).",
                   nullptr, kAskHint);
  {
    const int total = int(c->missingLocations().size() + c->checkedLocations().size());
    const int cost = std::max(0, c->hintCostPercent() * total / 100);
    snprintf(r.value, sizeof(r.value), "%d/%d", c->hintPoints(), cost);
  }
  add(r);
  add(portPauseRow("Get an item", "Type an item's name: the server sends it to you, when the room allows it (!getitem).",
                   nullptr, kGetItem));
  add(portPauseRow("Release", "Sends every item still in your places to its owner (!release). Press {A} twice.", nullptr,
                   kRelease, PORT_PAUSE_ROW_CONFIRM | (c->permission("release") == 0 ? PORT_PAUSE_ROW_DIM : 0u)));
  add(portPauseRow("Server messages", "Finds, chat and the server's answers to your commands.", nullptr, kMessages));
  return n;
}

const char* act(int id, int dir) {
  fill();
  if (id >= kYamlPickFirst && id < kYamlPickFirst + int(port_ap_yaml::picks().size())) {
    port_ap_yaml::step(port_ap_yaml::picks()[size_t(id - kYamlPickFirst)].key, dir == 0 ? 1 : dir);
    return nullptr;
  }
  if (id >= kRegionFirst && id <= kRegionFirst + kRegionCount) {
    if (dir == 0) {
      sRegionShown = id - kRegionFirst;
      portPauseInfoOpen(&kRegionInfo);
    }
    return nullptr;
  }
  switch (id) {
  case kServer:
    if (dir == 0) portPauseTextOpen("Server", sServer, int(sizeof(sServer)) - 1, PORT_PAUSE_CHARS_ADDRESS, serverTyped);
    return nullptr;
  case kSlot:
    if (dir == 0) portPauseTextOpen("Slot", sSlot, int(sizeof(sSlot)) - 1, kCharsAny, slotTyped);
    return nullptr;
  case kPassword:
    if (dir == 0) portPauseTextOpen("Password", sPassword, int(sizeof(sPassword)) - 1, kCharsAny, passwordTyped);
    return nullptr;
  case kDeathLink: {
    // -1, 0, 1 round: A and right forward, left back
    const int mode = portApDeathLink();
    const int next = dir < 0 ? (mode <= -1 ? 1 : mode - 1) : (mode >= 1 ? -1 : mode + 1);
    portApSetDeathLink(next);
    return nullptr;
  }
  case kConnect:
    if (dir != 0) return nullptr;
    if (portApConnected()) {
      portApDisconnect();
      return "Disconnected.";
    }
    if (sServer[0] == '\0' || sSlot[0] == '\0') return "Type the server and your slot first.";
    portApConnect(sServer, sSlot, sPassword);
    // (no answer in the help box: it would stay "Connecting..." after the server let us in or turned us away;
    // the status line just below says where it is as it changes)
    std::printf("[pause] Archipelago: connecting\n");
    std::fflush(stdout);
    return nullptr;
  case kYamlName:
    if (dir == 0) {
      static char typed[64];
      portTextForGame(port_ap_yaml::name().c_str(), typed, sizeof(typed));
      portPauseTextOpen("Name", typed, 16, PORT_PAUSE_CHARS_NAME, yamlNameTyped);
    }
    return nullptr;
  case kYamlSave: {
    if (dir != 0) return nullptr;
    std::string path, why;
    if (!port_ap_yaml::save(path, why)) {
      return port_ap_yaml::name().empty() ? "Type your name first." : "The YAML couldn't be written.";
    }
    return "Saved. Next: give it to the room's host, or put it in Archipelago's Players folder and generate.";
  }
  case kYamlCopy:
    if (dir != 0) return nullptr;
    if (port_ap_yaml::name().empty()) return "Type your name first.";
    return SDL_SetClipboardText(port_ap_yaml::text().c_str()) ? "The YAML is on the clipboard." : "The clipboard didn't take it.";
  case kYamlFolder:
#ifdef YAML_OPEN_FOLDER
    if (dir == 0) {
      const std::string folder = port_ap_yaml::folder();
      SDL_CreateDirectory(folder.c_str());
      if (!portOpenFolder(folder.c_str())) return "The folder didn't open: it is the archipelago folder in the user folder.";
    }
#endif
    return nullptr;
  case kHints:
    if (dir == 0) portPauseInfoOpen(&kHintInfo);
    return nullptr;
  case kMessages:
    if (dir == 0) portPauseInfoOpen(&kMessageInfo);
    return nullptr;
  case kAskHint:
    if (dir != 0) return nullptr;
    if (connectedClient() == nullptr) return "Connect first.";
    portPauseTextOpen("Ask for a hint", sHintFor, int(sizeof(sHintFor)) - 1, kCharsAny, hintTyped);
    return nullptr;
  case kGetItem:
    if (dir != 0) return nullptr;
    if (connectedClient() == nullptr) return "Connect first.";
    portPauseTextOpen("Get an item", sGetItem, int(sizeof(sGetItem)) - 1, kCharsAny, getItemTyped);
    return nullptr;
  case kRelease:
    if (dir != 0) return nullptr;
    if (port_ap::Client* c = connectedClient(); c != nullptr) {
      if (c->permission("release") == 0) return "This room doesn't allow a release.";
      c->say("!release");
      return "Asked the server to release your items.";
    }
    return "Connect first.";
  }
  return nullptr;
}

const PortPauseForm kForm = {"Archipelago", "Archipelago", rows, act, PORT_PAUSE_FORM_OWN};

// in the Start menu's Settings tab (and so on the second screen's copy), from the start
const bool sAdded = [] {
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace
