// Mods > Browse (port/settings/mod_browse.h): the game's mods on GameBanana, LISTED from its public listing API
// (apiv11 Mod/Index, the game's id), searched, filtered by category and sorted here. "Get" opens the mod's own
// page in the player's web browser; the player downloads the file there, themselves. Never fetched here: a mod's
// file, any download address, anything else made from the game. Only the listing and its preview pictures (as a
// web page shows them) come in, and nothing about the player goes out. Built from the launcher's own widgets
// (launcher_look.h, launcher_style.h) in the launcher, the page's in the game, as the Mods tab is.
#include "../mod_browse.h"
#include "../launcher_look.h"
#include "../launcher_shot.h"
#include "../launcher_style.h"
#include "../settings_ui.h"

#include "../mod_manager.h" // appliesWords
#include "../file_util.h"   // writeAll
#include "port/mem_guard.h"
#include "port/detach.h"
#include "port/discover.h"
#include "port/http.h"
#include "port/json.h"
#include "port/labs.h"
#include "port/mods.h"
#include "port/offscreen.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_click.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_internal.h> // (GImGui: a disabled button takes no test click)

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <deque>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>

// the Gameplay mods list (port/assets/gameplay_mods.txt, embedded by CMakeLists.txt)
extern "C" const unsigned char portGameplayModsList[];
extern "C" const unsigned int portGameplayModsList_size;

namespace {

// GameBanana's game "Paper Mario: The Thousand Year Door" (the GameCube game; the remake is another)
constexpr int kGameId = 7030;
constexpr const char* kIndex = "https://gamebanana.com/apiv11/Mod/Index?_nPerpage=50&_aFilters%5BGeneric_Game%5D=7030&_nPage=";
constexpr const char* kModPage = "https://gamebanana.com/mods/";      // + the mod's id: its page, never a file
constexpr const char* kImages = "https://images.gamebanana.com/img/"; // preview pictures only
constexpr int64_t kFreshSeconds = 30 * 60;                            // the listing kept this long
constexpr int64_t kOpenedSeconds = 7 * 24 * 3600;                     // Get remembered this long (the pickup's match)

struct Entry {
  int64_t id = 0;
  std::string name, author, category, version, region, thumb; // thumb: its address (or the test file's)
  int likes = 0, views = 0;
  int64_t updated = 0, added = 0;
};

std::string tr(const char* english) { return portTr(english); }

std::string lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
  return s;
}

std::string userDir() { return portSettingsUserPath() != nullptr ? portSettingsUserPath() : "."; }

int64_t now() { return int64_t(std::time(nullptr)); }

// --- the listing: fetched, parsed, kept ---

std::mutex sLock;
std::vector<Entry> sList; // (sLock)
std::string sError;       // why the last load failed (English), "" when it didn't (sLock)
int64_t sListedAt = 0;    // when the list shown was made (unix seconds) (sLock)
bool sStale = false;      // the list shown is the kept one, the network failing (sLock)
std::atomic<int> sState{0}; // 0 never asked, 1 loading, 2 done (a list, or sError)
int sGeneration = 0;        // moves on with every new list (sLock)

const char* testFile() {
  const char* f = SDL_getenv("TTYD_MODBROWSE_API");
  return f != nullptr && f[0] != '\0' ? f : nullptr;
}

std::string testDir() {
  std::string f = testFile() != nullptr ? testFile() : "";
  std::replace(f.begin(), f.end(), '\\', '/');
  const size_t cut = f.find_last_of('/');
  return cut == std::string::npos ? std::string(".") : f.substr(0, cut);
}

int64_t num(const port_json::Json& o, const char* key) {
  const port_json::Json* v = o.get(key);
  return v != nullptr && v->type == port_json::Json::Number ? int64_t(v->n) : 0;
}

std::string sub(const port_json::Json& o, const char* object, const char* key) {
  const port_json::Json* v = o.get(object);
  return v != nullptr && v->type == port_json::Json::Object ? v->str(key) : std::string();
}

// A region or release named in the listing's own words: a whole word (US, USA, NTSC-U; EU, PAL; JP, JPN, NTSC-J)
std::string region(const std::string& text) {
  static const std::pair<const char*, const char*> kWords[] = {
      {"NTSC-U", "US"}, {"USA", "US"}, {"US", "US"},   {"NTSC-J", "JP"}, {"JPN", "JP"}, {"JP", "JP"},
      {"Japan", "JP"},  {"PAL", "EU"}, {"EUR", "EU"},  {"EU", "EU"},
  };
  std::set<std::string> found;
  for (const auto& [word, code] : kWords) {
    for (size_t at = text.find(word); at != std::string::npos; at = text.find(word, at + 1)) {
      const size_t end = at + std::strlen(word);
      const bool left = at == 0 || !std::isalnum(static_cast<unsigned char>(text[at - 1]));
      const bool right = end >= text.size() || !std::isalnum(static_cast<unsigned char>(text[end]));
      if (left && right) {
        found.insert(code);
        break;
      }
    }
  }
  std::string out;
  for (const std::string& code : found) {
    out += (out.empty() ? "" : ", ") + code;
  }
  return out;
}

// One of GameBanana's records (Mod/Index's), or false for one that isn't a mod of this game
bool fromRecord(const port_json::Json& r, Entry& e) {
  if (r.type != port_json::Json::Object || (r.get("_sModelName") != nullptr && r.str("_sModelName") != "Mod")) {
    return false;
  }
  e.id = num(r, "_idRow");
  e.name = r.str("_sName");
  if (e.id <= 0 || e.name.empty()) {
    return false;
  }
  if (const port_json::Json* game = r.get("_aGame"); game != nullptr && num(*game, "_idRow") != 0 &&
                                                       num(*game, "_idRow") != kGameId) {
    return false;
  }
  e.author = sub(r, "_aSubmitter", "_sName");
  e.category = sub(r, "_aRootCategory", "_sName");
  e.version = r.str("_sVersion");
  e.likes = int(num(r, "_nLikeCount"));
  e.views = int(num(r, "_nViewCount"));
  e.added = num(r, "_tsDateAdded");
  e.updated = std::max({num(r, "_tsDateUpdated"), num(r, "_tsDateModified"), e.added});
  e.region = region(e.name + " " + e.version);
  // its first preview picture, small: GameBanana's picture server only
  const port_json::Json* media = r.get("_aPreviewMedia");
  const port_json::Json* images = media != nullptr ? media->get("_aImages") : nullptr;
  if (images != nullptr && images->type == port_json::Json::Array && !images->items.empty()) {
    const port_json::Json& img = images->items[0];
    std::string file = img.str("_sFile220");
    file = file.empty() ? img.str("_sFile100") : file;
    file = file.empty() ? img.str("_sFile") : file;
    const std::string base = img.str("_sBaseUrl");
    const bool safe = !file.empty() && file.find('/') == std::string::npos && file.find("..") == std::string::npos;
    if (safe && testFile() != nullptr) {
      e.thumb = testDir() + "/" + file; // (tests: a picture beside the test file, never the network)
    } else if (safe && base.rfind(kImages, 0) == 0 && port_http::validUrl(base + "/" + file)) {
      e.thumb = base + "/" + file;
    }
  }
  return true;
}

// a page of GameBanana's answer: its records added; complete: the last page
bool parsePage(const std::vector<uint8_t>& body, std::vector<Entry>& out, bool& complete, std::string& why) {
  port_json::Json page;
  if (!port_json::parseJson(body, page, why)) {
    why = "the listing can't be read (" + why + ")";
    return false;
  }
  const port_json::Json* records = page.get("_aRecords");
  if (records == nullptr || records->type != port_json::Json::Array) {
    why = "the listing can't be read (no records)";
    return false;
  }
  for (const port_json::Json& r : records->items) {
    Entry e;
    if (fromRecord(r, e)) {
      out.push_back(std::move(e));
    }
  }
  const port_json::Json* meta = page.get("_aMetadata");
  const port_json::Json* done = meta != nullptr ? meta->get("_bIsComplete") : nullptr;
  complete = done == nullptr || done->type != port_json::Json::Bool || done->b || records->items.size() < 50;
  return true;
}

std::string cachePath() { return userDir() + "/mods_browse_cache.json"; }

void saveCache(const std::vector<Entry>& list, int64_t at) {
  using namespace port_json;
  std::vector<Json> mods;
  for (const Entry& e : list) {
    mods.push_back(object({{"id", number(double(e.id))},       {"name", string(e.name)},
                           {"author", string(e.author)},       {"category", string(e.category)},
                           {"version", string(e.version)},     {"thumb", string(e.thumb)},
                           {"likes", number(e.likes)},         {"views", number(e.views)},
                           {"updated", number(double(e.updated))}, {"added", number(double(e.added))}}));
  }
  const std::string text = dump(object({{"version", number(1)}, {"at", number(double(at))}, {"mods", array(mods)}}));
  // (through .tmp, the close checked: SDL_SaveFile doesn't check it, and on a full disk only the close fails)
  portfile::writeAll(cachePath(), text.data(), text.size(), portfile::kNoSync);
}

bool loadCache(std::vector<Entry>& out, int64_t& at) {
  size_t size = 0;
  void* data = SDL_LoadFile(cachePath().c_str(), &size);
  if (data == nullptr) {
    return false;
  }
  const std::vector<uint8_t> body(static_cast<uint8_t*>(data), static_cast<uint8_t*>(data) + size);
  SDL_free(data);
  port_json::Json doc;
  std::string why;
  if (!port_json::parseJson(body, doc, why) || num(doc, "version") != 1) {
    return false;
  }
  at = num(doc, "at");
  const port_json::Json* mods = doc.get("mods");
  if (mods == nullptr || mods->type != port_json::Json::Array) {
    return false;
  }
  out.clear();
  for (const port_json::Json& m : mods->items) {
    Entry e;
    e.id = num(m, "id");
    e.name = m.str("name");
    e.author = m.str("author");
    e.category = m.str("category");
    e.version = m.str("version");
    e.thumb = m.str("thumb");
    if (!e.thumb.empty() && e.thumb.rfind(kImages, 0) != 0 && testFile() == nullptr) {
      e.thumb.clear(); // (only GameBanana's picture server, whatever the file says)
    }
    e.likes = int(num(m, "likes"));
    e.views = int(num(m, "views"));
    e.updated = num(m, "updated");
    e.added = num(m, "added");
    e.region = region(e.name + " " + e.version);
    if (e.id > 0 && !e.name.empty()) {
      out.push_back(std::move(e));
    }
  }
  return true;
}

