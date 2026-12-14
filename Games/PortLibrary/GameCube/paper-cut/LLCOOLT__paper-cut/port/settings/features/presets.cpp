// Settings presets (General > Settings presets): this player's setup as a code
// to share (copied, pasted) or a file (saved, opened), and someone else's put
// in place. A preset holds the settings that differ from the defaults among
// those that change the game: gameplay, challenges, accessibility, cosmetics,
// mirror mode... not this device's own (its window and graphics, its keys and
// controllers, its paths, online and sync). Putting one in place first puts
// those settings back to their defaults, so the result is the sharer's setup.
//
//   PCSET1:<base64url of "key=value;key=value...">
#include "port/settings.h"
#include "../settings_ui.h"
#include "port/labs.h"
#include "port/offscreen.h"
#include "port/pause_forms.h"
#include "port/tr.h"
#include "../code_cards.h"
#include "../device_keys.h"
#include "../file_util.h"
#include "../file_export.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace {

constexpr const char* kPrefix = "PCSET1:";

// this device's own (device_keys.h), and the intro and PAL's 50 Hz: never in a preset, never changed by one
bool device(const std::string& key) {
  return portdevice::owns(key) || key.compare(0, 10, "skip_intro") == 0 || key.compare(0, 8, "pal_50hz") == 0;
}

// settings.txt as it is now: key -> value
std::map<std::string, std::string> current() {
  std::map<std::string, std::string> out;
  portSettingsSave();
  size_t size = 0;
  char* text = static_cast<char*>(SDL_LoadFile((std::string(portSettingsUserPath()) + "/settings.txt").c_str(), &size));
  if (text == nullptr) {
    return out;
  }
  std::string all(text, size);
  SDL_free(text);
  size_t at = 0;
  while (at < all.size()) {
    size_t end = all.find('\n', at);
    if (end == std::string::npos) {
      end = all.size();
    }
    const std::string line = all.substr(at, end - at);
    at = end + 1;
    const size_t eq = line.find('=');
    if (eq != std::string::npos) {
      out[line.substr(0, eq)] = line.substr(eq + 1);
    }
  }
  return out;
}

// --- base64url, no padding ---
constexpr char kB64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

std::string encode(const std::string& in) {
  std::string out;
  unsigned v = 0;
  int bits = 0;
  for (unsigned char c : in) {
    v = (v << 8) | c;
    bits += 8;
    while (bits >= 6) {
      out += kB64[(v >> (bits - 6)) & 63];
      bits -= 6;
    }
  }
  if (bits > 0) {
    out += kB64[(v << (6 - bits)) & 63];
  }
  return out;
}

bool decode(const std::string& in, std::string& out) {
  unsigned v = 0;
  int bits = 0;
  out.clear();
  for (char c : in) {
    const char* at = std::strchr(kB64, c);
    if (at == nullptr || c == '\0') {
      return false;
    }
    v = (v << 6) | unsigned(at - kB64);
    bits += 6;
    if (bits >= 8) {
      out += char((v >> (bits - 8)) & 0xFF);
      bits -= 8;
    }
  }
  return true;
}

// this player's preset: the game's settings that differ from their defaults
std::string makeCode() {
  std::string body;
  for (const auto& [key, value] : current()) {
    int def = 0;
    if (device(key) || !portSettingsDefault(key.c_str(), &def) || std::atoi(value.c_str()) == def) {
      continue;
    }
    body += (body.empty() ? "" : ";") + key + "=" + value;
  }
  return std::string(kPrefix) + encode(body);
}

// someone's preset put in place: the game's settings back to their defaults, then the preset's.
// The count it changed, or -1 when it isn't a preset.
int apply(const std::string& typed) {
  std::string code;
  for (char c : typed) {
    if (c != ' ' && c != '\n' && c != '\r' && c != '\t') {
      code += c;
    }
  }
  const size_t start = code.find(kPrefix);
  std::string body;
  if (start == std::string::npos || !decode(code.substr(start + std::strlen(kPrefix)), body)) {
    return -1;
  }
  std::map<std::string, std::string> wanted;
  size_t at = 0;
  while (at < body.size()) {
    size_t end = body.find(';', at);
    if (end == std::string::npos) {
      end = body.size();
    }
    const std::string pair = body.substr(at, end - at);
    at = end + 1;
    const size_t eq = pair.find('=');
    if (eq == std::string::npos || eq == 0) {
      return -1;
    }
    const std::string key = pair.substr(0, eq), value = pair.substr(eq + 1);
    if (value.empty() || value.find_first_not_of("-0123456789") != std::string::npos) {
      return -1; // numbers only: every preset setting is one
    }
    if (!device(key)) {
      wanted[key] = value;
    }
  }
  int changed = 0;
  std::map<std::string, std::string> now = current();
  for (const auto& [key, value] : wanted) {
    int def = 0;
    // settings.txt leaves out the settings at their defaults (settings.h): the preset's own too
    if (now.find(key) == now.end() && portSettingsDefault(key.c_str(), &def)) {
      now[key] = std::to_string(def);
    }
  }
  for (const auto& [key, value] : now) {
    int def = 0;
    if (device(key) || !portSettingsDefault(key.c_str(), &def)) {
      continue;
    }
    const auto w = wanted.find(key);
    const std::string to = w != wanted.end() ? w->second : std::to_string(def);
    if (to != value) {
      portSettingsSetKey(key.c_str(), to.c_str());
      changed++;
    }
  }
  portSettingsSave(); // (and applied)
  return changed;
}

