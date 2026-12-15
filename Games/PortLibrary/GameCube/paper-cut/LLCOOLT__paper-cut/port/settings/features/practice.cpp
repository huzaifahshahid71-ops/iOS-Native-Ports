// The "Practice" tab's speedrun and practice tools (port/include/port/practice.h,
// port/include/port/practice_tools.h): the timer, its splits and LiveSplit;
// frame advance; the RNG; stats, items and the saved flags; a memory watch.
// The timer and the watch draw in a corner over the game, frame advance has
// F6 (hold / go on) and F7 (one frame).
#include "port/bindings.h"
#include "port/text_scale.h"
#include "port/overlay_place.h"
#include "port/pou.h"
#include "port/practice.h"
#include "port/practice_jump.h"
#include "port/practice_tools.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "../game_look.h"
#include "../settings_ui.h"
#include <SDL3/SDL.h>
#include <aurora/aurora.h>
#include <imgui.h>
#include <algorithm>
#include <cctype>
#include <cfloat>
#include <cstdio>
#include <cstring>
#include <string>

using portui::hint;

extern "C" void portSettingsToggle(void);      // settings_ui.cpp: the full page opened or closed
extern "C" int portSettingsPageIsOpen(void);
namespace {

constexpr const char* kTab = "Practice";
constexpr unsigned kInGame = PORT_SETTING_IN_GAME;

int* sTimer;
int* sFrameKeys;
int* sWatchCorner;
int* sWatchSet[2]; // the watched fields, a bit each
int* sLiveSplitPort;
int* sRngSeed;

int setting(const char* key) {
  const int* v = portSettingsFind(key);
  return v != nullptr ? *v : 0;
}

bool watched(int i) { return i < 62 && (*sWatchSet[i / 31] >> (i % 31) & 1) != 0; }

void setWatched(int i, bool on) {
  if (i >= 62) {
    return;
  }
  if (on) {
    *sWatchSet[i / 31] |= 1 << (i % 31);
  } else {
    *sWatchSet[i / 31] &= ~(1 << (i % 31));
  }
  portSettingsSave();
}

bool contains(const char* hay, const char* needle) {
  if (needle[0] == '\0') {
    return true;
  }
  std::string h = hay, n = needle;
  std::transform(h.begin(), h.end(), h.begin(), [](unsigned char c) { return std::tolower(c); });
  std::transform(n.begin(), n.end(), n.begin(), [](unsigned char c) { return std::tolower(c); });
  return h.find(n) != std::string::npos;
}

// --- over the game --------------------------------------------------------------

// The timer and the watch: the game's edged text (the HUD numbers' look, port/ui_kit.h) in a corner (1-4: TL TR
// BL BR), in the 2D camera's units, the top ones under the HUD's rows. A corner's lines: (text, scale, colour,
// english). Each text is made here (a time, a memory watch's name and value, a format translated here and filled
// in), so it is never looked up to translate again; english, when given, is its English for a release's font that
// can't show the menu language's letters.
struct CornerLine {
  std::string text;
  float scale;
  unsigned rgba;
  std::string english;
};
constexpr float kCornerPad = 16.f;

// the lines' block height (24 units a line at scale 1)
float cornerHeight(const CornerLine* lines, int count) {
  float h = 0.f;
  for (int i = 0; i < count; i++) {
    h += 24.f * lines[i].scale;
  }
  return h;
}

// lines posted in corner, lift units further in from its edge (below at the top, above at the bottom).
// options: the feature whose Options a click or a tap on the lines opens (port/include/port/pou.h), or nullptr
void postCorner(const char* id, int corner, float lift, const CornerLine* lines, int count,
                const char* options = nullptr) {
  const bool left = corner == 1 || corner == 3;
  const float x = left ? -portUiSafeHalfWidth() + kCornerPad : portUiSafeHalfWidth() - kCornerPad;
  float y = corner <= 2 ? portUiTopClearCorner(left, 8.f) - lift : portUiSafeBottom() + kCornerPad + lift + cornerHeight(lines, count);
  const float top = y;
  float widest = 0.f;
  for (int i = 0; i < count; i++) {
    char lineId[32];
    std::snprintf(lineId, sizeof(lineId), "%s%d", id, i);
    if (!lines[i].text.empty()) {
      const char* shown = lines[i].english.empty() ? portUiGameTextMade(lines[i].text.c_str())
                                                   : portUiGameTextOr(lines[i].text.c_str(), lines[i].english.c_str());
      portUiPostText(lineId, x, y, lines[i].scale, lines[i].rgba, PORT_UI_EDGE | (left ? PORT_UI_LEFT : PORT_UI_RIGHT),
                     0.f, shown);
      widest = std::max(widest, portUiMeasure(shown, lines[i].scale));
    }
    y -= 24.f * lines[i].scale;
  }
  if (options != nullptr && widest > 0.f) {
    // (no button of its own: it shows all the time, and the field's buttons stay the field's)
    portPouOffer(options, left ? x : x - widest, top, widest, cornerHeight(lines, count), PORT_POU_NO_BUTTON);
  }
}

constexpr float kTimerBig = 1.f, kTimerSmall = 0.6f, kWatchScale = 0.7f;

// the timer: game time large, the next split (or the last one's time) under it
void drawTimer() {
  char time[32], line[96], lineEn[96];
  const int state = portTimerState();
  portTimerFormat(portTimerGameSeconds(), time, sizeof(time));
  const int next = portSplitNext();
  if (state == PORT_TIMER_IDLE) {
    const char* category = portSplitCategoryName(setting("split_category"));
    std::snprintf(line, sizeof(line), portTr("%s - ready"), portTr(category));
    std::snprintf(lineEn, sizeof(lineEn), "%s - ready", category);
  } else if (next < portSplitCount() && state == PORT_TIMER_RUNNING) {
    std::snprintf(line, sizeof(line), "%d/%d  %s", next + 1, portSplitCount(), portTr(portSplitName(next)));
    std::snprintf(lineEn, sizeof(lineEn), "%d/%d  %s", next + 1, portSplitCount(), portSplitName(next));
  } else if (next > 0) {
    char at[32];
    portTimerFormat(portSplitTime(next - 1), at, sizeof(at));
    std::snprintf(line, sizeof(line), "%s  %s", portTr(portSplitName(next - 1)), at);
    std::snprintf(lineEn, sizeof(lineEn), "%s  %s", portSplitName(next - 1), at);
  } else {
    line[0] = lineEn[0] = '\0';
  }
  char real[64], realEn[48], rt[32];
  const bool loading = portTimerLoading() && setting("timer_load_removal");
  portTimerFormat(portTimerRealSeconds(), rt, sizeof(rt));
  std::snprintf(real, sizeof(real), "RTA %s%s%s", rt, loading ? "  " : "", loading ? portTr("(load)") : "");
  std::snprintf(realEn, sizeof(realEn), "RTA %s%s", rt, loading ? "  (load)" : "");
  const unsigned color = state == PORT_TIMER_DONE      ? 0x78DCFFFFu
                         : state == PORT_TIMER_RUNNING ? 0x8CF08CFFu
                                                       : PORT_UI_WHITE;
  const CornerLine lines[3] = {{time, kTimerBig, color, ""},
                               {real, kTimerSmall, 0xC8C8C8FFu, realEn},
                               {line, kTimerSmall, PORT_UI_WHITE, lineEn}};
  postCorner("ptimer", *sTimer, 0.f, lines, 3, "timer"); // (a click or a tap on the timer: its Options)
}

void drawWatch() {
  CornerLine lines[62];
  int count = 0;
  char value[96];
  for (int i = 0; i < portWatchCount() && count < 62; i++) {
    if (watched(i)) {
      portWatchRead(i, value, sizeof(value));
      lines[count++] = {std::string(portWatchName(i)) + "  " + value, kWatchScale, PORT_UI_WHITE, ""};
    }
  }
  if (count == 0) {
    return;
  }
  // below (or above) the timer when they share the corner
  const float lift = *sTimer == *sWatchCorner ? 24.f * (kTimerBig + 2.f * kTimerSmall) + 8.f : 0.f;
  postCorner("pwatch", *sWatchCorner, lift, lines, count);
}

// an achievement earned: a notice at the top with its icon (the game's, achievements.cpp), opening with the sound;
// "Achievement" on its blue title tab over the name (the game's list window, in a battle too)
void drawToast() {
  double age = 0.0;
  const int i = portAchievementToast(&age);
  if (i < 0) {
    return;
  }
  // (each line the game's form of its own English: the two translated and joined were looked up again as one
  // text, missed, and the tests' text check listed the shown German toast as left in English, lan_find_look_de)
  std::string text = portUiGameText("Achievement");
  text += '\n';
  text += portUiGameText(portAchievementName(i));
  const int icon = portAchievementSecret(i) && portAchievementEarned(i) == nullptr ? -1 : portAchievementIcon(i);
  char id[24];
  std::snprintf(id, sizeof(id), "achieve%d", i); // (each its own window: the next opens with its sound)
  // its Options (port/include/port/pou.h): a click or a tap on the pop-up (where it stood last frame), and the
  // Options button while Mario has his controls in the field (never a battle's button): the prompt under the name
  float box[4] = {0.f, 0.f, 0.f, 0.f}; // (left, bottom, right, top)
  const bool drawn = portUiNoticeRect(id, box) != 0;
  if (portPouOffer("achievements", box[0], box[3], drawn ? box[2] - box[0] : 0.f, drawn ? box[3] - box[1] : 0.f,
                   PORT_POU_IN_FIELD)) {
    text += '\n';
    text += portPouPrompt();
  }
  portUiPostNoticeIcon(id, PORT_UI_AT_TOP, PORT_UI_SOUND | PORT_UI_TITLED, icon, text.c_str());
}

// the timer, the watch and the toast, posted in the game's frame (port/ui_kit.h)
void poster() {
  if (sTimer == nullptr || sWatchCorner == nullptr) {
    return;
  }
  if (*sTimer != 0) {
    drawTimer();
  }
  if (*sWatchCorner != 0 && portPracticeInGame()) {
    drawWatch();
  }
  drawToast();
}

// frame advance's hint: the kit's low notice over the held frame (port/ui_kit.h portUiAddHeldPoster: no game
// frame runs while held, so it is drawn in the hold's own pass). It was ImGui with the game's textures.
void heldPoster() {
  if (portFrameAdvanceHeld() == 1) { // (not under a feature's own hold: PORT_FRAME_HOLD_FEATURE)
    // the keys as bound (Controls > Bindings); the format translated, never the made text looked up again
    portUiPostNotice("frame-advance", PORT_UI_AT_BOTTOM, 0,
                     portUiGameFormat("Frame advance: %s one frame, %s go on", portBindingsKeyName(PORT_BIND_FRAME_STEP),
                                      portBindingsKeyName(PORT_BIND_FRAME_HOLD)));
  }
}


// frame advance's bindings (Controls > Bindings; F6 and F7), with it on
int frameHold(int, int repeat) {
  if (sFrameKeys == nullptr || !*sFrameKeys || !portPracticeInGame()) {
    return 0;
  }
  if (!repeat) {
    portFrameAdvanceHold(!portFrameAdvanceHeld());
  }
  return 1;
}

int frameStep(int, int) { // held: a frame per key repeat
  if (sFrameKeys == nullptr || !*sFrameKeys || !portPracticeInGame()) {
    return 0;
  }
  portFrameAdvanceStep();
  return 1;
}

// --- the page's sections --------------------------------------------------------

void runSection(int) {
  const int state = portTimerState();
  if (ImGui::Button(portTrLabel(state == PORT_TIMER_IDLE ? "Start##timer" : "Restart##timer"))) {
    portTimerStart();
  }
  ImGui::SameLine();
  ImGui::BeginDisabled(state != PORT_TIMER_RUNNING);
  if (ImGui::Button(portTrLabel("Split"))) {
    portTimerSplit();
  }
  ImGui::EndDisabled();
  ImGui::SameLine();
  ImGui::BeginDisabled(state == PORT_TIMER_IDLE);
  if (ImGui::Button(portTrLabel("Reset"))) {
    portTimerReset();
  }
  ImGui::EndDisabled();
  ImGui::SameLine();
  char game[32], real[32];
  portTimerFormat(portTimerGameSeconds(), game, sizeof(game));
  portTimerFormat(portTimerRealSeconds(), real, sizeof(real));
  ImGui::Text(portTr("Game %s   Real %s"), game, real);
  // a scrolled list past 10 splits
  const bool scroll = portSplitCount() > 10;
  if (ImGui::BeginTable("splits", 2, ImGuiTableFlags_RowBg | (scroll ? ImGuiTableFlags_ScrollY : 0),
                        ImVec2(0.f, scroll ? ImGui::GetFrameHeightWithSpacing() * 10 : 0.f))) {
    for (int i = 0; i < portSplitCount(); i++) {
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      if (i == portSplitNext() && state == PORT_TIMER_RUNNING) {
        ImGui::TextColored(ImVec4(0.55f, 0.95f, 0.55f, 1.f), "%s", portSplitName(i));
      } else {
        ImGui::TextUnformatted(portSplitName(i));
      }
      ImGui::TableNextColumn();
      if (portSplitTime(i) >= 0.0) {
        char at[32];
        portTimerFormat(portSplitTime(i), at, sizeof(at));
        ImGui::TextUnformatted(at);
      } else {
        ImGui::TextDisabled("-");
      }
    }
    ImGui::EndTable();
  }
  if (portSplitCount() == 0) {
    hint(setting("split_category") == 2
                            ? "No splits.txt in the user folder yet (a line each: a story value or STORY_ name, "
                              "then the split's name)."
                            : "Splits are added as the story moves.");
  }
  if (setting("split_category") == 2 && ImGui::Button(portTrLabel("Read splits.txt again"))) {
    portSplitsReload();
  }
  // LiveSplit's splits file (splits_lss_pc.c): read again when the timer's state changes
  if (setting("split_category") != 1 && portSplitCount() > 0) {
    static int sLastState = -1, sLastCategory = -1;
    static double sBest = -1.0;
    if (state != sLastState || setting("split_category") != sLastCategory) {
      sLastState = state;
      sLastCategory = setting("split_category");
      sBest = portSplitsBest();
    }
    if (sBest >= 0.0) {
      char best[32];
      portTimerFormat(sBest, best, sizeof(best));
      ImGui::Text(portTr("Personal best: %s"), best);
    }
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped(portTr("Each attempt is kept for LiveSplit (Open Splits): %s"), portSplitsFilePath());
    ImGui::PopStyleColor();
  }
}

void liveSplitSection(int) {
  ImGui::TextUnformatted(portLiveSplitStatus());
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 7.f);
  if (ImGui::InputInt(portTrLabel("Port"), sLiveSplitPort, 0, 0)) {
    *sLiveSplitPort = std::clamp(*sLiveSplitPort, 1, 65535);
    portSettingsSave();
  }
  hint("In LiveSplit: Edit Layout, add Control > LiveSplit Server, then right-click > Control > "
                      "Start Server. Compare against Game Time for load removal.");
}