// The listing from the network (or the test file), every page
bool fetchAll(std::vector<Entry>& out, std::string& why) {
  out.clear();
  if (const char* file = testFile()) {
    size_t size = 0;
    void* data = SDL_LoadFile(file, &size);
    if (data == nullptr) {
      why = "no connection (the test's listing isn't there)";
      return false;
    }
    const std::vector<uint8_t> body(static_cast<uint8_t*>(data), static_cast<uint8_t*>(data) + size);
    SDL_free(data);
    bool complete = true;
    return parsePage(body, out, complete, why);
  }
  if (SDL_getenv("TTYD_FAST") != nullptr) {
    why = "no connection (a test run: GameBanana is never asked)";
    return false;
  }
  for (int page = 1; page <= 20; page++) {
    std::vector<uint8_t> body;
    if (!port_http::fetch(kIndex + std::to_string(page), body, 4u << 20, why, "application/json")) {
      return false;
    }
    bool complete = true;
    if (!parsePage(body, out, complete, why)) {
      return false;
    }
    if (complete) {
      break;
    }
  }
  return true;
}

void load(bool force) {
  std::vector<Entry> list;
  int64_t at = 0;
  // a list kept from a little while ago is used as it is (not under a test's listing: that one is read every time)
  if (!force && testFile() == nullptr && loadCache(list, at) && now() - at >= 0 && now() - at < kFreshSeconds) {
    std::printf("[modbrowse] listed %d mods (kept from %lld s ago)\n", int(list.size()), (long long)(now() - at));
    std::lock_guard lock(sLock);
    sList = std::move(list);
    sListedAt = at;
    sStale = false;
    sError.clear();
  } else {
    std::string why;
    if (fetchAll(list, why)) {
      at = now();
      std::printf("[modbrowse] listed %d mods (%s)\n", int(list.size()), testFile() != nullptr ? "the test's file" : "GameBanana");
      if (testFile() == nullptr) {
        saveCache(list, at);
      }
      std::lock_guard lock(sLock);
      sList = std::move(list);
      sListedAt = at;
      sStale = false;
      sError.clear();
    } else {
      const bool kept = loadCache(list, at);
      std::printf("[modbrowse] offline: %s%s\n", why.c_str(), kept ? " (showing the list kept before)" : "");
      std::lock_guard lock(sLock);
      sError = why;
      sStale = kept;
      sList = kept ? std::move(list) : std::vector<Entry>();
      sListedAt = kept ? at : 0;
    }
  }
  std::fflush(stdout);
  std::lock_guard lock(sLock); // (the list, its state and its number change together: the page reads them so)
  sGeneration++;
  sState = 2;
}

void startLoad(bool force) {
  int expected = sState.load();
  if (expected == 1 || !sState.compare_exchange_strong(expected, 1)) {
    return;
  }
  portDetach(load, force);
}

// --- preview pictures: fetched one at a time (GameBanana's picture server, or the test's files), decoded off the
// UI thread, made textures on it ---

struct Thumb {
  int state = 0; // 0 asked, 1 decoded (pixels waiting), 2 a texture, 3 none (failed)
  int w = 0, h = 0;
  std::vector<uint8_t> rgba;
  ImTextureID tex{};
};
std::mutex sThumbLock;
std::map<std::string, Thumb> sThumbs; // by address (sThumbLock)
std::deque<std::string> sThumbQueue;  // (sThumbLock)
bool sThumbWorker = false;            // (sThumbLock)

void thumbWorker() {
  for (;;) {
    std::string url;
    {
      std::lock_guard lock(sThumbLock);
      if (sThumbQueue.empty()) {
        sThumbWorker = false;
        return;
      }
      url = sThumbQueue.front();
      sThumbQueue.pop_front();
    }
    std::vector<uint8_t> bytes;
    std::string why;
    bool ok = false;
    if (url.rfind(kImages, 0) == 0) {
      ok = SDL_getenv("TTYD_FAST") == nullptr && port_http::fetch(url, bytes, 2u << 20, why, "image/*");
    } else if (testFile() != nullptr) {
      size_t size = 0;
      if (void* data = SDL_LoadFile(url.c_str(), &size)) {
        bytes.assign(static_cast<uint8_t*>(data), static_cast<uint8_t*>(data) + size);
        SDL_free(data);
        ok = true;
      }
    }
    int w = 0, h = 0;
    std::vector<uint8_t> rgba;
    ok = ok && modbrowse_os::decode(bytes, 160, w, h, rgba);
    std::lock_guard lock(sThumbLock);
    Thumb& t = sThumbs[url];
    t.state = ok ? 1 : 3;
    t.w = w;
    t.h = h;
    t.rgba = std::move(rgba);
  }
}

// The picture at url when it's ready (else nullptr: asked for now)
const Thumb* thumb(const std::string& url) {
  if (url.empty()) {
    return nullptr;
  }
  std::lock_guard lock(sThumbLock);
  auto it = sThumbs.find(url);
  if (it == sThumbs.end()) {
    sThumbs[url] = Thumb{};
    sThumbQueue.push_back(url);
    if (!sThumbWorker) {
      sThumbWorker = true;
      portDetach(thumbWorker);
    }
    return nullptr;
  }
  Thumb& t = it->second;
  if (t.state == 1) {
    t.tex = launcherTexture(t.w, t.h, t.rgba.data()); // (made on the UI thread; also drawn into the UI shots)
    t.rgba.clear();
    t.rgba.shrink_to_fit();
    t.state = 2;
  }
  return t.state == 2 ? &t : nullptr;
}

// --- Get: the mod's page opened; remembered a week, for the pickup's match ---

struct Opened {
  int64_t at;
  std::string title;
};
std::mutex sOpenedLock;
std::vector<Opened> sOpened; // (sOpenedLock)
bool sOpenedRead = false;    // (sOpenedLock)

std::string openedPath() { return userDir() + "/mods_browse_opened.txt"; }

void readOpened() { // (sOpenedLock held)
  if (sOpenedRead) {
    return;
  }
  sOpenedRead = true;
  size_t size = 0;
  char* data = static_cast<char*>(SDL_LoadFile(openedPath().c_str(), &size));
  if (data == nullptr) {
    return;
  }
  const std::string text(data, size);
  SDL_free(data);
  for (size_t at = 0; at < text.size();) {
    size_t eol = text.find('\n', at);
    eol = eol == std::string::npos ? text.size() : eol;
    const std::string line = text.substr(at, eol - at);
    at = eol + 1;
    const size_t tab = line.find('\t');
    if (tab != std::string::npos) {
      const int64_t when = std::strtoll(line.c_str(), nullptr, 10);
      if (now() - when < kOpenedSeconds) {
        sOpened.push_back({when, line.substr(tab + 1)});
      }
    }
  }
}

void remember(const std::string& title) {
  std::lock_guard lock(sOpenedLock);
  readOpened();
  sOpened.erase(std::remove_if(sOpened.begin(), sOpened.end(), [&](const Opened& o) { return o.title == title; }),
                sOpened.end());
  sOpened.push_back({now(), title});
  std::string text;
  for (const Opened& o : sOpened) {
    std::string clean = o.title;
    std::replace(clean.begin(), clean.end(), '\n', ' ');
    std::replace(clean.begin(), clean.end(), '\t', ' ');
    text += std::to_string(o.at) + "\t" + clean + "\n";
  }
  portfile::writeAll(openedPath(), text); // (the player's own folder; never sent anywhere; whole or not at all)
}

// letters and digits only, lower case (a file's name and a mod's title compared)
std::string folded(const std::string& s) {
  std::string out;
  for (unsigned char c : s) {
    if (c >= 0x80 || std::isalnum(c)) {
      out += char(std::tolower(c));
    }
  }
  return out;
}

std::string sGetSaid; // the link the system didn't open: where to go by hand

void get(const Entry& e) {
  const std::string url = kModPage + std::to_string(e.id); // (its page: the player downloads there, never here)
  remember(e.name);
  std::printf("[modbrowse] get %s: %s\n", e.name.c_str(), url.c_str());
  std::fflush(stdout);
  char why[1200];
  sGetSaid = portOpenUrl(url.c_str()) ? std::string() : std::string(portOpenError(why, sizeof(why), url.c_str(), false));
}

// --- the view ---

enum View { kInstalled, kBrowse };
int sView = kInstalled;
bool sViewForced = false; // the switch asked to show sView (a test's $TTYD_MODS_VIEW, back())

char sSearch[128] = "";
std::string sCategory;    // "" all
int sSort = 0;            // kSorts
const char* const kSorts[] = {"Last updated", "Most liked", "Most viewed", "Newest", "Name"};
std::string sShownKey;    // what the shown count was logged for

bool sInLauncher = false;
float sScale = 1.f;

// (height: 0 the button's own, else that tall: a one-line row's Get, kept inside its row)
bool button(const char* label, bool primary = false, float height = 0.f) {
  bool clicked;
  if (sInLauncher) {
    clicked = launcherButton(label, ImVec2(0, height), sScale, primary ? LauncherButton::Primary : LauncherButton::Normal);
  } else {
    clicked = primary ? launcherRedButton(label, ImVec2(0, height)) : ImGui::Button(label, ImVec2(0, height));
  }
  // (a test's queued click: never a disabled one's)
  return clicked || ((GImGui->CurrentItemFlags & ImGuiItemFlags_Disabled) == 0 && portUiClickTake(label));
}

