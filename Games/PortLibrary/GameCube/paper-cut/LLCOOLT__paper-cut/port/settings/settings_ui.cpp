// The settings page (Aurora backend), drawn with Dear ImGui over the game.
//
// Opens with F1, a controller's Back/Select, or a three-finger tap; Escape,
// B or the same again closes it. F11 toggles fullscreen at any time. While it
// is open the game gets no input (PADBlockInput) and keeps running, as in
// Dusklight (the Twilight Princess port on Aurora), whose menu this follows.
// Every change applies at once and is written to settings.txt
// (port/src/aurora/settings_aurora.c).

#include "port/menu_buttons.h"
#include "port/menu_tap.h"
extern "C" void portBindingsPageEvent(const void* sdlEvent); // features/bindings.cpp
#include "port/settings.h"
#include "port/labs.h"
#include "port/mode_tags.h"
#include "port/offscreen.h"
#include "port/tr.h"
#include "port/resume.h"
#include "port/restart.h"
#include "port/soft_crash.h"
#include "port/save_files.h"
#include "port/changed_settings.h"
#include "port/try_changes.h"
#include "settings_ui.h"
extern "C" void portSettingsToggle(void); // (below: the page opened or closed; a row's Try it closes it)
#include "mod_browse.h"
#include "launcher_look.h"
#include "launcher_style.h"
#include "button_glyphs.h"
#include "port/speed.h"
#include "port/touch_overlay.h"
#include "port/savestate.h"
#include "port/turn_replay.h"
#include "port/ui_kit.h"
#include "port/cloud.h"
#include "port/mods.h"
#include "port/replay.h"
#include "port/romfont_pc.h"
#include "port/layout.h"
#include "port/your_games.h"
#include "port/overlay_place.h"
#include "port/bindings.h"
#include "port/pad_keyboard.h"
#include "port/menu_typing.h"
#include "port/ui_click.h"
#include "port/pou.h"
#include "port/text_scale.h"
#include "../archipelago/ttyd_ap.h"
#include "../archipelago/ap_yaml.h"

#include <SDL3/SDL.h>
#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h> // VIGetRetraceCount: the shape cues' zone, said this frame
#include <imgui.h>
#include <imgui_internal.h> // CurrentItemFlags (portui::button); ImHashStr, OpenPopupEx ($TTYD_SETTINGS_COMBO_OPEN)

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <cfloat>
#include <cmath>
#include <ctime>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
#if defined(__APPLE__)
#include <TargetConditionals.h>
#include <CoreFoundation/CoreFoundation.h>
#endif

extern "C" {
#include "port/widescreen.h"
void portIosHapticTap(void);    // port/ios/ios_app.m
extern int gPortAcCueState;     // port/src/common/ac_cue_pc.c
extern int gPortAcCueLead;
extern int gPortAcZone;
extern unsigned gPortAcZoneAt;
extern int gPortAcCueShape;
extern int gPortAcCueOnGameA;
extern unsigned gPortAcCueBattle;
int portAcCueIcon(int which); // port/ac_cue.h: 0 the Star Power sparkle, 1 the battle menu's Defend shield

void portShotRequestUser(void); // port/src/aurora/shot_aurora.c
const char* portShotStatus(void);
void portShotRequest(const char* name);
// port/src/common/warp_pc.c
void portWarpRequestSave(const char* path);
const char* portWarpStatus(void);
}

void portui::hint(const char* text) {
  portui::hintText(portTr(text));
}

void portui::hintText(const char* text) {
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", text);
  ImGui::PopStyleColor();
}

std::string portui::pageLabel(const char* label) {
  const char* idPart = std::strstr(label, "##");
  const size_t shownLen = idPart != nullptr ? static_cast<size_t>(idPart - label) : std::strlen(label);
  if (shownLen < 3 || std::strstr(label, "###") != nullptr) {
    return std::string();
  }
  if (std::strncmp(label + shownLen - 3, "...", 3) != 0 && std::strncmp(label + shownLen - 3, "\xE2\x80\xA6", 3) != 0) {
    return std::string();
  }
  std::string shown(label, shownLen - 3);
  while (!shown.empty() && shown.back() == ' ') {
    shown.pop_back();
  }
  shown += "  ##";
  shown += idPart != nullptr ? idPart + 2 : label;
  return shown;
}

void portui::pageChevronInk(unsigned col, float scale) {
  const ImVec2 a = ImGui::GetItemRectMin();
  const ImVec2 b = ImGui::GetItemRectMax();
  const float h = std::max(3.f * scale, (b.y - a.y) * 0.17f);
  const float cx = b.x - 12.f * scale - h * 0.5f;
  const float cy = (a.y + b.y) * 0.5f;
  const ImVec2 pts[3] = {ImVec2(cx - h * 0.5f, cy - h), ImVec2(cx + h * 0.5f, cy), ImVec2(cx - h * 0.5f, cy + h)};
  ImGui::GetWindowDrawList()->AddPolyline(pts, 3, col, ImDrawFlags_None, std::max(1.8f, 2.4f * scale));
}

void portui::pageChevron() {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const ImVec2 a = ImGui::GetItemRectMin();
  const ImVec2 b = ImGui::GetItemRectMax();
  const float h = std::max(3.f, (b.y - a.y) * 0.2f);
  const float cx = b.x - std::max(4.f, ImGui::GetStyle().FramePadding.x * 0.8f) - h * 0.5f;
  const float cy = (a.y + b.y) * 0.5f;
  const ImVec2 pts[3] = {ImVec2(cx - h * 0.5f, cy - h), ImVec2(cx + h * 0.5f, cy), ImVec2(cx - h * 0.5f, cy + h)};
  dl->AddPolyline(pts, 3, ImGui::GetColorU32(ImGuiCol_Text), ImDrawFlags_None, std::max(1.5f, ImGui::GetFontSize() * 0.1f));
}

bool portui::button(const char* label, bool small) {
  // a label ending in "..." opens another page, panel or window: drawn without the dots and with a chevron at its
  // right end (the label's id and a test's click name stay the original's)
  const std::string shown = portui::pageLabel(label);
  bool clicked;
  if (!shown.empty()) {
    clicked = small ? ImGui::SmallButton(shown.c_str()) : ImGui::Button(shown.c_str());
    portui::pageChevron();
  } else {
    clicked = small ? ImGui::SmallButton(label) : ImGui::Button(label);
  }
  // (a test's queued click: never a disabled button's, as a real click can't press one)
  return clicked || ((GImGui->CurrentItemFlags & ImGuiItemFlags_Disabled) == 0 && portUiClickTake(label));
}

void portui::sameLineOr(float width) {
  // (the room left on the row after the last control, as SameLine would place the next)
  const ImGuiStyle& style = ImGui::GetStyle();
  const float right = ImGui::GetItemRectMax().x + style.ItemSpacing.x + width;
  const float edge = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x;
  if (right <= edge) {
    ImGui::SameLine();
  }
}

void portui::sameLineOrButton(const char* label) {
  const char* end = std::strstr(label, "##"); // (what's shown: the label before its id)
  sameLineOr(ImGui::CalcTextSize(label, end).x + ImGui::GetStyle().FramePadding.x * 2.f);
}

void portui::sameLineOrSmallButton(const char* label) {
  // (a small button: no vertical padding, the same across)
  sameLineOrButton(label);
}

// the content y of the section heading drawn last (portSettingsAddSection): a test's press scrolls the heading of its
// button's section to the top, so what it answers is seen under its own heading
static float sSectionHeadY = -1.f;
// tests: the button $TTYD_SETTINGS_PRESS names was drawn at least once (portui::testPress)
static bool sPressSeen = false;
// the content y of the search results' tab name drawn last ("Enhancements > Field"): taken with a section right
// under it, so the press's view starts at the tab's name, not under it with the name cut
static float sTabHeadY = -1.f;
// every heading drawn so far this frame (sections', tabs', portui::heading's), content y: where the page's end keeps
// a section's own heading from the top, the press's view starts at the nearest heading above it that can be
static std::vector<float> sHeads;
static int sHeadsFrame = -1;

static void noteHead(float y) {
  if (sHeadsFrame != ImGui::GetFrameCount()) {
    sHeadsFrame = ImGui::GetFrameCount();
    sHeads.clear();
  }
  sHeads.push_back(y);
}

// A dotted rule from x0 to x1 at y, as the launcher's Play page draws between its parts (one rule style on every page)
static void dottedRule(ImDrawList* dl, float x0, float x1, float y, ImU32 col) {
  const float scale = ImGui::GetFontSize() / 18.f;
  const float step = 9.f * scale, dot = 4.5f * scale, thick = std::max(1.f, 1.6f * scale);
  // (only the part in sight: a window still sizing itself can report a width near FLT_MAX, which would never end)
  const ImVec4 clip = dl->_CmdHeader.ClipRect;
  x0 = std::max(x0, clip.x - step);
  x1 = std::min(x1, clip.z);
  if (!(step > 0.f) || !(x1 - x0 < 100000.f)) {
    return;
  }
  for (float x = x0; x < x1; x += step) {
    dl->AddLine(ImVec2(x, y), ImVec2(std::min(x + dot, x1), y), col, thick);
  }
}

// ImGui::SeparatorText(Ex)'s heading (its name where SeparatorTextEx puts it, extraW left free after the name for the
// caller's chips) with dotted rules either side of the name in place of its solid lines
static void dottedSeparatorText(const char* label, float extraW = 0.f) {
  const ImGuiStyle& st = ImGui::GetStyle();
  const ImVec2 at = ImGui::GetCursorScreenPos();
  const float width = ImGui::GetContentRegionAvail().x;
  const ImVec2 nameSize = ImGui::CalcTextSize(label, nullptr, true);
  const float h = std::max(nameSize.y + st.SeparatorTextPadding.y * 2.f, st.SeparatorTextBorderSize);
  const float availW = std::max(0.f, width - st.SeparatorTextPadding.x * 2.f);
  const float textX = at.x + st.SeparatorTextPadding.x + std::max(0.f, (availW - nameSize.x - extraW) * st.SeparatorTextAlign.x);
  const float textY = at.y + std::floor((h - nameSize.y) * st.SeparatorTextAlign.y + 0.99999f);
  ImGui::Dummy(ImVec2(width, h));
  ImDrawList* dl = ImGui::GetWindowDrawList();
  dl->AddText(ImVec2(textX, textY), ImGui::GetColorU32(ImGuiCol_Text), label, ImGui::FindRenderedTextEnd(label));
  const float lineY = at.y + std::floor(h * 0.5f);
  const ImU32 col = ImGui::GetColorU32(ImGuiCol_Separator);
  if (textX - st.SeparatorTextPadding.x > at.x) {
    dottedRule(dl, at.x, textX - st.SeparatorTextPadding.x, lineY, col);
  }
  dottedRule(dl, textX + nameSize.x + extraW + st.SeparatorTextPadding.x, at.x + width, lineY, col);
}

void portui::heading(const char* label) {
  noteHead(ImGui::GetCursorPosY());
  dottedSeparatorText(label);
}

void portui::dottedHeading(const char* label) {
  dottedSeparatorText(label);
}

static void pressRoom() {}
static bool sCoverList; // testPress: the list covered this frame (scrollFade draws it) // (no room added after the last row: the view is chosen in testPress)

// a scrolled list's edges (the search results, a tab's rows): where more lies past an edge, the paper fades over
// the last line there, so a line the edge cuts reads as more to scroll to, not as text sliced in half
static void scrollFade() {
  ImGuiWindow* w = ImGui::GetCurrentWindow();
  if (sCoverList) {
    // (a test's press still choosing its view: the list under plain paper this frame, testPress)
    sCoverList = false;
    ImGui::GetWindowDrawList()->AddRectFilled(w->InnerClipRect.Min, w->InnerClipRect.Max, kPaper);
    return;
  }
  const float y = ImGui::GetScrollY(), max = ImGui::GetScrollMaxY();
  const float h = ImGui::GetFontSize() * 1.6f;
  const float x0 = w->InnerClipRect.Min.x, x1 = w->InnerClipRect.Max.x; // (not over the scrollbar)
  const ImU32 solid = kPaper, clear = kPaper & ~IM_COL32_A_MASK;
  ImDrawList* dl = ImGui::GetWindowDrawList();
  if (max - y > 1.f) {
    const float b = w->InnerClipRect.Max.y;
    dl->AddRectFilledMultiColor(ImVec2(x0, b - h), ImVec2(x1, b), clear, clear, solid, solid);
  }
  if (y > 1.f) {
    const float t = w->InnerClipRect.Min.y;
    dl->AddRectFilledMultiColor(ImVec2(x0, t), ImVec2(x1, t + h * 0.6f), solid, solid, clear, clear);
  }
}

// a script's row asked for out of view (notePlace) or the wheel turned: the view testPress keeps is let go for a
// while (two seconds), as a player's own scroll. It was put back every frame, so a row above the pressed button
// never came into view (grad_dev_tools_in_mouse's Developer view at 4:3, _size_phone_port's on an upright phone)
static int sKeptViewLetGoUntil = -1; // (ImGui's frame count)

bool portui::testPress(const char* id) {
  // $TTYD_SETTINGS_PRESS=<id>[:<frames>]: that button taken as clicked once, after it was drawn <frames> times
  // (default 60: a capture of the page first)
  static const char* sWant = SDL_getenv("TTYD_SETTINGS_PRESS");
  static int sDrawn;
  static bool sDone;
  if (sWant == nullptr) {
    return false;
  }
  const char* colon = std::strchr(sWant, ':');
  const size_t len = colon != nullptr ? static_cast<size_t>(colon - sWant) : std::strlen(sWant);
  if (std::strlen(id) != len || std::strncmp(id, sWant, len) != 0) {
    return false;
  }
  sPressSeen = true; // (drawn: the page stops looking for it on its other pages, portSettingsTabs)
  // (the button in sight before and after its press, wherever the page's scroll was: its section's heading at the
  // top when the button is near it, so a capture shows the heading, the button and what it answers under it, never
  // the end of the section before with its heading cut; else the button a quarter down the page)
  // The view is chosen over the page's first frames, hidden meanwhile, then kept: the page shows already there
  // (it was drawn at its top for a frame, then snapped), and the board's answer growing under it moves nothing.
  static int sPlacing;
  static float sKept = -1.f;
  static float sCap = 0.f;     // the section's heading at the top: as far as the view goes
  static bool sAtEnd = false;  // the view at the page's end (the section held low by it): follows the end
  const float here = ImGui::GetCursorPosY();
  if (sKept < 0.f) {
    const float pad = ImGui::GetStyle().WindowPadding.y, max = ImGui::GetScrollMaxY();
    float want;
    sAtEnd = false;
    if (sSectionHeadY >= 0.f && here > sSectionHeadY && here - sSectionHeadY < ImGui::GetWindowHeight() * 0.5f) {
      const bool tabAbove = sTabHeadY >= 0.f && sTabHeadY < sSectionHeadY &&
                            sSectionHeadY - sTabHeadY < ImGui::GetFrameHeightWithSpacing() * 1.5f;
      want = std::max(0.f, (tabAbove ? sTabHeadY : sSectionHeadY) - pad);
      sCap = want;
      if (want > max + 0.5f) {
        // (the page's end holds the section low: the page's end in view, and kept there as what the button
        // answers grows under it, up to the section's heading at the top. From a heading further up, r35's view
        // ended above the button)
        want = max;
        sAtEnd = true;
      }
    } else {
      want = std::max(0.f, std::min(max, here - ImGui::GetWindowHeight() * 0.25f));
    }
    ImGui::SetScrollY(want);
    // kept once the page's length is known (its scroll's reach: none on its first frame, which kept the view at the
    // page's top for good, r26) and the choice held a frame at the scroll it asked for; meanwhile the list is
    // covered with the page's paper (scrollFade), never its top shown and then snapped
    static float sLastWant = -1.f;
    const bool settled = max > 0.f && std::fabs(want - sLastWant) < 0.5f && std::fabs(ImGui::GetScrollY() - want) < 0.5f;
    sLastWant = want;
    if (++sPlacing >= 60 || (sPlacing >= 3 && settled)) {
      sKept = want;
    } else {
      sCoverList = true;
    }
  } else if (ImGui::GetIO().MouseWheel != 0.f || ImGui::GetFrameCount() <= sKeptViewLetGoUntil) {
    if (ImGui::GetIO().MouseWheel != 0.f) {
      sKeptViewLetGoUntil = ImGui::GetFrameCount() + 120;
    }
    sKept = ImGui::GetScrollY(); // (kept where it was brought, once let be)
  } else {
    if (sAtEnd) {
      sKept = std::max(sKept, std::min(ImGui::GetScrollMaxY(), sCap)); // (the answer's lines in view as they come)
    }
    if (std::fabs(ImGui::GetScrollY() - sKept) > 0.5f && sKept <= ImGui::GetScrollMaxY() + 0.5f) {
      ImGui::SetScrollY(sKept);
    }
  }
  if (sDone) {
    return false;
  }
  if (++sDrawn < (colon != nullptr ? std::atoi(colon + 1) : 60)) {
    return false;
  }
  sDone = true;
  std::printf("[test] settings button pressed: %s\n", id);
  std::fflush(stdout);
  return true;
}

