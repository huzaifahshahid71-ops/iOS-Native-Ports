// Setup codes as pictures (port/settings/code_cards.h): a code on a paper card with a QR code, shown on the
// page (an ImGui window over it), in the Start menu (a page of the game's windows) and saved as a PNG.
#include "../code_cards.h"
#include "../file_export.h"
#include "../settings_ui.h"

#include "port/labs.h"
#include "port/offscreen.h"
#include "port/pause_forms.h"
#include "port/tr.h"

#include "../../../libs/qrcodegen/qrcodegen.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

// a code's QR code: kept for the code last asked (encoding is a few milliseconds, never every frame)
struct Qr {
  std::string code;
  uint8_t modules[qrcodegen_BUFFER_LEN_MAX];
  int size = 0; // 0: too long for one
};

const Qr& qrOf(const std::string& code) {
  static Qr sQr;
  static bool sMade = false;
  if (sMade && sQr.code == code) {
    return sQr;
  }
  sMade = true;
  sQr.code = code;
  sQr.size = 0;
  uint8_t temp[qrcodegen_BUFFER_LEN_MAX];
  // (low error correction: the most letters a code; a screen or a saved picture is a clean source)
  if (!code.empty() && qrcodegen_encodeText(code.c_str(), temp, sQr.modules, qrcodegen_Ecc_LOW, qrcodegen_VERSION_MIN,
                                            qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, true)) {
    sQr.size = qrcodegen_getSize(sQr.modules);
  }
  return sQr;
}

// The card's look, in modules: paper around the QR code's white quiet zone, a red band at the top (the
// launcher's curtain), a darker edge, a shadow at its lower right.
constexpr int kQuiet = 4, kPaper = 3, kBand = 3, kShadow = 1;
constexpr uint32_t kPaperRgb = 0xF4EAD5, kEdgeRgb = 0x8A5A3C, kBandRgb = 0xC8302A, kShadowRgb = 0x5A4636,
                   kInkRgb = 0x241812, kWhiteRgb = 0xFFFFFF;

// the card's size in modules, without its shadow: the QR code, its quiet zone, the paper, the edge, the band
int cardW(const Qr& qr) { return qr.size + 2 * kQuiet + 2 * kPaper + 2; }
int cardH(const Qr& qr) { return cardW(qr) + kBand; }

// what colour the card has at module (x, y); 0xFFFFFFFF transparent (past the shadow's corners)
uint32_t cardAt(const Qr& qr, int x, int y) {
  const int w = cardW(qr), h = cardH(qr);
  if (x >= w || y >= h) {
    return x >= kShadow && y >= kShadow ? kShadowRgb : 0xFFFFFFFFu;
  }
  if (x == 0 || y == 0 || x == w - 1 || y == h - 1) {
    return kEdgeRgb;
  }
  if (y <= kBand) {
    return kBandRgb;
  }
  const int qx = x - 1 - kPaper, qy = y - 1 - kBand - kPaper;
  const int whole = qr.size + 2 * kQuiet;
  if (qx < 0 || qy < 0 || qx >= whole || qy >= whole) {
    return kPaperRgb;
  }
  const int mx = qx - kQuiet, my = qy - kQuiet;
  return mx >= 0 && my >= 0 && mx < qr.size && my < qr.size && qrcodegen_getModule(qr.modules, mx, my) ? kInkRgb
                                                                                                         : kWhiteRgb;
}

