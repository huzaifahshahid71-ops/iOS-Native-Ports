// Two languages at once (port/include/port/dual_text.h): the message windows' text in a second language, from
// another release's disc in the launcher's library (or this disc's own other languages), drawn under each
// window a page at a time.
//
// At start (portDualTextLoad, as the text language's portTextLanguageLoad): this disc's message files are read
// to know each text's tag (a text as the game shows it -> its tag, by a hash of its bytes), then the second
// language's files from the disc that has them (the library's discs opened in turn, this one opened again
// after): tag -> its text there. As a window opens (msgdrv.c's hooks, through message_text.cpp), its text
// gives its tag and the tag the second language's text, split at its pages (<p>) as the game's is.
#include "port/companion.h"
#include "port/labs.h"
#include "port/dual_text.h"
#include "port/savestate.h" // portSaveStateNotice
#include "port/settings.h"
#include "port/text_language.h"
#include "port/translations.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "../file_util.h" // portfile::resolvePath
#include <SDL3/SDL.h>
#include <aurora/dvd.h>
#include <dolphin/dvd.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

constexpr const char* kChoices[] = {"Off", "English", "Japanese", "German", "French", "Spanish", "Italian"};
enum { kOff, kEnglish, kJapanese, kGerman, kFrench, kSpanish, kItalian, kChoiceCount };

int* sChoice;
bool sLoaded;          // the second language's text was read
bool sSecondJp;        // its text is Shift-JIS (the Japanese disc's)
const char* sWhy;      // why there is none (English), said once the picture is up
int sWhyFrames;

std::unordered_map<uint64_t, uint32_t> sTagOf; // a text's hash -> its tag (sTags)
std::vector<std::string> sTags;
std::unordered_map<std::string, std::string> sSecond; // tag -> the second language's text (its encoding)

uint64_t hashOf(const char* s, size_t n) {
  uint64_t h = 1469598103934665603ull;
  for (size_t i = 0; i < n; i++) {
    h = (h ^ static_cast<unsigned char>(s[i])) * 1099511628211ull;
  }
  return h;
}

using Files = std::map<std::string, std::vector<uint8_t>>;

// every file of the open disc's folder dir ("/msg/US"), by name (as text_language.cpp reads them)
Files readFolder(const std::string& dir) {
  Files files;
  DVDDir d;
  DVDDirEntry e;
  if (!DVDOpenDir(dir.c_str(), &d)) {
    return files;
  }
  while (DVDReadDir(&d, &e)) {
    DVDFileInfo info;
    if (e.isDir || e.name == nullptr || !DVDOpen((dir + "/" + e.name).c_str(), &info)) {
      continue;
    }
    const s32 length = static_cast<s32>(info.length);
    std::vector<uint8_t> bytes((length + 31) & ~31);
    if (DVDReadPrio(&info, bytes.data(), static_cast<s32>(bytes.size()), 0, 2) >= length) {
      bytes.resize(length);
      files[e.name] = std::move(bytes);
    }
    DVDClose(&info);
  }
  return files;
}

// a message file's tag/text pairs (they end at an empty tag), each to fn(tag, text, textLength)
template <typename Fn> void eachPair(const std::vector<uint8_t>& file, Fn fn) {
  const char* p = reinterpret_cast<const char*>(file.data());
  const char* end = p + file.size();
  while (p < end && *p != '\0') {
    const char* text = static_cast<const char*>(std::memchr(p, '\0', end - p));
    if (text == nullptr || ++text >= end) {
      break;
    }
    const char* next = static_cast<const char*>(std::memchr(text, '\0', end - text));
    if (next == nullptr) {
      break;
    }
    fn(p, text, static_cast<size_t>(next - text));
    p = next + 1;
  }
}

// this disc's texts: each one's tag, by its hash
int indexFolder(const std::string& dir) {
  int n = 0;
  for (const auto& [name, bytes] : readFolder(dir)) {
    (void)name;
    eachPair(bytes, [&](const char* tag, const char* text, size_t len) {
      const uint64_t h = hashOf(text, len);
      if (sTagOf.find(h) == sTagOf.end()) {
        sTagOf.emplace(h, static_cast<uint32_t>(sTags.size()));
        sTags.emplace_back(tag);
        n++;
      }
    });
  }
  return n;
}