namespace {

// touch_size: of the size for the screen (port/include/port/layout.h)
[[maybe_unused]] constexpr const char* kTouchSizeHelp =
    "Sized for the screen you play on: at 100% the A button is about 10 mm across on a phone and 12 mm on a "
    "tablet. Larger goes only as far as the screen has room.";

bool sOpen;
bool sWasOpen;
// the windows drawn this frame (the settings page, the crash notice): touches
// there are theirs, not the on-screen controls' (portSettingsOwnsPoint)
ImVec2 sWinMin[2], sWinMax[2];
int sWinCount;

void noteWindow() {
  if (sWinCount < 2) {
    sWinMin[sWinCount] = ImGui::GetWindowPos();
    sWinMax[sWinCount] = ImVec2(sWinMin[sWinCount].x + ImGui::GetWindowSize().x,
                                sWinMin[sWinCount].y + ImGui::GetWindowSize().y);
    sWinCount++;
  }
}
// a touch seen: bigger text and controls. A build with the on-screen controls (phones, tablets) is one from the
// start: the page opened before the first touch (the Start menu's row, a controller) was drawn at a desktop's size,
// small in a phone's corner
#ifdef PORT_TOUCH_OVERLAY
bool sTouchDevice = true;
#else
bool sTouchDevice;
#endif

// a three-finger tap: three fingers down within 180 ms, all up within 550 ms
int sFingers;
Uint64 sFirstDown;
Uint64 sThirdDown;
bool sTap;
std::string sOpenAt; // portSettingsOpenAt's tab, shown when the page next draws

void setOpen(bool open) {
  if (open == sOpen) {
    return;
  }
  sOpen = open;
  PADBlockInput(open);
  if (!open) {
    portUiReleaseInput();
    portSettingsSave();
  }
}

void changed() { portSettingsSave(); }

// tests (flows_pc.c's "dev click|finger srow:NAME", portSettingsRowAt): where the page last drew a row's control
// (its English label), a choice's entry ("Label/Choice") or the Close button, so a script clicks or taps it by
// name as a player would,
// at any window size. A row drawn but scrolled out of its list's view says which way it is (away: -1 above, 1
// below, 0 in view: a tap there would land on whatever covers it), and the page scrolls to the row a script asked
// for, as a player's wheel or drag brings it up (sScrollTo)
struct RowPlace {
  std::string name;
  ImVec2 mid;
  int frame;
  int away;
};
std::vector<RowPlace>& rowPlaces() {
  static std::vector<RowPlace> sPlaces;
  return sPlaces;
}
std::string sScrollTo; // (the row portSettingsRowAt found out of view: scrolled to as it is next drawn)
void notePlace(const std::string& name) {
  static const bool sOn = SDL_getenv("TTYD_INPUT") != nullptr;
  if (!sOn) {
    return;
  }
  const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
  const ImVec2 mid((a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f);
  const ImRect clip = ImGui::GetCurrentWindow()->ClipRect;
  // (wholly or more than half out of the list's view: away)
  const int away = mid.y < clip.Min.y ? -1 : mid.y > clip.Max.y ? 1 : 0;
  if (away != 0 && sScrollTo == name) {
    ImGui::SetScrollHereY(0.5f);
    sKeptViewLetGoUntil = ImGui::GetFrameCount() + 120;
    sScrollTo.clear();
  }
  for (RowPlace& p : rowPlaces()) {
    if (p.name == name) {
      p.mid = mid;
      p.frame = ImGui::GetFrameCount();
      p.away = away;
      return;
    }
  }
  rowPlaces().push_back({name, mid, ImGui::GetFrameCount(), away});
}

constexpr const char* kRates[] = {"60", "90", "120", "144", "165", "240", "display"};
constexpr const char* kRateNames[] = {"60 Hz (original)", "90 Hz", "120 Hz", "144 Hz", "165 Hz", "240 Hz", "The display's rate"};
constexpr int kRateCount = static_cast<int>(sizeof(kRates) / sizeof(kRates[0]));
constexpr const char* kCorners[] = {"Off", "Top left", "Top right", "Bottom left", "Bottom right"};

// a label in the menu language (port/include/port/tr.h)
const char* trl(const char* label) { return portTrLabel(label); }

// The page too narrow for a label beside its control (a phone held upright, portSettingsTabs): a choice's or a
// number's label goes above it, wrapped, and the control takes the row's width (Dear ImGui's label beside it ran
// past the page's edge, never wrapped)
bool sNarrowPage;

// the control's Dear ImGui label: its own beside it, or (narrow) the label drawn above and a hidden one ("##..."
// the same control every frame it is narrow)
std::string sideLabel(const char* label) {
  const char* shown = trl(label);
  if (!sNarrowPage) {
    return shown;
  }
  const char* end = ImGui::FindRenderedTextEnd(shown);
  if (end != shown) {
    ImGui::PushTextWrapPos(0.f);
    ImGui::TextUnformatted(shown, end);
    ImGui::PopTextWrapPos();
  }
  ImGui::SetNextItemWidth(-FLT_MIN);
  return std::string("##") + shown;
}

// maxOk: the highest choice this device allows (portSettingChoiceMax), -1 any: the ones above it greyed
bool combo(const char* label, int* value, const char* const* names, int count, int maxOk = -1) {
  bool change = false;
  // (a value outside the list, a feature's declared range wider than its
  // names or one not settled yet: shown as "?", nothing picked)
  const bool inList = *value >= 0 && *value < count;
  // tests: $TTYD_SETTINGS_COMBO_OPEN=<English label> opens that choice's list once (BeginCombo's popup id)
  static const char* sOpenWant = SDL_getenv("TTYD_SETTINGS_COMBO_OPEN");
  static bool sOpened;
  const std::string id = sideLabel(label); // (the label above it, narrow)
  if (sOpenWant != nullptr && !sOpened && std::strcmp(sOpenWant, label) == 0) {
    sOpened = true;
    ImGui::OpenPopupEx(ImHashStr("##ComboPopup", 0, ImGui::GetID(id.c_str())));
  }
  const bool listOpen = ImGui::BeginCombo(id.c_str(), inList ? portTr(names[*value]) : "?");
  notePlace(label);
  if (listOpen) {
    for (int i = 0; i < count; i++) {
      ImGui::PushID(i);
      // (a value this build can't use: greyed, its reason beside it; port/include/port/settings.h)
      const char* offWhy = portSettingChoiceOff(value, i);
      bool picked = false;
      // (above what this device allows: greyed, "not on this device"; portSettingChoiceMax)
      const bool off = offWhy == nullptr && maxOk >= 0 && i > maxOk;
      if (off) {
        static std::string sLogged; // (each greyed choice named once: the tests' record)
        const std::string key = std::string(label) + "|" + names[i] + ";";
        if (sLogged.find(key) == std::string::npos) {
          sLogged += key;
          std::printf("[settings] %s: %s greyed, not on this device\n", label, names[i]);
          std::fflush(stdout);
        }
      }
      if (offWhy != nullptr) {
        ImGui::BeginDisabled();
        ImGui::Selectable((std::string(portTr(names[i])) + "   " + portTr(offWhy)).c_str(), false);
        ImGui::EndDisabled();
      } else {
        const std::string name = off ? std::string(portTr(names[i])) + " (" + portTr("not on this device") + ")"
                                     : std::string(portTr(names[i]));
        picked = ImGui::Selectable(name.c_str(), i == *value, off ? ImGuiSelectableFlags_Disabled : 0);
        notePlace(std::string(label) + "/" + names[i]);
      }
      ImGui::PopID();
      if (picked) {
        *value = i;
        change = true;
      }
      if (i == *value) {
        ImGui::SetItemDefaultFocus();
      }
    }
    ImGui::EndCombo();
  }
  return change;
}

bool check(const char* label, int* value) {
  bool v = *value != 0;
  if (ImGui::Checkbox(trl(label), &v)) {
    *value = v ? 1 : 0;
    return true;
  }
  return false;
}

void note(const char* text) { portui::hint(text); }

bool slider(const char* label, int* value, int lo, int hi) {
  if (ImGui::SliderInt(sideLabel(label).c_str(), value, lo, hi, "%d%%")) {
    portSettingsApply();
  }
  return ImGui::IsItemDeactivatedAfterEdit();
}

constexpr const char* kFfSpeeds[] = {"2x", "3x", "4x", "5x", "6x", "7x", "8x"};
constexpr const char* kTextSpeeds[] = {"Original", "Fast (2x)", "Faster (4x)", "Instant"};
// (a language's name can be the player's translation's in its place: portSettingsLanguageSlotName)
const char* kLanguages[] = {"The computer's", "English", "Deutsch", "Français", "Español", "Italiano"};
constexpr const char* kLanguageNames[] = {"The computer's", "English", "Deutsch", "Français", "Español", "Italiano"};
constexpr const char* kRunSpeeds[] = {"Original", "125%", "150%"};

// Puts the last crash report on the clipboard; true if there was one.
bool copyCrashReport() {
  const char* path = portCrashReportLast();
  if (path == nullptr) {
    return false;
  }
  char* text = static_cast<char*>(SDL_LoadFile(path, nullptr));
  if (text == nullptr) {
    return false;
  }
  SDL_SetClipboardText(text);
  std::printf("[crash] report copied to the clipboard (%zu bytes)\n", std::strlen(text));
  SDL_free(text);
  return true;
}

void crashSection() {
  ImGui::Separator();
  static bool sCopied;
  portFlightRecordButtons(); // the last run's graphics record (port/settings/features/safe_graphics.cpp)
  if (portCrashReportLast() == nullptr) {
    note("No crash reports.");
    return;
  }
  if (portui::button(portTrLabel("Copy the last crash report##crash_copy"))) {
    sCopied = copyCrashReport();
  }
  if (sCopied) {
    ImGui::SameLine();
    ImGui::TextUnformatted(portTr("Copied"));
  }
  note("last_crash.txt in the save folder; paste it to whoever is helping you.");
  portCrashReportButtons(); // GitHub, a zip (port/settings/features/crash_report.cpp)
}

// Report a problem: with or without a crash (port/settings/features/report_problem.cpp)
// (its description the row's own, under the button and its "new": a second one here said it again, and the "new"
// went after it, cut at the page's edge)
void reportSection() {
  portReportProblemSection("settings");
}

// The last run crashed and the launcher was left out (a disc given at start, $TTYD_NO_LAUNCHER): the
// recovery screen over the game's title, once (crash_report.cpp; the launcher shows it otherwise).
// Continue loads quick resume's save of this build through the save warp, as the launcher's does.
void drawCrashNotice(float scale) {
  static bool sLooked;
  static PortRecoveryResume sResume;
  if (!sLooked) {
    sLooked = true;
    const std::string crashed = portCrashReportGameId();
    if (crashed.empty() || crashed == PORT_GAME_ID) { // (another version's crash: its own save, not this one's)
      sResume = portRecoveryResume(PORT_GAME_ID);
    }
  }
  // while it is up it has the controls, as the page does: a controller and the keyboard move through its
  // buttons, B and Escape dismiss it (crash_report.cpp), the game gets no input
  static bool sHeld;
  if (!sHeld) {
    sHeld = true;
    ImGui::SetNextWindowFocus();
  }
  PADBlockInput(true); // (every frame: the settings page, opened and closed over it, gives the pad back)
  ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
  portMenuUiFrame(); // (each controller's own confirm and back)
  const int pick = portRecoveryDraw(sResume, scale, false, noteWindow); // (its place: touches go to it)
  if (pick == 1) {
    portWarpRequestResume(sResume.path.c_str(), sResume.slot);
  } else if (pick >= 3 && pick - 3 < int(sResume.snaps.size())) {
    // a crash-safe snapshot, a few minutes earlier (port/include/port/soft_crash.h), as the file it came from
    const PortRecoverySnap& snap = sResume.snaps[size_t(pick - 3)];
    portWarpRequestResume(snap.path.c_str(), snap.slot);
  }
  if (pick != 0) {
    portCrashReportDismiss();
    sHeld = false;
    PADBlockInput(false);
    portUiReleaseInput(); // (the game has the controls again)
  }
}

// The last run stopped on screen with no crash report and the launcher was left out: the undo question and
// the crash-safe snapshots in a window of their own over the game's title, once (soft_crash.cpp; the
// launcher shows it otherwise), holding the game's input as the recovery screen does
void drawSoftCrashWindow(float scale) {
  static bool sHeld, sGone;
  if (!sHeld && !sGone) {
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
  }
  const int shown = portSoftCrashWindowDraw(scale, PORT_GAME_ID, false, noteWindow);
  if (shown == 0) {
    sHeld = true;
    PADBlockInput(true);
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    portMenuUiFrame(); // (each controller's own confirm and back)
  } else {
    if (sHeld) {
      sHeld = false;
      PADBlockInput(false);
      portUiReleaseInput();
    } else if (!sGone) {
      // (no window to show: the navigation set above, before it said so, goes. Left on every frame, a
      // controller's press woke ImGui's navigation in play, which then took the keyboard: the map
      // editor's Ctrl+S and Esc, after its Back)
      ImGui::GetIO().ConfigFlags &= ~(ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad);
    }
    sGone = true;
  }
  // a snapshot picked there: loaded as the save file it came from, through the save warp
  std::string gameId, path;
  int slot = 3;
  if (portSoftCrashTakeContinue(&gameId, &path, &slot) && gameId == PORT_GAME_ID) {
    portWarpRequestResume(path.c_str(), slot);
  }
}

#if defined(PORT_CLOUD_SYNC)
// iCloud Drive on Apple devices, any folder on Windows and Linux (port/include/port/cloud.h)
#if defined(__APPLE__)
#define CLOUD_LABEL "Sync saves with iCloud Drive"
#define CLOUD_RESTART "Saves are brought from iCloud Drive when the game starts: restart it to get another device's progress."
#elif defined(__ANDROID__)
#define CLOUD_LABEL "Sync saves through a folder"
#define CLOUD_RESTART "Saves are brought from the folder when the game starts: close and open it again to get another device's progress."
#else
#define CLOUD_LABEL "Sync saves through a folder"
#define CLOUD_RESTART "Saves are brought from the folder when the game starts: restart it to get another computer's progress."
#endif
void cloudSection(PortSettings* s) {
  if (check(CLOUD_LABEL, &s->cloudSync)) {
    changed();
    if (s->cloudSync) {
      portSettingsCloudPush(0);
    }
  }
#if TARGET_OS_IPHONE
  note("Your saves are kept the same as in a folder in iCloud Drive (pick the TTYD folder the Mac version "
       "uses to share them). The newer copy of each save wins; replaced saves are kept in Backups.");
  if (ImGui::Button(trl(portCloudAvailable() ? "Choose another iCloud Drive folder" : "Choose an iCloud Drive folder"))) {
    portCloudPickFolder();
  }
  if (portCloudAvailable()) {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portCloudFolderName());
  }
#elif defined(__APPLE__)
  note("Your saves are kept the same as in iCloud Drive's TTYD folder (choose that folder on an iPhone or iPad "
       "to share them). The newer copy of each save wins; replaced saves are kept in Backups.");
#elif defined(__ANDROID__)
  // Android: a folder picked with Android's own picker (port/android/native/folder_sync_android.c)
  note("Your saves are kept the same as in a folder a sync app keeps across your devices: Google Drive, Dropbox, "
       "OneDrive or Syncthing (pick the folder your computer syncs to share them with it). When both copies "
       "changed, you're asked which to keep; the other is kept in Backups.");
  if (ImGui::Button(trl(portCloudAvailable() ? "Choose another folder" : "Choose a folder"))) {
    portCloudPickFolder();
  }
  if (portCloudFolderName()[0] != '\0') {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portCloudFolderName());
    ImGui::SameLine();
    if (ImGui::SmallButton(trl("Stop using it"))) {
      portCloudForget();
      s->cloudSync = 0;
      changed();
    }
  }
#else
  // Windows and Linux: any folder a sync service keeps (port/src/aurora/folder_sync_aurora.c)
  note("Your saves are kept the same as in a folder a sync service keeps the same across computers: OneDrive, "
       "Dropbox, Google Drive, Syncthing, or iCloud for Windows' iCloud Drive (its TTYD folder, to share them "
       "with a Mac or an iPhone). The newer copy of each save wins; replaced saves are kept in Backups.");
  if (ImGui::Button(trl(portCloudAvailable() ? "Choose another folder" : "Choose a folder"))) {
    portCloudPickFolder();
  }
  if (portCloudFolderName()[0] != '\0') {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portCloudFolderName());
    ImGui::SameLine();
    if (ImGui::SmallButton(trl("Stop using it"))) {
      portCloudForget();
      s->cloudSync = 0;
      changed();
    }
  }
#endif
  if (s->cloudSync && portCloudStatus()[0] != '\0') {
    // (in the menu language already: folder_sync_aurora.c fills in its formats)
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", portCloudStatus());
    ImGui::PopStyleColor();
  }
  note(CLOUD_RESTART);
}
#endif

#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
std::string sOpenSaid, sOpenSaidFor; // a folder the system didn't open: where it is, and its button's name

// an "Open the ... folder" button's folder opened in the file manager (made first); when the system didn't
// open it, openSaid(button) under the button says where it is, to go there by hand
void openFolder(const std::string& dir, const char* button) {
  SDL_CreateDirectory(dir.c_str());
  char why[1200];
  sOpenSaidFor = button;
  sOpenSaid = portOpenFolder(dir.c_str()) ? std::string() : std::string(portOpenError(why, sizeof(why), dir.c_str(), true));
}

void openSaid(const char* button) {
  if (!sOpenSaid.empty() && sOpenSaidFor == button) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", sOpenSaid.c_str());
    ImGui::PopStyleColor();
  }
}
#endif

void statesTab() {
  if (!portSaveStateSupported()) {
    note("Save states are not available in this build yet.");
    return;
  }
  note("A save state keeps the whole game as it is this moment, in the field or a battle. They last until the "
       "game is closed: use the game's own save blocks to keep your progress.");
  for (int i = 0; i < PORT_SAVE_STATE_SLOTS; i++) {
    ImGui::PushID(i);
    const char* info = portSaveStateInfo(i);
    ImGui::AlignTextToFramePadding();
    ImGui::Text(portTr("Slot %d"), i + 1);
    ImGui::SameLine(ImGui::GetFontSize() * 4.f);
    char label[32];
    std::snprintf(label, sizeof(label), "%s", portSaveStateLabel(i));
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 8.f);
    if (ImGui::InputTextWithHint("##label", portTr("label"), label, sizeof(label))) {
      portSaveStateSetLabel(i, label);
    }
    portui::sameLineOrButton(portTrLabel("Save"));
    if (ImGui::Button(portTrLabel("Save"))) {
      portSaveStateRequest(i, 0);
      setOpen(false);
    }
    ImGui::SameLine();
    ImGui::BeginDisabled(info == nullptr);
    if (ImGui::Button(portTrLabel("Load"))) {
      portSaveStateRequest(i, 1);
      setOpen(false);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextDisabled("%s", info != nullptr ? info : portTr("empty"));
    ImGui::PopID();
  }
  { // slot 1's key and controller binding as they are now (Controls > Bindings)
    auto both = [](int action) {
      const std::string key = portBindingsKeyName(action), pad = portBindingsPadName(action);
      return key.empty() ? pad : pad.empty() ? key : key + " / " + pad;
    };
    char line[256];
    std::snprintf(line, sizeof(line), portTr("%s saves to slot 1, %s loads it."), both(PORT_BIND_SAVE_STATE).c_str(),
                  both(PORT_BIND_LOAD_STATE).c_str());
    note(line);
  }
}

// Shape cues (Accessibility, "shape_cues"): the shapes told apart without their colours
bool shapeCuesOn() {
  const int* s = portSettingsFind("shape_cues");
  return s != nullptr && *s != 0 && portLabOn("shape_cues");
}

// the point a share f (0..1) of the way round a guard's shield of half-width r about (0, y): flat top, pointed
// bottom (the game's 2D units, y up)
void shieldPoint(float f, float r, float y, float* px, float* py) {
  static const float kShape[7][2] = {{-0.85f, 0.85f}, {0.85f, 0.85f}, {0.85f, -0.05f}, {0.55f, -0.55f},
                                     {0.f, -0.95f},   {-0.55f, -0.55f}, {-0.85f, -0.05f}};
  float len[7], total = 0.f;
  for (int i = 0; i < 7; i++) {
    const float* a = kShape[i];
    const float* b = kShape[(i + 1) % 7];
    len[i] = std::hypot(b[0] - a[0], b[1] - a[1]);
    total += len[i];
  }
  float d = f * total;
  for (int i = 0; i < 7; i++) {
    if (d <= len[i] || i == 6) {
      const float* a = kShape[i];
      const float* b = kShape[(i + 1) % 7];
      const float k = len[i] > 0.f ? std::min(1.f, d / len[i]) : 0.f;
      *px = (a[0] + (b[0] - a[0]) * k) * r;
      *py = y + (a[1] + (b[1] - a[1]) * k) * r;
      return;
    }
    d -= len[i];
  }
}

// The Action Command cue in the game's look (port/ui_kit.h), posted in the game's frame so it is on time: the
// battle's own A button picture low in the middle (pressed when it's time), a ring of dots closing on it over the
// lead-in, then a gold ring when to press. With shape cues (the same information as before, in the game's
// pictures): a guard's dots close in as a shield (an attack's stay round), with the battle menu's Defend shield
// beside the button; the moment to press is a burst of the Star Power sparkles round it, not only the gold; and a
// gauge or stick command in its zone (ac_cue_pc.c's gPortAcZone, said this frame or the last) shows the sparkle
// where the cue shows, beating. Shape cues work with the cue itself off (gPortAcCueShape): then only the shield
// (its dots and Defend's) and the star burst show, not the A button and its round ring.
// each shape drawn says so once a battle ("[shape cues] ..."; kind 0 the shield, 1 the star, 2 the sparkle)
void shapeCueLog(int kind) {
  static unsigned sSaid[3];
  static const char* const kWhat[3] = {"a shield for a guard", "a star to press", "the zone's sparkle"};
  if (sSaid[kind] != gPortAcCueBattle + 1u) {
    sSaid[kind] = gPortAcCueBattle + 1u;
    std::printf("[shape cues] %s\n", kWhat[kind]);
    std::fflush(stdout);
  }
}

void acCuePost() {
  constexpr float kY = -134.f, kR = 30.f; // (the 78% line of the old cue; the button's half size)
  const bool shapes = shapeCuesOn();
  if (shapes && gPortAcZone && VIGetRetraceCount() - gPortAcZoneAt <= 2) {
    const float beat = 0.5f + 0.5f * std::sin(static_cast<float>(VIGetRetraceCount()) * 0.2f);
    portUiPostIcon("accue_zone", 0.f, kY, portAcCueIcon(0), 1.3f + 0.3f * beat, 0xFFu);
    shapeCueLog(2);
  }
  const bool plain = gPortAcCueState != 0; // (the cue on: its button and ring)
  const int state = plain ? gPortAcCueState : shapes ? gPortAcCueShape : 0;
  if (state == 0) {
    return;
  }
  const bool guard = shapes && state == 2;
  const int lead = gPortAcCueLead;
  const bool now = lead <= 0;
  if (!plain && !guard && !now) {
    return; // (shapes alone: an attack's cue is its star, when to press)
  }
  // a timed press with no landing to read it from (a Pixl's, ac_cue_pc.c portAcCueTimedPress): the ring closes on
  // the game's own A (ac_timing_a.c draws it at -200 + 30, 50), which lights when it's time, clear of the help box
  const bool onA = gPortAcCueOnGameA != 0 && !guard;
  const float cx = onA ? -170.f : 0.f, cy = onA ? 77.f : kY; // (the icon's middle: it is drawn from its foot)
  if (plain && !onA) {
    portUiPostIcon("accue", 0.f, kY, portUiPadIcon(0x100, now ? 1 : 0), now ? 1.6f : 1.4f, 0xFFu);
  }
  const float t = now ? 0.f : std::min(1.f, static_cast<float>(lead) / 24.f); // 1 at the lead-in's start
  const float r = now ? kR * 1.3f : kR * (1.f + 2.f * t);
  const int dots = !plain && !guard ? 0 : guard ? 28 : 24;
  const float d = now ? 7.f : 5.f;
  const unsigned dot = now ? 0xF8D030FFu : portUiFade(PORT_UI_WHITE, 0.5f + 0.5f * (1.f - t));
  for (int i = 0; i < dots; i++) {
    float px, py;
    if (guard) {
      shieldPoint(static_cast<float>(i) / static_cast<float>(dots), r * 1.1f, kY, &px, &py);
    } else {
      const float a = 6.2831853f * static_cast<float>(i) / static_cast<float>(dots);
      px = cx + std::cos(a) * r;
      py = cy + std::sin(a) * r;
    }
    portUiPostFlat("accue", px - d * 0.5f, py + d * 0.5f, d, d, dot, d * 0.5f);
  }
  if (guard) {
    portUiPostIcon("accue", -(kR * 3.3f + 24.f), kY, portAcCueIcon(1), 0.9f, 0xFFu); // (past the widest ring)
    shapeCueLog(0);
  }
  if (shapes && now) {
    for (int i = 0; i < 8; i++) { // press now: a burst
      const float a = 6.2831853f * (static_cast<float>(i) + 0.5f) / 8.f;
      portUiPostIcon("accue", cx + std::cos(a) * kR * 2.1f, cy + std::sin(a) * kR * 2.1f, portAcCueIcon(0), 0.6f,
                     0xFFu);
    }
    shapeCueLog(1);
  }
}

const bool sAcCuePoster = (portUiAddPoster(acCuePost), true);

// The Action Command cue (port/src/common/ac_cue_pc.c): drawn in the game's frame (acCuePost, shapes too); here
// only the phone's tap when it's time to press.
void drawAcCue() {
  static int sPrevLead = 99;
  if (gPortAcCueState == 0) {
    sPrevLead = 99;
    return;
  }
  const int lead = gPortAcCueLead;
  if (lead <= 0 && sPrevLead > 0 && portSettings()->acCue == 2) {
#if defined(__APPLE__) && TARGET_OS_IPHONE
    portIosHapticTap();
#endif
  }
  sPrevLead = lead;
}

// The game's ROM-font lines this frame (port/include/port/romfont_pc.h: the
// disc errors and fatal error text, without the console's IPL font), in
// Fredoka where the game put them: romfont.c's units are lines of a
// 480-line picture from its centre, y up, a line's cell 24 high.
// A run of spaces is half a cell (12 of 24) a space, as the IPL font's: the disc lines its words up with them
// ("Yes              N o" under a "[    ]" box the game puts 75 units either side of the middle), and the
// font's own narrow space drew the two words together in the middle, the box round nothing. A lone space
// between words stays the font's own (at 12 the sentences read gappy).
constexpr float kRomSpace = 12.f;

// One line's runs (up to end) measured at size, or drawn at (x, y) when dl is set; its width.
float romLine(ImFont* font, float size, const char* s, const char* end, ImDrawList* dl, float x, float y, ImU32 col,
              ImU32 shadow) {
  float w = 0.f;
  while (s < end) {
    if (*s == ' ' && s + 1 < end && s[1] == ' ') {
      while (s < end && *s == ' ') {
        w += kRomSpace * size / 24.f;
        s++;
      }
      continue;
    }
    const char* run = s;
    while (s < end && !(*s == ' ' && s + 1 < end && s[1] == ' ')) {
      s++;
    }
    if (dl != nullptr) {
      const float off = size * 0.06f;
      dl->AddText(font, size, ImVec2(x + w + off, y + off), shadow, run, s);
      dl->AddText(font, size, ImVec2(x + w, y), col, run, s);
    }
    w += font->CalcTextSizeA(size, FLT_MAX, 0.f, run, s).x;
  }
  return w;
}

float measureRomText(const char* utf8) {
  ImFont* font = gLauncherFonts.body != nullptr ? gLauncherFonts.body : ImGui::GetFont();
  float most = 0.f;
  for (const char* s = utf8;;) {
    const char* nl = std::strchr(s, '\n');
    const char* end = nl != nullptr ? nl : s + std::strlen(s);
    most = std::max(most, romLine(font, 24.f, s, end, nullptr, 0.f, 0.f, 0, 0));
    if (nl == nullptr) {
      return most;
    }
    s = nl + 1;
  }
}

void drawRomFont() {
  gPortRomFontMeasure = measureRomText;
  PortLayout layout;
  if (portRomFontCount() == 0 || !portLayoutGet(&layout) || layout.picH <= 0.f) {
    portRomFontClear();
    return;
  }
  ImFont* font = gLauncherFonts.body != nullptr ? gLauncherFonts.body : ImGui::GetFont();
  ImDrawList* dl = ImGui::GetForegroundDrawList();
  const float u = layout.picH / 480.f; // window points per unit
  const float cx = layout.picX + layout.picW * 0.5f, cy = layout.picY + layout.picH * 0.5f;
  for (int i = 0; i < portRomFontCount(); i++) {
    const PortRomText* t = portRomFontAt(i);
    const float size = 24.f * t->scale * u;
    // (x, y) is the first line's bottom-left; its top is a cell above
    const ImVec2 at(cx + t->x * u, cy - (t->y + 24.f * t->scale) * u);
    const ImU32 col = IM_COL32(t->rgba[0], t->rgba[1], t->rgba[2], t->rgba[3]);
    float y = at.y;
    for (const char* s = t->text;; y += size) { // (a line a cell, 24 units, down: romFontPrintGX's '\n')
      const char* nl = std::strchr(s, '\n');
      romLine(font, size, s, nl != nullptr ? nl : s + std::strlen(s), dl, at.x, y, col, IM_COL32(0, 0, 0, 160));
      if (nl == nullptr) {
        break;
      }
      s = nl + 1;
    }
  }
  portRomFontClear();
}

void drawStateStatus() {
  static bool sLow;
  const char* text = portSaveStateStatus();
  if (text == nullptr) {
    text = portShotStatus();
  }
  if (text == nullptr) {
    sLow = false;
    return;
  }
  // the game's window and font, under the HUD's rows, opening as the game's windows (port/ui_kit.h)
  // (low when said during a turn's replay, for as long as it shows: at the top the replayed turn's own
  // prompts, the action commands', lay over it, and the battle's go on after it)
  sLow = sLow || portTurnReplayPlaying();
  portUiPostNotice("status", sLow ? PORT_UI_AT_BOTTOM : PORT_UI_AT_TOP, 0,
                   portUiGameTextOr(text, portSaveStateStatusEnglish()));
}
const bool sStatusPoster = (portUiAddPoster(drawStateStatus), true); // (posted in the game's frame)

// Save warps: the .gci files in the user folder's "warps" folder (and its
// folders), any save of this version (e.g. a practice save pack).
std::vector<std::string> sWarps; // relative paths, sorted
bool sWarpsRead;

std::string warpDir() { return std::string(portSettingsUserPath()) + "/warps"; }

void readWarps() {
  sWarps.clear();
  sWarpsRead = true;
  const std::string dir = warpDir();
  SDL_CreateDirectory(dir.c_str());
  int count = 0;
  char** found = SDL_GlobDirectory(dir.c_str(), "*.gci", SDL_GLOB_CASEINSENSITIVE, &count);
  if (found != nullptr) {
    for (int i = 0; i < count; i++) {
      sWarps.emplace_back(found[i]);
    }
    SDL_free(found);
  }
  for (const char* pattern : {"*/*.gci", "*/*/*.gci"}) {
    found = SDL_GlobDirectory(dir.c_str(), pattern, SDL_GLOB_CASEINSENSITIVE, &count);
    if (found != nullptr) {
      for (int i = 0; i < count; i++) {
        sWarps.emplace_back(found[i]);
      }
      SDL_free(found);
    }
  }
  std::sort(sWarps.begin(), sWarps.end());
  sWarps.erase(std::unique(sWarps.begin(), sWarps.end()), sWarps.end());
}

