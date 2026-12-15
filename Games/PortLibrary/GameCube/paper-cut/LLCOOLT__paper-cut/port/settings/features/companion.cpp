// The second screen (port/include/port/companion.h): its setting (Display >
// Second screen), and on the desktop its presenter, a window of its own
// ("Paper Cut companion"), on another monitor when there is one. It draws
// with a Dear ImGui context of its own through SDL_Renderer, never the
// game's renderer, in the launcher's paper style, a few times a second.
// Android's presenter is in Java (port/android, TtydCompanion.java); iOS has
// none yet.
#include "port/companion.h"
#include "port/companion_dash.h"
#include "port/companion_menu.h"
#include "port/large_text.h"
#include "port/offscreen.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../launcher_style.h"

#include <SDL3/SDL.h>
#include <aurora/aurora.h>
#include <imgui.h>
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
#define COMPANION_WINDOW 1
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <vector>

extern "C" {
extern const unsigned char portFontBold[];
extern const unsigned int portFontBold_size;
extern const unsigned char portFontMedium[];
extern const unsigned int portFontMedium_size;
extern const unsigned char portIcon64[];
}
// tr.cpp: the system's Japanese merged into the font just added, for these characters
ImFont* portTrMergeJapaneseRanges(float px, const ImWchar* ranges);
#endif

namespace {

#ifdef COMPANION_WINDOW

constexpr float kLoad = 2.f; // fonts loaded at twice their size, drawn smaller
constexpr ImU32 kNight = IM_COL32(24, 28, 74, 255);
constexpr ImU32 kNight2 = IM_COL32(70, 44, 110, 255);
constexpr ImU32 kBlack = IM_COL32(0, 0, 0, 255);
// the page behind everything: the purple, or black (Second screen background, GitHub #67)
void backdrop(ImDrawList* dl, ImVec2 size) {
  const bool black = portCompanionBlackBackground() != 0;
  dl->AddRectFilledMultiColor(ImVec2(0, 0), size, black ? kBlack : kNight, black ? kBlack : kNight,
                              black ? kBlack : kNight2, black ? kBlack : kNight2);
}
constexpr ImU32 kHp = IM_COL32(214, 44, 52, 255);
constexpr ImU32 kFp = IM_COL32(64, 140, 220, 255);
constexpr ImU32 kTrack = IM_COL32(222, 196, 160, 255);
constexpr ImU32 kMuted = IM_COL32(128, 98, 74, 255);

SDL_Window* sWindow;
SDL_Renderer* sRenderer;
SDL_Texture* sMenuTex; // the second screen's Start menu's picture (companion_menu.h)
unsigned sMenuSeen;
std::vector<unsigned char> sMenuPixels;
// the picture's size and whose (the dashboard's is its own shape, port/companion_dash.h), and its texture's size
int sMenuW = PORT_COMPANION_MENU_WIDTH, sMenuH = PORT_COMPANION_MENU_HEIGHT, sMenuDash;
int sTexW, sTexH;
ImGuiContext* sCtx;
bool sFailed, sCloseAsked, sFontsDirty;
bool sInputPending; // an event on the window since the last draw
Uint64 sLastDraw, sLastFonts;
float sStyleScale;
PortCompanionSnapshot sSnap;
int sPrevScene = -1;
int sUseItem = -1; // the item whose target is being asked
int sUseItemId = 0; // and its id, as it was when asked
ImFont* sHeading;
ImFont* sBody;
ImFont* sBig;
std::set<ImWchar> sGlyphs; // the characters past Latin-1 shown so far (Japanese)

// --- Fonts: Fredoka, with the system's Japanese merged for the characters shown ---

// notes the characters of text the fonts lack (they are added at the next rebuild)
const char* noteText(const char* text) {
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p != 0;) {
    unsigned cp = *p;
    int n = 1;
    if (cp >= 0xF0) {
      cp = ((cp & 0x07) << 18) | ((p[1] & 0x3F) << 12) | ((p[2] & 0x3F) << 6) | (p[3] & 0x3F), n = 4;
    } else if (cp >= 0xE0) {
      cp = ((cp & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F), n = 3;
    } else if (cp >= 0xC0) {
      cp = ((cp & 0x1F) << 6) | (p[1] & 0x3F), n = 2;
    }
    for (int i = 1; i < n; i++) {
      if (p[i] == 0) {
        return text;
      }
    }
    p += n;
    // (not the main page's button icons, U+E000 on: port/include/port/button_markup.h; no font has them)
    if (cp > 0xFF && cp != 0x2013 && cp != 0x2026 && cp <= 0xFFFF && (cp < 0xE000 || cp > 0xF8FF) &&
        sGlyphs.insert(static_cast<ImWchar>(cp)).second) {
      sFontsDirty = true;
    }
  }
  return text;
}

// the port's English in the menu language
const char* T(const char* english) {
  return noteText(portTr(english));
}

ImFont* addFont(const unsigned char* data, unsigned int size, float px, const ImVector<ImWchar>& extra) {
  ImFontConfig cfg;
  cfg.FontDataOwnedByAtlas = false; // the embedded array stays ours
  cfg.OversampleH = 2;
  cfg.OversampleV = 1;
  static const ImWchar kLatin[] = {0x0020, 0x00FF, 0x2013, 0x2026, 0};
  ImFont* f = ImGui::GetIO().Fonts->AddFontFromMemoryTTF(const_cast<unsigned char*>(data), static_cast<int>(size), px,
                                                         &cfg, kLatin);
  if (extra.Size > 1) {
    portTrMergeJapaneseRanges(px, extra.Data);
  }
  return f;
}

void buildFonts() {
  static ImVector<ImWchar> sRanges; // read when the atlas is built (the next frame)
  ImGuiIO& io = ImGui::GetIO();
  if (io.Fonts->TexID != 0) {
    ImGui_ImplSDLRenderer3_DestroyFontsTexture();
  }
  io.Fonts->Clear();
  sRanges.clear();
  ImFontGlyphRangesBuilder b;
  for (ImWchar c : sGlyphs) {
    b.AddChar(c);
  }
  b.BuildRanges(&sRanges);
  sBody = addFont(portFontMedium, portFontMedium_size, 17.f * kLoad, sRanges);
  sHeading = addFont(portFontBold, portFontBold_size, 21.f * kLoad, sRanges);
  sBig = addFont(portFontBold, portFontBold_size, 30.f * kLoad, sRanges);
  io.FontDefault = sBody;
  sFontsDirty = false;
  sLastFonts = SDL_GetTicks();
}

// --- The window ---

// the window's place and size: on another monitor when there is one, else
// beside the game's window if there is room
void placeWindow(int* x, int* y, int* w, int* h) {
  SDL_Window* game = aurora_get_window();
  const SDL_DisplayID gameDisplay = game != nullptr ? SDL_GetDisplayForWindow(game) : 0;
  int count = 0;
  SDL_DisplayID* displays = SDL_GetDisplays(&count);
  SDL_DisplayID other = 0;
  for (int i = 0; displays != nullptr && i < count; i++) {
    if (displays[i] != gameDisplay) {
      other = displays[i];
      break;
    }
  }
  SDL_free(displays);
  const SDL_DisplayID d = other != 0 ? other : gameDisplay;
  float scale = d != 0 ? SDL_GetDisplayContentScale(d) : 1.f;
  scale = scale > 0.f ? scale : 1.f;
  SDL_Rect r{0, 0, 0, 0};
  if (d == 0 || !SDL_GetDisplayUsableBounds(d, &r) || r.w <= 0 || r.h <= 0) {
    *x = *y = SDL_WINDOWPOS_UNDEFINED;
    *w = static_cast<int>(600 * scale);
    *h = static_cast<int>(560 * scale);
    return;
  }
  *w = std::min(static_cast<int>(600 * scale), r.w);
  *h = std::min(static_cast<int>(560 * scale), r.h - static_cast<int>(40 * scale));
  if (other != 0) {
    *x = r.x + (r.w - *w) / 2;
    *y = r.y + (r.h - *h) / 2;
    return;
  }
  int gx = 0, gy = 0, gw = 0, gh = 0;
  if (game != nullptr && !(SDL_GetWindowFlags(game) & SDL_WINDOW_FULLSCREEN) && SDL_GetWindowPosition(game, &gx, &gy) &&
      SDL_GetWindowSize(game, &gw, &gh)) {
    const int gap = static_cast<int>(12 * scale);
    if (gx + gw + gap + *w <= r.x + r.w) {
      *x = gx + gw + gap;
      *y = std::max(r.y + static_cast<int>(30 * scale), gy);
      return;
    }
    if (gx - gap - *w >= r.x) {
      *x = gx - gap - *w;
      *y = std::max(r.y + static_cast<int>(30 * scale), gy);
      return;
    }
  }
  *x = *y = SDL_WINDOWPOS_UNDEFINED;
}

bool openWindow() {
  int x, y, w, h;
  placeWindow(&x, &y, &w, &h);
  SDL_PropertiesID props = SDL_CreateProperties();
  SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Paper Cut second screen"); // tests and development only
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, x);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, y);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, w);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, h);
  SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, true);
  // clicks on it leave the game's window with the keyboard and the focus
  SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_FOCUSABLE_BOOLEAN, false);
  // $TTYD_OFFSCREEN (port/include/port/offscreen.h): drawn, never shown
  SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN, portOffscreen() != 0);
  sWindow = SDL_CreateWindowWithProperties(props);
  SDL_DestroyProperties(props);
  if (sWindow == nullptr) {
    std::printf("[companion] no window: %s\n", SDL_GetError());
    return false;
  }
  if (SDL_Surface* icon = SDL_CreateSurfaceFrom(64, 64, SDL_PIXELFORMAT_RGBA32, (void*)portIcon64, 64 * 4)) {
    SDL_SetWindowIcon(sWindow, icon);
    SDL_DestroySurface(icon);
  }
  sRenderer = SDL_CreateRenderer(sWindow, nullptr);
  if (sRenderer == nullptr) {
    std::printf("[companion] no renderer: %s\n", SDL_GetError());
    SDL_DestroyWindow(sWindow);
    sWindow = nullptr;
    return false;
  }
  SDL_SetRenderVSync(sRenderer, 0); // never holds the game's frame back
  ImGuiContext* prev = ImGui::GetCurrentContext();
  sCtx = ImGui::CreateContext();
  ImGui::SetCurrentContext(sCtx);
  ImGuiIO& io = ImGui::GetIO();
  io.IniFilename = nullptr;
  io.LogFilename = nullptr;
  ImGui_ImplSDL3_InitForSDLRenderer(sWindow, sRenderer);
  ImGui_ImplSDLRenderer3_Init(sRenderer);
  buildFonts();
  ImGui::SetCurrentContext(prev);
  sStyleScale = 0.f;
  sPrevScene = -1;
  portCompanionSetActive(1);
  std::printf("[companion] window open (%dx%d)\n", w, h);
  std::fflush(stdout);
  return true;
}