int readSecond(const std::string& dir) {
  int n = 0;
  for (const auto& [name, bytes] : readFolder(dir)) {
    (void)name;
    eachPair(bytes, [&](const char* tag, const char* text, size_t len) {
      sSecond.emplace(tag, std::string(text, len));
      n++;
    });
  }
  return n;
}

// the launcher's disc images (library.txt in the user folder)
std::vector<std::string> library() {
  std::vector<std::string> paths;
  size_t size = 0;
  char* text = static_cast<char*>(SDL_LoadFile((std::string(portSettingsUserPath()) + "/library.txt").c_str(), &size));
  if (text == nullptr) {
    return paths;
  }
  std::string line;
  for (size_t i = 0; i <= size; i++) {
    if (i == size || text[i] == '\n') {
      while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
        line.pop_back();
      }
      if (!line.empty()) {
        paths.push_back(portfile::resolvePath(line));
      }
      line.clear();
    } else {
      line += text[i];
    }
  }
  SDL_free(text);
  return paths;
}

// the open disc's release: 'J', 'E', 'P', or 0
char openRelease() {
  const DVDDiskID* id = DVDGetCurrentDiskID();
  if (id == nullptr || std::memcmp(id->gameName, "G8M", 3) != 0) {
    return 0;
  }
  return id->gameName[3];
}

// where the choice's text is: the release whose disc has it and its folder, this release first when it has it
struct Source {
  char release;
  const char* dir;
};
std::vector<Source> sourcesFor(int choice) {
  switch (choice) {
  case kEnglish: return {{'E', "/msg/US"}, {'P', "/msg/US"}};
  case kJapanese: return {{'J', "/msg"}};
  case kGerman: return {{'P', "/msg/DE"}};
  case kFrench: return {{'P', "/msg/FR"}};
  case kSpanish: return {{'P', "/msg/SP"}};
  case kItalian: return {{'P', "/msg/IT"}};
  default: return {};
  }
}

// --- the windows ---

struct Window {
  std::vector<std::string> pages; // the second language's, UTF-8
  int primaryPages = 0;           // the game's own text's pages
  int page = 0;
};
std::map<const void*, Window> sWindows;
const void* sLast; // the window that last opened or turned a page

int pagesIn(const char* text) {
  int n = 1;
  for (const char* p = std::strstr(text, "<p>"); p != nullptr; p = std::strstr(p + 3, "<p>")) {
    n++;
  }
  return n;
}

bool sjisLead(unsigned char c) { return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC); }

// a page of the second language's text in UTF-8, whole: portCompanionUtf8As reads at most about a thousand
// bytes at a time, so a long page goes through it in pieces, each cut at a space (else between two
// characters), never inside a tag or a Shift-JIS character
std::string pageUtf8(const std::string& page) {
  constexpr size_t kPiece = 900;
  std::string all;
  size_t at = 0;
  bool spaceBefore = false; // (the last piece was cut at a space: one between it and the next)
  while (at < page.size()) {
    size_t end = page.size();
    bool atSpace = false;
    if (end - at > kPiece) {
      const size_t limit = at + kPiece;
      size_t cut = at, space = at;
      for (size_t i = at; i < limit;) {
        const unsigned char c = static_cast<unsigned char>(page[i]);
        size_t next = i + 1;
        if (c == '<') {
          const size_t close = page.find('>', i);
          if (close == std::string::npos || close + 1 > limit) {
            break;
          }
          next = close + 1;
        } else if (sSecondJp && sjisLead(c) && i + 1 < page.size()) {
          if (i + 2 > limit) {
            break;
          }
          next = i + 2;
        } else if (c == ' ' || c == '\n' || c == '\t') {
          space = next;
        }
        i = next;
        cut = i;
      }
      atSpace = !sSecondJp && space > at;
      end = atSpace ? space : (cut > at ? cut : limit);
    }
    const std::string piece = page.substr(at, end - at);
    std::vector<char> out(piece.size() * 3 + 4);
    portCompanionUtf8As(piece.c_str(), out.data(), static_cast<int>(out.size()), 0, sSecondJp ? 1 : 0);
    if (out[0] != '\0') {
      if (!all.empty() && spaceBefore) {
        all += ' ';
      }
      all += out.data();
    }
    spaceBefore = atSpace;
    at = end;
  }
  return all;
}