void warpTab() {
  if (!sWarpsRead) {
    readWarps();
  }
  note("Continue from any save file (.gci) in the warps folder; folders in it group them. "
       "A save made after a warp goes to file 4.");
  const char* status = portWarpStatus();
  if (status != nullptr && status[0] != '\0') {
    ImGui::TextUnformatted(status);
  }
  if (ImGui::Button(portTrLabel("Refresh"))) {
    readWarps();
  }
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
  portui::sameLineOrButton(portTrLabel("Open the warps folder"));
  if (ImGui::Button(portTrLabel("Open the warps folder"))) {
    openFolder(warpDir(), "warps");
  }
  openSaid("warps");
#endif
  if (sWarps.empty()) {
    note("No saves yet: put .gci files in the warps folder (in the save folder).");
    return;
  }
  ImGui::BeginChild("warps", ImVec2(0, 0), ImGuiChildFlags_Borders);
  std::string open; // the folder whose tree node is open, "" at the top
  bool shown = true;
  for (const std::string& rel : sWarps) {
    std::string norm = rel;
    std::replace(norm.begin(), norm.end(), '\\', '/');
    const size_t slash = norm.rfind('/');
    const std::string folder = slash == std::string::npos ? "" : norm.substr(0, slash);
    std::string name = slash == std::string::npos ? norm : norm.substr(slash + 1);
    if (name.size() > 4) {
      name.resize(name.size() - 4); // ".gci"
    }
    if (folder != open) {
      if (!open.empty() && shown) {
        ImGui::TreePop();
      }
      open = folder;
      shown = folder.empty() || ImGui::TreeNode(folder.c_str());
    }
    if (shown && ImGui::Selectable((name + "##" + norm).c_str())) {
      portWarpRequestSave((warpDir() + "/" + rel).c_str());
      setOpen(false);
    }
  }
  if (!open.empty() && shown) {
    ImGui::TreePop();
  }
  ImGui::EndChild();
}

// the time as the system shows it (12/24-hour), e.g. "9:41 PM"
void clockText(char* out, size_t size) {
#if defined(__APPLE__)
  static CFDateFormatterRef sFormatter;
  if (sFormatter == nullptr) {
    CFLocaleRef locale = CFLocaleCopyCurrent();
    sFormatter = CFDateFormatterCreate(nullptr, locale, kCFDateFormatterNoStyle, kCFDateFormatterShortStyle);
    CFRelease(locale);
  }
  CFStringRef str = CFDateFormatterCreateStringWithAbsoluteTime(nullptr, sFormatter, CFAbsoluteTimeGetCurrent());
  if (str != nullptr && CFStringGetCString(str, out, static_cast<CFIndex>(size), kCFStringEncodingUTF8)) {
    CFRelease(str);
    // the formatter's narrow/no-break spaces ("9:41\u202fPM"): plain ones, which the font has
    std::string t(out);
    for (const char* sp : {"\xE2\x80\xAF", "\xC2\xA0"}) {
      for (size_t at; (at = t.find(sp)) != std::string::npos;) {
        t.replace(at, std::strlen(sp), " ");
      }
    }
    std::snprintf(out, size, "%s", t.c_str());
    return;
  }
  if (str != nullptr) {
    CFRelease(str);
  }
#endif
  const std::time_t now = std::time(nullptr);
  std::tm tm{};
#if defined(_WIN32)
  localtime_s(&tm, &now);
#else
  localtime_r(&now, &tm);
#endif
  std::strftime(out, size, "%H:%M", &tm);
}

void drawFps() {
  const PortSettings* s = portSettings();
  const int corner = s->fps;
  if (corner == 0) {
    return;
  }
  char text[96] = "";
  size_t len = 0;
  const auto add = [&](const char* part) {
    len += static_cast<size_t>(std::snprintf(text + len, sizeof(text) - len, "%s%s", len != 0 ? "   " : "", part));
    len = len < sizeof(text) ? len : sizeof(text) - 1;
  };
  char part[48];
  if (s->overlayClock) {
    clockText(part, sizeof(part));
    add(part);
  }
  if (s->overlayBattery) {
    int percent = -1;
    const SDL_PowerState state = SDL_GetPowerInfo(nullptr, &percent);
    if (percent >= 0 && state != SDL_POWERSTATE_NO_BATTERY && state != SDL_POWERSTATE_UNKNOWN) {
      std::snprintf(part, sizeof(part), "%d%%%s", percent,
                    state == SDL_POWERSTATE_CHARGING || state == SDL_POWERSTATE_CHARGED ? " +" : "");
      add(part);
    }
  }
  if (s->overlayFps || len == 0) {
    std::snprintf(part, sizeof(part), "%.0f FPS", aurora_get_fps());
    add(part);
  }
  // the game's font, outlined white as its HUD numbers, in the chosen corner (port/ui_kit.h)
  // (bigger on a small screen and with Large text: the kit's read scale, port/ui_kit.h; one line, narrowed to the
  // screen's width where it would pass it)
  const float kScale = 0.7f * portUiReadScale(), kPad = 16.f;
  const bool left = corner == 1 || corner == 3;
  const char* made = portUiGameTextMade(text); // (made: never looked up)
  const float textX = left ? -portUiSafeHalfWidth() + kPad : portUiSafeHalfWidth() - kPad;
  const float textY = corner <= 2 ? portUiTopClearCorner(left, 8.f * portUiReadScale())
                                  : portUiSafeBottom() + kPad + 24.f * kScale;
  const float room = portUiSafeHalfWidth() * 2.f - kPad * 2.f;
  portUiPostText("fps", textX, textY, kScale, PORT_UI_WHITE,
                 PORT_UI_EDGE | PORT_UI_SQUEEZE | (left ? PORT_UI_LEFT : PORT_UI_RIGHT), room, made);
  // a click or a tap on it: the overlays' Options (port/include/port/pou.h). No button: it shows all the time,
  // and the field's buttons stay the field's
  const float textW = std::min(portUiTextWidth(made, kScale), room), kGrow = 4.f;
  portPouOffer("overlay", (left ? textX : textX - textW) - kGrow, textY + kGrow, textW + kGrow * 2.f,
               24.f * kScale + kGrow * 2.f, PORT_POU_NO_BUTTON);
}
const bool sFpsPoster = (portUiAddPoster(drawFps), true); // (posted in the game's frame)


// Archipelago (port/archipelago/ttyd_ap.h): the seed, applied at start,
// and the multiworld server's address, slot and password.
char sSeedPickError[1024];   // the seed dialog couldn't show (portPickerError's text), from its thread
SDL_AtomicInt sSeedPickFailed; // 1: sSeedPickError written, not shown yet
std::string sSeedPickShown;    // on the tab, under the button

void seedChosen(void*, const char* const* files, int) {
  if (files == nullptr) { // (an error, not a cancel)
    if (SDL_GetAtomicInt(&sSeedPickFailed) == 0) {
      portPickerError(sSeedPickError, sizeof(sSeedPickError), nullptr);
      SDL_SetAtomicInt(&sSeedPickFailed, 1);
    }
  } else if (files[0] != nullptr) {
    portApSetSeed(files[0]);
  }
}

void archipelagoTab() {
  static char server[128], slot[64], password[64];
  static bool filled;
  if (!filled) {
    filled = true;
    snprintf(slot, sizeof(slot), "%s", portApSlotName());
  }
  note("A multiworld randomizer: the TTYD apworld's seed (an .apttyd file) and a server. The seed applies at the "
       "game's start; its randomizer mod, the TTYD AP mod, comes as a code mod.");
  ImGui::TextWrapped(portTr("Status: %s"), portApStatus());
  ImGui::Separator();
  ImGui::TextWrapped(portTr("Seed: %s"), portApSeedPath()[0] != '\0' ? portApSeedPath() : "(none)");
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
  if (portui::button(portTrLabel("Choose a seed..."))) {
    static const SDL_DialogFileFilter kFilter[] = {{"Archipelago seed", "apttyd"}};
    sSeedPickShown.clear();
    portShowOpenFileDialog(seedChosen, nullptr, SDL_GetKeyboardFocus(), kFilter, 1, nullptr, false);
  }
  ImGui::SameLine();
#endif
  note("A new seed applies at the next start.");
  if (SDL_GetAtomicInt(&sSeedPickFailed) != 0) {
    sSeedPickShown = sSeedPickError;
    SDL_SetAtomicInt(&sSeedPickFailed, 0);
  }
  if (!sSeedPickShown.empty()) {
    ImGui::TextWrapped("%s", sSeedPickShown.c_str());
  }
  ImGui::InputText(portTrLabel("Server"), server, sizeof(server));
  ImGui::InputText(portTrLabel("Slot"), slot, sizeof(slot));
  ImGui::InputText(portTrLabel("Password"), password, sizeof(password), ImGuiInputTextFlags_Password);
  if (ImGui::Button(portTrLabel("Connect"))) {
    portApConnect(server, slot, password);
  }
  portui::sameLineOrButton(portTrLabel("Disconnect"));
  if (ImGui::Button(portTrLabel("Disconnect"))) {
    portApDisconnect();
  }
  // Your YAML (port/archipelago/ap_yaml.h): the file the room's host needs, from a few choices
  ImGui::Separator();
  ImGui::TextUnformatted(portTr("Your YAML"));
  note("The file the room's host needs to make the multiworld: choose here, save, and give it to the host (or put "
       "it in your Archipelago's Players folder and generate). Every other option is the apworld's default.");
  {
    static char name[64];
    static bool nameFilled;
    if (!nameFilled) {
      nameFilled = true;
      snprintf(name, sizeof(name), "%s", port_ap_yaml::name().c_str());
    }
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10.0f);
    if (ImGui::InputText(portTrLabel("Name"), name, 17)) port_ap_yaml::setName(name);
    for (const port_ap_yaml::Pick& p : port_ap_yaml::picks()) {
      if (!port_ap_yaml::shown(p.key)) continue;
      ImGui::PushID(p.key);
      if (ImGui::ArrowButton("##less", ImGuiDir_Left)) port_ap_yaml::step(p.key, -1);
      ImGui::SameLine();
      if (ImGui::ArrowButton("##more", ImGuiDir_Right)) port_ap_yaml::step(p.key, 1);
      ImGui::SameLine();
      ImGui::Text("%s: %s", portTr(p.label), portTr(port_ap_yaml::valueText(p.key).c_str()));
      ImGui::PopID();
    }
    static std::string said;
    ImGui::BeginDisabled(port_ap_yaml::name().empty());
    if (ImGui::Button(portTrLabel("Save the YAML"))) {
      std::string path, why;
      said = port_ap_yaml::save(path, why)
                 ? portTrf("Saved to %s. Next: give it to the room's host, or put it in Archipelago's Players folder "
                           "and generate; then connect here.", path.c_str())
                 : std::string(portTr(why.c_str()));
    }
    portui::sameLineOrButton(portTrLabel("Copy the YAML"));
    if (ImGui::Button(portTrLabel("Copy the YAML"))) {
      said = SDL_SetClipboardText(port_ap_yaml::text().c_str()) ? portTr("The YAML is on the clipboard.")
                                                                : portTr("The clipboard didn't take it.");
    }
    ImGui::EndDisabled();
    if (port_ap_yaml::name().empty()) note("Type your name first.");
    if (!said.empty()) ImGui::TextWrapped("%s", said.c_str());
  }
}

// --- The settings (v2): each one an item with its tab, label, explanation
// and markers, drawn by the page and found by its search. Sections with
// several controls (button remapping, mods, warps...) are items too.

enum ItemFlags : unsigned {
  kNextStart = 1u,    // takes effect the next time the game starts
  kChangesPlay = 2u,  // changes how the game plays
  kChangesSaves = 4u, // changes what goes in a save
  kInGame = 8u,       // only with a game running (save states, warps)
};

struct Item;
using DrawFn = void (*)(PortSettings* s, const Item& it);

struct Item {
  const char* tab;
  const char* label;    // the control's label, and what search matches first
  const char* note;     // the explanation under it, or nullptr
  unsigned flags;
  DrawFn draw;
  const char* keywords; // more words search finds it by, or nullptr
  bool (*shown)(const PortSettings* s); // nullptr: always
  const void* data = nullptr;           // a feature's control: its Extra (below)
  int PortSettings::*field = nullptr;   // a next-start setting's value (Restart now)
  int (*shownNow)(void) = nullptr;      // a feature's control: shown only while this says so (portSettingsSetShown)
  void (*below)(int inGame) = nullptr;  // a feature's control: what it draws under its row (portSettingsSetBelow)
  // where it is shown (portSettingsPlace, settings_layout.cpp): set by place()
  const char* declTab = nullptr; // the tab it was added to (tab: where it is shown)
  const char* group = nullptr;   // the heading it sits under, or nullptr
  int order = 0;                 // its place in the tab
  bool isNew = false;            // new in this version
  bool section = false;          // a section (portSettingsAddSection)
  const char* lab = nullptr;     // a listed feature's row: its id (port/include/port/labs.h), hidden while it is off
  const char* mode = nullptr;    // a mode's row (port/include/port/labs.h's PortModeInfo): hidden while it is off
  bool folded = false;           // folded into another row (settings_layout.cpp's fold()): never shown
  bool experimental = false;     // tagged "Experimental" beside its name
};

bool isDesktop() {
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
  return false;
#else
  return true;
#endif
}

void videoRate(PortSettings* s, const Item& it) {
  int rate = 0;
  for (int i = 0; i < kRateCount; i++) {
    if (std::strcmp(s->framerate, kRates[i]) == 0) {
      rate = i;
    }
  }
  if (combo(it.label, &rate, kRateNames, kRateCount)) {
    std::snprintf(s->framerate, sizeof(s->framerate), "%s", kRates[rate]);
    changed();
  }
}

void resolution(PortSettings* s, const Item& it) {
  char names[9][32];
  const char* namep[9];
  std::snprintf(names[0], sizeof(names[0]), "Auto (the window's size)");
  for (int i = 1; i <= 8; i++) {
    std::snprintf(names[i], sizeof(names[i]), "%dx (%dp%s)", i, 480 * i, i == 5 ? ", 4K" : "");
  }
  for (int i = 0; i < 9; i++) {
    namep[i] = names[i];
  }
  if (combo(it.label, &s->resolution, namep, 9)) {
    changed();
  }
}

void overlay(PortSettings* s, const Item& it) {
  if (combo(it.label, &s->fps, kCorners, 5)) {
    changed();
  }
  if (s->fps != 0) {
    if (check("Frame rate", &s->overlayFps)) {
      changed();
    }
    ImGui::SameLine();
    if (check("Clock", &s->overlayClock)) {
      changed();
    }
    ImGui::SameLine();
    if (check("Battery", &s->overlayBattery)) {
      changed();
    }
  }
}

// a toggle bound to a PortSettings field, by offset
#define TOGGLE(field)                                                                                              \
  [](PortSettings* s, const Item& it) {                                                                            \
    if (check(it.label, &s->field)) {                                                                              \
      changed();                                                                                                   \
    }                                                                                                              \
  }
#define CHOICE(field, names, count)                                                                                \
  [](PortSettings* s, const Item& it) {                                                                            \
    if (combo(it.label, &s->field, names, count)) {                                                                \
      changed();                                                                                                   \
    }                                                                                                              \
  }
#define PERCENT(field, lo, hi)                                                                                     \
  [](PortSettings* s, const Item& it) {                                                                            \
    if (slider(it.label, &s->field, lo, hi)) {                                                                     \
      changed();                                                                                                   \
    }                                                                                                              \
  }

constexpr const char* kFilters[] = {"Original (smooth)", "Sharp (pixels)"};
constexpr const char* kDisplayModes[] = {"Windowed", "Borderless", "Full screen"};
constexpr const char* kOrientations[] = {"Turn with the device", "Landscape", "Portrait"};
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
constexpr const char* kCues[] = {"Off", "On screen", "On screen and a tap"};
constexpr int kCueCount = 3;
#else
constexpr const char* kCues[] = {"Off", "On screen"};
constexpr int kCueCount = 2;
#endif

bool widescreenOn(const PortSettings* s) { return s->widescreen != 0 || portWidescreenWide(); }
// Widescreen does something only while Aspect ratio is on "Follow Widescreen" (its default)
bool widescreenSwitch(const PortSettings*) {
  const int* aspect = portSettingsFind("aspect_ratio");
  return aspect == nullptr || *aspect == PORT_ASPECT_SWITCH;
}
bool isEurope(const PortSettings*) { return std::strcmp(PORT_GAME_ID, "G8MP01") == 0; }

Item kItems[] = {
    // Display
    {"Display", "Frame rate",
     "Smoother motion on high-refresh screens: extra frames drawn between the game's 60. Uses more power.", 0,
     videoRate, "fps hz 90 120 144 165 240 smooth interpolation", nullptr},
    {"Display", "VSync", "Waits for the screen before showing each frame: no tearing, slightly more input delay.", 0,
     TOGGLE(vsync), "tearing", nullptr},
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
    {"Display", "Display mode",
     "Borderless: the whole screen, switching away at once. Full screen: the screen is the game's alone, at its own "
     "resolution and refresh rate. Keyboard: F11 or Alt+Enter.",
     0, CHOICE(fullscreen, kDisplayModes, 3), "fullscreen full screen window windowed borderless exclusive", nullptr},
#endif
    {"Display", "Widescreen", "16:9 instead of the game's own 4:3. Some rooms and scenes end at the 4:3 edges.",
     0, TOGGLE(widescreen), "aspect ratio 16:9", widescreenSwitch},
    {"Display", "Widescreen HUD at the edges",
     "HP and FP at the left edge; Star Power, Star Points and coins at the right, in the field and in battle. Off: "
     "the 4:3 middle.",
     0, TOGGLE(wideHud), "status bar hud edges", widescreenOn},
    {"Display", "Blurred side bars", "Where the picture doesn't fill the screen, a blurred copy of it instead of black bars.",
     0, TOGGLE(sideBars), "pillarbox black bars", nullptr},
    {"Graphics", "Internal resolution",
     "How sharp the 3D picture is: higher is crisper but works the graphics card harder. Auto matches the window.", 0,
     resolution, "resolution scale sharp 4k", nullptr},
    {"Graphics", "Texture filtering", "The game's textures up close: smooth, as the game draws them, or sharp pixels.", 0, CHOICE(texFilter, kFilters, 2), "pixels smooth sharp", nullptr},
    {"Graphics", "Anti-aliasing", "Smooths jagged edges (4x MSAA); costs a little graphics card time.", 0,
     TOGGLE(msaa), "msaa jaggies edges", nullptr, nullptr, &PortSettings::msaa},
    {"Interface", "Overlay corner", "Shows the frame rate, clock and battery level in the corner you pick.", 0,
     overlay,
     "fps counter clock battery", nullptr},
    {"Graphics", "Wait for graphics to load",
     "Something new on screen waits a moment for its graphics instead of popping in late; a short pause the first "
     "time.",
     0, TOGGLE(noPopIn), "pop-in stutter shaders never skip loading graphics wait", nullptr},
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    {"Display", "Orientation", "Held upright, the picture is at the top and the controls below it.", 0,
     CHOICE(orientation, kOrientations, 3), "portrait landscape rotate", nullptr},
    {"Display", "Keep clear of the notch",
     "Keeps the picture and buttons away from the notch, camera cutout and rounded corners.", 0, TOGGLE(safeArea),
     "safe area island", nullptr},
#endif

    // Audio: port/settings/features/volume.cpp (the mixer, the volume keys)

    // Controls
    {"Controls", "Rumble", "The controller vibrates when the game calls for it: hits, quakes and the like. Off: never.", 0, TOGGLE(rumble), "vibration", nullptr},
    {"Controls", "Rumble strength",
     "How strongly the controller vibrates. The game's own Rumble option on the file screen still applies.", 0,
     PERCENT(rumbleStrength, 0, 100), "vibration", nullptr},
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    {"Controls", "Vibrate without a controller", "The phone or tablet vibrates when no controller can.", 0,
     TOGGLE(phoneRumble), "haptics", nullptr},
    {"Controls", "Haptic tap on button press", "A light buzz each time you press an on-screen button.", 0,
     TOGGLE(touchHaptics), "touch on-screen", nullptr},
    {"Controls", "On-screen controls' opacity", "How see-through the on-screen controls are.", 0,
     PERCENT(touchOpacity, 20, 100), "touch on-screen controls", nullptr},
    {"Controls", "On-screen controls' size", kTouchSizeHelp, 0, PERCENT(touchSize, 50, 200),
     "touch on-screen controls buttons bigger larger smaller", nullptr},
    {"Controls", "Auto-run", "A small push of the on-screen stick is enough to run.", 0, TOGGLE(autoRun),
     "touch stick", nullptr},
    {"Controls", "Fixed stick", "The on-screen stick stays in one place instead of appearing under your thumb.", 0,
     TOGGLE(stickFixed), "touch", nullptr},
    {"Controls", "Tap the picture to press A", "Tapping the game picture presses A.", 0, TOGGLE(tapA), "touch",
     nullptr},
    {"Controls", "Move the on-screen controls",
     "Over the paused game: drag them where you like (each cluster moves together), tap one for its size, "
     "opacity or to hide it, or pick a preset; then Done. Held upright and sideways each keep their own. Holding "
     "the on-screen menu button opens this too.",
     kInGame,
     [](PortSettings*, const Item& it) {
       if (ImGui::Button(it.label)) {
         setOpen(false);
         portTouchEditLayout();
       }
     },
     "touch layout position", nullptr},
#endif
    // the keys and controller buttons: port/settings/features/bindings.cpp

    // Gameplay
    {"Accessibility", "Action command cue",
     "In battle, a ring closes on an {A} button when to press {A} for a Jump (and partners' stomps) and to guard an "
     "enemy jumping at you. Other commands show their own timing.",
     0,
     [](PortSettings* s, const Item& it) {
       s->acCue = s->acCue >= kCueCount ? kCueCount - 1 : s->acCue;
       if (combo(it.label, &s->acCue, kCues, kCueCount)) {
         changed();
       }
     },
     "timing guard superguard battle", nullptr},
    {"Gameplay", "Fast-forward speed", "How fast the game runs while fast-forwarding ({FF}, or >> on screen).",
     0,
     [](PortSettings* s, const Item& it) {
       int ff = s->ffSpeed - 2;
       if (combo(it.label, &ff, kFfSpeeds, 7)) {
         s->ffSpeed = ff + 2;
         changed();
       }
     },
     "speed turbo", nullptr},
    {"Gameplay", "Fast-forward stays on",
     "On: one press starts fast-forward and the next stops it. Off: it lasts only while held.", 0, TOGGLE(ffToggle),
     "turbo toggles hold press", nullptr},
    {"Gameplay", "Text speed", "How fast the game's text appears.", 0, CHOICE(textSpeed, kTextSpeeds, 4), "dialogue messages", nullptr},
    {"Gameplay", "Run speed", "How fast Mario runs. Faster can make some jumps longer than the game intended.",
     kChangesPlay,
     [](PortSettings* s, const Item& it) {
       int run = (s->runSpeed - 100) / 25;
       if (combo(it.label, &run, kRunSpeeds, 3)) {
         s->runSpeed = 100 + run * 25;
         changed();
       }
     },
     "walk move", nullptr},
    {"Gameplay", "Skip the intro",
     "The logos go by quickly and the story opening is skipped (it still plays from the title screen if left "
     "alone).",
     0, TOGGLE(skipIntro), "logos opening", nullptr},
    {"Language", "Text language", "The language of the game's own text.", kNextStart, CHOICE(language, kLanguages, 6),
     "english deutsch francais espanol italiano text", isEurope, nullptr, &PortSettings::language},
    {"Display", "Run at 50 Hz (PAL)", "As on a PAL TV: the game's 50 Hz mode, a little slower. 60 Hz otherwise.",
     kNextStart | kChangesPlay, TOGGLE(pal50Hz), "pal 60 hz eurgb60 refresh", isEurope, nullptr,
     &PortSettings::pal50Hz},

    // Practice
    {"Practice", "Save states", nullptr, kInGame, [](PortSettings*, const Item&) { statesTab(); },
     "states slots f5 f8 load", nullptr},
    {"Practice", "Save warps", nullptr, kInGame, [](PortSettings*, const Item&) { warpTab(); },
     "warp gci practice saves", nullptr},

    // Mods: port/settings/features/mods_manager.cpp

    // Archipelago
    {"Archipelago", "Archipelago", nullptr, 0, [](PortSettings*, const Item&) { archipelagoTab(); },
     "randomizer multiworld seed server", nullptr},

    // General and Saves
    {"General", "Skip the launcher", "Start with the last disc played, without the launcher. It still shows after a crash or when you go Back to the launcher.", 0, TOGGLE(launcherSkip),
     "launcher startup disc", nullptr},
    {"General", "Take a screenshot",
#if defined(__APPLE__) && TARGET_OS_IPHONE
     "Saved to Photos.",
#elif defined(__APPLE__)
     "Saved to Pictures/Paper Cut. {SCREENSHOT} takes one from anywhere.",
#else
     "Saved to Pictures/Paper Cut (a portable copy: Photos beside the saves). {SCREENSHOT} takes one from anywhere.",
#endif
     kInGame,
     [](PortSettings*, const Item& it) {
       if (ImGui::Button(it.label)) {
         setOpen(false);
         portShotRequestUser(); // the next frame, without this page
       }
     },
     "screenshot picture f12 capture", nullptr},
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
    {"General", "Pause in the background", "The game waits while another window has the focus.", 0, TOGGLE(pauseUnfocused), "focus", nullptr},
    {"Controls", "Controllers in the background", "Controllers still work while another window has the focus.", 0, TOGGLE(backgroundInput), "focus gamepad", nullptr},
    // (one name on both pages: it was a checkbox in the Volume mixer here and a row in the Start menu)
    {"Audio", "Mute in the background", "Silent while another window has the focus.", 0, TOGGLE(muteUnfocused), "focus mute sound", nullptr},
    // (the save folder: opened from here on a computer; where it is on a phone, one row under one name)
    {"Saves", "Save folder", "Opens the folder with your saves: the memory cards (one per region) and settings.txt.", 0,
     [](PortSettings*, const Item& it) {
       if (portui::button(it.label)) {
         openFolder(portSettingsUserPath(), "saves");
       }
       openSaid("saves");
     },
     "saves memory card gci folder", nullptr},
#else
    {"Saves", "Save folder", "Saves are in the app's folder (Files app / storage).", 0, nullptr, "memory card gci",
     nullptr},
#endif
#if defined(PORT_CLOUD_SYNC)
    {"Saves", CLOUD_LABEL, nullptr, 0, [](PortSettings* s, const Item&) { cloudSection(s); },
     "icloud cloud sync folder onedrive dropbox google drive syncthing", nullptr},
#endif
    {"General", "Crash reports", "The last crash's report: copy it, or send it on GitHub or as a zip, to whoever is helping you.", 0, [](PortSettings*, const Item&) { crashSection(); }, "crash report bug",
     nullptr},
    {"General", "Report a problem", "Makes one zip of what helps a bug report (shown to you first), then opens GitHub's page for a new issue to attach it to.", 0, [](PortSettings*, const Item&) { reportSection(); },
     "report problem bug issue github zip diagnostics logs make a report file share send settings tester", nullptr},
};