void closeWindow() {
  if (sWindow == nullptr) {
    return;
  }
  ImGuiContext* prev = ImGui::GetCurrentContext();
  ImGui::SetCurrentContext(sCtx);
  ImGui_ImplSDLRenderer3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext(sCtx);
  ImGui::SetCurrentContext(prev != sCtx ? prev : nullptr);
  sCtx = nullptr;
  if (sMenuTex != nullptr) {
    SDL_DestroyTexture(sMenuTex);
    sMenuTex = nullptr;
  }
  SDL_DestroyRenderer(sRenderer);
  SDL_DestroyWindow(sWindow);
  sRenderer = nullptr;
  sWindow = nullptr;
  portCompanionSetActive(0);
}

// --- Drawing ---

float sScale = 1.f;
ImVec2 sCardA;
float sCardW;

float px(float v) {
  return v * sScale;
}

// a paper card around what is drawn between cardBegin and cardEnd
void cardBegin() {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  dl->ChannelsSplit(2);
  dl->ChannelsSetCurrent(1);
  sCardA = ImGui::GetCursorScreenPos();
  sCardW = ImGui::GetContentRegionAvail().x - px(6);
  ImGui::Dummy(ImVec2(0, px(4)));
  ImGui::Indent(px(14));
  ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + sCardW - px(28));
}

void cardEnd() {
  ImGui::PopTextWrapPos();
  ImGui::Unindent(px(14));
  ImGui::Dummy(ImVec2(0, px(4)));
  ImDrawList* dl = ImGui::GetWindowDrawList();
  dl->ChannelsSetCurrent(0);
  launcherPaperCard(dl, sCardA, ImVec2(sCardA.x + sCardW, ImGui::GetCursorScreenPos().y), sScale * 0.6f);
  dl->ChannelsMerge();
  ImGui::Dummy(ImVec2(0, px(8)));
}

