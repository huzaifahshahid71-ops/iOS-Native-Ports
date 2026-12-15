// Enhancements, the second batch (port/include/port/gameplus.h): the settings
// page's controls for badge loadouts, storage at Save Blocks, the walk-speed
// boost and its controls, the coin and EXP multipliers, the Star Piece and
// Shine Sprite tracker (in a corner over the game), faster field text, the
// jukebox and the shops' junk-item helper. All off by default.
#include "port/bindings.h"
#include "../settings_ui.h"
#include "port/text_scale.h"
#include "port/labs.h"
#include "port/gameplus.h"
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/remake_music.h"
#include "port/sticker_star.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "../launcher_style.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <cfloat>
#include <cstdio>
#include <cstring>

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;
constexpr const char* kTab = "Enhancements";

// the walk-speed boost's key and controller button (Controls > Bindings; at
// first the old Boost key and Boost button choices)
// one player's: that port's controller (and the keyboard on its seat). Before, any controller's sped Mario.
// (TTYD_WALK_BOOST_HELD=<players>: held all the time by those players, as "1" or "12", for tests: a script's
// pad can't press a binding)
int walkBoostHeld(int port) {
  static const char* const sTest = SDL_getenv("TTYD_WALK_BOOST_HELD");
  if (sTest != nullptr && port >= 0 && port < 4 && std::strchr(sTest, '1' + port) != nullptr) {
    return 1;
  }
  if (gPortSprintTouch != 0 && gPortSprintTouch == port + 1) {
    return 1; // (the touch controls' Sprint button, on)
  }
  const int held = portBindingsHeldOn(PORT_BIND_WALK_BOOST, port);
  // Hold or toggle (Accessibility, "hold_toggle"): a tap of it (let go within a quarter second) runs until a tap
  // again; held longer, it runs while held, as ever (asked any number of times a frame: by its changes)
  static int* sToggle = portSettingsDeclare("hold_toggle", 0, 0, 1);
  static int sWas[4], sOn[4];
  static Uint64 sDownAt[4];
  if (port < 0 || port >= 4 || !*sToggle || !portLabOn("tap_hold")) {
    if (port >= 0 && port < 4) {
      sWas[port] = held;
      sOn[port] = 0;
    }
    return held;
  }
  if (held && !sWas[port]) {
    sDownAt[port] = SDL_GetTicks();
    if (sOn[port]) {
      sOn[port] = -1; // (a tap that ends the run: off as it is let go too)
    }
  } else if (!held && sWas[port]) {
    if (sOn[port] < 0) {
      sOn[port] = 0;
    } else {
      sOn[port] = SDL_GetTicks() - sDownAt[port] < 250 ? 1 : 0;
    }
  }
  sWas[port] = held;
  return sOn[port] > 0 || (held && sOn[port] == 0);
}

// what they are now
void boostKeys(int) {
  const char* key = portBindingsKeyName(PORT_BIND_WALK_BOOST);
  const char* pad = portBindingsPadName(PORT_BIND_WALK_BOOST);
  ImGui::Text("%s  /  %s", key[0] != 0 ? key : portTr("(none)"), pad[0] != 0 ? pad : portTr("(none)"));
  ImGui::SameLine();
  ImGui::TextDisabled("%s", portTr("Change them under Controls > Bindings."));
}

