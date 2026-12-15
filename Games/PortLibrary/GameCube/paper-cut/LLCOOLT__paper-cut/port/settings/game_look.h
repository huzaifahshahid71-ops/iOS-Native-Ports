// The game's own look on Paper Cut's Dear ImGui pages that must stay Dear ImGui (port/settings/features/game_look.cpp):
// the message log, the touch controls, the map editor, a custom level's results, the photo mode's help, the frame
// advance hint, the second-language subtitle. Drawn from the game's own data once the disc's are loaded:
//
//  - text in the game's font (fontmgr's glyph sheet, its letters' widths), outlined as the HUD's numbers where it
//    sits on the picture; a letter the release's font hasn't (Japanese on the US and EU releases) falls back to the
//    page's own font, so nothing goes missing;
//  - the window frame (msgWindow.tpl's, as windowDispGX_Waku_col draws it: its corners kept, its edges stretched),
//    tinted white for a window, any colour for a key or a tile.
//
// Before the game's textures are in (the launcher, a disc error), everything falls back to Dear ImGui's own drawing.
#pragma once

#include <imgui.h>

namespace gamelook {

// the game's font and frame are made (the disc's are loaded)
bool ready();
// The one scale source for everything drawn in this look: a 2D unit of the game's (its picture is 480 of them
// high at every aspect) in Dear ImGui's pixels now. Sizes are given in units through it (unit() * 20 is a line
// of the game's help text), never in fixed pixels, so they follow the window from 480p to 4K and a phone.
float unit();
// a body font size for pages of Dear ImGui widgets (the editor's panel): 14 units (21 px at 720p), never under 13 px
float bodyPx();

// the window frame from p0 to p1 (window pixels), tinted (white: the game's window), corners curve pixels
void frame(ImDrawList* dl, ImVec2 p0, ImVec2 p1, ImU32 tint, float curve);

// text (UTF-8) in the game's font, its line px pixels high, its top-left at pos; edge: outlined in the HUD's dark
// ink (text over the picture). Returns its width. Lines break at '\n' only.
float text(ImDrawList* dl, ImVec2 pos, float px, ImU32 colour, const char* utf8, bool edge = false);
// its size as drawn
ImVec2 measure(float px, const char* utf8);
// text broken between words to wrap pixels; its size as drawn
ImVec2 textWrapped(ImDrawList* dl, ImVec2 pos, float px, ImU32 colour, const char* utf8, float wrap, bool edge = false);
ImVec2 measureWrapped(float px, const char* utf8, float wrap);

// The game's colours for a page in its look
constexpr ImU32 kWhite = IM_COL32(255, 255, 255, 255);
constexpr ImU32 kInk = IM_COL32(0, 0, 0, 255);
constexpr ImU32 kGrey = IM_COL32(160, 160, 160, 255);
constexpr ImU32 kTab = IM_COL32(0x2B, 0xA4, 0xFF, 255);
constexpr ImU32 kGold = IM_COL32(0xB0, 0x5A, 0x00, 255);
constexpr ImU32 kChosen = IM_COL32(0xFF, 0xE8, 0x90, 255); // a chosen tile (the kit's)

// a notice as the kit's (port/ui_kit.h): the game's white window round text in its font, ink on white, its middle
// at x and its foot at bottom (window pixels); broken between words to wrap (0: no limit); returns its size
ImVec2 notice(ImDrawList* dl, float x, float bottom, float px, const char* utf8, float wrap = 0.f,
              ImU32 ink = kInk);

// one of the game's icons (an icon id: an item's, a button's picture) as a texture, its size in *w, *h; none
// (an empty id) before the icons are loaded
ImTextureID icon(int id, int* w = nullptr, int* h = nullptr);

// a Dear ImGui window drawn as the game's: its frame instead of the window's background (call right after Begin,
// with ImGuiWindowFlags_NoBackground); the title in the blue tab when title isn't null
void windowFrame(const char* title = nullptr, float titlePx = 0.f); // (titlePx 0: the window's font, a little larger)

// a button as the game's keys: its frame round the label in its font, the chosen tile's cream when the pointer or a
// controller is on it, grey ink when it can't be pressed; the game's OK sound when pressed. Returns pressed.
bool button(const char* id, const char* label, float px, bool enabled = true);

// Dear ImGui's own widgets (fields, lists, sliders) in the game's palette: ink on white, keys white turning the
// chosen cream, sliders the tab's blue; push before Begin, pop after End. sounds() once a frame after the windows:
// the game's OK on a press, its cursor sound when a controller moves to another item.
void pushStyle();
void popStyle();
// A tool window (the crash and report windows, the Lua console, the video export) in the game's look for as
// long as this lives: the palette pushed when the game's font and frame are read (on), popped at the scope's
// end. With on, the window is begun with flags() added and frameHere(title) called right after Begin.
struct Scope {
  bool on;
  Scope() : on(ready()) {
    if (on) {
      pushStyle();
    }
  }
  ~Scope() {
    if (on) {
      popStyle();
    }
  }
  Scope(const Scope&) = delete;
  Scope& operator=(const Scope&) = delete;
  ImGuiWindowFlags flags() const { return on ? ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoBackground : 0; }
  // the frame and the title's tab, and room under the tab
  void frameHere(const char* title) const {
    if (on) {
      windowFrame(title, unit() * 16.f);
      ImGui::Dummy(ImVec2(1.f, unit() * 6.f));
    }
  }
};
void sounds();

// text in the game's font laid out as a Dear ImGui item (the cursor moves past it); wrap 0: lines break at '\n' only
ImVec2 label(const char* utf8, float px, ImU32 colour = kInk, float wrap = 0.f);

} // namespace gamelook