float innerWidth() {
  return sCardW - px(28);
}

void heading(const char* text) {
  ImGui::PushFont(sHeading);
  ImGui::TextUnformatted(text);
  ImGui::PopFont();
}

// a labelled bar: "label  value/max" over a rounded gauge
void bar(const char* label, int value, int max, ImU32 color, float width) {
  char text[64];
  std::snprintf(text, sizeof(text), "%s %d/%d", label, value, max);
  ImGui::TextUnformatted(text);
  const ImVec2 a = ImGui::GetCursorScreenPos();
  const float h = px(9);
  ImDrawList* dl = ImGui::GetWindowDrawList();
  dl->AddRectFilled(a, ImVec2(a.x + width, a.y + h), kTrack, h * 0.5f);
  const float f = max > 0 ? std::clamp(static_cast<float>(value) / static_cast<float>(max), 0.f, 1.f) : 0.f;
  if (f > 0.f) {
    dl->AddRectFilled(a, ImVec2(a.x + std::max(width * f, h), a.y + h), color, h * 0.5f);
  }
  ImGui::Dummy(ImVec2(width, h + px(2)));
}

// the Star Power gauge: one sparkle a star, filled by the power there is
void starPower(int sp, int maxSp) {
  const int stars = maxSp / 100;
  char text[64];
  std::snprintf(text, sizeof(text), "%s %d.%02d/%d", T("Star Power"), sp / 100, sp % 100, stars);
  ImGui::TextUnformatted(text);
  if (stars <= 0) {
    return;
  }
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const ImVec2 a = ImGui::GetCursorScreenPos();
  const float r = px(11), step = px(26);
  for (int i = 0; i < stars; i++) {
    const ImVec2 c(a.x + r + step * i, a.y + r);
    const float fill = std::clamp((sp - i * 100) / 100.f, 0.f, 1.f);
    launcherSparkle(dl, c, r, IM_COL32(190, 156, 116, 255));
    if (fill > 0.f) {
      launcherSparkle(dl, c, r * (0.35f + 0.65f * fill), fill >= 1.f ? kGold : IM_COL32(246, 196, 69, 170));
    }
  }
  ImGui::Dummy(ImVec2(step * stars, r * 2 + px(2)));
}

void crystalStars(const PortCompanionSnapshot& s) {
  static const ImU32 kColors[7] = {IM_COL32(170, 220, 255, 255), IM_COL32(60, 190, 90, 255),
                                   IM_COL32(246, 196, 69, 255),  IM_COL32(220, 40, 60, 255),
                                   IM_COL32(50, 100, 230, 255),  IM_COL32(150, 50, 160, 255),
                                   IM_COL32(255, 170, 220, 255)};
  ImGui::TextUnformatted(T("Crystal Stars"));
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const ImVec2 a = ImGui::GetCursorScreenPos();
  const float r = px(12), step = px(30);
  for (int i = 0; i < 7; i++) {
    const ImVec2 c(a.x + r + step * i, a.y + r);
    const bool found = (s.crystalStars >> i) & 1;
    ImGui::SetCursorScreenPos(ImVec2(c.x - r, c.y - r));
    ImGui::PushID(i);
    ImGui::InvisibleButton("star", ImVec2(r * 2, r * 2));
    ImGui::PopID();
    if (found) {
      launcherSparkle(dl, c, r * 1.15f, IM_COL32(255, 255, 255, 255));
      launcherSparkle(dl, c, r, kColors[i]);
      if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", noteText(s.crystalNames[i]));
      }
    } else {
      launcherSparkle(dl, c, r * 0.7f, IM_COL32(214, 186, 146, 255));
    }
  }
  ImGui::SetCursorScreenPos(ImVec2(a.x, a.y + r * 2 + px(4)));
  ImGui::Dummy(ImVec2(step * 7, 0));
}

// a row of small value boxes (level, Star Points, coins ...)
void counters(const PortCompanionSnapshot& s) {
  // the coins, Star Pieces and Shine Sprites by the game's own names
  const struct {
    const char* label;
    int value;
  } kItems[] = {{T("Level"), s.level},
                {T("Star Points"), s.starPoints},
                {noteText(s.coinName), s.coins},
                {noteText(s.pieceName), s.starPieces},
                {noteText(s.spriteName), s.shineSprites}};
  const int cols = innerWidth() > px(400) ? 5 : 3;
  if (ImGui::BeginTable("counters", cols)) {
    for (const auto& it : kItems) {
      ImGui::TableNextColumn();
      ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertU32ToFloat4(kMuted));
      ImGui::TextWrapped("%s", it.label);
      ImGui::PopStyleColor();
      ImGui::PushFont(sHeading);
      ImGui::Text("%d", it.value);
      ImGui::PopFont();
    }
    ImGui::EndTable();
  }
}

const PortCompanionMember* partnerOut(const PortCompanionSnapshot& s) {
  for (int i = 1; i < s.memberCount; i++) {
    if (s.members[i].out == 1) {
      return &s.members[i];
    }
  }
  return nullptr;
}