// Badge loadouts, under its row (portSettingsSetBelow) while it is on and a game runs: a row per loadout,
// its name editable
void loadouts(int inGame) {
  static char sNames[PORT_LOADOUT_COUNT][PORT_LOADOUT_NAME];
  static char sMessage[128];
  if (!inGame || !portGameplus("badge_loadouts")) {
    return;
  }
  if (portLoadoutGet(0, nullptr, 0) < 0) {
    ImGui::TextDisabled("%s", portTr("Shown while a game is being played."));
    return;
  }
  for (int i = 0; i < PORT_LOADOUT_COUNT; i++) {
    ImGui::PushID(i);
    char name[PORT_LOADOUT_NAME];
    const int count = portLoadoutGet(i, name, sizeof(name));
    static bool sEditing[PORT_LOADOUT_COUNT];
    if (!sEditing[i]) { // the file's name, unless it is being typed
      std::snprintf(sNames[i], sizeof(sNames[i]), "%s", name);
    }
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10.f);
    if (ImGui::InputTextWithHint("##name", portTr("Name"), sNames[i], sizeof(sNames[i]))) {
      portLoadoutRename(i, sNames[i]);
    }
    sEditing[i] = ImGui::IsItemActive();
    ImGui::SameLine();
    if (count > 0) {
      ImGui::Text(portTr("%2d badges"), count);
    } else {
      ImGui::TextDisabled("%s", portTr("  empty  "));
    }
    portui::sameLineOrButton(portTrLabel("Store worn"));
    if (ImGui::Button(portTrLabel("Store worn"))) {
      const int n = portLoadoutStore(i);
      std::snprintf(sMessage, sizeof(sMessage), "%s", portTrf("Loadout %d: the %d badges worn now.", i + 1, n));
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(count <= 0);
    if (ImGui::Button(portTrLabel("Wear"))) {
      portLoadoutWear(i, sMessage, sizeof(sMessage));
    }
    ImGui::EndDisabled();
    ImGui::PopID();
  }
  if (sMessage[0] != '\0') {
    ImGui::TextWrapped("%s", sMessage);
  }
}

// the Star Pieces and Shine Sprites found here, as "Star Pieces 1/3  Shine Sprites 0/1"
bool collectiblesText(char* out, size_t size) {
  int p, pt, s, st;
  if (!portCollectiblesHere(&p, &pt, &s, &st)) {
    return false;
  }
  int n = 0;
  if (pt > 0) {
    n += std::snprintf(out + n, size - n, "%s", portTrf("Star Pieces %d/%d", p, pt));
  }
  if (st > 0 && n >= 0 && size_t(n) + 4 < size) { // (a cut first part: nothing more after it)
    std::snprintf(out + n, size - n, "%s%s", n ? "   " : "", portTrf("Shine Sprites %d/%d", s, st));
  }
  return true;
}

void collectibles(int) {
  char text[96];
  if (collectiblesText(text, sizeof(text))) {
    ImGui::TextUnformatted(text);
  } else {
    ImGui::TextDisabled("%s", portTr("None on this map (or no game in the field)."));
  }
}

// The Switch remake's tracks (port/include/port/remake_music.h): with its soundtrack on and its folder set, every
// music file found there, the game's track it plays for after it; one picked plays as the jukebox's track does
int sRemakePlaying = -1; // the remake track the jukebox plays, -1 none
int sRemakeTrack;        // the Start menu's Remake track row's

void remakeTracks() {
  if (!portRemakeMusicOn() || portRemakeMusicTrackCount() == 0) {
    return;
  }
  if (portJukeboxPlaying() < 0) {
    sRemakePlaying = -1;
  }
  portui::dottedHeading(portTr("The remake's tracks"));
  if (ImGui::BeginChild("##remake_tracks", ImVec2(0.f, ImGui::GetFontSize() * 8.f), ImGuiChildFlags_Borders)) {
    for (int i = 0; i < portRemakeMusicTrackCount(); i++) {
      const int bgm = portRemakeMusicTrackBgm(i);
      char label[160];
      std::snprintf(label, sizeof(label), "%s%s%s##remake%d", portRemakeMusicTrackName(i), bgm > 0 ? "  >  " : "",
                    bgm > 0 ? portBgmName(bgm) : "", i);
      if (ImGui::Selectable(label, sRemakePlaying == i)) {
        portRemakeMusicJukeboxPlay(i);
        sRemakePlaying = i;
      }
    }
  }
  ImGui::EndChild();
}