// --- Features' own controls (portSettingsAdd*), for settings they declared
// (portSettingsDeclare): kept here and drawn after the fixed ones of their tab.
struct Extra {
  const char* key;
  int kind; // 0 toggle, 1 choice, 2 slider (sections: portSettingsAddSection)
  const char* const* choices;
  int count, min, max;
  const char* format;
  // a choice made of other settings (portSettingsAddChoiceOf; key: its id, no setting of its own):
  // read from them and written into them, through value, the copy the controls point at, and
  // synced, the choice the keys held when value was last read or written
  int (*get)(void) = nullptr;
  void (*set)(int) = nullptr;
  mutable int value = 0, synced = 0;
};

std::deque<Extra>& extras() {
  static std::deque<Extra> sExtras; // stable addresses: the items point at them
  return sExtras;
}

// a control's value: its declared setting's (nullptr: not declared yet), or a choice of other
// settings' copy, read from them again unless a page's change to it waits for portSettingsApply
int* extraValue(const Extra& e) {
  if (e.get == nullptr) {
    return portSettingsFind(e.key);
  }
  if (e.value == e.synced) {
    e.value = e.synced = e.get();
  }
  return &e.value;
}

std::vector<Item>& extraItems() {
  static std::vector<Item> sItems;
  return sItems;
}

void drawExtra(PortSettings*, const Item& it) {
  const Extra& e = *static_cast<const Extra*>(it.data);
  int* v = extraValue(e);
  if (v == nullptr) {
    // A feature that declares its setting only where it applies (once the
    // game runs) leaves the launcher's Settings tab without it: declared here
    // from the control's range, its lowest value the default, and named in the
    // log so the feature can declare it at start (as display.cpp does).
    const int lo = e.kind == 2 ? e.min : 0;
    const int hi = e.kind == 0 ? 1 : e.kind == 1 ? e.count - 1 : e.max;
    std::fprintf(stderr, "settings: %s declared by the settings page (declare it at start)\n", e.key);
    v = portSettingsDeclare(e.key, lo, lo, hi);
  }
  bool edited = false;
  if (e.kind == 0) {
    edited = check(it.label, v);
    notePlace(it.label);
  } else if (e.kind == 1) {
    // (a phone's memory: the choices it can't hold greyed, and why under it)
    const char* why = nullptr;
    const int maxOk = e.get == nullptr ? portSettingChoiceMax(v, &why) : -1;
    edited = combo(it.label, v, e.choices, e.count, maxOk);
    if (maxOk >= 0 && why != nullptr) {
      note(why);
    }
  } else {
    ImGui::SliderInt(sideLabel(it.label).c_str(), v, e.min, e.max, e.format != nullptr ? portTr(e.format) : "%d");
    edited = ImGui::IsItemDeactivatedAfterEdit();
  }
  if (edited) {
    changed();
    if (SDL_getenv("TTYD_INPUT") != nullptr) { // (tests: the page's change said, as the Start menu's "[pause] set")
      std::printf("[settings] set %s: %d\n", it.label, *v);
      std::fflush(stdout);
    }
  }
}

void addExtra(const char* tab, const char* label, const char* note, unsigned flags, const char* keywords,
              const Extra& e) {
  extras().push_back(e);
  Item it{tab, label, note, flags, drawExtra, keywords, nullptr};
  it.data = &extras().back();
  extraItems().push_back(it);
}

// Each item's place (settings_layout.cpp): its tab, group and order there, for
// the tab it was added to and its label; again whenever items were added.
size_t sPlaced;
void place() {
  if (sPlaced == std::size(kItems) + extraItems().size()) {
    return;
  }
  const auto one = [](Item& it) {
    if (it.declTab == nullptr) {
      it.declTab = it.tab;
    }
    PortSettingsPlaceInfo p;
    if (!portSettingsPlace(it.declTab, it.label, &p) && it.order == 0) {
      // (a new feature's control: shown where its feature says, last; give it a place there)
      static bool sLogged = SDL_getenv("TTYD_SETTINGS_LAYOUT_LOG") != nullptr;
      if (sLogged) {
        std::fprintf(stderr, "settings: \"%s\" (%s) has no place in settings_layout.cpp\n", it.label, it.declTab);
      }
    }
    it.tab = p.tab;
    it.group = p.group;
    it.order = p.order;
    it.isNew = p.isNew != 0;
    it.lab = p.lab;
    it.mode = p.mode;
    it.folded = p.folded != 0;
    it.experimental = p.experimental != 0;
  };
  for (Item& it : kItems) {
    one(it);
  }
  for (Item& it : extraItems()) {
    one(it);
  }
  sPlaced = std::size(kItems) + extraItems().size();
}

// the tabs: the layout's, then any other a feature named
std::vector<std::string> allTabs();

// every item, in its tab's order: by tab, then its place there (the
// unplaced ones last, as they were added)
std::vector<const Item*> allItems() {
  place();
  // (kept until an item is added, as place() keeps their places: sorted again every frame the page was up)
  static std::vector<const Item*> sKept;
  static size_t sKeptN = 0;
  static const Item* sKeptAt = nullptr;
  if (sKeptN == extraItems().size() && sKeptAt == extraItems().data() && !sKept.empty()) {
    return sKept;
  }
  sKeptN = extraItems().size();
  sKeptAt = extraItems().data();
  std::vector<const Item*>& v = sKept;
  v.clear();
  for (const Item& it : kItems) {
    v.push_back(&it);
  }
  for (const Item& it : extraItems()) {
    v.push_back(&it);
  }
  const std::vector<std::string> tabs = allTabs();
  const auto tabAt = [&tabs](const char* tab) {
    return std::find(tabs.begin(), tabs.end(), tab) - tabs.begin();
  };
  std::stable_sort(v.begin(), v.end(), [&tabAt](const Item* a, const Item* b) {
    const auto ta = tabAt(a->tab), tb = tabAt(b->tab);
    return ta != tb ? ta < tb : a->order < b->order;
  });
  return v;
}

std::vector<std::string> allTabs() {
  place();
  const char* order[64];
  const int n = portSettingsTabOrder(order, 64);
  std::vector<std::string> v(order, order + n);
  for (const Item& it : extraItems()) {
    if (std::find(v.begin(), v.end(), it.tab) == v.end()) {
      v.push_back(it.tab);
    }
  }
  return v;
}

// a coloured marker after a setting (next start, changes play, changes saves)
void marker(const char* text, ImU32 bg) {
  const ImVec2 size = ImGui::CalcTextSize(text);
  // (on the line before when it fits, else under it: after a wrapped line it was cut at the page's edge)
  portui::sameLineOr(size.x + ImGui::GetFontSize() * 0.8f);
  const ImVec2 at = ImGui::GetCursorScreenPos();
  const float padX = ImGui::GetFontSize() * 0.4f, padY = ImGui::GetFontSize() * 0.12f;
  const float y = at.y + (ImGui::GetFrameHeight() - size.y) * 0.5f;
  ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(at.x, y - padY), ImVec2(at.x + size.x + padX * 2, y + size.y + padY),
                                            bg, size.y);
  ImGui::GetWindowDrawList()->AddText(ImVec2(at.x + padX, y), IM_COL32(255, 255, 255, 255), text);
  ImGui::Dummy(ImVec2(size.x + padX * 2, ImGui::GetFrameHeight()));
}

// a group's heading on a tab (settings_layout.cpp): its name in the heading
// font, in the curtain's red, over a line
void groupHeading(const char* name, bool first) {
  if (!first) {
    ImGui::Spacing();
    ImGui::Spacing();
  }
  if (gLauncherFonts.heading != nullptr) {
    ImGui::PushFont(gLauncherFonts.heading);
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(kCurtain));
  ImGui::PushTextWrapPos(0.f);
  ImGui::TextUnformatted(portTr(name));
  ImGui::PopTextWrapPos();
  ImGui::PopStyleColor();
  if (gLauncherFonts.heading != nullptr) {
    ImGui::PopFont();
  }
  {
    // (a dotted rule in the stage's gold, as the Play page's)
    const ImVec2 at = ImGui::GetCursorScreenPos();
    const float w = ImGui::GetContentRegionAvail().x;
    ImGui::Dummy(ImVec2(w, std::max(2.f, ImGui::GetFontSize() / 9.f)));
    dottedRule(ImGui::GetWindowDrawList(), at.x, at.x + w, at.y + 1.f, kGold);
  }
  ImGui::Spacing();
}

char sSearch[64];
bool sTabsInGame; // for the features' sections (portSettingsAddSection)

// a next-start setting changed this run: Restart now beside it (a section,
// whose value isn't known here: whenever a game runs)
// a next-start item's value (portRestartWhy's), NULL when it has none
const int* restartValue(PortSettings* s, const Item& it) {
  if (it.field != nullptr) {
    return &(s->*it.field);
  }
  return it.draw == drawExtra && it.data != nullptr ? extraValue(*static_cast<const Extra*>(it.data)) : nullptr;
}

bool restartWanted(PortSettings* s, const Item& it) {
  if (it.field != nullptr) {
    return portRestartPendingFor(&(s->*it.field)) != 0;
  }
  if (it.draw == drawExtra && it.data != nullptr) {
    return portRestartPendingFor(extraValue(*static_cast<const Extra*>(it.data))) != 0;
  }
  return sTabsInGame;
}

// Console-accurate mode (features/console_accurate.cpp): an item it locks
extern "C" int portConsoleAccurateLocked(unsigned flags, const char* key, const char* label);
extern "C" const char* portConsoleAccurateWhy(const char* key, const int* value); // (console_accurate.cpp)
const char* itemKey(const Item& it) {
  if (it.draw == drawExtra && it.data != nullptr) {
    return static_cast<const Extra*>(it.data)->key;
  }
  return std::strcmp(it.label, "Text speed") == 0 ? "text_speed" : std::strcmp(it.label, "Run speed") == 0 ? "run_speed" : nullptr;
}

// a setting kept with each save file now (port/include/port/save_files.h): its note says so
// The per-file settings' values, looked up once and kept until a setting is declared or changes (each key's lookup
// is a walk of every declared setting: asked for every row of every tab, it was most of the settings page's frame,
// 80 ms on a PC, and of the Start menu's Settings rows)
bool perFileValue(const int* v) {
  static std::vector<const int*> sValues;
  static unsigned sSig = 0;
  static bool sMade = false;
  if (v == nullptr) {
    return false;
  }
  const unsigned sig = portSettingsValuesHash(2166136261u);
  if (!sMade || sig != sSig) {
    sMade = true;
    sSig = sig;
    sValues.clear();
    for (int i = 0;; i++) {
      const char* key = portSaveFilesPerFileKeyAt(i);
      if (key == nullptr) {
        break;
      }
      if (const int* at = portSettingsFind(key)) {
        sValues.push_back(at);
      }
      if (const int* at = portSettingsFieldValue(key)) {
        sValues.push_back(at);
      }
    }
    std::sort(sValues.begin(), sValues.end());
  }
  return std::binary_search(sValues.begin(), sValues.end(), v);
}

// A row drawn inside a section's panel, at its top, not as a row of its own (portSettingsSetInside: a mode's options
// in its panel, settings merge 2): its label -> the section's label
std::vector<std::pair<std::string, std::string>>& insideList() {
  static std::vector<std::pair<std::string, std::string>> list;
  return list;
}
// (the list is by label alone, and a holder is only ever on its row's own tab: a row of the same name on another tab
// is not its. Tools' Items went into Graphics' Remake characters panel, a remake piece's name, and so was on no
// page of its own, found only by search: Discord 11-26)
bool sameTab(const Item& a, const Item& b) {
  return a.tab == nullptr || b.tab == nullptr || std::strcmp(a.tab, b.tab) == 0;
}
const char* insideOf(const Item& it) {
  place(); // (each item's tab the one it is shown on, which sameTab compares)
  for (const auto& p : insideList()) {
    if (it.label != nullptr && p.first == it.label) {
      for (const Item& sec : extraItems()) { // (only when that row is there to hold it: a section, or a control)
        if (&sec != &it && sec.label != nullptr && p.second == sec.label && sameTab(sec, it)) {
          return sec.label;
        }
      }
      for (const Item& sec : kItems) { // (or one of the page's own: Save states, settings merge 7)
        if (&sec != &it && sec.label != nullptr && p.second == sec.label && sameTab(sec, it)) {
          return sec.label;
        }
      }
    }
  }
  return nullptr;
}

// Each mode one row that opens its own panel (settings merge 2, on the full page): on the Modes tab a section
// is drawn closed, its name a row to open it, and a mode's options under its switch open from "Options". Opened
// for this page's life, never saved. A search shows every result open. Tests: $TTYD_SETTINGS_PANELS=all or
// <English label>,<label>... opens those; a press ($TTYD_SETTINGS_PRESS) or a focus ($TTYD_SETTINGS_FOCUS) opens
// them all, so the button or row it names is drawn as before.
// a mode's row: on the Modes tab, or added to "Modes" by its feature and listed elsewhere since the regroup
// (Remix on Adventure > Twists, the editors on Tools > Editors: their panels fold as they did)
bool modesRow(const Item& it) {
  const auto modes = [](const char* tab) { return tab != nullptr && std::strcmp(tab, "Modes") == 0; };
  return modes(it.tab) || modes(it.declTab);
}
bool foldTab(const Item& it) {
  return modesRow(it) && sSearch[0] == '\0';
}
std::vector<std::string>& foldOpenList() {
  static std::vector<std::string> list = [] {
    std::vector<std::string> l;
    if (const char* want = SDL_getenv("TTYD_SETTINGS_PANELS")) {
      std::string all(want);
      size_t at = 0;
      while (at <= all.size()) {
        const size_t comma = all.find(',', at);
        const std::string one = all.substr(at, comma == std::string::npos ? std::string::npos : comma - at);
        if (!one.empty()) {
          l.push_back(one);
        }
        if (comma == std::string::npos) {
          break;
        }
        at = comma + 1;
      }
    }
    return l;
  }();
  return list;
}
bool foldIsOpen(const char* label) {
  static const bool sAll = SDL_getenv("TTYD_SETTINGS_PRESS") != nullptr || SDL_getenv("TTYD_SETTINGS_FOCUS") != nullptr;
  const std::vector<std::string>& l = foldOpenList();
  return sAll || std::find(l.begin(), l.end(), std::string("all")) != l.end() ||
         std::find(l.begin(), l.end(), std::string(label)) != l.end();
}
// the fold's row, open or closed as it is; a click (or A, Enter, a tap) flips it. True: open
bool foldRow(const char* id, const char* label, const char* shown, bool framed) {
  const bool was = foldIsOpen(label);
  ImGui::SetNextItemOpen(was, ImGuiCond_Always);
  ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_AllowOverlap;
  if (framed) {
    flags |= ImGuiTreeNodeFlags_Framed | ImGuiTreeNodeFlags_SpanAvailWidth;
  }
  bool open = ImGui::TreeNodeEx(id, flags, "%s", shown);
  if (launcherOverlapPressed() && open == was) {
    open = !was; // (a click that came with the pointer's jump: a frame late, launcher_look.h)
  }
  if (open != was) {
    std::vector<std::string>& l = foldOpenList();
    if (open) {
      l.push_back(label);
    } else {
      l.erase(std::remove(l.begin(), l.end(), std::string(label)), l.end());
    }
    std::fprintf(stdout, "[settings] panel %s: %s\n", open ? "opened" : "closed", label);
    std::fflush(stdout);
  }
  return open;
}

bool placeHidden(const Item& it); // (below)

// The rows drawn inside holder's panel and not as rows of their own (portSettingsSetInside), those shown now: the
// page's own first (Rumble strength in Rumble), then the features', each in the order it was added.
std::vector<const Item*> insideRows(const PortSettings* s, const Item& holder) {
  std::vector<const Item*> rows;
  bool any = false;
  for (const auto& p : insideList()) {
    any = any || (holder.label != nullptr && p.second == holder.label);
  }
  if (!any) {
    return rows;
  }
  const auto one = [&](const Item& in) {
    // (one that needs a game running stays off the launcher's page, in a panel as on a page of its own: Tracks in
    // Jukebox, This file in Achievements)
    if (&in == &holder || (in.shown != nullptr && !in.shown(s)) || (in.shownNow != nullptr && in.shownNow() == 0) ||
        (!sTabsInGame && (in.flags & kInGame) != 0 && (holder.flags & kInGame) == 0) || placeHidden(in)) {
      return;
    }
    const char* in_ = insideOf(in);
    if (in_ != nullptr && std::strcmp(in_, holder.label) == 0) {
      rows.push_back(&in);
    }
  };
  for (const Item& in : kItems) {
    one(in);
  }
  for (const Item& in : extraItems()) {
    one(in);
  }
  return rows;
}

// rows covered by another that shows them already (portSettingsSetCovered): label -> the holder's label
std::vector<std::pair<std::string, std::string>>& coveredList() {
  static std::vector<std::pair<std::string, std::string>> list;
  return list;
}
bool covered(const Item& it) {
  for (const auto& p : coveredList()) {
    if (it.label != nullptr && p.first == it.label) {
      for (const Item& h : extraItems()) {
        if (&h != &it && h.label != nullptr && p.second == h.label) {
          return true;
        }
      }
    }
  }
  return false;
}

// a plain row's setting's value (port/include/port/changed_settings.h: its "changed" marker and Reset), or nullptr: a
// section, a choice of other settings (no default of its own), a built-in row not known by its key
int* itemValue(PortSettings* s, const Item& it) {
  if (it.section) {
    return nullptr;
  }
  if (it.draw == drawExtra && it.data != nullptr) {
    const Extra& e = *static_cast<const Extra*>(it.data);
    return e.get == nullptr ? extraValue(e) : nullptr;
  }
  if (it.field != nullptr) {
    return &(s->*it.field);
  }
  const char* key = itemKey(it);
  return key != nullptr ? portSettingsFieldValue(key) : nullptr;
}

void drawItem(PortSettings* s, const Item& it) {
  ImGui::PushID(it.label);
  // a replay (recording or playing): this page's changes are no input, so what changes play
  // stays as the run began
  const bool runLocked = (it.flags & kChangesPlay) != 0 && portReplayActive();
  // (a choice of other settings: its copy, which portSettingWhyLocked knows by portSettingsChoiceOfValue)
  const Extra* ex = it.draw == drawExtra && it.data != nullptr ? static_cast<const Extra*>(it.data) : nullptr;
  // (console-accurate mode's remake rows, the Soundtrack's choice among them, also by their value)
  const bool acLocked =
      !runLocked && (portConsoleAccurateLocked(it.flags, itemKey(it), it.label) != 0 ||
                     (ex != nullptr && ex->get != nullptr && portConsoleAccurateWhy(nullptr, extraValue(*ex)) != nullptr));
  const char* why = ex != nullptr && ex->get != nullptr ? portSettingWhyLocked(extraValue(*ex))
                    : itemKey(it) != nullptr        ? portSettingWhyLocked(portSettingsFind(itemKey(it)))
                                                    : nullptr;
  const bool locked = runLocked || acLocked || why != nullptr;
  ImGui::BeginDisabled(locked);
  if (it.draw != nullptr) {
    // tests: $TTYD_SETTINGS_FOCUS=<English label>: the controller's focus put on that row once, the cursor shown,
    // as D-pad steps would leave it, so a script presses A on a row by its name instead of counting steps (rows
    // move between pages; a section row's switch is its first item, not its last)
    static const char* sFocusWant = SDL_getenv("TTYD_SETTINGS_FOCUS");
    static int sFocusAsked; // 0: not yet, 1: asked (it lands within a frame or two), 2: landed
    static ImGuiID sFocusFrom;
    const bool focusRow = sFocusWant != nullptr && sFocusAsked < 2 && std::strcmp(it.label, sFocusWant) == 0;
    if (focusRow && sFocusAsked == 0 && !locked) {
      sFocusFrom = ImGui::GetFocusID();
      ImGui::SetKeyboardFocusHere();
      ImGui::SetNavCursorVisible(true);
      sFocusAsked = 1;
    }
    it.draw(s, it);
    // tests ($TTYD_SETTINGS_TABS_LOG): the row the controller's or keyboard's focus is on, said as it gets there
    // (a script's D-pad steps to a row are checked by its log, not counted by eye)
    static const bool sFocusLog = SDL_getenv("TTYD_SETTINGS_TABS_LOG") != nullptr;
    static const char* sFocusOn;
    bool landed = false;
    if (focusRow && sFocusAsked == 1 && ImGui::GetFocusID() != 0 && ImGui::GetFocusID() != sFocusFrom) {
      sFocusAsked = 2;
      landed = true;
      ImGui::SetNavCursorVisible(true);
      if (ImGui::GetActiveID() != 0 && ImGui::GetInputTextState(ImGui::GetActiveID()) != nullptr) {
        // (focus landed on a text field, which the focus call also starts typing in: the cursor only, as D-pad
        // steps leave it; r60: the Practice states row's folder field opened the on-screen keyboard)
        ImGui::ClearActiveID();
      }
    }
    if (sFocusLog && sFocusOn != it.label && (landed || ImGui::IsItemFocused())) {
      sFocusOn = it.label;
      std::fprintf(stdout, "[settings] focus: %s\n", it.label);
      std::fflush(stdout);
    }
  } else {
    ImGui::TextUnformatted(portTr(it.label));
  }
  ImGui::EndDisabled();
  // greyed: why, under it (it was greyed with no reason)
  if (locked && !it.section) {
    note(why != nullptr ? why
         : runLocked ? "Not during a replay: what changes play stays as the run began."
         : portConsoleAccurateWhy(itemKey(it), ex != nullptr && ex->get != nullptr ? extraValue(*ex) : nullptr) != nullptr
             ? portConsoleAccurateWhy(itemKey(it), ex != nullptr && ex->get != nullptr ? extraValue(*ex) : nullptr)
             : "Console-accurate mode is on: these stay as on the console until it is off.");
  }
  // markers after a one-line control (sections draw their own lines)
  if (it.flags & kNextStart) {
    marker(portTr("next start"), IM_COL32(52, 104, 178, 255));
    if (restartWanted(s, it)) {
      portRestartButton();
    }
    if (const char* why = portRestartWhy(restartValue(s, it))) {
      note(why); // (why it can't apply while playing: port/include/port/restart.h)
    }
  }
  // (a section's go under its heading, portSettingsAddSection: after its last line they sat beside whatever
  // that was, the daily board's last runner)
  if ((it.flags & kChangesPlay) && !it.section) {
    marker(portTr("changes play"), IM_COL32(206, 112, 22, 255));
  }
  if ((it.flags & kChangesSaves) && !it.section) {
    marker(portTr("changes saves"), IM_COL32(196, 32, 42, 255));
  }
  if (it.isNew && !it.section) {
    marker(portTr("new"), IM_COL32(46, 140, 70, 255));
  }
  // not played end to end yet (port/include/port/labs.h): a section's (a mode's) too, after its lines
  if (it.experimental) {
    marker(portTr(PORT_EXPERIMENTAL_WORD), IM_COL32(176, 90, 0, 255));
  }
  // off its default (port/include/port/changed_settings.h): marked, with Reset; changed since the page opened over
  // a game, Try it (port/include/port/try_changes.h: the page closes to show it, then Keep or Undo)
  if (int* v = itemValue(s, it); v != nullptr && !locked && portSettingChanged(v)) {
    marker(portTr("changed"), IM_COL32(84, 64, 150, 255));
    portui::sameLineOrButton(portTrLabel("Reset##changed_reset"));
    if (ImGui::SmallButton(portTrLabel("Reset##changed_reset"))) {
      portSettingReset(v);
    }
    if (portTryChangesOffered(v)) {
      portui::sameLineOrButton(portTrLabel("Try it##try_changes"));
      if (ImGui::SmallButton(portTrLabel("Try it##try_changes"))) {
        portSettingsToggle(); // (closed: the change shows in play, then its card)
      }
    }
  } else if (v != nullptr && !locked && portTryChangesOffered(v)) {
    portui::sameLineOrButton(portTrLabel("Try it##try_changes"));
    if (ImGui::SmallButton(portTrLabel("Try it##try_changes"))) {
      portSettingsToggle();
    }
  }
  // what a mode needs before it plays (port/include/port/mode_tags.h, Plan 2 G3): "2+ players", "new file"...
  if (modesRow(it)) {
    char tags[160];
    if (portModeTags(it.label, tags, sizeof(tags), 0, 0) > 0) {
      marker(tags, IM_COL32(112, 84, 58, 255));
    }
  }
  if (it.note != nullptr) {
    note(it.note);
  }
  if (it.draw == drawExtra && it.data != nullptr && perFileValue(extraValue(*static_cast<const Extra*>(it.data)))) {
    note("Saved with this save file.");
  }
  if (it.below != nullptr) {
    it.below(sTabsInGame ? 1 : 0); // (the row's own lists and buttons, part of the one row)
  }
  if (!it.section && it.label != nullptr) { // (a control's own options, under it: portSettingsSetInside)
    const std::vector<const Item*> inside = insideRows(s, it);
    bool open = true;
    if (!inside.empty() && foldTab(it)) { // (closed until "Options" opens them, a mode's)
      ImGui::Indent();
      open = foldRow("##options", it.label, portTr("Options"), false);
      ImGui::Unindent();
    }
    for (const Item* in : inside) {
      if (!open) {
        break;
      }
      ImGui::Indent();
      drawItem(s, *in);
      ImGui::Unindent();
    }
  }
  ImGui::Spacing();
  ImGui::PopID();
}

