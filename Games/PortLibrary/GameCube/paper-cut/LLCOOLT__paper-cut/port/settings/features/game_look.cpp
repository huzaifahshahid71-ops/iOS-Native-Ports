// The game's own look on Paper Cut's Dear ImGui pages (port/settings/game_look.h): its font and window frame as
// Dear ImGui textures, made once the disc's are loaded.
#include "../game_look.h"
#include "../launcher_shot.h"
#include "port/cosmetics.h"
#include "port/font_pc.h"
#include "port/large_text.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <aurora/imgui.h>
#include <imgui_internal.h> // (sounds(): the active and the controller's items)
#include <dolphin/gx.h>

#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

bool portCosmeticsDecode(const PortTexInfo& t, std::vector<uint8_t>& out); // cosmetics.cpp
extern "C" int portWakuTexture(PortTexInfo* out);                         // src/driver/windowdrv.c

namespace gamelook {
namespace {

struct Font {
  bool made = false;
  ImTextureID tex{};
  PortFontLayout layout{};
  float space = 2.f; // between letters (fontmgr's charspace: 4 on the Japanese release)
} sFont;

struct Frame {
  bool made = false;
  ImTextureID tex{};
} sFrame;

// a letter: its glyph in the game's font, or -1 (drawn with the page's font)
std::unordered_map<uint32_t, int>& glyphs() {
  static auto* m = new std::unordered_map<uint32_t, int>;
  return *m;
}

bool makeFont() {
  if (sFont.made) {
    return true;
  }
  PortFontLayout l{};
  if (!portFontLayout(&l) || l.sheet == nullptr || ImGui::GetCurrentContext() == nullptr) {
    return false;
  }
  PortTexInfo t{};
  t.data = l.sheet;
  t.width = l.sheetWidth;
  t.height = l.sheetHeight;
  t.format = GX_TF_I4;
  std::vector<uint8_t> px;
  if (!portCosmeticsDecode(t, px)) {
    return false;
  }
  for (size_t i = 0; i + 3 < px.size(); i += 4) {
    const uint8_t a = px[i]; // (an intensity sheet: white, its intensity the cover, as the game's TEV takes it)
    px[i] = px[i + 1] = px[i + 2] = 255;
    px[i + 3] = a;
  }
  sFont.tex = aurora_imgui_add_texture(static_cast<uint32_t>(l.sheetWidth), static_cast<uint32_t>(l.sheetHeight),
                                       px.data());
  launcherShotTexture(sFont.tex, l.sheetWidth, l.sheetHeight, px.data()); // (the UI captures draw it too)
  sFont.layout = l;
  sFont.space = std::strcmp(PORT_GAME_ID, "G8MJ01") == 0 ? 4.f : 2.f;
  sFont.made = true;
  return true;
}

bool makeFrame() {
  if (sFrame.made) {
    return true;
  }
  PortTexInfo t{};
  std::vector<uint8_t> px;
  if (ImGui::GetCurrentContext() == nullptr || !portWakuTexture(&t) || !portCosmeticsDecode(t, px)) {
    return false;
  }
  sFrame.tex = aurora_imgui_add_texture(static_cast<uint32_t>(t.width), static_cast<uint32_t>(t.height), px.data());
  launcherShotTexture(sFrame.tex, t.width, t.height, px.data());
  sFrame.made = true;
  return true;
}

// the next code point of UTF-8 text (advances p); 0 at its end
uint32_t nextCp(const char*& p) {
  const unsigned char c = static_cast<unsigned char>(*p);
  if (c == 0) {
    return 0;
  }
  int n = c < 0x80 ? 0 : (c & 0xE0) == 0xC0 ? 1 : (c & 0xF0) == 0xE0 ? 2 : (c & 0xF8) == 0xF0 ? 3 : 0;
  uint32_t cp = n == 0 ? c : n == 1 ? (c & 0x1F) : n == 2 ? (c & 0x0F) : (c & 0x07);
  p++;
  for (; n > 0 && (static_cast<unsigned char>(*p) & 0xC0) == 0x80; n--, p++) {
    cp = (cp << 6) | (static_cast<unsigned char>(*p) & 0x3F);
  }
  return cp;
}

int glyphOf(uint32_t cp) {
  auto& m = glyphs();
  if (auto it = m.find(cp); it != m.end()) {
    return it->second;
  }
  // the letter in the game's encoding (Latin-1, or the Japanese release's Shift-JIS), then its glyph
  char utf8[8] = {}, game[8] = {};
  if (cp < 0x80) {
    utf8[0] = static_cast<char>(cp);
  } else if (cp < 0x800) {
    utf8[0] = static_cast<char>(0xC0 | (cp >> 6));
    utf8[1] = static_cast<char>(0x80 | (cp & 0x3F));
  } else if (cp < 0x10000) {
    utf8[0] = static_cast<char>(0xE0 | (cp >> 12));
    utf8[1] = static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
    utf8[2] = static_cast<char>(0x80 | (cp & 0x3F));
  }
  int glyph = -1;
  if (utf8[0] != 0 && cp != '<' && cp != '>') {
    portTextForGame(utf8, game, sizeof(game));
    const unsigned char g0 = static_cast<unsigned char>(game[0]), g1 = static_cast<unsigned char>(game[1]);
    if (g0 != 0 && !(g0 == '?' && cp != '?')) {
      glyph = portFontGlyphOf(g1 != 0 ? (static_cast<uint32_t>(g0) << 8) | g1 : g0);
    }
  }
  m[cp] = glyph;
  return glyph;
}

// one line (to '\n' or the end): drawn when dl isn't null; its width
float line(ImDrawList* dl, ImVec2 pos, float px, ImU32 colour, const char* s, const char* end, bool edge) {
  const PortFontLayout& l = sFont.layout;
  const float scale = px / 24.f; // (the game's line: 24 units at scale 1, the kit's)
  ImFont* own = ImGui::GetFont();
  float x = pos.x;
  for (const char* p = s; p < end && *p != '\0';) {
    const char* at = p;
    const uint32_t cp = nextCp(p);
    if (cp == 0) {
      break;
    }
    const int g = glyphOf(cp);
    const uint8_t* w = g >= 0 ? portFontGlyphWidth(g) : nullptr;
    if (w == nullptr) {
      // a letter the game's font hasn't: the page's own, the same height
      float size = px * 0.9f;
      float adv = own->CalcTextSizeA(size, FLT_MAX, 0.f, at, p).x;
      float top = pos.y + px * 0.95f - size; // (its foot on the letters')
      const ImFontGlyph* pic = cp >= 0xE000 && cp <= 0xF8FF ? own->FindGlyphNoFallback(static_cast<ImWchar>(cp)) : nullptr;
      if (pic != nullptr && pic->Y1 > pic->Y0 && own->FontSize > 0.f) {
        // a button's picture: a little taller than the capitals, its middle on the letters' middle (sized from the
        // page font's capitals it came out small and raised: u12_s4's message log and photo help)
        const float want = px * 0.92f, k = want / (pic->Y1 - pic->Y0);
        const float middle = pos.y + (l.drawTop + l.drawHeight * 0.45f) * scale;
        size = own->FontSize * k;
        adv = pic->AdvanceX * k;
        top = middle - want * 0.5f - pic->Y0 * k;
      }
      if (dl != nullptr) {
        if (edge) {
          for (const ImVec2 o : {ImVec2(-1.5f, 0), ImVec2(1.5f, 0), ImVec2(0, -1.5f), ImVec2(0, 1.5f)}) {
            dl->AddText(own, size, ImVec2(x + o.x, top + o.y), IM_COL32(30, 20, 20, 255), at, p);
          }
        }
        dl->AddText(own, size, ImVec2(x, top), colour, at, p);
      }
      x += adv + sFont.space * scale;
      continue;
    }
    if (dl != nullptr && w[1] > 0) {
      const int index = g - l.firstGlyph;
      const int col = index % l.perRow, row = (index / l.perRow) % l.rows;
      const float u0 = (col * l.cellWidth + w[0]) / static_cast<float>(l.sheetWidth);
      const float u1 = (col * l.cellWidth + w[0] + w[1]) / static_cast<float>(l.sheetWidth);
      const float v0 = (row * l.cellHeight + l.drawTop) / static_cast<float>(l.sheetHeight);
      const float v1 = (row * l.cellHeight + l.drawTop + l.drawHeight) / static_cast<float>(l.sheetHeight);
      const ImVec2 a(x, pos.y + l.drawTop * scale), b(x + w[1] * scale, pos.y + (l.drawTop + l.drawHeight) * scale);
      if (edge) {
        // the HUD's outline: four copies 2 units off in fontColTbl[0]
        const float o = 2.f * scale;
        for (const ImVec2 d : {ImVec2(-o, 0), ImVec2(o, 0), ImVec2(0, -o), ImVec2(0, o)}) {
          dl->AddImage(sFont.tex, ImVec2(a.x + d.x, a.y + d.y), ImVec2(b.x + d.x, b.y + d.y), ImVec2(u0, v0),
                       ImVec2(u1, v1), IM_COL32(0x1E, 0x14, 0x14, (colour >> IM_COL32_A_SHIFT) & 0xFF));
        }
      }
      dl->AddImage(sFont.tex, a, b, ImVec2(u0, v0), ImVec2(u1, v1), colour);
    }
    x += (w[1] + sFont.space) * scale;
  }
  return x - pos.x;
}

// a line of s that fits wrap pixels, broken at a space (or anywhere, for text without spaces); its end
const char* fitLine(const char* s, float px, float wrap) {
  const char* end = s;
  while (*end != '\0' && *end != '\n') {
    end++;
  }
  if (wrap <= 0.f || line(nullptr, ImVec2(0, 0), px, 0, s, end, false) <= wrap) {
    return end;
  }
  const char* best = nullptr;
  const char* last = s;
  for (const char* p = s; p < end;) {
    const char* at = p;
    const uint32_t cp = nextCp(p);
    const bool cut = cp == ' ' || cp >= 0x3000; // (a space, or between Japanese letters)
    if (cut && at > s) {
      if (line(nullptr, ImVec2(0, 0), px, 0, s, cp == ' ' ? at : at, false) > wrap) {
        break;
      }
      best = at;
    }
    last = p;
  }
  (void)last;
  return best != nullptr ? best : end;
}

} // namespace

float unit() {
  const float h = ImGui::GetIO().DisplaySize.y;
  return h > 0.f ? h / 480.f : 1.f;
}

float bodyPx() {
  // (Large text and a phone's floor too: port/include/port/text_scale.h)
  return std::max(std::max(13.f, unit() * 14.f) * portLargeTextScale(), portUiTextPx(14.f));
}

bool ready() { return makeFont() && makeFrame(); }

ImTextureID icon(int id, int* w, int* h) {
  struct Made {
    ImTextureID tex{};
    int w = 0, h = 0;
  };
  static auto* sMade = new std::unordered_map<int, Made>;
  if (id < 0 || ImGui::GetCurrentContext() == nullptr) {
    return ImTextureID{};
  }
  auto it = sMade->find(id);
  if (it == sMade->end()) {
    PortTexInfo t{};
    std::vector<uint8_t> px;
    if (!portIconTexture(id, &t) || !portCosmeticsDecode(t, px)) {
      return ImTextureID{}; // (asked again later: the icons may not be in yet)
    }
    Made m;
    m.tex = aurora_imgui_add_texture(static_cast<uint32_t>(t.width), static_cast<uint32_t>(t.height), px.data());
    launcherShotTexture(m.tex, t.width, t.height, px.data());
    m.w = t.width;
    m.h = t.height;
    it = sMade->emplace(id, m).first;
  }
  if (w != nullptr) {
    *w = it->second.w;
  }
  if (h != nullptr) {
    *h = it->second.h;
  }
  return it->second.tex;
}

void frame(ImDrawList* dl, ImVec2 p0, ImVec2 p1, ImU32 tint, float curve) {
  if (!makeFrame()) {
    dl->AddRectFilled(p0, p1, tint, curve);
    dl->AddRect(p0, p1, IM_COL32(0, 0, 0, 90), curve, 0, 1.5f);
    return;
  }
  const float w = p1.x - p0.x, h = p1.y - p0.y;
  curve = std::min(curve, std::min(w, h) * 0.5f);
  const float xs[4] = {p0.x, p0.x + curve, p1.x - curve, p1.x};
  const float ys[4] = {p0.y, p0.y + curve, p1.y - curve, p1.y};
  const float us[4] = {0.f, 1.f / 3.f, 2.f / 3.f, 1.f};
  for (int j = 0; j < 3; j++) {
    for (int i = 0; i < 3; i++) {
      dl->AddImage(sFrame.tex, ImVec2(xs[i], ys[j]), ImVec2(xs[i + 1], ys[j + 1]), ImVec2(us[i], us[j]),
                   ImVec2(us[i + 1], us[j + 1]), tint);
    }
  }
}

float text(ImDrawList* dl, ImVec2 pos, float px, ImU32 colour, const char* utf8, bool edge) {
  if (utf8 == nullptr) {
    return 0.f;
  }
  if (!makeFont()) {
    dl->AddText(ImGui::GetFont(), px * 0.9f, pos, colour, utf8);
    return ImGui::GetFont()->CalcTextSizeA(px * 0.9f, FLT_MAX, 0.f, utf8).x;
  }
  float widest = 0.f, y = pos.y;
  for (const char* s = utf8;;) {
    const char* end = std::strchr(s, '\n');
    const char* stop = end != nullptr ? end : s + std::strlen(s);
    widest = std::max(widest, line(dl, ImVec2(pos.x, y), px, colour, s, stop, edge));
    if (end == nullptr) {
      break;
    }
    s = end + 1;
    y += px * 1.1f; // (the message windows' line spacing)
  }
  return widest;
}

ImVec2 measure(float px, const char* utf8) {
  if (utf8 == nullptr) {
    return ImVec2(0, 0);
  }
  if (!makeFont()) {
    return ImGui::GetFont()->CalcTextSizeA(px * 0.9f, FLT_MAX, 0.f, utf8);
  }
  float widest = 0.f;
  int lines = 1;
  for (const char* s = utf8;;) {
    const char* end = std::strchr(s, '\n');
    const char* stop = end != nullptr ? end : s + std::strlen(s);
    widest = std::max(widest, line(nullptr, ImVec2(0, 0), px, 0, s, stop, false));
    if (end == nullptr) {
      break;
    }
    s = end + 1;
    lines++;
  }
  return ImVec2(widest, px + px * 1.1f * float(lines - 1));
}

ImVec2 textWrapped(ImDrawList* dl, ImVec2 pos, float px, ImU32 colour, const char* utf8, float wrap, bool edge) {
  if (utf8 == nullptr) {
    return ImVec2(0, 0);
  }
  if (!makeFont()) {
    ImFont* f = ImGui::GetFont();
    if (dl != nullptr) {
      dl->AddText(f, px * 0.9f, pos, colour, utf8, nullptr, wrap);
    }
    return f->CalcTextSizeA(px * 0.9f, FLT_MAX, wrap, utf8);
  }
  float widest = 0.f, y = pos.y;
  const char* s = utf8;
  while (true) {
    const char* end = fitLine(s, px, wrap);
    const float w = line(dl, ImVec2(pos.x, y), px, colour, s, end, edge);
    widest = std::max(widest, w);
    y += px * 1.1f;
    if (*end == '\0') {
      break;
    }
    s = end + 1; // (past the space or the line break)
    while (*s == ' ') {
      s++;
    }
    if (*s == '\0') {
      break;
    }
  }
  return ImVec2(widest, y - pos.y);
}

ImVec2 measureWrapped(float px, const char* utf8, float wrap) { return textWrapped(nullptr, ImVec2(0, 0), px, 0, utf8, wrap); }

ImVec2 notice(ImDrawList* dl, float x, float bottom, float px, const char* utf8, float wrap, ImU32 ink) {
  const ImVec2 t = wrap > 0.f ? measureWrapped(px, utf8, wrap) : measure(px, utf8);
  const float padX = px * 1.0f, padY = px * 0.45f;
  const ImVec2 size(t.x + padX * 2.f, t.y + padY * 2.f);
  const ImVec2 p0(x - size.x * 0.5f, bottom - size.y);
  frame(dl, p0, ImVec2(p0.x + size.x, bottom), kWhite, std::min(size.y * 0.45f, px * 0.9f));
  if (wrap > 0.f) {
    textWrapped(dl, ImVec2(p0.x + padX, p0.y + padY), px, ink, utf8, wrap);
  } else {
    text(dl, ImVec2(p0.x + padX, p0.y + padY), px, ink, utf8);
  }
  return size;
}

void windowFrame(const char* title, float titlePx) {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const ImVec2 p0 = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
  const float u = titlePx > 0.f ? titlePx / 1.15f : ImGui::GetFontSize();
  float tabFoot = 0.f; // (the title tab's bottom, 0 with no title)
  dl->PushClipRectFullScreen();
  frame(dl, p0, ImVec2(p0.x + size.x, p0.y + size.y), kWhite, u * 1.2f);
  if (title != nullptr && title[0] != '\0') {
    const float px = u * 1.15f;
    const ImVec2 ts = measure(px, title);
    const float tw = ts.x + u * 2.f, th = px + u * 0.5f;
    const ImVec2 t0(p0.x + (size.x - tw) * 0.5f, p0.y - th * 0.5f);
    frame(dl, t0, ImVec2(t0.x + tw, t0.y + th), kTab, th * 0.4f);
    text(dl, ImVec2(t0.x + u, t0.y + (th - px) * 0.5f), px, kWhite, title);
    tabFoot = t0.y + th + 2.f;
  }
  dl->PopClipRect();
  // what the window shows clipped below its tab: a scrolled page's lines went under and through the title (judge
  // J1, r64_levelslua level_help_end_ui: "So baust du ein Level" crossed by a line). The window's own clip
  // (Begin's push, the top of the stack again here) is replaced by the same one starting under the tab; End pops
  // it as ever.
  // Scrolled down, the window's scroll-up arrow (map_editor.cpp scrollCue: its base 1.4 lines under the window's top,
  // half a line tall) sits under the tab: the clip starts one arrow-height lower, below it, so the arrow stands in a
  // clear band and never on a line's words (J1 r71_adfix2 lab_levels_look_43 level_help_end_ui).
  if (tabFoot > 0.f && ImGui::GetScrollY() > 0.5f) {
    const float fu = ImGui::GetFontSize(), arrowFoot = p0.y + fu * 1.4f + 2.f;
    tabFoot = tabFoot + fu * 0.5f > arrowFoot ? tabFoot + fu * 0.5f : arrowFoot;
  }
  if (tabFoot > 0.f) {
    const ImVec2 clipMin = dl->GetClipRectMin(), clipMax = dl->GetClipRectMax();
    if (clipMin.y < tabFoot && tabFoot < clipMax.y) {
      ImGui::PopClipRect();
      ImGui::PushClipRect(ImVec2(clipMin.x, tabFoot), clipMax, false);
    }
  }
}

bool button(const char* id, const char* label, float px, bool enabled) {
  const ImVec2 t = measure(px, label);
  const float padX = px * 0.8f, padY = px * 0.35f;
  const ImVec2 size(t.x + padX * 2.f, px + padY * 2.f);
  ImGui::PushStyleColor(ImGuiCol_NavCursor, IM_COL32(0, 0, 0, 0)); // (the chosen key shows as the game's)
  ImGui::BeginDisabled(!enabled);
  const bool pressed = ImGui::InvisibleButton(id, size);
  const bool chosen = enabled && (ImGui::IsItemHovered() || ImGui::IsItemFocused());
  const bool held = ImGui::IsItemActive();
  ImGui::EndDisabled();
  ImGui::PopStyleColor();
  ImDrawList* dl = ImGui::GetWindowDrawList();
  ImVec2 p0 = ImGui::GetItemRectMin(), p1 = ImGui::GetItemRectMax();
  if (held) { // (pressed in a little)
    p0.y += 1.f;
    p1.y += 1.f;
  }
  frame(dl, p0, p1, chosen ? kChosen : kWhite, size.y * 0.4f);
  text(dl, ImVec2(p0.x + padX, p0.y + padY), px, enabled ? kInk : kGrey, label);
  if (pressed) {
    portUiSfx(PORT_UI_SFX_OK);
  }
  return pressed;
}

namespace {
constexpr int kStyleColours = 24;
constexpr int kStyleVars = 6;
ImGuiID sLastNav, sLastActive;
} // namespace

void pushStyle() {
  const ImU32 key = IM_COL32(250, 248, 240, 255), keyDown = IM_COL32(0xF0, 0xD0, 0x60, 255);
  const ImU32 field = IM_COL32(232, 232, 232, 255), fieldOn = IM_COL32(242, 236, 214, 255);
  ImGui::PushStyleColor(ImGuiCol_Text, kInk);
  ImGui::PushStyleColor(ImGuiCol_TextDisabled, IM_COL32(0x70, 0x70, 0x70, 255)); // (A0 is faint on the frame)
  ImGui::PushStyleColor(ImGuiCol_WindowBg, kWhite);
  ImGui::PushStyleColor(ImGuiCol_ChildBg, IM_COL32(0, 0, 0, 0));
  ImGui::PushStyleColor(ImGuiCol_PopupBg, kWhite);
  ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 60));
  ImGui::PushStyleColor(ImGuiCol_FrameBg, field);
  ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, fieldOn);
  ImGui::PushStyleColor(ImGuiCol_FrameBgActive, kChosen);
  ImGui::PushStyleColor(ImGuiCol_Button, key);
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kChosen);
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, keyDown);
  ImGui::PushStyleColor(ImGuiCol_Header, kChosen);
  ImGui::PushStyleColor(ImGuiCol_HeaderHovered, IM_COL32(0xFF, 0xF0, 0xB8, 255));
  ImGui::PushStyleColor(ImGuiCol_HeaderActive, keyDown);
  ImGui::PushStyleColor(ImGuiCol_CheckMark, kInk);
  ImGui::PushStyleColor(ImGuiCol_SliderGrab, kTab);
  ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, IM_COL32(0x10, 0x80, 0xE0, 255));
  ImGui::PushStyleColor(ImGuiCol_Separator, IM_COL32(0, 0, 0, 50));
  ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, IM_COL32(0, 0, 0, 0));
  ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, IM_COL32(0, 0, 0, 60));
  ImGui::PushStyleColor(ImGuiCol_ResizeGrip, IM_COL32(0, 0, 0, 30));
  ImGui::PushStyleColor(ImGuiCol_NavCursor, IM_COL32(0xF0, 0xA0, 0x00, 255));
  ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, IM_COL32(0x2B, 0xA4, 0xFF, 90));
  const float u = ImGui::GetFontSize();
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(u * 1.1f, u * 1.2f));
  ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, u * 0.45f);
  ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, u * 0.6f);
  ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.f);
  ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, u * 0.3f);
}