std::vector<uint8_t> makePng(const Qr& qr) {
  if (qr.size <= 0) {
    return {};
  }
  const int cells = cardW(qr) + kShadow, rows = cardH(qr) + kShadow;
  const int scale = std::max(4, 720 / cells); // (about 720 pixels across: sharp in a chat, scannable from a screen)
  SDL_Surface* s = SDL_CreateSurface(cells * scale, rows * scale, SDL_PIXELFORMAT_RGBA32);
  if (s == nullptr) {
    return {};
  }
  for (int y = 0; y < s->h; y++) {
    auto* line = static_cast<uint8_t*>(s->pixels) + size_t(y) * size_t(s->pitch);
    for (int x = 0; x < s->w; x++) {
      const uint32_t rgb = cardAt(qr, x / scale, y / scale);
      uint8_t* p = line + x * 4;
      if (rgb == 0xFFFFFFFFu) {
        p[0] = p[1] = p[2] = p[3] = 0;
      } else {
        p[0] = uint8_t(rgb >> 16);
        p[1] = uint8_t(rgb >> 8);
        p[2] = uint8_t(rgb);
        p[3] = rgb == kShadowRgb ? 110 : 255;
      }
    }
  }
  std::vector<uint8_t> out;
  if (SDL_IOStream* io = SDL_IOFromDynamicMem()) {
    if (SDL_SavePNG_IO(s, io, false)) {
      const Sint64 n = SDL_GetIOSize(io);
      const void* mem = SDL_GetPointerProperty(SDL_GetIOProperties(io), SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER, nullptr);
      if (n > 0 && mem != nullptr) {
        out.assign(static_cast<const uint8_t*>(mem), static_cast<const uint8_t*>(mem) + n);
      }
    }
    SDL_CloseIO(io);
  }
  SDL_DestroySurface(s);
  return out;
}

// tests: the first card shown, written as its PNG
void testWrite(const char* id, const Qr& qr) {
  static bool sDone;
  const char* path = SDL_getenv("TTYD_CODE_CARD_TEST");
  if (sDone || path == nullptr) {
    return;
  }
  sDone = true;
  if (qr.size <= 0) {
    std::printf("[codecard] %s: too long for a picture (%d letters)\n", id, int(qr.code.size()));
  } else {
    const std::vector<uint8_t> bytes = makePng(qr);
    const bool ok = !bytes.empty() && SDL_SaveFile(path, bytes.data(), bytes.size());
    std::printf("[codecard] %s: %dx%d modules, %d bytes %s %s\n", id, qr.size, qr.size, int(bytes.size()),
                ok ? "written to" : "NOT written to", path);
  }
  std::fflush(stdout);
}

// --- saving (the system's save dialog, file_export.h) ---

std::atomic<int> sSaved{0}; // 1 written, -1 not, 0 nothing new

[[maybe_unused]] void saved(void*, const char* const* files, int) {
  if (files == nullptr || files[0] != nullptr) {
    sSaved = files != nullptr ? 1 : -1;
  } // (cancelled: nothing written)
}

#if !defined(__ANDROID__) // (Android: no save dialog; iOS: the system's export picker, file_export.h)
#define CODE_CARD_SAVE 1
#endif

bool save(const Qr& qr) {
#ifdef CODE_CARD_SAVE
  std::vector<uint8_t> bytes = makePng(qr);
  if (bytes.empty()) {
    return false;
  }
  static SDL_DialogFileFilter kFilter[] = {{nullptr, "png"}};
  kFilter[0].name = portTr("PNG picture"); // (kept until the dialog answers)
  portfile::exportFile(saved, nullptr, kFilter, 1, "paper-cut-code.png", std::move(bytes));
  return true;
#else
  (void)qr;
  return false;
#endif
}

// a save's answer, once: the English message, or nullptr
const char* takeSaved() {
  const int v = sSaved.exchange(0);
  return v > 0 ? "Picture saved." : v < 0 ? "The picture couldn't be saved there." : nullptr;
}

// --- the page's window ---

std::string sOpenId;      // the window's place ("" shut)
std::string sOpenCode;
std::string sWindowSaid;  // English, translated as drawn
bool sWantOpen = false;