// Sticker Star's tracks (port/include/port/sticker_star.h): with a game linked, every one of its music tracks by
// Paper Cut's title for it; one picked plays as the jukebox's track does
int sSsTrack; // the Start menu's Sticker Star track row's

void ssTracks() {
  if (!portSsOn() || portSsTrackCount() == 0) {
    return;
  }
  portui::dottedHeading(portTr("Sticker Star's tracks"));
  if (ImGui::BeginChild("##ss_tracks", ImVec2(0.f, ImGui::GetFontSize() * 8.f), ImGuiChildFlags_Borders)) {
    for (int i = 0; i < portSsTrackCount(); i++) {
      char label[96];
      std::snprintf(label, sizeof(label), "%s##ss%d", portSsTrackTitle(i), i);
      if (ImGui::Selectable(label, portSsMusicJukeboxPlaying() == i)) {
        portSsMusicJukeboxPlay(i);
      }
    }
  }
  ImGui::EndChild();
}

// Jukebox: the tracks heard on this file
void jukebox(int) {
  if (!portGameplus("jukebox")) {
    ImGui::TextDisabled("%s", portTr("Turn on Jukebox above: tracks are listed once heard on this file."));
    return;
  }
  int heard = 0;
  for (int i = 1; i < portBgmCount(); i++) {
    heard += portJukeboxKnown(i);
  }
  ImGui::Text(portTr(heard == 1 ? "%d track heard on this file" : "%d tracks heard on this file"), heard);
  ImGui::SameLine();
  ImGui::BeginDisabled(portJukeboxPlaying() < 0);
  if (ImGui::Button(portTrLabel("Back to the map's music"))) {
    portJukeboxPlay(-1);
  }
  ImGui::EndDisabled();
  remakeTracks();
  ssTracks();
  if (heard == 0) {
    return;
  }
  if (ImGui::BeginChild("##tracks", ImVec2(0.f, ImGui::GetFontSize() * 12.f), ImGuiChildFlags_Borders)) {
    for (int i = 1; i < portBgmCount(); i++) {
      if (portJukeboxKnown(i) && ImGui::Selectable(portBgmName(i), portJukeboxPlaying() == i)) {
        portJukeboxPlay(i);
      }
    }
  }
  ImGui::EndChild();
  ImGui::TextDisabled("%s", portTr("A track plays until the next room's music, or the button above."));
}

// --- The Start menu's forms (port/include/port/pause_forms.h) ---

// Badge loadouts, under its row: each one's name over its Wear, Store worn and Rename
enum { kWear, kStore, kRename, kLoadoutRows };
char sLoadoutMessage[128]; // portLoadoutWear's answer (English), shown under the loadouts
int sRenaming = -1;

void loadoutRenamed(const char* name) {
  if (sRenaming >= 0 && name[0] != '\0') {
    portLoadoutRename(sRenaming, name);
  }
  sRenaming = -1;
}

int loadoutRows(PortPauseRow* out, int max) {
  if (max <= 0) {
    return 0; // (no room for even the first row)
  }
  int n = 0;
  if (!portGameplus("badge_loadouts")) {
    return 0; // (under Badge loadouts' own row: nothing until it is on)
  }
  if (portLoadoutGet(0, nullptr, 0) < 0) {
    out[n++] = portPauseRow("Shown while a game is being played.", nullptr, nullptr, -1, PORT_PAUSE_ROW_DIM);
    return n;
  }
  for (int i = 0; i < PORT_LOADOUT_COUNT && n + 4 <= max; i++) {
    char name[PORT_LOADOUT_NAME];
    const int count = portLoadoutGet(i, name, sizeof(name));
    PortPauseRow head = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
    if (count > 0) {
      std::snprintf(head.text, sizeof(head.text), portTrGame("%s: %d badges"), name, count);
    } else {
      std::snprintf(head.text, sizeof(head.text), portTrGame("%s: empty"), name);
    }
    out[n++] = head;
    out[n++] = portPauseRow("Wear", "Wears this loadout in place of the badges worn now (in the field, when Mario's BP "
                                    "covers it).",
                            nullptr, i * kLoadoutRows + kWear, count > 0 ? 0 : PORT_PAUSE_ROW_DIM);
    out[n++] = portPauseRow("Store worn", "This loadout becomes the badges worn now.", nullptr,
                            i * kLoadoutRows + kStore, count > 0 ? PORT_PAUSE_ROW_CONFIRM : 0);
    out[n++] = portPauseRow("Rename", "{A} types its name.", nullptr, i * kLoadoutRows + kRename);
  }
  if (sLoadoutMessage[0] != '\0' && n < max) {
    PortPauseRow r = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_DIM);
    std::snprintf(r.text, sizeof(r.text), "%s", sLoadoutMessage);
    out[n++] = r;
  }
  return n;
}