void note(const std::string& text, const ImVec4* color = nullptr) {
  ImGui::PushStyleColor(ImGuiCol_Text, color != nullptr ? *color : ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", text.c_str());
  ImGui::PopStyleColor();
}

const ImVec4 kAmber(0.70f, 0.42f, 0.02f, 1.0f);
const ImVec4 kRed(0.78f, 0.16f, 0.14f, 1.0f);
const ImVec4 kGreen(0.18f, 0.48f, 0.20f, 1.0f);

std::string date(int64_t unixSeconds) {
  if (unixSeconds <= 0) {
    return "?";
  }
  SDL_DateTime dt;
  if (!SDL_TimeToDateTime(SDL_Time(unixSeconds) * SDL_NS_PER_SECOND, &dt, true)) {
    return "?";
  }
  char text[32];
  std::snprintf(text, sizeof(text), "%04d-%02d-%02d", dt.year, dt.month, dt.day);
  return text;
}

// the tests' starting search, category and sort ($TTYD_MODBROWSE_SEARCH, _CATEGORY, _SORT: an index of kSorts)
void testStart() {
  static bool sDone;
  if (sDone) {
    return;
  }
  sDone = true;
  if (const char* s = SDL_getenv("TTYD_MODBROWSE_SEARCH")) {
    SDL_strlcpy(sSearch, s, sizeof(sSearch));
  }
  if (const char* c = SDL_getenv("TTYD_MODBROWSE_CATEGORY")) {
    sCategory = c;
  }
  if (const char* o = SDL_getenv("TTYD_MODBROWSE_SORT")) {
    sSort = std::clamp(std::atoi(o), 0, int(std::size(kSorts)) - 1);
  }
}

// the list as the search, category and sort show it
std::vector<Entry> shown(const std::vector<Entry>& all) {
  const std::string needle = lower(sSearch);
  std::vector<Entry> out;
  for (const Entry& e : all) {
    if (!sCategory.empty() && e.category != sCategory) {
      continue;
    }
    if (!needle.empty() && lower(e.name).find(needle) == std::string::npos &&
        lower(e.author).find(needle) == std::string::npos && lower(e.category).find(needle) == std::string::npos) {
      continue;
    }
    out.push_back(e);
  }
  std::stable_sort(out.begin(), out.end(), [](const Entry& a, const Entry& b) {
    switch (sSort) {
    case 1: return a.likes != b.likes ? a.likes > b.likes : a.updated > b.updated;
    case 2: return a.views != b.views ? a.views > b.views : a.updated > b.updated;
    case 3: return a.added > b.added;
    case 4: return lower(a.name) < lower(b.name);
    default: return a.updated > b.updated;
    }
  });
  return out;
}

// the picture, or a paper tile with the mod's initial, in w x h at the cursor
void drawThumb(const Entry& e, float w, float h) {
  const ImVec2 at = ImGui::GetCursorScreenPos();
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const Thumb* t = ImGui::IsRectVisible(ImVec2(w, h)) ? thumb(e.thumb) : nullptr;
  if (t != nullptr) {
    const float k = std::min(w / float(t->w), h / float(t->h));
    const ImVec2 a(at.x + (w - t->w * k) * 0.5f, at.y + (h - t->h * k) * 0.5f);
    dl->AddImage(t->tex, a, ImVec2(a.x + t->w * k, a.y + t->h * k));
  } else {
    static const ImU32 kTiles[] = {kCurtain, IM_COL32(60, 118, 214, 255), IM_COL32(84, 150, 72, 255),
                                   IM_COL32(204, 146, 30, 255), IM_COL32(140, 80, 170, 255)};
    dl->AddRectFilled(at, ImVec2(at.x + w, at.y + h), kTiles[e.id % 5], h * 0.12f);
    char initial[8] = {e.name[0], '\0'};
    if (static_cast<unsigned char>(initial[0]) >= 0x80) {
      int n = 1;
      while (n < 4 && n < int(e.name.size()) && (static_cast<unsigned char>(e.name[n]) & 0xC0) == 0x80) {
        initial[n] = e.name[n];
        n++;
      }
      initial[n] = '\0';
    } else {
      initial[0] = char(std::toupper(static_cast<unsigned char>(initial[0])));
    }
    ImFont* font = gLauncherFonts.heading != nullptr ? gLauncherFonts.heading : ImGui::GetFont();
    const float px = h * 0.55f;
    const ImVec2 sz = font->CalcTextSizeA(px, 1e9f, 0.f, initial);
    dl->AddText(font, px, ImVec2(at.x + (w - sz.x) * 0.5f, at.y + (h - sz.y) * 0.5f), IM_COL32(255, 255, 255, 255), initial);
  }
  ImGui::Dummy(ImVec2(w, h));
}

// --- the list: its layout, its rows and its scroll bar ---

bool sSide = false;      // a short page (a phone on its side, a 16:9 window): the filters in a column beside the list
bool sTabsInSide = false; // (the Installed/Browse switch drawn in that column, not above the page)
bool sHelp = false;      // the column shows the intro and the Downloads switch ("?") instead of the filters
int sListFrame = -1000;  // the frame the list was last drawn: the triggers page it while it shows

struct ListScroll {
  float y = 0.f, max = 0.f, view = 0.f; // the list's scroll, its end and its height (last frame's)
  float want = -1.f;                    // a scroll asked for (the bar, a page, a flick), applied in the list
  float vel = 0.f;                      // a flick's speed, points a second (0: none)
  bool fingerScroll = false;            // a finger is scrolling the list (the wheel from touchToMouse)
  bool barDrag = false;                 // the bar's thumb held (the mouse or a finger)
  float grab = 0.f;                     // where in the thumb it was taken (points from its top)
  int focusRow = -1;                    // the row whose Get takes the cursor (a page by pad or keys)
  int focused = -1;                     // the row whose Get has the cursor now
  int first = 0, last = -1;             // the rows wholly in view (0-based)
  std::vector<float> tops;              // each row's top in the list (points from its start)
  ImVec2 barMin, barMax;                // the bar (screen points; the tests' clicks and drags)
  ImVec2 listMin, listMax;              // the list (the same)
  float thumbTop = 0.f, thumbH = 0.f;   // the thumb (from the bar's top)
} sScroll;

// the short page's column: the Installed/Browse switch, the filters, where the list stands
bool sideWanted() {
  const ImVec2 avail = ImGui::GetContentRegionAvail();
  const float f = ImGui::GetFontSize();
  return avail.x >= f * 34.f && avail.y < f * 30.f;
}

// text shortened with "..." to fit width (UTF-8 kept whole)
std::string fitText(const std::string& text, float width) {
  if (ImGui::CalcTextSize(text.c_str()).x <= width) {
    return text;
  }
  std::string s = text;
  while (!s.empty() && ImGui::CalcTextSize((s + "...").c_str()).x > width) {
    // (a whole character: its continuation bytes, then its first)
    while (!s.empty() && (static_cast<unsigned char>(s.back()) & 0xC0) == 0x80) {
      s.pop_back();
    }
    if (!s.empty()) {
      s.pop_back();
    }
  }
  return s + "...";
}

// the row's second and third lines: who, what, how liked; when, for which release
std::string metaLine(const Entry& e) {
  std::string line;
  if (!e.author.empty()) {
    char by[200];
    std::snprintf(by, sizeof(by), portTr("by %s"), e.author.c_str());
    line = by;
  }
  if (!e.category.empty()) {
    line += (line.empty() ? "" : "  ·  ") + e.category;
  }
  char likes[64];
  std::snprintf(likes, sizeof(likes), portTr(e.likes == 1 ? "%d like" : "%d likes"), e.likes);
  line += (line.empty() ? "" : "  ·  ") + std::string(likes);
  return line;
}

std::string dateLine(const Entry& e) {
  char updated[96];
  std::snprintf(updated, sizeof(updated), portTr("Updated %s"), date(e.updated).c_str());
  std::string line = updated;
  if (!e.region.empty()) {
    char reg[64];
    std::snprintf(reg, sizeof(reg), portTr("For %s"), e.region.c_str());
    line += "  ·  " + std::string(reg);
  }
  return line;
}

// the Get button's width (the launcher's in its heading font)
float getWidthNow() {
  if (!sInLauncher) {
    return ImGui::CalcTextSize(tr("Get").c_str()).x + ImGui::GetStyle().FramePadding.x * 2.f;
  }
  ImGui::PushFont(gLauncherFonts.heading);
  const float w = ImGui::CalcTextSize(tr("Get").c_str()).x + 44.f * sScale;
  ImGui::PopFont();
  return w;
}

// the Get button at the row's right, in the middle of a row h tall from top (the cursor moved there and back by
// the caller); height: the button's (0: its own)
void getButton(const Entry& e, int index, float getWidth, float top, float h, float height = 0.f) {
  const float bh = height > 0.f ? height : ImGui::GetFrameHeight();
  ImGui::SetCursorPos(ImVec2(std::max(0.f, ImGui::GetWindowContentRegionMax().x - getWidth - 16.f * sScale),
                             top + (h - bh) * 0.5f));
  if (sScroll.focusRow == index) {
    ImGui::SetKeyboardFocusHere(); // (a page by pad or keys: the cursor on the first row in view)
    sScroll.focusRow = -1;
  }
  const std::string getLabel = tr("Get") + "##get" + std::to_string(e.id);
  if (button(getLabel.c_str(), true, height)) {
    get(e);
  }
  if (ImGui::IsItemFocused()) {
    sScroll.focused = index;
  }
}

// A short page's row: a small picture, the name and one line of the rest beside it, Get (one line tall, so five
// or more fit on a phone held sideways)
void rowDense(const Entry& e, int index) {
  ImGui::PushID(int(e.id));
  const float h = ImGui::GetFrameHeight(), th = h, tw = th * 1.27f;
  const ImVec2 start = ImGui::GetCursorPos();
  if (sInLauncher) {
    launcherStrip(ImGui::GetWindowDrawList(), ImGui::GetCursorScreenPos(),
                  ImVec2(ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x, ImGui::GetCursorScreenPos().y + h),
                  sScale, IM_COL32(255, 255, 255, 90));
  }
  drawThumb(e, tw, th);
  const float getWidth = getWidthNow();
  const float textX = start.x + tw + ImGui::GetStyle().ItemSpacing.x;
  const float textW = std::max(40.f * sScale, ImGui::GetWindowContentRegionMax().x - getWidth - 24.f * sScale - textX);
  // the name, then (smaller share) who and what; each shortened to its share
  std::string name = e.name + (e.version.empty() ? "" : "  " + e.version);
  const float nameW = ImGui::CalcTextSize(name.c_str()).x;
  const float gap = ImGui::GetFontSize();
  // (a narrow row: the name alone, all its width)
  const bool nameOnly = textW < ImGui::GetFontSize() * 14.f;
  const float nameShare = nameOnly ? textW
                                   : std::min(nameW, std::max(textW * 0.55f, textW - ImGui::CalcTextSize(metaLine(e).c_str()).x - gap));
  name = fitText(name, nameShare);
  const float lineY = start.y + (h - ImGui::GetTextLineHeight()) * 0.5f;
  ImGui::SetCursorPos(ImVec2(textX, lineY));
  ImGui::TextUnformatted(name.c_str());
  const float metaX = textX + ImGui::CalcTextSize(name.c_str()).x + gap;
  if (metaX < textX + textW - 30.f * sScale) {
    ImGui::SetCursorPos(ImVec2(metaX, lineY));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextUnformatted(fitText(metaLine(e) + "  ·  " + dateLine(e), textX + textW - metaX).c_str());
    ImGui::PopStyleColor();
  }
  getButton(e, index, getWidth, start.y, h, h - 4.f * sScale); // (inside the row: the cursor moves row by row)
  ImGui::SetCursorPos(ImVec2(start.x, start.y + h + 3.f * sScale));
  ImGui::PopID();
}

void row(const Entry& e, int index) {
  ImGui::PushID(int(e.id));
  const float th = 64.f * sScale, tw = th * 1.27f; // (GameBanana's pictures are about 5:4)
  const ImVec2 start = ImGui::GetCursorPos();
  if (sInLauncher) {
    launcherStrip(ImGui::GetWindowDrawList(), ImGui::GetCursorScreenPos(),
                  ImVec2(ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x,
                         ImGui::GetCursorScreenPos().y + th),
                  sScale, IM_COL32(255, 255, 255, 90));
  }
  drawThumb(e, tw, th);
  ImGui::SameLine();
  ImGui::BeginGroup();
  const float getWidth = ImGui::CalcTextSize(tr("Get").c_str()).x + (sInLauncher ? 50.f * sScale : ImGui::GetStyle().FramePadding.x * 2.f);
  const float textWidth = std::max(80.f * sScale, ImGui::GetContentRegionAvail().x - getWidth - ImGui::GetStyle().ItemSpacing.x);
  ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + textWidth);
  ImGui::TextWrapped("%s%s%s", e.name.c_str(), e.version.empty() ? "" : "  ", e.version.c_str());
  note(metaLine(e));
  note(dateLine(e));
  ImGui::PopTextWrapPos();
  ImGui::EndGroup();
  const float bottom = std::max(start.y + th, ImGui::GetCursorPosY() - ImGui::GetStyle().ItemSpacing.y);
  // Get, at the row's right
  // (the launcher's paper button draws a little past its label's size: kept clear of the list's edge)
  getButton(e, index, getWidth, start.y, th);
  ImGui::SetCursorPos(ImVec2(start.x, std::max(bottom, ImGui::GetCursorPosY()) + ImGui::GetStyle().ItemSpacing.y * 2.f));
  ImGui::PopID();
}