void popStyle() {
  ImGui::PopStyleVar(kStyleVars);
  ImGui::PopStyleColor(kStyleColours);
}

void sounds() {
  ImGuiContext* g = ImGui::GetCurrentContext();
  if (g == nullptr) {
    return;
  }
  // a press: the game's OK; a controller's move to another row: its cursor sound
  if (g->ActiveId != 0 && g->ActiveId != sLastActive && g->ActiveIdIsJustActivated) {
    portUiSfx(PORT_UI_SFX_OK);
  }
  if (g->NavId != 0 && sLastNav != 0 && g->NavId != sLastNav && g->NavCursorVisible) {
    portUiSfx(PORT_UI_SFX_MOVE);
  }
  sLastActive = g->ActiveId;
  sLastNav = g->NavId;
}

ImVec2 label(const char* utf8, float px, ImU32 colour, float wrap) {
  const ImVec2 at = ImGui::GetCursorScreenPos();
  const ImVec2 size = wrap > 0.f ? textWrapped(ImGui::GetWindowDrawList(), at, px, colour, utf8, wrap)
                                 : ImVec2(text(ImGui::GetWindowDrawList(), at, px, colour, utf8), px);
  ImGui::Dummy(ImVec2(std::max(size.x, 1.f), size.y));
  return size;
}

} // namespace gamelook