const char* loadoutAct(int id, int dir) {
  if (dir != 0 || id < 0) {
    return nullptr;
  }
  const int i = id / kLoadoutRows;
  switch (id % kLoadoutRows) {
  case kWear:
    if (gPortCompanionMenu) {
      return portPauseSecondScreenAct(id, dir);
    }
    if (portLoadoutGet(i, nullptr, 0) <= 0) {
      return "This loadout is empty: Store worn fills it.";
    }
    portLoadoutWear(i, sLoadoutMessage, sizeof(sLoadoutMessage));
    return nullptr;
  case kStore:
    if (gPortCompanionMenu) {
      return portPauseSecondScreenAct(id, dir);
    }
    portLoadoutStore(i);
    sLoadoutMessage[0] = '\0';
    return "Stored: the badges worn now.";
  default: {
    char name[PORT_LOADOUT_NAME];
    portLoadoutGet(i, name, sizeof(name));
    sRenaming = i;
    portPauseTextOpen("Rename", name, PORT_LOADOUT_NAME - 1, PORT_PAUSE_CHARS_NAME, loadoutRenamed);
    return nullptr;
  }
  }
}

// Boost key: as Bindings has it
int boostRows(PortPauseRow* out, int max) {
  if (max <= 0) {
    return 0; // (no room for even the first row)
  }
  if (max < 2) {
    return 0;
  }
  const char* key = portBindingsKeyNameGame(PORT_BIND_WALK_BOOST); // (the game's font: its encoding)
  const char* pad = portBindingsPadNameGame(PORT_BIND_WALK_BOOST);
  out[0] = portPauseRow("Boost key", "Change them under Controls, Bindings.", key[0] != '\0' ? nullptr : "(none)", 0);
  std::snprintf(out[0].value, sizeof(out[0].value), "%s", key);
  out[1] = portPauseRow("Boost button", "Change them under Controls, Bindings.", pad[0] != '\0' ? nullptr : "(none)", 1);
  std::snprintf(out[1].value, sizeof(out[1].value), "%s", pad);
  return 2;
}

const char* boostAct(int, int) { return "Change them under Controls, Bindings."; }

// On this map: found of how many
int mapRows(PortPauseRow* out, int max) {
  if (max <= 0) {
    return 0; // (no room for even the first row)
  }
  int p, pt, s, st, n = 0;
  if (max < 2) {
    return 0;
  }
  if (!portCollectiblesHere(&p, &pt, &s, &st) || (pt == 0 && st == 0)) {
    out[n++] = portPauseRow("None on this map (or no game in the field).", nullptr, nullptr, -1, PORT_PAUSE_ROW_DIM);
    return n;
  }
  if (pt > 0) {
    out[n] = portPauseRow("Star Pieces", "Star Pieces and Shine Sprites found here.", nullptr, 0);
    std::snprintf(out[n++].value, sizeof(out[0].value), "%d/%d", p, pt);
  }
  if (st > 0) {
    out[n] = portPauseRow("Shine Sprites", "Star Pieces and Shine Sprites found here.", nullptr, 1);
    std::snprintf(out[n++].value, sizeof(out[0].value), "%d/%d", s, st);
  }
  return n;
}