// The list's own scroll asked for (clamped; applied as the list is drawn)
void scrollTo(float y) {
  sScroll.want = std::clamp(y, 0.f, sScroll.max);
  sScroll.vel = 0.f;
}

// A page down (dir 1) or up (-1): the view less a little, so a row stays in sight; byCursor: the cursor (pad,
// keys) moves to the first row wholly in view after it
void page(int dir, bool byCursor) {
  const float step = std::max(40.f, sScroll.view - ImGui::GetFrameHeight());
  const float to = std::clamp(sScroll.y + dir * step, 0.f, sScroll.max);
  scrollTo(to);
  if (byCursor && !sScroll.tops.empty()) {
    int target = int(sScroll.tops.size()) - 1;
    for (int i = 0; i < int(sScroll.tops.size()); i++) {
      if (sScroll.tops[i] >= to - 1.f) {
        target = i;
        break;
      }
    }
    sScroll.focusRow = target;
  }
}

// The list's inputs besides the mouse's wheel and the cursor's own moves (Dear ImGui's): a page with Page Up and
// Down, the triggers (the shoulders, L1 and R1, step the tabs), Home and End; the right stick scrolls; a
// finger's flick carries on after it lets go. Inside the list's window.
void listInput(float dt) {
  ImGuiIO& io = ImGui::GetIO();
  const bool free = !io.WantTextInput && !ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopup);
  if (free) {
    // (Page Up and Down, Home and End the list's own: Dear ImGui's navigation pages only the window with the
    // cursor in it, and twice with this)
    const ImGuiID owner = ImGui::GetID("##modbrowsekeys");
    for (ImGuiKey k : {ImGuiKey_PageUp, ImGuiKey_PageDown, ImGuiKey_Home, ImGuiKey_End}) {
      ImGui::SetKeyOwner(k, owner);
    }
    static const bool sTrace = SDL_getenv("TTYD_MODBROWSE_SCROLL_TEST") != nullptr;
    if (sTrace) {
      for (ImGuiKey k : {ImGuiKey_PageUp, ImGuiKey_PageDown, ImGuiKey_Home, ImGuiKey_End, ImGuiKey_DownArrow,
                         ImGuiKey_GamepadDpadDown, ImGuiKey_GamepadR2, ImGuiKey_GamepadL2}) {
        if (ImGui::IsKeyPressed(k, true)) {
          std::printf("[modbrowse] trace frame %d dt %.3f: %s pressed, cursor row %d\n", ImGui::GetFrameCount(), dt,
                      ImGui::GetKeyName(k), sScroll.focused + 1);
          std::fflush(stdout);
        }
      }
    }
    if ((!io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_PageDown, true)) || ImGui::IsKeyPressed(ImGuiKey_GamepadR2, true)) {
      page(1, true);
    } else if ((!io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_PageUp, true)) || ImGui::IsKeyPressed(ImGuiKey_GamepadL2, true)) {
      page(-1, true);
    } else if (!io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Home, false)) {
      scrollTo(0.f);
      sScroll.focusRow = 0;
    } else if (!io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_End, false)) {
      scrollTo(sScroll.max);
      sScroll.focusRow = int(sScroll.tops.size()) - 1;
    }
    // the right stick: up to about two views a second
    const float stick = ImGui::GetKeyData(ImGuiKey_GamepadRStickDown)->AnalogValue -
                        ImGui::GetKeyData(ImGuiKey_GamepadRStickUp)->AnalogValue;
    if (std::fabs(stick) > 0.15f) {
      ImGui::SetScrollY(std::clamp(ImGui::GetScrollY() + stick * sScroll.view * 2.f * dt, 0.f, ImGui::GetScrollMaxY()));
      sScroll.vel = 0.f;
    }
  }
  // a finger's scroll comes as the wheel (settings_ui.cpp, touchToMouse): its speed kept; let go, it carries on
  const bool fingerWheel = io.MouseWheel != 0.f && io.MouseSource == ImGuiMouseSource_TouchScreen && ImGui::IsWindowHovered();
  static const bool sWheelTrace = SDL_getenv("TTYD_MODBROWSE_SCROLL_TEST") != nullptr;
  if (sWheelTrace && io.MouseWheel != 0.f) {
    std::printf("[modbrowse] trace frame %d: wheel %.2f from %s, list hovered %d, scroll %.0f\n", ImGui::GetFrameCount(),
                io.MouseWheel, io.MouseSource == ImGuiMouseSource_TouchScreen ? "a finger" : "the mouse",
                int(ImGui::IsWindowHovered()), ImGui::GetScrollY());
    std::fflush(stdout);
  }
  // (its speed over the time since the finger's last move, not a frame's: a slow drag is no flick)
  static double sLastMove = 0.0;
  const double t = ImGui::GetTime();
  if (fingerWheel) {
    const float moved = ImGui::GetScrollY() - sScroll.y;
    const float since = sScroll.fingerScroll ? float(std::min(0.25, t - sLastMove)) : dt;
    if (since > 0.f) {
      sScroll.vel = sScroll.fingerScroll ? sScroll.vel * 0.4f + moved / since * 0.6f : moved / since;
    }
    sLastMove = t;
    sScroll.fingerScroll = true;
  } else if (sScroll.fingerScroll && !ImGui::IsMousePosValid()) {
    sScroll.fingerScroll = false; // (let go: the flick from here, unless the finger had stopped)
    if (std::fabs(sScroll.vel) < 150.f || t - sLastMove > 0.12) {
      sScroll.vel = 0.f;
    }
  } else if (!sScroll.fingerScroll && sScroll.vel != 0.f) {
    if (io.MouseWheel != 0.f || ImGui::IsMouseDown(ImGuiMouseButton_Left) || sScroll.barDrag) {
      sScroll.vel = 0.f; // (anything else stops it)
    } else {
      const float y = std::clamp(ImGui::GetScrollY() + sScroll.vel * dt, 0.f, ImGui::GetScrollMaxY());
      ImGui::SetScrollY(y);
      sScroll.vel *= std::exp(-3.f * dt);
      if (std::fabs(sScroll.vel) < 30.f || y <= 0.f || y >= ImGui::GetScrollMaxY()) {
        sScroll.vel = 0.f;
      }
    }
  }
}