// The Multiplayer rows that need a game running are the game's alone: the launcher's Settings tab (inGame false)
// has none of them, not as rows and not in its search (the players' seats and controllers, the room, its
// diagnostics; Players before one crashed). Every other Multiplayer row, the privacy ones among them (Paper notes,
// Paper echoes, Direct connection, About online), is set from the launcher too, as on the full page. The
// title menu's Multiplayer, the Start menu's tab and this page in the game keep them all.
bool launcherHides(const Item& it, bool inGame) {
  if (inGame) {
    return false;
  }
  const auto multi = [](const char* tab) { return tab != nullptr && std::strcmp(tab, "Multiplayer") == 0; };
  if (!multi(it.tab) && !multi(it.declTab)) {
    return false;
  }
  static const char* const kNeedsGame[] = {"Players", "Online room", "Online diagnostics"};
  for (const char* label : kNeedsGame) {
    if (it.label != nullptr && std::strcmp(it.label, label) == 0) {
      return true;
    }
  }
  return (it.flags & kInGame) != 0;
}

// a row hidden now: its Lab is off, or its mode's own switch (portSettingsPlaceHidden: never while the mode runs)
bool placeHidden(const Item& it) {
  if (it.folded) {
    return true;
  }
  if (it.lab == nullptr && it.mode == nullptr) {
    return false;
  }
  PortSettingsPlaceInfo p{};
  p.lab = it.lab;
  p.mode = it.mode;
  return portSettingsPlaceHidden(&p) != 0;
}

// Experimental (port/include/port/labs.h): a feature's rows only while its switch, if it has one, is on.
bool visible(const PortSettings* s, const Item& it, bool inGame) {
  return !launcherHides(it, inGame) && (inGame || !(it.flags & kInGame)) && (it.shown == nullptr || it.shown(s)) &&
         (it.shownNow == nullptr || it.shownNow() != 0) && !placeHidden(it);
}

// UTF-8 put in one case for search: lower case, and Latin-1's accented letters
// as their plain ones ("Über", "uber" and "ÜBER" all find "über"); Latin
// Extended-A, Greek and Cyrillic lower-cased too
void appendUtf8(std::string& out, uint32_t c) {
  if (c < 0x80) {
    out += char(c);
  } else if (c < 0x800) {
    out += char(0xC0 | (c >> 6));
    out += char(0x80 | (c & 0x3F));
  } else if (c < 0x10000) {
    out += char(0xE0 | (c >> 12));
    out += char(0x80 | ((c >> 6) & 0x3F));
    out += char(0x80 | (c & 0x3F));
  } else {
    out += char(0xF0 | (c >> 18));
    out += char(0x80 | ((c >> 12) & 0x3F));
    out += char(0x80 | ((c >> 6) & 0x3F));
    out += char(0x80 | (c & 0x3F));
  }
}

std::string searchFold(const std::string& s) {
  // U+00C0..U+00FF as plain lower-case letters (0: kept, lower-cased)
  static const char kLatin1[] = "aaaaaaaceeeeiiii" "dnooooo\0ouuuuyts" // C0..DF (D7 ×, DE þ, DF ß kept)
                                "aaaaaaaceeeeiiii" "dnooooo\0ouuuuyty"; // E0..FF (F7 ÷)
  std::string out;
  out.reserve(s.size());
  for (size_t i = 0; i < s.size();) {
    const unsigned char b = static_cast<unsigned char>(s[i]);
    uint32_t c = b;
    size_t len = 1;
    if (b >= 0xC0 && b < 0xE0 && i + 1 < s.size()) {
      c = (b & 0x1F) << 6 | (s[i + 1] & 0x3F);
      len = 2;
    } else if (b >= 0xE0 && b < 0xF0 && i + 2 < s.size()) {
      c = (b & 0x0F) << 12 | (s[i + 1] & 0x3F) << 6 | (s[i + 2] & 0x3F);
      len = 3;
    } else if (b >= 0xF0 && i + 3 < s.size()) {
      c = (b & 0x07) << 18 | (s[i + 1] & 0x3F) << 12 | (s[i + 2] & 0x3F) << 6 | (s[i + 3] & 0x3F);
      len = 4;
    }
    i += len;
    if (c < 0x80) {
      out += char(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
      continue;
    }
    if (c >= 0xC0 && c <= 0xFF && c != 0xDE && c != 0xDF && c != 0xFE && kLatin1[c - 0xC0] != '\0') {
      out += kLatin1[c - 0xC0];
      continue;
    }
    if (c == 0xDE) {
      c = 0xFE; // Þ þ
    } else if ((c >= 0x100 && c <= 0x137) || (c >= 0x14A && c <= 0x177)) {
      c |= 1; // (Latin Extended-A: capital even, small odd)
    } else if ((c >= 0x139 && c <= 0x148) || (c >= 0x179 && c <= 0x17E)) {
      c += c & 1; // (capital odd, small even)
    } else if ((c >= 0x391 && c <= 0x3A9) || (c >= 0x410 && c <= 0x42F)) {
      c += 0x20; // Greek, Cyrillic
    } else if (c >= 0x400 && c <= 0x40F) {
      c += 0x50; // Cyrillic Ѐ..Џ
    }
    appendUtf8(out, c);
  }
  return out;
}

// an item's words, folded: kept until the menu language, the pick's name or a
// pack's text changes (search runs every frame over hundreds of items)
unsigned sHayGen = 1; // (counts the words made again: matches' kept answers go with them)
const std::string& haystack(const Item& it) {
  struct Hay {
    const char* label;
    const char* shownLabel;
    int lang;
    std::string text;
  };
  static std::unordered_map<const Item*, Hay> sHay;
  const int lang = portTrLanguage();
  const char* shown = portTr(it.label); // (a pack reloaded or Play as changed: another text)
  Hay& h = sHay[&it];
  if (h.label == it.label && h.shownLabel == shown && h.lang == lang) {
    return h.text;
  }
  std::string hay = std::string(it.tab) + " " + it.label + " " + (it.note ? it.note : "") + " " +
                    (it.keywords ? it.keywords : "") + " " + portTr(it.tab) + " " + shown + " " +
                    (it.note ? portTr(it.note) : "");
  if (it.group != nullptr) { // (its page's name finds it too)
    hay += std::string(" ") + it.group + " " + portTr(it.group);
  }
  if (it.declTab != nullptr && std::strcmp(it.declTab, it.tab) != 0) {
    // (and the tab it was on before the regroup: "Enhancements", "Practice", "Gameplay" still find their rows)
    hay += std::string(" ") + it.declTab + " " + portTr(it.declTab);
  }
  h.label = it.label;
  h.shownLabel = shown;
  h.lang = lang;
  h.text = searchFold(hay);
  sHayGen++;
  return h.text;
}

// case-insensitive: every word of query is in the item's words
// (the query folded once per query, and each item's answer kept until the query or any item's words change: the
// results ask every item every frame)
bool matches(const Item& it, const char* query) {
  static std::string sRaw, sFolded;
  static unsigned sQueryGen = 1;
  {
    // "changed" (or the menu language's word): the settings off their defaults (port/include/port/changed_settings.h),
    // asked every time (a value, not the words, decides)
    static std::string sAsked;
    static bool sChanged;
    if (sAsked != query) {
      sAsked = query;
      sChanged = portSettingsChangedQuery(query) != 0;
    }
    if (sChanged) {
      const int* v = itemValue(portSettings(), it);
      return v != nullptr && portSettingChanged(v);
    }
  }
  if (sRaw != query) {
    sRaw = query;
    sFolded = searchFold(sRaw);
    sQueryGen++;
  }
  struct Answer {
    unsigned queryGen, hayGen;
    bool hit;
  };
  static std::unordered_map<const Item*, Answer> sAnswers;
  const std::string& hay = haystack(it);
  Answer& a = sAnswers[&it];
  if (a.queryGen == sQueryGen && a.hayGen == sHayGen) {
    return a.hit;
  }
  a.queryGen = sQueryGen;
  a.hayGen = sHayGen;
  a.hit = false;
  const std::string& q = sFolded;
  size_t at = 0;
  while (at < q.size()) {
    while (at < q.size() && q[at] == ' ') {
      at++;
    }
    const size_t end = std::min(q.find(' ', at), q.size());
    if (end > at && hay.find(q.substr(at, end - at)) == std::string::npos) {
      return false;
    }
    at = end;
  }
  a.hit = true;
  return true;
}

// What the page shows (portSettingsTabs): the tab, and the page of it (one of the tab's groups,
// settings_layout.cpp; empty: its first). File-wide, so a tab named from outside (portSettingsOpenAt,
// portSettingsShowTab) and a test's row (portSettingsRowAt) can turn to it.
std::string sShownTab, sShownPage;
bool sListShown = true; // a narrow page (a phone held upright): the list of tabs is up, not a tab's page
bool sNarrowNow;        // the page was narrow when last drawn (portSettingsLauncherBack)

// a row's page of its tab: its group; General's More for one with none (not listed)
const char* pageOf(const Item& it) {
  return it.group != nullptr ? it.group : "More";
}

// drawn as a row of its page now (not hidden, not inside another row's panel, not covered by one)
bool onPage(const PortSettings* s, const Item& it, bool inGame) {
  return visible(s, it, inGame) && insideOf(it) == nullptr && !covered(it);
}

// Where the row labelled label (English) is drawn: its tab and page, or its holder's when it is inside a
// panel. False when no control has that label.
bool rowPage(const char* label, std::string* tab, std::string* page) {
  place();
  const auto look = [](const char* l) -> const Item* {
    for (const Item& it : kItems) {
      if (it.label != nullptr && std::strcmp(it.label, l) == 0) {
        return &it;
      }
    }
    for (const Item& it : extraItems()) {
      if (it.label != nullptr && std::strcmp(it.label, l) == 0) {
        return &it;
      }
    }
    return nullptr;
  };
  const Item* it = label != nullptr ? look(label) : nullptr;
  if (it == nullptr) {
    return false;
  }
  if (const char* holder = insideOf(*it)) {
    if (const Item* h = look(holder)) {
      it = h;
    }
  }
  *tab = it->tab;
  *page = pageOf(*it);
  return true;
}

// a page of a tab, by their English names (settings_layout.cpp)
bool isPage(const char* tab, const std::string& page) {
  const char* pages[16];
  const int n = portSettingsTabPages(tab, pages, 16);
  for (int i = 0; i < n; i++) {
    if (page == pages[i]) {
      return true;
    }
  }
  return false;
}

// The page turned to a place named from outside ($TTYD_SETTINGS_TAB, portSettingsOpenAt, portSettingsShowTab):
// "Graphics", "Graphics/Quality", and every name of before the regroup: an old tab or Enhancements page
// ("Practice", "Paper Mario 64": the tab and page that took most of it, portSettingsTabAlias) or an old path
// ending in a row's label ("Enhancements/Field/Fast travel": the row's own page, found by its label alone).
void showNamed(const std::string& want) {
  std::vector<std::string> parts;
  size_t from = 0;
  while (from <= want.size()) {
    size_t cut = want.find('/', from);
    if (cut == std::string::npos) {
      cut = want.size();
    }
    std::string part = want.substr(from, cut - from);
    while (!part.empty() && part.front() == ' ') {
      part.erase(part.begin());
    }
    while (!part.empty() && part.back() == ' ') {
      part.pop_back();
    }
    if (!part.empty()) {
      parts.push_back(part);
    }
    from = cut + 1;
  }
  std::string tab, page;
  const char* first = parts.empty() ? nullptr : portSettingsTabAlias(parts[0].c_str());
  // ("Enhancements/Field": the old page, not the Remake rules' row "Field")
  const bool oldPage = parts.size() >= 2 && parts[parts.size() - 2] == "Enhancements" &&
                       portSettingsTabAlias(parts.back().c_str()) != nullptr;
  bool found = false;
  if (parts.size() == 2 && first != nullptr && isPage(first, parts[1])) {
    tab = first; // ("Tab/Page")
    page = parts[1];
    found = true;
  } else if (parts.size() >= 2 && !oldPage) {
    found = rowPage(parts.back().c_str(), &tab, &page); // (a path to a row: where the row is now)
  }
  if (!found) {
    for (size_t i = parts.size(); i-- > 0;) { // (the last part that names a tab, old or new: "Enhancements/Field")
      if (const char* now = portSettingsTabAlias(parts[i].c_str())) {
        const char* to = portSettingsTabAliasPage(parts[i].c_str());
        tab = now;
        page = to != nullptr ? to : "";
        if (i + 1 < parts.size() && isPage(now, parts[i + 1])) {
          page = parts[i + 1];
        }
        break;
      }
    }
    if (tab.empty() && (parts.size() != 1 || !rowPage(parts[0].c_str(), &tab, &page))) {
      tab = want; // (no such tab: the page shows its first, and a test's log says "not there")
      page.clear();
    }
  }
  sShownTab = tab;
  sShownPage = page;
  sListShown = false;
}

} // namespace

void portui::notePlaceHere(const char* name) {
  if (name != nullptr) {
    notePlace(std::string(name));
  }
}