const char* mapAct(int, int) { return nullptr; }

// Tracks: one row going through the tracks heard (left and right), A plays it; and the map's music again
int sTrack; // the track shown (0: none chosen yet)

int heardFrom(int from, int dir) {
  const int count = portBgmCount();
  for (int k = 1; k < count; k++) {
    const int i = ((from - 1 + dir * k) % (count - 1) + (count - 1)) % (count - 1) + 1;
    if (portJukeboxKnown(i)) {
      return i;
    }
  }
  return portJukeboxKnown(from) ? from : 0;
}

int trackRows(PortPauseRow* out, int max) {
  if (max <= 0) {
    return 0; // (no room for even the first row)
  }
  int n = 0;
  if (max < 2) {
    return 0;
  }
  if (!portGameplus("jukebox")) {
    out[n++] = portPauseRow("Turn on Jukebox above: tracks are listed once heard on this file.", nullptr, nullptr,
                            -1, PORT_PAUSE_ROW_DIM);
    return n;
  }
  if (sTrack <= 0 || sTrack >= portBgmCount() || !portJukeboxKnown(sTrack)) {
    sTrack = portJukeboxPlaying() > 0 ? portJukeboxPlaying() : heardFrom(0, 1);
  }
  const int remake = portRemakeMusicOn() ? portRemakeMusicTrackCount() : 0;
  if (remake > 0 && max >= 4) { // the Switch remake's tracks (remake_music.h): one row through them, as Track
    if (sRemakeTrack < 0 || sRemakeTrack >= remake) {
      sRemakeTrack = 0;
    }
    if (portJukeboxPlaying() < 0) {
      sRemakePlaying = -1;
    }
    // (short sentences: the help box ends a page where a sentence fits one, so none reads cut off mid-sentence;
    // "...the remake's music in the folder you picked." ran over two pages)
    PortPauseRow r = portPauseRow("Remake track", "Left and right: the remake's tracks. {A} plays one until the next "
                                                  "room's music.",
                                  nullptr, 2);
    // (the playing one marked "> " through portTextForGame: the font's look-alike, a » (a JP release's →); a bare
    // '>' became the pause book's ')' in front of the track's name)
    char name[160];
    std::snprintf(name, sizeof(name), "%s%s", sRemakePlaying == sRemakeTrack ? "> " : "",
                  portRemakeMusicTrackName(sRemakeTrack));
    portTextForGame(name, r.value, sizeof(r.value));
    out[n++] = r;
  }
  const int ss = portSsOn() ? portSsTrackCount() : 0;
  if (ss > 0 && max - n >= 4) { // Sticker Star's tracks (sticker_star.h): one row through them, as Remake track
    if (sSsTrack < 0 || sSsTrack >= ss) {
      sSsTrack = 0;
    }
    PortPauseRow r = portPauseRow("Sticker Star track", "Left and right: Sticker Star's tracks. {A} plays one until "
                                                        "the next room's music.",
                                  nullptr, 3);
    char name[96];
    std::snprintf(name, sizeof(name), "%s%s", portSsMusicJukeboxPlaying() == sSsTrack ? "> " : "",
                  portSsTrackTitle(sSsTrack));
    portTextForGame(name, r.value, sizeof(r.value));
    out[n++] = r;
  }
  if (sTrack <= 0) {
    out[n++] = portPauseRow("No tracks heard on this file yet.", nullptr, nullptr, -1, PORT_PAUSE_ROW_DIM);
    return n;
  }
  PortPauseRow r = portPauseRow("Track", "Left and right: the tracks heard on this file. {A} plays it, until the next "
                                         "room's music.",
                                nullptr, 0);
  {
    char name[96];
    std::snprintf(name, sizeof(name), "%s%s", portJukeboxPlaying() == sTrack ? "> " : "", portBgmName(sTrack));
    portTextForGame(name, r.value, sizeof(r.value)); // (its '>' as the font's », as above; its '_' drawn)
  }
  out[n++] = r;
  out[n++] = portPauseRow("Back to the map's music", nullptr, nullptr, 1,
                          portJukeboxPlaying() < 0 ? PORT_PAUSE_ROW_DIM : 0);
  return n;
}

