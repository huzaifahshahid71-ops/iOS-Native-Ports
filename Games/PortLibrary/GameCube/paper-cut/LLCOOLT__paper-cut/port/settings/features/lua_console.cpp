// Lua mods' console (port/include/port/lua_mods.h, docs/LUA_MODDING.md):
// what the mods print and their errors, over the game (Lua console, F4, in
// Controls > Bindings), with Reload (every Lua mod started again from its
// files); a short notice when a mod stops on an error; and the Mods tab's
// section with the same two buttons. Lua dev mode (the "lua_dev" setting,
// lua_host.cpp): a folder mod reloads in place when its files change, and the
// mods stopped by an error stay listed on screen until their files are fixed.
#include "port/bindings.h"
#include "port/text_scale.h"
#include "port/lua_mods.h"
#include "port/menu_tap.h"    // (portMenuOpen: the notices wait while a menu is up)
#include "port/player_menu.h" // (portPlayerMenuStartMenuUp)
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstring>
#include <string>

namespace {

bool sOpen;
bool sFocused; // the console had the focus at its last drawing (Escape and B close it: portLuaConsoleFocused)
bool sToBottom;
int sSeen; // lines when last drawn (new ones scroll to the bottom)
Uint64 sReloadedAt; // the last Start again's (its "Started again." for a few seconds)

// Online and in a replay the Lua mods the run started with stay (lua_host.cpp): no starting them again
bool reloadLocked() { return portStateSyncLinked() != 0 || portReplayActive() != 0; }

// Reload (the console's) or Start every Lua mod again (the section's): started again, or why not
void reloadButton(const char* label, bool console) {
  const bool locked = reloadLocked();
  ImGui::BeginDisabled(locked);
  if (ImGui::Button(portTrLabel(label))) {
    portLuaReloadAll();
    sReloadedAt = SDL_GetTicks();
  }
  ImGui::EndDisabled();
  if (locked) {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr("Online or in a replay, Lua mods can't start again until it's over."));
  } else if (sReloadedAt != 0 && SDL_GetTicks() - sReloadedAt < 4000) {
    ImGui::SameLine();
    ImGui::TextUnformatted(portTr("Started again."));
  } else if (console) {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr("Reload starts every Lua mod again from its files (not online)."));
  }
}

void consoleWindow() {
  const ImVec2 display = ImGui::GetIO().DisplaySize;
  ImGui::SetNextWindowPos(ImVec2(display.x * 0.05f, display.y * 0.55f), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(display.x * 0.6f, display.y * 0.4f), ImGuiCond_FirstUseEver);
  if (!ImGui::Begin(portTrLabel("Lua console###lua_console"), &sOpen, ImGuiWindowFlags_NoFocusOnAppearing)) {
    sFocused = false;
    ImGui::End();
    return;
  }
  // the way back while it has the focus (Escape, B with the page open, Android's back, the mouse's back): closed
  const bool focused = ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows);
  if (focused && sFocused && (ImGui::IsKeyPressed(ImGuiKey_Escape, false) || ImGui::IsMouseClicked(3))) {
    sOpen = false;
  }
  sFocused = focused && sOpen;
  if (ImGui::Button(portTrLabel("Clear##lua_console"))) {
    portLuaConsoleClear();
  }
  ImGui::SameLine();
  reloadButton("Reload##lua_console", true);
  ImGui::Separator();
  ImGui::BeginChild("##lua_console_lines", ImVec2(0.f, 0.f), ImGuiChildFlags_None,
                    ImGuiWindowFlags_HorizontalScrollbar);
  const int n = portLuaConsoleCount();
  if (n == 0) {
    ImGui::TextDisabled("%s", portTr("Nothing yet: what Lua mods print, and their errors, show here."));
  }
  for (int i = 0; i < n; i++) {
    int error = 0;
    const char* line = portLuaConsoleLine(i, &error);
    if (line == nullptr) {
      break;
    }
    if (error) {
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.45f, 0.4f, 1.0f));
    }
    ImGui::TextUnformatted(line);
    if (error) {
      ImGui::PopStyleColor();
    }
  }
  if (n != sSeen || sToBottom) {
    ImGui::SetScrollHereY(1.f);
    sSeen = n;
    sToBottom = false;
  }
  ImGui::EndChild();
  ImGui::End();
}

// The notices over the game (a mod stopped; Lua dev mode's list) are the game's own window and font (the UI kit,
// port/ui_kit.h), the size of its other notices, under the status bar; never over a menu (with the Start menu up
// they wait: on a phone the hand-drawn box sat over its tabs, its letters a few pixels high).
constexpr float kNoticeScale = 0.6f;

