// The map editor and the level editor (Modes > Map editor, the Start menu's row, Modes > Your levels;
// docs/MAP_EDITOR.md): things placed into the room Mario is in, from the game's own mobjs, items, enemies and
// models, seen live (the map edits' runtime places them as it does a mod's, port/include/port/map_edits.h), and
// saved either as a mod's maps/<room>.json in the user's mods folder, or as a level (port/include/port/levels.h:
// rooms, a start, a goal, kept in <user>/levels and shared as codes). Only in the field, never online or in a
// replay; a level is edited and played under the levels' hold, so the file is never touched.
//
//   mouse: left click   select a thing, or place the palette's at the point clicked (on the floor below it)
//          left drag    move the selected thing over the floor
//          right drag   look around
//   WASD, Q / E         fly; Shift faster
//   arrows, PgUp/PgDn   nudge the selected thing; R turns it (or the next one placed); G the grid
//   F                   the selected thing down on the floor
//   Delete              take it away
//   Ctrl+Z, Ctrl+Y      undo, redo; Ctrl+C, Ctrl+V copy and paste; Ctrl+S save
//   Tab                 test play (Mario back, the editor's camera off) and back
//   T                   test play from the point (the pointer's, or the middle); in test play, from there again
//   Esc                 close (unsaved changes are saved)
// Controller: left stick fly, right stick look, triggers down and up, A place at the picture's middle, X take
// away, LB / RB the previous / next thing (LB tapped), Y the next kind, Back test play (held: test from the
// middle; in test play, held: from there again), B close, the D-pad nudges, the left stick pressed in puts the
// selected thing down on the floor, the right stick pressed in turns it, Start the panel (its buttons and lists,
// by the controller; Start again back). With LB held: A paste, X copy, B undo, Y redo, Start save, D-pad up the
// grid, down its size.
// Touch: a tap places or picks, a drag moves the picked thing; the Camera window's buttons fly and look; the
// panel has every action as a button.
#include "port/menu_buttons.h"
#include "port/text_scale.h"
#include "port/map_edits.h"
#include "port/area_maps.h"
#include "port/labs.h"
#include "port/levels.h"
#include "port/mods.h"
#include "port/playbill.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/view.h"

#include "../file_util.h"
#include "../game_look.h"
#include "../launcher_style.h" // (gLauncherFonts)
#include "../settings_ui.h" // (portUiReleaseInput)
#include "../../mods/evt_asm.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

extern "C" void portShotRequest(const char* name); // port/platform.h (the test scenarios' stills)