void frameSection(int) {
  if (portStateSyncSharedBattle() && !portFrameAdvanceHeld()) { // (practice_pc.c's portFrameAdvanceWait)
    ImGui::TextDisabled("%s", portTr("Not in a shared battle: the other games can't wait."));
    return;
  }
  if (!portFrameAdvanceHeld()) {
    if (ImGui::Button(portTrLabel("Hold the game"))) {
      portFrameAdvanceHold(1);
    }
  } else {
    if (ImGui::Button(portTrLabel("One frame"))) {
      portFrameAdvanceStep();
    }
    portui::sameLineOrButton(portTrLabel("Ten frames"));
    if (ImGui::Button(portTrLabel("Ten frames"))) {
      for (int i = 0; i < 10; i++) {
        portFrameAdvanceStep();
      }
    }
    portui::sameLineOrButton(portTrLabel("Go on"));
    if (ImGui::Button(portTrLabel("Go on"))) {
      portFrameAdvanceHold(0);
    }
  }
}

void rngSection(int) {
  if (const char* why = portPracticeEditRefusal()) { // online, a replay: no edits (port/include/port/practice_tools.h)
    ImGui::TextDisabled("%s", portTr(why));
    return;
  }
  ImGui::Text(portTr("rand() state: %u (0x%08X)"), portPracticeRand(), portPracticeRand());
  static int sSet = 1;
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 9.f);
  ImGui::InputInt("##seed", &sSet, 0, 0);
  portui::sameLineOrButton(portTrLabel("Set now"));
  if (ImGui::Button(portTrLabel("Set now"))) {
    portPracticeSetRand(static_cast<unsigned>(sSet));
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 9.f);
  if (ImGui::InputInt(portTrLabel("Fixed seed"), sRngSeed, 0, 0)) {
    *sRngSeed = std::max(*sRngSeed, 0);
    portSettingsSave();
  }
}