void partyPanel(const PortCompanionSnapshot& s) {
  cardBegin();
  counters(s);
  ImGui::Spacing();
  const float w = innerWidth();
  const float half = (w - px(16)) * 0.5f;
  ImGui::BeginGroup();
  bar(T("FP"), s.fp, s.maxFp, kFp, half);
  ImGui::EndGroup();
  ImGui::SameLine(0, px(16));
  ImGui::BeginGroup();
  char bp[64];
  std::snprintf(bp, sizeof(bp), "%s %d/%d", T("BP left"), s.bp, s.maxBp);
  ImGui::TextUnformatted(bp);
  ImGui::EndGroup();
  starPower(s.sp, s.maxSp);
  crystalStars(s);
  cardEnd();

  // the party: Mario, then each partner; a tap switches to that partner
  cardBegin();
  heading(T("Party"));
  for (int i = 0; i < s.memberCount; i++) {
    const PortCompanionMember& m = s.members[i];
    const bool canSwitch = i > 0 && m.out == 0 && s.fieldReady;
    const ImVec2 a = ImGui::GetCursorScreenPos();
    const float rowH = px(46);
    ImGui::PushID(i);
    ImGui::BeginDisabled(!canSwitch && i > 0 && m.out != 1);
    const bool pressed = ImGui::InvisibleButton("member", ImVec2(w, rowH)) && canSwitch;
    const bool hovered = ImGui::IsItemHovered() && canSwitch;
    ImGui::EndDisabled();
    ImGui::PopID();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    if (m.out == 1 || hovered) {
      dl->AddRectFilled(a, ImVec2(a.x + w, a.y + rowH), m.out == 1 ? IM_COL32(246, 196, 69, 110) : IM_COL32(246, 196, 69, 60),
                        px(8));
    }
    const ImU32 ink = m.out == -1 ? kMuted : kInk;
    dl->AddText(sHeading, sHeading->FontSize * ImGui::GetIO().FontGlobalScale, ImVec2(a.x + px(8), a.y + px(4)), ink,
                noteText(m.name));
    for (int k = 0; k < m.rank; k++) {
      launcherSparkle(dl, ImVec2(a.x + px(14) + px(14) * k, a.y + px(35)), px(6), kGold);
    }
    const char* note = m.out == 1 ? T("With Mario") : m.out == -1 ? T("Away") : nullptr;
    if (note != nullptr) {
      dl->AddText(ImVec2(a.x + px(14) + px(14) * m.rank, a.y + px(27)), kMuted, note);
    }
    // the HP gauge on the right half
    const float gx = a.x + w * 0.45f, gw = w * 0.55f - px(8);
    char hp[32];
    std::snprintf(hp, sizeof(hp), "%s %d/%d", T("HP"), m.hp, m.maxHp);
    dl->AddText(ImVec2(gx, a.y + px(6)), ink, hp);
    const float gy = a.y + px(30), gh = px(9);
    dl->AddRectFilled(ImVec2(gx, gy), ImVec2(gx + gw, gy + gh), kTrack, gh * 0.5f);
    const float f = m.maxHp > 0 ? std::clamp(static_cast<float>(m.hp) / static_cast<float>(m.maxHp), 0.f, 1.f) : 0.f;
    if (f > 0.f) {
      dl->AddRectFilled(ImVec2(gx, gy), ImVec2(gx + std::max(gw * f, gh), gy + gh), kHp, gh * 0.5f);
    }
    if (pressed) {
      portCompanionTap(PORT_COMPANION_TAP_PARTNER, m.id, 0);
    }
  }
  if (s.memberCount > 1) {
    ImGui::TextDisabled("%s", T("Tap a partner to switch."));
  }
  cardEnd();

  // the bag: a tap uses an item, as the Start menu would
  cardBegin();
  heading(T("Items"));
  if (s.itemCount == 0) {
    ImGui::TextDisabled("%s", T("The bag is empty."));
  }
  const PortCompanionMember* out = partnerOut(s);
  const float cell = (w - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
  for (int i = 0; i < s.itemCount; i++) {
    const PortCompanionItem& it = s.items[i];
    if (i % 2 == 1) {
      ImGui::SameLine();
    }
    ImGui::PushID(i);
    ImGui::BeginDisabled(!it.usable || !s.fieldReady);
    if (ImGui::Button(noteText(it.name), ImVec2(cell, 0))) {
      if (it.hp > 0 && out != nullptr) {
        sUseItem = i;
        sUseItemId = it.id;
        ImGui::OpenPopup("use");
      } else {
        portCompanionTap(PORT_COMPANION_TAP_ITEM, i, 0);
      }
    }
    ImGui::EndDisabled();
    if (ImGui::BeginPopup("use")) {
      // (the bag is read again every 33 ms: the item used in the game or the bag sorted since, the
      // popup closes rather than use whatever now sits at its place)
      if (sUseItem != i || it.id != sUseItemId) {
        ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
        ImGui::PopID();
        continue;
      }
      ImGui::TextUnformatted(T("Use on"));
      if (ImGui::Button(noteText(s.members[0].name), ImVec2(px(160), 0))) {
        portCompanionTap(PORT_COMPANION_TAP_ITEM, sUseItem, 0);
        ImGui::CloseCurrentPopup();
      }
      if (out != nullptr && ImGui::Button(noteText(out->name), ImVec2(px(160), 0))) {
        portCompanionTap(PORT_COMPANION_TAP_ITEM, sUseItem, 1);
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }
    ImGui::PopID();
  }
  if (s.itemCount > 0) {
    ImGui::TextDisabled("%s", s.fieldReady ? T("Tap an item to use it.") : T("Items can be used in the field."));
  }
  cardEnd();

  // the badges worn
  cardBegin();
  char title[96];
  std::snprintf(title, sizeof(title), "%s (%d)", T("Badges worn"), s.badgeTotal);
  heading(title);
  if (s.badgeCount == 0) {
    ImGui::TextDisabled("%s", T("No badges worn."));
  } else if (ImGui::BeginTable("badges", 2)) {
    ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("bp", ImGuiTableColumnFlags_WidthFixed, px(70));
    for (int i = 0; i < s.badgeCount; i++) {
      const PortCompanionBadge& b = s.badges[i];
      ImGui::TableNextColumn();
      if (b.count > 1) {
        ImGui::Text("%s x%d", noteText(b.name), b.count);
      } else {
        ImGui::TextUnformatted(noteText(b.name));
      }
      ImGui::TableNextColumn();
      ImGui::TextDisabled("%d %s", b.bp * b.count, T("BP"));
    }
    ImGui::EndTable();
  }
  cardEnd();
}

void mapPanel(const PortCompanionSnapshot& s) {
  cardBegin();
  ImGui::PushFont(sBig);
  ImGui::TextUnformatted(noteText(s.area[0] != '\0' ? s.area : s.map));
  ImGui::PopFont();
  ImGui::TextDisabled("%s", s.map);
  ImGui::Spacing();
  heading(T("Where next"));
  ImGui::TextWrapped("%s", s.hint[0] != '\0' ? noteText(s.hint) : T("The story is over: go wherever you like."));
  cardEnd();

  cardBegin();
  heading(T("This room"));
  if (s.piecesTotal + s.spritesTotal == 0) {
    ImGui::TextDisabled("%s", T("No Star Pieces or Shine Sprites here."));
  } else {
    if (s.piecesTotal > 0) {
      ImGui::Text("%s: %d/%d", noteText(s.pieceName), s.pieces, s.piecesTotal);
    }
    if (s.spritesTotal > 0) {
      ImGui::Text("%s: %d/%d", noteText(s.spriteName), s.sprites, s.spritesTotal);
    }
  }
  // the room seen from above: Mario, the partner, the people and the enemies
  const float bw = s.boxMax[0] - s.boxMin[0], bh = s.boxMax[1] - s.boxMin[1];
  if (bw > 1.f && bh > 1.f && s.dotCount > 0) {
    ImGui::Spacing();
    const float w = innerWidth();
    const float h = std::clamp(w * bh / bw, px(80), px(320));
    const float k = std::min(w / bw, h / bh);
    const ImVec2 a = ImGui::GetCursorScreenPos();
    const ImVec2 o(a.x + (w - bw * k) * 0.5f, a.y + (h - bh * k) * 0.5f);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(o, ImVec2(o.x + bw * k, o.y + bh * k), IM_COL32(232, 210, 172, 255), px(8));
    dl->AddRect(o, ImVec2(o.x + bw * k, o.y + bh * k), IM_COL32(190, 156, 116, 255), px(8), 0, px(1.5f));
    static const ImU32 kDot[4] = {IM_COL32(214, 44, 52, 255), IM_COL32(246, 196, 69, 255), IM_COL32(64, 140, 220, 255),
                                  IM_COL32(60, 40, 30, 255)};
    // the field's x across, z (towards the camera) down
    for (int i = 0; i < s.dotCount; i++) {
      const PortCompanionDot& d = s.dots[i];
      const ImVec2 c(o.x + (d.x - s.boxMin[0]) * k, o.y + (d.z - s.boxMin[1]) * k);
      const float r = d.kind == 0 ? px(7) : px(5);
      dl->AddCircleFilled(c, r + px(1.5f), IM_COL32(255, 255, 255, 255));
      dl->AddCircleFilled(c, r, kDot[d.kind & 3]);
    }
    ImGui::Dummy(ImVec2(w, h));
    // the legend
    const char* const kLegend[4] = {"Mario", "Partner", "People", "Enemies"};
    for (int i = 0; i < 4; i++) {
      if (i > 0) {
        ImGui::SameLine(0, px(14));
      }
      const ImVec2 c = ImGui::GetCursorScreenPos();
      dl->AddCircleFilled(ImVec2(c.x + px(5), c.y + ImGui::GetTextLineHeight() * 0.5f), px(5), kDot[i]);
      ImGui::Dummy(ImVec2(px(12), ImGui::GetTextLineHeight()));
      ImGui::SameLine(0, px(4));
      ImGui::TextUnformatted(i == 0 ? noteText(s.members[0].name) : T(kLegend[i]));
    }
  }
  cardEnd();

  // the area's map (area_maps.cpp draws it, as on the settings page)
  if (s.areaMap.roomCount > 0) {
    cardBegin();
    heading(T("This area"));
    char line[96];
    std::snprintf(line, sizeof(line), T("%d of %d rooms visited"), s.areaMap.visited, s.areaMap.roomCount);
    ImGui::TextUnformatted(line);
    portAreaMapDraw(s.areaMap, innerWidth(), px(360), px(1));
    cardEnd();
  }
}

// watching an online room (port/include/port/spectate.h): whom to watch, a tap each
void watchPanel(const PortCompanionSnapshot& s) {
  cardBegin();
  heading(T("Watching"));
  const float w = innerWidth();
  for (int i = 0; i < s.watchCount && i < 5; i++) {
    const bool on = i == s.watchPick;
    ImGui::PushID(i);
    if (on) {
      ImGui::PushStyleColor(ImGuiCol_Button, kGold);
    }
    if (ImGui::Button(noteText(s.watchNames[i]), ImVec2(w, px(40)))) {
      portCompanionTap(PORT_COMPANION_TAP_WATCH, i, 0);
    }
    if (on) {
      ImGui::PopStyleColor();
    }
    ImGui::PopID();
  }
  ImGui::TextDisabled("%s", T("Tap a player to follow them, or the free camera."));
  cardEnd();
}

void battlePanel(const PortCompanionSnapshot& s) {
  if (s.scene != 2) {
    cardBegin();
    ImGui::TextDisabled("%s", T("No battle now."));
    cardEnd();
    return;
  }
  cardBegin();
  char turn[48];
  std::snprintf(turn, sizeof(turn), "%s %d", T("Turn"), s.turn);
  heading(turn);
  starPower(s.sp, s.maxSp);
  if (s.orderCount > 0) {
    ImGui::Spacing();
    ImGui::TextUnformatted(T("Turn order"));
    ImDrawList* dl = ImGui::GetWindowDrawList();
    for (int i = 0; i < s.orderCount; i++) {
      const ImVec2 a = ImGui::GetCursorScreenPos();
      if (i == s.orderActive) {
        dl->AddRectFilled(ImVec2(a.x - px(6), a.y), ImVec2(a.x + innerWidth(), a.y + ImGui::GetTextLineHeight()),
                          IM_COL32(246, 196, 69, 120), px(6));
      }
      ImGui::Text("%d. %s", i + 1, noteText(s.order[i]));
    }
  }
  cardEnd();
  for (int i = 0; i < s.enemyCount; i++) {
    const PortCompanionEnemy& e = s.enemies[i];
    cardBegin();
    if (e.acting) {
      const ImVec2 a = ImGui::GetCursorScreenPos();
      launcherSparkle(ImGui::GetWindowDrawList(), ImVec2(a.x + innerWidth() - px(10), a.y + px(10)), px(10), kGold);
    }
    heading(noteText(e.name));
    if (e.hpShown) {
      bar(T("HP"), e.hp, e.maxHp, kHp, innerWidth() * 0.6f);
    }
    if (e.known) {
      if (e.text[0] != '\0') { // the Tattle Log's text has the numbers
        ImGui::TextWrapped("%s", noteText(e.text));
      } else {
        ImGui::Text("%s %d", T("Defense"), e.defense);
      }
    } else {
      ImGui::TextDisabled("%s", T("Not tattled yet."));
    }
    cardEnd();
  }
}

// --- The Start menu: the game's own, its picture with buttons under it ---

// the picture as last read back, in its texture; false: none yet
bool menuPicture() {
  if (!portCompanionMenuReady()) {
    return false;
  }
  if (sMenuPixels.empty()) {
    sMenuPixels.resize(PORT_COMPANION_PICTURE_MAX_BYTES);
  }
  const unsigned before = sMenuSeen;
  int w = 0, h = 0, dash = 0;
  if (portCompanionMenuPictureEx(sMenuPixels.data(), static_cast<int>(sMenuPixels.size()), &w, &h, &dash,
                                 &sMenuSeen) == 0) {
    return false;
  }
  if (sMenuSeen != before) { // (the pixels copied are this size)
    sMenuW = w;
    sMenuH = h;
    sMenuDash = dash;
  }
  if (sMenuTex != nullptr && (sTexW != sMenuW || sTexH != sMenuH)) {
    SDL_DestroyTexture(sMenuTex);
    sMenuTex = nullptr;
  }
  bool made = false;
  if (sMenuTex == nullptr) {
    sMenuTex = SDL_CreateTexture(sRenderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, sMenuW, sMenuH);
    if (sMenuTex == nullptr) {
      return false;
    }
    SDL_SetTextureScaleMode(sMenuTex, SDL_SCALEMODE_LINEAR);
    sTexW = sMenuW;
    sTexH = sMenuH;
    made = true;
  }
  if (sMenuSeen != before || made) {
    SDL_UpdateTexture(sMenuTex, nullptr, sMenuPixels.data(), sMenuW * 4);
  }
  return true;
}

// a round button with a letter or an arrow (dir 0-3: up, down, left, right); true when clicked
bool menuButton(ImDrawList* dl, ImVec2 c, float r, const char* letter, int dir, ImU32 face) {
  const ImVec2 m = ImGui::GetIO().MousePos;
  const bool over = (m.x - c.x) * (m.x - c.x) + (m.y - c.y) * (m.y - c.y) <= r * r;
  const bool down = over && ImGui::IsMouseDown(0);
  dl->AddCircleFilled(ImVec2(c.x, c.y + px(2)), r, IM_COL32(0, 0, 0, 90));
  dl->AddCircleFilled(ImVec2(c.x, c.y + (down ? px(1) : 0.f)), r, face);
  dl->AddCircle(ImVec2(c.x, c.y + (down ? px(1) : 0.f)), r, kGold, 0, px(2));
  const float y = c.y + (down ? px(1) : 0.f);
  if (letter != nullptr) {
    ImFont* f = sBig != nullptr ? sBig : ImGui::GetFont();
    const float size = r * 1.1f;
    const ImVec2 t = f->CalcTextSizeA(size, FLT_MAX, 0.f, letter);
    dl->AddText(f, size, ImVec2(c.x - t.x / 2, y - t.y / 2), IM_COL32(255, 255, 255, 255), letter);
  } else {
    const float a = r * 0.45f;
    ImVec2 p[3];
    switch (dir) {
    case 0: p[0] = {c.x, y - a}; p[1] = {c.x + a, y + a * 0.7f}; p[2] = {c.x - a, y + a * 0.7f}; break;
    case 1: p[0] = {c.x, y + a}; p[1] = {c.x - a, y - a * 0.7f}; p[2] = {c.x + a, y - a * 0.7f}; break;
    case 2: p[0] = {c.x - a, y}; p[1] = {c.x + a * 0.7f, y - a}; p[2] = {c.x + a * 0.7f, y + a}; break;
    default: p[0] = {c.x + a, y}; p[1] = {c.x - a * 0.7f, y + a}; p[2] = {c.x - a * 0.7f, y - a}; break;
    }
    dl->AddTriangleFilled(p[0], p[1], p[2], IM_COL32(255, 255, 255, 255));
  }
  return over && ImGui::IsMouseClicked(0);
}

void drawMenu() {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  ImDrawList* dl = ImGui::GetBackgroundDrawList();
  backdrop(dl, size);
  // the picture, 4:3, as wide as it fits above the buttons (the whole window when they are hidden: the Lab
  // second_screen_controls, the menu taking the controller and touch itself)
  // (the dashboard: its own shape, the whole window, no buttons: its page has its own)
  const bool buttons = portCompanionButtonsShown() != 0 && !sMenuDash;
  const float barH = buttons ? std::min(px(96), size.y * 0.3f) : 0.f;
  const float aspect = sMenuW > 0 ? static_cast<float>(sMenuH) / static_cast<float>(sMenuW) : 0.75f;
  float w = size.x, h = w * aspect;
  if (h > size.y - barH) {
    h = size.y - barH;
    w = h / aspect;
  }
  const ImVec2 p0((size.x - w) / 2, std::max(0.f, (size.y - barH - h) / 2));
  const ImVec2 p1(p0.x + w, p0.y + h);
  dl->AddImage(reinterpret_cast<ImTextureID>(sMenuTex), p0, p1);
  const ImVec2 m = ImGui::GetIO().MousePos;
  const bool inside = m.x >= p0.x && m.x < p1.x && m.y >= p0.y && m.y < p1.y;
  if (portCompanionTouchMode()) {
    // the mouse as a finger: pressed, dragged, let go (a tap, or a drag through the list)
    static bool sDown;
    static ImVec2 sLast;
    if (ImGui::IsMouseClicked(0) && inside) {
      sDown = true;
      sLast = m;
      portCompanionMenuTouch(PORT_COMPANION_TOUCH_DOWN, (m.x - p0.x) / w, (m.y - p0.y) / h);
    } else if (sDown && ImGui::IsMouseReleased(0)) {
      sDown = false;
      portCompanionMenuTouch(PORT_COMPANION_TOUCH_UP, (m.x - p0.x) / w, (m.y - p0.y) / h);
    } else if (sDown && (m.x != sLast.x || m.y != sLast.y)) {
      sLast = m;
      portCompanionMenuTouch(PORT_COMPANION_TOUCH_MOVE, (m.x - p0.x) / w, (m.y - p0.y) / h);
    }
    // a right click backs out and the wheel steps, as the mouse does in the game's own menus
    if (ImGui::IsMouseClicked(1) && inside) {
      portCompanionMenuButton(PORT_COMPANION_BUTTON_B);
    }
    const float wheel = ImGui::GetIO().MouseWheel;
    if (wheel != 0.f && inside) {
      portCompanionMenuButton(wheel > 0.f ? PORT_COMPANION_BUTTON_UP : PORT_COMPANION_BUTTON_DOWN);
    }
  } else if (ImGui::IsMouseClicked(0) && inside) {
    portCompanionMenuTap((m.x - p0.x) / w, (m.y - p0.y) / h);
  }
  if (!buttons) {
    return;
  }
  // under it: L and the arrows on the left, B and A on the right, R between
  const float r = std::min(barH * 0.3f, size.x / 30.f);
  const float cy = std::min(size.y - barH / 2, p1.y + barH / 2);
  const float step = r * 2.5f;
  float x = r * 1.6f;
  struct Btn {
    const char* letter;
    int dir, button;
    ImU32 face;
  };
  const ImU32 grey = IM_COL32(110, 96, 140, 255);
  const Btn left[] = {{"L", 0, PORT_COMPANION_BUTTON_L, grey},
                      {nullptr, 2, PORT_COMPANION_BUTTON_LEFT, grey},
                      {nullptr, 0, PORT_COMPANION_BUTTON_UP, grey},
                      {nullptr, 1, PORT_COMPANION_BUTTON_DOWN, grey},
                      {nullptr, 3, PORT_COMPANION_BUTTON_RIGHT, grey},
                      {"R", 0, PORT_COMPANION_BUTTON_R, grey}};
  for (const Btn& b : left) {
    if (menuButton(dl, ImVec2(x, cy), r, b.letter, b.dir, b.face)) {
      portCompanionMenuButton(b.button);
    }
    x += step;
  }
  if (menuButton(dl, ImVec2(size.x - r * 1.6f - step * 4, cy), r * 0.85f, "Z", 0, grey)) {
    portCompanionMenuButton(PORT_COMPANION_BUTTON_Z); // the sort menu
  }
  if (menuButton(dl, ImVec2(size.x - r * 1.6f - step * 3, cy), r * 0.85f, "X", 0, grey)) {
    portCompanionMenuButton(PORT_COMPANION_BUTTON_X);
  }
  if (menuButton(dl, ImVec2(size.x - r * 1.6f - step * 2, cy), r * 0.85f, "Y", 0, grey)) {
    portCompanionMenuButton(PORT_COMPANION_BUTTON_Y);
  }
  if (menuButton(dl, ImVec2(size.x - r * 1.6f - step, cy), r, "B", 0, IM_COL32(220, 180, 40, 255))) {
    portCompanionMenuButton(PORT_COMPANION_BUTTON_B);
  }
  if (menuButton(dl, ImVec2(size.x - r * 1.6f, cy), r * 1.15f, "A", 0, IM_COL32(40, 170, 120, 255))) {
    portCompanionMenuButton(PORT_COMPANION_BUTTON_A);
  }
}

void drawUi() {
  if (menuPicture()) {
    drawMenu();
    return;
  }
  const PortCompanionSnapshot& s = sSnap;
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  ImDrawList* bg = ImGui::GetBackgroundDrawList();
  backdrop(bg, size);
  bg->AddRectFilled(ImVec2(0, 0), ImVec2(size.x, px(6)), kCurtain);
  bg->AddRectFilled(ImVec2(0, px(6)), ImVec2(size.x, px(9)), kGold);
  ImGui::SetNextWindowPos(ImVec2(0, px(9)));
  ImGui::SetNextWindowSize(ImVec2(size.x, size.y - px(9)));
  ImGui::Begin("companion", nullptr,
               ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                   ImGuiWindowFlags_NoBringToFrontOnFocus);
  if (s.scene == 0) {
    cardBegin();
    heading(T("Paper Cut companion"));
    ImGui::TextWrapped("%s", T("The Start menu's information, the map and the battle show here while a game runs."));
    cardEnd();
    ImGui::End();
    return;
  }
  // a battle brings its tab forward; its end, the party's
  int select = s.scene != sPrevScene ? (s.scene == 2 ? 2 : 0) : -1;
  sPrevScene = s.scene;
  static const char* sTestTab = SDL_getenv("TTYD_COMPANION_TAB"); // tests: a tab shown (0-2), the window unclickable
  if (sTestTab != nullptr && (select >= 0 || s.scene == 1)) {
    select = std::atoi(sTestTab);
  }
  if (ImGui::BeginTabBar("tabs")) {
    const char* const kTabs[3] = {"Party", "Map", "Battle"};
    for (int t = 0; t < 3; t++) {
      if (ImGui::BeginTabItem(portTrLabel(kTabs[t]), nullptr, select == t ? ImGuiTabItemFlags_SetSelected : 0)) {
        noteText(portTr(kTabs[t]));
        ImGui::BeginChild("page", ImVec2(0, 0), ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground);
        if (s.watchCount > 0 && t != 2) {
          watchPanel(s); // (a watcher's: first on the Party and Map tabs)
        }
        if (t == 0) {
          partyPanel(s);
        } else if (t == 1) {
          mapPanel(s);
        } else {
          battlePanel(s);
        }
        ImGui::EndChild();
        ImGui::EndTabItem();
      }
    }
    ImGui::EndTabBar();
  }
  ImGui::End();
}

void drawWindow() {
  ImGuiContext* prev = ImGui::GetCurrentContext();
  ImGui::SetCurrentContext(sCtx);
  if (sFontsDirty && SDL_GetTicks() - sLastFonts > 500) {
    buildFonts();
  }
  float scale = SDL_GetWindowDisplayScale(sWindow);
  scale = scale > 0.f ? scale : 1.f;
  // Large text (Accessibility, 1 to 2: port/include/port/large_text.h): the whole page grows with it, letters,
  // rows, cards and padding together (the fonts are loaded at twice their size, so they stay sharp to 2)
  scale *= std::clamp(portLargeTextScale(), 1.f, 2.f);
  if (scale != sStyleScale) {
    sStyleScale = scale;
    ImGui::GetStyle() = ImGuiStyle();
    launcherPaperStyle(ImGui::GetStyle(), scale * 0.8f);
    ImGui::GetStyle().Colors[ImGuiCol_PopupBg] = ImGui::ColorConvertU32ToFloat4(kPaper);
    ImGui::GetStyle().Colors[ImGuiCol_Text] = ImGui::ColorConvertU32ToFloat4(kInk);
    ImGui::GetStyle().Colors[ImGuiCol_Tab] = ImGui::ColorConvertU32ToFloat4(IM_COL32(236, 214, 176, 255));
    ImGui::GetIO().FontGlobalScale = scale / kLoad;
  }
  sScale = scale;
  ImGui_ImplSDLRenderer3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();
  drawUi();
  ImGui::Render();
  if (portCompanionBlackBackground()) {
    SDL_SetRenderDrawColor(sRenderer, 0, 0, 0, 255);
  } else {
    SDL_SetRenderDrawColor(sRenderer, 24, 28, 74, 255);
  }
  SDL_RenderClear(sRenderer);
  ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), sRenderer);
  SDL_RenderPresent(sRenderer);
  // tests: the window's context kept current this many ms more, every game frame, so that Aurora's render
  // worker draws the game's ImGui frame meanwhile (aurora patch 0064: it never takes this context's backend)
  static const int sHoldMs = [] {
    const char* v = SDL_getenv("TTYD_COMPANION_HOLD_MS");
    return v != nullptr ? std::atoi(v) : 0;
  }();
  if (sHoldMs > 0) {
    SDL_Delay(static_cast<Uint32>(sHoldMs));
  }
  ImGui::SetCurrentContext(prev);
}