void portSettingsTabs(bool inGame) {
  PortSettings* s = portSettings();
  sTabsInGame = inGame;
  portRestartPending(); // (the values this run began with, before any is changed here)
  static bool sSearchSet;
  if (!sSearchSet) {
    sSearchSet = true;
    if (const char* want = SDL_getenv("TTYD_SETTINGS_SEARCH")) { // tests: a search typed from the start
      std::snprintf(sSearch, sizeof(sSearch), "%s", want);
    }
  }
  // A short page (the launcher on a phone held sideways: its card a few lines tall): the search field heads the
  // list of tabs instead of a line of its own, and the page's name isn't repeated under its lit strip button, so
  // the rows get the height (the polish pass, 11-23: the card showed about two rows)
  const bool shortPage = !inGame && ImGui::GetContentRegionAvail().y < ImGui::GetFontSize() * 18.f &&
                         ImGui::GetContentRegionAvail().x >= ImGui::GetFontSize() * 26.f;
  const auto searchField = [](float width) {
    // tests: $TTYD_SETTINGS_FOCUS=Search: the field taken for typing once, as a click on it does, so a script's
    // keyboard letters ("dev text") go into it
    static const char* sFocusWant = SDL_getenv("TTYD_SETTINGS_FOCUS");
    static bool sFocused;
    if (!sFocused && sFocusWant != nullptr && std::strcmp(sFocusWant, "Search") == 0) {
      sFocused = true;
      ImGui::SetKeyboardFocusHere();
    }
    ImGui::SetNextItemWidth(width);
    ImGui::InputTextWithHint("##search", portTr("Search settings"), sSearch, sizeof(sSearch));
  };
  if (!shortPage) {
    searchField(std::min(ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 18.f));
    if (sSearch[0] != '\0') {
      ImGui::SameLine();
      if (ImGui::Button(trl("Clear"))) {
        sSearch[0] = '\0';
      }
    } else {
      // the settings off their defaults, as the search's "changed" (port/include/port/changed_settings.h)
      portui::sameLineOrButton(portTrLabel("Changed##search_changed"));
      if (ImGui::Button(portTrLabel("Changed##search_changed"))) {
        std::snprintf(sSearch, sizeof(sSearch), "%s", portTr("changed"));
      }
    }
    ImGui::Spacing();
  }
  const auto results = [&]() {
    // the results, under the names of their tabs (labels above their controls on a narrow page: sideLabel)
    sNarrowPage = ImGui::GetContentRegionAvail().x < ImGui::GetFontSize() * 26.f;
    ImGui::BeginChild("results", ImVec2(0, 0));
    ImGui::PushItemWidth(ImGui::GetFontSize() * 16.f);
    int found = 0;
    const std::vector<const Item*> items = allItems();
    // Only the rows in view, and a view's height either side (the hand's next steps), are drawn; the rest stand in
    // at their last drawn height (a guess until drawn once). Playtest2 (#testers 11-24, "typing in the search lags
    // the game"): each letter typed drew every matching row each frame, sections and all; one letter matched 459
    // rows, the game at 9 fps behind the page and the launcher's frames 83 ms of work.
    static std::unordered_map<const Item*, float> sRowH;
    static float sRowHFor = -1.f; // (the heights' page width, letter size and language: any change, measured again)
    const float rowHFor = ImGui::GetContentRegionAvail().x * 4096.f + ImGui::GetFontSize() * 64.f + portTrLanguage();
    if (rowHFor != sRowHFor) {
      sRowH.clear();
      sRowHFor = rowHFor;
    }
    const float viewTop = ImGui::GetScrollY(), viewH = ImGui::GetWindowHeight();
    const float gap = ImGui::GetStyle().ItemSpacing.y;
    static const bool sTests = SDL_getenv("TTYD_INPUT") != nullptr;
    for (const std::string& tab : allTabs()) {
      const char* header = nullptr; // the page whose name the results are under now
      for (const Item* it : items) {
        if (tab != it->tab || !matches(*it, sSearch) || !visible(s, *it, inGame)) {
          continue;
        }
        if (header == nullptr || std::strcmp(header, pageOf(*it)) != 0) { // (under "Graphics > Quality")
          header = pageOf(*it);
          const std::string title = std::string(portTr(tab.c_str())) + " > " + portTr(header);
          sTabHeadY = ImGui::GetCursorPosY(); // (testPress)
          noteHead(sTabHeadY);
          dottedSeparatorText(title.c_str());
        }
        const float y = ImGui::GetCursorPosY();
        const auto known = sRowH.find(it);
        const float h = known != sRowH.end() ? known->second : ImGui::GetFrameHeightWithSpacing() * 2.f;
        const bool away = y + h < viewTop - viewH || y > viewTop + 2.f * viewH;
        if (away && sScrollTo != it->label) {
          ImGui::Dummy(ImVec2(1.f, std::max(h - gap, 0.f)));
          if (sTests) {
            notePlace(it->label); // (a script's row out of view: which way it is, scrolled to as a player would)
          }
        } else {
          drawItem(s, *it);
          sRowH[it] = ImGui::GetCursorPosY() - y;
        }
        found++;
      }
    }
    if (found == 0) {
      note("No setting matches.");
    }
    static bool sSearchLogged[2];
    if (SDL_getenv("TTYD_SETTINGS_TABS_LOG") != nullptr && !sSearchLogged[inGame]) { // tests: what a search finds
      sSearchLogged[inGame] = true;
      std::string in;
      for (const std::string& tab : allTabs()) {
        for (const Item* it : items) {
          if (tab == it->tab && visible(s, *it, inGame) && matches(*it, sSearch)) {
            in += (in.empty() ? "" : ", ") + tab;
            break;
          }
        }
      }
      std::fprintf(stdout, "[settings] search \"%s\" on the %s page: %d found (in: %s)\n", sSearch,
                   inGame ? "game's" : "launcher's", found, in.c_str());
    }
    pressRoom();
    scrollFade();
    ImGui::PopItemWidth();
    ImGui::EndChild();
    sNarrowPage = false;
  };
  if (sSearch[0] != '\0' && !shortPage) {
    results();
    return;
  }
  // The tabs down the side under their two headings, the chosen tab's pages on a strip beside them and one page
  // of it under the strip (settings_layout.cpp: a tab's pages are its groups), as the Start menu shows them
  const std::vector<const Item*> items = allItems();
  std::vector<std::string> tabs;
  for (const std::string& tab : allTabs()) {
    for (const Item* it : items) {
      if (tab == it->tab && visible(s, *it, inGame)) {
        tabs.push_back(tab); // e.g. not Multiplayer before a game runs
        break;
      }
    }
  }
  static bool sWantMissing = false; // tests: $TTYD_SETTINGS_TAB named no tab, old or new
  if (sShownTab.empty()) {
    const char* want = SDL_getenv("TTYD_SETTINGS_TAB"); // tests: the tab shown first ("Tab", "Tab/Page", an old path)
    if (want != nullptr && want[0] != '\0') {
      showNamed(want);
      sWantMissing = std::find(tabs.begin(), tabs.end(), sShownTab) == tabs.end();
    } else {
      sShownTab = "Display";
    }
    if (const char* page = SDL_getenv("TTYD_SETTINGS_PAGE")) { // tests: its page shown first
      sShownPage = page;
      sListShown = false;
    }
    if (SDL_getenv("TTYD_SETTINGS_PRESS") != nullptr || SDL_getenv("TTYD_SETTINGS_WALK") != nullptr) {
      sListShown = false; // tests: a button pressed by name is on a page, never on the narrow page's list
    }
    // tests: $TTYD_SETTINGS_FOCUS names a row: its page shown, wherever the regroup put it
    if (const char* focus = SDL_getenv("TTYD_SETTINGS_FOCUS")) {
      std::string tab, page;
      if (rowPage(focus, &tab, &page)) {
        sShownTab = tab;
        sShownPage = page;
        sListShown = false;
      }
    }
  }
  if (tabs.empty()) {
    return;
  }
  if (!sOpenAt.empty()) {
    showNamed(sOpenAt);
    sOpenAt.clear();
  }
  if (std::find(tabs.begin(), tabs.end(), sShownTab) == tabs.end()) {
    sShownTab = tabs.front();
    sShownPage.clear();
  }
  // a controller's triggers step through the tabs; in the game its shoulder buttons step through the tab's
  // pages (in the launcher those switch the launcher's own tabs)
  const int count = static_cast<int>(tabs.size());
  // tests: $TTYD_SETTINGS_WALK=1, the page open: each tab in turn, page by page, a capture of each screenful
  // from the top (portShotRequest "full_<n>_<tab>_<part>"; with $TTYD_SHOT_UI, the page itself too)
  static int sWalk = SDL_getenv("TTYD_SETTINGS_WALK") != nullptr ? 0 : -1; // the tab walked, or -1
  static int sWalkWait = 60, sWalkPart = 0, sWalkPage = 0;
  static float sWalkScroll = -1.f; // a scroll for the page's list to take, or -1
  static bool sWalkShot = false;   // this view's picture asked for: next, the next view (once it was taken)
  // $TTYD_SETTINGS_WALK=<a tab's English name> (not "1"): that tab only, its captures "walk_<tab>_<part>" (a
  // name a scenario can expect, whatever the tab's place in the order); an old tab's name: the tab it became
  static const char* sWalkOnly = [] {
    const char* w = SDL_getenv("TTYD_SETTINGS_WALK");
    return w != nullptr && std::strcmp(w, "1") != 0 && w[0] != '\0' ? w : nullptr;
  }();
  // (0.6.0's 13 tabs: an old tab's name that is one page of a tab now, "Your games" on Games and mods: that page
  // alone, its captures and its line still under its own name, as the scenarios from before expect)
  static bool sWalkOnePage = false;
  static bool sWalkPlaced = false;
  if (sWalkOnly != nullptr && !sWalkPlaced) {
    sWalkPlaced = true;
    const char* now = portSettingsTabAlias(sWalkOnly);
    const auto it = std::find(tabs.begin(), tabs.end(), std::string(now != nullptr ? now : sWalkOnly));
    sWalk = it != tabs.end() ? static_cast<int>(it - tabs.begin()) : count;
    if (it == tabs.end()) {
      std::fprintf(stdout, "[walk] settings page: no tab %s\n", sWalkOnly);
    }
  }
  bool walkShot = false;
  const bool walking = sWalk >= 0 && sWalk < count;
  if (walking) {
    sShownTab = tabs[sWalk];
    sListShown = false;
    if (sWalkWait > 0) {
      sWalkWait--;
    } else {
      walkShot = true;
    }
  }
  int at = static_cast<int>(std::find(tabs.begin(), tabs.end(), sShownTab) - tabs.begin());
  // (Mods > Browse's list pages with the triggers: L1 and R1 step the tabs there)
  const bool triggers = !modbrowse::takesTriggers();
  int pageStep = 0;
  if ((triggers && ImGui::IsKeyPressed(ImGuiKey_GamepadL2, false)) ||
      (inGame && !triggers && ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false))) {
    sShownTab = tabs[(at + count - 1) % count];
    sShownPage.clear();
    sListShown = false;
  } else if ((triggers && ImGui::IsKeyPressed(ImGuiKey_GamepadR2, false)) ||
             (inGame && !triggers && ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false))) {
    sShownTab = tabs[(at + 1) % count];
    sShownPage.clear();
    sListShown = false;
  } else if (inGame && triggers && ImGui::IsKeyPressed(ImGuiKey_GamepadL1, false)) {
    pageStep = -1;
  } else if (inGame && triggers && ImGui::IsKeyPressed(ImGuiKey_GamepadR1, false)) {
    pageStep = 1;
  }
  at = static_cast<int>(std::find(tabs.begin(), tabs.end(), sShownTab) - tabs.begin());
  // the tab's pages that have a row to show now, in the table's order
  const auto pagesOf = [&](const std::string& tab) {
    std::vector<std::string> pages;
    for (const Item* it : items) {
      if (tab == it->tab && onPage(s, *it, inGame) &&
          std::find(pages.begin(), pages.end(), pageOf(*it)) == pages.end()) {
        pages.push_back(pageOf(*it));
      }
    }
    return pages;
  };
  std::vector<std::string> pages = pagesOf(sShownTab);
  if (pages.empty()) {
    pages.push_back("More"); // (every row of it inside another tab's panels: an empty page, never none)
  }
  if (walking) {
    if (sWalkOnly != nullptr && !sWalkOnePage && sWalkPart == 0 && sShownTab != sWalkOnly) {
      const auto pg = std::find(pages.begin(), pages.end(), std::string(sWalkOnly));
      if (pg != pages.end()) {
        sWalkPage = static_cast<int>(pg - pages.begin());
        sWalkOnePage = true;
      }
    }
    sShownPage = pages[std::min(sWalkPage, static_cast<int>(pages.size()) - 1)];
  }
  if (std::find(pages.begin(), pages.end(), sShownPage) == pages.end()) {
    sShownPage = pages.front();
  }
  if (pageStep != 0) {
    const int n = static_cast<int>(pages.size());
    const int p = static_cast<int>(std::find(pages.begin(), pages.end(), sShownPage) - pages.begin());
    sShownPage = pages[(p + pageStep + n) % n];
  }
  // tests: $TTYD_SETTINGS_PRESS names a button that was on this tab before the regroup and is on another page
  // now: while it has never been drawn, the pages are tried in turn (each a moment), once around
  static const bool sPressHunt = SDL_getenv("TTYD_SETTINGS_PRESS") != nullptr;
  static int sHuntWait = 0, sHuntSteps = 0;
  static std::string sHuntTab, sHuntPage;
  if (sPressHunt && !sPressSeen && sHuntSteps >= 0) {
    if (sHuntSteps == 0 && sHuntWait == 0) {
      sHuntTab = sShownTab;
      sHuntPage = sShownPage;
    }
    if (++sHuntWait > 30) {
      sHuntWait = 1;
      const int p = static_cast<int>(std::find(pages.begin(), pages.end(), sShownPage) - pages.begin());
      if (p + 1 < static_cast<int>(pages.size())) {
        sShownPage = pages[p + 1];
      } else {
        sShownTab = tabs[(at + 1) % count];
        at = (at + 1) % count;
        pages = pagesOf(sShownTab);
        if (pages.empty()) {
          pages.push_back("More");
        }
        sShownPage = pages.front();
      }
      sListShown = false;
      if (++sHuntSteps > 120 || (sShownTab == sHuntTab && sShownPage == sHuntPage)) {
        // (once around and never drawn: back where the test began, as before the regroup)
        std::printf("[s3] settings page: no page draws the button $TTYD_SETTINGS_PRESS names\n");
        sShownTab = sHuntTab;
        sShownPage = sHuntPage;
        at = static_cast<int>(std::find(tabs.begin(), tabs.end(), sShownTab) - tabs.begin());
        pages = pagesOf(sShownTab);
        if (pages.empty()) {
          pages.push_back("More");
        }
        sHuntSteps = -1;
      }
    }
  }
  // the page shown changed: said once (tests check it; a player's log says where they were)
  {
    static std::string sSaid;
    const std::string now = sShownTab + " > " + sShownPage;
    if (now != sSaid) {
      // (tests: $TTYD_SETTINGS_TAB as it was given, "Tab/Page" or an old name, and where that led, once)
      static const char* sGiven = SDL_getenv("TTYD_SETTINGS_TAB");
      if (sSaid.empty() && sGiven != nullptr && sGiven[0] != '\0') {
        std::printf("[s3] settings tab %s: %s\n", sGiven, now.c_str());
      }
      sSaid = now;
      std::printf("[s3] settings page: %s\n", now.c_str());
      std::fflush(stdout);
    }
  }
  // Too narrow for the list beside the page (a phone held upright: the list would leave the page a few words a
  // line): the list alone first, the whole width, then the chosen tab's page with a way back to the list
  const bool narrow = ImGui::GetContentRegionAvail().x < ImGui::GetFontSize() * 26.f;
  sNarrowPage = narrow; // (labels above their choices and numbers: sideLabel)
  sNarrowNow = narrow;
  // the list: "The game" over its six tabs, "This device" over its seven, then Modes, Journal and Wardrobe
  // under a rule. true: a tab was picked
  const auto tabList = [&](bool wide) {
    bool picked = false;
    int kindBefore = -1;
    for (const std::string& tab : tabs) {
      const int kind = portSettingsTabKind(tab.c_str());
      if (kind != kindBefore) {
        if (kind == 0) {
          ImGui::Spacing();
          ImGui::Separator(); // the settings above; the Start menu's own tabs and pages below
          ImGui::Spacing();
        } else {
          if (kindBefore != -1) {
            ImGui::Spacing();
          }
          ImGui::TextDisabled("%s", portTr(kind == 1 ? "The game" : "This device"));
        }
        kindBefore = kind;
      }
      ImGui::PushID(tab.c_str());
      const ImVec2 rowAt = ImGui::GetCursorScreenPos();
      const float rowW = ImGui::GetContentRegionAvail().x;
      // (a test's queued click, "s3_tab_<English name>", picks it as a click would: port/include/port/ui_click.h)
      if (ImGui::Selectable(portTr(tab.c_str()), !wide && tab == sShownTab) ||
          portUiClickTake(("##s3_tab_" + tab).c_str())) {
        sShownTab = tab;
        sShownPage.clear();
        picked = true;
      }
      notePlace("Tab " + tab);
      if (wide) { // (the list alone: each name leads to its page)
        const char* go = ">";
        ImGui::GetWindowDrawList()->AddText(ImVec2(rowAt.x + rowW - ImGui::CalcTextSize(go).x, rowAt.y),
                                            ImGui::GetColorU32(ImGuiCol_TextDisabled), go);
      }
      ImGui::PopID();
    }
    return picked;
  };
  if (narrow && sListShown) {
    ImGui::BeginChild("tabs", ImVec2(0, 0));
    if (tabList(true)) {
      sListShown = false;
    }
    ImGui::EndChild();
    sNarrowPage = false;
    return;
  }
  if (!narrow) {
    // as wide as the longest name (a heading's too)
    float sideWidth = ImGui::GetFontSize() * 8.f;
    const float room = ImGui::GetStyle().WindowPadding.x * 2.f + ImGui::GetStyle().ScrollbarSize;
    for (const std::string& tab : tabs) {
      sideWidth = std::max(sideWidth, ImGui::CalcTextSize(portTr(tab.c_str())).x + room);
    }
    sideWidth = std::max(sideWidth, ImGui::CalcTextSize(portTr("The game")).x + room);
    sideWidth = std::max(sideWidth, ImGui::CalcTextSize(portTr("This device")).x + room);
    sideWidth = std::min(sideWidth, ImGui::GetFontSize() * 12.f);
    if (shortPage) {
      sideWidth = std::max(sideWidth, ImGui::GetFontSize() * 10.f); // (room for the search field's hint)
    }
    ImGui::BeginChild("tabs", ImVec2(sideWidth, 0));
    if (shortPage) {
      // (a short page: the search field heads the list; the results take the page's place beside it)
      searchField(ImGui::GetContentRegionAvail().x);
      if (sSearch[0] != '\0' && ImGui::Button(trl("Clear"))) {
        sSearch[0] = '\0';
      }
    }
    const bool picked = tabList(false);
    ImGui::EndChild();
    ImGui::SameLine();
    if (picked && shortPage) {
      sSearch[0] = '\0'; // (a tab picked from beside the results: its page)
    }
    if (shortPage && sSearch[0] != '\0') {
      ImGui::BeginGroup();
      results();
      ImGui::EndGroup();
      return;
    }
    if (picked) { // (a tab picked this frame: its own pages, its first one)
      pages = pagesOf(sShownTab);
      if (pages.empty()) {
        pages.push_back("More");
      }
      sShownPage = pages.front();
    }
  }
  ImGui::BeginGroup();
  if (narrow) {
    // back to the list (the launcher's B, Escape and Android's back too: portSettingsLauncherBack)
    const std::string back = std::string("< ") + portTr(sShownTab.c_str()) + "##s3_tabs";
    if (portui::button(back.c_str())) { // (a test's queued click: "s3_tabs")
      sListShown = true;
      std::printf("[s3] settings page: back to the list of tabs\n");
      std::fflush(stdout);
    }
    notePlace("Tabs");
  }
  // the tab's pages, a strip of buttons (onto a second line where they don't fit one), the one shown lit
  // (Down from a strip button goes into the page's first row, Up from the first row back to the lit button, by the
  // D-pad, the stick or the arrows: Dear ImGui would stop on the list as one item, to go in with confirm, which
  // still works)
  ImGuiContext& nav = *ImGui::GetCurrentContext();
  ImGuiWindow* const stripWindow = ImGui::GetCurrentWindow();
  ImGuiID litButton = 0;
  bool stripFocused = false;
  std::vector<ImGuiID> stripIds; // (its buttons: a Down to another of them, the strip's second line, stays)
  {
    bool firstButton = true;
    std::string pick;
    for (const std::string& page : pages) {
      const std::string label = std::string(portTr(page.c_str())) + "##s3_page_" + page;
      if (!firstButton || narrow) {
        portui::sameLineOrButton(label.c_str());
      }
      firstButton = false;
      const bool lit = page == sShownPage;
      if (lit) {
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
      }
      if (portui::button(label.c_str())) { // (a test's queued click: "s3_page_<English name>")
        pick = page;
      }
      stripFocused = stripFocused || ImGui::IsItemFocused();
      stripIds.push_back(ImGui::GetItemID());
      if (lit) {
        litButton = ImGui::GetItemID();
        ImGui::PopStyleColor();
      }
      notePlace("Page " + page);
    }
    if (!pick.empty()) {
      sShownPage = pick;
    }
  }
  // each page's list its own (its own scroll: a page opens at its top, or where it was left, never at
  // the last page's place)
  ImGui::PushID(sShownTab.c_str());
  ImGui::PushID(sShownPage.c_str());
  ImGui::BeginChild("tab", ImVec2(0, 0));
  ImGuiWindow* const rowsWindow = ImGui::GetCurrentWindow();
  static bool sIntoRows; // (asked for last frame, below)
  if (sIntoRows) { // the first row: the list's own first item, the list at its top
    sIntoRows = false;
    ImGui::FocusWindow(rowsWindow);
    ImGui::NavInitWindow(rowsWindow, true);
    ImGui::SetScrollY(0.f);
  }
  // tests: the input script's wheel over this list, as the mouse's: the pointer on its scroll bar (never on a
  // slider, which takes the wheel itself), the wheel, the pointer away; ImGui takes them a frame apart
  if (const int notches = portUiWheelTake(); notches != 0) {
    ImGuiIO& io = ImGui::GetIO();
    const ImVec2 pos = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
    io.AddMousePosEvent(pos.x + size.x - ImGui::GetStyle().ScrollbarSize * 0.5f, pos.y + size.y * 0.5f);
    io.AddMouseWheelEvent(0.f, static_cast<float>(notches));
    io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
    std::printf("[ui] wheel %d over the settings page's list\n", notches);
    std::fflush(stdout);
  }
  if (sWalkScroll >= 0.f) {
    ImGui::SetScrollY(sWalkScroll);
    sWalkScroll = -1.f;
  }
  // controls a readable width, labels beside them (narrow: half the page's width, the label the rest)
  ImGui::PushItemWidth(std::min(ImGui::GetFontSize() * 14.f, ImGui::GetContentRegionAvail().x * 0.55f));
  if (!shortPage) {
    groupHeading(sShownPage.c_str(), true); // the page's name over its rows (a short page: its lit strip button says it)
  }
  for (const Item* it : items) {
    // (a panel's row: drawn in it; a covered one: its holder shows it)
    if (sShownTab == it->tab && onPage(s, *it, inGame) && sShownPage == pageOf(*it)) {
      drawItem(s, *it);
    }
  }
  pressRoom();
  ImGui::PopItemWidth();
  static bool sTabsLogged[2];
  if (SDL_getenv("TTYD_SETTINGS_TABS_LOG") != nullptr && !sTabsLogged[inGame]) { // tests: the page's tabs
    sTabsLogged[inGame] = true;
    const char* page = inGame ? "game's" : "launcher's";
    // every row shown inside another's panel (portSettingsSetInside), and whether its holder is there to show it:
    // "[settings] inside: <row> in <holder> (<tab>): shown", "hidden with its holder", or "HIDDEN" with why (a row
    // with no way to it)
    for (const Item* in : items) {
      const char* holder = visible(s, *in, inGame) ? insideOf(*in) : nullptr;
      if (holder == nullptr) {
        continue;
      }
      const Item* h = nullptr;
      for (const Item* c : items) {
        if (c != in && c->label != nullptr && std::strcmp(c->label, holder) == 0 && sameTab(*c, *in)) {
          h = c;
          break;
        }
      }
      const char* why = h == nullptr                       ? "HIDDEN (no holder)"
                        : !visible(s, *h, inGame)          ? "hidden with its holder" // (by design: a mode's seed,
                                                                                      // Remake rules' own under Custom)
                        : !onPage(s, *h, inGame) && insideOf(*h) == nullptr ? "HIDDEN (holder not a row)"
                                                                            : "shown";
      std::fprintf(stdout, "[settings] inside: %s in %s (%s): %s\n", in->label, holder, in->tab != nullptr ? in->tab : "-",
                   why);
    }
    std::string list;
    for (const std::string& tab : tabs) {
      list += (list.empty() ? "" : ", ") + tab;
    }
    std::fprintf(stdout, "[settings] the %s tabs: %s\n", page, list.c_str());
    if (const char* want = SDL_getenv("TTYD_SETTINGS_TAB")) {
      if (sWantMissing) {
        std::fprintf(stdout, "[settings] %s on the %s page: not there\n", want, page);
      }
    }
    list.clear();
    for (const std::string& p : pages) {
      list += (list.empty() ? "" : ", ") + p;
    }
    std::fprintf(stdout, "[settings] %s pages: %s\n", sShownTab.c_str(), list.c_str());
    int drawn = 0;       // (the tab's rows on its pages, all of them: not those inside panels)
    std::string labels;  // (each row's English label: what the tab shows)
    for (const Item* it : items) {
      if (sShownTab == it->tab && visible(s, *it, inGame)) {
        drawn += onPage(s, *it, inGame) ? 1 : 0;
        labels += std::string(labels.empty() ? "| " : " | ") + it->label;
      }
    }
    std::fprintf(stdout, "[settings] %s on the %s page: %d rows\n", sShownTab.c_str(), page, drawn);
    std::fprintf(stdout, "[settings] %s rows: %s |\n", sShownTab.c_str(), labels.c_str());
  }
  if (walkShot && !sWalkShot) {
    char name[128];
    if (sWalkOnly != nullptr) {
      std::snprintf(name, sizeof(name), "walk_%s_%d", sWalkOnePage ? sWalkOnly : sShownTab.c_str(), sWalkPart);
    } else {
      std::snprintf(name, sizeof(name), "full_%02d_%s_%d", sWalk, sShownTab.c_str(), sWalkPart);
    }
    for (char* c = name; *c != '\0'; c++) {
      *c = std::isalnum(static_cast<unsigned char>(*c)) || *c == '_' ? *c : '_';
    }
    portShotRequest(name);
    sWalkShot = true;
    sWalkWait = 10; // (the picture taken before the view moves on)
  } else if (walkShot) {
    sWalkShot = false;
    const float y = ImGui::GetScrollY(), max = ImGui::GetScrollMaxY();
    if (y + 1.f < max) { // the next screenful, a little of this one still in it
      sWalkScroll = std::min(max, y + ImGui::GetWindowHeight() * 0.85f);
      sWalkPart++;
    } else if (!sWalkOnePage && sWalkPage + 1 < static_cast<int>(pages.size())) { // the tab's next page, from its top
      sWalkPage++;
      sWalkPart++;
    } else if (sWalkOnly != nullptr) {
      std::fprintf(stdout, "[walk] settings page: %s in %d parts\n", sWalkOnePage ? sWalkOnly : sShownTab.c_str(),
                   sWalkPart + 1);
      sWalk = count;
    } else if (++sWalk >= count) {
      std::fprintf(stdout, "[walk] settings page: %d tabs\n", count);
    } else {
      sWalkPart = 0;
      sWalkPage = 0;
    }
    sWalkWait = 30;
  }
  scrollFade();
  // Up with no row above the cursor in the list (all its rows seen this frame): back to the strip's lit button
  const bool backToStrip = litButton != 0 && nav.NavMoveSubmitted && nav.NavMoveDir == ImGuiDir_Up &&
                           nav.NavWindow == rowsWindow && nav.NavLayer == ImGuiNavLayer_Main &&
                           nav.NavMoveResultLocal.ID == 0 && nav.NavMoveResultLocalVisible.ID == 0 &&
                           nav.NavMoveResultOther.ID == 0;
  ImGui::EndChild();
  // Down from a strip button (or from the list as one item) to anything but another strip button (the list as
  // one item, or nothing): into its first row instead, next frame (the list's items are drawn then)
  if (nav.NavMoveSubmitted && nav.NavMoveDir == ImGuiDir_Down && nav.NavWindow == stripWindow &&
      nav.NavLayer == ImGuiNavLayer_Main && (stripFocused || nav.NavId == rowsWindow->ChildId) &&
      std::find(stripIds.begin(), stripIds.end(), nav.NavMoveResultLocal.ID) == stripIds.end()) {
    ImGui::NavMoveRequestCancel();
    sIntoRows = true;
  }
  if (backToStrip) {
    ImGui::NavMoveRequestCancel();
    ImGui::FocusWindow(stripWindow);
    ImGui::SetFocusID(litButton, stripWindow);
    ImGui::SetNavCursorVisible(true);
  }
  ImGui::PopID();
  ImGui::PopID();
  ImGui::EndGroup();
  sNarrowPage = false; // (the page's alone: other windows' choices keep their labels beside them)
}

// --settings-layout-check (the build runs it after linking, CMakeLists.txt): every control, the page's own and
// the features', has its place in settings_layout.cpp; no Settings tab has more than 6 pages (Games and mods 7: a page a game); no page of a
// Settings tab or of the Modes tab has more than 8 rows that are not inside another row's panel (counted as
// declared: every row at once, whatever is hidden now; the two rows the Start menu's Settings home shows itself
// are not counted). Each offender is named on stderr. Returns how many. (tools/port/gen_settings_layout3.py
// does the same sums from the sources, without a build.)
extern "C" int portSettingsLayoutCheck(void) {
  constexpr int kMaxPages = 6, kMaxPagesGames = 7, kMaxRows = 8;
  int bad = 0;
  struct Page {
    std::string tab, page;
    std::vector<std::string> rows;
  };
  std::vector<Page> pages;
  const auto one = [&bad, &pages](const Item& it) {
    const char* tab = it.declTab != nullptr ? it.declTab : it.tab;
    PortSettingsPlaceInfo p;
    if (!portSettingsPlace(tab, it.label, &p)) {
      if (it.order == 0) {
        std::fprintf(stderr, "settings: \"%s\" (%s) has no place in settings_layout.cpp\n", it.label, tab);
        bad++;
      }
      return;
    }
    if (p.folded || p.home != 0 || p.group == nullptr || insideOf(it) != nullptr || covered(it)) {
      return; // (never a row of the page: folded away, the home's own, or drawn in another row's panel)
    }
    for (Page& pg : pages) {
      if (pg.tab == p.tab && pg.page == p.group) {
        if (std::find(pg.rows.begin(), pg.rows.end(), std::string(it.label)) == pg.rows.end()) {
          pg.rows.push_back(it.label); // (a label listed once, however many controls draw it by platform)
        }
        return;
      }
    }
    pages.push_back(Page{p.tab, p.group, {it.label}});
  };
  for (const Item& it : kItems) {
    one(it);
  }
  for (const Item& it : extraItems()) {
    one(it);
  }
  const char* tabs[64];
  const int n = portSettingsTabOrder(tabs, 64);
  for (int i = 0; i < n; i++) {
    const char* names[32];
    const int count = portSettingsTabPages(tabs[i], names, 32);
    // (Games and mods: a page per game, Paper Mario 64's two, so 7; its names short enough for one strip)
    const int most = std::strcmp(tabs[i], "Games and mods") == 0 ? kMaxPagesGames : kMaxPages;
    if (portSettingsTabKind(tabs[i]) != 0 && count > most) {
      std::fprintf(stderr, "settings: the %s tab has %d pages (at most %d)\n", tabs[i], count, most);
      bad++;
    }
  }
  for (const Page& pg : pages) {
    const bool budget = portSettingsTabKind(pg.tab.c_str()) != 0 || pg.tab == "Modes";
    if (budget && static_cast<int>(pg.rows.size()) > kMaxRows) {
      std::string list;
      for (const std::string& r : pg.rows) {
        list += (list.empty() ? "" : "; ") + r;
      }
      std::fprintf(stderr, "settings: %s > %s has %d rows (at most %d): %s\n", pg.tab.c_str(), pg.page.c_str(),
                   static_cast<int>(pg.rows.size()), kMaxRows, list.c_str());
      bad++;
    }
  }
  return bad;
}