// The scroll bar beside the list (w x h at the cursor): a track the list's height, a thumb as tall as the share
// in view and where the view is. Wide enough for a finger; the thumb dragged (the mouse, a finger: a finger that
// lands on the bar stays on it, portUiTouchHoldArea), the track clicked for a page (the mouse) or the thumb
// brought under the finger, the wheel over it scrolls the list. Its colours the page's (each look's own).
void scrollBar(float w, float h) {
  const ImVec2 at = ImGui::GetCursorScreenPos();
  ImGui::PushItemFlag(ImGuiItemFlags_NoNav, true); // (the cursor moves between the rows, never to the bar)
  ImGui::InvisibleButton("##modbrowsebar", ImVec2(w, h));
  ImGui::PopItemFlag();
  ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY); // (its wheel the list's, not the page's)
  portUiTouchHoldArea(at.x - 6.f * sScale, at.y, at.x + w, at.y + h);
  sScroll.barMin = at;
  sScroll.barMax = ImVec2(at.x + w, at.y + h);
  const float content = sScroll.view + sScroll.max;
  const bool scrolls = sScroll.max > 0.5f && content > 0.f;
  const float minThumb = std::min(h, std::max(w * 1.6f, ImGui::GetFrameHeight()));
  const float thumbH = scrolls ? std::clamp(h * sScroll.view / content, minThumb, h) : h;
  const float travel = h - thumbH;
  const float shownY = sScroll.want >= 0.f ? sScroll.want : sScroll.y;
  const float thumbTop = scrolls && travel > 0.f ? travel * std::clamp(shownY / sScroll.max, 0.f, 1.f) : 0.f;
  sScroll.thumbTop = thumbTop;
  sScroll.thumbH = thumbH;
  ImGuiIO& io = ImGui::GetIO();
  const bool hovered = ImGui::IsItemHovered();
  if (scrolls && ImGui::IsItemActivated()) {
    const float my = io.MousePos.y - at.y;
    const bool onThumb = my >= thumbTop && my <= thumbTop + thumbH;
    if (onThumb) {
      sScroll.barDrag = true;
      sScroll.grab = my - thumbTop;
    } else if (io.MouseSource == ImGuiMouseSource_TouchScreen) {
      sScroll.barDrag = true; // a finger: the thumb comes under it, and follows
      sScroll.grab = thumbH * 0.5f;
    } else {
      page(my < thumbTop ? -1 : 1, false); // the mouse: a page toward the click
    }
  }
  if (!ImGui::IsItemActive()) {
    sScroll.barDrag = false;
  }
  if (scrolls && sScroll.barDrag && travel > 0.f) {
    const float top = std::clamp(io.MousePos.y - at.y - sScroll.grab, 0.f, travel);
    scrollTo(top / travel * sScroll.max);
  }
  if (scrolls && hovered && io.MouseWheel != 0.f) {
    scrollTo(sScroll.y - io.MouseWheel * ImGui::GetFontSize() * 5.f);
  }
  // drawn: the track a recess in the page, the thumb in the page's chosen colour with a grip
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float r = w * 0.5f;
  const float inset = std::max(1.f, w * 0.12f);
  ImVec4 track = ImGui::GetStyleColorVec4(ImGuiCol_FrameBg);
  track.w *= 0.85f;
  dl->AddRectFilled(at, ImVec2(at.x + w, at.y + h), ImGui::GetColorU32(track), r);
  dl->AddRect(at, ImVec2(at.x + w, at.y + h), ImGui::GetColorU32(ImGuiCol_Border), r, 0, std::max(1.f, sScale));
  if (!scrolls) {
    return;
  }
  const bool lit = sScroll.barDrag || hovered;
  const ImU32 thumb = ImGui::GetColorU32(lit ? ImGuiCol_SliderGrabActive : ImGuiCol_SliderGrab);
  const ImVec2 a(at.x + inset, at.y + thumbTop + inset), b(at.x + w - inset, at.y + thumbTop + thumbH - inset);
  dl->AddRectFilled(ImVec2(a.x + sScale, a.y + 2.f * sScale), ImVec2(b.x + sScale, b.y + 2.f * sScale),
                    IM_COL32(40, 20, 10, 60), r - inset); // (its shadow: paper on paper)
  dl->AddRectFilled(a, b, thumb, r - inset);
  const float cy = (a.y + b.y) * 0.5f, gw = (b.x - a.x) * 0.28f, cx = (a.x + b.x) * 0.5f;
  const ImU32 grip = IM_COL32(255, 247, 228, 220);
  for (int i = -1; i <= 1; i++) {
    const float y = cy + i * 4.f * sScale;
    dl->AddLine(ImVec2(cx - gw, y), ImVec2(cx + gw, y), grip, std::max(1.f, 1.5f * sScale));
  }
}

// The list (n rows) with its scroll bar, in w x h at the cursor
void drawList(const std::vector<Entry>& rows, float w, float h, bool dense) {
  const float barW = std::max(ImGui::GetFontSize() * 1.1f, 18.f * sScale), gap = 8.f * sScale;
  const float dt = std::min(ImGui::GetIO().DeltaTime, 0.1f);
  sListFrame = ImGui::GetFrameCount();
  ImGui::BeginChild("modbrowselist", ImVec2(std::max(40.f, w - barW - gap), h),
                    sInLauncher ? ImGuiChildFlags_None : ImGuiChildFlags_Borders, ImGuiWindowFlags_NoScrollbar);
  sScroll.listMin = ImGui::GetWindowPos();
  sScroll.listMax = ImVec2(sScroll.listMin.x + ImGui::GetWindowWidth(), sScroll.listMin.y + ImGui::GetWindowHeight());
  if (sScroll.want >= 0.f) {
    ImGui::SetScrollY(sScroll.want);
    sScroll.want = -1.f;
  }
  listInput(dt);
  sScroll.tops.clear();
  sScroll.focused = -1;
  for (int i = 0; i < int(rows.size()); i++) {
    sScroll.tops.push_back(ImGui::GetCursorPosY());
    if (dense) {
      rowDense(rows[i], i);
    } else {
      row(rows[i], i);
    }
  }
  sScroll.y = ImGui::GetScrollY();
  sScroll.max = ImGui::GetScrollMaxY();
  sScroll.view = ImGui::GetWindowHeight();
  // the rows wholly in view
  const float end = ImGui::GetCursorPosY();
  sScroll.first = 0;
  sScroll.last = -1;
  for (int i = 0; i < int(sScroll.tops.size()); i++) {
    const float top = sScroll.tops[i], bottom = i + 1 < int(sScroll.tops.size()) ? sScroll.tops[i + 1] : end;
    if (top < sScroll.y - 1.f) {
      sScroll.first = i + 1;
    } else if (bottom - ImGui::GetStyle().ItemSpacing.y <= sScroll.y + sScroll.view + 1.f) {
      sScroll.last = i;
    }
  }
  ImGui::EndChild();
  ImGui::SameLine(0, gap);
  scrollBar(barW, h);
}

// The Installed and Browse switch, as a row of tabs (the launcher's own, or the page's)
void viewTabs(bool inLauncher, float scale, bool force) {
  const std::string installed = tr("Installed"), browse = tr("Browse");
  if (inLauncher) {
    const LauncherTab tabs[] = {{installed.c_str(), LauncherTabColour::Red}, {browse.c_str(), LauncherTabColour::Blue}};
    sView = launcherTabs(tabs, 2, sView, scale);
    sViewForced = false;
  } else if (ImGui::BeginTabBar("##modsview")) {
    force = force || sViewForced;
    sViewForced = false;
    if (ImGui::BeginTabItem((installed + "###installed").c_str(), nullptr,
                            force && sView == kInstalled ? ImGuiTabItemFlags_SetSelected : 0)) {
      if (!force) {
        sView = kInstalled;
      }
      ImGui::EndTabItem();
    }
    if (ImGui::BeginTabItem((browse + "###browse").c_str(), nullptr,
                            force && sView == kBrowse ? ImGuiTabItemFlags_SetSelected : 0)) {
      if (!force) {
        sView = kBrowse;
      }
      ImGui::EndTabItem();
    }
    ImGui::EndTabBar();
  }
}

// --- the tests' scroll by each input ($TTYD_MODBROWSE_SCROLL_TEST=pad|keys|mouse|touch): each step's scroll
// logged and checked ("ok", else "NOT"), captures named modbrowse_<input>_<step> (launcherShotNamed), then
// the program ends. The controller is a virtual one (SDL's: the real path to Dear ImGui's), the keys and the
// mouse come as the platform's would (Dear ImGui's events), a finger as SDL's touch events through the
// settings page's touch path (touchToMouse).

extern "C" void portSettingsEvent(const void* sdlEvent); // settings_ui.cpp

struct ScrollTest {
  const char* kind = nullptr;
  int step = 0;
  Uint64 next = 0;
  int nextFrame = 0; // (and at least a few frames: a slow machine's frames are far apart)
  float before = 0.f;
  float startY = 0.f; // (a drag's start)
  int sub = 0;
  SDL_Joystick* joy = nullptr;
} sTest;

void testSay(const char* what, bool ok) {
  std::printf("[modbrowse] scroll %s %s: %.0f of %.0f, rows %d-%d of %d, cursor row %d %s\n", sTest.kind, what,
              sScroll.y, sScroll.max, sScroll.first + 1, sScroll.last + 1, int(sScroll.tops.size()), sScroll.focused + 1,
              ok ? "ok" : "NOT");
  std::fflush(stdout);
}

void testShot(const char* name) {
  const std::string n = std::string("modbrowse_") + sTest.kind + "_" + name;
  launcherShotNamed(n.c_str());
}

void testFinger(SDL_EventType type, float x, float y) {
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  SDL_Event e{};
  e.type = type;
  e.tfinger.fingerID = 7;
  e.tfinger.x = x / size.x;
  e.tfinger.y = y / size.y;
  portSettingsEvent(&e);
}

void testKey(ImGuiKey key) {
  ImGui::GetIO().AddKeyEvent(key, true);
  ImGui::GetIO().AddKeyEvent(key, false);
}

void testButton(SDL_GamepadButton b, bool down) {
  SDL_SetJoystickVirtualButton(sTest.joy, b, down);
}

void testAxis(SDL_GamepadAxis a, Sint16 v) {
  SDL_SetJoystickVirtualAxis(sTest.joy, a, v);
}