#endif // COMPANION_WINDOW

#ifdef __ANDROID__
// the setting only on a dual-screen device (TtydCompanion.java tells)
int dualScreen() {
  return portCompanionDualScreen();
}

const bool sAdded = [] {
  portCompanionSetting(); // declared at start, so the launcher's Settings tab has it
  static const char* const kChoices[] = {"Off", "On"};
  (void)kChoices;
  // the Lab second_screen_controls: the menu takes the controller and touch itself, its buttons hidden unless
  // asked for (portCompanionButtonsShown)
  portCompanionButtonsShown(); // declared at start
  portCompanionDashView();     // (second_screen_view: 0 the dashboard, the default; 1 the Start menu)
  // Second screen, its view and its buttons, one choice (settings merge 8): Off, Dashboard (the default), Menu (the
  // buttons hidden), Menu with buttons. The keys stay as saved: second_screen 0/1, second_screen_view 0 the
  // dashboard / 1 the menu, second_screen_buttons 0 hidden / 1 shown
  static const char* const kScreen[] = {"Off", "Dashboard", "Menu", "Menu with buttons"};
  portSettingsAddChoiceOf("Display", "Second screen",
                          "On a device with a second screen of its own (a dual-screen handheld). Dashboard: the map, "
                          "your party, items and badges and, in a battle, the enemies, all at a touch; its Menu "
                          "button shows the Start menu. Menu: the Start menu there, live while you play; with "
                          "buttons, the on-screen buttons under it.",
                          0, "second_screen_menu",
                          [] {
                            const int* on = portSettingsFind("second_screen");
                            const int* view = portSettingsFind("second_screen_view");
                            const int* buttons = portSettingsFind("second_screen_buttons");
                            if (on == nullptr || *on == 0) {
                              return 0;
                            }
                            if (view == nullptr || *view == 0) {
                              return 1;
                            }
                            return buttons != nullptr && *buttons != 0 ? 3 : 2;
                          },
                          [](int v) {
                            if (int* on = portSettingsFind("second_screen")) {
                              *on = v > 0 ? 1 : 0;
                            }
                            if (int* view = portSettingsFind("second_screen_view"); view != nullptr && v > 0) {
                              *view = v >= 2 ? 1 : 0;
                            }
                            if (int* buttons = portSettingsFind("second_screen_buttons"); buttons != nullptr && v >= 2) {
                              *buttons = v == 3 ? 1 : 0;
                            }
                          },
                          kScreen, 4,
                          "companion dual screen display thor second start menu dashboard map buttons touch controller");
  portSettingsSetShown("second_screen_menu", dualScreen);
  // behind the menu: the purple, or black (an OLED screen, the DS's look: GitHub #67)
  portCompanionBlackBackground(); // declared first
  static const char* const kBackground[] = {"Purple", "Black"};
  portSettingsAddChoice("Display", "Second screen background", "Behind the menu on the second screen. Black suits OLED screens.",
                        0, "second_screen_bg", kBackground, 2,
                        "companion dual screen second background black purple oled colour color ds thor");
  portSettingsSetShown("second_screen_bg", []() -> int {
    const int* on = portSettingsFind("second_screen");
    return dualScreen() && (on == nullptr || *on != 0);
  });
  portSettingsSetInside("Second screen background", "Second screen"); // (in its panel: 8 rows a page)
  return true;
}();
#endif