// tests (flows_pc.c's "srow:NAME"): the middle of the page's row NAME's control as a window fraction, drawn in the
// last two frames (the page open, the row in sight); 0 when it isn't
extern "C" int portSettingsRowAt(const char* name, float* fx, float* fy) {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  if (!sOpen || size.x <= 0.f || size.y <= 0.f) {
    return 0;
  }
  for (const RowPlace& p : rowPlaces()) {
    if (p.name == name && p.frame >= ImGui::GetFrameCount() - 2) {
      if (p.away != 0) {
        sScrollTo = name;          // (the page brings it up as it next draws it)
        portFlowsRowAway(p.away); // (the flow waits for it: flows_pc.c)
        return 0;
      }
      *fx = p.mid.x / size.x;
      *fy = p.mid.y / size.y;
      return 1;
    }
  }
  // not drawn: a row of another page (or tab) since the regroup. The page turns to it (the row's label, or a
  // choice's "Label/Choice"), and the flow finds it there on a later frame.
  std::string label(name != nullptr ? name : "");
  std::string tab, page;
  if (!rowPage(label.c_str(), &tab, &page)) {
    const size_t cut = label.rfind('/');
    if (cut == std::string::npos || !rowPage(label.substr(0, cut).c_str(), &tab, &page)) {
      return 0;
    }
  }
  if (tab != sShownTab || page != sShownPage || sListShown) {
    sShownTab = tab;
    sShownPage = page;
    sListShown = false;
  }
  return 0;
}

extern "C" void portSettingsAddToggle(const char* tab, const char* label, const char* note, unsigned flags,
                                      const char* key, const char* keywords) {
  addExtra(tab, label, note, flags, keywords, Extra{key, 0, nullptr, 0, 0, 0, nullptr});
}

extern "C" void portSettingsAddChoice(const char* tab, const char* label, const char* note, unsigned flags,
                                      const char* key, const char* const* choices, int count, const char* keywords) {
  addExtra(tab, label, note, flags, keywords, Extra{key, 1, choices, count, 0, 0, nullptr});
}

extern "C" void portSettingsAddSlider(const char* tab, const char* label, const char* note, unsigned flags,
                                      const char* key, int min, int max, const char* format, const char* keywords) {
  addExtra(tab, label, note, flags, keywords, Extra{key, 2, nullptr, 0, min, max, format});
}

extern "C" void portSettingsAddChoiceOf(const char* tab, const char* label, const char* note, unsigned flags,
                                        const char* id, int (*get)(void), void (*set)(int),
                                        const char* const* choices, int count, const char* keywords) {
  Extra e{id, 1, choices, count, 0, 0, nullptr};
  e.get = get;
  e.set = set;
  addExtra(tab, label, note, flags, keywords, e);
}

extern "C" int* portSettingsChoiceOfValue(const char* id) {
  for (Extra& e : extras()) {
    if (e.get != nullptr && std::strcmp(e.key, id) == 0) {
      return extraValue(e);
    }
  }
  return nullptr;
}

extern "C" void portSettingsSyncChoicesOf(void) {
  for (Extra& e : extras()) {
    if (e.get != nullptr && e.value != e.synced) {
      e.set(e.value);
      e.synced = e.value;
    }
  }
}

extern "C" unsigned portSettingsShownHash(unsigned h) {
  for (const Item& it : extraItems()) {
    if (it.shownNow != nullptr) {
      h = (h ^ (it.shownNow() != 0 ? 1u : 2u)) * 16777619u;
    }
  }
  return h;
}

extern "C" void portSettingsSetShown(const char* key, int (*shown)(void)) {
  for (Item& it : extraItems()) {
    if (it.draw == drawExtra && it.data != nullptr && std::strcmp(static_cast<const Extra*>(it.data)->key, key) == 0) {
      it.shownNow = shown;
    }
  }
}

extern "C" void portSettingsSetCovered(const char* label, const char* holder) {
  coveredList().push_back({label, holder});
}

// rows shown under another place's row's name (portSettingsSetShownAs): label -> that name
std::vector<std::pair<const char*, const char*>>& shownAsList() {
  static std::vector<std::pair<const char*, const char*>> list;
  return list;
}

extern "C" void portSettingsSetShownAs(const char* label, const char* shown) {
  shownAsList().push_back({label, shown});
}

extern "C" const char* portSettingsShownAs(const char* label) {
  for (const auto& p : shownAsList()) {
    if (label != nullptr && std::strcmp(p.first, label) == 0) {
      return p.second;
    }
  }
  return nullptr;
}

extern "C" void portSettingsSetInside(const char* label, const char* section) {
  insideList().push_back({label, section});
}

// rows inside a section that are never shown without it (portSettingsSetInsideOnly)
std::vector<std::string>& insideOnlyList() {
  static std::vector<std::string> list;
  return list;
}

extern "C" void portSettingsSetInsideOnly(const char* label, const char* section) {
  insideList().push_back({label, section});
  insideOnlyList().push_back(label);
}

// a holder named section is there, and none of them on tab (tab nullptr: any): the entry is another tab's row's of
// the same name (insideOf's sameTab)
static bool holderElsewhere(const char* tab, const std::string& section) {
  if (tab == nullptr) {
    return false;
  }
  place();
  bool any = false;
  const auto on = [&](const Item& sec) {
    if (sec.label != nullptr && section == sec.label) {
      any = true;
      return sec.tab == nullptr || std::strcmp(sec.tab, tab) == 0;
    }
    return false;
  };
  for (const Item& sec : extraItems()) {
    if (on(sec)) {
      return false;
    }
  }
  for (const Item& sec : kItems) {
    if (on(sec)) {
      return false;
    }
  }
  return any;
}

extern "C" int portSettingsInsideOnly(const char* tab, const char* label) {
  for (const std::string& l : insideOnlyList()) {
    if (label != nullptr && l == label && portSettingsInsideOf(tab, label) != nullptr) {
      return 1;
    }
  }
  return 0;
}

// the section a row is drawn inside (portSettingsSetInside), or nullptr: the Start menu's layout B puts it in that
// section's panel too
extern "C" const char* portSettingsInsideOf(const char* tab, const char* label) {
  for (const auto& in : insideList()) {
    if (label != nullptr && in.first == label && !holderElsewhere(tab, in.second)) {
      return in.second.c_str();
    }
  }
  return nullptr;
}

extern "C" void portSettingsSetBelow(const char* key, void (*draw)(int inGame)) {
  for (Item& it : extraItems()) {
    if (it.draw == drawExtra && it.data != nullptr && std::strcmp(static_cast<const Extra*>(it.data)->key, key) == 0) {
      it.below = draw;
    }
  }
}

// The European release's text language slot (OS_LANG_*: 0 English .. 4 Italian) named after the player's
// translation in its place (port/include/port/translations.h), or its own name again (name NULL).
extern "C" void portSettingsLanguageSlotName(int slot, const char* name) {
  for (int i = 1; i < 6; i++) {
    kLanguages[i] = i == slot + 1 && name != nullptr ? name : kLanguageNames[i];
  }
}

extern "C" void portSettingsSetChoices(const char* key, const char* const* names, int count) {
  for (Extra& e : extras()) {
    if (e.kind == 1 && std::strcmp(e.key, key) == 0) {
      e.choices = names;
      e.count = count;
    }
  }
}

// the sections' tabs and names, for the Start menu (portSettingsSections)
static std::vector<std::pair<const char*, const char*>>& sectionNames() {
  static std::vector<std::pair<const char*, const char*>> list;
  return list;
}

extern "C" void portSettingsAddSection(const char* tab, const char* label, const char* note, unsigned flags,
                                       void (*draw)(int inGame), const char* keywords) {
  Item it{tab, label, note, flags,
          [](PortSettings*, const Item& self) {
            sSectionHeadY = ImGui::GetCursorPosY(); // (testPress: a pressed button's section to the top)
            noteHead(sSectionHeadY);
            // the section's name over what it draws, its markers in the heading beside the name (the line runs on
            // after them; never a line of their own under it, a chip alone between the heading and the text)
            const char* chips[2] = {nullptr, nullptr};
            ImU32 chipBg[2] = {0, 0};
            int nChips = 0;
            if (self.flags & kChangesPlay) {
              chipBg[nChips] = IM_COL32(206, 112, 22, 255);
              chips[nChips++] = portTr("changes play");
            }
            if (self.flags & kChangesSaves) {
              chipBg[nChips] = IM_COL32(196, 32, 42, 255);
              chips[nChips++] = portTr("changes saves");
            }
            const float padX = ImGui::GetFontSize() * 0.4f, padY = ImGui::GetFontSize() * 0.12f;
            const float gap = ImGui::GetStyle().ItemSpacing.x;
            float chipsW = 0.f;
            for (int i = 0; i < nChips; i++) {
              chipsW += gap + ImGui::CalcTextSize(chips[i]).x + padX * 2.f;
            }
            const char* name =
                portTr(portSettingsShownAs(self.label) != nullptr ? portSettingsShownAs(self.label) : self.label);
            if (foldTab(self)) { // (a mode: one row that opens its panel, the markers beside its name)
              const bool open = foldRow("##panel", self.label, name, true);
              notePlace(self.label); // (tests: "srow:NAME", the fold's own row)
              const ImVec2 min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
              float x = min.x + ImGui::GetTreeNodeToLabelSpacing() + ImGui::GetStyle().FramePadding.x +
                        ImGui::CalcTextSize(name).x + gap;
              const float y = min.y + std::floor((max.y - min.y - ImGui::GetFontSize()) * 0.5f);
              ImDrawList* dl = ImGui::GetWindowDrawList();
              for (int i = 0; i < nChips; i++) {
                const ImVec2 size = ImGui::CalcTextSize(chips[i]);
                dl->AddRectFilled(ImVec2(x, y - padY), ImVec2(x + size.x + padX * 2.f, y + size.y + padY), chipBg[i],
                                  size.y);
                dl->AddText(ImVec2(x + padX, y), IM_COL32(255, 255, 255, 255), chips[i]);
                x += size.x + padX * 2.f + gap;
              }
              if (!open) {
                return;
              }
              for (const Item* in : insideRows(portSettings(), self)) {
                drawItem(portSettings(), *in);
              }
              reinterpret_cast<void (*)(int)>(const_cast<void*>(self.data))(sTabsInGame ? 1 : 0);
              return;
            }
            const ImVec2 at = ImGui::GetCursorScreenPos();
            const float lineW = ImGui::GetContentRegionAvail().x;
            dottedSeparatorText(name, chipsW); // (as ImGui::SeparatorTextEx, room left after the name; dotted)
            {
              // (where SeparatorTextEx put the name: imgui_widgets.cpp's own sums)
              const ImGuiStyle& st = ImGui::GetStyle();
              const ImVec2 nameSize = ImGui::CalcTextSize(name);
              const float h = std::max(nameSize.y + st.SeparatorTextPadding.y * 2.f, st.SeparatorTextBorderSize);
              const float availW = std::max(0.f, lineW - st.SeparatorTextPadding.x * 2.f);
              float x = at.x + st.SeparatorTextPadding.x +
                        std::max(0.f, (availW - nameSize.x - chipsW) * st.SeparatorTextAlign.x) + nameSize.x;
              const float y = at.y + std::floor((h - nameSize.y) * st.SeparatorTextAlign.y + 0.99999f);
              ImDrawList* dl = ImGui::GetWindowDrawList();
              for (int i = 0; i < nChips; i++) {
                const ImVec2 size = ImGui::CalcTextSize(chips[i]);
                x += gap;
                dl->AddRectFilled(ImVec2(x, y - padY), ImVec2(x + size.x + padX * 2.f, y + size.y + padY), chipBg[i],
                                  size.y);
                dl->AddText(ImVec2(x + padX, y), IM_COL32(255, 255, 255, 255), chips[i]);
                x += size.x + padX * 2.f;
              }
            }
            portYourGamesSectionLead(self.label); // (the launcher's Your games: where its pickers are now)
            // the options that live in this panel, at its top (portSettingsSetInside: a mode's own settings)
            for (const Item* in : insideRows(portSettings(), self)) {
              drawItem(portSettings(), *in);
            }
            reinterpret_cast<void (*)(int)>(const_cast<void*>(self.data))(sTabsInGame ? 1 : 0);
          },
          keywords, nullptr};
  it.data = reinterpret_cast<const void*>(draw);
  it.section = true;
  extraItems().push_back(it);
  sectionNames().push_back({tab, label});
}

extern "C" int portSettingsSections(const char** tabs, const char** labels, int max) {
  int n = 0;
  for (const auto& s : sectionNames()) {
    if (n >= max) {
      static bool sTold;
      if (!sTold) { // (the caller's array is too small: the rest lose their Start menu rows)
        sTold = true;
        std::fprintf(stderr, "settings: %d sections, only %d listed\n", int(sectionNames().size()), max);
      }
      break;
    }
    PortSettingsPlaceInfo p; // (where it is shown)
    portSettingsPlace(s.first, s.second, &p);
    tabs[n] = p.tab;
    labels[n++] = s.second;
  }
  return n;
}

namespace {
struct Overlay {
  void (*draw)(int pageOpen);
  int (*event)(const void* sdlEvent);
};
std::vector<Overlay>& overlays() {
  static std::vector<Overlay> list;
  return list;
}
std::vector<int (*)(const void*)>& firstEvents() {
  static std::vector<int (*)(const void*)> list;
  return list;
}
} // namespace

extern "C" void portSettingsAddOverlay(void (*draw)(int pageOpen), int (*event)(const void* sdlEvent)) {
  overlays().push_back(Overlay{draw, event});
}

extern "C" void portSettingsAddEventFirst(int (*event)(const void* sdlEvent)) { firstEvents().push_back(event); }

// A touch at window point (x, y) is on the settings page or the crash notice.
// The keyboard's defaults and second keys (portKeyboardDefaults, portKeyboardApplyPad,
// portKeyboardActivate): port/settings/features/bindings.cpp

void portUiReleaseInput() {
  if (ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  ImGuiIO& io = ImGui::GetIO();
  ImGui::SetWindowFocus(nullptr);
  io.ConfigFlags &= ~(ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad);
  io.ClearInputKeys();
}

// the touch controls' settings button (port/touch/touch_overlay.cpp)
extern "C" void portSettingsToggle(void) {
  setOpen(!sOpen);
}

extern "C" int portLuaConsoleFocused(void); // lua_console.cpp

// the touch controls' B over the page (port/touch/touch_overlay.cpp): back out of the page as a controller's B does
// (an open list or question, a binding being caught, the Lua console: theirs, nothing closed); 1 when it closed
extern "C" int portSettingsPageBack(void) {
  if (!sOpen || portBindingsCapturing() || ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup) ||
      portLuaConsoleFocused()) {
    return 0;
  }
  setOpen(false);
  std::printf("[settings] page closed by the touch controls' B\n");
  std::fflush(stdout);
  return 1;
}

// the settings page is up (posters that hide under it: port/ui_kit.h posters have no pageOpen argument)
extern "C" int portSettingsIsOpen(void) { return sOpen ? 1 : 0; }

// tests: the Start menu crawler (port/include/port/menu_crawl.h)
extern "C" int portSettingsPageIsOpen(void) {
  return sOpen ? 1 : 0;
}

// the Start menu's Wardrobe (port/src/aurora/wardrobe_aurora.c) and others: the page open on one of its tabs.
// tab: a tab ("Graphics"), a tab and its page ("Graphics/Quality"), or a name or path of before the regroup
// ("Practice", "Paper Mario 64", "Enhancements/Field/Fast travel"): showNamed, as it next draws
extern "C" void portSettingsOpenAt(const char* tab) {
  sOpenAt = tab != nullptr ? tab : "";
  setOpen(true);
}

// a section's fold (a Modes panel) open on the page from now on: the Start menu's "On the full page" row opens the
// page on what it named, not on its folded heading
extern "C" void portSettingsOpenFold(const char* label) {
  if (label == nullptr || label[0] == '\0') {
    return;
  }
  std::vector<std::string>& l = foldOpenList();
  if (std::find(l.begin(), l.end(), std::string(label)) == l.end()) {
    l.push_back(label);
    std::fprintf(stdout, "[settings] panel opened: %s (from the Start menu)\n", label);
    std::fflush(stdout);
  }
}

// the launcher's Settings tab: the page shows that tab when it next draws (not opened over the game); the
// same names as portSettingsOpenAt
extern "C" void portSettingsShowTab(const char* tab) {
  sOpenAt = tab != nullptr ? tab : "";
}

// the launcher's What's new card: the page shows one setting (its label, translated, typed in the search)
extern "C" void portSettingsShowSearch(const char* label) {
  std::snprintf(sSearch, sizeof(sSearch), "%s", label != nullptr ? portTr(label) : "");
}

// the launcher's way back on its Settings tab (B, Escape, Android's back): a search typed is cleared first
// (the tabs down the side come back); then, on a narrow page (a phone held upright) showing a tab's page, the
// list of tabs comes back; 0 when there was neither (the launcher goes back to Play)
extern "C" int portSettingsLauncherBack(void) {
  if (sSearch[0] != '\0') {
    sSearch[0] = '\0';
    return 1;
  }
  if (sNarrowNow && !sListShown) {
    sListShown = true;
    std::printf("[s3] settings page: back to the list of tabs\n");
    std::fflush(stdout);
    return 1;
  }
  return 0;
}

extern "C" int portSettingsOwnsPoint(float x, float y) {
  for (int i = 0; i < sWinCount; i++) {
    if (x >= sWinMin[i].x && x < sWinMax[i].x && y >= sWinMin[i].y && y < sWinMax[i].y) {
      return 1;
    }
  }
  return 0;
}

bool gPortLauncherShown;

namespace {

// Touches as ImGui's mouse while the launcher or the settings page is shown:
// Aurora turns SDL's touch-to-mouse events off (the game takes touches as
// its own), so ImGui saw none. One finger: down presses where it lands, up
// releases there (a tap); a drag mostly up or down scrolls the window under
// it instead, its press let go off the item first so nothing is clicked; a
// sideways drag stays a press (sliders).
SDL_FingerID sTouchFinger;
bool sTouchDown;
bool sTouchScroll;
bool sTouchHold; // landed in a hold area (a scroll bar): a press however it moves
ImVec2 sTouchStart, sTouchLast;
struct HoldArea {
  ImVec2 min, max;
  int frame;
};
std::vector<HoldArea> sHoldAreas; // (portUiTouchHoldArea)

bool inHoldArea(ImVec2 p) {
  const int now = ImGui::GetFrameCount();
  for (const HoldArea& a : sHoldAreas) {
    if (now - a.frame <= 1 && p.x >= a.min.x && p.x < a.max.x && p.y >= a.min.y && p.y < a.max.y) {
      return true;
    }
  }
  return false;
}

void touchToMouse(const SDL_Event* e) {
  if (ImGui::GetCurrentContext() == nullptr || !(sOpen || gPortLauncherShown)) {
    sTouchDown = false;
    return;
  }
  ImGuiIO& io = ImGui::GetIO();
  const ImVec2 p(e->tfinger.x * io.DisplaySize.x, e->tfinger.y * io.DisplaySize.y);
  if (e->type == SDL_EVENT_FINGER_DOWN) {
    if (sTouchDown) {
      return; // a second finger: the first one drives
    }
    sTouchDown = true;
    sTouchScroll = false;
    sTouchHold = inHoldArea(p);
    sTouchFinger = e->tfinger.fingerID;
    sTouchStart = sTouchLast = p;
    io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
    io.AddMousePosEvent(p.x, p.y);
    io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
    return;
  }
  if (!sTouchDown || e->tfinger.fingerID != sTouchFinger) {
    return;
  }
  io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
  if (e->type == SDL_EVENT_FINGER_MOTION) {
    const float dx = p.x - sTouchStart.x, dy = p.y - sTouchStart.y;
    const float slop = 8.f; // points: past a tap's wobble
    if (!sTouchScroll && !sTouchHold && std::fabs(dy) > slop && std::fabs(dy) > 2.f * std::fabs(dx)) {
      sTouchScroll = true; // let the press go off the item, then point back for the wheel
      io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
      io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
      io.AddMousePosEvent(sTouchStart.x, sTouchStart.y);
    }
    if (sTouchScroll) {
      // a finger's movement in wheel steps (ImGui scrolls about 5 lines a step)
      const float step = ImGui::GetFontSize() * 5.f;
      io.AddMouseWheelEvent(0.f, (p.y - sTouchLast.y) / (step > 1.f ? step : 1.f));
    } else {
      io.AddMousePosEvent(p.x, p.y);
    }
    sTouchLast = p;
    return;
  }
  // up or cancelled: let go, and take the pointer away so nothing stays hovered
  if (!sTouchScroll) {
    io.AddMousePosEvent(p.x, p.y);
    io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
  }
  io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
  sTouchDown = false;
}

} // namespace

void portUiTouchHoldArea(float x0, float y0, float x1, float y1) {
  const int now = ImGui::GetFrameCount();
  sHoldAreas.erase(std::remove_if(sHoldAreas.begin(), sHoldAreas.end(), [&](const HoldArea& a) { return now - a.frame > 1; }),
                   sHoldAreas.end());
  sHoldAreas.push_back({ImVec2(x0, y0), ImVec2(x1, y1), now});
}

extern "C" int portLuaConsoleFocused(void); // lua_console.cpp: the console has the focus (it takes Escape and B)

extern "C" void portSettingsEvent(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  if (e->type == SDL_EVENT_FINGER_DOWN || e->type == SDL_EVENT_FINGER_MOTION || e->type == SDL_EVENT_FINGER_UP ||
      e->type == SDL_EVENT_FINGER_CANCELED) {
    touchToMouse(e);
  }
  portMenuUiEvent(sdlEvent); // a controller's confirm and back, as its own (menu_buttons.cpp)
  if (portPadKeyboardEvent(sdlEvent)) {
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && SDL_getenv("TTYD_INPUT") != nullptr) {
      std::printf("[settings] the on-screen keyboard took pad button %d\n", static_cast<int>(e->gbutton.button));
      std::fflush(stdout);
    }
    return; // the on-screen keyboard's, while a text field is typed in with a controller (pad_keyboard.cpp)
  }
  portBindingsPageEvent(sdlEvent); // (the Bindings page: the top button switches its view)
  if (portMenuTypingEvent(sdlEvent)) {
    return; // typed into a Start menu keyboard (menu_typing.cpp)
  }
  for (int (*first)(const void*) : firstEvents()) {
    if (first(sdlEvent)) {
      return; // a mode that has the controls (the map editor's Tab, Backspace, Back)
    }
  }
  if (portBindingsEvent(sdlEvent)) {
    return; // a key or button being chosen (Bindings), or one of Paper Cut's actions
  }
  for (const Overlay& o : overlays()) {
    if (o.event != nullptr && o.event(sdlEvent)) {
      return; // a feature's key
    }
  }
  switch (e->type) {
  case SDL_EVENT_DID_ENTER_BACKGROUND:
  case SDL_EVENT_TERMINATING:
  case SDL_EVENT_QUIT:
    portResumeFlush();        // quick resume: where the player was (resume_aurora.c)
    portSettingsCloudPush(1); // the app may be suspended or gone next
    break;
  case SDL_EVENT_KEY_DOWN:
    if (e->key.repeat) {
      break;
    }
    // F1, Tab, F5, F8, F12, F11 and the controller's Back and right stick:
    // Paper Cut's actions, as bound (portBindingsEvent, above)
    // Android's back (its button or gesture: SDL_ANDROID_TRAP_BACK_BUTTON, AndroidManifest.xml) is Escape: here,
    // and into Dear ImGui as Escape (the launcher, the page and their questions take it as their way back)
    if (e->key.key == SDLK_AC_BACK && ImGui::GetCurrentContext() != nullptr) {
      ImGui::GetIO().AddKeyEvent(ImGuiKey_Escape, true);
      ImGui::GetIO().AddKeyEvent(ImGuiKey_Escape, false);
    }
    if ((e->key.key == SDLK_ESCAPE || e->key.key == SDLK_AC_BACK) && portLuaConsoleFocused()) {
      // (the Lua console has the focus: Escape closes it alone, lua_console.cpp)
    } else if ((e->key.key == SDLK_ESCAPE || e->key.key == SDLK_AC_BACK) && sOpen) {
      // (a list, a question or a text field open: Esc closes that alone, as B does)
      if (!ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup) && !ImGui::GetIO().WantTextInput) {
        setOpen(false);
      }
    } else if (e->key.key == SDLK_ESCAPE || e->key.key == SDLK_AC_BACK) {
      portMenuEscape(); // a game menu's back (menu_mouse.cpp)
    }
    break;
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    if (portMenuEventRole(e) == PORT_MENU_BACK && sOpen && !portBindingsCapturing() &&
        !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup) && !portLuaConsoleFocused()) {
      setOpen(false); // back (the controller's own: B, circle, a Switch's B): out of the page (ImGui closes an open list itself)
    } else if (portMenuEventRole(e) == PORT_MENU_BACK && sOpen && SDL_getenv("TTYD_INPUT") != nullptr) {
      // (tests: why a controller's back left the page open; r60's grad_* pad rows never got out of it)
      std::printf("[settings] page kept on back: capturing %d, popup %d, lua %d\n", portBindingsCapturing() ? 1 : 0,
                  ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup) ? 1 : 0, portLuaConsoleFocused());
      std::fflush(stdout);
    }
    break;
  case SDL_EVENT_WINDOW_FOCUS_GAINED:
    portSettingsFocus(1);
    break;
  case SDL_EVENT_WINDOW_FOCUS_LOST:
    portSettingsFocus(0);
    break;
  case SDL_EVENT_FINGER_DOWN:
    sTouchDevice = true;
    if (sFingers == 0) {
      sFirstDown = SDL_GetTicks();
      sTap = true;
    }
    sFingers++;
    if (sFingers == 3) {
      sThirdDown = SDL_GetTicks();
      sTap = sTap && sThirdDown - sFirstDown <= 180;
    } else if (sFingers > 3) {
      sTap = false;
    }
    break;
  case SDL_EVENT_FINGER_UP:
  case SDL_EVENT_FINGER_CANCELED:
    if (sFingers > 0 && --sFingers == 0) {
      if (sTap && sThirdDown != 0 && SDL_GetTicks() - sFirstDown <= 550 && e->type == SDL_EVENT_FINGER_UP) {
        setOpen(!sOpen);
      }
      sTap = false;
      sThirdDown = 0;
    }
    break;
  default:
    break;
  }
}