// text's second-language pages added to w (none when the text isn't one of this disc's messages)
void addText(Window& w, const char* text) {
  w.primaryPages += pagesIn(text);
  const auto it = sTagOf.find(hashOf(text, std::strlen(text)));
  if (it == sTagOf.end()) {
    return;
  }
  const auto second = sSecond.find(sTags[it->second]);
  if (second == sSecond.end() || second->second == text) {
    return; // (none there, or the same words: nothing to add under them)
  }
  const std::string& raw = second->second;
  size_t at = 0;
  for (;;) {
    const size_t p = raw.find("<p>", at);
    std::string page = pageUtf8(raw.substr(at, p == std::string::npos ? std::string::npos : p - at));
    if (!page.empty()) {
      w.pages.push_back(std::move(page));
    }
    if (p == std::string::npos) {
      break;
    }
    at = p + 3;
  }
}

bool on() { return sChoice != nullptr && *sChoice != kOff && sLoaded; }

// the page shown's second text: the same page, and on the game's last page every one still left
std::string shownText(const Window& w) {
  if (w.pages.empty()) {
    return {};
  }
  const int n = static_cast<int>(w.pages.size());
  const int at = std::min(w.page, n - 1);
  if (w.page < w.primaryPages - 1 || at == n - 1) {
    return w.pages[size_t(at)];
  }
  std::string all;
  for (int i = at; i < n; i++) {
    all += (all.empty() ? "" : " ") + w.pages[size_t(i)];
  }
  return all;
}

// the second text under the window shown, in the game's own window and font (port/include/port/ui_kit.h),
// posted once a game frame: under the message window, over it when there's no room below, inside the picture
void post() {
  if (sWhy != nullptr && ++sWhyFrames == 90) {
    portSaveStateNotice(portTr(sWhy));
    sWhy = nullptr;
  }
  if (!on() || !portLabOn("second_text") || sLast == nullptr) {
    return;
  }
  const auto it = sWindows.find(sLast);
  float top = 0.f, bottom = 0.f;
  if (it == sWindows.end() || !portDualTextWindowSpan(sLast, &top, &bottom)) {
    return;
  }
  const std::string utf8 = shownText(it->second);
  if (utf8.empty()) {
    return;
  }
  static char text[4096];
  portTextForGame(utf8.c_str(), text, sizeof(text)); // (a letter the font hasn't, folded to one it has)
  constexpr float kPad = 10.f, kGap = 6.f, kLine = 24.f, kEdge = 4.f;
  const float width = std::min(560.f, portUiSafeHalfWidth() * 2.f - 48.f);
  float scale = 0.8f;
  int lines = portUiTextLines(scale, width, text);
  while (lines > 8 && scale > PORT_UI_TEXT_MIN) { // (the kit draws 8 lines at most: a long page smaller)
    scale = std::max(PORT_UI_TEXT_MIN, scale - 0.05f);
    lines = portUiTextLines(scale, width, text);
  }
  lines = std::max(1, std::min(lines, 8));
  const float textW = lines > 1 ? width : std::min(width, portUiTextWidth(text, scale));
  const float w = textW + 2.f * kPad;
  const float h = static_cast<float>(lines) * kLine * scale + 2.f * kPad;
  // the room: the safe area's, standing on a cutscene's black bar rather than across it
  const float floor = std::max(portUiSafeBottom(), portUiLetterboxFoot()) + kEdge;
  const float ceiling = portUiSafeTop() - kEdge;
  float y = bottom - kGap; // (its top: 2D units, y up)
  if (y - h < floor) {
    y = top + kGap + h; // (no room under it: over it)
  }
  y = std::max(std::min(y, ceiling), floor + h);
  portUiPostWindow("dualtext", -w * 0.5f, y, w, h, PORT_UI_WHITE);
  portUiPostText("dualtext", 0.f, y - kPad, scale, PORT_UI_INK, PORT_UI_CENTRE, textW, text);
}
const bool sAdded = [] {
  sChoice = portSettingsDeclare("second_text", kOff, 0, kChoiceCount - 1);
  portSettingsAddChoice("Language", "Second language under the text",
                        "Shows each message in a second language under its window, read from your "
                        "own disc of that release. From the next start.",
                        PORT_SETTING_NEXT_START, "second_text", kChoices, kChoiceCount,
                        "second language two languages bilingual dual subtitle learn japanese english text");
  portUiAddPoster(post);
  return true;
}();

} // namespace