void drawCard(const Qr& qr, float width) {
  const float m = std::floor(width / float(cardW(qr) + kShadow));
  if (m < 1.f) {
    return;
  }
  const ImVec2 at = ImGui::GetCursorScreenPos();
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const auto col = [](uint32_t rgb, int a = 255) {
    return IM_COL32(int(rgb >> 16) & 255, int(rgb >> 8) & 255, int(rgb) & 255, a);
  };
  const float w = m * float(cardW(qr)), h = m * float(cardH(qr));
  dl->AddRectFilled(ImVec2(at.x + m, at.y + m), ImVec2(at.x + w + m, at.y + h + m), col(kShadowRgb, 110));
  dl->AddRectFilled(at, ImVec2(at.x + w, at.y + h), col(kEdgeRgb));
  dl->AddRectFilled(ImVec2(at.x + m, at.y + m), ImVec2(at.x + w - m, at.y + h - m), col(kPaperRgb));
  dl->AddRectFilled(ImVec2(at.x + m, at.y + m), ImVec2(at.x + w - m, at.y + m * float(kBand + 1)), col(kBandRgb));
  const ImVec2 q(at.x + m * float(1 + kPaper), at.y + m * float(1 + kBand + kPaper));
  const float whole = m * float(qr.size + 2 * kQuiet);
  dl->AddRectFilled(q, ImVec2(q.x + whole, q.y + whole), col(kWhiteRgb));
  for (int y = 0; y < qr.size; y++) {
    for (int x = 0; x < qr.size; x++) {
      if (qrcodegen_getModule(qr.modules, x, y)) {
        const ImVec2 a(q.x + m * float(x + kQuiet), q.y + m * float(y + kQuiet));
        dl->AddRectFilled(a, ImVec2(a.x + m, a.y + m), col(kInkRgb));
      }
    }
  }
  ImGui::Dummy(ImVec2(w + m, h + m));
}