namespace {

// The overlays' text (portSettingsDraw): the paper body font (it has every menu language's letters; Dear
// ImGui's own has ASCII alone and blurs as it grows) at portUiTextPx's body size, and ImGui's padding and
// spacing times the same growth, so every overlay's GetFontSize, CalcTextSize, AddText and window follow
// the window's size and Large text. Restored after the overlays: the page and the launcher style their own.
struct OverlayText {
  ImGuiStyle saved;
  float savedScale;
  bool pushed;
  OverlayText() : saved(ImGui::GetStyle()), savedScale(ImGui::GetIO().FontGlobalScale) {
    portUiTextFrame();
    const float px = portUiTextPx(PORT_UI_TEXT_BASE_PX);
    ImFont* font = gLauncherFonts.body != nullptr ? gLauncherFonts.body : ImGui::GetFont();
    // (the scale first: PushFont takes the font's size from it)
    ImGui::GetIO().FontGlobalScale = px / (font->FontSize > 0.f ? font->FontSize : 13.f);
    pushed = gLauncherFonts.body != nullptr;
    if (pushed) {
      ImGui::PushFont(gLauncherFonts.body);
    }
    ImGui::GetStyle().ScaleAllSizes(px / 13.f); // (Dear ImGui's style is sized for its 13 px font)
  }
  ~OverlayText() {
    // (the scale first: PopFont sizes the font it puts back from it)
    ImGui::GetIO().FontGlobalScale = savedScale;
    if (pushed) {
      ImGui::PopFont();
    }
    ImGui::GetStyle() = saved;
  }
  OverlayText(const OverlayText&) = delete;
  OverlayText& operator=(const OverlayText&) = delete;
};

} // namespace

// The full page's place on a phone or tablet (a build with the on-screen controls, or a touch seen; their controls
// are hidden while it is open, port/touch/touch_overlay.cpp): inside the screen's safe area (clear of the notch,
// the Dynamic Island, the rounded corners and the home indicator, either way up), a small gap from its edges. A
// phone's screen (a short side under a tablet's 110 mm) is the page's whole: 85% of it was the old card, its text
// small and the controls' margins wasted. A tablet's keeps the card's 85%, centred in the safe area. 0 on a
// desktop (no touch seen): the card as it was.
static bool pagePlace(ImVec2 display, ImVec2* pos, ImVec2* size) {
  if (!sTouchDevice || display.x <= 0.f || display.y <= 0.f) {
    return false;
  }
  float safe[4] = {0.f, 0.f, display.x, display.y};
  float perMm = portLayoutPointsPerMm(); // (window points a mm: Dear ImGui's units below)
  int ww = 0, wh = 0;
  SDL_Window* w = aurora_get_window();
  if (portLayoutSafeRect(safe) && w != nullptr && SDL_GetWindowSize(w, &ww, &wh) && ww > 0 && wh > 0) {
    // (window points to Dear ImGui's display units: the same on every port today, scaled in case)
    const float sx = display.x / static_cast<float>(ww), sy = display.y / static_cast<float>(wh);
    safe[0] *= sx;
    safe[1] *= sy;
    safe[2] *= sx;
    safe[3] *= sy;
    perMm *= std::min(sx, sy);
  }
  safe[0] = std::max(0.f, safe[0]);
  safe[1] = std::max(0.f, safe[1]);
  safe[2] = std::min(display.x - safe[0], safe[2] > 0.f ? safe[2] : display.x);
  safe[3] = std::min(display.y - safe[1], safe[3] > 0.f ? safe[3] : display.y);
  // (a phone: a short side under a tablet's, in real mm, port/include/port/layout.h; an iPad mini's is 116 mm)
  const bool phone = perMm > 0.f ? std::min(display.x, display.y) / perMm < PORT_TOUCH_TABLET_SIDE_MM
                                 : std::min(display.x, display.y) < 600.f;
  const float gap = phone ? 6.f : 16.f;
  float pw = safe[2] - 2.f * gap, ph = safe[3] - 2.f * gap;
  if (!phone) {
    pw = std::min(pw, std::max(display.x * 0.85f, std::min(pw, 640.f)));
    ph = std::min(ph, std::max(display.y * 0.85f, std::min(ph, 480.f)));
  }
  if (pw < 100.f || ph < 100.f) {
    return false;
  }
  *pos = ImVec2(safe[0] + (safe[2] - pw) * 0.5f, safe[1] + (safe[3] - ph) * 0.5f);
  *size = ImVec2(pw, ph);
  return true;
}

extern "C" void portSettingsDraw(void) {
  if (ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  PortSettings* s = portSettings();
  static bool sChecked;
  sWinCount = 0;
  if (!sChecked) {
    sChecked = true;
    if (SDL_getenv("TTYD_SETTINGS_OPEN") != nullptr) { // tests: the page open from the start
      setOpen(true);
    }
  }
  {
    // Paper Cut's overlays still drawn with Dear ImGui: their letters at the shared size
    // (port/include/port/text_scale.h), Dear ImGui's spacing grown with them, put back after them. (The FPS
    // corner and the save-state line are the game's font now: posters, port/ui_kit.h.)
    OverlayText text;
    drawRomFont();
    drawAcCue();
    for (const Overlay& o : overlays()) {
      if (o.draw != nullptr) {
        o.draw(sOpen ? 1 : 0);
      }
    }
  }
  portSettingsCloudTick();
  if (portCrashReportPending() && !sOpen) {
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    drawCrashNotice(1.6f);
#else
    drawCrashNotice(sTouchDevice ? 1.6f : 1.0f);
#endif
  } else if (!sOpen && !gPortLauncherShown) {
    // after a run that stopped on screen, the launcher left out: the undo question and the snapshots
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    drawSoftCrashWindow(1.6f);
#else
    drawSoftCrashWindow(sTouchDevice ? 1.6f : 1.0f);
#endif
  }
  if (!sOpen) {
    if (sWasOpen) {
      portSettingsSaveSoon(); // (the page closed: settings.txt looked at the next frame, not up to a second later)
    }
    sWasOpen = false;
    return;
  }
  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
  portMenuUiFrame(); // every controller, each with its own confirm and back
  const ImVec2 display = io.DisplaySize;
  // the page is a paper card in the launcher's style (launcher_style.cpp), growing with the window
  const float scale = launcherUiScale(sTouchDevice ? 1.6f : 1.f);
  launcherStyleInit(scale);
  ImVec2 pagePos, pageSize;
  if (pagePlace(display, &pagePos, &pageSize)) {
    // a phone or tablet: inside the screen's safe area (pagePlace)
    ImGui::SetNextWindowPos(pagePos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(pageSize, ImGuiCond_Always);
  } else {
    ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    // most of the window: 85% of it, at least 640x480 (scaled), inside its edges
    ImGui::SetNextWindowSize(ImVec2(std::min(display.x - 32.f, std::max(display.x * 0.85f, 640.f * scale)),
                                    std::min(display.y - 32.f, std::max(display.y * 0.85f, 480.f * scale))),
                             ImGuiCond_Always);
  }
  if (!sWasOpen) {
    ImGui::SetNextWindowFocus();
    sWasOpen = true;
  }
  bool open = true;
  if (ImGui::Begin("Settings", nullptr,
                   ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground)) {
    const ImVec2 at = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
    launcherPaperCard(ImGui::GetBackgroundDrawList(), at, ImVec2(at.x + size.x, at.y + size.y), scale);
    ImGui::PushFont(gLauncherFonts.body);
    noteWindow();
    ImGui::PushFont(gLauncherFonts.heading);
    ImGui::TextUnformatted(portTr("Settings"));
    ImGui::PopFont();
    // (the version beside the name where there is room: a phone held upright has room for the name and Close)
    if (ImGui::GetContentRegionAvail().x >= ImGui::GetFontSize() * 26.f) {
      ImGui::SameLine();
      ImGui::TextDisabled(portTr("Paper Cut %s"), PORT_VERSION);
    }
    const float closeWidth = ImGui::CalcTextSize(portTr("Close")).x + ImGui::GetStyle().FramePadding.x * 2;
    ImGui::SameLine(ImGui::GetWindowContentRegionMax().x - closeWidth);
    if (ImGui::Button(trl("Close"))) {
      open = false;
    }
    notePlace("Close");
    note("The Start menu's Settings tab, {SETTINGS}, the touch controls' three-bar button or a three-finger tap "
         "opens this page.");
    portSettingsTabs(true);
    ImGui::PopFont();
  }
  ImGui::End();
  launcherStyleEnd();
  if (!open) {
    setOpen(false);
  }
}

// --- The pause menu's Settings tab (port/src/aurora/pause_settings_aurora.c): the
// page's plain controls. The built-in ones kItems draws from a PortSettings
// field (or one of the audio mixer's declared settings) are listed here, the
// frame rate (a string) and the sections left out; features' come from their
// portSettingsAdd* (extras). Each tab's in the page's order.
namespace {

constexpr const char* kHzNames[] = {"Auto", "1x", "2x", "3x", "4x", "5x", "6x", "7x", "8x"};
// the internal resolution by its lines (the same at any screen shape; 5x is the first past 4K's 2160)
constexpr const char* kResNames[] = {"Auto",           "1x (480p)",  "2x (960p)",  "3x (1440p)", "4x (1920p)",
                                     "5x (2400p, 4K)", "6x (2880p)", "7x (3360p)", "8x (3840p)"};
constexpr const char* kFfNames[] = {"2x", "3x", "4x", "5x", "6x", "7x", "8x"};
constexpr const char* kOnOff[] = {"Off", "On"};

struct PauseField {
  const char* tab;
  const char* label;
  const char* note;
  unsigned flags;
  int kind;
  int PortSettings::*field; // or key
  const char* key;
  const char* const* choices;
  int count, min, max, step;
  const char* format;
  bool (*shown)(const PortSettings*);
};

const PauseField kPauseFields[] = {
    {"Display", "VSync", "Waits for the screen before showing each frame: no tearing, slightly more input delay.", 0,
     0, &PortSettings::vsync},
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
    {"Display", "Display mode", "A window, the whole screen borderless, or full screen (F11 or Alt+Enter).", 0, 1,
     &PortSettings::fullscreen, nullptr, kDisplayModes, 3},
#endif
    {"Display", "Widescreen", "16:9 instead of the game's own 4:3. Some rooms and scenes end at the 4:3 edges.", 0, 0,
     &PortSettings::widescreen, nullptr, nullptr, 0, 0, 0, 0, nullptr, widescreenSwitch},
    {"Display", "Widescreen HUD at the edges", "HP and FP at the left edge; Star Power, Star Points and coins at the right.", 0, 0,
     &PortSettings::wideHud, nullptr, nullptr, 0, 0, 0, 0, nullptr, widescreenOn},
    {"Display", "Blurred side bars", "A blurred copy of the picture instead of black bars beside it.", 0, 0,
     &PortSettings::sideBars},
    {"Graphics", "Internal resolution",
     "How sharp the 3D picture is: higher is crisper but works the graphics card harder. Auto matches the window.", 0,
     1, &PortSettings::resolution, nullptr, kResNames, 9},
    {"Graphics", "Texture filtering", "The game's textures up close: smooth, as the game draws them, or sharp pixels.", 0, 1,
     &PortSettings::texFilter, nullptr, kFilters, 2},
    {"Interface", "Overlay corner", "Shows the frame rate, clock and battery level in the corner you pick.", 0, 1,
     &PortSettings::fps, nullptr, kCorners, 5},
    {"Graphics", "Wait for graphics to load", "New things wait for their graphics instead of popping in.", 0, 0,
     &PortSettings::noPopIn},
    {"Graphics", "Anti-aliasing", "Smooths jagged edges (4x MSAA); costs a little graphics card time.", 0, 0,
     &PortSettings::msaa},
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    {"Display", "Keep clear of the notch",
     "Keeps the picture and buttons away from the notch, camera cutout and rounded corners.", 0, 0,
     &PortSettings::safeArea},
    // (a phone's Orientation in the game's own menu too, as on the full page)
    {"Display", "Orientation", "Held upright, the picture is at the top and the controls below it.", 0, 1,
     &PortSettings::orientation, nullptr, kOrientations, 3},
#endif
    {"Gameplay", "Skip the intro",
     "The logos go by quickly and the story opening is skipped (it still plays from the title screen if left "
     "alone).",
     0, 0, &PortSettings::skipIntro},
    {"Audio", "Volume", "Everything's volume.", 0, 2, &PortSettings::volume, nullptr, nullptr, 0, 0, 100, 5, "%d%%"},
    {"Audio", "Music", "The music's volume.", 0, 2, nullptr, "music_volume", nullptr, 0, 0, 100, 5, "%d%%"},
    {"Audio", "Sound effects", "Everything that isn't music or ambience.", 0, 2, nullptr, "sfx_volume", nullptr, 0, 0,
     100, 5, "%d%%"},
    {"Audio", "Ambience", "Wind, water, crowds and other sounds of a place.", 0, 2, nullptr, "ambience_volume", nullptr,
     0, 0, 100, 5, "%d%%"},
    {"Audio", "Mute in the background", "Silent while another window has the focus.", 0, 0,
     &PortSettings::muteUnfocused},
    {"Controls", "Rumble", "The controller vibrates when the game calls for it: hits, quakes and the like. Off: never.", 0, 0, &PortSettings::rumble},
    {"Controls", "Rumble strength", "How strongly the controller vibrates.", 0, 2, &PortSettings::rumbleStrength,
     nullptr, nullptr, 0, 0, 100, 10, "%d%%"},
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    {"Controls", "Vibrate without a controller", "The phone or tablet vibrates when no controller can.", 0, 0,
     &PortSettings::phoneRumble},
    {"Controls", "Haptic tap on button press", "A light buzz each time you press an on-screen button.", 0, 0,
     &PortSettings::touchHaptics},
    {"Controls", "On-screen controls' opacity", "How see-through the on-screen controls are.", 0, 2,
     &PortSettings::touchOpacity, nullptr, nullptr, 0, 20, 100, 10, "%d%%"},
    {"Controls", "On-screen controls' size", kTouchSizeHelp, 0, 2, &PortSettings::touchSize, nullptr, nullptr, 0, 50,
     200, 10, "%d%%"},
    {"Controls", "Auto-run", "A small push of the on-screen stick is enough to run.", 0, 0, &PortSettings::autoRun},
    {"Controls", "Fixed stick", "The on-screen stick stays in one place instead of appearing under your thumb.", 0, 0,
     &PortSettings::stickFixed},
    {"Controls", "Tap the picture to press A", "Tapping the game picture presses A.", 0, 0, &PortSettings::tapA},
#endif
    {"Gameplay", "Text speed", "How fast the game's text appears.", 0, 1, &PortSettings::textSpeed, nullptr,
     kTextSpeeds, 4},
    {"Accessibility", "Action command cue", "A ring shows when to press {A} in battle.", 0, 1, &PortSettings::acCue, nullptr,
     kCues, kCueCount},
    {"Gameplay", "Fast-forward speed", "How fast the game runs while fast-forwarding ({FF}, or >> on screen).", 0, 2,
     &PortSettings::ffSpeed, nullptr, nullptr, 0, 2, 8, 1, "%dx"},
    {"Gameplay", "Fast-forward stays on",
     "On: one press starts fast-forward and the next stops it. Off: it lasts only while held.", 0, 0,
     &PortSettings::ffToggle},
    {"Gameplay", "Run speed", "How fast Mario runs. Faster can make some jumps longer than the game intended.",
     kChangesPlay, 2, &PortSettings::runSpeed, nullptr, nullptr, 0, 100, 150, 25, "%d%%"},
    {"Language", "Text language", "The language of the game's own text.", kNextStart, 1, &PortSettings::language,
     nullptr, kLanguages, 6, 0, 0, 0, nullptr, isEurope},
    {"Display", "Run at 50 Hz (PAL)", "As on a PAL TV: the game's 50 Hz mode, a little slower.",
     kNextStart | kChangesPlay, 0, &PortSettings::pal50Hz, nullptr, nullptr, 0, 0, 0, 0, nullptr, isEurope},
    {"General", "Pause in the background", "The game waits while another window has the focus.", 0, 0,
     &PortSettings::pauseUnfocused},
    {"Controls", "Controllers in the background", "Controllers still work while another window has the focus.", 0, 0,
     &PortSettings::backgroundInput},
};

// A tab's Start menu rows in the page's order (settings_layout.cpp): the plain
// controls, the built-in ones' from kPauseFields and the features' from their
// portSettingsAdd*, and with sections the features' sections (kind 3)
std::vector<PortSettingsPageRow> pageRows(const std::string& tab, bool sections) {
  PortSettings* s = portSettings();
  place();
  struct Sorted {
    PortSettingsPageRow r;
    int order;
  };
  std::vector<Sorted> rows;
  for (const PauseField& f : kPauseFields) {
    PortSettingsPlaceInfo p;
    portSettingsPlace(f.tab, f.label, &p);
    if (tab != p.tab || (f.shown != nullptr && !f.shown(s)) || portSettingsPlaceHidden(&p)) {
      continue;
    }
    int* v = f.field != nullptr ? &(s->*f.field) : portSettingsFind(f.key);
    if (v == nullptr) {
      continue;
    }
    rows.push_back({{{p.tab, f.label, f.note, f.flags | (perFileValue(v) ? PORT_SETTING_PER_FILE : 0u), f.kind, v,
                      f.kind == 0 ? kOnOff : f.choices,
                      f.kind == 0 ? 2 : f.count, f.min, f.max, f.step > 0 ? f.step : 1, f.format, p.experimental},
                     p.group},
                    p.order});
  }
  for (const Item& it : extraItems()) {
    if (tab != it.tab || (it.shownNow != nullptr && it.shownNow() == 0) || placeHidden(it)) {
      continue;
    }
    if (it.section) {
      if (sections) {
        rows.push_back({{{it.tab, it.label, it.note, it.flags, 3, nullptr, nullptr, 0, 0, 0, 1, nullptr, it.experimental},
                         it.group},
                        it.order});
      }
      continue;
    }
    // (a section's data is its draw function: only drawExtra's items hold an Extra)
    if (it.draw != drawExtra || it.data == nullptr) {
      continue;
    }
    const Extra& e = *static_cast<const Extra*>(it.data);
    int* v = extraValue(e);
    if (v == nullptr || e.kind < 0 || e.kind > 2) {
      continue;
    }
    // a slider's step: a twentieth of its range (5 for a percentage), at least 1
    const int step = e.kind == 2 ? std::max(1, (e.max - e.min) / 20) : 1;
    rows.push_back({{{it.tab, it.label, it.note, it.flags | (perFileValue(v) ? PORT_SETTING_PER_FILE : 0u), e.kind, v,
                      e.kind == 0 ? kOnOff : e.choices,
                      e.kind == 0 ? 2 : e.count, e.min, e.max, step, e.format, it.experimental},
                     it.group},
                    it.order});
  }
  std::stable_sort(rows.begin(), rows.end(), [](const Sorted& a, const Sorted& b) { return a.order < b.order; });
  std::vector<PortSettingsPageRow> out;
  for (const Sorted& r : rows) {
    out.push_back(r.r);
  }
  return out;
}

} // namespace

// Console-accurate mode (features/console_accurate.cpp): the keys of the
// settings marked "changes play", the features' and Run speed
extern "C" int portSettingsPlayKeys(const char** keys, int max) {
  int n = 0;
  for (const Item& it : extraItems()) {
    // (a choice of other settings has no key of its own: those settings are listed by theirs)
    if (n < max && it.draw == drawExtra && it.data != nullptr && (it.flags & kChangesPlay) &&
        static_cast<const Extra*>(it.data)->get == nullptr) {
      keys[n++] = static_cast<const Extra*>(it.data)->key;
    }
  }
  if (n < max) {
    keys[n++] = "run_speed";
  }
  return n;
}

extern "C" int portSettingsControls(PortSettingsControl* out, int max) {
  PortSettings* s = portSettings();
  int n = 0;
  // $TTYD_TR_DUMP (the list to translate, port/include/port/tr.h): every
  // choice's name once, the ones not on screen too
  static bool sDumped;
  if (!sDumped && SDL_getenv("TTYD_TR_DUMP") != nullptr) {
    sDumped = true;
    const auto names = [](const char* const* list, int count) {
      for (int i = 0; list != nullptr && i < count; i++) {
        portTr(list[i]);
      }
    };
    names(kRateNames, kRateCount), names(kCorners, 5), names(kFilters, 2), names(kTextSpeeds, 4), names(kRunSpeeds, 3);
    names(kCues, kCueCount), names(kOnOff, 2);
    for (const Extra& e : extras()) {
      names(e.choices, e.kind == 1 ? e.count : 0);
    }
  }
  for (const std::string& tab : allTabs()) {
    for (const PortSettingsPageRow& r : pageRows(tab, false)) {
      if (n < max) {
        out[n++] = r.c;
      }
    }
  }
  return n;
}

extern "C" int portSettingsPageRows(const char* tab, PortSettingsPageRow* out, int max) {
  int n = 0;
  for (const PortSettingsPageRow& r : pageRows(tab, true)) {
    if (n < max) {
      out[n++] = r;
    }
  }
  return n;
}

// A setting's name on the page by its key (English, for portTr), or nullptr when the page has no control of
// its own for it (an internal mark, a choice made of other settings): the undo offer after a crash names the
// setting changed by it (port/settings/features/soft_crash.cpp)
const char* portSettingsLabelOf(const char* key) {
  if (key == nullptr || key[0] == '\0') {
    return nullptr;
  }
  if (std::strcmp(key, "framerate") == 0) {
    return "Frame rate";
  }
  PortSettings* s = portSettings();
  const int* field = portSettingsFieldValue(key);
  for (const PauseField& f : kPauseFields) {
    if ((f.field != nullptr && field != nullptr && &(s->*f.field) == field) ||
        (f.field == nullptr && f.key != nullptr && std::strcmp(f.key, key) == 0)) {
      return f.label;
    }
  }
  for (const Item& it : extraItems()) {
    if (!it.section && it.draw == drawExtra && it.data != nullptr) {
      const Extra& e = *static_cast<const Extra*>(it.data);
      if (e.get == nullptr && std::strcmp(e.key, key) == 0) {
        return it.label;
      }
    }
  }
  return nullptr;
}

// Experimental (port/include/port/labs.h): each feature's own switch, for one that changes play (its place:
// with its rows, settings_layout.cpp), found by its own words and its settings' labels
namespace {
const bool sLabsAdded = [] {
  for (int i = 0; i < portLabCount(); i++) {
    const PortLabInfo* l = portLabAt(i);
    bool modeSwitch = false; // (Remix's, Curtain call's: the mode's "Show" row, mode_switches.cpp)
    for (int m = 0; m < portModeCount(); m++) {
      modeSwitch |= std::strcmp(portModeAt(m)->key, l->key) == 0;
    }
    if (l->optIn && !modeSwitch && !portLabStashed(l->id)) { // (a stashed one has no switch: labs.h)
      portSettingsDeclare(l->key, l->on, 0, 1);
      portSettingsAddToggle(PORT_EXPERIMENTAL_TAB, l->name, l->note, l->flags, l->key, l->keywords);
    }
  }
  return true;
}();
} // namespace

// The Start menu's search (Settings Plan 2, G1): its own file, with this file's matching
#include "port/settings_search.h"
#include "settings_search.inc"