void statsSection(int) {
  if (const char* why = portPracticeEditRefusal()) { // online, a replay: no edits (port/include/port/practice_tools.h)
    ImGui::TextDisabled("%s", portTr(why));
    return;
  }
  static const char* const kNames[PORT_STAT_COUNT] = {"Coins", "HP", "Max HP (base)", "FP", "Max FP (base)",
                                                      "BP", "Star Power", "Max Star Power", "Level",
                                                      "Star Points", "Star Pieces", "Shine Sprites", "Pianta tokens"};
  for (int i = 0; i < PORT_STAT_COUNT; i++) {
    int v = portPracticeStat(i);
    ImGui::PushID(i);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 7.f);
    if (ImGui::InputInt(kNames[i], &v, 1, 10, ImGuiInputTextFlags_EnterReturnsTrue) ||
        (ImGui::IsItemDeactivatedAfterEdit())) {
      portPracticeSetStat(i, std::clamp(v, 0, i == PORT_STAT_PIANTA_TOKENS ? 99999 : 9999));
    }
    ImGui::PopID();
    if (i % 2 == 0 && i + 1 < PORT_STAT_COUNT) {
      ImGui::SameLine(ImGui::GetFontSize() * 16.f);
    }
  }
}

void itemsSection(int) {
  if (const char* why = portPracticeEditRefusal()) { // online, a replay: no edits (port/include/port/practice_tools.h)
    ImGui::TextDisabled("%s", portTr(why));
    return;
  }
  static int sKind;
  static int sItem = -1;
  const char* const kKinds[] = {portTr("Items"), portTr("Badges"), portTr("Key items")};
  char name[96];
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 7.f);
  if (ImGui::Combo("##kind", &sKind, kKinds, 3)) {
    sItem = -1;
  }
  ImGui::SameLine();
  const int first = portPracticeItemFirst(sKind), end = portPracticeItemEnd(sKind);
  if (sItem < first || sItem >= end || !portPracticeItemListed(sItem)) {
    sItem = first;
    while (sItem < end - 1 && !portPracticeItemListed(sItem)) {
      sItem++; // (the first real one: the table's unused "Invalid Item" entries are left out)
    }
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.f);
  if (ImGui::BeginCombo("##item", portPracticeItemName(sItem, name, sizeof(name)))) {
    for (int id = first; id < end; id++) {
      if (!portPracticeItemListed(id)) {
        continue; // (unused entries: "Invalid Item")
      }
      ImGui::PushID(id);
      if (ImGui::Selectable(portPracticeItemName(id, name, sizeof(name)), id == sItem)) {
        sItem = id;
      }
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  ImGui::SameLine();
  static bool sFull;
  if (ImGui::Button(portTrLabel("Give"))) {
    sFull = !portPracticeGiveItem(sItem);
  }
  if (sFull) {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr("No room"));
  }
  ImGui::TextDisabled("%s", portTr("Held items (click to drop):"));
  for (int i = 0; i < 20; i++) {
    const int id = portPracticeHeldItem(i);
    if (id == 0) {
      continue;
    }
    ImGui::PushID(100 + i);
    if (ImGui::SmallButton(portPracticeItemName(id, name, sizeof(name)))) {
      portPracticeRemoveItem(id);
    }
    ImGui::PopID();
    ImGui::SameLine();
    if (ImGui::GetContentRegionAvail().x < ImGui::GetFontSize() * 8.f) {
      ImGui::NewLine();
    }
  }
  ImGui::NewLine();
}