const char* trackAct(int id, int dir) {
  if (id == 0 && dir != 0) {
    sTrack = heardFrom(sTrack, dir);
    return nullptr;
  }
  if (id == 3) { // Sticker Star's tracks (trackRows)
    const int count = portSsTrackCount();
    if (count <= 0) {
      return nullptr;
    }
    if (dir != 0) {
      sSsTrack = ((sSsTrack + dir) % count + count) % count;
      return nullptr;
    }
    if (gPortCompanionMenu) {
      return portPauseSecondScreenAct(id, dir);
    }
    portSsMusicJukeboxPlay(sSsTrack);
    return nullptr;
  }
  if (id == 2) { // the remake's tracks (trackRows)
    const int count = portRemakeMusicTrackCount();
    if (count <= 0) {
      return nullptr;
    }
    if (dir != 0) {
      sRemakeTrack = ((sRemakeTrack + dir) % count + count) % count;
      return nullptr;
    }
    if (gPortCompanionMenu) {
      return portPauseSecondScreenAct(id, dir);
    }
    portRemakeMusicJukeboxPlay(sRemakeTrack);
    sRemakePlaying = sRemakeTrack;
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  portJukeboxPlay(id == 0 ? sTrack : -1);
  return nullptr;
}

// (named as the Badge loadouts row: its rows under that row, pause_settings_aurora.c)
const PortPauseForm kLoadoutForm = {kTab, "Badge loadouts", loadoutRows, loadoutAct, PORT_PAUSE_FORM_OWN};
const PortPauseForm kBoostForm = {kTab, "Boost key", boostRows, boostAct};
const PortPauseForm kMapForm = {kTab, "On this map", mapRows, mapAct};
const PortPauseForm kTrackForm = {kTab, "Tracks", trackRows, trackAct};

// over the game: the tracker in its corner (1-4: TL TR BL BR), the game's edged text (port/ui_kit.h; the top ones
// under the HUD's rows), posted in the game's frame
extern "C" int portSettingsIsOpen(void); // settings_ui.cpp

void overlay() {
  const int pageOpen = portSettingsIsOpen();
  const int corner = portGameplus("collectible_tracker");
  char text[96];
  if (portRuleTracing() && !pageOpen && collectiblesText(text, sizeof(text))) {
    // (tests, $TTYD_RULE_TRACE: the tracker's decision on a map that has Star Pieces or Shine Sprites)
    portRuleTrace("collectible_tracker", corner != 0, "the tracker %s: %s", corner != 0 ? "drawn" : "not drawn", text);
  }
  if (corner == 0 || pageOpen || !collectiblesText(text, sizeof(text))) {
    return;
  }
  // (bigger on a small screen and with Large text: the kit's read scale, port/ui_kit.h; narrowed to the screen past it)
  const float kScale = 0.7f * portUiReadScale(), kPad = 16.f;
  const bool left = corner == 1 || corner == 3;
  portUiPostText("collectibles", left ? -portUiSafeHalfWidth() + kPad : portUiSafeHalfWidth() - kPad,
                 corner <= 2 ? portUiTopClearCorner(left, 8.f * portUiReadScale()) : portUiSafeBottom() + kPad + 24.f * kScale, kScale, 0xFFEB8CFFu,
                 PORT_UI_EDGE | PORT_UI_SQUEEZE | (left ? PORT_UI_LEFT : PORT_UI_RIGHT), portUiSafeHalfWidth() * 2.f - kPad * 2.f,
                 portUiGameTextMade(text)); // (made of translations)
}

struct Register {
  Register() {
    portGameplusDeclare();
    gPortWalkBoostHeld = walkBoostHeld;
    portSettingsAddToggle(kTab, "Badge loadouts",
                          "Store the badges worn as one of four named sets and wear a set again from the list "
                          "under this row, in the field (only when Mario's BP covers it). Kept beside the save, "
                          "not in it.",
                          kPlay, "badge_loadouts", "badge loadout set preset swap bp equip");
    portSettingsSetBelow("badge_loadouts", loadouts); // (the sets: one row with it)
    portSettingsAddToggle(kTab, "Co-op players' own badges",
                          "In co-op on one screen, players 2 to 4 each pick a badge loadout on "
                          "their card, worn by the partner they play. Not online.",
                          kPlay, "coop_own_badges", "coop co-op player 2 partner badge loadout own bp");
    portSettingsAddToggle(kTab, "Storage at every Save Block",
                          "A Save Block also offers to store items and take them out, as the Rogueport shop's "
                          "counter does, before saving.",
                          kPlay, "storage_anywhere", "item storage save block keep stored items");
    portSettingsAddToggle(kTab, "Sprint",
                          "Mario runs faster while the Sprint key or button is held (Left Shift, the right stick "
                          "pressed in; on a touch screen, the Sprint button: a tap runs, a tap again walks).",
                          kPlay, "walk_boost", "walk run speed boost sprint hold walk-speed");
    portSettingsAddSlider(kTab, "Boost speed", "How much faster Mario moves while Sprint is held.", kPlay,
                          "walk_boost_speed", 110, 200, "%d %%", "walk run speed boost sprint");
    portSettingsAddSection(kTab, "Boost key", nullptr, 0, boostKeys, "walk boost key keyboard button controller gamepad");
    static const char* const kTimes[] = {"x1", "x1.5", "x2", "x2.5", "x3"};
    portSettingsAddChoice(kTab, "Coins from battles",
                          "Multiplies the coins each battle pays (after Merlee and Money Money).", kPlay,
                          "coin_multiplier", kTimes, 5, "coin multiplier money battle drop");
    portSettingsAddChoice(kTab, "Star Points from battles",
                          "Multiplies the Star Points each battle gives (still at most 100 at once).", kPlay,
                          "exp_multiplier", kTimes, 5, "exp star points multiplier level");
    static const char* const kCorners[] = {"Off", "Top left", "Top right", "Bottom left", "Bottom right"};
    portSettingsAddChoice(kTab, "Star Piece and Shine Sprite tracker",
                          "How many of this map's Star Pieces and Shine Sprites you've found, in the corner you "
                          "pick.",
                          0, "collectible_tracker", kCorners, 5, "star piece shine sprite tracker collectible missing");
    portSettingsAddSection(kTab, "On this map", "Star Pieces and Shine Sprites found here.", PORT_SETTING_IN_GAME,
                           collectibles, "star piece shine sprite map collectible");
    portSettingsAddToggle(kTab, "Faster text outside battle",
                          "Messages in the field print three times as fast, and their windows open, turn pages and "
                          "close faster (on top of Text speed).",
                          0, "fast_field_text", "text speed fast field dialogue message");
    portSettingsAddToggle(kTab, "Jukebox", "Lists the music heard on this file on the settings page (Tracks, "
                                           "below); pick a track to play it.", 0,
                          "jukebox", "jukebox sound test music bgm track");
    portSettingsAddSection(kTab, "Tracks", nullptr, PORT_SETTING_IN_GAME, jukebox, "jukebox sound test music bgm");
    portSettingsAddToggle(kTab, "Mark duplicates when selling",
                          "When selling, items and badges Mario has more than one of show how many he holds; worn "
                          "badges are never marked.",
                          0, "sell_helper", "sell shop junk spare duplicate item badge");
    portUiAddPoster(overlay); // (a poster: drawn in the game frame; hidden under the settings page)
    portPauseAddForm(&kLoadoutForm);
    portPauseAddForm(&kBoostForm);
    portPauseAddForm(&kMapForm);
    portPauseAddForm(&kTrackForm);
  }
} sRegister;

} // namespace