// one step a call, each frame the list is shown; true while it runs
void scrollTest() {
  if (sTest.kind == nullptr) {
    static bool sRead;
    if (sRead) {
      return;
    }
    sRead = true;
    sTest.kind = SDL_getenv("TTYD_MODBROWSE_SCROLL_TEST");
    if (sTest.kind == nullptr) {
      return;
    }
    sTest.next = SDL_GetTicks() + 1500; // (the list read and drawn first)
  }
  const Uint64 now = SDL_GetTicks();
  if (now < sTest.next || ImGui::GetFrameCount() < sTest.nextFrame || sScroll.tops.empty()) {
    return;
  }
  auto after = [&](Uint64 ms) {
    sTest.next = now + ms;
    sTest.nextFrame = ImGui::GetFrameCount() + 8;
    sTest.step++;
  };
  const std::string kind = sTest.kind;
  const float half = sScroll.view * 0.5f;
  ImGuiIO& io = ImGui::GetIO();
  const ImVec2 mid((sScroll.listMin.x + sScroll.listMax.x) * 0.5f, (sScroll.listMin.y + sScroll.listMax.y) * 0.5f);
  const int last = kind == "mouse" ? 11 : kind == "touch" ? 11 : 7; // (each one's steps)
  if (sTest.step >= last && sTest.step < 30) { // (30 and up: a step's second half)
    std::printf("[modbrowse] scroll test %s done\n", sTest.kind);
    std::fflush(stdout);
    portMemGuardQuit(); // (the memory guard's record and the run's peak: a clean end)
    std::_Exit(0);
  }
  if (sTest.step == 0) {
    std::printf("[modbrowse] scroll test %s: list %.0f points tall, %d rows wholly in view (%d-%d of %d), bar %.0fx%.0f\n",
                sTest.kind, sScroll.view, sScroll.last - sScroll.first + 1, sScroll.first + 1, sScroll.last + 1,
                int(sScroll.tops.size()), sScroll.barMax.x - sScroll.barMin.x, sScroll.barMax.y - sScroll.barMin.y);
    std::fflush(stdout);
    if (kind == "pad") {
      SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
      SDL_VirtualJoystickDesc desc;
      SDL_INIT_INTERFACE(&desc);
      desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
      desc.vendor_id = 0x045E;
      desc.product_id = 0x02EA;
      desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
      desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
      desc.button_mask = (1u << SDL_GAMEPAD_BUTTON_COUNT) - 1;
      desc.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1;
      desc.name = "Paper Cut test pad";
      const SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
      sTest.joy = id != 0 ? SDL_OpenJoystick(id) : nullptr;
      if (sTest.joy == nullptr) {
        std::printf("[modbrowse] scroll pad: NOT (no virtual controller: %s)\n", SDL_GetError());
        std::fflush(stdout);
        portMemGuardQuit(); // (the memory guard's record and the run's peak: a clean end)
        std::_Exit(0);
      }
      testAxis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
      testAxis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
    }
    testShot("start");
    after(800);
    return;
  }
  if (kind == "pad") {
    switch (sTest.step) {
    case 1: // a first press (the launcher takes it as the controller picked up), then the cursor on the first
            // row's Get, as the D-pad brings it from the filters
      if (sTest.sub < 2) {
        testButton(SDL_GAMEPAD_BUTTON_DPAD_DOWN, sTest.sub == 0);
        sTest.sub++;
        sTest.next = now + 120; sTest.nextFrame = ImGui::GetFrameCount() + 3;
        return;
      }
      sTest.sub = 0;
      sScroll.focusRow = 0;
      after(400);
      return;
    case 2: // the D-pad down, six presses
      if (sTest.sub < 12) {
        testButton(SDL_GAMEPAD_BUTTON_DPAD_DOWN, sTest.sub % 2 == 0);
        sTest.sub++;
        sTest.next = now + 90; sTest.nextFrame = ImGui::GetFrameCount() + 3;
        return;
      }
      sTest.sub = 0;
      testSay("D-pad down x6", sScroll.focused == 6 && sScroll.focused >= sScroll.first && sScroll.focused <= sScroll.last);
      sTest.before = sScroll.y;
      after(300);
      return;
    case 3: // R2: a page down
      testAxis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MAX);
      sTest.next = now + 80; sTest.nextFrame = ImGui::GetFrameCount() + 3;
      sTest.step = 30;
      return;
    case 30:
      testAxis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
      after(400);
      sTest.step = 4;
      return;
    case 4:
      testSay("R2 (a page down)", sScroll.y >= sTest.before + half && sScroll.focused == sScroll.first);
      testShot("page");
      sTest.before = sScroll.y;
      testAxis(SDL_GAMEPAD_AXIS_RIGHTY, SDL_JOYSTICK_AXIS_MAX); // the right stick down, held
      after(500);
      return;
    case 5:
      testAxis(SDL_GAMEPAD_AXIS_RIGHTY, 0);
      testSay("right stick down half a second", sScroll.y > sTest.before + 20.f || sScroll.y >= sScroll.max - 1.f);
      sTest.before = sScroll.y;
      testAxis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MAX); // L2: a page up
      sTest.next = now + 80; sTest.nextFrame = ImGui::GetFrameCount() + 3;
      sTest.step = 50;
      return;
    case 50:
      testAxis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
      after(400);
      sTest.step = 6;
      return;
    case 6:
      testSay("L2 (a page up)", sScroll.y <= sTest.before - half);
      testShot("end");
      after(300);
      break;
    default:
      break;
    }
  } else if (kind == "keys") {
    switch (sTest.step) {
    case 1:
      sScroll.focusRow = 0;
      after(300);
      return;
    case 2:
      if (sTest.sub < 3) {
        testKey(ImGuiKey_DownArrow);
        sTest.sub++;
        sTest.next = now + 120; sTest.nextFrame = ImGui::GetFrameCount() + 3;
        return;
      }
      sTest.sub = 0;
      testSay("Down x3", sScroll.focused == 3);
      sTest.before = sScroll.y;
      testKey(ImGuiKey_PageDown);
      after(400);
      return;
    case 3:
      testSay("Page Down", sScroll.y >= sTest.before + half && sScroll.focused == sScroll.first);
      testShot("page");
      testKey(ImGuiKey_End);
      after(400);
      return;
    case 4:
      testSay("End", sScroll.y >= sScroll.max - 1.f && sScroll.focused == int(sScroll.tops.size()) - 1);
      sTest.before = sScroll.y;
      testKey(ImGuiKey_PageUp);
      after(400);
      return;
    case 5:
      testSay("Page Up", sScroll.y <= sTest.before - half);
      testKey(ImGuiKey_Home);
      after(400);
      return;
    case 6:
      testSay("Home", sScroll.y <= 1.f && sScroll.focused == 0);
      testShot("end");
      after(300);
      break;
    default:
      break;
    }
  } else if (kind == "mouse") {
    const ImVec2 thumb((sScroll.barMin.x + sScroll.barMax.x) * 0.5f, sScroll.barMin.y + sScroll.thumbTop + sScroll.thumbH * 0.5f);
    switch (sTest.step) {
    case 1: // the wheel over the list, three notches down
      io.AddMouseSourceEvent(ImGuiMouseSource_Mouse);
      io.AddMousePosEvent(mid.x, mid.y);
      sTest.before = sScroll.y;
      after(100);
      return;
    case 2:
      io.AddMouseWheelEvent(0.f, -3.f);
      after(300);
      return;
    case 3:
      testSay("wheel down 3 over the list", sScroll.y > sTest.before + 20.f);
      io.AddMousePosEvent(thumb.x, thumb.y); // the thumb taken...
      after(100);
      return;
    case 4:
      io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
      sTest.sub = 0;
      sTest.startY = thumb.y;
      after(100);
      return;
    case 5: // ...and dragged to the bar's middle in steps
      if (sTest.sub < 6) {
        sTest.sub++;
        const float to = sScroll.barMin.y + (sScroll.barMax.y - sScroll.barMin.y) * 0.5f;
        io.AddMousePosEvent(thumb.x, sTest.startY + (to - sTest.startY) * float(sTest.sub) / 6.f);
        sTest.next = now + 60; sTest.nextFrame = ImGui::GetFrameCount() + 1;
        return;
      }
      io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
      after(300);
      return;
    case 6: {
      const float mid50 = sScroll.max * 0.5f;
      testSay("thumb dragged to the bar's middle", std::fabs(sScroll.y - mid50) <= sScroll.max * 0.12f);
      testShot("drag");
      sTest.before = sScroll.y;
      io.AddMousePosEvent(thumb.x, sScroll.barMax.y - 3.f); // the track under the thumb clicked: a page down
      after(100);
      return;
    }
    case 7:
      io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
      after(60);
      return;
    case 8:
      io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
      after(300);
      return;
    case 9:
      testSay("the track below the thumb clicked (a page down)", sScroll.y >= sTest.before + half || sScroll.y >= sScroll.max - 1.f);
      sTest.before = sScroll.y;
      io.AddMouseWheelEvent(0.f, 4.f); // the wheel over the bar itself, up
      after(300);
      return;
    case 10:
      testSay("wheel up 4 over the bar", sScroll.y < sTest.before - 20.f);
      io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
      testShot("end");
      after(300);
      break;
    default:
      break;
    }
  } else if (kind == "touch") {
    const ImVec2 thumb((sScroll.barMin.x + sScroll.barMax.x) * 0.5f, sScroll.barMin.y + sScroll.thumbTop + sScroll.thumbH * 0.5f);
    switch (sTest.step) {
    case 1: // a flick up: a finger down mid-list, moved up quickly, let go
      testFinger(SDL_EVENT_FINGER_DOWN, mid.x, mid.y + half * 0.5f);
      sTest.sub = 0;
      after(30);
      sTest.nextFrame = ImGui::GetFrameCount() + 1; // (a flick: no pause on the way)
      return;
    case 2:
      if (sTest.sub < 5) {
        sTest.sub++;
        testFinger(SDL_EVENT_FINGER_MOTION, mid.x, mid.y + half * 0.5f - float(sTest.sub) * half * 0.18f);
        sTest.next = now + 16; sTest.nextFrame = ImGui::GetFrameCount() + 1;
        return;
      }
      testFinger(SDL_EVENT_FINGER_UP, mid.x, mid.y + half * 0.5f - 5.f * half * 0.18f);
      sTest.before = sScroll.y;
      std::printf("[modbrowse] scroll touch: let go at %.0f, moving %.0f points a second\n", sScroll.y, sScroll.vel);
      std::fflush(stdout);
      after(2500);
      return;
    case 3:
      testSay("flick up (carried on after the finger let go)", sScroll.y > sTest.before + 20.f && sScroll.vel == 0.f);
      testShot("flick");
      testFinger(SDL_EVENT_FINGER_DOWN, thumb.x, thumb.y); // the bar's thumb taken by a finger...
      sTest.sub = 0;
      sTest.startY = thumb.y;
      after(60);
      return;
    case 4: // ...dragged to the bar's foot
      if (sTest.sub < 8) {
        sTest.sub++;
        testFinger(SDL_EVENT_FINGER_MOTION, thumb.x,
                   sTest.startY + (sScroll.barMax.y + 20.f - sTest.startY) * float(sTest.sub) / 8.f);
        sTest.next = now + 40; sTest.nextFrame = ImGui::GetFrameCount() + 1;
        return;
      }
      after(200);
      return;
    case 5:
      testSay("the bar's thumb dragged by a finger to its foot", sScroll.y >= sScroll.max - 1.f);
      testShot("bar");
      testFinger(SDL_EVENT_FINGER_UP, thumb.x, sScroll.barMax.y + 20.f);
      sTest.sub = 0;
      after(200);
      return;
    case 6: // a finger on the track near the top: the thumb comes under it, and follows
      testFinger(SDL_EVENT_FINGER_DOWN, (sScroll.barMin.x + sScroll.barMax.x) * 0.5f, sScroll.barMin.y + 2.f);
      after(200);
      return;
    case 7:
      testFinger(SDL_EVENT_FINGER_UP, (sScroll.barMin.x + sScroll.barMax.x) * 0.5f, sScroll.barMin.y + 2.f);
      testSay("a finger on the bar's top", sScroll.y <= 1.f);
      testShot("end");
      after(300);
      return;
    case 8: // a finger held a moment on the list, then dragged up slowly: the list follows it
      testFinger(SDL_EVENT_FINGER_DOWN, mid.x, mid.y + half * 0.5f);
      sTest.sub = 0;
      after(400);
      return;
    case 9:
      if (sTest.sub < 10) {
        sTest.sub++;
        testFinger(SDL_EVENT_FINGER_MOTION, mid.x, mid.y + half * 0.5f - float(sTest.sub) * half * 0.08f);
        sTest.next = now + 60;
        sTest.nextFrame = ImGui::GetFrameCount() + 2;
        return;
      }
      testFinger(SDL_EVENT_FINGER_UP, mid.x, mid.y + half * 0.5f - 10.f * half * 0.08f);
      after(1500);
      return;
    case 10:
      // (the list where the finger left it: a slow drag carries on no further)
      testSay("held, then dragged up slowly", sScroll.y >= half * 0.5f && sScroll.y <= half * 0.8f + 60.f);
      after(300);
      break;
    default:
      break;
    }
  }
}