void flagsSection(int) {
  if (const char* why = portPracticeEditRefusal()) { // online, a replay: no edits (port/include/port/practice_tools.h)
    ImGui::TextDisabled("%s", portTr(why));
    return;
  }
  static char sFilter[64];
  static int sWhich; // 0 GSWF, 1 GSW, 2 story
  ImGui::RadioButton(portTrLabel("Flags (GSWF)"), &sWhich, 0);
  ImGui::SameLine();
  ImGui::RadioButton(portTrLabel("Words (GSW)"), &sWhich, 1);
  ImGui::SameLine();
  ImGui::RadioButton(portTrLabel("Story (GSW 0)"), &sWhich, 2);
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  ImGui::InputTextWithHint("##filter", "name, comment or number", sFilter, sizeof(sFilter));
  static int sIndex;
  ImGui::SameLine();
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 6.f);
  ImGui::InputInt("##index", &sIndex, 0, 0);
  ImGui::SameLine();
  // any index, named or not
  if (sWhich == 0) {
    bool on = portPracticeGswf(sIndex) != 0;
    if (ImGui::Checkbox(portTrLabel("by number"), &on)) {
      portPracticeSetGswf(sIndex, on);
    }
  } else {
    int v = sWhich == 2 ? portPracticeGsw(0) : portPracticeGsw(sIndex);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 6.f);
    if (ImGui::InputInt(portTrLabel("by number"), &v, 0, 0, ImGuiInputTextFlags_EnterReturnsTrue)) {
      portPracticeSetGsw(sWhich == 2 ? 0 : sIndex, v);
    }
  }
  const PortNamedValue* rows = sWhich == 0 ? portGswfNames : sWhich == 1 ? portGswNames : portStoryNames;
  const int count = sWhich == 0 ? portGswfNamesCount : sWhich == 1 ? portGswNamesCount : portStoryNamesCount;
  static int sMatches[2048];
  int n = 0;
  for (int i = 0; i < count && n < 2048; i++) {
    char num[16];
    std::snprintf(num, sizeof(num), "%d", rows[i].value);
    if (contains(rows[i].name, sFilter) || contains(rows[i].note, sFilter) || std::strcmp(num, sFilter) == 0) {
      sMatches[n++] = i;
    }
  }
  const int story = portPracticeGsw(0);
  if (sWhich == 2) {
    const PortNamedValue* now = portStoryName(story);
    ImGui::Text(portTr("Now %d: %s"), story, now != nullptr ? now->name : "");
  }
  if (ImGui::BeginTable("flags", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingFixedFit,
                        ImVec2(0.f, ImGui::GetTextLineHeightWithSpacing() * 14))) {
    ImGuiListClipper clip;
    clip.Begin(n);
    while (clip.Step()) {
      for (int k = clip.DisplayStart; k < clip.DisplayEnd; k++) {
        const PortNamedValue& r = rows[sMatches[k]];
        ImGui::PushID(k);
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        if (sWhich == 0) {
          bool on = portPracticeGswf(r.value) != 0;
          if (ImGui::Checkbox("##on", &on)) {
            portPracticeSetGswf(r.value, on);
          }
        } else if (sWhich == 1) {
          int v = portPracticeGsw(r.value);
          ImGui::SetNextItemWidth(ImGui::GetFontSize() * 4.f);
          if (ImGui::InputInt("##v", &v, 0, 0, ImGuiInputTextFlags_EnterReturnsTrue)) {
            portPracticeSetGsw(r.value, v);
          }
        } else if (ImGui::SmallButton(portTrLabel(r.value == story ? "now##set" : "set##set"))) {
          portPracticeSetGsw(0, r.value);
        }
        ImGui::TableNextColumn();
        ImGui::Text("%d", r.value);
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(r.name);
        if (r.note[0] != '\0' && ImGui::IsItemHovered()) {
          ImGui::SetTooltip("%s", r.note);
        }
        ImGui::PopID();
      }
    }
    ImGui::EndTable();
  }
  hint("Names from the decomp (include/evt/evt_story.h); hover one for its comment.");
}