// mods' text and boxes (port/mods/mod_api.cpp) drawn in the game's look once it can be: the game's font outlined
// as the HUD's numbers, boxes as the game's window frame tinted the mod's colour (defined here, not in the mods'
// library: this library isn't built with PORT_MODS, u13_b)
extern "C" {
int (*gPortModGameText)(void* dl, float x, float y, float px, unsigned int rgba, const char* text) = nullptr;
int (*gPortModGameBox)(void* dl, float x0, float y0, float x1, float y1, unsigned int rgba, float curve) = nullptr;
}
namespace {
ImU32 modColour(unsigned int rgba) {
  return IM_COL32((rgba >> 24) & 0xFF, (rgba >> 16) & 0xFF, (rgba >> 8) & 0xFF, rgba & 0xFF);
}
const bool sModLook = [] {
  gPortModGameText = [](void* dl, float x, float y, float px, unsigned int rgba, const char* text) -> int {
    if (!gamelook::ready()) {
      return 0;
    }
    float top = y;
    for (const char* line = text; line != nullptr && *line != '\0';) { // (its lines, as AddText broke them)
      const char* nl = std::strchr(line, '\n');
      std::string one = nl != nullptr ? std::string(line, nl) : std::string(line);
      gamelook::text(static_cast<ImDrawList*>(dl), ImVec2(x, top), px, modColour(rgba), one.c_str(), true);
      top += px;
      line = nl != nullptr ? nl + 1 : nullptr;
    }
    return 1;
  };
  gPortModGameBox = [](void* dl, float x0, float y0, float x1, float y1, unsigned int rgba, float curve) -> int {
    if (!gamelook::ready() || x1 - x0 < curve * 2.f || y1 - y0 < curve * 2.f) {
      return 0;
    }
    gamelook::frame(static_cast<ImDrawList*>(dl), ImVec2(x0, y0), ImVec2(x1, y1), modColour(rgba), curve);
    return 1;
  };
  return true;
}();
} // namespace