const int* watchSetting() {
  static const int* sValue = portSettingsDeclare("mods_watch_downloads", 1, 0, 1);
  return sValue;
}

// --- Gameplay mods: a list picked by hand (port/assets/gameplay_mods.txt), each with its project page ---

struct Curated {
  std::string name, by, about, region, tag, page;
  std::vector<std::string> match; // folded words an installed mod's name or id holds when it's this one
};

const std::vector<Curated>& curated() {
  static const std::vector<Curated> sList = [] {
    std::vector<Curated> out;
    const std::string text(reinterpret_cast<const char*>(portGameplayModsList), portGameplayModsList_size);
    Curated cur;
    const auto flush = [&]() {
      // (only a project page's https link: never a file's, never another scheme)
      if (!cur.name.empty() && cur.page.rfind("https://", 0) == 0) {
        out.push_back(cur);
      }
      cur = Curated{};
    };
    size_t at = 0;
    while (at <= text.size()) {
      size_t end = text.find('\n', at);
      if (end == std::string::npos) {
        end = text.size();
      }
      std::string line = text.substr(at, end - at);
      at = end + 1;
      while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
        line.pop_back();
      }
      if (line.empty()) {
        flush();
        continue;
      }
      if (line[0] == '#') {
        continue;
      }
      const size_t colon = line.find(": ");
      if (colon == std::string::npos) {
        continue;
      }
      const std::string key = line.substr(0, colon), value = line.substr(colon + 2);
      if (key == "name") {
        cur.name = value;
      } else if (key == "by") {
        cur.by = value;
      } else if (key == "about") {
        cur.about = value;
      } else if (key == "region") {
        cur.region = value;
      } else if (key == "tag") {
        cur.tag = value;
      } else if (key == "page") {
        cur.page = value;
      } else if (key == "match") {
        size_t p = 0;
        while (p < value.size()) {
          const size_t comma = std::min(value.find(',', p), value.size());
          const std::string word = folded(value.substr(p, comma - p));
          if (!word.empty()) {
            cur.match.push_back(word);
          }
          p = comma + 1;
        }
      }
    }
    flush();
    return out;
  }();
  return sList;
}

bool sCurated = false;      // Browse shows the Gameplay mods list (else GameBanana's)
bool sCuratedSaid = false;  // its "[modbrowse] gameplay mods" line logged since it was opened

// the installed mod that is this one (its index), or -1
int installedAs(const Curated& c) {
  for (int i = 0; i < portModsCount(); i++) {
    const PortModInfo* m = portModsGet(i);
    const std::string names = folded(m->name) + " " + folded(m->id);
    for (const std::string& w : c.match) {
      if (names.find(w) != std::string::npos) {
        return i;
      }
    }
  }
  return -1;
}

std::string regionWords(const std::string& region) {
  if (region == "any" || region.empty()) {
    return tr("Any release");
  }
  std::string out;
  size_t p = 0;
  while (p < region.size()) {
    const size_t comma = std::min(region.find(',', p), region.size());
    std::string r = folded(region.substr(p, comma - p));
    for (char& ch : r) {
      ch = char(std::toupper(static_cast<unsigned char>(ch)));
    }
    out += (out.empty() ? "" : ", ") + r;
    p = comma + 1;
  }
  char text[160];
  std::snprintf(text, sizeof(text), portTr("For %s"), out.c_str());
  return text;
}

void openPage(const Curated& c) {
  std::printf("[modbrowse] open page %s: %s\n", c.name.c_str(), c.page.c_str());
  std::fflush(stdout);
  char why[1200];
  sGetSaid = portOpenUrl(c.page.c_str()) ? std::string()
                                         : std::string(portOpenError(why, sizeof(why), c.page.c_str(), false));
}

void drawCurated(float w, float h) {
  const std::vector<Curated>& list = curated();
  if (!sCuratedSaid) {
    sCuratedSaid = true;
    std::printf("[modbrowse] gameplay mods: %d shown, the first %s\n", int(list.size()),
                list.empty() ? "none" : list[0].name.c_str());
    for (size_t i = 0; i < list.size(); i++) {
      const int at = installedAs(list[i]);
      std::printf("[modbrowse] gameplay mod %d: %s by %s (%s, %s)%s%s\n", int(i), list[i].name.c_str(),
                  list[i].by.c_str(), list[i].region.c_str(), list[i].tag.c_str(), at >= 0 ? ": installed, " : "",
                  at >= 0 ? (modmgr::appliesWords(at).empty() ? "its own" : modmgr::appliesWords(at).c_str()) : "");
    }
    std::fflush(stdout);
  }
  ImGui::BeginChild("gameplaymods", ImVec2(w, h), ImGuiChildFlags_None, ImGuiWindowFlags_NavFlattened);
  for (size_t i = 0; i < list.size(); i++) {
    const Curated& c = list[i];
    ImGui::PushID(int(i));
    if (sInLauncher) {
      ImGui::PushFont(gLauncherFonts.heading);
    }
    ImGui::TextWrapped("%s", c.name.c_str());
    if (sInLauncher) {
      ImGui::PopFont();
    }
    char by[200];
    std::snprintf(by, sizeof(by), portTr("by %s"), c.by.c_str());
    note(std::string(by) + "  ·  " + regionWords(c.region));
    // what it is in Paper Cut: an installed one's own import says; else what the list knows of it
    const int at = installedAs(c);
    bool full = false;
    const std::string applies = at >= 0 ? modmgr::appliesWords(at, &full) : std::string();
    if (!applies.empty()) {
      note(tr("Installed:") + " " + applies, full ? &kGreen : &kAmber);
    } else if (c.tag == "works") {
      note(tr("Works"), &kGreen);
    } else if (c.tag == "partly") {
      note(tr("Partly works"), &kAmber);
    } else {
      note(tr("Needs a Paper Cut version"), &kRed);
    }
    ImGui::TextWrapped("%s", portTr(c.about.c_str()));
    if (button((tr("Open page") + "##gpage" + std::to_string(i)).c_str())) {
      openPage(c);
    }
    ImGui::Separator();
    ImGui::PopID();
  }
  ImGui::EndChild();
}

} // namespace