// --- the page ---

char sTyped[64 * 1024]; // (every setting's code fits; a longer paste is refused, never cut)
std::string sMessage;
std::mutex sFileLock;
std::string sOpenPath; // from the file dialogs' threads
int sSaved;            // the save's answer: 1 written, -1 not (sSaveError why), 0 none
std::string sSaveError;
std::string sOpenError; // the open dialog couldn't show (portPickerError's text)
std::atomic<bool> sPending{false};

// (portfile::exportFile's answer: after the write)
[[maybe_unused]] void saved(void*, const char* const* files, int) {
  if (files == nullptr || files[0] != nullptr) {
    std::lock_guard<std::mutex> lock(sFileLock);
    sSaved = files != nullptr ? 1 : -1;
    sSaveError = files != nullptr ? "" : SDL_GetError();
    sPending = true;
  } // (cancelled: nothing written)
}

void openChosen(void*, const char* const* files, int) {
  if (files == nullptr) {
    char why[1024];
    portPickerError(why, sizeof(why), nullptr);
    std::lock_guard<std::mutex> lock(sFileLock);
    sOpenError = why;
    sPending = true;
  } else if (files[0] != nullptr) {
    std::lock_guard<std::mutex> lock(sFileLock);
    sOpenPath = files[0];
    sPending = true;
  }
}

void report(int changed) {
  if (changed < 0) {
    sMessage = portTr("That isn't a settings preset.");
  } else {
    char text[160];
    std::snprintf(text, sizeof(text), portTr("Preset put in place: %d settings changed. Some apply from the next start."),
                  changed);
    sMessage = text;
  }
}

// the dialogs' results, on the page's own thread
void fileWork() {
  if (!sPending) {
    return;
  }
  std::string open, why, openError;
  int save;
  {
    std::lock_guard<std::mutex> lock(sFileLock);
    open.swap(sOpenPath);
    save = sSaved;
    why.swap(sSaveError);
    openError.swap(sOpenError);
    sSaved = 0;
    sPending = false;
  }
  if (!openError.empty()) {
    sMessage = openError;
  }
  if (save > 0) {
    sMessage = portTr("Preset saved.");
  } else if (save < 0) {
    sMessage = std::string(portTr("The preset couldn't be saved there.")) + (why.empty() ? "" : " (" + why + ")");
  }
  if (!open.empty()) {
    // (read on the frame's thread: a preset is a few KB, so a big file picked by mistake is refused by its
    // size, not read whole first; portfile::readPicked takes a phone picker's content:// URI too)
    std::vector<uint8_t> text;
    if (!portfile::readPicked(open, 1u << 20, text)) {
      sMessage = portTr("That file couldn't be read.");
    } else {
      report(apply(std::string(text.begin(), text.end())));
    }
  }
}