// the text is drawn in the game's font, and the US and EU releases' has no Japanese letters: Japanese is a
// second language on the Japanese release only (greyed out elsewhere, as the menu language's is: tr.cpp)
extern "C" const char* portDualTextChoiceOff(const int* value, int pick) {
  if (value != nullptr && value == sChoice && pick == kJapanese && PORT_GAME_ID[3] != 'J') {
    return "Japanese release only: this release's font has no Japanese letters.";
  }
  return nullptr;
}

extern "C" int portDualTextLoad(const char* path) {
  const int choice = sChoice != nullptr && portLabOn("second_text") ? *sChoice : kOff;
  const char self = openRelease();
  if (choice == kOff || self == 0) {
    return 1;
  }
  if (portTranslationActive() != nullptr) { // (the tags are read before the translation's files are laid over)
    sWhy = "Second language: not with a translation in use.";
    return 1;
  }
  if (choice == kJapanese && self != 'J') { // (a choice saved before: see portDualTextChoiceOff)
    sWhy = "Japanese release only: this release's font has no Japanese letters.";
    return 1;
  }
  if ((choice == kEnglish && self == 'E') || (choice == kJapanese && self == 'J')) {
    sWhy = "Second language: it is this release's own language already.";
    return 1;
  }
  // this disc's texts, each one's tag: the folders this release shows (the European one: each language's)
  int indexed = 0;
  if (self == 'J') {
    indexed += indexFolder("/msg");
  } else {
    indexed += indexFolder("/msg/US");
    if (self == 'P') {
      for (const char* d : {"/msg/DE", "/msg/FR", "/msg/SP", "/msg/IT"}) {
        indexed += indexFolder(d);
      }
    }
  }
  std::vector<Source> want = sourcesFor(choice);
  // the second language on this disc itself (the European one's other languages)
  int read = 0;
  for (const Source& s : want) {
    if (s.release == self) {
      read = readSecond(s.dir);
      sSecondJp = s.release == 'J';
      break;
    }
  }
  // else the library's: its discs opened in turn, this one again after (as the text language reads its)
  const char* textLanguage = portTextLanguageDir(); // (the US text in another language: its tags too)
  if (read == 0 || textLanguage != nullptr) {
    aurora_dvd_close();
    for (const std::string& disc : library()) {
      if (!aurora_dvd_open(disc.c_str())) {
        continue;
      }
      const char r = openRelease();
      if (textLanguage != nullptr && r == 'P') {
        indexed += indexFolder(std::string("/msg/") + textLanguage);
        textLanguage = nullptr;
      }
      for (const Source& s : want) {
        if (read == 0 && s.release == r) {
          read = readSecond(s.dir);
          sSecondJp = r == 'J';
        }
      }
      aurora_dvd_close();
      if (read > 0 && textLanguage == nullptr) {
        break;
      }
    }
    if (!aurora_dvd_open(path)) {
      std::fprintf(stderr, "second language: could not reopen %s\n", path);
      return 0;
    }
  }
  sLoaded = read > 0 && indexed > 0;
  if (!sLoaded) {
    sWhy = "Second language: no disc with that language in the launcher's library, so there is none.";
    sTagOf.clear();
    sTags.clear();
    sSecond.clear();
  }
  std::fprintf(stderr, "second language: %s, %d texts known here, %d there\n", kChoices[choice], indexed, read);
  std::printf("[dualtext] %s: %d texts here, %d there\n", kChoices[choice], indexed, read);
  std::fflush(stdout);
  return 1;
}

extern "C" void portDualTextMessage(const void* window, const char* text) {
  if (!on() || text == nullptr) {
    return;
  }
  Window w;
  addText(w, text);
  if (!w.pages.empty()) {
    std::printf("[dualtext] a window: %d pages under it\n", static_cast<int>(w.pages.size()));
    std::fflush(stdout);
  }
  sWindows[window] = std::move(w);
  sLast = window;
}

extern "C" void portDualTextAppend(const void* window, const char* text) {
  if (!on() || text == nullptr) {
    return;
  }
  addText(sWindows[window], text);
  sLast = window;
}

extern "C" void portDualTextPage(const void* window, int page) {
  if (!on()) {
    return;
  }
  const auto it = sWindows.find(window);
  if (it != sWindows.end()) {
    it->second.page = page;
    sLast = window;
  }
}

extern "C" void portDualTextClosed(const void* window) {
  sWindows.erase(window);
  if (sLast == window) {
    sLast = sWindows.empty() ? nullptr : sWindows.rbegin()->first;
  }
}