// a box of title and body (the body a mod's own words: the font's letters only, never translated) at the top:
// pale red with red words (something to fix), or pale green with green ones (all well again)
void post(const char* id, const char* title, const std::string& body, bool good = false) {
  static char made[4096];
  portTextForGame(body.c_str(), made, sizeof(made));
  const char* head = portUiGameText(title);
  const float room = 2.f * portUiSafeHalfWidth() - 48.f, line = 24.f * kNoticeScale;
  const int headLines = portUiTextLines(kNoticeScale, room, head);
  const int bodyLines = made[0] != '\0' ? portUiTextLines(kNoticeScale, room, made) : 0;
  const float w = std::min(std::max(portUiMeasure(head, kNoticeScale), made[0] != '\0' ? portUiMeasure(made, kNoticeScale) : 0.f),
                           room) + 28.f;
  const float h = line * float(headLines + bodyLines) + 16.f;
  const float top = portUiTopClear(8.f);
  portUiPostWindow(id, -w * 0.5f, top, w, h, good ? 0xE2F2DCFFu : 0xFFE4DCFFu);
  portUiPostText(id, -w * 0.5f + 14.f, top - 6.f, kNoticeScale, PORT_UI_INK, PORT_UI_LEFT, room, head);
  if (made[0] != '\0') {
    portUiPostText(id, -w * 0.5f + 14.f, top - 6.f - line * float(headLines), kNoticeScale, good ? 0x1E6A26FFu : 0x9A2018FFu,
                   PORT_UI_LEFT, room, made);
  }
}

// A mod stopped: a line at the top for a few seconds.
void notice() {
  unsigned long long at = 0;
  const char* error = portLuaLastError(&at);
  if (error == nullptr || SDL_GetTicks() - at > 6000) {
    return;
  }
  post("luamod", "A Lua mod stopped (Lua console: {LUA}):", error);
}

// Lua dev mode: every mod stopped by an error, with where and why, at the top until its files are fixed
// (each reload clears it or says the new error)
bool devPanel() {
  static char text[4096];
  if (portLuaDevErrors(text, sizeof(text)) == 0) {
    return false;
  }
  std::string body;
  for (const char* at = text; *at != '\0';) {
    const char* tab = std::strchr(at, '\t');
    const char* eol = std::strchr(at, '\n');
    if (eol == nullptr) {
      eol = at + std::strlen(at);
    }
    if (tab != nullptr && tab < eol) {
      body += std::string(at, tab) + ": " + std::string(tab + 1, eol) + "\n";
    }
    at = *eol == '\n' ? eol + 1 : eol;
  }
  while (!body.empty() && body.back() == '\n') {
    body.pop_back();
  }
  post("luadev", "Lua dev mode: fix the file and the mod reloads by itself.", body);
  return true;
}

// Lua dev mode: a fixed edit's reload said for a few seconds (the error panel just went: without a word it read as
// the mod gone quiet), the mod's id under it
bool reloadedNotice() {
  unsigned ago = 0;
  const char* id = portLuaDevReloaded(&ago);
  if (id == nullptr || !portLuaDevMode() || ago > 180) { /* (3 seconds) */
    return false;
  }
  post("luadev", "Lua dev mode: reloaded.", id, true);
  return true;
}

// the kit's poster (each game frame): the notices, unless the console shows them or a menu is up
void poster() {
  if (sOpen || portMenuOpen() || portPlayerMenuStartMenuUp()) {
    return;
  }
  if (!devPanel() && !reloadedNotice()) {
    notice();
  }
}

void draw(int pageOpen) {
  (void)pageOpen;
  if (sOpen) {
    consoleWindow();
  } else {
    sFocused = false;
  }
}

void section(int inGame) {
  if (ImGui::Button(portTrLabel(sOpen ? "Close the Lua console" : "Open the Lua console"))) {
    sOpen = !sOpen;
    sToBottom = true;
  }
  if (inGame) {
    ImGui::SameLine();
    reloadButton("Start every Lua mod again", false);
  }
}

const bool sAdded = [] {
  portSettingsAddSection("Mods", "Lua mods",
                         "Mods with a lua folder run Lua scripts (docs/LUA_MODDING.md): each in a sandbox of its own, "
                         "with no file or network access. With Lua dev mode on, a folder mod starts again by itself "
                         "when its Lua files change. Online, they run only when both players have the same Lua mods.",
                         0, section, "lua script scripting console reload hot mods code print error");
  portSettingsDeclare("lua_dev", 0, 0, 1);
  portSettingsAddToggle("Mods", "Lua dev mode",
                        "For mod makers: a folder Lua mod reloads as soon as its files change, "
                        "and its errors stay on screen until fixed. Not online or in a replay.",
                        0, "lua_dev", "lua dev developer mode hot reload live edit watch error mods script");
  portSettingsAddOverlay(draw, nullptr);
  portUiAddPoster(poster);
  portBindingsSetHandler(PORT_BIND_LUA_CONSOLE, [](int down, int repeat) {
    if (down && !repeat) {
      sOpen = !sOpen;
      sToBottom = true;
    }
    return 1;
  });
  return true;
}();

} // namespace

// settings_ui.cpp: the console has the focus, so Escape (and B with the page open) is its, not the page's
// or a game menu's
extern "C" int portLuaConsoleFocused(void) { return sOpen && sFocused ? 1 : 0; }