void section(int inGame) {
  (void)inGame;
  fileWork();
  if (ImGui::Button(portTrLabel("Copy this setup's code"))) {
    SDL_SetClipboardText(makeCode().c_str());
    sMessage = portTr("Code copied: paste it wherever you share it.");
  }
  portui::sameLineOrButton(portTrLabel("Show as a picture"));
  codecard::button("preset", makeCode); // (the code on a card with a QR code: code_cards.h)
#if !defined(__ANDROID__) // (iOS: the system's export and document pickers, file_export.h and ios_app.m)
  portui::sameLineOrButton(portTrLabel("Save as a file..."));
  if (portui::button(portTrLabel("Save as a file..."))) {
    static SDL_DialogFileFilter kFilter[] = {{nullptr, "txt"}};
    kFilter[0].name = portTr("Paper Cut settings preset"); // (kept until the dialog answers)
    const std::string text = "# Paper Cut settings preset: General > Setup codes > Open a preset file\n" +
                             makeCode() + "\n";
    portfile::exportFile(saved, nullptr, kFilter, 1, "paper-cut-preset.txt",
                         std::vector<uint8_t>(text.begin(), text.end()));
  }
  portui::sameLineOrButton(portTrLabel("Open a preset file..."));
  if (portui::button(portTrLabel("Open a preset file..."))) {
    static SDL_DialogFileFilter kFilter[] = {{nullptr, "txt"}};
    kFilter[0].name = portTr("Paper Cut settings preset");
    portShowOpenFileDialog(openChosen, nullptr, SDL_GetKeyboardFocus(), kFilter, 1, nullptr, false);
  }
#endif
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 18.f);
  ImGui::InputText(portTrLabel("A preset's code##preset_code"), sTyped, sizeof(sTyped));
  portui::sameLineOrButton(portTrLabel("Paste##preset_paste"));
  if (ImGui::Button(portTrLabel("Paste##preset_paste"))) {
    if (char* clip = SDL_GetClipboardText()) {
      if (std::strlen(clip) < sizeof(sTyped)) {
        std::snprintf(sTyped, sizeof(sTyped), "%s", clip);
      } else {
        sMessage = portTr("That code is too long."); // (never cut: a cut inside a value would put a wrong one in place)
      }
      SDL_free(clip);
    }
  }
  ImGui::SameLine();
  ImGui::BeginDisabled(sTyped[0] == '\0');
  if (ImGui::Button(portTrLabel("Put in place##preset_apply"))) {
    report(apply(sTyped));
  }
  ImGui::EndDisabled();
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// The Start menu's form (port/include/port/pause_forms.h): the code copied, a copied one put in place
int formRows(PortPauseRow* out, int max) {
  if (max < 3) {
    return 0;
  }
  out[0] = PortPauseRow{"Copy this setup's code", "Your settings as a code, copied to paste wherever you share it.",
                        {}, {}, nullptr, 0, 0};
  out[1] = PortPauseRow{"Put the copied code in place",
                        "Someone's preset code, copied: the settings that change the game put in place.", {}, {},
                        nullptr, 1, PORT_PAUSE_ROW_CONFIRM};
  if (portLabOn("code_pictures") == 0) {
    return 2;
  }
  out[2] = portPauseRow("Show the code as a picture",
                        "Your settings' code on a card with a QR code: scan it with a phone, or save the picture.",
                        nullptr, 2, portExperimental("code_pictures") ? PORT_PAUSE_ROW_EXPERIMENTAL : 0u);
  return 3;
}

const char* formAct(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (id == 0) {
    SDL_SetClipboardText(makeCode().c_str());
    return "Code copied: paste it wherever you share it.";
  }
  if (id == 2) {
    codecard::openPage("Show the code as a picture", makeCode());
    return nullptr;
  }
  std::string clip;
  if (char* text = SDL_GetClipboardText()) {
    clip = text;
    SDL_free(text);
  }
  const int changed = apply(clip);
  report(changed);
  return changed < 0 ? "That isn't a settings preset." : "Preset put in place. Some settings apply from the next start.";
}

const PortPauseForm kForm = {"General", "Setup codes", formRows, formAct, PORT_PAUSE_FORM_OWN};

const bool sAdded = [] {
  portSettingsAddSection("General", "Setup codes",
                         "Share your settings as a code or a file, or use a code or file someone shared. Only the "
                         "settings that change the game go in (gameplay, challenges, accessibility, cosmetics, mirror "
                         "mode...), not this device's own (window, graphics, keys, controllers). For ready-made sets, "
                         "see Adventure's Presets.",
                         0, section, "preset presets share code export import setup file copy paste");
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace

// Tests ($TTYD_PRESET_TEST=<file>): this setup's code written to the file, then the
// code in $TTYD_PRESET_APPLY put in place (main_aurora.c doesn't call it: the
// first settings page frame does, via the overlay below)
namespace {
void testOverlay(int pageOpen) {
  (void)pageOpen;
  static bool done;
  if (done) {
    return;
  }
  done = true;
  if (const char* out = SDL_getenv("TTYD_PRESET_TEST")) {
    const std::string code = makeCode() + "\n";
    SDL_SaveFile(out, code.data(), code.size());
  }
  if (const char* in = SDL_getenv("TTYD_PRESET_APPLY")) {
    std::string code = in;
    if (in[0] == '@') {
      // ("@<file>": the code another run wrote with $TTYD_PRESET_TEST, a round trip into a fresh setup)
      size_t size = 0;
      if (void* data = SDL_LoadFile(in + 1, &size)) {
        code.assign(static_cast<const char*>(data), size);
        SDL_free(data);
        while (!code.empty() && (code.back() == '\n' || code.back() == '\r')) {
          code.pop_back();
        }
      }
    }
    std::printf("[presets] put in place: %d settings changed\n", apply(code.c_str()));
    std::fflush(stdout);
  }
}
const bool sTest = [] {
  if (SDL_getenv("TTYD_PRESET_TEST") != nullptr || SDL_getenv("TTYD_PRESET_APPLY") != nullptr) {
    portSettingsAddOverlay(testOverlay, nullptr);
  }
  return true;
}();
} // namespace