void window() {
  if (sWantOpen) {
    ImGui::OpenPopup("###codecard");
    sWantOpen = false;
  }
  const ImVec2 d = ImGui::GetIO().DisplaySize;
  ImGui::SetNextWindowPos(ImVec2(d.x * 0.5f, d.y * 0.5f), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSizeConstraints(ImVec2(0, 0), ImVec2(d.x - 32.f, d.y - 32.f));
  bool open = true;
  if (!ImGui::BeginPopupModal((std::string(portTr("Code as a picture")) + "###codecard").c_str(), &open,
                              ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {
    if (!sOpenId.empty()) {
      sOpenId.clear(); // (closed by its own x)
    }
    return;
  }
  const Qr& qr = qrOf(sOpenCode);
  testWrite(sOpenId.c_str(), qr);
  if (const char* said = takeSaved()) {
    sWindowSaid = said;
  }
  const float fs = ImGui::GetFontSize();
  if (qr.size > 0) {
    // (as big as the screen lets it be, at most 22 letters' heights: a phone's camera reads it from a monitor)
    drawCard(qr, std::min({fs * 22.f, d.x - 80.f, d.y - fs * 12.f}));
    portui::hint("Scan it with a phone's camera to get the code, or save the picture to share it.");
  } else {
    portui::hint("Too long for a picture: share the code as text.");
  }
#ifdef CODE_CARD_SAVE
  if (qr.size > 0 && portui::button(portTrLabel("Save the picture...##codecard_save"))) {
    sWindowSaid = save(qr) ? "" : "The picture couldn't be saved there.";
  }
  portui::sameLineOrButton(portTrLabel("Copy the code##codecard_copy"));
#endif
  if (portui::button(portTrLabel("Copy the code##codecard_copy"))) {
    sWindowSaid = SDL_SetClipboardText(sOpenCode.c_str()) ? "Code copied: paste it wherever you share it."
                                                          : "The code couldn't be copied.";
  }
  portui::sameLineOrButton(portTrLabel("Close##codecard_close"));
  // (B on a controller, Escape, the mouse's back button: closed, as the page's other windows)
  if (portui::button(portTrLabel("Close##codecard_close")) || ImGui::IsKeyPressed(ImGuiKey_Escape, false) ||
      ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight, false) || ImGui::IsMouseClicked(3)) {
    open = false;
  }
  if (!sWindowSaid.empty()) {
    portui::hint(sWindowSaid.c_str());
  }
  if (!open) {
    ImGui::CloseCurrentPopup();
    std::printf("[codecard] %s: closed\n", sOpenId.c_str());
    std::fflush(stdout);
    sOpenId.clear();
  }
  ImGui::EndPopup();
}

// --- the Start menu's page ---

std::string sPageCode;
const char* sPageSaid = nullptr; // English

int pageLines(char (*out)[PORT_PAUSE_LINE], int max) {
  if (const char* said = takeSaved()) {
    sPageSaid = said;
  }
  const Qr& qr = qrOf(sPageCode);
  const char* text = qr.size > 0 ? "Scan it with a phone's camera to get the code." : "Too long for a picture: share the code as text.";
  int n = 0;
  for (const char* part : {text, sPageSaid}) {
    if (part == nullptr || n >= max) {
      continue;
    }
    char wrapped[700];
    portPauseWrapCols(portTrGame(part), wrapped, sizeof(wrapped), 26);
    for (char* line = wrapped; line != nullptr && n < max;) {
      char* end = std::strchr(line, '\n');
      if (end != nullptr) {
        *end = '\0';
      }
      std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", line);
      line = end != nullptr ? end + 1 : nullptr;
    }
  }
  return n;
}

int pageButton(int b) {
  const Qr& qr = qrOf(sPageCode);
  if (b == 'A' && qr.size > 0) {
    sPageSaid = save(qr) ? nullptr : "The picture couldn't be saved there.";
  } else if (b == 'X') {
    sPageSaid = SDL_SetClipboardText(sPageCode.c_str()) ? "Code copied: paste it wherever you share it."
                                                        : "The code couldn't be copied.";
  }
  return 0;
}

const char* pageHelp() {
#ifdef CODE_CARD_SAVE
  return "{A}: save the picture. {X}: copy the code. {B}: back.";
#else
  return "{X}: copy the code. {B}: back.";
#endif
}

int pageQrSize() { return qrOf(sPageCode).size; }
int pageQrModule(int x, int y) { return qrcodegen_getModule(qrOf(sPageCode).modules, x, y) ? 1 : 0; }

PortPauseInfo sPage = {"Code as a picture", pageLines, pageButton, pageHelp, pageQrSize, pageQrModule, 0};

} // namespace

namespace codecard {

void button(const char* id, const std::function<std::string()>& code, bool small) {
  if (portLabOn("code_pictures") == 0) {
    return;
  }
  ImGui::PushID(id);
  std::string label = portTr("Show as a picture");
  if (portExperimental("code_pictures")) {
    label += std::string(" (") + portTr(PORT_EXPERIMENTAL_WORD) + ")";
  }
  label += "##codecard_show";
  // (tests: $TTYD_SETTINGS_PRESS=codecard_show presses the first one drawn, as a controller's A would)
  if (portui::button(label.c_str(), small) || portui::testPress("codecard_show")) {
    sOpenId = id;
    sOpenCode = code();
    sWindowSaid.clear();
    sWantOpen = true;
    std::printf("[codecard] %s: shown (%d letters)\n", id, int(sOpenCode.size()));
    std::fflush(stdout);
  }
  if (sOpenId == id) {
    window();
  }
  ImGui::PopID();
}

void openPage(const char* title, const std::string& code) {
  sPageCode = code;
  sPageSaid = nullptr;
  sPage.title = title;
  testWrite("menu", qrOf(sPageCode));
  std::printf("[codecard] menu: shown (%d letters)\n", int(code.size()));
  std::fflush(stdout);
  portPauseInfoOpen(&sPage);
}

std::vector<uint8_t> png(const std::string& code) { return makePng(qrOf(code)); }

} // namespace codecard