// Second screen background declared at start everywhere (the desktop's window reads it too: tests)
const bool sBackgroundDeclared = [] {
  portCompanionBlackBackground();
  return true;
}();

} // namespace

extern "C" int portCompanionEvent(const void* sdlEvent) {
#ifdef COMPANION_WINDOW
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  if (sWindow == nullptr || SDL_GetWindowFromEvent(e) != sWindow) {
    return 0;
  }
  if (e->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
    sCloseAsked = true;
    return 1;
  }
  ImGuiContext* prev = ImGui::GetCurrentContext();
  ImGui::SetCurrentContext(sCtx);
  ImGui_ImplSDL3_ProcessEvent(e);
  ImGui::SetCurrentContext(prev);
  sInputPending = true; // (drawn at the next frame, not after the idle wait)
  return 1;
#else
  (void)sdlEvent;
  return 0;
#endif
}

extern "C" void portCompanionDraw(void) {
#ifdef COMPANION_WINDOW
  static bool sClosed;
  if (sCloseAsked) {
    // closed with its own button: for the rest of the run
    sCloseAsked = false;
    sClosed = true;
  }
  if (sClosed || portCompanionSetting() == 0 || aurora_get_window() == nullptr) {
    closeWindow();
    sFailed = false;
    return;
  }
  if (sWindow == nullptr) {
    if (sFailed) {
      return;
    }
    if (!openWindow()) {
      sFailed = true; // not again until the setting is turned off and on
      return;
    }
  }
  const Uint64 now = SDL_GetTicks();
  static const bool sEveryFrame = SDL_getenv("TTYD_COMPANION_HOLD_MS") != nullptr; // tests: drawn every frame
  // A new picture of the menu, or input on the window: drawn now, every game frame it comes (GitHub #67: a
  // 33 ms wait here held the window to 30 a second whatever came). Idle (no new picture, no input: the
  // panels, or the menu held), 30 a second.
  unsigned latest = sMenuSeen;
  const bool fresh = portCompanionMenuReady() && portCompanionMenuPicture(nullptr, &latest) != sMenuSeen;
  if ((!sEveryFrame && !fresh && !sInputPending && now - sLastDraw < 33) ||
      (SDL_GetWindowFlags(sWindow) & SDL_WINDOW_MINIMIZED)) {
    return;
  }
  sLastDraw = now;
  sInputPending = false;
  portCompanionCopy(&sSnap);
  drawWindow();
#endif
}

extern "C" void portCompanionShutdown(void) {
#ifdef COMPANION_WINDOW
  closeWindow();
#endif
}