// a point of the story, as a real file has it there (port/include/port/practice_jump.h): asked in the game's
// own window first, once this page is closed
void jumpSection(int) {
  if (const char* why = portPracticeEditRefusal()) { // online, a replay: no edits (port/include/port/practice_tools.h)
    ImGui::TextDisabled("%s", portTr(why));
    return;
  }
  static int sPoint = PORT_JUMP_CHAPTER1;
  static const char* sMessage = "";
  auto name = [](int point) -> const char* {
    const int chapter = portPracticeJumpChapter(point);
    return chapter > 0 ? portTrf("Start of Chapter %d", chapter) : portTr(portPracticeJumpName(point));
  };
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 16.f);
  if (ImGui::BeginCombo("##jumpch", name(sPoint))) {
    for (int i = 0; i < PORT_JUMP_COUNT; i++) {
      ImGui::PushID(i);
      if (ImGui::Selectable(name(i), i == sPoint)) {
        sPoint = i;
        sMessage = "";
      }
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  ImGui::SameLine();
  const char* why = portPracticeJumpRefusal();
  ImGui::BeginDisabled(why != nullptr);
  if (ImGui::Button(portTrLabel("Jump there##jumpch"))) {
    sMessage = "";
    if (portPracticeJumpAsk(sPoint, &why)) {
      if (portSettingsPageIsOpen()) {
        portSettingsToggle(); // (closed: the game asks in its own window)
      }
    } else {
      sMessage = why;
    }
  }
  ImGui::EndDisabled();
  if (why != nullptr || sMessage[0] != '\0') {
    ImGui::TextDisabled("%s", portPracticeRefusalShown(why != nullptr ? why : sMessage)); // (a mode's by name)
  }
}

void watchSection(int) {
  static char sFilter[48];
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  ImGui::InputTextWithHint("##watchfilter", "mario.position, pouch.coins...", sFilter, sizeof(sFilter));
  if (ImGui::BeginTable("watch", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY,
                        ImVec2(0.f, ImGui::GetTextLineHeightWithSpacing() * 10))) {
    char value[96];
    for (int i = 0; i < portWatchCount(); i++) {
      if (!contains(portWatchName(i), sFilter)) {
        continue;
      }
      ImGui::PushID(i);
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      bool on = watched(i);
      if (ImGui::Checkbox(portWatchName(i), &on)) {
        setWatched(i, on);
      }
      ImGui::TableNextColumn();
      portWatchRead(i, value, sizeof(value));
      ImGui::TextUnformatted(value);
      ImGui::PopID();
    }
    ImGui::EndTable();
  }
  if (*sWatchCorner == 0) {
    hint("Choose a corner above to keep the ticked ones on screen.");
  }
}

struct Register {
  Register() {
    portPracticeDeclare();
    sTimer = portSettingsFind("speedrun_timer");
    sFrameKeys = portSettingsFind("frame_advance");
    sWatchCorner = portSettingsFind("memory_watch");
    sLiveSplitPort = portSettingsFind("livesplit_port");
    sRngSeed = portSettingsFind("rng_seed");
    sWatchSet[0] = portSettingsDeclare("memory_watch_set", 0, 0, 0x7FFFFFFF);
    sWatchSet[1] = portSettingsDeclare("memory_watch_set2", 0, 0, 0x7FFFFFFF);
    portUiAddPoster(poster);
    portUiAddHeldPoster(heldPoster); // (frame advance's hint, over the held frame)
    portBindingsSetHandler(PORT_BIND_FRAME_HOLD, frameHold);
    portBindingsSetHandler(PORT_BIND_FRAME_STEP, frameStep);

    static const char* const kCorners[] = {"Off", "Top left", "Top right", "Bottom left", "Bottom right"};
    portSettingsAddChoice(kTab, "Speedrun timer",
                          "Game time (in frames) and real time in a corner.", 0,
                          "speedrun_timer", kCorners, 5, "speedrun timer igt rta splits clock");
    portSettingsAddToggle(kTab, "Load removal",
                          "The timer and LiveSplit stop while a map or battle loads.", 0,
                          "timer_load_removal", "speedrun timer load removal igt loadless");
    portSettingsAddToggle(kTab, "Start with a new file", "The timer starts with a new file and resets at the title.", 0,
                          "timer_autostart", "speedrun timer autostart start reset");
    static const char* sCategories[8];
    for (int i = 0; i < portSplitCategoryCount() && i < 8; i++) {
      sCategories[i] = portSplitCategoryName(i);
    }
    portSettingsAddChoice(kTab, "Splits",
                          "When to split: Any% at the end of each chapter; every step of the story; or the user "
                          "folder's splits.txt.",
                          0, "split_category", sCategories, portSplitCategoryCount(),
                          "speedrun splits category any% autosplit");
    portSettingsAddSection(kTab, "Run", nullptr, 0, runSection, "speedrun timer start split reset");
    portSettingsAddToggle(kTab, "LiveSplit",
                          "Sends the timer's start, splits, resets and game time to LiveSplit Server on this "
                          "computer.",
                          0, "livesplit", "livesplit server autosplitter speedrun");
    portSettingsAddSection(kTab, "LiveSplit connection", nullptr, 0, liveSplitSection, "livesplit server port");
    portSettingsAddToggle(kTab, "Frame advance keys", "{FRAMEHOLD} holds the game (and lets it go on), {FRAMESTEP} moves one frame.",
                          kInGame, "frame_advance", "frame advance step pause tas");
    portSettingsAddSection(kTab, "Frame advance", nullptr, kInGame, frameSection, "frame advance step pause");
    portSettingsAddToggle(kTab, "Fixed RNG", "The game's random numbers start from a fixed seed (RNG, "
                                             "below) at each room and battle, so a room plays out the same way each "
                                             "try.",
                          PORT_SETTING_CHANGES_PLAY | kInGame, "rng_fixed", "rng random seed luck");
    portSettingsAddSection(kTab, "RNG", nullptr, kInGame, rngSection, "rng random seed rand luck");
    portSettingsAddSection(kTab, "Stats", "Changes count as practice: no achievements until a file is loaded.",
                           kInGame, statsSection, "coins hp fp bp level star points pieces shine pianta tokens edit cheat");
    portSettingsAddSection(kTab, "Items", nullptr, kInGame, itemsSection, "items badges key items give edit cheat");
    portSettingsAddSection(kTab, "Story and flags",
                           "The story's progress and what has happened so far, to read or change.", kInGame,
                           flagsSection, "gsw gswfflags story progress edit sequence");
    portSettingsAddSection(kTab, "Jump to chapter",
                           "The story, partners, level, gear, badges, Star Powers and key items a file has at that "
                           "point, and Mario in its first room. The game asks first; nothing is saved until you "
                           "save. Changes count as practice: no achievements until a file is loaded.",
                           kInGame, jumpSection,
                           "jump chapter story progress prologue shadow queen postgame skip test start");
    portSettingsAddChoice(kTab, "Memory watch corner", "The fields ticked in Memory watch, on screen.",
                          kInGame, "memory_watch", kCorners, 5, "memory watch ram display position speed");
    portSettingsAddSection(kTab, "Memory watch", nullptr, kInGame, watchSection,
                           "memory watch ram mario party pouch position speed");
  }
} sRegister;

} // namespace