namespace modbrowse {

bool available() { return portLabOn("mod_browser") != 0; }

std::string openedTitle(const std::vector<std::string>& names) {
  std::lock_guard lock(sOpenedLock);
  readOpened();
  for (auto it = sOpened.rbegin(); it != sOpened.rend(); ++it) { // (the latest opened first)
    if (now() - it->at >= kOpenedSeconds) {
      continue;
    }
    const std::string title = folded(it->title);
    if (title.size() < 4) {
      continue;
    }
    for (const std::string& name : names) {
      const std::string n = folded(name);
      if (n.size() >= 4 && (n.find(title) != std::string::npos || title.find(n) != std::string::npos)) {
        return it->title;
      }
    }
  }
  return {};
}

bool viewSwitch(bool inLauncher, float scale) {
  if (!available()) {
    sView = kInstalled;
    return false;
  }
  static bool sEnvDone;
  if (!sEnvDone) {
    sEnvDone = true;
    if (const char* v = SDL_getenv("TTYD_MODS_VIEW"); v != nullptr && SDL_strcasecmp(v, "browse") == 0) {
      sView = kBrowse;
      sViewForced = true;
    }
  }
  // (a test's queued click on either)
  if (portUiClickTake("Browse##modsbrowse")) {
    sView = kBrowse;
    sViewForced = true;
  } else if (portUiClickTake("Installed##modsinstalled")) {
    sView = kInstalled;
    sViewForced = true;
  }
  // a short page (a phone on its side, a 16:9 window): Browse's list takes the height, the switch goes into the
  // column beside it with the filters (draw)
  sSide = sView == kBrowse && sideWanted();
  const bool moved = sSide != sTabsInSide;
  sTabsInSide = sSide;
  if (sSide) {
    sViewForced = sViewForced || moved; // (the page's tab bar drawn somewhere new: Browse chosen in it again)
    return true;
  }
  viewTabs(inLauncher, scale, moved);
  return sView == kBrowse;
}

bool takesTriggers() { return sView == kBrowse && ImGui::GetFrameCount() - sListFrame <= 1; }

bool shortPage() { return available() && sView == kBrowse && sSide; }

void showBrowse() {
  sView = kBrowse;
  sViewForced = true;
}

void showSearch(const std::string& text) {
  SDL_strlcpy(sSearch, text.c_str(), sizeof(sSearch));
  sCategory.clear();
  showBrowse();
  std::printf("[modbrowse] search \"%s\" (the makers' shelf)\n", sSearch);
  std::fflush(stdout);
}

bool back() {
  if (sView != kBrowse) {
    return false;
  }
  sView = kInstalled;
  sViewForced = true;
  return true;
}

void draw(bool inGame, bool inLauncher, float scale) {
  (void)inGame;
  sInLauncher = inLauncher;
  sScale = scale;
  static bool sUsedSaid = false; // (Things to try: Browse looked at)
  if (!sUsedSaid) {
    sUsedSaid = true;
    portDiscoverUsed("mod_browse");
  }
  testStart();
  if (sState == 0) {
    startLoad(false);
  }
  const bool side = sSide;
  const ImVec2 pageSize = ImGui::GetContentRegionAvail();
  // a narrow page (a phone held upright): the filters above the list, closer together; either way the intro
  // behind "?" and the rows one line tall, so the list keeps the room
  const bool narrow = !side && pageSize.x < ImGui::GetFontSize() * 34.f;
  const bool compact = side || narrow;
  // a short page: the column, its own height the page's (it scrolls itself where it must)
  const float colW = side ? std::clamp(pageSize.x * 0.3f, ImGui::GetFontSize() * 11.f, ImGui::GetFontSize() * 17.f) : 0.f;
  if (side) {
    ImGui::BeginChild("modbrowseside", ImVec2(colW, pageSize.y), ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, 5.f * scale));
    viewTabs(inLauncher, scale, false);
  }
  // what Browse is, and the Downloads switch (a short page: behind "?")
  if (!compact || sHelp) {
    note(tr("Mods for this game on GameBanana. Paper Cut only lists them: Get opens the mod's page in your web "
            "browser, and you download it there yourself."));
    static const bool sDesktop = !modbrowse_os::downloadsDir().empty();
    const bool desktop = sDesktop;
    if (desktop) {
      note(tr("Then drop it on this window, or Paper Cut finds it in your Downloads folder and offers to install it."));
      bool watch = *watchSetting() != 0;
      if (ImGui::Checkbox(portTrLabel("Watch the Downloads folder"), &watch)) {
        *portSettingsFind("mods_watch_downloads") = watch ? 1 : 0;
        portSettingsSave();
      }
    } else {
      note(tr("Then add it here with Add a mod, on the Installed tab."));
    }
  }

  // GameBanana's list, or the Gameplay mods picked by hand ($TTYD_MODS_BROWSE_LIST=gameplay: tests open on it)
  static bool sListAsked = false;
  if (!sListAsked) {
    sListAsked = true;
    const char* e = SDL_getenv("TTYD_MODS_BROWSE_LIST");
    sCurated = e != nullptr && std::strcmp(e, "gameplay") == 0;
  }
  if (button(sCurated ? portTrLabel("All mods##modbrowselist") : portTrLabel("Gameplay mods##modbrowselist"),
             !sCurated)) {
    sCurated = !sCurated;
    sCuratedSaid = false;
  }
  if (sCurated) {
    if (!compact || sHelp) {
      note(tr("Mods that change how the game plays, picked by hand. Open page opens its maker's page in your web "
              "browser; you download it there yourself."));
    }
    if (!sGetSaid.empty()) {
      note(sGetSaid, &kRed);
    }
    if (side) {
      ImGui::PopStyleVar();
      ImGui::EndChild();
      ImGui::SameLine(0, 14.f * scale);
    }
    const ImVec2 room = ImGui::GetContentRegionAvail();
    drawCurated(room.x, side ? pageSize.y : room.y);
    return;
  }

  std::vector<Entry> all;
  std::string error;
  int64_t listedAt;
  bool stale;
  int generation;
  bool done;
  {
    std::lock_guard lock(sLock); // (with its state and number: the log names what is shown)
    generation = sGeneration;
    done = sState == 2;
    all = sList;
    error = sError;
    listedAt = sListedAt;
    stale = sStale;
  }
  const bool loading = sState == 1;

  // the search, the category and the order
  std::set<std::string> categories;
  for (const Entry& e : all) {
    if (!e.category.empty()) {
      categories.insert(e.category);
    }
  }
  // (a short page: each the column's width, one under another; a narrow one: the search, then the category and
  // the order side by side; else all in a row)
  const float full = ImGui::GetContentRegionAvail().x;
  const float w = compact ? full : std::max(120.f * scale, full * 0.3f);
  const float half = (full - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
  if (!compact || !sHelp) {
    ImGui::SetNextItemWidth(w);
    ImGui::InputTextWithHint("##modsearch", portTr("Search"), sSearch, sizeof(sSearch));
    if (!compact) {
      ImGui::SameLine();
    }
    ImGui::SetNextItemWidth(side ? w : narrow ? half : w * 0.7f);
    const std::string allWord = tr("All categories");
    if (ImGui::BeginCombo("##modcategory", sCategory.empty() ? allWord.c_str() : sCategory.c_str())) {
      if (ImGui::Selectable(allWord.c_str(), sCategory.empty())) {
        sCategory.clear();
      }
      for (const std::string& c : categories) {
        if (ImGui::Selectable(c.c_str(), c == sCategory)) {
          sCategory = c;
        }
      }
      ImGui::EndCombo();
    }
    if (!side) {
      ImGui::SameLine();
    }
    ImGui::SetNextItemWidth(side ? w : narrow ? half : w * 0.7f);
    if (ImGui::BeginCombo("##modsort", portTr(kSorts[sSort]))) {
      for (int i = 0; i < int(std::size(kSorts)); i++) {
        if (ImGui::Selectable(portTr(kSorts[i]), i == sSort)) {
          sSort = i;
        }
      }
      ImGui::EndCombo();
    }
    if (!compact) {
      ImGui::SameLine();
    }
  }
  ImGui::BeginDisabled(loading);
  if (button(portTrLabel("Refresh##modbrowse"))) {
    startLoad(true);
  }
  ImGui::EndDisabled();
  if (compact) {
    // "?": what Browse is and the Downloads switch, in the column in place of the filters (and back)
    ImGui::SameLine();
    if (button("?##modbrowsehelp", sHelp)) {
      sHelp = !sHelp;
    }
  }

  // where the list stands
  if (loading && all.empty()) {
    note(tr("Loading the list from GameBanana..."));
  } else if (!error.empty() && stale) {
    char text[300];
    std::snprintf(text, sizeof(text), portTr("No connection: this is the list from %s."), date(listedAt).c_str());
    note(text, &kAmber);
  } else if (!error.empty()) {
    note(tr("No connection: the list can't be loaded now. Try again once you're online."), &kRed);
    if (button(portTrLabel("Try again##modbrowse"), true)) {
      startLoad(true);
    }
  }
  if (!sGetSaid.empty()) {
    note(sGetSaid, &kRed); // (the system didn't open the page: its address, to go by hand)
  }
  const std::vector<Entry> list = shown(all);
  const std::string key = std::to_string(generation) + "|" + sSearch + "|" + sCategory + "|" + kSorts[sSort];
  if (done && key != sShownKey) {
    sShownKey = key;
    std::printf("[modbrowse] showing %d of %d (search \"%s\", category \"%s\", sort %s)%s%s\n", int(list.size()),
                int(all.size()), sSearch, sCategory.c_str(), kSorts[sSort], list.empty() ? "" : ": first ",
                list.empty() ? "" : list[0].name.c_str());
    std::fflush(stdout);
  }
  if (!all.empty()) {
    char counts[120];
    std::snprintf(counts, sizeof(counts), portTr("%d of %d mods"), int(list.size()), int(all.size()));
    note(counts);
  }
  if (!list.empty() && sScroll.last >= sScroll.first && int(sScroll.tops.size()) == int(list.size()) && sScroll.max > 0.5f) {
    char where[120]; // (where the view is in the list: the scroll bar's thumb, in words)
    std::snprintf(where, sizeof(where), portTr("%d-%d of %d"), sScroll.first + 1, sScroll.last + 1, int(list.size()));
    note(where);
  }
  if (!all.empty() && list.empty()) {
    note(tr("No mod matches the search."));
  }
  if (side) {
    ImGui::PopStyleVar();
    ImGui::EndChild();
    ImGui::SameLine(0, 14.f * scale);
  }
  const ImVec2 room = ImGui::GetContentRegionAvail();
  drawList(list, room.x, side ? pageSize.y : room.y, compact);
  // (the tests: how much of the page the list has, and how many mods are wholly in view)
  static std::string sLayoutKey;
  char layout[200];
  std::snprintf(layout, sizeof(layout), "[modbrowse] layout %s: list %.0fx%.0f of a page %.0fx%.0f, %d rows wholly in view of %d",
                side ? "beside its filters" : "under its filters", sScroll.listMax.x - sScroll.listMin.x, sScroll.view,
                pageSize.x, pageSize.y, sScroll.last - sScroll.first + 1, int(list.size()));
  if (done && !list.empty() && sScroll.first == 0 && layout != sLayoutKey) {
    sLayoutKey = layout;
    std::printf("%s\n", layout);
    std::fflush(stdout);
  }
  scrollTest();
}

} // namespace modbrowse