namespace {

constexpr float kPi = 3.14159265f;
// the markers' names (the game's font, outlined over the picture): 12 of the game's units, 18 px at 720p
float markPx() {
  return std::max(14.f, gamelook::unit() * 12.f);
}
// the panel's sizes were laid out for a 15-pixel font: everything of it by the body font's size now over that
float panelScale() {
  return gamelook::bodyPx() / 15.f;
}

// what can be placed, in the palette's order, with the panel's name for it
struct Kind {
  int type;
  const char* label;
  bool inMods; // (a level's start and goal are a level's only)
};
const Kind kKinds[] = {
    {PORT_MT_PIPE, "Pipe", true},
    {PORT_MT_SAVE_BLOCK, "Save Block", true},
    {PORT_MT_HEART_BLOCK, "Heart Block", true},
    {PORT_MT_JUMP_STAND, "Spring", true},
    {PORT_MT_BLOCK, "? Block", true},
    {PORT_MT_BADGE_BLOCK, "Badge block", true},
    {PORT_MT_BRICK, "Brick block", true},
    {PORT_MT_HIDDEN_BLOCK, "Hidden block", true},
    {PORT_MT_SWITCH, "Blue switch", true},
    {PORT_MT_SIGN, "Sign", true},
    {PORT_MT_ITEM, "Item", true},
    {PORT_MT_NPC, "Character", true},
    {PORT_MT_ZONE, "Door (a loading zone)", true},
    {PORT_MT_HIDE_COLLISION, "Hide collision", true},
    {PORT_MT_HIDE_MODEL, "Hide a part", true},
    {PORT_MT_REMOVE_MOBJ, "Take away an object", true},
    {PORT_MT_REMOVE_NPC, "Take away a character", true},
    {PORT_MT_REMOVE_ITEM, "Take away an item", true},
    {PORT_MT_EXIT, "Change an exit", true},
    {PORT_MT_COIN, "Coin", true},
    {PORT_MT_ENEMY, "Enemy", true},
    {PORT_MT_START, "Level start", false},
    {PORT_MT_GOAL, "Goal spot", false},
    {PORT_MT_SHOW_COLLISION, "Show collision", true},
    {PORT_MT_SHOW_MODEL, "Show a part", true},
    {PORT_MT_MOVE, "Move an object", true},
    {PORT_MT_MUSIC, "Music", true},
    {PORT_MT_LIGHT, "Light", true},
};
constexpr int kKindCount = int(sizeof(kKinds) / sizeof(kKinds[0]));

const char* kindLabel(int type) {
  for (const Kind& k : kKinds) {
    if (k.type == type) {
      return portTr(k.label);
    }
  }
  return portMapThingTypeName(type);
}

const char* const kLights[PORT_MT_LIGHT_COUNT] = {"The room's own", "Night mist", "White haze",
                                                  "Dusk",           "Alarm",      "Deep red"};
const char* const kGoals[PORT_LEVEL_GOAL_COUNT] = {"None (free play)", "Reach the goal",    "Collect coins",
                                                   "Collect items",    "Beat every enemy", "Last out the timer"};

struct Editor {
  bool on = false, test = false;
  std::string room;
  std::map<std::string, std::vector<PortMapThing>> rooms; // the working copies, by room
  std::map<std::string, bool> dirty;
  std::vector<std::vector<PortMapThing>> undo;           // the room's, the last on top
  std::vector<std::vector<PortMapThing>> redo;
  int sel = -1;
  int palette = PORT_MT_PIPE;
  int model = 0;
  float eye[3] = {0, 100, 300};
  float yaw = 0, pitch = -0.3f;
  bool dragging = false, looking = false;
  bool pageOpen = false; // the settings page over it: its keys are the page's
  char mod[40] = "my-maps";
  std::string said;
  Uint64 saidAt = 0, last = 0;
  // the level being edited (level mode: saved as a level, not to a mod)
  bool level = false;
  std::string levelId;
  PortLevel lv;                   // its name and rules (its rooms are rooms and order)
  std::vector<std::string> order; // its rooms in order
  bool opening = false;           // waiting for the hold's go to its start
  bool playing = false;           // played from the editor: back to it when the play stops
  // the tools
  float rot = 0.f;         // the next placed thing's facing
  bool grid = false;
  float gridSize = 20.f;
  bool hasClip = false;
  PortMapThing clip{};
  int formation = 0;       // an enemy's battle
  int safeModel = 0;       // a level's character
  int light = PORT_MT_LIGHT_DUSK;
  int music = 0;
  float ghost[3] = {};
  bool ghostOk = false;
  bool testSpotSet = false;
  std::string testRoom;
  float testSpot[3] = {};
  bool panelPad = false;   // the controller drives the panel
  bool layer = false, layerUsed = false; // LB held: the second layer
  Uint64 backDownAt = 0;
  bool showHelp = false;
  int scrollEnd = 0;       // frames the panel and the help stay scrolled to their foot (> 0) or top (< 0): the _end stills
  bool pickPart = false;   // the next click on the room names a collision object for the picked change
  // touch: the finger driving the mouse, or the room's look (one finger) and flight (two)
  SDL_FingerID finger = 0;
  bool fingerDown = false;
  bool fingerMouse = false;   // the finger is the mouse (over a window, or on a thing: a drag)
  bool fingerMoved = false;   // it went further than a tap
  float fingerAt[2] = {};     // where it went down (window points)
  float fingerLast[2] = {};
  SDL_FingerID finger2 = 0;   // a second finger: the two fly
  bool finger2Down = false;
  float finger2Last[2] = {};
  // the input in hand: the controls shown are its (0 keys and mouse, 1 a controller, 2 touch)
  int device = 0;
  bool movedSel = false;      // the picked thing was dragged since the press (one undo step, a change)
  bool panelFolded = false;   // the panel folded to its key (H, its Hide button, Start on a controller opens it)
  bool showKeys = true;       // the controls along the foot of the picture
  Uint64 discardAskAt = 0;    // Discard pressed once: again to discard
  Uint64 closeAskAt = 0;      // a level that can't be saved yet: close again to leave without saving
  float testBox[4] = {};      // test play's box (window points), for a click or a tap on it
  // the windows' rects this frame (window points): a finger there is the mouse's
  std::vector<ImVec4> rects;
} E;

std::vector<PortMapThing>& things() { return E.rooms[E.room]; }

std::string modId() { return std::string("local.mapedit.") + E.mod; }

void say(const std::string& text) {
  E.said = text;
  E.saidAt = SDL_GetTicks();
}

bool available() {
  return !portReplayActive() && !portStateSyncOn() && portMapEditsRoomName()[0] != '\0' && !portLevelPlaying();
}

bool kindAllowed(int type) {
  for (const Kind& k : kKinds) {
    if (k.type == type) {
      return E.level || k.inMods;
    }
  }
  return false;
}

// the next (or previous) kind the palette can have
int nextKind(int from, int dir) {
  int i = 0;
  while (i < kKindCount && kKinds[i].type != from) {
    i++;
  }
  for (int n = 0; n < kKindCount; n++) {
    i = (i + dir + kKindCount) % kKindCount;
    if (kindAllowed(kKinds[i].type)) {
      return kKinds[i].type;
    }
  }
  return from;
}

// the mod's folder name: letters, digits, - and _
void cleanName() {
  for (char* p = E.mod; *p; p++) {
    if (!std::isalnum((unsigned char)*p) && *p != '-' && *p != '_') {
      *p = '-';
    }
  }
  if (E.mod[0] == '\0') {
    std::snprintf(E.mod, sizeof(E.mod), "my-maps");
  }
}

bool inLevel(const std::string& room) { return std::find(E.order.begin(), E.order.end(), room) != E.order.end(); }

// the level as the editor has it (its rooms in order; an empty room left out but the start's)
PortLevel levelNow() {
  PortLevel l = E.lv;
  l.rooms.clear();
  for (const std::string& room : E.order) {
    auto it = E.rooms.find(room);
    if (it != E.rooms.end() && !it->second.empty()) {
      std::vector<PortMapThing> list = it->second;
      for (PortMapThing& t : list) {
        // (a level's things carry no conditions or flags: it never writes the file)
        PortMapThing c;
        portMapThingInit(&c, t.type);
        std::memcpy(c.id, t.id, sizeof(c.id));
        std::memcpy(c.pos, t.pos, sizeof(c.pos));
        c.ry = t.ry;
        c.hidden = t.hidden;
        std::memcpy(c.to, t.to, sizeof(c.to));
        std::memcpy(c.entrance, t.entrance, sizeof(c.entrance));
        std::memcpy(c.target, t.target, sizeof(c.target));
        c.arg = t.arg;
        std::memcpy(c.model, t.model, sizeof(c.model));
        std::snprintf(c.say, sizeof(c.say), "%s", portLevelCleanSay(t.say).c_str());
        std::memcpy(c.shop, t.shop, sizeof(c.shop));
        c.shopCount = t.shopCount;
        std::memcpy(c.shows[0], t.shows[0], sizeof(c.shows[0]));
        c.radius = t.radius;
        t = c;
      }
      l.rooms.emplace_back(room, std::move(list));
    }
  }
  return l;
}

void pushLive() {
  if (E.level) {
    portLevelPush(levelNow());
    return;
  }
  const auto& t = things();
  portMapEditsSetLive(modId().c_str(), E.room.c_str(), t.data(), int(t.size()));
}

// the room's things (a mod's from the store, as last loaded, once a session; a level's from the level)
void loadRoom() {
  // (a mod's room with no unsaved change is read from the store again: an empty list left by a look at things()
  // while the editor was closed hid the saved things when it opened again)
  if (E.rooms.count(E.room) == 0 || (!E.level && !E.dirty[E.room])) {
    std::vector<PortMapThing> list;
    if (!E.level) {
      const int n = portMapEditsCount(modId().c_str(), E.room.c_str());
      for (int i = 0; i < n; i++) {
        if (const PortMapThing* t = portMapEditsGet(modId().c_str(), E.room.c_str(), i)) {
          list.push_back(*t);
        }
      }
    }
    E.rooms[E.room] = list;
  }
  E.undo.clear();
  E.redo.clear();
  E.sel = -1;
  E.pickPart = false;
  pushLive();
}

void remember() {
  E.undo.push_back(things());
  if (E.undo.size() > 100) {
    E.undo.erase(E.undo.begin());
  }
  E.redo.clear();
  E.dirty[E.room] = true;
}

// a level's room is the level's from its first change (8 at most)
bool roomTaken() {
  if (!E.level || inLevel(E.room)) {
    return true;
  }
  if (int(E.order.size()) >= PORT_LEVEL_ROOMS) {
    say(portTr("A level has 8 rooms at most: this room can't be one of them"));
    return false;
  }
  if (int(things().size()) >= PORT_LEVEL_ROOM_THINGS) {
    return false;
  }
  E.order.push_back(E.room);
  return true;
}

void changed() { pushLive(); }

// the look's direction from yaw and pitch
void forward(float out[3]) {
  out[0] = std::sin(E.yaw) * std::cos(E.pitch);
  out[1] = std::sin(E.pitch);
  out[2] = -std::cos(E.yaw) * std::cos(E.pitch);
}

void applyCamera() {
  float f[3], at[3];
  forward(f);
  for (int i = 0; i < 3; i++) {
    at[i] = E.eye[i] + f[i] * 100.f;
  }
  portViewEditorSet(E.on && !E.test ? 1 : 0, E.eye, at);
}

// the "id" of a mod.json's text ("" when it has none)
std::string manifestId(const std::string& json) {
  const size_t key = json.find("\"id\"");
  if (key == std::string::npos) {
    return {};
  }
  const size_t open = json.find('"', json.find(':', key + 4));
  if (open == std::string::npos) {
    return {};
  }
  const size_t close = json.find('"', open + 1);
  return close == std::string::npos ? std::string() : json.substr(open + 1, close - open - 1);
}

bool anyDirty() {
  for (const auto& [room, d] : E.dirty) {
    if (d) {
      return true;
    }
  }
  return false;
}

bool saveLevel() {
  const PortLevel l = levelNow();
  const std::string why = portLevelCheck(l);
  if (!why.empty()) {
    say(portTr(why.c_str()));
    return false;
  }
  if (E.levelId.empty()) {
    E.levelId = portLevelNewId(l.name);
  }
  if (!portLevelSave(E.levelId, l)) {
    say(portTr("Couldn't write the level's file"));
    return false;
  }
  E.dirty.clear();
  say(portTr("The level is saved"));
  portModeGoal(PB_EDITOR, "room"); // (the Playbill, port/include/port/playbill.h: a room made; rank 1)
  portModeRank(PB_EDITOR, 1);
  std::printf("[levels] saved %s (%d rooms)\n", E.levelId.c_str(), int(l.rooms.size()));
  std::fflush(stdout);
  return true;
}

bool save() {
  if (E.level) {
    return saveLevel();
  }
  cleanName();
  const std::string dir = portfile::join(portModsDir(), E.mod);
  const std::string manifest = dir + "/mod.json";
  const std::string existing = portfile::readFile(manifest);
  // a folder of another mod's (one installed, not made here): its own maps/*.json would be
  // replaced by this editor's list, which never read them
  if (!existing.empty() && manifestId(existing) != modId()) {
    say(portTr("That folder is another mod's: choose another name to save to"));
    return false;
  }
  SDL_CreateDirectory((dir + "/maps").c_str());
  if (existing.empty()) {
    std::string json = "{\n  \"id\": \"" + modId() + "\",\n  \"name\": \"" + E.mod +
                       "\",\n  \"version\": \"1.0\",\n  \"description\": \"Made with the map editor.\"\n}\n";
    if (!portfile::writeAll(manifest, json.data(), json.size())) {
      say(portTr("Couldn't write the mod's folder"));
      return false;
    }
  }
  // the mod's files by the room they hold ("room": "gor_01" in maps/town.json too), and whether the editor read
  // all of each: a thing with an error isn't in its list, so writing over that file would drop it
  std::map<std::string, std::vector<std::string>> filesOf;
  std::map<std::string, bool> unreadable;
  {
    int n = 0;
    char** names = SDL_GlobDirectory((dir + "/maps").c_str(), "*.json", 0, &n);
    for (int i = 0; names != nullptr && i < n; i++) {
      const std::string file = std::string("maps/") + names[i];
      std::string room;
      std::vector<PortMapThing> got;
      std::vector<std::string> errors;
      const bool ok = portMapEditsParse(portfile::readFile(dir + "/" + file), file, room, got, errors);
      if (!room.empty()) {
        filesOf[room].push_back(file);
        unreadable[room] = unreadable[room] || !ok || !errors.empty();
      }
    }
    SDL_free(names);
  }
  int rooms = 0;
  for (auto& [room, list] : E.rooms) {
    if (!E.dirty[room]) {
      continue;
    }
    if (unreadable[room]) {
      say(portTr("The room's file has things the editor can't read: fix them by hand first"));
      std::printf("[mapeditor] %s not saved: its file has things with errors\n", room.c_str());
      return false;
    }
    // (written back to the file the things came from; another file of the same room's goes, its things here)
    const std::vector<std::string>& from = filesOf[room];
    const std::string path = dir + "/" + (from.empty() ? "maps/" + room + ".json" : from[0]);
    if (list.empty()) {
      SDL_RemovePath(path.c_str());
    } else {
      const std::string text = portMapEditsWrite(room, list);
      if (!portfile::writeAll(path, text.data(), text.size())) {
        say(portTr("Couldn't write the room's file"));
        return false;
      }
    }
    for (size_t i = 1; i < from.size(); i++) {
      SDL_RemovePath((dir + "/" + from[i]).c_str()); // (once the room's things are all in the one)
    }
    E.dirty[room] = false;
    rooms++;
  }
  portModsReload(); // (the mod manager lists it; the store has its things)
  say(rooms > 0 ? portTr("Saved to the mods folder") : portTr("Nothing to save"));
  if (rooms > 0) {
    portModeGoal(PB_EDITOR, "room"); // (the Playbill: a room made; rank 1)
    portModeRank(PB_EDITOR, 1);
  }
  return true;
}

void panelPadOff() {
  if (E.panelPad) {
    E.panelPad = false;
    if (!E.pageOpen) {
      portUiReleaseInput(); // (the controller is the editor's again, not the panel's)
    }
  }
}

void start() {
  // (the mods' map editor is the experimental feature map_editor, port/include/port/labs.h: shown in its place,
  // tagged; turned off only by a test's $TTYD_LABS. A level's editing is levels')
  if (!available() || (!E.level && !portLabOn("map_editor"))) {
    return;
  }
  cleanName();
  E.on = true;
  E.test = false;
  E.room = portMapEditsRoomName();
  float at[3];
  if (portViewEditorGame(E.eye, at)) {
    const float dx = at[0] - E.eye[0], dy = at[1] - E.eye[1], dz = at[2] - E.eye[2];
    E.yaw = std::atan2(dx, -dz);
    E.pitch = std::atan2(dy, std::sqrt(dx * dx + dz * dz));
  }
  E.last = SDL_GetTicksNS();
  E.device = portMenuPadInUse() ? 1 : portUiTouchOn() ? 2 : 0;
  E.closeAskAt = E.discardAskAt = 0;
  if (!kindAllowed(E.palette)) {
    E.palette = PORT_MT_PIPE;
  }
  loadRoom();
  portMapEditsHold(1);
  applyCamera();
  std::printf("[mapeditor] opened in %s (%s)\n", E.room.c_str(), E.level ? "a level" : "a mod");
  std::fflush(stdout);
}

// the level's editing over: the file's own state back (the levels' hold)
void levelClose() {
  E.level = false;
  E.playing = false;
  E.opening = false;
  E.rooms.clear();
  E.dirty.clear();
  E.order.clear();
  E.levelId.clear();
  E.testSpotSet = false;
}

void stop(bool asked = false) {
  // unsaved edits are saved; when they can't be (a replay or online play starting, which
  // closes the editor, or a failed save) they are kept for the next time it opens
  bool keep = false;
  if (asked && E.level && anyDirty() && available()) {
    // a level that can't be saved yet (no start, a goal it lacks): its work was dropped as it closed; now it
    // stays open and says why, and closing again within a few seconds leaves without saving
    const Uint64 now = SDL_GetTicks();
    const bool again = E.closeAskAt != 0 && now - E.closeAskAt < 5000;
    E.closeAskAt = 0;
    if (!again && !save()) {
      E.closeAskAt = now;
      say(E.said + "  " + portTr("(close again to leave without saving)"));
      return;
    }
    if (again) {
      E.dirty.clear(); // (left without saving, as asked)
    }
  }
  if (anyDirty()) {
    keep = !available() || !save();
    if (keep && !available() && !E.level) {
      say(portTr("Unsaved changes kept: they are saved when the editor next closes"));
    }
  }
  E.on = false;
  E.test = false;
  E.dragging = E.looking = false;
  panelPadOff();
  portViewEditorSet(0, E.eye, E.eye);
  portMapEditsHold(0);
  if (E.level) {
    // the level's things gone in the same game frame the hold lets Mario go (map edits' framePre: the hold, then
    // the respawn), before he moves: the levels' end of the hold comes after that frame's game, and Mario,
    // standing on the level's coins, took them into the file's own pouch first
    portMapEditsLevelOn(0);
    portLevelHoldEnd(); // (the file's own again; Mario back where the level's editing began)
    levelClose();
    E.undo.clear();
    E.redo.clear();
    return;
  }
  portMapEditsSetLive(nullptr, nullptr, nullptr, 0); // (from the mod's files from now on)
  if (!keep) {
    E.rooms.clear();
    E.dirty.clear();
  }
  E.undo.clear();
  E.redo.clear();
}

// "Mod to save to" changed (to): the edits so far saved to the mod they were made for first
// (refused while they can't be), then the new mod's things read for this room, its undo fresh
bool switchMod(const char* to) {
  char name[sizeof(E.mod)];
  std::snprintf(name, sizeof(name), "%s", to);
  if (std::strcmp(name, E.mod) == 0) {
    return true;
  }
  if (anyDirty() && (!available() || !save())) {
    say(portTr("Save this mod's changes first (or discard them)"));
    return false;
  }
  std::snprintf(E.mod, sizeof(E.mod), "%s", name);
  cleanName();
  E.rooms.clear();
  E.dirty.clear();
  E.undo.clear();
  E.redo.clear();
  if (E.on) {
    loadRoom(); // (that mod's things)
  }
  return true;
}

void discard() {
  if (E.level) {
    // (a level's room back to the level as last saved)
    PortLevel saved;
    std::string why;
    std::vector<PortMapThing> list;
    if (!E.levelId.empty() && portLevelLoad(E.levelId, saved, why)) {
      for (const auto& r : saved.rooms) {
        if (r.first == E.room) {
          list = r.second;
        }
      }
    }
    E.rooms[E.room] = list;
    E.undo.clear();
    E.redo.clear();
    E.sel = -1;
    pushLive();
  } else {
    E.rooms.erase(E.room);
    E.dirty[E.room] = false;
    loadRoom();
  }
  say(portTr("Changes to this room discarded"));
}

// test play from a spot of the room (Mario put there, the room's things placed again: an instant restart)
void testFrom(const float spotIn[3], const std::string& room) {
  const float spot[3] = {spotIn[0], spotIn[1], spotIn[2]};
  E.testSpotSet = true;
  E.testRoom = room;
  std::copy(spot, spot + 3, E.testSpot);
  E.test = true;
  E.dragging = E.looking = false;
  panelPadOff();
  portMapEditsHold(0);
  applyCamera();
  if (E.level) {
    portMapEditsLevelReset();
    portLevelGo(E.testRoom.c_str(), E.testSpot);
  } else {
    portMapEditsRespawn();
    portMapEditsPutMario(E.testSpot, 0.f);
  }
  say(portTr("Test play from here: T or Back held to start again, Tab or Back to edit"));
  std::printf("[mapeditor] test play from %.0f %.0f %.0f in %s\n", spot[0], spot[1], spot[2], E.room.c_str());
  std::fflush(stdout);
}

void restartTest() {
  if (!E.testSpotSet) {
    float p[3];
    if (!portMapEditsMario(p)) {
      return;
    }
    testFrom(p, E.room);
    return;
  }
  // (a mod's test has no hold to take Mario to another room: from here then)
  testFrom(E.testSpot, E.level || E.testRoom == E.room ? E.testRoom : E.room);
}

void toggleTest() {
  E.test = !E.test;
  E.dragging = E.looking = false;
  panelPadOff();
  portMapEditsHold(E.test ? 0 : 1);
  applyCamera();
  say(E.test ? portTr("Test play: Tab or Back to edit again") : portTr("Editing"));
}

void snapGrid(float p[3]) {
  if (E.grid && E.gridSize > 0.f) {
    p[0] = std::round(p[0] / E.gridSize) * E.gridSize;
    p[2] = std::round(p[2] / E.gridSize) * E.gridSize;
  }
}

// the point a ray hit put down on the floor under it (a wall's: the floor below), on the grid
void toFloor(float p[3]) {
  snapGrid(p);
  float q[3] = {p[0], p[1] + 5.f, p[2]};
  if (portMapEditsFloor(q)) {
    p[1] = q[1];
  }
}

// a level's start or goal is one: the old one goes
void dropOthers(int type) {
  if (!E.level || (type != PORT_MT_START && type != PORT_MT_GOAL)) {
    return;
  }
  for (auto& [room, list] : E.rooms) {
    for (size_t i = 0; i < list.size();) {
      if (list[i].type == type) {
        list.erase(list.begin() + long(i));
        E.dirty[room] = true;
      } else {
        i++;
      }
    }
  }
}

// a new thing of the palette's kind at p (on the floor)
void placeAt(const float at[3]) {
  if (!roomTaken()) {
    return;
  }
  if (E.level && int(things().size()) >= PORT_LEVEL_ROOM_THINGS) {
    say(portTr("A room of a level takes 96 things at most"));
    return;
  }
  float p[3] = {at[0], at[1], at[2]};
  toFloor(p);
  PortMapThing t;
  portMapThingInit(&t, E.palette);
  std::copy(p, p + 3, t.pos);
  t.ry = E.rot;
  if (portMapThingBlock(E.palette)) {
    t.pos[1] += 60.f; // (blocks float, as the game's)
  }
  if (E.palette == PORT_MT_HEART_BLOCK) {
    t.arg = 10;
  } else if (E.palette == PORT_MT_JUMP_STAND) {
    t.arg = 130;
  } else if (E.palette == PORT_MT_BLOCK || E.palette == PORT_MT_ITEM) {
    long long item = 0;
    port_evt::constantValue("ITEM_MUSHROOM", item);
    t.arg = int(item);
  } else if (E.palette == PORT_MT_BADGE_BLOCK) {
    long long item = 0;
    port_evt::constantValue("ITEM_POWER_JUMP", item);
    t.arg = int(item);
  } else if (E.palette == PORT_MT_NPC) {
    const char* m = E.level ? portMapEditsSafeModel(E.safeModel) : portMapEditsModel(E.model);
    std::snprintf(t.model, sizeof(t.model), "%s", m != nullptr ? m : "c_kinopio");
    std::snprintf(t.say, sizeof(t.say), "%s", "Hello!");
  } else if (E.palette == PORT_MT_SIGN) {
    std::snprintf(t.say, sizeof(t.say), "%s", "A sign.");
  } else if (E.palette == PORT_MT_ZONE || E.palette == PORT_MT_GOAL) {
    t.radius = 40.f;
  } else if (E.palette == PORT_MT_ENEMY) {
    t.arg = E.formation;
    if (const char* name = portMapEditsFormationName(E.formation)) {
      std::snprintf(t.target, sizeof(t.target), "%s", name);
    }
  }
  if (E.palette == PORT_MT_PIPE || E.palette == PORT_MT_ZONE) {
    // (somewhere to go: the room's own first entrance, so it works at once)
    std::snprintf(t.to, sizeof(t.to), "%s", E.room.c_str());
    if (const char* e = portMapEditsEntrance(0)) {
      std::snprintf(t.entrance, sizeof(t.entrance), "%s", e);
    }
  }
  remember();
  dropOthers(E.palette);
  things().push_back(t);
  E.sel = int(things().size()) - 1;
  changed();
}

// a room change of the palette's kind (no place in the room)
void addChange() {
  if (!roomTaken()) {
    return;
  }
  PortMapThing t;
  portMapThingInit(&t, E.palette);
  if (E.palette == PORT_MT_EXIT) {
    if (const char* e = portMapEditsEntrance(0)) {
      std::snprintf(t.target, sizeof(t.target), "%s", e);
    }
    std::snprintf(t.to, sizeof(t.to), "%s", E.room.c_str());
  } else if (E.palette == PORT_MT_MUSIC) {
    if (const char* m = portMapEditsMusic(E.music)) {
      std::snprintf(t.target, sizeof(t.target), "%s", m);
    }
  } else if (E.palette == PORT_MT_LIGHT) {
    t.arg = E.light;
  } else if (E.palette == PORT_MT_MOVE) {
    if (const char* a = portMapEditsRoomActor(0)) {
      std::snprintf(t.target, sizeof(t.target), "%s", a);
      portMapEditsActorPos(a, t.pos);
    }
  } else if (E.palette == PORT_MT_HIDE_COLLISION || E.palette == PORT_MT_SHOW_COLLISION) {
    if (const char* c = portMapEditsRoomCollision(0)) {
      std::snprintf(t.target, sizeof(t.target), "%s", c);
    }
  } else if (E.palette == PORT_MT_HIDE_MODEL || E.palette == PORT_MT_SHOW_MODEL) {
    if (const char* m = portMapEditsRoomModel(0)) {
      std::snprintf(t.target, sizeof(t.target), "%s", m);
    }
  }
  // (a room has one music and one light: the old one goes)
  remember();
  if (E.palette == PORT_MT_MUSIC || E.palette == PORT_MT_LIGHT) {
    auto& list = things();
    list.erase(std::remove_if(list.begin(), list.end(), [](const PortMapThing& o) { return o.type == E.palette; }),
               list.end());
  }
  things().push_back(t);
  E.sel = int(things().size()) - 1;
  changed();
}

// the picture's point (window pixels) as the camera's 0-1, and back
bool toPicture(ImVec2 m, float& sx, float& sy) {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  float r[4];
  portViewEditorPicture(size.x, size.y, r);
  if (r[2] <= 0.f || r[3] <= 0.f) {
    return false;
  }
  sx = (m.x - r[0]) / r[2];
  sy = (m.y - r[1]) / r[3];
  return sx >= 0.f && sx <= 1.f && sy >= 0.f && sy <= 1.f;
}

bool toWindow(const float p[3], ImVec2& out) {
  float sx, sy, r[4];
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  if (!portViewEditorProject(p, &sx, &sy)) {
    return false;
  }
  portViewEditorPicture(size.x, size.y, r);
  out = ImVec2(r[0] + sx * r[2], r[1] + sy * r[3]);
  return true;
}

// where the picture's point hits the room's collision
bool hitAt(float sx, float sy, float out[3]) {
  float o[3], d[3];
  return portViewEditorRay(sx, sy, o, d) && portMapEditsCast(o, d, 5000.f, out);
}

// the thing whose marker is under the window point, -1 none
int markerAt(ImVec2 m) {
  int best = -1;
  // (a fingertip covers far more than the marker: a touch picks from further off)
  const float reach = E.device == 2 ? std::max(36.f, markPx() * 2.f) : std::max(18.f, markPx());
  float bestD = reach * reach;
  for (int i = 0; i < int(things().size()); i++) {
    ImVec2 w;
    if (!portMapThingHasPos(things()[i].type) || !toWindow(things()[i].pos, w)) {
      continue;
    }
    const float d = (w.x - m.x) * (w.x - m.x) + (w.y - m.y) * (w.y - m.y);
    if (d < bestD) {
      bestD = d;
      best = i;
    }
  }
  return best;
}

void deleteSelected() {
  if (E.sel < 0 || E.sel >= int(things().size())) {
    return;
  }
  remember();
  things().erase(things().begin() + E.sel);
  E.sel = std::min(E.sel, int(things().size()) - 1);
  changed();
}

void undo() {
  if (E.undo.empty()) {
    return;
  }
  E.redo.push_back(things());
  things() = E.undo.back();
  E.undo.pop_back();
  E.dirty[E.room] = true;
  E.sel = std::min(E.sel, int(things().size()) - 1);
  changed();
}

void redo() {
  if (E.redo.empty()) {
    return;
  }
  E.undo.push_back(things());
  things() = E.redo.back();
  E.redo.pop_back();
  E.dirty[E.room] = true;
  E.sel = std::min(E.sel, int(things().size()) - 1);
  changed();
}

void copySelected() {
  if (E.sel < 0 || E.sel >= int(things().size())) {
    say(portTr("Pick a thing to copy first"));
    return;
  }
  E.clip = things()[size_t(E.sel)];
  E.hasClip = true;
  say(portTr("Copied"));
}

// the copy at the ghost's point (the pointer's, or the middle's), else beside the original
void paste() {
  if (!E.hasClip || !kindAllowed(E.clip.type) || !roomTaken()) {
    return;
  }
  if (E.level && int(things().size()) >= PORT_LEVEL_ROOM_THINGS) {
    say(portTr("A room of a level takes 96 things at most"));
    return;
  }
  PortMapThing t = E.clip;
  if (portMapThingPlaced(t.type)) {
    if (E.ghostOk) {
      std::copy(E.ghost, E.ghost + 3, t.pos);
      if (portMapThingBlock(t.type)) {
        t.pos[1] += 60.f;
      }
    } else {
      t.pos[0] += 20.f;
    }
  }
  t.id[0] = '\0'; // (ids are one thing's)
  remember();
  dropOthers(t.type);
  things().push_back(t);
  E.sel = int(things().size()) - 1;
  changed();
  say(portTr("Pasted"));
}

void nudge(float dx, float dy, float dz, float dry) {
  if (E.sel < 0 || E.sel >= int(things().size())) {
    if (dry != 0.f) {
      E.rot = std::fmod(E.rot + dry + 360.f, 360.f); // (the next one placed)
      say(portTrf("Facing %.0f", E.rot));
    }
    return;
  }
  remember();
  PortMapThing& t = things()[E.sel];
  // (x and z along the camera's look, as the screen shows them)
  const float c = std::cos(E.yaw), s = std::sin(E.yaw);
  const float step = E.grid ? E.gridSize / 5.f : 1.f;
  t.pos[0] += (dx * c - dz * s) * step;
  t.pos[2] += (dx * s + dz * c) * step;
  t.pos[1] += dy;
  t.ry = std::fmod(t.ry + dry + 360.f, 360.f);
  changed();
}

void snapSelected() {
  if (E.sel < 0 || E.sel >= int(things().size())) {
    return;
  }
  remember();
  PortMapThing& t = things()[E.sel];
  const bool block = portMapThingBlock(t.type);
  // (looked for from below its own top: a block from under its bottom, the rest from just above their
  // feet; from higher up the thing's own collision was the floor found, and it rose with each press)
  float p[3] = {t.pos[0], t.pos[1] - (block ? 60.f : 35.f), t.pos[2]};
  if (portMapEditsFloor(p)) {
    t.pos[1] = p[1] + (block ? 60.f : 0.f);
  }
  changed();
}

void toggleGrid() {
  E.grid = !E.grid;
  say(E.grid ? portTrf("Grid on (%.0f)", E.gridSize) : portTr("Grid off"));
}

void gridSize() {
  E.gridSize = E.gridSize >= 40.f ? 10.f : E.gridSize * 2.f;
  say(portTrf("Grid %.0f", E.gridSize));
}

// the ghost's point as a test's spot: the pointer's or the middle's
void testFromGhost() {
  float p[3];
  if (E.ghostOk) {
    std::copy(E.ghost, E.ghost + 3, p);
  } else if (!portMapEditsMario(p)) {
    return;
  }
  testFrom(p, E.room);
}

// a level played from its start (saved first): the editor waits, then opens again for the results' Edit
void playLevel() {
  const PortLevel l = levelNow();
  const std::string why = portLevelPlayCheck(l);
  if (!why.empty()) {
    say(portTr(why.c_str()));
    return;
  }
  if (!saveLevel()) {
    return;
  }
  E.on = false;
  E.test = false;
  E.dragging = E.looking = false;
  panelPadOff();
  portViewEditorSet(0, E.eye, E.eye);
  portMapEditsHold(0);
  E.playing = true;
  portLevelPush(l);
  const PortLevelRules rules = portLevelRulesOf(l, E.levelId);
  portLevelPlayEditable(1); // (its results card offers Edit: the editor again)
  portLevelPlayBegin(&rules);
}

SDL_Gamepad* pad() { return SDL_GetGamepadFromPlayerIndex(0); }

float stick(SDL_Gamepad* p, SDL_GamepadAxis a) {
  if (p == nullptr) {
    return 0.f;
  }
  const float v = float(SDL_GetGamepadAxis(p, a)) / 32767.f;
  return std::fabs(v) < 0.18f ? 0.f : v;
}

// --- the panel ---

// a room of portAreaRooms by name, -1 none
int roomIndex(const char* map) {
  for (int i = 0; i < portAreaRoomCount; i++) {
    if (std::strcmp(portAreaRooms[i].map, map) == 0) {
      return i;
    }
  }
  return -1;
}

// a link's room and entrance: pickers from the area maps' rooms and their exits (a level's rooms first)
void linkFields(PortMapThing& t, bool& edit) {
  ImGui::SetNextItemWidth(std::min(160.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
  if (ImGui::BeginCombo(portTrLabel("Room##to"), t.to[0] ? t.to : "-")) {
    if (E.level) {
      for (const std::string& r : E.order) {
        if (ImGui::Selectable((r + "##lv").c_str(), r == t.to)) {
          std::snprintf(t.to, sizeof(t.to), "%s", r.c_str());
          t.entrance[0] = '\0';
          edit = true;
        }
      }
      ImGui::Separator();
    }
    for (int i = 0; i < portAreaRoomCount; i++) {
      const char* m = portAreaRooms[i].map;
      if (ImGui::Selectable(m, std::strcmp(m, t.to) == 0)) {
        std::snprintf(t.to, sizeof(t.to), "%s", m);
        t.entrance[0] = '\0';
        edit = true;
      }
    }
    ImGui::EndCombo();
  }
  portui::sameLineOr(160.f * panelScale());
  ImGui::SetNextItemWidth(std::min(160.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
  const int room = roomIndex(t.to);
  if (ImGui::BeginCombo(portTrLabel("Entrance##to"), t.entrance[0] ? t.entrance : "-")) {
    for (int i = 0; i < portAreaExitCount; i++) {
      if (portAreaExits[i].room == room && room >= 0 &&
          ImGui::Selectable(portAreaExits[i].hit, std::strcmp(portAreaExits[i].hit, t.entrance) == 0)) {
        std::snprintf(t.entrance, sizeof(t.entrance), "%s", portAreaExits[i].hit);
        edit = true;
      }
    }
    // (this room's own, for a link inside it)
    if (std::strcmp(t.to, E.room.c_str()) == 0) {
      for (int i = 0; const char* e = portMapEditsEntrance(i); i++) {
        if (ImGui::Selectable(e, std::strcmp(e, t.entrance) == 0)) {
          std::snprintf(t.entrance, sizeof(t.entrance), "%s", e);
          edit = true;
        }
      }
    }
    ImGui::EndCombo();
  }
}

// an item from the game's list (its names in the game's text), or by its header name or number
bool itemField(const char* label, int& item) {
  bool edit = false;
  char name[64] = "-";
  portMapEditsItemName(item, name, int(sizeof(name)));
  ImGui::SetNextItemWidth(std::min(220.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
  if (ImGui::BeginCombo(label, name)) {
    for (int i = 1; i < 0x160; i++) {
      char n[64];
      if (!portMapEditsItemName(i, n, int(sizeof(n)))) {
        continue;
      }
      ImGui::PushID(i);
      if (ImGui::Selectable(n, i == item)) {
        item = i;
        edit = true;
      }
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  if (!E.level) {
    char buf[48];
    std::snprintf(buf, sizeof(buf), "%d", item);
    ImGui::SetNextItemWidth(std::min(120.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    if (ImGui::InputText(portTrLabel("Or by name##item"), buf, sizeof(buf), ImGuiInputTextFlags_EnterReturnsTrue)) {
      long long v = 0;
      if (port_evt::constantValue(buf, v) || (v = std::atoll(buf)) > 0) {
        item = int(v);
        edit = true;
      } else {
        say(portTr("No such item (a number, or a name such as ITEM_MUSHROOM)"));
      }
    }
  }
  return edit;
}

// a pick of the room's own (collisions, models, mobjs and NPCs), or typed
bool targetField(PortMapThing& t, const char* (*list)(int), const char* label) {
  bool edit = false;
  ImGui::SetNextItemWidth(std::min(260.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
  if (ImGui::BeginCombo(portTrLabel(label), t.target[0] ? t.target : "-")) {
    for (int i = 0; const char* n = list(i); i++) {
      ImGui::PushID(i);
      if (ImGui::Selectable(n, std::strcmp(n, t.target) == 0)) {
        std::snprintf(t.target, sizeof(t.target), "%s", n);
        edit = true;
        if (t.type == PORT_MT_MOVE) {
          portMapEditsActorPos(n, t.pos); // (from where it is)
        }
      }
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  return edit;
}

void thingPanel(PortMapThing& t) {
  bool edit = false;
  portui::dottedHeading(kindLabel(t.type));
  if (portMapThingHasPos(t.type)) {
    ImGui::SetNextItemWidth(std::min(260.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    if (ImGui::DragFloat3(portTrLabel("Place##pos"), t.pos, 1.f, -20000.f, 20000.f, "%.0f")) {
      edit = true;
    }
    if (ImGui::IsItemActivated()) {
      remember();
    }
    portui::sameLineOrSmallButton(portTrLabel("On the floor"));
    if (ImGui::SmallButton(portTrLabel("On the floor"))) {
      snapSelected();
    }
  }
  if (t.type == PORT_MT_NPC || t.type == PORT_MT_ENEMY || t.type == PORT_MT_START) {
    ImGui::SetNextItemWidth(std::min(260.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    edit |= ImGui::SliderFloat(portTrLabel("Facing"), &t.ry, 0.f, 359.f, "%.0f");
  }
  if (t.type == PORT_MT_NPC) {
    ImGui::SetNextItemWidth(std::min(260.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    if (E.level) {
      int now = -1;
      for (int i = 0; const char* m = portMapEditsSafeModel(i); i++) {
        now = std::strcmp(m, t.model) == 0 ? i : now;
      }
      if (ImGui::BeginCombo(portTrLabel("Character##thing"), now >= 0 ? portTr(portMapEditsSafeModelName(now)) : t.model)) {
        for (int i = 0; const char* m = portMapEditsSafeModel(i); i++) {
          if (ImGui::Selectable(portTr(portMapEditsSafeModelName(i)), i == now)) {
            std::snprintf(t.model, sizeof(t.model), "%s", m);
            edit = true;
          }
        }
        ImGui::EndCombo();
      }
    } else if (ImGui::BeginCombo(portTrLabel("Model"), t.model)) {
      for (int i = 0; const char* m = portMapEditsModel(i); i++) {
        if (ImGui::Selectable(m, std::strcmp(m, t.model) == 0)) {
          std::snprintf(t.model, sizeof(t.model), "%s", m);
          edit = true;
        }
      }
      ImGui::EndCombo();
    }
  }
  if (t.type == PORT_MT_ENEMY) {
    char now[160];
    ImGui::SetNextItemWidth(std::min(320.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    const bool have = portMapEditsFormation(t.arg, now, int(sizeof(now)));
    if (ImGui::BeginCombo(portTrLabel("Battle##thing"), have ? now : "-")) {
      for (int i = 0; portMapEditsFormation(i, now, int(sizeof(now))); i++) {
        ImGui::PushID(i);
        if (ImGui::Selectable(now, i == t.arg)) {
          t.arg = i;
          const char* name = portMapEditsFormationName(i);
          std::snprintf(t.target, sizeof(t.target), "%s", name != nullptr ? name : "");
          edit = true;
        }
        ImGui::PopID();
      }
      ImGui::EndCombo();
    }
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled)); // (wrapped)
    ImGui::TextWrapped("%s", portTr("The room's own battles; the enemy looks like its first."));
    ImGui::PopStyleColor();
  }
  if (t.type == PORT_MT_GOAL || t.type == PORT_MT_ZONE) {
    ImGui::SetNextItemWidth(std::min(200.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    if (t.radius <= 0.f) {
      t.radius = 40.f;
    }
    edit |= ImGui::SliderFloat(portTrLabel("Size"), &t.radius, 10.f, 300.f, "%.0f");
  }
  if (t.type == PORT_MT_PIPE || t.type == PORT_MT_ZONE || t.type == PORT_MT_JUMP_STAND || t.type == PORT_MT_EXIT) {
    ImGui::TextUnformatted(portTr(t.type == PORT_MT_JUMP_STAND ? "Throws Mario to (or none):" : "Leads to:"));
    linkFields(t, edit);
  }
  if (t.type == PORT_MT_HEART_BLOCK) {
    ImGui::SetNextItemWidth(std::min(200.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    edit |= ImGui::InputInt(portTrLabel("Price"), &t.arg);
    t.arg = std::clamp(t.arg, 0, 999);
  }
  if (t.type == PORT_MT_JUMP_STAND) {
    ImGui::SetNextItemWidth(std::min(200.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    edit |= ImGui::SliderInt(portTrLabel("Power"), &t.arg, 20, 600);
  }
  if (t.type == PORT_MT_BLOCK || t.type == PORT_MT_BADGE_BLOCK || t.type == PORT_MT_BRICK ||
      t.type == PORT_MT_HIDDEN_BLOCK || t.type == PORT_MT_ITEM) {
    edit |= itemField(portTrLabel("Item##thing"), t.arg);
  }
  if (t.type == PORT_MT_SIGN || t.type == PORT_MT_NPC) {
    ImGui::SetNextItemWidth(std::min(320.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    // (a level's words are shorter: they go with its code)
    edit |= ImGui::InputTextMultiline(portTrLabel("Words"), t.say, E.level ? size_t(PORT_LEVEL_SAY) : sizeof(t.say),
                                      ImVec2(320.f, 60.f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled)); // (wrapped)
    ImGui::TextWrapped("%s", portTr("The game's tags work: <p> a new box, <k> wait for A."));
    ImGui::PopStyleColor();
  }
  if (t.type == PORT_MT_NPC) {
    char shop[128] = "";
    size_t n = 0;
    for (int k = 0; k < t.shopCount; k++) {
      n += std::snprintf(shop + n, sizeof(shop) - n, k ? ",%d" : "%d", t.shop[k]);
    }
    ImGui::SetNextItemWidth(std::min(320.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    if (ImGui::InputText(portTrLabel("Shop's items"), shop, sizeof(shop), ImGuiInputTextFlags_EnterReturnsTrue)) {
      t.shopCount = 0;
      for (char* p = std::strtok(shop, ", "); p != nullptr && t.shopCount < PORT_MT_SHOP_MAX; p = std::strtok(nullptr, ", ")) {
        long long v = 0;
        if (port_evt::constantValue(p, v) || (v = std::atoll(p)) > 0) {
          t.shop[t.shopCount++] = int(v);
        }
      }
      edit = true;
    }
  }
  if (t.type == PORT_MT_SWITCH) {
    ImGui::SetNextItemWidth(std::min(200.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    edit |= ImGui::InputText(portTrLabel("Shows (an id)"), t.shows[0], sizeof(t.shows[0]));
  }
  if (t.type == PORT_MT_MUSIC) {
    ImGui::SetNextItemWidth(std::min(260.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    if (ImGui::BeginCombo(portTrLabel("Music##thing"), t.target[0] ? t.target : "-")) {
      for (int i = 0; const char* m = portMapEditsMusic(i); i++) {
        if (ImGui::Selectable(m, std::strcmp(m, t.target) == 0)) {
          std::snprintf(t.target, sizeof(t.target), "%s", m);
          edit = true;
        }
      }
      ImGui::EndCombo();
    }
  }
  if (t.type == PORT_MT_LIGHT) {
    ImGui::SetNextItemWidth(std::min(260.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    if (ImGui::BeginCombo(portTrLabel("Light##thing"), portTr(kLights[std::clamp(t.arg, 0, PORT_MT_LIGHT_COUNT - 1)]))) {
      for (int i = 0; i < PORT_MT_LIGHT_COUNT; i++) {
        if (ImGui::Selectable(portTr(kLights[i]), i == t.arg)) {
          t.arg = i;
          edit = true;
        }
      }
      ImGui::EndCombo();
    }
  }
  if (portMapThingTargets(t.type)) {
    if (t.type == PORT_MT_EXIT) {
      ImGui::SetNextItemWidth(std::min(260.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
      if (ImGui::BeginCombo(portTrLabel("This room's entrance"), t.target)) {
        for (int i = 0; const char* e = portMapEditsEntrance(i); i++) {
          if (ImGui::Selectable(e, std::strcmp(e, t.target) == 0)) {
            std::snprintf(t.target, sizeof(t.target), "%s", e);
            edit = true;
          }
        }
        ImGui::EndCombo();
      }
    } else if (t.type == PORT_MT_HIDE_COLLISION || t.type == PORT_MT_SHOW_COLLISION) {
      edit |= targetField(t, portMapEditsRoomCollision, "Collision##target");
      portui::sameLineOrSmallButton(portTrLabel("Pick in the room##target"));
      if (ImGui::SmallButton(portTrLabel("Pick in the room##target"))) {
        E.pickPart = true;
        say(portTr("Click or tap the room's floor or wall to pick it"));
      }
    } else if (t.type == PORT_MT_HIDE_MODEL || t.type == PORT_MT_SHOW_MODEL) {
      edit |= targetField(t, portMapEditsRoomModel, "Part##target");
    } else if (t.type == PORT_MT_MOVE || t.type == PORT_MT_REMOVE_MOBJ || t.type == PORT_MT_REMOVE_NPC) {
      edit |= targetField(t, portMapEditsRoomActor, "Object##target");
    } else {
      ImGui::SetNextItemWidth(std::min(260.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
      edit |= ImGui::InputText(portTrLabel("The room's own (by name)"), t.target, sizeof(t.target));
    }
  }
  ImGui::SetNextItemWidth(std::min(200.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
  edit |= ImGui::InputText(portTrLabel("Id (for a switch)"), t.id, sizeof(t.id));
  {
    bool hidden = t.hidden != 0;
    if (ImGui::Checkbox(portTrLabel("Hidden until shown##hidden"), &hidden)) {
      t.hidden = hidden;
      edit = true;
    }
  }
  if (!E.level) {
    ImGui::SetNextItemWidth(std::min(200.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
    edit |= ImGui::InputInt(portTrLabel("From the story's step"), &t.story);
    t.story = std::max(0, t.story);
  }
  if (edit) {
    E.dirty[E.room] = true;
    changed();
  }
}

// a field's width (want at the panel's scale, at most 60% of the row) and the label to give it: its words beside
// it when they fit, else over it on lines of their own and the field the row's width ("Time limit, secon", de's
// "Zeitlimit, Sekunden (0 kei" were cut at the panel's edge, r62)
std::string fitLabel(const char* label, float want) {
  const char* hash = std::strstr(label, "##");
  const std::string shown = hash != nullptr ? std::string(label, size_t(hash - label)) : std::string(label);
  const float avail = ImGui::GetContentRegionAvail().x;
  const float w = std::min(want, avail * 0.6f);
  if (shown.empty() || w + ImGui::GetStyle().ItemInnerSpacing.x + ImGui::CalcTextSize(shown.c_str()).x <= avail) {
    ImGui::SetNextItemWidth(w);
    return label;
  }
  ImGui::TextWrapped("%s", shown.c_str());
  ImGui::SetNextItemWidth(std::min(want * 1.25f, avail));
  return "##" + std::string(label); // (hidden, its id still its own: four "##level" fields were one)
}

// text wrapped at the panel's edge in a colour (TextDisabled and TextColored never wrap)
void wrappedIn(const ImVec4& colour, const char* text) {
  ImGui::PushStyleColor(ImGuiCol_Text, colour);
  ImGui::TextWrapped("%s", text);
  ImGui::PopStyleColor();
}

// the level's name, goal, timer and story's step
void levelPanel() {
  portui::dottedHeading(portTr("The level"));
  static char sName[PORT_LEVEL_NAME];
  static bool sTyping;
  if (!sTyping) {
    std::snprintf(sName, sizeof(sName), "%s", E.lv.name.c_str());
  }
  if (ImGui::InputText(fitLabel(portTrLabel("Name##level"), 220.f * panelScale()).c_str(), sName, sizeof(sName))) {
    E.lv.name = sName;
    E.dirty[E.room] = true;
  }
  sTyping = ImGui::IsItemActive();
  if (ImGui::BeginCombo(fitLabel(portTrLabel("Goal##level"), 220.f * panelScale()).c_str(),
                        portTr(kGoals[std::clamp(E.lv.goal, 0, PORT_LEVEL_GOAL_COUNT - 1)]))) {
    for (int i = 0; i < PORT_LEVEL_GOAL_COUNT; i++) {
      if (ImGui::Selectable(portTr(kGoals[i]), i == E.lv.goal)) {
        E.lv.goal = i;
        E.dirty[E.room] = true;
      }
    }
    ImGui::EndCombo();
  }
  if (E.lv.goal == PORT_LEVEL_GOAL_COINS || E.lv.goal == PORT_LEVEL_GOAL_ITEMS) {
    if (ImGui::InputInt(fitLabel(portTrLabel("How many##level"), 160.f * panelScale()).c_str(), &E.lv.goalCount)) {
      E.lv.goalCount = std::clamp(E.lv.goalCount, 1, PORT_LEVEL_COUNT_MAX);
      E.dirty[E.room] = true;
    }
  }
  if (ImGui::InputInt(fitLabel(E.lv.goal == PORT_LEVEL_GOAL_SURVIVE ? portTrLabel("Seconds to last##level")
                                                                    : portTrLabel("Time limit, seconds (0 none)##level"),
                               160.f * panelScale())
                          .c_str(),
                      &E.lv.timeLimit, 10, 60)) {
    E.lv.timeLimit = std::clamp(E.lv.timeLimit, 0, PORT_LEVEL_TIME_MAX);
    E.dirty[E.room] = true;
  }
  wrappedIn(ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled),
            portTrf("Played at the story's step %d (the file's step when the level was made).", E.lv.story));
  const std::string why = portLevelPlayCheck(levelNow());
  if (!why.empty()) {
    wrappedIn(ImVec4(0.69f, 0.35f, 0.f, 1.f), portTr(why.c_str())); // (the kit's gold: ink on white)
  }
  ImGui::BeginDisabled(!why.empty());
  if (ImGui::Button(portTrLabel("Play from the start##level"))) {
    playLevel();
  }
  ImGui::EndDisabled();
  portui::sameLineOrButton(portTrLabel("Copy the code##level"));
  if (ImGui::Button(portTrLabel("Copy the code##level"))) {
    const std::string code = portLevelEncode(levelNow());
    if (code.empty()) {
      say(portTr("The level can't be a code yet: see what it lacks above"));
    } else if (code.size() > PORT_LEVEL_CODE_MAX) {
      saveLevel();
      say(portTrf("Too big for a code: share its file, levels/%s.pclevel in your user folder", E.levelId.c_str()));
    } else {
      const bool copied = SDL_SetClipboardText(code.c_str());
      say(portTr(copied ? "The code is copied: paste it anywhere to share it." : "The code couldn't be copied."));
      if (copied) {
        portModeGoal(PB_EDITOR, "shared"); // (the Playbill: a level shared as a code; rank 2)
        portModeRank(PB_EDITOR, 2);
      }
    }
  }
}

// the room's own: its music and light (one each), its parts shown or hidden
void roomPanel() {
  portui::dottedHeading(portTr("This room"));
  int musicAt = -1, lightAt = -1;
  for (int i = 0; i < int(things().size()); i++) {
    musicAt = things()[size_t(i)].type == PORT_MT_MUSIC ? i : musicAt;
    lightAt = things()[size_t(i)].type == PORT_MT_LIGHT ? i : lightAt;
  }
  ImGui::SetNextItemWidth(std::min(220.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
  if (ImGui::BeginCombo(portTrLabel("Music##room"),
                        musicAt >= 0 ? things()[size_t(musicAt)].target : portTr("The room's own"))) {
    if (ImGui::Selectable(portTr("The room's own"), musicAt < 0) && musicAt >= 0) {
      E.sel = musicAt;
      deleteSelected();
    }
    for (int i = 0; const char* m = portMapEditsMusic(i); i++) {
      if (ImGui::Selectable(m, musicAt >= 0 && std::strcmp(m, things()[size_t(musicAt)].target) == 0)) {
        E.music = i;
        const int was = E.palette;
        E.palette = PORT_MT_MUSIC;
        addChange();
        E.palette = was;
        musicAt = -2; // (the list changed under it)
        break;
      }
    }
    ImGui::EndCombo();
  }
  if (musicAt == -2) {
    return;
  }
  ImGui::SetNextItemWidth(std::min(220.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
  if (ImGui::BeginCombo(portTrLabel("Light##room"),
                        portTr(kLights[lightAt >= 0 ? std::clamp(things()[size_t(lightAt)].arg, 0, PORT_MT_LIGHT_COUNT - 1) : 0]))) {
    for (int i = 0; i < PORT_MT_LIGHT_COUNT; i++) {
      if (ImGui::Selectable(portTr(kLights[i]), lightAt >= 0 ? things()[size_t(lightAt)].arg == i : i == 0)) {
        if (i == 0 && lightAt >= 0) {
          E.sel = lightAt;
          deleteSelected();
        } else if (i != 0) {
          E.light = i;
          const int was = E.palette;
          E.palette = PORT_MT_LIGHT;
          addChange();
          E.palette = was;
        }
        break;
      }
    }
    ImGui::EndCombo();
  }
}

// the Camera window: fly and look by buttons held (touch, the mouse)
float sHeldMove[3], sHeldTurn[2];
float sStripTop = 0.f; // (the controls strip's top this frame: the Camera window stands over it)
float sCamTop = 0.f;   // (the Camera window's top last frame: the editor's notices stand over it)
std::vector<ImVec4> sNamesWas; // (the things' names last frame, x0 y0 x1 y1: the editor's notice keeps off them)
void keepRect();

void cameraWindow() {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  // (grows up, left, from over the controls strip)
  ImGui::SetNextWindowPos(ImVec2(size.x - 16.f, std::min(size.y, sStripTop) - 8.f), ImGuiCond_Always, ImVec2(1.f, 1.f));
  sHeldMove[0] = sHeldMove[1] = sHeldMove[2] = sHeldTurn[0] = sHeldTurn[1] = 0.f;
  // the game's window; folded to its one key until opened (as the old collapsed window)
  static bool sCamOpen = false;
  if (!ImGui::Begin("Camera##mapeditor", nullptr,
                    ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoTitleBar |
                        ImGuiWindowFlags_NoBackground)) {
    ImGui::End();
    return;
  }
  keepRect();
  sCamTop = ImGui::GetWindowPos().y;
  if (sCamOpen) { // (folded: the key alone, no window round it)
    gamelook::windowFrame(portTr("Camera"));
    ImGui::Dummy(ImVec2(1.f, ImGui::GetFontSize() * 0.3f));
  }
  if (gamelook::button("##cam_fold", sCamOpen ? portTr("Close") : portTr("Camera"), ImGui::GetFontSize())) {
    sCamOpen = !sCamOpen;
  }
  if (!sCamOpen) {
    ImGui::End();
    return;
  }
  const ImVec2 b(ImGui::GetFontSize() * 4.5f, ImGui::GetFontSize() * 2.f);
  auto hold = [&](const char* label, float* to, float v) {
    ImGui::Button(portTrLabel(label), b);
    if (ImGui::IsItemActive()) {
      *to = v;
    }
  };
  hold("Fly forward##cam", &sHeldMove[2], 1.f);
  ImGui::SameLine();
  hold("Rise##cam", &sHeldMove[1], 1.f);
  ImGui::SameLine();
  hold("Look up##cam", &sHeldTurn[1], 1.f);
  hold("Fly left##cam", &sHeldMove[0], -1.f);
  ImGui::SameLine();
  hold("Fly right##cam", &sHeldMove[0], 1.f);
  ImGui::SameLine();
  hold("Look down##cam", &sHeldTurn[1], -1.f);
  hold("Fly back##cam", &sHeldMove[2], -1.f);
  ImGui::SameLine();
  hold("Sink##cam", &sHeldMove[1], -1.f);
  ImGui::SameLine();
  hold("Turn left##cam", &sHeldTurn[0], -1.f);
  ImGui::SameLine();
  hold("Turn right##cam", &sHeldTurn[0], 1.f);
  ImGui::End();
}

// a window's rect this frame (window points): a finger over it is the mouse's, not the room's
void keepRect() {
  const ImVec2 p = ImGui::GetWindowPos(), s = ImGui::GetWindowSize();
  E.rects.push_back(ImVec4(p.x, p.y, p.x + s.x, p.y + s.y));
}

// the window's more: a tab-blue arrow at its foot while more lies below, one at its top while some is scrolled
// past (the faint scrollbar alone read as text cut off: r62's help at 4:3 and 21:9, the panel's last row). Called
// inside the window, before its End
void scrollCue() {
  const float max = ImGui::GetScrollMaxY(), at = ImGui::GetScrollY();
  if (max <= 0.5f) {
    return;
  }
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const ImVec2 p0 = ImGui::GetWindowPos(), s = ImGui::GetWindowSize();
  const float u = ImGui::GetFontSize(), cx = p0.x + s.x * 0.5f, w = u * 0.55f, h = u * 0.5f;
  dl->PushClipRectFullScreen();
  if (at < max - 0.5f) {
    // the arrow hangs from the frame's bottom edge, mostly out under it, and the fade is only the edge's own band:
    // over the rows (1.6 lines of fade, the arrow on the last line) they read as covered, not as more below
    // (r62_adfix12 at 4:3: "Time limit" under the fade, the arrow over its words)
    const float edge = p0.y + s.y;
    dl->AddRectFilledMultiColor(ImVec2(p0.x + u * 0.4f, edge - u * 0.45f), ImVec2(p0.x + s.x - u * 0.4f, edge),
                                IM_COL32(255, 255, 255, 0), IM_COL32(255, 255, 255, 0), IM_COL32(255, 255, 255, 220),
                                IM_COL32(255, 255, 255, 220));
    dl->AddTriangleFilled(ImVec2(cx - w, edge - h * 0.25f), ImVec2(cx + w, edge - h * 0.25f), ImVec2(cx, edge + h * 0.75f),
                          gamelook::kTab);
  }
  if (at > 0.5f) {
    const float y = p0.y + u * 1.4f; // (under the title's tab)
    // the line scrolled half past the clip's top (game_look.cpp windowFrame: the page starts under this arrow) fades
    // out under a band of the window's paper, as the foot's does, instead of showing a cut line of letters' feet
    // (J1 g1a lab_levels_look_43/219/de_169 level_help_end_ui, level_editor_end_ui)
    dl->AddRectFilledMultiColor(ImVec2(p0.x + u * 0.4f, y), ImVec2(p0.x + s.x - u * 0.4f, y + u * 0.8f),
                                IM_COL32(255, 255, 255, 235), IM_COL32(255, 255, 255, 235), IM_COL32(255, 255, 255, 0),
                                IM_COL32(255, 255, 255, 0));
    dl->AddTriangleFilled(ImVec2(cx - w, y), ImVec2(cx + w, y), ImVec2(cx, y - h), gamelook::kTab);
  }
  dl->PopClipRect();
}

bool overWindow(float x, float y) {
  for (const ImVec4& r : E.rects) {
    if (x >= r.x && x <= r.z && y >= r.y && y <= r.w) {
      return true;
    }
  }
  return false;
}

// the picked thing to the ghost's point (the pointer's, else the picture's middle): a controller's and a finger's
// way to carry a thing across the room in one go
void moveSelHere() {
  if (E.sel < 0 || E.sel >= int(things().size()) || !portMapThingPlaced(things()[size_t(E.sel)].type)) {
    say(portTr("Pick a thing to move first"));
    return;
  }
  float at[3];
  if (E.ghostOk) {
    std::copy(E.ghost, E.ghost + 3, at);
  } else if (!hitAt(0.5f, 0.5f, at)) {
    return;
  } else {
    toFloor(at);
  }
  remember();
  PortMapThing& t = things()[size_t(E.sel)];
  t.pos[0] = at[0];
  t.pos[1] = at[1] + (portMapThingBlock(t.type) ? 60.f : 0.f);
  t.pos[2] = at[2];
  changed();
}

// a controller's face button by place as its own label says it ("A", "Cross"...)
const char* padLabel(SDL_GamepadButton b) {
  SDL_Gamepad* p = pad();
  switch (p != nullptr ? SDL_GetGamepadButtonLabel(p, b) : SDL_GAMEPAD_BUTTON_LABEL_UNKNOWN) {
  case SDL_GAMEPAD_BUTTON_LABEL_A: return "A";
  case SDL_GAMEPAD_BUTTON_LABEL_B: return "B";
  case SDL_GAMEPAD_BUTTON_LABEL_X: return "X";
  case SDL_GAMEPAD_BUTTON_LABEL_Y: return "Y";
  case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return portTr("Cross");
  case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: return portTr("Circle");
  case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: return portTr("Square");
  case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: return portTr("Triangle");
  default: break;
  }
  // (none plugged in: an Xbox layout's names by place)
  return b == SDL_GAMEPAD_BUTTON_SOUTH ? "A" : b == SDL_GAMEPAD_BUTTON_EAST ? "B" : b == SDL_GAMEPAD_BUTTON_WEST ? "X" : "Y";
}

// a controls line's {ok} {back} {third} (this controller's confirm, back and third) and {north} {east} {south} {west} (the face buttons
// by place: north, east, south, west) as the controller in hand names them
std::string padText(const char* english) {
  std::string s = portTr(english);
  const struct {
    const char* token;
    SDL_GamepadButton b;
  } kTokens[] = {
      {"{ok}", SDL_GamepadButton(portMenuRoleButton(PORT_MENU_CONFIRM, 0))},
      {"{back}", SDL_GamepadButton(portMenuRoleButton(PORT_MENU_BACK, 0))},
      {"{third}", SDL_GamepadButton(portMenuRoleButton(PORT_MENU_THIRD, 0))},
      {"{north}", SDL_GAMEPAD_BUTTON_NORTH},
      {"{east}", SDL_GAMEPAD_BUTTON_EAST},
      {"{south}", SDL_GAMEPAD_BUTTON_SOUTH},
      {"{west}", SDL_GAMEPAD_BUTTON_WEST},
  };
  for (const auto& t : kTokens) {
    for (size_t at; (at = s.find(t.token)) != std::string::npos;) {
      s.replace(at, std::strlen(t.token), padLabel(t.b));
    }
  }
  return s;
}

const char* const kKeysLine =
    "Click: place or pick. Space: place. N: next kind. [ / ]: pick. Drag: move it. M: move it here. Right-drag: "
    "look. WASD, Q / E and the wheel: fly. R: turn. F: on the floor. G: grid. Delete: take away. Ctrl+Z / Ctrl+Y: "
    "undo / redo. Tab: test play. H: the panel. F1: help. Esc: save and close.";
const char* const kPadLine =
    "{ok}: place. {north}: next kind. {LB} / {RB}: pick. D-pad: nudge. R3: turn. L3: on the floor. {LB}+{RB}: move it here. "
    "{third}: take away. {LB}+{east} / {LB}+{north}: undo / redo. {VIEW}: test play. {MENU}: the panel. {back}: save and close.";
const char* const kTouchLine =
    "Tap: place or pick. Drag a thing: move it. Drag the room: look. Two fingers: fly (pinch: forward and back). "
    "The panel's buttons do the rest.";

// the strip's: the few that start a room, and where the rest are
const char* const kKeysShort = "Click: place or pick. Drag: move it. Right-drag: look. WASD: fly. N: next kind. Tab: "
                               "test play. Esc: save and close. F1: every control.";
const char* const kPadShort = "{ok}: place. {north}: next kind. {LB} / {RB}: pick. {LB}+{RB}: move it here. {VIEW}: test play. "
                              "{MENU}: the panel. {back}: save and close.";
const char* const kTouchShort =
    "Tap: place or pick. Drag a thing: move it. Drag the room: look. Two fingers: fly. Help: every control.";

// the controls of the input in hand, short (the strip) or all (the help)
std::string controlsLine(int device) {
  return device == 1 ? padText(kPadShort) : device == 2 ? std::string(portTr(kTouchShort)) : std::string(portTr(kKeysShort));
}

// the panel's help: the level's steps (a level), then every input's controls
void helpBody() {
  if (E.level) {
    portLevelTutorialDraw();
    ImGui::Spacing();
  }
  portui::dottedHeading(portTr("Mouse and keyboard"));
  ImGui::TextWrapped("%s", portTr(kKeysLine));
  portui::dottedHeading(portTr("Controller"));
  ImGui::TextWrapped("%s", padText(kPadLine).c_str());
  portui::dottedHeading(portTr("Touch"));
  ImGui::TextWrapped("%s", portTr(kTouchLine));
}

ImVec2 sPanelPos(16.f, 16.f), sPanelSize;

void panel() {
  // sized with the picture (and again when the window's size changes), never taller than it, and never wider
  // than about a third of it (at 4:3 it covered most of the room): its buttons wrap instead
  static float sPanelScale = 0.f;
  static ImVec2 sDisplay;
  const float k = panelScale();
  const ImVec2 display = ImGui::GetIO().DisplaySize;
  const ImGuiCond sized =
      k != sPanelScale || display.x != sDisplay.x || display.y != sDisplay.y ? ImGuiCond_Always : ImGuiCond_FirstUseEver;
  sPanelScale = k;
  sDisplay = display;
  const float tab = gamelook::bodyPx() * 0.9f; // (its title tab stands half over its top edge: room for it)
  const float u = ImGui::GetFontSize();
  if (E.panelFolded) {
    // folded to its key: the room all the editor's
    ImGui::SetNextWindowPos(ImVec2(16.f, 16.f), ImGuiCond_Always);
    if (ImGui::Begin("Panel##mapeditor_fold", nullptr,
                     ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoTitleBar |
                         ImGuiWindowFlags_NoBackground)) {
      if (gamelook::button("##panel_unfold", E.level ? portTr("Level editor") : portTr("Map editor"), u)) {
        E.panelFolded = false;
      }
      keepRect();
    }
    ImGui::End();
    return;
  }
  // (at most 440 at the panel's scale, and about a third of the picture: at 4:3 its scaled 300 minimum was 44%)
  const float width = std::min(std::min(440.f * k, std::max(display.x * 0.36f, 280.f)), display.x - 32.f);
  ImGui::SetNextWindowPos(ImVec2(16.f, 16.f + tab), sized);
  // (down to the controls strip's top at most: it covered the strip's first line)
  static float sStripWas = 0.f;
  // (16 clear of it: the frame's rounded edge stands a little out of the window, and r62's 4:3 had "Play from the
  // start" half under the strip)
  const float bottom = std::min(display.y, sStripTop > 0.f ? sStripTop : display.y) - 16.f;
  const ImGuiCond heightCond = sStripWas != sStripTop ? ImGuiCond_Always : sized;
  sStripWas = sStripTop;
  ImGui::SetNextWindowSize(ImVec2(width, std::max(160.f, std::min(600.f * k, bottom - 16.f - tab))), heightCond);
  if (E.panelPad) {
    ImGui::SetNextWindowFocus();
  }
  // the game's window (port/settings/game_look.h): its frame, the name in the blue tab; dragged by its empty parts
  if (!ImGui::Begin(E.level ? "Level editor##window" : "Map editor##window", nullptr,
                    ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground)) {
    ImGui::End();
    return;
  }
  keepRect();
  gamelook::windowFrame(E.level ? portTr("Level editor") : portTr("Map editor"));
  if (E.scrollEnd != 0) {
    ImGui::SetScrollY(E.scrollEnd > 0 ? ImGui::GetScrollMaxY() : 0.f);
  }
  ImGui::Dummy(ImVec2(1.f, u * 0.3f)); // (room under the tab)
  ImGui::Text("%s: %s", portTr("Room"), E.room.c_str());
  if (E.level) {
    ImGui::SameLine();
    ImGui::TextDisabled("(%d / %d)", int(E.order.size()), PORT_LEVEL_ROOMS);
  } else {
    ImGui::SetNextItemWidth(std::min(200.f * k, ImGui::GetContentRegionAvail().x * 0.55f));
    // typed into a copy: E.mod changes only on Enter (a save meanwhile goes to the mod the edits are of)
    static char sTyped[sizeof(E.mod)];
    static bool sTyping;
    if (!sTyping) {
      std::snprintf(sTyped, sizeof(sTyped), "%s", E.mod);
    }
    if (ImGui::InputText(portTrLabel("Mod"), sTyped, sizeof(sTyped), ImGuiInputTextFlags_EnterReturnsTrue)) {
      switchMod(sTyped);
    }
    sTyping = ImGui::IsItemActive();
  }
  const float combo = std::min(220.f * k, ImGui::GetContentRegionAvail().x * 0.6f);
  ImGui::SetNextItemWidth(combo);
  if (ImGui::BeginCombo(portTrLabel("Place"), kindLabel(E.palette))) {
    for (const Kind& kd : kKinds) {
      if (kindAllowed(kd.type) && ImGui::Selectable(portTr(kd.label), kd.type == E.palette)) {
        E.palette = kd.type;
      }
    }
    ImGui::EndCombo();
  }
  if (E.palette == PORT_MT_NPC) {
    ImGui::SetNextItemWidth(combo);
    if (E.level) {
      const char* n = portMapEditsSafeModelName(E.safeModel);
      if (ImGui::BeginCombo(portTrLabel("Character##palette"), n != nullptr ? portTr(n) : "-")) {
        for (int i = 0; const char* name = portMapEditsSafeModelName(i); i++) {
          if (ImGui::Selectable(portTr(name), i == E.safeModel)) {
            E.safeModel = i;
          }
        }
        ImGui::EndCombo();
      }
    } else {
      const char* m = portMapEditsModel(E.model);
      if (ImGui::BeginCombo(portTrLabel("Model##palette"), m != nullptr ? m : "-")) {
        for (int i = 0; const char* name = portMapEditsModel(i); i++) {
          if (ImGui::Selectable(name, i == E.model)) {
            E.model = i;
          }
        }
        ImGui::EndCombo();
      }
    }
  }
  if (E.palette == PORT_MT_ENEMY) {
    char now[160];
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.75f);
    const bool have = portMapEditsFormation(E.formation, now, int(sizeof(now)));
    if (ImGui::BeginCombo(portTrLabel("Battle##palette"), have ? now : portTr("(this area has none)"))) {
      for (int i = 0; portMapEditsFormation(i, now, int(sizeof(now))); i++) {
        ImGui::PushID(i);
        if (ImGui::Selectable(now, i == E.formation)) {
          E.formation = i;
        }
        ImGui::PopID();
      }
      ImGui::EndCombo();
    }
  }
  const bool picked = E.sel >= 0 && E.sel < int(things().size());
  if (portMapThingPlaced(E.palette)) {
    if (ImGui::Button(portTrLabel("At Mario's feet"))) {
      float p[3];
      if (portMapEditsMario(p)) {
        placeAt(p);
      }
    }
    portui::sameLineOrButton(portTrLabel("At the middle##place"));
    if (ImGui::Button(portTrLabel("At the middle##place"))) {
      float at[3];
      if (hitAt(0.5f, 0.5f, at)) {
        placeAt(at);
      }
    }
  } else if (ImGui::Button(portTrLabel("Add the change"))) {
    addChange();
  }
  // every action as a button too (touch, the mouse, the controller in the panel)
  portui::sameLineOrButton(portTrLabel("Undo"));
  ImGui::BeginDisabled(E.undo.empty());
  if (ImGui::Button(portTrLabel("Undo"))) {
    undo();
  }
  ImGui::EndDisabled();
  portui::sameLineOrButton(portTrLabel("Redo"));
  ImGui::BeginDisabled(E.redo.empty());
  if (ImGui::Button(portTrLabel("Redo"))) {
    redo();
  }
  ImGui::EndDisabled();
  ImGui::BeginDisabled(!picked);
  if (ImGui::Button(portTrLabel("Move it to the middle##thing"))) {
    E.ghostOk = false; // (the pointer is on the panel: the picture's middle)
    moveSelHere();
  }
  portui::sameLineOrButton(portTrLabel("Copy##thing"));
  if (ImGui::Button(portTrLabel("Copy##thing"))) {
    copySelected();
  }
  ImGui::EndDisabled();
  portui::sameLineOrButton(portTrLabel("Paste##thing"));
  ImGui::BeginDisabled(!E.hasClip);
  if (ImGui::Button(portTrLabel("Paste##thing"))) {
    paste();
  }
  ImGui::EndDisabled();
  portui::sameLineOrButton(portTrLabel("Turn it##thing"));
  if (ImGui::Button(portTrLabel("Turn it##thing"))) {
    nudge(0, 0, 0, 45.f);
  }
  portui::sameLineOrButton(E.grid ? portTrLabel("Grid off##grid") : portTrLabel("Grid on##grid"));
  if (ImGui::Button(E.grid ? portTrLabel("Grid off##grid") : portTrLabel("Grid on##grid"))) {
    toggleGrid();
  }
  if (E.grid) {
    portui::sameLineOrButton(portTrLabel("Grid size##grid"));
    if (ImGui::Button(portTrLabel("Grid size##grid"))) {
      gridSize();
    }
  }
  if (ImGui::Button(portTrLabel("Test play##test"))) {
    toggleTest();
  }
  portui::sameLineOrButton(portTrLabel("Test from the middle##test"));
  if (ImGui::Button(portTrLabel("Test from the middle##test"))) {
    E.ghostOk = false;
    float p[3];
    if (hitAt(0.5f, 0.5f, p)) {
      toFloor(p);
      testFrom(p, E.room);
    }
  }
  if (E.testSpotSet) {
    portui::sameLineOrButton(portTrLabel("Start again##test"));
    if (ImGui::Button(portTrLabel("Start again##test"))) {
      restartTest();
    }
  }
  if (ImGui::Button(portTrLabel("Save"))) {
    save();
  }
  // (twice: a room's work isn't lost to one stray click or tap)
  const bool asking = E.discardAskAt != 0 && SDL_GetTicks() - E.discardAskAt < 4000;
  const char* discardLabel = asking ? portTrLabel("Discard: are you sure?##discard") : portTrLabel("Discard this room's changes##discard");
  portui::sameLineOrButton(discardLabel);
  if (ImGui::Button(discardLabel)) {
    if (asking) {
      E.discardAskAt = 0;
      discard();
    } else {
      E.discardAskAt = SDL_GetTicks();
    }
  }
  portui::sameLineOrButton(portTrLabel("Help##mapeditor"));
  if (ImGui::Button(portTrLabel("Help##mapeditor"))) {
    E.showHelp = !E.showHelp;
  }
  portui::sameLineOrButton(E.showKeys ? portTrLabel("Hide the controls##keys") : portTrLabel("Show the controls##keys"));
  if (ImGui::Button(E.showKeys ? portTrLabel("Hide the controls##keys") : portTrLabel("Show the controls##keys"))) {
    E.showKeys = !E.showKeys;
  }
  portui::sameLineOrButton(portTrLabel("Hide the panel##fold"));
  if (ImGui::Button(portTrLabel("Hide the panel##fold"))) {
    E.panelFolded = true;
  }
  portui::sameLineOrButton(portTrLabel("Close"));
  if (ImGui::Button(portTrLabel("Close"))) {
    stop(true);
    ImGui::End();
    return;
  }
  if (portMapEditsLastError()[0] != '\0') {
    ImGui::TextColored(ImVec4(0.82f, 0.13f, 0.13f, 1.f), "%s", portMapEditsLastError()); // (the help box's red)
  }
  if (E.level) {
    levelPanel();
  }
  roomPanel();
  portui::dottedHeading(portTr("In this room"));
  if (things().empty()) {
    // (wrapped: one line ran past the panel's edge, "...to plac", J1 r60_mapedit)
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", portTr("Nothing yet: click or tap the room to place what Place shows."));
    ImGui::PopStyleColor();
  } else if (ImGui::BeginListBox("##things", ImVec2(-1.f, u * std::min(6.5f, float(things().size()) * 1.35f + 0.6f)))) {
    for (int i = 0; i < int(things().size()); i++) {
      const PortMapThing& t = things()[i];
      char line[160];
      std::snprintf(line, sizeof(line), "%d  %s%s%s##%d", i + 1, kindLabel(t.type), t.id[0] ? "  " : "", t.id, i);
      if (ImGui::Selectable(line, i == E.sel)) {
        E.sel = i;
      }
    }
    ImGui::EndListBox();
  }
  if (E.sel >= 0 && E.sel < int(things().size())) {
    thingPanel(things()[E.sel]);
    if (ImGui::Button(portTrLabel("Take it away"))) {
      deleteSelected();
    }
  }
  ImGui::Dummy(ImVec2(1.f, u * 0.8f)); // (its last row clear of the arrow)
  scrollCue();
  sPanelPos = ImGui::GetWindowPos();
  sPanelSize = ImGui::GetWindowSize();
  ImGui::End();
}

// the help: beside the panel (never half over it), or under the picture's right edge when there's no room there
void helpWindow() {
  if (!E.showHelp) {
    return;
  }
  const float k = panelScale(), u = ImGui::GetFontSize();
  const ImVec2 display = ImGui::GetIO().DisplaySize;
  const ImVec2 panelPos = E.panelFolded ? ImVec2(16.f, 16.f) : sPanelPos;
  const ImVec2 panelSize = E.panelFolded ? ImVec2(0.f, 0.f) : sPanelSize;
  {
    // beside the panel when 360 (at the panel's scale) fit there; else across the picture over the whole panel,
    // never half over it (at 4:3 it covered the panel's right edge, and its narrow column cut its last line, r62).
    // As tall as the room down to the controls strip.
    const float y = std::max(panelPos.y, 16.f + gamelook::bodyPx() * 0.9f);
    const float foot = std::min(display.y, sStripTop > 0.f ? sStripTop : display.y) - 8.f;
    float hx = panelPos.x + panelSize.x + 12.f;
    float hw = std::min(460.f * k, display.x - 8.f - hx);
    if (hw < 360.f * k) {
      hx = 16.f;
      hw = display.x - 32.f;
    }
    const ImVec2 helpSize(hw, std::max(160.f, std::min(560.f * k, foot - 8.f - y)));
    // (fitted again when the strip under it moves: its first size, made before the strip's lines were known, ran
    // past the strip's top at 4:3 and 21:9)
    static float sFootWas = 0.f;
    const ImGuiCond fit = sFootWas != foot ? ImGuiCond_Always : ImGuiCond_Appearing;
    sFootWas = foot;
    ImGui::SetNextWindowPos(ImVec2(std::max(8.f, hx), y), fit);
    ImGui::SetNextWindowSize(helpSize, fit);
    if (ImGui::Begin("Help##mapeditor_help", &E.showHelp, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground)) {
      keepRect();
      gamelook::windowFrame(E.level ? portTr("How to make a level") : portTr("Controls"));
      if (E.scrollEnd != 0) {
        ImGui::SetScrollY(E.scrollEnd > 0 ? ImGui::GetScrollMaxY() : 0.f);
      }
      ImGui::Dummy(ImVec2(1.f, u * 0.3f));
      const char* close = portTr("Close");
      ImGui::SameLine(std::max(0.f, ImGui::GetWindowContentRegionMax().x - gamelook::measure(u, close).x - u * 1.6f));
      if (gamelook::button("##help_close", close, u)) {
        E.showHelp = false;
      }
      helpBody();
      ImGui::Dummy(ImVec2(1.f, u * 0.8f)); // (its last line clear of the arrow)
      scrollCue();
    }
    ImGui::End();
  }
}

// the controls of the input in hand along the foot of the picture (the editor's own: under its windows), and
// what Place puts down; returns the strip's top (the picture's foot when it's hidden)
float drawControls(ImDrawList* dl) {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  if (!E.showKeys) {
    return size.y;
  }
  const float px = std::max(14.f, std::min(gamelook::bodyPx(), size.y / 34.f));
  std::string line = portTrf("Place: %s", kindLabel(E.palette));
  if (E.sel >= 0 && E.sel < int(things().size())) {
    line += "   " + std::string(portTrf("Picked: %s", kindLabel(things()[size_t(E.sel)].type)));
  }
  line += "\n" + controlsLine(E.device);
  const ImVec2 box = gamelook::notice(dl, size.x * 0.5f, size.y - 8.f, px, line.c_str(), size.x - 48.f);
  return size.y - 8.f - box.y;
}

// the outline of what the palette puts down, at its size in the room (the game's units: a block 25 on a side, a
// pipe's mouth about 50 across, a character about Mario's height), standing at p (a block's bottom), turned by a:
// so where it lands, how big and how high reads before it is placed
struct GhostLook {
  int shape;    // 0 box, 1 upright cylinder, 2 flat ring on the floor, 3 a coin or an item: a standing disc
  float half;   // half its width (a cylinder's or a ring's radius)
  float height;
};

GhostLook ghostLook(int type) {
  switch (type) {
  case PORT_MT_PIPE: return {1, 25.f, 30.f};
  case PORT_MT_JUMP_STAND: return {1, 12.f, 15.f};
  case PORT_MT_SWITCH: return {1, 12.f, 8.f};
  case PORT_MT_SIGN: return {0, 15.f, 40.f};
  case PORT_MT_NPC:
  case PORT_MT_ENEMY:
  case PORT_MT_START: return {1, 12.f, 40.f};
  case PORT_MT_ZONE:
  case PORT_MT_GOAL: return {2, 40.f, 0.f};
  case PORT_MT_ITEM:
  case PORT_MT_COIN: return {3, 8.f, 16.f};
  default: break;
  }
  return {0, 12.5f, 25.f}; // (the blocks)
}

void ghostShape(ImDrawList* dl, const float p[3], float a) {
  const GhostLook g = ghostLook(E.palette);
  const ImU32 line = IM_COL32(255, 255, 255, 170), fill = IM_COL32(255, 255, 255, 40);
  const float ca = std::cos(a), sa = std::sin(a);
  // a point at (x across, y up, z forward) in the thing's own frame, on the window
  auto at = [&](float x, float y, float z, ImVec2& out) {
    const float q[3] = {p[0] + x * ca + z * sa, p[1] + y, p[2] + x * sa - z * ca};
    return toWindow(q, out);
  };
  if (g.shape == 0) {
    ImVec2 v[8];
    for (int i = 0; i < 8; i++) {
      if (!at(i & 1 ? g.half : -g.half, i & 4 ? g.height : 0.f, i & 2 ? g.half : -g.half, v[i])) {
        return;
      }
    }
    const ImVec2 top[4] = {v[4], v[5], v[7], v[6]};
    dl->AddConvexPolyFilled(top, 4, fill);
    static const int kEdges[12][2] = {{0, 1}, {1, 3}, {3, 2}, {2, 0}, {4, 5}, {5, 7}, {7, 6}, {6, 4},
                                      {0, 4}, {1, 5}, {2, 6}, {3, 7}};
    for (const auto& e : kEdges) {
      dl->AddLine(v[e[0]], v[e[1]], line, 1.5f);
    }
    return;
  }
  constexpr int kN = 20;
  ImVec2 lo[kN], hi[kN];
  for (int i = 0; i < kN; i++) {
    const float t = 2.f * kPi * float(i) / float(kN);
    bool ok;
    if (g.shape == 3) { // (upright, facing its way: a disc across)
      ok = at(std::cos(t) * g.half, g.half + std::sin(t) * g.half, 0.f, lo[i]);
      hi[i] = lo[i];
    } else {
      ok = at(std::cos(t) * g.half, 0.f, std::sin(t) * g.half, lo[i]) &&
           at(std::cos(t) * g.half, g.height, std::sin(t) * g.half, hi[i]);
    }
    if (!ok) {
      return;
    }
  }
  if (g.shape == 3 || g.shape == 2) {
    dl->AddConvexPolyFilled(lo, kN, fill);
    dl->AddPolyline(lo, kN, line, ImDrawFlags_Closed, 1.5f);
    return;
  }
  dl->AddConvexPolyFilled(hi, kN, fill);
  dl->AddPolyline(lo, kN, line, ImDrawFlags_Closed, 1.5f);
  dl->AddPolyline(hi, kN, line, ImDrawFlags_Closed, 1.5f);
  // (its sides: the outline's leftmost and rightmost on the window, then a few more for its roundness)
  int l = 0, r = 0;
  for (int i = 1; i < kN; i++) {
    l = lo[i].x < lo[l].x ? i : l;
    r = lo[i].x > lo[r].x ? i : r;
  }
  dl->AddLine(lo[l], hi[l], line, 1.5f);
  dl->AddLine(lo[r], hi[r], line, 1.5f);
}

// the ghost: where the palette's next thing goes, drawn as the outline of what goes there, facing its way
void drawGhost(ImDrawList* dl) {
  if (!E.ghostOk || !portMapThingPlaced(E.palette)) {
    return;
  }
  float p[3] = {E.ghost[0], E.ghost[1] + (portMapThingBlock(E.palette) ? 60.f : 0.f), E.ghost[2]};
  ImVec2 w, foot, nose;
  if (!toWindow(p, w) || !toWindow(E.ghost, foot)) {
    return;
  }
  const ImU32 c = IM_COL32(255, 255, 255, 150);
  const float a = E.rot * kPi / 180.f;
  ghostShape(dl, p, a);
  dl->AddCircleFilled(w, 4.f, c);
  dl->AddLine(foot, w, c, 1.f);
  const float tip[3] = {p[0] + std::sin(a) * 30.f, p[1], p[2] - std::cos(a) * 30.f};
  if (toWindow(tip, nose)) {
    dl->AddLine(w, nose, c, 2.f);
  }
  // (no name on the ghost: the panel's list says what Place puts there, and it lay over Mario at the picture's
  // middle)
  // the grid around it
  if (E.grid) {
    for (int k = -3; k <= 3; k++) {
      ImVec2 a0, a1, b0, b1;
      const float g = E.gridSize, x = E.ghost[0], y = E.ghost[1], z = E.ghost[2];
      const float pa0[3] = {x + k * g, y, z - 3 * g}, pa1[3] = {x + k * g, y, z + 3 * g};
      const float pb0[3] = {x - 3 * g, y, z + k * g}, pb1[3] = {x + 3 * g, y, z + k * g};
      if (toWindow(pa0, a0) && toWindow(pa1, a1)) {
        dl->AddLine(a0, a1, IM_COL32(255, 255, 255, 50), 1.f);
      }
      if (toWindow(pb0, b0) && toWindow(pb1, b1)) {
        dl->AddLine(b0, b1, IM_COL32(255, 255, 255, 50), 1.f);
      }
    }
  }
}

void testStep();

// the panel (and the Camera window) in the game's look (port/settings/game_look.h): its windows, its palette, its
// sounds; the pages' rounder font (the launcher's body) over Dear ImGui's square one
void windows(bool camera) {
  ImGuiIO& io = ImGui::GetIO();
  const float globalScale = io.FontGlobalScale;
  if (gLauncherFonts.body != nullptr) {
    // (at the panel's own size: its widths were laid out for a 15-pixel font; the launcher loads it larger)
    io.FontGlobalScale = gamelook::bodyPx() / gLauncherFonts.body->FontSize;
    ImGui::PushFont(gLauncherFonts.body);
  }
  gamelook::pushStyle();
  panel();
  helpWindow();
  E.scrollEnd -= E.scrollEnd > 0 ? 1 : E.scrollEnd < 0 ? -1 : 0;
  if (camera && !E.showHelp) {
    // (not under the help: its key showed half covered, "...camera" of Italian "Telecamera", read as a lowercase
    // word in r62's level_help_ui; the help's Close gives it back)
    cameraWindow();
  } else {
    sHeldMove[0] = sHeldMove[1] = sHeldMove[2] = sHeldTurn[0] = sHeldTurn[1] = 0.f;
  }
  gamelook::popStyle();
  if (gLauncherFonts.body != nullptr) {
    ImGui::PopFont();
    io.FontGlobalScale = globalScale;
  }
  gamelook::sounds();
}

// test play's box (the game's own window, port/include/port/ui_kit.h) in the top right: what it is and the way back
// to editing for the input in hand; a click or a tap on it edits again (event)
void testPlayBox() {
  const char* how = E.device == 1   ? "Back: edit again. Back held: start again."
                    : E.device == 2 ? "Tap here to edit again."
                                    : "Tab: edit again. T: start again.";
  // (a small corner box: the play is what's looked at; a phone's read size where the touch controls show)
  const float scale = portUiTouchOn() ? std::max(0.6f, portUiReadScale() * 0.8f) : 0.6f;
  const char* title = portUiGameText("Test play");
  const float tw = portUiMeasure(title, scale) + 40.f, hw = portUiMeasure(portUiGameText(how), scale);
  const float w = std::max(tw, hw) + 32.f, h = 24.f * scale + 30.f;
  const float x = portUiSafeHalfWidth() - w - 12.f, y = portUiTopClear(24.f); // (room for the title tab over it)
  portUiPostWindow("mapedit_test", x, y, w, h, PORT_UI_WHITE);
  portUiPostTitle("mapedit_test", x + w * 0.5f, y + 14.f, tw, title);
  portUiPostText("mapedit_test", x + w * 0.5f, y - 16.f, scale, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_ENGLISH, 0.f,
                 how);
  if (!portUiHitRect(x, y, w, h, E.testBox)) {
    E.testBox[0] = E.testBox[1] = E.testBox[2] = E.testBox[3] = 0.f;
  }
}

// each presented frame
void tick(int pageOpen) {
  E.pageOpen = pageOpen != 0;
  testStep();
  if (!E.on && portMapEditorTakeRequest()) { // (the Start menu's row, the menu now closed)
    start();
  }
  // a level opened for editing: its start reached
  if (!E.on && E.opening && portLevelArrived()) {
    E.opening = false;
    start();
  }
  // played from the editor: the results' Edit (the play over, the hold kept) opens it again; a Leave ends it.
  // (portLevelHoldKept, not portLevelHeld: that one stays 1 while Mario goes back after a Leave, and the editor
  // opened again over the file's own room, the level's coins with it and the controls its: r62_adfix12 looks)
  if (!E.on && E.playing && !portLevelPlaying()) {
    E.playing = false;
    if (portLevelHoldKept() && E.level) {
      start();
    } else {
      levelClose();
    }
  }
  if (!E.on) {
    return;
  }
  if (!available() || (E.level && !portLevelHeld())) {
    if (E.level && !portLevelHeld()) {
      // (the hold ended under it: a Game Over, the title)
      E.on = false;
      portViewEditorSet(0, E.eye, E.eye);
      portMapEditsHold(0);
      panelPadOff();
      levelClose();
      return;
    }
    stop();
    return;
  }
  if (E.room != portMapEditsRoomName()) { // (a pipe or door in test play: the next room's)
    E.room = portMapEditsRoomName();
    loadRoom();
  }
  const Uint64 now = SDL_GetTicksNS();
  const float dt = std::min(float(now - E.last) / 1e9f, 0.1f);
  E.last = now;
  // (under the panel and the help window, over the picture: the names lay across the windows)
  ImDrawList* dl = ImGui::GetBackgroundDrawList();
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  E.rects.clear(); // (the windows keep theirs as they are drawn)
  if (pageOpen) {
    return;
  }
  if (E.test) {
    // test play is play: no editing windows over it, only the kit's box saying the way back (a click or a tap on
    // it edits again)
    testPlayBox();
    return;
  }
  sStripTop = drawControls(dl);
  if (!E.said.empty() && SDL_GetTicks() - E.saidAt < 2500) {
    // the kit's notice (the game's window and font) over the controls at the foot of the picture
    const float px = std::max(18.f, size.y / 30.f);
    // (in the middle of the room the panel leaves, not half under the panel)
    const float left = E.panelFolded ? 0.f : sPanelPos.x + sPanelSize.x;
    const float foot = sCamTop > 0.f ? std::min(sStripTop, sCamTop) : sStripTop; // (over the Camera key, not on it)
    // over a thing's name there (the last frame's names: "The level is saved" lay on "Level start", r62_adfix12):
    // at the top of the room instead, under the panel's title row
    const float wrap = (size.x - left) * 0.9f, cx = (left + size.x) * 0.5f;
    const float tw = gamelook::measure(px, E.said.c_str()).x;
    const float lines = std::max(1.f, std::ceil(tw / std::max(1.f, wrap - px)));
    const float th = lines * px * 1.3f + px, half = std::min(tw, wrap) * 0.5f + px;
    float bottom = foot - 8.f;
    for (const ImVec4& r : sNamesWas) {
      if (r.x < cx + half && r.z > cx - half && r.y < bottom && r.w > bottom - th) {
        bottom = 16.f + gamelook::bodyPx() * 0.9f + th;
        break;
      }
    }
    gamelook::notice(dl, cx, bottom, px, E.said.c_str(), wrap);
  }
  if (E.panelPad) {
    // the controller is the panel's: its navigation and each controller's own confirm and back
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    portMenuUiFrame();
  }
  ImGuiIO& io = ImGui::GetIO();
  // flying: the keys (unless a text field has them), the sticks, the Camera window's buttons
  SDL_Gamepad* p = E.panelPad ? nullptr : pad();
  float mx = stick(p, SDL_GAMEPAD_AXIS_LEFTX) + sHeldMove[0], mz = -stick(p, SDL_GAMEPAD_AXIS_LEFTY) + sHeldMove[2];
  float my = p == nullptr ? 0.f
                          : (float(SDL_GetGamepadAxis(p, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)) -
                             float(SDL_GetGamepadAxis(p, SDL_GAMEPAD_AXIS_LEFT_TRIGGER))) /
                                32767.f;
  my += sHeldMove[1];
  float fast = 1.f;
  if (!io.WantCaptureKeyboard) {
    const bool* k = SDL_GetKeyboardState(nullptr);
    mx += float(k[SDL_SCANCODE_D]) - float(k[SDL_SCANCODE_A]);
    mz += float(k[SDL_SCANCODE_W]) - float(k[SDL_SCANCODE_S]);
    my += float(k[SDL_SCANCODE_E]) - float(k[SDL_SCANCODE_Q]);
    fast = k[SDL_SCANCODE_LSHIFT] || k[SDL_SCANCODE_RSHIFT] ? 3.f : 1.f;
  }
  // the mouse wheel over the room: forward and back (the mouse alone flies: wheel, right-drag looks)
  if (!io.WantCaptureMouse && io.MouseWheel != 0.f) {
    float f[3];
    forward(f);
    for (int i = 0; i < 3; i++) {
      E.eye[i] += f[i] * io.MouseWheel * 60.f * fast;
    }
  }
  E.yaw += (stick(p, SDL_GAMEPAD_AXIS_RIGHTX) + sHeldTurn[0]) * 1.8f * dt;
  E.pitch = std::clamp(E.pitch + (-stick(p, SDL_GAMEPAD_AXIS_RIGHTY) + sHeldTurn[1]) * 1.2f * dt, -1.5f, 1.5f);
  {
    const float speed = 350.f * fast * dt;
    float f[3];
    forward(f);
    const float rx = std::cos(E.yaw), rz = std::sin(E.yaw);
    E.eye[0] += (f[0] * mz + rx * mx) * speed;
    E.eye[1] += (f[1] * mz + my) * speed;
    E.eye[2] += (f[2] * mz + rz * mx) * speed;
  }
  // the ghost: under the pointer when it is over the room, else at the picture's middle (a controller's A)
  {
    float sx = 0.5f, sy = 0.5f, at[3];
    // (a finger lifted leaves no pointer: the middle then, as a controller's)
    const bool pointer = E.device == 0 && !io.WantCaptureMouse && toPicture(io.MousePos, sx, sy) && !portMenuPadInUse();
    if (!pointer) {
      sx = sy = 0.5f;
    }
    E.ghostOk = hitAt(sx, sy, at);
    if (E.ghostOk) {
      toFloor(at);
      std::copy(at, at + 3, E.ghost);
    }
  }
  // the mouse (and a finger) over the room (not over the panel)
  if (!io.WantCaptureMouse) {
    const ImVec2 m = io.MousePos;
    float sx, sy;
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && toPicture(m, sx, sy)) {
      const int hit = markerAt(m);
      float at[3];
      if (E.pickPart && E.sel >= 0 && E.sel < int(things().size())) {
        float o[3], d[3];
        char name[32];
        E.pickPart = false;
        if (portViewEditorRay(sx, sy, o, d) && portMapEditsCastName(o, d, 5000.f, name, int(sizeof(name)))) {
          remember();
          std::snprintf(things()[size_t(E.sel)].target, sizeof(things()[0].target), "%s", name);
          changed();
          say(name);
        }
      } else if (hit >= 0) {
        // picked: no change yet (picking marked the room changed and took an undo step of nothing); the first
        // move of the drag is the undo step
        E.sel = hit;
        E.dragging = true;
        E.movedSel = false;
      } else if (portMapThingPlaced(E.palette) && hitAt(sx, sy, at)) {
        placeAt(at);
      } else if (!portMapThingPlaced(E.palette)) {
        say(portTr("That kind changes the room's own: Add the change in the panel"));
      }
    }
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right)) {
      E.looking = true;
    }
  }
  if (E.dragging) {
    float sx, sy, at[3];
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
      E.dragging = false;
    } else if (E.sel >= 0 && E.sel < int(things().size()) && toPicture(io.MousePos, sx, sy) &&
               (io.MouseDelta.x != 0.f || io.MouseDelta.y != 0.f)) {
      const bool block = portMapThingBlock(things()[size_t(E.sel)].type);
      const float foot = things()[size_t(E.sel)].pos[1] - (block ? 60.f : 0.f);
      float o[3], d[3];
      bool ok = hitAt(sx, sy, at);
      // the ray on the thing itself (its own collision: a block's face, a pipe's rim) lifted it a block's height
      // a frame, so it climbed toward the camera: there the point on its own floor's level under the pointer
      const PortMapThing& now = things()[size_t(E.sel)];
      if (ok && at[1] > foot + 8.f && std::hypot(at[0] - now.pos[0], at[2] - now.pos[2]) < 70.f &&
          portViewEditorRay(sx, sy, o, d) && std::fabs(d[1]) > 1e-3f) {
        const float t = (foot - o[1]) / d[1];
        ok = t > 0.f;
        at[0] = o[0] + d[0] * t;
        at[1] = foot;
        at[2] = o[2] + d[2] * t;
      }
      if (ok) {
        if (!E.movedSel) {
          remember(); // (the drag's one undo step)
          E.movedSel = true;
        }
        PortMapThing& t = things()[size_t(E.sel)];
        toFloor(at); // (on the grid, on the floor under the point: a wall's point no longer hung it on the wall)
        t.pos[0] = at[0];
        t.pos[1] = at[1] + (block ? 60.f : 0.f);
        t.pos[2] = at[2];
        changed();
      }
    }
  }
  if (E.looking) {
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
      E.looking = false;
    } else {
      E.yaw += io.MouseDelta.x * 0.005f;
      E.pitch = std::clamp(E.pitch - io.MouseDelta.y * 0.005f, -1.5f, 1.5f);
    }
  }
  applyCamera();
  // the things' markers
  std::vector<ImVec4> names; // (the names drawn: x0, y0, x1, y1)
  for (int i = 0; i < int(things().size()); i++) {
    const PortMapThing& t = things()[i];
    ImVec2 w;
    if (!portMapThingHasPos(t.type) || !toWindow(t.pos, w)) {
      continue;
    }
    const ImU32 c = i == E.sel                  ? IM_COL32(255, 210, 60, 255)
                    : t.type == PORT_MT_START   ? IM_COL32(120, 255, 140, 230)
                    : t.type == PORT_MT_GOAL    ? IM_COL32(255, 120, 200, 230)
                    : t.type == PORT_MT_ENEMY   ? IM_COL32(255, 110, 90, 230)
                                                : IM_COL32(120, 200, 255, 220);
    dl->AddCircle(w, 9.f, c, 0, 2.5f);
    if (t.type == PORT_MT_ZONE || t.type == PORT_MT_GOAL) {
      float edge[3] = {t.pos[0] + (t.radius > 0.f ? t.radius : 40.f), t.pos[1], t.pos[2]};
      ImVec2 e;
      if (toWindow(edge, e)) {
        dl->AddCircle(w, std::hypot(e.x - w.x, e.y - w.y), IM_COL32(120, 255, 160, 160), 0, 1.5f);
      }
    }
    // its name under it, centred (beside it, it lay over Mario standing on the level's start); names that would
    // overlap (things on the same spot) stacked one under another
    const char* name = kindLabel(t.type);
    const float kMarkPx = markPx();
    const float nw = gamelook::measure(kMarkPx, name).x;
    ImVec2 at(w.x - nw * 0.5f, w.y + 12.f);
    for (bool moved = true; moved;) {
      moved = false;
      for (const ImVec4& r : names) {
        if (at.x < r.z && at.x + nw > r.x && at.y < r.w && at.y + kMarkPx > r.y) {
          at.y = r.w + 2.f;
          moved = true;
        }
      }
    }
    names.push_back(ImVec4(at.x, at.y, at.x + nw, at.y + kMarkPx));
    gamelook::text(dl, at, kMarkPx, c, name, true);
  }
  sNamesWas = names; // (the next frame's notice keeps off them)
  drawGhost(dl);
  // the picture's middle: where the controller's A places (a cross a controller can aim with; a dot otherwise)
  {
    const ImVec2 c(size.x * 0.5f, size.y * 0.5f);
    if (E.device == 1) {
      const float r = std::max(8.f, markPx() * 0.7f);
      dl->AddLine(ImVec2(c.x - r, c.y), ImVec2(c.x + r, c.y), IM_COL32(0, 0, 0, 160), 4.f);
      dl->AddLine(ImVec2(c.x, c.y - r), ImVec2(c.x, c.y + r), IM_COL32(0, 0, 0, 160), 4.f);
      dl->AddLine(ImVec2(c.x - r, c.y), ImVec2(c.x + r, c.y), IM_COL32(255, 255, 255, 230), 2.f);
      dl->AddLine(ImVec2(c.x, c.y - r), ImVec2(c.x, c.y + r), IM_COL32(255, 255, 255, 230), 2.f);
    } else {
      dl->AddCircle(c, 4.f, IM_COL32(255, 255, 255, 160));
    }
  }
  windows(true);
}

// a finger while the editor edits (the page's own conversion is off with the page closed), taken from the touch
// controls. Over a window, or put down on a thing's marker, it is the mouse: a tap presses the window's key, a drag
// moves the thing. On the room a tap places or picks (on its release, so a look or a flight never places), one
// finger dragged looks around (as the mouse's right drag), and two fly: pinched apart forward, together back, moved
// together sideways and up or down.
void touchMouse(float x, float y, int button) {
  ImGuiIO& io = ImGui::GetIO();
  io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
  io.AddMousePosEvent(x, y);
  if (button >= 0) {
    io.AddMouseButtonEvent(0, button != 0);
  }
}

// the two fingers' move from (a0, b0) to (a1, b1): the flight it makes
void touchFly(const float a0[2], const float b0[2], const float a1[2], const float b1[2]) {
  const float d0 = std::hypot(b0[0] - a0[0], b0[1] - a0[1]), d1 = std::hypot(b1[0] - a1[0], b1[1] - a1[1]);
  const float mx = ((a1[0] + b1[0]) - (a0[0] + b0[0])) * 0.5f, my = ((a1[1] + b1[1]) - (a0[1] + b0[1])) * 0.5f;
  const float unit = 900.f / std::max(1.f, ImGui::GetIO().DisplaySize.y); // (the same flight on any screen's size)
  float f[3];
  forward(f);
  const float rx = std::cos(E.yaw), rz = std::sin(E.yaw);
  for (int i = 0; i < 3; i++) {
    E.eye[i] += f[i] * (d1 - d0) * unit * 0.4f;
  }
  E.eye[0] -= rx * mx * unit;
  E.eye[2] -= rz * mx * unit;
  E.eye[1] += my * unit;
}

bool touchEvent(const SDL_Event* e) {
  if (ImGui::GetCurrentContext() == nullptr) {
    return false;
  }
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  const float p[2] = {e->tfinger.x * size.x, e->tfinger.y * size.y};
  const bool up = e->type == SDL_EVENT_FINGER_UP || e->type == SDL_EVENT_FINGER_CANCELED;
  if (e->type == SDL_EVENT_FINGER_DOWN) {
    if (!E.fingerDown) {
      E.fingerDown = true;
      E.finger = e->tfinger.fingerID;
      E.fingerMoved = false;
      E.fingerAt[0] = E.fingerLast[0] = p[0];
      E.fingerAt[1] = E.fingerLast[1] = p[1];
      E.fingerMouse = overWindow(p[0], p[1]) || markerAt(ImVec2(p[0], p[1])) >= 0;
      if (E.fingerMouse) {
        touchMouse(p[0], p[1], 1);
      }
    } else if (!E.finger2Down && !E.fingerMouse) {
      E.finger2Down = true;
      E.finger2 = e->tfinger.fingerID;
      E.finger2Last[0] = p[0];
      E.finger2Last[1] = p[1];
      E.fingerMoved = true; // (two fingers: never a tap)
    }
    return true;
  }
  if (E.fingerDown && e->tfinger.fingerID == E.finger) {
    if (E.fingerMouse) {
      touchMouse(p[0], p[1], up ? 0 : -1);
    } else if (E.finger2Down) {
      touchFly(E.fingerLast, E.finger2Last, p, E.finger2Last);
    } else if (!up) {
      const float slop = std::max(10.f, size.y * 0.015f);
      E.fingerMoved = E.fingerMoved || std::hypot(p[0] - E.fingerAt[0], p[1] - E.fingerAt[1]) > slop;
      if (E.fingerMoved) {
        E.yaw += (p[0] - E.fingerLast[0]) * 0.005f;
        E.pitch = std::clamp(E.pitch - (p[1] - E.fingerLast[1]) * 0.005f, -1.5f, 1.5f);
      }
    }
    E.fingerLast[0] = p[0];
    E.fingerLast[1] = p[1];
    if (up) {
      if (!E.fingerMouse && !E.fingerMoved) {
        // a tap on the room: the mouse's click there (down, then up a frame on: ImGui trickles the two)
        touchMouse(p[0], p[1], 1);
        touchMouse(p[0], p[1], 0);
      }
      E.fingerDown = E.fingerMouse = E.finger2Down = false;
    }
    return true;
  }
  if (E.finger2Down && e->tfinger.fingerID == E.finger2) {
    if (up) {
      E.finger2Down = false; // (the first finger looks on; its release is no tap)
    } else {
      touchFly(E.fingerLast, E.finger2Last, E.fingerLast, p);
      E.finger2Last[0] = p[0];
      E.finger2Last[1] = p[1];
    }
    return true;
  }
  return true; // (a third finger: nothing of the game's either)
}

// a controller button while LB is held: the second layer
bool layerButton(int b) {
  E.layerUsed = true;
  // (the face buttons by place, as Y's next kind is: the bottom pastes, the left copies)
  if (b == SDL_GAMEPAD_BUTTON_SOUTH) {
    paste();
  } else if (b == SDL_GAMEPAD_BUTTON_WEST) {
    copySelected();
  } else if (b == SDL_GAMEPAD_BUTTON_EAST) {
    undo();
  } else if (b == SDL_GAMEPAD_BUTTON_NORTH) {
    redo();
  } else if (b == SDL_GAMEPAD_BUTTON_START) {
    save();
  } else if (b == SDL_GAMEPAD_BUTTON_DPAD_UP) {
    toggleGrid();
  } else if (b == SDL_GAMEPAD_BUTTON_DPAD_DOWN) {
    gridSize();
  } else if (b == SDL_GAMEPAD_BUTTON_DPAD_LEFT || b == SDL_GAMEPAD_BUTTON_DPAD_RIGHT) {
    nudge(0, 0, 0, b == SDL_GAMEPAD_BUTTON_DPAD_LEFT ? -15.f : 15.f);
  } else if (b == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) {
    moveSelHere(); // (the picked thing to the cross at the picture's middle)
  } else {
    return false;
  }
  return true;
}

constexpr Uint64 kHoldMs = 450; // (Back held this long: test from here, or start again)

// (asked before Paper Cut's own keys and buttons, portSettingsAddEventFirst: Tab,
// Backspace and a controller's Back are the editor's while it is open, not
// fast-forward, rewind and the settings page)
int event(const void* ev) {
  const SDL_Event* e = static_cast<const SDL_Event*>(ev);
  if (!E.on || E.pageOpen) {
    return 0;
  }
  // the input in hand: the controls the strip and test play's box show
  switch (e->type) {
  case SDL_EVENT_KEY_DOWN: E.device = 0; break;
  case SDL_EVENT_MOUSE_BUTTON_DOWN:
  case SDL_EVENT_MOUSE_WHEEL:
    // (with the touch controls showing, a phone's or tablet's taps that also come as the mouse's keep the touch
    // line: J1 r60_mapedit mapedit_build_touch showed WASD and Tab after a reopen)
    E.device = e->button.which == SDL_TOUCH_MOUSEID || (E.device == 2 && portUiTouchOn()) ? E.device : 0;
    break;
  case SDL_EVENT_MOUSE_MOTION:
    if (e->motion.which != SDL_TOUCH_MOUSEID && !(E.device == 2 && portUiTouchOn()) &&
        (std::fabs(e->motion.xrel) + std::fabs(e->motion.yrel)) > 2.f) {
      E.device = 0;
    }
    break;
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN: E.device = 1; break;
  case SDL_EVENT_GAMEPAD_AXIS_MOTION: E.device = std::abs(int(e->gaxis.value)) > 16000 ? 1 : E.device; break;
  case SDL_EVENT_FINGER_DOWN: E.device = 2; break;
  default: break;
  }
  // test play's box: a click or a tap on it edits again
  if (E.test && (e->type == SDL_EVENT_FINGER_DOWN ||
                 (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN && e->button.button == SDL_BUTTON_LEFT &&
                  e->button.which != SDL_TOUCH_MOUSEID))) {
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    const float x = e->type == SDL_EVENT_FINGER_DOWN ? e->tfinger.x * size.x : e->button.x;
    const float y = e->type == SDL_EVENT_FINGER_DOWN ? e->tfinger.y * size.y : e->button.y;
    if (E.testBox[2] > E.testBox[0] && x >= E.testBox[0] && x <= E.testBox[2] && y >= E.testBox[1] &&
        y <= E.testBox[3]) {
      toggleTest();
      return 1;
    }
  }
  if ((e->type == SDL_EVENT_FINGER_DOWN || e->type == SDL_EVENT_FINGER_MOTION || e->type == SDL_EVENT_FINGER_UP ||
       e->type == SDL_EVENT_FINGER_CANCELED) &&
      !E.test) {
    return touchEvent(e) ? 1 : 0;
  }
  if (e->type == SDL_EVENT_KEY_DOWN) {
    const SDL_Scancode k = e->key.scancode;
    const bool ctrl = (e->key.mod & SDL_KMOD_CTRL) != 0;
    const bool shift = (e->key.mod & SDL_KMOD_SHIFT) != 0;
    if (k == SDL_SCANCODE_TAB && !e->key.repeat && !ImGui::GetIO().WantTextInput) { // (not while typing a name)
      toggleTest();
      return 1;
    }
    if (k == SDL_SCANCODE_T && !e->key.repeat && !ImGui::GetIO().WantTextInput) {
      E.test ? restartTest() : testFromGhost();
      return 1;
    }
    if (E.test || ImGui::GetIO().WantCaptureKeyboard) {
      return 0;
    }
    if (k == SDL_SCANCODE_ESCAPE) {
      stop(true);
    } else if (k == SDL_SCANCODE_H) {
      E.panelFolded = !E.panelFolded;
    } else if (k == SDL_SCANCODE_F1) {
      E.showHelp = !E.showHelp;
    } else if (k == SDL_SCANCODE_SPACE) {
      // (the keyboard alone: at the ghost, the pointer's point on the room or the picture's middle)
      if (!portMapThingPlaced(E.palette)) {
        addChange();
      } else if (E.ghostOk) {
        placeAt(E.ghost);
      }
    } else if (k == SDL_SCANCODE_N) {
      E.palette = nextKind(E.palette, shift ? -1 : 1);
      say(kindLabel(E.palette));
    } else if (k == SDL_SCANCODE_LEFTBRACKET || k == SDL_SCANCODE_RIGHTBRACKET) {
      const int n = int(things().size());
      if (n > 0) {
        E.sel = ((E.sel < 0 ? 0 : E.sel) + (k == SDL_SCANCODE_LEFTBRACKET ? n - 1 : 1)) % n;
      }
    } else if (k == SDL_SCANCODE_M) {
      moveSelHere();
    } else if (k == SDL_SCANCODE_DELETE || k == SDL_SCANCODE_BACKSPACE) {
      deleteSelected();
    } else if (ctrl && (k == SDL_SCANCODE_Y || (k == SDL_SCANCODE_Z && shift))) {
      redo();
    } else if (ctrl && k == SDL_SCANCODE_Z) {
      undo();
    } else if (ctrl && k == SDL_SCANCODE_C) {
      copySelected();
    } else if (ctrl && k == SDL_SCANCODE_V) {
      paste();
    } else if (ctrl && k == SDL_SCANCODE_S) {
      save();
    } else if (k == SDL_SCANCODE_G) {
      shift ? gridSize() : toggleGrid();
    } else if (k == SDL_SCANCODE_F) {
      snapSelected();
    } else if (k == SDL_SCANCODE_R) {
      nudge(0, 0, 0, shift ? -45.f : 45.f);
    } else if (k == SDL_SCANCODE_LEFT || k == SDL_SCANCODE_RIGHT || k == SDL_SCANCODE_UP || k == SDL_SCANCODE_DOWN) {
      const float step = shift ? 1.f : 5.f;
      nudge(k == SDL_SCANCODE_LEFT ? -step : k == SDL_SCANCODE_RIGHT ? step : 0.f, 0.f,
            k == SDL_SCANCODE_UP ? -step : k == SDL_SCANCODE_DOWN ? step : 0.f, 0.f);
    } else if (k == SDL_SCANCODE_PAGEUP || k == SDL_SCANCODE_PAGEDOWN) {
      nudge(0.f, k == SDL_SCANCODE_PAGEUP ? 5.f : -5.f, 0.f, 0.f);
    } else {
      return 0;
    }
    return 1;
  }
  if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || e->type == SDL_EVENT_GAMEPAD_BUTTON_UP) {
    const int b = e->gbutton.button;
    const bool down = e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
    // Back: a press toggles test play; held, it tests from the middle (in test play: from there again)
    if (b == SDL_GAMEPAD_BUTTON_BACK) {
      if (down) {
        E.backDownAt = SDL_GetTicks();
      } else if (E.backDownAt != 0) {
        const bool held = SDL_GetTicks() - E.backDownAt >= kHoldMs;
        E.backDownAt = 0;
        if (held) {
          E.test ? restartTest() : testFromGhost();
        } else {
          toggleTest();
        }
      }
      return 1;
    }
    if (E.test) {
      return 0;
    }
    // Start: the panel by the controller, and back
    if (b == SDL_GAMEPAD_BUTTON_START && !E.layer) {
      if (down) {
        E.panelFolded = false; // (a folded panel opens for it)
        E.panelPad = !E.panelPad;
        if (!E.panelPad) {
          portUiReleaseInput();
        }
        say(E.panelPad ? portTr("The panel: Start to go back to the room") : portTr("Editing"));
      }
      return 1;
    }
    if (E.panelPad) {
      return 0; // (the panel's navigation has it)
    }
    if (b == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) {
      if (down) {
        E.layer = true;
        E.layerUsed = false;
      } else {
        E.layer = false;
        if (!E.layerUsed) { // (tapped alone: the previous thing)
          const int n = int(things().size());
          if (n > 0) {
            E.sel = ((E.sel < 0 ? 0 : E.sel) + n - 1) % n;
          }
        }
      }
      return 1;
    }
    if (!down) {
      return 1;
    }
    if (E.layer && layerButton(b)) {
      return 1;
    }
    const int role = portMenuEventRole(e); // the controller's own back and confirm (menu_buttons.h)
    if (role == PORT_MENU_BACK) {
      stop(true);
    } else if (role == PORT_MENU_CONFIRM) {
      float at[3];
      if (portMapThingPlaced(E.palette) && hitAt(0.5f, 0.5f, at)) {
        placeAt(at);
      } else if (!portMapThingPlaced(E.palette)) {
        addChange();
      }
    } else if (role == PORT_MENU_THIRD) { // X, wherever this controller has it (a GameCube pad's is EAST)
      deleteSelected();
    } else if (b == SDL_GAMEPAD_BUTTON_NORTH) {
      E.palette = nextKind(E.palette, 1);
      say(kindLabel(E.palette));
    } else if (b == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) {
      const int n = int(things().size());
      if (n > 0) {
        E.sel = ((E.sel < 0 ? 0 : E.sel) + 1) % n;
      }
    } else if (b >= SDL_GAMEPAD_BUTTON_DPAD_UP && b <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT) {
      nudge(b == SDL_GAMEPAD_BUTTON_DPAD_LEFT ? -5.f : b == SDL_GAMEPAD_BUTTON_DPAD_RIGHT ? 5.f : 0.f, 0.f,
            b == SDL_GAMEPAD_BUTTON_DPAD_UP ? -5.f : b == SDL_GAMEPAD_BUTTON_DPAD_DOWN ? 5.f : 0.f, 0.f);
    } else if (b == SDL_GAMEPAD_BUTTON_LEFT_STICK) { // (F's: the keyboard's only, before)
      snapSelected();
    } else if (b == SDL_GAMEPAD_BUTTON_RIGHT_STICK) { // (R's)
      nudge(0, 0, 0, 45.f);
    } else {
      return 0;
    }
    return 1;
  }
  return 0;
}

void section(int inGame) {
  const bool can = inGame && available() && portLabOn("map_editor");
  ImGui::BeginDisabled(!can || E.level);
  if (ImGui::Button(portTrLabel(E.on && !E.level ? "Close the map editor" : "Open the map editor"))) {
    E.on ? stop(true) : start();
  }
  ImGui::EndDisabled();
  if (!can) {
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled)); // (wrapped)
    ImGui::TextWrapped("%s", portTr("(in the field, not online or in a replay)"));
    ImGui::PopStyleColor();
  }
  // (the editor's own panel changes it while the editor is open; here it takes effect on Enter,
  // after the edits so far are saved to the mod they were made for)
  static char sTyped[sizeof(E.mod)];
  static bool sTyping;
  if (!sTyping) {
    std::snprintf(sTyped, sizeof(sTyped), "%s", E.mod);
  }
  ImGui::BeginDisabled(E.on);
  ImGui::SetNextItemWidth(std::min(200.f * panelScale(), ImGui::GetContentRegionAvail().x * 0.6f));
  if (ImGui::InputText(portTrLabel("Mod to save to"), sTyped, sizeof(sTyped), ImGuiInputTextFlags_EnterReturnsTrue)) {
    switchMod(sTyped);
  }
  sTyping = ImGui::IsItemActive();
  ImGui::EndDisabled();
  if (!E.said.empty() && !E.on && SDL_GetTicks() - E.saidAt < 6000) {
    ImGui::TextDisabled("%s", E.said.c_str());
  }
}

const bool sAdded = [] {
  portSettingsAddSection("Modes", "Map editor",
                         "Place pipes, blocks, switches, signs, items, NPCs and loading zones in the room Mario is in, "
                         "from the game's own models; move them, test them, and save them as a mod in your mods "
                         "folder (maps/<room>.json), which the mod manager then lists. Mouse: click to place or pick, "
                         "drag to move, right-drag to look; WASD and Q / E fly; Tab test play; Esc closes and saves. "
                         "Controller: the sticks fly and look, {PADA} places, {VIEW} tests, {PADB} closes. Touch: tap "
                         "to place or pick, drag to move.",
                         0, section, "map editor level maker room place pipe block npc door mod create build");
  portSettingsAddOverlay(tick, nullptr);
  portSettingsAddEventFirst(event);
  return true;
}();

// $TTYD_MAPEDIT_TEST (tests/port/testpass/modes_mapedit_editor.json): once the field is up,
// the editor opened as the Start menu's row opens it and driven by SDL events pushed
// as a player's would come (a click on the room, a controller's buttons, keys), each
// step's result logged as "[mapedit test] ..."; the input script presses Start meanwhile
int sTestFrame = -1;

void testLog(const char* what) {
  const auto& t = things();
  const PortMapThing* s = E.sel >= 0 && E.sel < int(t.size()) ? &t[size_t(E.sel)] : nullptr;
  std::printf("[mapedit test] %s: on %d, test %d, room %s, things %d, palette %s", what, E.on ? 1 : 0, E.test ? 1 : 0,
              E.room.c_str(), int(t.size()), portMapThingTypeName(E.palette));
  if (s != nullptr) {
    std::printf(", picked %s at %.0f %.0f %.0f turned %.0f", portMapThingTypeName(s->type), s->pos[0], s->pos[1],
                s->pos[2], s->ry);
  }
  std::printf("\n");
  std::fflush(stdout);
}

SDL_WindowID testWindow() {
  int n = 0;
  SDL_Window** list = SDL_GetWindows(&n);
  const SDL_WindowID id = list != nullptr && n > 0 ? SDL_GetWindowID(list[0]) : 0;
  SDL_free(list);
  return id;
}

void testKey(SDL_Scancode k, SDL_Keymod mod = SDL_KMOD_NONE) {
  for (const Uint32 type : {Uint32(SDL_EVENT_KEY_DOWN), Uint32(SDL_EVENT_KEY_UP)}) {
    SDL_Event e{};
    e.type = type;
    e.key.windowID = testWindow();
    e.key.scancode = k;
    e.key.key = SDL_GetKeyFromScancode(k, mod, false);
    e.key.mod = mod;
    e.key.down = type == SDL_EVENT_KEY_DOWN;
    SDL_PushEvent(&e);
  }
}

void testButton(SDL_GamepadButton b) {
  for (const Uint32 type : {Uint32(SDL_EVENT_GAMEPAD_BUTTON_DOWN), Uint32(SDL_EVENT_GAMEPAD_BUTTON_UP)}) {
    SDL_Event e{};
    e.type = type;
    e.gbutton.button = Uint8(b);
    e.gbutton.down = type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
    SDL_PushEvent(&e);
  }
}

void testButtonEdge(SDL_GamepadButton b, bool down) {
  SDL_Event e{};
  e.type = down ? SDL_EVENT_GAMEPAD_BUTTON_DOWN : SDL_EVENT_GAMEPAD_BUTTON_UP;
  e.gbutton.button = Uint8(b);
  e.gbutton.down = down;
  SDL_PushEvent(&e);
}

// a left click at the window's point (x, y as parts of its size)
void testClick(float fx, float fy, Uint32 type) {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  SDL_Event e{};
  e.type = type;
  if (type == SDL_EVENT_MOUSE_MOTION) {
    e.motion.windowID = testWindow();
    e.motion.x = size.x * fx;
    e.motion.y = size.y * fy;
  } else {
    e.button.windowID = testWindow();
    e.button.button = SDL_BUTTON_LEFT;
    e.button.down = type == SDL_EVENT_MOUSE_BUTTON_DOWN;
    e.button.clicks = 1;
    e.button.x = size.x * fx;
    e.button.y = size.y * fy;
  }
  SDL_PushEvent(&e);
}

// a finger at the window's point
void testFinger(float fx, float fy, Uint32 type) {
  SDL_Event e{};
  e.type = type;
  e.tfinger.fingerID = 7;
  e.tfinger.x = fx;
  e.tfinger.y = fy;
  SDL_PushEvent(&e);
}

// --- $TTYD_MAPEDIT_TEST=keys|pad|touch|mouse (tests/port/testpass/mapedit_build_*.json): a small room built by that
// input alone, as a player would: things placed, picked, moved, turned, taken away, undone and redone, test play
// and back, saved, the editor closed and opened again (the room's things loaded back from the mod's file). The
// panel's own buttons, where a step is one, are called as their press calls them (named so in the log).

void testMouseButton(float x, float y, Uint8 button, bool down) {
  SDL_Event e{};
  e.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
  e.button.windowID = testWindow();
  e.button.button = button;
  e.button.down = down;
  e.button.clicks = 1;
  e.button.x = x;
  e.button.y = y;
  SDL_PushEvent(&e);
}

void testMouseMove(float x, float y, float dx, float dy) {
  SDL_Event e{};
  e.type = SDL_EVENT_MOUSE_MOTION;
  e.motion.windowID = testWindow();
  e.motion.x = x;
  e.motion.y = y;
  e.motion.xrel = dx;
  e.motion.yrel = dy;
  SDL_PushEvent(&e);
}

void testWheel(float y) {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  SDL_Event e{};
  e.type = SDL_EVENT_MOUSE_WHEEL;
  e.wheel.windowID = testWindow();
  e.wheel.y = y;
  e.wheel.mouse_x = size.x * 0.7f;
  e.wheel.mouse_y = size.y * 0.5f;
  SDL_PushEvent(&e);
}

void testFingerId(SDL_FingerID id, float fx, float fy, Uint32 type) {
  SDL_Event e{};
  e.type = type;
  e.tfinger.fingerID = id;
  e.tfinger.x = fx;
  e.tfinger.y = fy;
  SDL_PushEvent(&e);
}

// a thing's marker on the window (points), and as parts of the window's size
bool testMarker(int i, ImVec2& at) {
  return i >= 0 && i < int(things().size()) && toWindow(things()[size_t(i)].pos, at);
}

void testDeviceLog(const char* what) {
  testLog(what);
  std::printf("[mapedit test]   device %d, eye %.0f %.0f %.0f, yaw %.2f, undo %d, dirty %d, folded %d, help %d\n",
              E.device, E.eye[0], E.eye[1], E.eye[2], E.yaw, int(E.undo.size()), anyDirty() ? 1 : 0,
              E.panelFolded ? 1 : 0, E.showHelp ? 1 : 0);
  std::fflush(stdout);
}

void testShot(const char* mode, const char* name) {
  portShotRequest((std::string(mode) + "_" + name).c_str());
}

// the parts every device's run shares: saved, closed, opened again, its things read back
void testSaveReopen(const char* mode, int f, int at) {
  if (f == at) {
    const std::string path = std::string(portModsDir()) + "/" + E.mod + "/maps/" + E.room + ".json";
    const std::string text = portfile::readFile(path);
    std::printf("[mapedit test] %s saved: %d bytes, the store has %d of its things\n", mode, int(text.size()),
                portMapEditsCount(modId().c_str(), E.room.c_str()));
    std::fflush(stdout);
  } else if (f == at + 40) {
    portMapEditorRequest(); // (the Start menu's row again)
  } else if (f == at + 80) {
    testDeviceLog("opened again (its things loaded back)");
    testShot(mode, "06_reopened");
  }
}

void testDevice(const char* mode, int f) {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  const bool keys = std::strcmp(mode, "keys") == 0, pad = std::strcmp(mode, "pad") == 0;
  const bool touch = std::strcmp(mode, "touch") == 0, mouse = std::strcmp(mode, "mouse") == 0;
  if (f == 60) {
    portMapEditorRequest(); // (the Start menu's row)
  } else if (f == 100) {
    testDeviceLog("opened");
    testShot(mode, "01_open");
  }
  if (keys) {
    switch (f) {
    case 110: testKey(SDL_SCANCODE_N); break;      // the next kind: Save Block
    case 112: testKey(SDL_SCANCODE_SPACE); break;  // placed at the middle
    case 116: testDeviceLog("N, Space (a Save Block at the middle)"); break;
    case 118: testKey(SDL_SCANCODE_N, SDL_KMOD_LSHIFT); break; // back to the pipe
    case 120: testKey(SDL_SCANCODE_RIGHT); testKey(SDL_SCANCODE_RIGHT); break;
    case 122: testKey(SDL_SCANCODE_R); break;
    case 124: testKey(SDL_SCANCODE_F); break;
    case 128: testDeviceLog("Shift+N, Right twice, R, F (nudged, turned, on the floor)"); break;
    case 130: testKey(SDL_SCANCODE_D); break;      // (a fly key's press: nothing placed)
    case 132: testKey(SDL_SCANCODE_SPACE); break;  // a pipe beside it
    case 134: testKey(SDL_SCANCODE_LEFTBRACKET); break;
    case 136: testDeviceLog("Space, [ (a pipe; the block picked again)"); break;
    case 138: testKey(SDL_SCANCODE_DELETE); break;
    case 140: testDeviceLog("Delete (taken away)"); break;
    case 142: testKey(SDL_SCANCODE_Z, SDL_KMOD_LCTRL); break;
    case 144: testDeviceLog("Ctrl+Z (back)"); break;
    case 146: testKey(SDL_SCANCODE_Y, SDL_KMOD_LCTRL); break;
    case 148: testKey(SDL_SCANCODE_Z, SDL_KMOD_LCTRL); break;
    case 150: testDeviceLog("Ctrl+Y, Ctrl+Z (redone, back)"); break;
    case 152: testKey(SDL_SCANCODE_M); break;
    case 154: testDeviceLog("M (moved to the middle)"); break;
    case 160: testShot(mode, "02_built"); break;
    case 170: testKey(SDL_SCANCODE_TAB); break;
    case 176: testDeviceLog("Tab (test play)"); break;
    case 190: testShot(mode, "03_test"); break;
    case 200: testKey(SDL_SCANCODE_T); break;
    case 206: testDeviceLog("T (started again)"); break;
    case 240: testKey(SDL_SCANCODE_TAB); break;
    case 246: testDeviceLog("Tab (editing again)"); break;
    case 250: testKey(SDL_SCANCODE_H); break;
    case 256: testDeviceLog("H (the panel folded)"); testShot(mode, "04_folded"); break;
    case 260: testKey(SDL_SCANCODE_H); break;
    case 262: testKey(SDL_SCANCODE_F1); break;
    case 268: testDeviceLog("H, F1 (the panel back, the help)"); testShot(mode, "05_help"); break;
    case 272: testKey(SDL_SCANCODE_F1); break;
    case 280: testKey(SDL_SCANCODE_S, SDL_KMOD_LCTRL); break;
    case 300: testKey(SDL_SCANCODE_ESCAPE); break;
    case 306: testDeviceLog("Esc (closed)"); break;
    case 400: testKey(SDL_SCANCODE_ESCAPE); break;
    default: break;
    }
    testSaveReopen(mode, f, 284);
  } else if (pad) {
    const SDL_GamepadButton third = SDL_GamepadButton(portMenuRoleButton(PORT_MENU_THIRD, 0));
    const SDL_GamepadButton back = SDL_GamepadButton(portMenuRoleButton(PORT_MENU_BACK, 0));
    const SDL_GamepadButton ok = SDL_GamepadButton(portMenuRoleButton(PORT_MENU_CONFIRM, 0));
    switch (f) {
    case 110: testButton(SDL_GAMEPAD_BUTTON_NORTH); break; // Save Block
    case 112: testButton(ok); break;
    case 116: testDeviceLog("Y, A (a Save Block at the cross)"); break;
    case 118: testButton(SDL_GAMEPAD_BUTTON_NORTH); break; // Heart Block
    case 120: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, true); break; // LB+D-pad right: turned 15
    case 121: testButton(SDL_GAMEPAD_BUTTON_DPAD_RIGHT); break;
    case 122: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, false); break;
    case 124: testButton(SDL_GAMEPAD_BUTTON_DPAD_RIGHT); break;
    case 126: testButton(SDL_GAMEPAD_BUTTON_RIGHT_STICK); break;
    case 128: testButton(SDL_GAMEPAD_BUTTON_LEFT_STICK); break;
    case 132: testDeviceLog("Y, LB+Right, Right, R3, L3 (turned, nudged, turned 45, on the floor)"); break;
    case 134: testButton(ok); break; // a Heart Block at the cross
    case 136: testButton(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER); break; // LB tapped: the previous thing
    case 138: testDeviceLog("A, LB (a Heart Block; the Save Block picked)"); break;
    case 140: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, true); break; // LB+RB: moved to the cross
    case 141: testButton(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER); break;
    case 142: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, false); break;
    case 144: testDeviceLog("LB+RB (moved to the cross)"); break;
    case 146: testButton(third); break;
    case 148: testDeviceLog("X (taken away)"); break;
    case 150: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, true); break; // LB+B: undo
    case 151: testButton(SDL_GAMEPAD_BUTTON_EAST); break;
    case 152: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, false); break;
    case 154: testDeviceLog("LB+B (back)"); break;
    case 160: testShot(mode, "02_built"); break;
    case 170: testButton(SDL_GAMEPAD_BUTTON_BACK); break;
    case 176: testDeviceLog("Back (test play)"); break;
    case 190: testShot(mode, "03_test"); break;
    case 240: testButton(SDL_GAMEPAD_BUTTON_BACK); break;
    case 246: testDeviceLog("Back (editing again)"); break;
    case 250: testButton(SDL_GAMEPAD_BUTTON_START); break;
    case 256: testDeviceLog("Start (the panel by the controller)"); testShot(mode, "04_panel"); break;
    case 260: testButton(SDL_GAMEPAD_BUTTON_START); break;
    case 266: testDeviceLog("Start (the room again)"); testShot(mode, "05_room"); break;
    case 278: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, true); break; // LB+Start: save
    case 279: testButton(SDL_GAMEPAD_BUTTON_START); break;
    case 280: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, false); break;
    case 300: testButton(back); break;
    case 306: testDeviceLog("B (closed)"); break;
    case 400: testButton(back); break;
    default: break;
    }
    testSaveReopen(mode, f, 284);
  } else if (touch) {
    static float sYaw, sEye;
    ImVec2 m;
    switch (f) {
    case 110: testFingerId(7, 0.70f, 0.62f, SDL_EVENT_FINGER_DOWN); break; // a tap: a pipe
    case 112: testFingerId(7, 0.70f, 0.62f, SDL_EVENT_FINGER_UP); break;
    case 116: testDeviceLog("a tap on the room (a pipe)"); break;
    case 118: testFingerId(7, 0.82f, 0.66f, SDL_EVENT_FINGER_DOWN); break;
    case 120: testFingerId(7, 0.82f, 0.66f, SDL_EVENT_FINGER_UP); break;
    case 124: testDeviceLog("another tap (a second pipe)"); break;
    case 126:
      if (testMarker(0, m)) { // a finger put down on the first one's marker and dragged
        testFingerId(7, m.x / size.x, m.y / size.y, SDL_EVENT_FINGER_DOWN);
      }
      break;
    case 128: case 130: case 132: case 134:
      if (testMarker(0, m)) {
        testFingerId(7, (m.x - 10.f) / size.x, m.y / size.y, SDL_EVENT_FINGER_MOTION);
      }
      break;
    case 136:
      if (testMarker(0, m)) {
        testFingerId(7, m.x / size.x, m.y / size.y, SDL_EVENT_FINGER_UP);
      }
      break;
    case 140: testDeviceLog("the first one dragged by a finger"); sYaw = E.yaw; break;
    case 142: testFingerId(7, 0.90f, 0.30f, SDL_EVENT_FINGER_DOWN); break; // one finger on the room: a look
    case 144: testFingerId(7, 0.86f, 0.30f, SDL_EVENT_FINGER_MOTION); break;
    case 146: testFingerId(7, 0.80f, 0.30f, SDL_EVENT_FINGER_MOTION); break;
    case 148: testFingerId(7, 0.80f, 0.30f, SDL_EVENT_FINGER_UP); break;
    case 152:
      std::printf("[mapedit test] touch look: yaw %s, things %d (a drag on the room places nothing)\n",
                  E.yaw != sYaw ? "turned" : "SAME", int(things().size()));
      sEye = E.eye[0] + E.eye[1] + E.eye[2];
      break;
    case 154: testFingerId(7, 0.55f, 0.40f, SDL_EVENT_FINGER_DOWN); break; // two fingers pinched apart: forward
    case 155: testFingerId(8, 0.65f, 0.40f, SDL_EVENT_FINGER_DOWN); break;
    case 156: testFingerId(8, 0.75f, 0.40f, SDL_EVENT_FINGER_MOTION); break;
    case 157: testFingerId(7, 0.45f, 0.40f, SDL_EVENT_FINGER_MOTION); break;
    case 158: testFingerId(8, 0.75f, 0.40f, SDL_EVENT_FINGER_UP); break;
    case 159: testFingerId(7, 0.45f, 0.40f, SDL_EVENT_FINGER_UP); break;
    case 162:
      std::printf("[mapedit test] touch pinch: eye %s, things %d\n",
                  E.eye[0] + E.eye[1] + E.eye[2] != sEye ? "moved" : "SAME", int(things().size()));
      break;
    case 166: undo(); break; // (the panel's Undo)
    case 168: testDeviceLog("the panel's Undo (the drag back)"); break;
    case 172: testShot(mode, "02_built"); break;
    case 176: toggleTest(); break; // (the panel's Test play)
    case 180: testDeviceLog("the panel's Test play"); break;
    case 190: testShot(mode, "03_test"); break;
    case 236: // a tap on test play's box
      testFingerId(9, (E.testBox[0] + E.testBox[2]) * 0.5f / size.x, (E.testBox[1] + E.testBox[3]) * 0.5f / size.y,
                   SDL_EVENT_FINGER_DOWN);
      break;
    case 238: testFingerId(9, 0.5f, 0.1f, SDL_EVENT_FINGER_UP); break;
    case 246: testDeviceLog("a tap on test play's box (editing again)"); break;
    case 250: E.panelFolded = true; break; // (the panel's Hide the panel)
    case 256: testDeviceLog("the panel's Hide the panel"); testShot(mode, "04_folded"); break;
    case 260: E.panelFolded = false; break; // (its key)
    case 266: testShot(mode, "05_panel"); break;
    case 280: save(); break; // (the panel's Save)
    case 300: stop(true); break; // (the panel's Close)
    case 306: testDeviceLog("the panel's Close"); break;
    case 400: stop(true); break;
    default: break;
    }
    testSaveReopen(mode, f, 284);
  } else if (mouse) {
    static float sBlockY, sYaw, sEye;
    ImVec2 m;
    switch (f) {
    case 110: testMouseMove(size.x * 0.62f, size.y * 0.60f, 6.f, 0.f); break;
    case 112: testMouseButton(size.x * 0.62f, size.y * 0.60f, SDL_BUTTON_LEFT, true); break;
    case 114: testMouseButton(size.x * 0.62f, size.y * 0.60f, SDL_BUTTON_LEFT, false); break;
    case 118: testDeviceLog("a click on the room (a pipe)"); break;
    case 120: E.palette = PORT_MT_SAVE_BLOCK; break; // (the panel's Place list)
    case 122: testMouseMove(size.x * 0.80f, size.y * 0.64f, 6.f, 0.f); break;
    case 124: testMouseButton(size.x * 0.80f, size.y * 0.64f, SDL_BUTTON_LEFT, true); break;
    case 126: testMouseButton(size.x * 0.80f, size.y * 0.64f, SDL_BUTTON_LEFT, false); break;
    case 130:
      testDeviceLog("Place: Save Block, a click (a block)");
      sBlockY = E.sel >= 0 ? things()[size_t(E.sel)].pos[1] : 0.f;
      break;
    case 132: // the block dragged by its marker, over and on to the left (it stays on the floor, never climbs)
      if (testMarker(1, m)) {
        testMouseMove(m.x, m.y, 4.f, 0.f);
      }
      break;
    case 134:
      if (testMarker(1, m)) {
        testMouseButton(m.x, m.y, SDL_BUTTON_LEFT, true);
      }
      break;
    case 136: case 138: case 140: case 142: case 144: case 146: case 148: case 150:
      if (testMarker(1, m)) {
        testMouseMove(m.x - 8.f, m.y, -8.f, 0.f);
      }
      break;
    case 152:
      if (testMarker(1, m)) {
        testMouseButton(m.x, m.y, SDL_BUTTON_LEFT, false);
      }
      break;
    case 156:
      testDeviceLog("the block dragged by its marker");
      if (things().size() > 1) {
        std::printf("[mapedit test] mouse drag: the block's height %.0f before, %.0f after (%s)\n", sBlockY,
                    things()[1].pos[1], std::fabs(things()[1].pos[1] - sBlockY) < 30.f ? "on the floor" : "CLIMBED");
      }
      sEye = E.eye[0] + E.eye[1] + E.eye[2];
      break;
    case 158: testWheel(3.f); break;
    case 162:
      std::printf("[mapedit test] mouse wheel: eye %s\n", E.eye[0] + E.eye[1] + E.eye[2] != sEye ? "moved" : "SAME");
      sYaw = E.yaw;
      break;
    case 164: testMouseMove(size.x * 0.7f, size.y * 0.3f, 4.f, 0.f); break;
    case 166: testMouseButton(size.x * 0.7f, size.y * 0.3f, SDL_BUTTON_RIGHT, true); break;
    case 168: case 170: case 172: testMouseMove(size.x * 0.7f + float(f - 166) * 10.f, size.y * 0.3f, 20.f, 0.f); break;
    case 174: testMouseButton(size.x * 0.76f, size.y * 0.3f, SDL_BUTTON_RIGHT, false); break;
    case 178:
      std::printf("[mapedit test] mouse right-drag: yaw %s, things %d\n", E.yaw != sYaw ? "turned" : "SAME",
                  int(things().size()));
      break;
    case 180: testShot(mode, "02_built"); break;
    case 182: toggleTest(); break; // (the panel's Test play)
    case 186: testDeviceLog("the panel's Test play"); break;
    case 200: testShot(mode, "03_test"); break;
    case 230: {
      const float x = (E.testBox[0] + E.testBox[2]) * 0.5f, y = (E.testBox[1] + E.testBox[3]) * 0.5f;
      testMouseMove(x, y, 4.f, 0.f);
      testMouseButton(x, y, SDL_BUTTON_LEFT, true);
      break;
    }
    case 232: testMouseButton(10.f, 10.f, SDL_BUTTON_LEFT, false); break;
    case 246: testDeviceLog("a click on test play's box (editing again)"); break;
    case 256: testShot(mode, "04_room"); break;
    case 280: save(); break; // (the panel's Save)
    case 300: stop(true); break; // (the panel's Close)
    case 306: testDeviceLog("the panel's Close"); break;
    case 400: stop(true); break;
    default: break;
    }
    testSaveReopen(mode, f, 284);
  }
  if (f == 410) {
    testDeviceLog("closed at the end");
  }
}

// --- $TTYD_MAPEDIT_TEST=levelclose (tests/port/testpass/mapedit_level_close.json): a level that can't be saved (its
// start taken away) is closed by Esc: it stays open and says why; Esc after the 5 s is refused again; Esc twice
// within them leaves without saving, and the level's file still has its start
void testLevelLog(const char* what) {
  testLog(what);
  std::printf("[mapedit test]   level %d, dirty %d, said \"%s\"\n", E.level ? 1 : 0, anyDirty() ? 1 : 0,
              E.said.c_str());
  std::fflush(stdout);
}

void testLevelClose(int f) {
  static std::string sId;
  if (f == 60) {
    float p[3];
    if (!portMapEditsMario(p)) {
      std::printf("[mapedit test] levelclose: no Mario to start at\n");
      std::fflush(stdout);
      return;
    }
    PortLevel l; // (as Your levels' New level makes one: its start at Mario's feet)
    l.name = "Close test";
    l.story = portLevelStoryNow();
    l.goal = PORT_LEVEL_GOAL_REACH;
    PortMapThing start;
    portMapThingInit(&start, PORT_MT_START);
    std::copy(p, p + 3, start.pos);
    l.rooms.emplace_back(portMapEditsRoomName(), std::vector<PortMapThing>{start});
    sId = portLevelNewId(l.name);
    portLevelSave(sId, l);
    portLevelEditorOpen(l, sId, false);
  } else if (f == 100) {
    testLevelLog("a level opened");
    testKey(SDL_SCANCODE_RIGHTBRACKET); // its start picked
  } else if (f == 104) {
    testKey(SDL_SCANCODE_DELETE); // and taken away: the level can't be saved now
  } else if (f == 110) {
    testLevelLog("], Delete (the start taken away)");
    testKey(SDL_SCANCODE_ESCAPE);
  } else if (f == 116) {
    testLevelLog("Esc (kept open: it can't be saved)");
    testShot("levelclose", "01_kept");
  } else if (f == 130) {
    // (5 s gone by, as the wall clock the window is timed by would say: a $TTYD_FAST run's frames don't keep to it)
    E.closeAskAt = E.closeAskAt > 5200 ? E.closeAskAt - 5200 : 1;
    testKey(SDL_SCANCODE_ESCAPE); // (after the 5 s: a first close again)
  } else if (f == 136) {
    testLevelLog("Esc after 5 s (kept open again)");
    testKey(SDL_SCANCODE_ESCAPE); // (and again at once: leaves)
  } else if (f == 142) {
    testLevelLog("Esc again within 5 s (left without saving)");
    PortLevel back;
    std::string why;
    const bool ok = portLevelLoad(sId, back, why);
    std::printf("[mapedit test] levelclose: the file read %d, rooms %d, things %d\n", ok ? 1 : 0,
                int(back.rooms.size()), back.rooms.empty() ? 0 : int(back.rooms[0].second.size()));
    std::fflush(stdout);
  }
}

void testStep() {
  static const bool on = SDL_getenv("TTYD_MAPEDIT_TEST") != nullptr;
  if (!on) {
    return;
  }
  if (sTestFrame < 0) {
    if (!available() || portMapEditsRoomName()[0] == '\0') {
      return;
    }
    sTestFrame = 0;
  }
  const int f = ++sTestFrame;
  static const std::string sMode = SDL_getenv("TTYD_MAPEDIT_TEST");
  if (sMode == "levelclose") {
    testLevelClose(f);
    return;
  }
  if (sMode != "1") {
    testDevice(sMode.c_str(), f);
    return;
  }
  switch (f) {
  case 60: portMapEditorRequest(); break; // (the Start menu's row)
  case 100: testLog("opened"); break;
  case 110: testClick(0.82f, 0.62f, SDL_EVENT_MOUSE_MOTION); break;
  case 112: testClick(0.82f, 0.62f, SDL_EVENT_MOUSE_BUTTON_DOWN); break;
  case 114: testClick(0.82f, 0.62f, SDL_EVENT_MOUSE_BUTTON_UP); break;
  case 120: testLog("clicked the room (a pipe placed where the ray hit)"); break;
  case 130: testButton(SDL_GAMEPAD_BUTTON_NORTH); break; // the next kind: Save Block
  case 135: testButton(SDL_GAMEPAD_BUTTON_SOUTH); break; // placed at the picture's middle
  case 140: testLog("Y then A (a Save Block at the middle)"); break;
  case 150: testKey(SDL_SCANCODE_PAGEUP); break;
  case 152: testKey(SDL_SCANCODE_PAGEUP); break;
  case 155: testLog("Page Up twice (up 10)"); break;
  case 160: testKey(SDL_SCANCODE_F); break;
  case 165: testLog("F (down on the floor, a block 60 above it)"); break;
  case 170: testKey(SDL_SCANCODE_R); break;
  case 175: testLog("R (turned 45)"); break;
  case 180: testKey(SDL_SCANCODE_RIGHT); break;
  case 185: testLog("Right (nudged 5)"); break;
  case 190: testButton(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER); break;
  case 195: testLog("LB (the previous thing picked)"); break;
  case 200: testKey(SDL_SCANCODE_DELETE); break;
  case 205: testLog("Delete (taken away)"); break;
  case 210: testKey(SDL_SCANCODE_Z, SDL_KMOD_LCTRL); break;
  case 215: testLog("Ctrl+Z (back)"); break;
  case 220: testKey(SDL_SCANCODE_BACKSPACE); break;
  case 225: testLog("Backspace (taken away; not rewind)"); break;
  case 230: testKey(SDL_SCANCODE_Z, SDL_KMOD_LCTRL); break;
  case 235: testLog("Ctrl+Z (back again)"); break;
  case 236: testKey(SDL_SCANCODE_Y, SDL_KMOD_LCTRL); break; // redo: taken away again
  case 238: testLog("Ctrl+Y (redone)"); break;
  case 239: testKey(SDL_SCANCODE_Z, SDL_KMOD_LCTRL); break; // and back
  case 240: testKey(SDL_SCANCODE_TAB); break;
  case 250: testLog("Tab (test play; not fast-forward)"); break;
  case 300: testKey(SDL_SCANCODE_TAB); break;
  case 310: testLog("Tab (editing again)"); break;
  case 320: testButton(SDL_GAMEPAD_BUTTON_BACK); break;
  case 330: testLog("Back (test play; not the settings page)"); break;
  case 340: testButton(SDL_GAMEPAD_BUTTON_BACK); break;
  case 350: testLog("Back (editing again)"); break;
  case 352: testKey(SDL_SCANCODE_C, SDL_KMOD_LCTRL); break;
  case 354: testKey(SDL_SCANCODE_V, SDL_KMOD_LCTRL); break;
  case 356: testLog("Ctrl+C, Ctrl+V (a copy)"); break;
  case 357: testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, true); break; // LB held, B: undo the paste
  case 358: testButtonEdge(SDL_GAMEPAD_BUTTON_EAST, true); break;
  case 359:
    testButtonEdge(SDL_GAMEPAD_BUTTON_EAST, false);
    testButtonEdge(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, false);
    break;
  case 360: testKey(SDL_SCANCODE_S, SDL_KMOD_LCTRL); break;
  case 361: testLog("LB+B (undone)"); break;
  case 362: testFinger(0.82f, 0.62f, SDL_EVENT_FINGER_DOWN); break; // a tap: a thing placed or picked
  case 364: testFinger(0.82f, 0.62f, SDL_EVENT_FINGER_UP); break;
  case 368: testLog("a tap on the room"); break;
  case 370: {
    const std::string path = std::string(portModsDir()) + "/" + E.mod + "/maps/" + E.room + ".json";
    const std::string text = portfile::readFile(path);
    std::printf("[mapedit test] Ctrl+S: %s, %d bytes, the store has %d of its things\n", path.c_str(),
                int(text.size()), portMapEditsCount(modId().c_str(), E.room.c_str()));
    std::fflush(stdout);
    break;
  }
  case 600: testKey(SDL_SCANCODE_ESCAPE); break;
  case 610: testLog("Esc (closed)"); break;
  default: break;
  }
}

} // namespace

// --- levels (port/include/port/levels.h) ---

void portLevelEditorOpen(const PortLevel& level, const std::string& id, bool go) {
  if (E.on) {
    stop();
  }
  E.level = true;
  E.levelId = id;
  E.lv = level;
  E.rooms.clear();
  E.order.clear();
  E.dirty.clear();
  for (const auto& [room, list] : level.rooms) {
    E.rooms[room] = list;
    E.order.push_back(room);
  }
  E.lv.rooms.clear();
  E.palette = PORT_MT_START;
  E.testSpotSet = false;
  portLevelPush(level);
  if (!portLevelHeld()) {
    portLevelHoldBegin(level.story);
  }
  char room[16];
  PortMapThing first;
  if (go && portMapEditsLevelFind(PORT_MT_START, room, &first)) {
    E.opening = true;
    portLevelGo(room, first.pos);
  } else {
    start();
  }
}

bool portLevelEditorOn() { return E.level; }

// tests: the level editor's own steps, from levels.cpp's $TTYD_LEVEL_TEST
void portLevelEditorTest(const char* what) {
  if (std::strcmp(what, "coins") == 0) {
    // the start moved 100 to the right of where New level put it (Mario's feet: the plaza's front, -170 0 160, where
    // levels.cpp's test puts him) and two coins 60 and 90 on from it, so the timer runs until the scenario walks
    // Mario there (walk_to 30 160): at his feet the level was won in its first frame, 0:00.0 and "New best!", the timer's line
    // never up (r62)
    float p[3];
    if (portMapEditsMario(p)) {
      p[0] += 100.f;
      toFloor(p);
      remember();
      for (PortMapThing& t : things()) {
        if (t.type == PORT_MT_START) {
          std::copy(p, p + 3, t.pos);
        }
      }
      E.palette = PORT_MT_COIN;
      p[0] += 60.f;
      placeAt(p);
      p[0] += 30.f;
      placeAt(p);
    }
    E.lv.goal = PORT_LEVEL_GOAL_COINS;
    E.lv.goalCount = 2;
    E.lv.timeLimit = 120;
  } else if (std::strcmp(what, "save") == 0) {
    testKey(SDL_SCANCODE_S, SDL_KMOD_LCTRL);
  } else if (std::strcmp(what, "close") == 0) {
    testKey(SDL_SCANCODE_ESCAPE);
  } else if (std::strcmp(what, "help") == 0 || std::strcmp(what, "help off") == 0) {
    E.showHelp = what[4] == '\0';
  } else if (std::strcmp(what, "play") == 0) {
    playLevel(); // (the panel's Play the level)
  } else if (std::strcmp(what, "scroll end") == 0) {
    E.scrollEnd = 8; // (the stills' frames: the panel's and the help's last lines, below the picture's room)
  } else if (std::strcmp(what, "scroll top") == 0) {
    E.scrollEnd = -8;
  }
  std::printf("[level test] editor %s: on %d, level %d, room %s, things %d, rooms %d\n", what, E.on ? 1 : 0,
              E.level ? 1 : 0, E.room.c_str(), int(E.rooms.count(E.room) ? E.rooms[E.room].size() : 0),
              int(E.order.size()));
  std::fflush(stdout);
}

std::string portLevelEditorId() { return E.levelId; }
