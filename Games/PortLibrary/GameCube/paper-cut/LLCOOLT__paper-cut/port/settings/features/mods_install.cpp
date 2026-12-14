// The mod manager's installs (port/settings/mod_manager.h): a file or folder
// the player dropped on the window or picked, copied into the mods folder on
// a worker thread, as what it is. Only the player's own files: nothing is
// downloaded. And the drop events, and safe mode's "the game got going".
#include "../mod_manager.h"

#include "port/detach.h"
#include "port/offscreen.h"
#include "port/mods.h"
#include "port/path_link.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h" // gPortLauncherShown
#include "../file_util.h"    // portfile::isLink
#include "../mods_formats.h" // disc-file mods
#include "../mods_images.h"  // disc patches and modded disc images
#include "../mods_archive.h" // .7z
#include "../mods_codes.h"   // cheat code lists, REL loader mods
#include "port/patch_apply.h" // PORT_DISC_*

#include <SDL3/SDL.h>
#include <dolphin/dvd.h> // (tests: a disc file read as the game reads it)

#ifdef __APPLE__
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#include "port/ios_pc.h" // portIosPickedDone
#endif
#endif
#ifdef __ANDROID__
#include "port/android_pc.h" // the file picker's content:// URIs
#endif

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

extern "C" void portSettingsOpenAt(const char* tab); // settings_ui.cpp: the page open on a tab
bool portSaveManagerTakesDrop(const char* path);       // save_manager.cpp
extern "C" int portPm64LinkIsRom(const char* path);   // pm64_link.cpp (port/include/port/pm64.h)

namespace {

std::mutex sLock;
std::deque<std::string> sQueue;       // waiting
modmgr::Progress sProgress;           // the one being installed
std::vector<modmgr::Result> sResults; // newest last
bool sWorker;                         // the thread runs
std::atomic<int> sFinished{0};        // installs done, not yet seen by poll()
std::atomic<unsigned> sFinishedKinds{0};
std::atomic<bool> sDragging{false};
std::atomic<uint64_t> sDroppedAt{0};

std::string userDir() { return portSettingsUserPath() != nullptr ? portSettingsUserPath() : "."; }
std::string modsDir() { return userDir() + "/mods"; }

std::string lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
  return s;
}

bool endsWith(const std::string& s, const char* suffix) {
  const std::string l = lower(s);
  const size_t n = std::strlen(suffix);
  return l.size() >= n && l.compare(l.size() - n, n, suffix) == 0;
}

std::string slashes(std::string s) {
  std::replace(s.begin(), s.end(), '\\', '/');
  while (s.size() > 1 && s.back() == '/') {
    s.pop_back();
  }
  return s;
}

// a path's last part; an Android content URI's name as the file manager shows it (the URI itself
// often holds none: ".../document/msf%3A1234"), else what follows its last / or %2F
std::string baseName(const std::string& path) {
  std::string p = slashes(path);
#ifdef __ANDROID__
  char shown[512];
  if (PORT_ANDROID_IS_CONTENT_URI(path.c_str()) && portAndroidContentInfo(path.c_str(), shown, sizeof(shown), nullptr) &&
      shown[0] != '\0') {
    p = shown;
  }
#endif
  size_t cut = p.find_last_of('/');
  const size_t enc = lower(p).rfind("%2f");
  if (enc != std::string::npos && (cut == std::string::npos || enc > cut)) {
    cut = enc + 2;
  }
  std::string name = cut == std::string::npos ? p : p.substr(cut + 1);
  // what no file name may hold
  for (char& c : name) {
    if (std::strchr("<>:\"/\\|?*", c) != nullptr || static_cast<unsigned char>(c) < 32) {
      c = '_';
    }
  }
  return name.empty() ? std::string("mod") : name;
}

std::string stem(const std::string& name) {
  const size_t dot = name.rfind('.');
  return dot == std::string::npos || dot == 0 ? name : name.substr(0, dot);
}

bool isDir(const std::string& path) {
  SDL_PathInfo info;
  return SDL_GetPathInfo(path.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY;
}

bool exists(const std::string& path) { return SDL_GetPathInfo(path.c_str(), nullptr); }

std::vector<std::string> listDir(const std::string& dir) {
  std::vector<std::string> names;
  SDL_EnumerateDirectory(
      dir.c_str(),
      [](void* user, const char*, const char* name) -> SDL_EnumerationResult {
        static_cast<std::vector<std::string>*>(user)->emplace_back(name);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  std::sort(names.begin(), names.end());
  return names;
}

// a Dolphin texture pack's file name (tex1_...png or .dds)
bool textureName(const std::string& name) {
  const std::string l = lower(baseName(name));
  return l.rfind("tex1_", 0) == 0 && (endsWith(l, ".png") || endsWith(l, ".dds"));
}

// --- character packs (port/include/port/char_pack.h): character.txt, no mod.json ---

// a character.txt's key= (id, name; else ""), from its text
std::string charPackField(const std::string& text, const std::string& key) {
  for (size_t at = 0; at < text.size();) {
    size_t eol = text.find('\n', at);
    eol = eol == std::string::npos ? text.size() : eol;
    std::string line = text.substr(at, eol - at);
    at = eol + 1;
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
      line.pop_back();
    }
    if (line.rfind(key + "=", 0) == 0) {
      return line.substr(key.size() + 1);
    }
  }
  return {};
}

// A character pack's folder or zip (zip: a .zip/.ttydmod read in place): its character.txt's text, at the top
// (where the game reads it); *prefix (a zip only) the one folder it is in when not at the top ("Pack/"). false:
// not a character pack.
bool charPackText(const std::string& path, bool zip, std::string& text, std::string* prefix = nullptr) {
  if (!zip) {
    text = portfile::readFile(path + "/character.txt");
    return exists(path + "/character.txt");
  }
  std::vector<uint8_t> bytes;
  if (portModsReadZip(path, "character.txt", bytes)) {
    text.assign(bytes.begin(), bytes.end());
    return true;
  }
  std::vector<std::pair<std::string, uint32_t>> files;
  std::string why;
  if (prefix == nullptr || !portModsZipList(path, files, why)) {
    return false;
  }
  for (const auto& [file, size] : files) {
    const size_t slash = file.find('/');
    if (slash != std::string::npos && file.substr(slash + 1) == "character.txt" &&
        portModsReadZip(path, file, bytes)) {
      text.assign(bytes.begin(), bytes.end());
      *prefix = file.substr(0, slash + 1);
      return true;
    }
  }
  return false;
}

std::string jsonText(const std::string& s) {
  std::string out;
  for (char c : s) {
    if (c == '"' || c == '\\') {
      out += '\\';
    }
    out += static_cast<unsigned char>(c) < 32 ? ' ' : c;
  }
  return out;
}

std::string slug(const std::string& name) {
  std::string out;
  for (char c : lower(name)) {
    out += std::isalnum(static_cast<unsigned char>(c)) ? c : '-';
  }
  return out;
}

std::string format(const char* english, ...) {
  char text[600];
  va_list args;
  va_start(args, english);
  std::vsnprintf(text, sizeof(text), portTr(english), args);
  va_end(args);
  return text;
}

void report(bool ok, const std::string& text, unsigned kinds = 0) {
  std::printf("[mods] install %s: %s\n", ok ? "done" : "failed", text.c_str()); // (the testpass rows read it)
  std::fflush(stdout);
  std::lock_guard lock(sLock);
  sResults.push_back({ok, text, SDL_GetTicks()});
  if (sResults.size() > 8) {
    sResults.erase(sResults.begin());
  }
  if (ok) {
    sFinishedKinds |= kinds;
    sFinished++;
  }
}

void setProgress(uint64_t done, uint64_t total) {
  std::lock_guard lock(sLock);
  sProgress.done = done;
  if (total != 0) {
    sProgress.total = total;
  }
}

// --- copying, with progress ---

// (links and junctions inside a dropped folder are left out, not followed: one to a parent
// folder would recurse until the stack or the disk gave out; and no deeper than kMaxTreeDepth)
uint64_t treeSize(const std::string& dir, int depth = 0) {
  uint64_t size = 0;
  if (depth > portfile::kMaxTreeDepth) {
    return size;
  }
  for (const std::string& name : listDir(dir)) {
    const std::string path = dir + "/" + name;
    SDL_PathInfo info; // (a folder's entry, not a picked path: testpass.py lint)
    if (!portfile::isLink(path) && SDL_GetPathInfo(path.c_str(), &info)) {
      size += info.type == SDL_PATHTYPE_DIRECTORY ? treeSize(path, depth + 1) : info.size;
    }
  }
  return size;
}

bool copyFile(const std::string& from, const std::string& to, uint64_t& done, std::string& why) {
  SDL_IOStream* in = SDL_IOFromFile(from.c_str(), "rb");
  if (in == nullptr) {
    why = format("can't read %s: %s", baseName(from).c_str(), SDL_GetError());
    return false;
  }
  SDL_IOStream* out = SDL_IOFromFile(to.c_str(), "wb");
  if (out == nullptr) {
    why = format("can't write %s: %s", to.c_str(), SDL_GetError());
    SDL_CloseIO(in);
    return false;
  }
  std::vector<uint8_t> buf(1 << 20);
  bool ok = true;
  for (;;) {
    const size_t n = SDL_ReadIO(in, buf.data(), buf.size());
    if (n == 0) {
      ok = SDL_GetIOStatus(in) == SDL_IO_STATUS_EOF;
      break;
    }
    if (SDL_WriteIO(out, buf.data(), n) != n) {
      ok = false;
      break;
    }
    done += n;
    setProgress(done, 0);
  }
  ok = SDL_CloseIO(out) && ok;
  SDL_CloseIO(in);
  if (!ok) {
    why = format("can't copy %s: %s", baseName(from).c_str(), SDL_GetError());
    SDL_RemovePath(to.c_str());
  }
  return ok;
}

bool copyTree(const std::string& from, const std::string& to, uint64_t& done, std::string& why, int depth = 0) {
  if (depth > portfile::kMaxTreeDepth) {
    why = format("%s has folders too deep inside it", baseName(from).c_str());
    return false;
  }
  if (!SDL_CreateDirectory(to.c_str())) {
    why = format("can't make the folder %s: %s", to.c_str(), SDL_GetError());
    return false;
  }
  for (const std::string& name : listDir(from)) {
    const std::string a = from + "/" + name, b = to + "/" + name;
    if (portfile::isLink(a)) {
      continue; // (a link or junction: left out, never followed)
    }
    if (isDir(a) ? !copyTree(a, b, done, why, depth + 1) : !copyFile(a, b, done, why)) {
      return false;
    }
  }
  return true;
}

// (a link or junction inside is removed itself, never emptied through: what it points to stays)
bool removeTree(const std::string& path) {
  if (isDir(path) && !portfile::isLink(path)) {
    for (const std::string& name : listDir(path)) {
      removeTree(path + "/" + name);
    }
  }
  return SDL_RemovePath(path.c_str());
}

// --- where things go ---

// A name in dir that isn't taken: name, else "stem (2).ext"...
std::string freeName(const std::string& dir, const std::string& name, bool file) {
  if (!exists(dir + "/" + name)) {
    return name;
  }
  const size_t dot = file ? name.rfind('.') : std::string::npos;
  const std::string base = dot == std::string::npos ? name : name.substr(0, dot);
  const std::string ext = dot == std::string::npos ? std::string() : name.substr(dot);
  for (int n = 2;; n++) {
    const std::string next = base + " (" + std::to_string(n) + ")" + ext;
    if (!exists(dir + "/" + next)) {
      return next;
    }
  }
}

// The installed mod (folder or file in the mods folder) with this id, or "".
std::string installedWithId(const std::string& id, std::string* version) {
  const std::string dir = modsDir();
  for (const std::string& name : listDir(dir)) {
    const std::string path = dir + "/" + name;
    const bool zip = endsWith(name, ".ttydmod") || endsWith(name, ".zip");
    if (!zip && !isDir(path)) {
      continue;
    }
    const PortModProbe probe = portModsProbe(path, zip);
    if ((probe.mod && probe.id == id) || (probe.pack && !id.empty() && id == "pack:" + name)) {
      if (version != nullptr) {
        *version = probe.version;
      }
      return path;
    }
    std::string text;
    if (!probe.mod && !probe.pack && id.rfind("charpack:", 0) == 0 && charPackText(path, zip, text) &&
        "charpack:" + charPackField(text, "id") == id) {
      return path; // (a character pack of the same id)
    }
  }
  return {};
}

// An installed one being replaced: out of the mods folder into mods_old (kept, not deleted).
// the installed one moved to mods_old (*where: where it went)
bool retire(const std::string& path, std::string& why, std::string* where = nullptr) {
  const std::string old = userDir() + "/mods_old";
  SDL_CreateDirectory(old.c_str());
  const std::string to = old + "/" + freeName(old, baseName(path), !isDir(path));
  if (!SDL_RenamePath(path.c_str(), to.c_str())) {
    why = format("the one installed can't be moved aside (is it in use?): %s", SDL_GetError());
    return false;
  }
  if (where != nullptr) {
    *where = to;
  }
  return true;
}

// The staged copy (in mods_incoming) put in the mods folder as name; one with
// the same id first moved aside. The result's line.
// note: a sentence after the line (what it was made into)
void place(const std::string& staged, std::string name, const std::string& id, const std::string& shown,
           const std::string& version, unsigned kinds, const std::string& note = {}) {
  const std::string dir = modsDir();
  SDL_CreateDirectory(dir.c_str());
  std::string why, oldVersion;
  const std::string old = id.empty() ? std::string() : installedWithId(id, &oldVersion);
  std::string retired;
  if (!old.empty()) {
    if (!retire(old, why, &retired)) {
      removeTree(staged);
      report(false, format("%s: %s", shown.c_str(), why.c_str()));
      return;
    }
  }
  name = freeName(dir, name, !isDir(staged));
  if (!SDL_RenamePath(staged.c_str(), (dir + "/" + name).c_str())) {
    const std::string error = SDL_GetError();
    // the one installed put back where it was (it stays in the list as it was)
    const bool back = retired.empty() || SDL_RenamePath(retired.c_str(), old.c_str());
    report(false, format("%s: can't be put in the mods folder: %s%s", shown.c_str(), error.c_str(),
                         back ? "" : " (the one installed is in mods_old)"));
    removeTree(staged);
    return;
  }
  const std::string label = version.empty() ? shown : shown + " " + version;
  const std::string after = note.empty() ? std::string() : " " + note;
  if (old.empty()) {
    report(true, format("Installed %s.", label.c_str()) + after, kinds);
  } else if (!oldVersion.empty() && oldVersion != version) {
    report(true,
           format("Updated %s from %s to %s (the old one is in mods_old).", shown.c_str(), oldVersion.c_str(),
                  version.c_str()) +
               after,
           kinds);
  } else {
    report(true, format("Replaced %s (the old one is in mods_old).", label.c_str()) + after, kinds);
  }
}

// A character pack (staged: its folder or zip, text: its character.txt) put in the mods folder as name; one with
// its id replaced. The game reads the packs at its start: the line says to restart, then pick it.
void placeCharPack(const std::string& staged, const std::string& name, const std::string& text) {
  const std::string id = charPackField(text, "id");
  const std::string shown = charPackField(text, "name");
  place(staged, name, id.empty() ? std::string() : "charpack:" + id,
        !shown.empty() ? shown : isDir(staged) ? name : stem(name), charPackField(text, "version"), 0,
        portTr("A character pack: restart Paper Cut, then choose it in Games and mods > Use a character pack."));
}

std::string staging() {
  const std::string dir = userDir() + "/mods_incoming";
  SDL_CreateDirectory(dir.c_str());
  return dir;
}

// A folder made into a mod around its files: mod.json and what goes in sub
// (games: the versions it's for; left out, every one)
// What a GameCube code mod's import made of a mod (mod.json "applies", read for its card): its data changes and
// code tweaks that came across, and the changes that don't run
struct Applies {
  int data = 0, tweaks = 0, left = 0;
  bool code = false; // (it had code files to import)
};

bool writeManifest(const std::string& dir, const std::string& id, const std::string& name,
                   const std::string& description, const std::vector<std::string>& games = {},
                   const Applies* applies = nullptr) {
  std::string json = "{\n  \"id\": \"" + jsonText(id) + "\",\n  \"name\": \"" + jsonText(name) +
                     "\",\n  \"description\": \"" + jsonText(description) + "\"";
  if (applies != nullptr) {
    json += ",\n  \"applies\": {\"data\": " + std::to_string(applies->data) + ", \"tweaks\": " +
            std::to_string(applies->tweaks) + ", \"left\": " + std::to_string(applies->left) + "}";
  }
  if (!games.empty()) {
    json += ",\n  \"games\": [";
    for (size_t i = 0; i < games.size(); i++) {
      json += std::string(i == 0 ? "\"" : ", \"") + jsonText(games[i]) + "\"";
    }
    json += "]";
  }
  json += "\n}\n";
  return portfile::writeAll(dir + "/mod.json", json); // (whole or not at all: never a cut-short mod.json)
}

// A code import's words for the install's note: what applies, what doesn't
std::string appliesNote(int data, int tweaks, int left) {
  std::string note = data + tweaks > 0 ? format("From its code files: %d data changes and %d code tweaks apply.",
                                                data, tweaks)
                                       : format("Nothing in its code files can apply in Paper Cut.");
  if (left > 0) {
    note += " " + format("%d changes don't run in Paper Cut: not_imported.txt in the mod's folder lists each one.",
                         left);
  }
  return note;
}

// and for its mod.json description
std::string appliesDescription(int data, int tweaks, int left) {
  return left > 0 ? format("From its code files: %d data changes and %d code tweaks apply; %d changes don't run "
                           "(not_imported.txt).",
                           data, tweaks, left)
                  : format("From its code files: %d data changes and %d code tweaks apply.", data, tweaks);
}

bool hasTextures(const std::string& dir, int depth = 0) {
  for (const std::string& name : listDir(dir)) {
    const std::string path = dir + "/" + name;
    if (portfile::isLink(path)) {
      continue; // (never walked through, as treeSize/copyTree/removeTree don't: a junction to a drive root)
    }
    if (isDir(path) ? depth < 6 && hasTextures(path, depth + 1) : textureName(name)) {
      return true;
    }
  }
  return false;
}

void installPath(const std::string& path, int depth);

// --- disc-file mods (port/settings/mods_formats.h) ---

// a dropped folder's mod name: its own, or (root/, files/ or DATA/ dropped themselves) the folder holding it's
std::string folderModName(const std::string& path) {
  const std::string name = baseName(path);
  const std::string l = lower(name);
  if (l == "root" || l == "files" || l == "data") {
    const std::string p = slashes(path);
    const size_t cut = p.find_last_of('/');
    if (cut != std::string::npos && cut > 0) {
      const std::string parent = baseName(p.substr(0, cut));
      if (!parent.empty() && parent.find_first_not_of('_') != std::string::npos) {
        return parent;
      }
    }
  }
  return name;
}

modfmt::FileList asFileList(const std::vector<std::pair<std::string, uint32_t>>& files) {
  modfmt::FileList out;
  out.reserve(files.size());
  for (const auto& [path, size] : files) {
    out.emplace_back(path, size);
  }
  return out;
}

// A disc file the game reads once, when it starts, and keeps (a mod's copy of it shows after a restart): Mario's
// models, the partners' field models and the main text (port/include/port/mods.h). path: the disc's.
bool readAtStart(const std::string& path) { return portModsReadAtStart(path.c_str()) != 0; }

// how many of a staged mod's overlay files (overlay: its folder) the game reads only at its start; rel: below it
int readAtStartCount(const std::string& overlay, const std::string& rel = {}, int depth = 0) {
  int n = 0;
  for (const std::string& name : listDir(rel.empty() ? overlay : overlay + "/" + rel)) {
    const std::string sub = rel.empty() ? name : rel + "/" + name;
    if (portfile::isLink(overlay + "/" + sub)) {
      continue;
    }
    if (isDir(overlay + "/" + sub)) {
      n += depth < portfile::kMaxTreeDepth ? readAtStartCount(overlay, sub, depth + 1) : 0;
    } else if (readAtStart(sub)) {
      n++;
    }
  }
  return n;
}

// the install line's sentence for a staged mod some of whose files show only after a restart, else ""
std::string restartNote(const std::string& staged) {
  return readAtStartCount(staged + "/overlay") > 0
             ? " " + format("Some of its files (a model of Mario's or a partner's, or the game's main text) are read "
                            "when the game starts: they show after a restart.")
             : std::string();
}

// One tree's files (from the folder from: a dropped one, or a zip unpacked) copied to where the disc has them, in
// a staged mod's overlay/; its mod.json written. false and why if a copy failed.
bool stageDiscTree(const std::string& from, const modfmt::DiscTree& tree, const std::string& staged,
                   const std::string& id, const std::string& name, const std::string& description, uint64_t& done,
                   std::string& why, Applies* applies) {
  if (!SDL_CreateDirectory(staged.c_str())) {
    why = format("can't make the folder %s: %s", staged.c_str(), SDL_GetError());
    return false;
  }
  // its code: the RELs, main.dol and Riivolution's memory patches, imported (never kept: Paper Cut doesn't run them)
  PortCodeImportInput in;
  const std::string game = tree.games.empty() ? std::string(PORT_GAME_ID) : tree.games[0];
  int unread = 0;
  for (const auto& [src, disc] : tree.map) {
    const std::string l = lower(disc);
    if (l.size() > 8 && l.rfind("rel/", 0) == 0 && l.find('/', 4) == std::string::npos &&
        l.compare(l.size() - 4, 4, ".rel") == 0) {
      PortCodeImportInput::Rel rel;
      rel.area = l.substr(4, l.size() - 8);
      const std::string bytes = portfile::readFile(from + "/" + src);
      rel.modded.assign(bytes.begin(), bytes.end());
      if (modimg::releaseFile(userDir(), game, "/" + disc, rel.release)) {
        in.rels.push_back(std::move(rel));
      } else {
        unread++;
      }
    }
  }
  // main.dol beside the tree's files (Dolphin's sys/main.dol, GC Rebuilder's &&SystemData/Start.dol)
  std::string top = tree.prefix;
  if (top.size() >= 6 && lower(top.substr(top.size() - 6)) == "files/") {
    top.resize(top.size() - 6);
  }
  for (const char* dol : {"sys/main.dol", "&&SystemData/Start.dol", "&&systemdata/start.dol"}) {
    const std::string path = from + "/" + top + dol;
    if (in.moddedDol.empty() && exists(path)) {
      const std::string bytes = portfile::readFile(path);
      in.moddedDol.assign(bytes.begin(), bytes.end());
    }
  }
  if (tree.memoryPatches != 0 && !tree.riivolution.empty()) {
    in.writes = portCodeImportRiivolution(portfile::readFile(from + "/" + tree.riivolution));
  }
  if (!in.moddedDol.empty() || !in.writes.empty()) {
    if (!modimg::releaseFile(userDir(), game, "/main.dol", in.dol)) {
      in.dol.clear();
    }
  }
  if (!in.rels.empty() || !in.moddedDol.empty() || !in.writes.empty() || unread > 0) {
    modimg::Overlay o;
    if (!modimg::importCode(in, staged, o)) {
      why = o.why;
      return false;
    }
    if (unread > 0) {
      o.left += unread;
      o.notImported.push_back(std::to_string(unread) + " of its areas' code files couldn't be matched: your disc's "
                                                       "own copies of them couldn't be read.");
      std::string text = "What this mod changes that doesn't apply in Paper Cut:\n\n";
      for (const std::string& line : o.notImported) {
        text += (line.rfind("  ", 0) == 0 ? "  " : "- ") + line + "\n";
      }
      portfile::writeAll(staged + "/not_imported.txt", text.data(), text.size());
    }
    if (applies != nullptr) {
      *applies = Applies{o.data, o.tweaks, o.left};
      applies->code = true;
    }
  }
  for (const auto& [src, disc] : tree.map) {
    if (lower(disc).rfind("rel/", 0) == 0 && lower(disc).size() > 4 &&
        lower(disc).compare(lower(disc).size() - 4, 4, ".rel") == 0) {
      continue; // (imported above)
    }
    const std::string to = staged + "/overlay/" + disc;
    SDL_CreateDirectory(to.substr(0, to.find_last_of('/')).c_str()); // (SDL makes the folders above it too)
    if (!copyFile(from + "/" + src, to, done, why)) {
      return false;
    }
  }
  const bool code = in.rels.size() + unread > 0 || !in.moddedDol.empty() || !in.writes.empty();
  if (!writeManifest(staged, id, name,
                     code && applies != nullptr ? description + " " + appliesDescription(applies->data, applies->tweaks,
                                                                                          applies->left)
                                                : description,
                     tree.games, code ? applies : nullptr)) {
    why = format("can't write mod.json: %s", SDL_GetError());
    return false;
  }
  return true;
}

// mods.txt: these ids named, turned off, if it doesn't name them yet (a mod it doesn't name goes after the ones it
// does, turned on: so an option comes before its main mod, and wins over it once turned on)
void listOff(const std::vector<std::string>& ids) {
  const std::string path = modsDir() + "/mods.txt";
  std::string text = portfile::readFile(path);
  bool changed = false;
  for (const std::string& id : ids) {
    if (text.find("\n" + id + "\n") == std::string::npos && text.find("\n-" + id + "\n") == std::string::npos &&
        text.rfind(id + "\n", 0) != 0 && text.rfind("-" + id + "\n", 0) != 0) {
      if (!text.empty() && text.back() != '\n') {
        text += '\n';
      }
      text += "-" + id + "\n";
      changed = true;
    }
  }
  if (changed) {
    portfile::writeAll(path, text.data(), text.size());
  }
}

// An extracted disc's tree (from: its folder) made a disc-file mod named shown, and each option beside it a mod of
// its own, off; the lines say what they became.
void installDiscTree(const std::string& from, const std::string& shown, const modfmt::DiscTree& tree) {
  setProgress(0, treeSize(from));
  uint64_t done = 0;
  std::string why;
  const std::string id = "local.disc." + slug(shown);
  // the options first: each named in mods.txt, off, before the main mod is read in
  std::vector<std::string> optionIds;
  for (const modfmt::DiscTree& option : tree.options) {
    optionIds.push_back(id + "." + slug(option.label));
  }
  listOff(optionIds);
  for (size_t i = 0; i < tree.options.size(); i++) {
    const modfmt::DiscTree& option = tree.options[i];
    const std::string name = shown + " (" + option.label + ")";
    const std::string staged = staging() + "/" + freeName(staging(), name, false);
    const std::string description =
        format("An option of %s: off at first; turned on, its files win over %s's.", shown.c_str(), shown.c_str()) +
        " " + modfmt::discTreeDescription(option);
    Applies optionApplies;
    if (!stageDiscTree(from, option, staged, optionIds[i], name, description, done, why, &optionApplies)) {
      removeTree(staged);
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      continue;
    }
    place(staged, name, optionIds[i], name, "", PORT_MOD_KIND_FILES,
          format("An option of %s, off: turn it on in the list to use it.", shown.c_str()));
  }
  const std::string staged = staging() + "/" + freeName(staging(), shown, false);
  Applies applies;
  if (!stageDiscTree(from, tree, staged, id, shown, modfmt::discTreeDescription(tree), done, why, &applies)) {
    removeTree(staged);
    report(false, format("%s: %s", shown.c_str(), why.c_str()));
    return;
  }
  std::string note = format("Installed as a disc-file mod (%d files).", tree.files);
  if (!tree.unknown.empty()) {
    note += " " + format("%d of them aren't on your disc: they're added, and listed in its details.",
                         static_cast<int>(tree.unknown.size()));
  }
  if (!tree.options.empty()) {
    note += " " + format("Options beside it, in the list and off: %d.", static_cast<int>(tree.options.size()));
  }
  if (applies.code) {
    note += " " + appliesNote(applies.data, applies.tweaks, applies.left);
  } else if (tree.memoryPatches < 0) {
    note += " " + format("Its Riivolution XML's memory patches aren't applied, only its files.");
  }
  note += restartNote(staged);
  place(staged, shown, id, shown, "", PORT_MOD_KIND_FILES | (applies.data + applies.tweaks > 0 ? PORT_MOD_KIND_DATA : 0), note);
}

// A Riivolution pack's XML read (readXml: its text by its path in the list) and its patches mapped, over the tree
// found by its folders; the tree as found (its memory patches unknown: -1) when the XML maps no file.
modfmt::DiscTree withRiivolution(modfmt::DiscTree tree, const modfmt::FileList& list, const modfmt::DiscIndex& disc,
                                 const std::function<std::string(const std::string&)>& readXml) {
  if (tree.riivolution.empty()) {
    return tree;
  }
  modfmt::DiscTree riivo = modfmt::detectRiivolution(list, tree.riivolution, readXml(tree.riivolution), disc);
  if (riivo.found) {
    return riivo;
  }
  tree.memoryPatches = -1;
  return tree;
}

// a folder holding an extracted disc's files: installed as a disc-file mod; false if it isn't one
bool installDiscTreeFolder(const std::string& path) {
  const modfmt::FileList list = modfmt::listFolder(path);
  const modfmt::DiscIndex disc = modfmt::readDiscIndex(userDir());
  modfmt::DiscTree tree = modfmt::detectDiscTree(list, disc);
  if (!tree.found) {
    return false;
  }
  tree = withRiivolution(std::move(tree), list, disc,
                         [&path](const std::string& xml) { return portfile::readFile(path + "/" + xml); });
  installDiscTree(path, folderModName(path), tree);
  return true;
}

// A patch for the player's disc image (patch: true; xdelta, BPS, IPS, PPF: TTYD+ and the like) or a modded plain
// disc image (path: where it is, read in place, never copied or kept) made a disc-file mod of only the files it
// changes, compared with the player's own disc; name: as dropped.
void installWholeDisc(const std::string& path, const std::string& name, bool patch) {
  const std::string shown = stem(name);
  const std::string staged = staging() + "/" + freeName(staging(), shown, false);
  const modimg::Progress step = [](uint64_t done, uint64_t total) { setProgress(done, total); };
  const modimg::Overlay o = patch ? modimg::fromPatch(path, userDir(), staging(), staged, step)
                                  : modimg::fromImage(path, userDir(), staged, step);
  if (!o.ok) {
    removeTree(staged);
    const bool same = !patch && o.files == 0 && o.code == 0 && o.system == 0 && o.removed == 0 && !o.disc.empty();
    report(false, format("%s: %s", name.c_str(),
                         same ? portTr("It's the same as your disc image, not a mod: a disc to play goes on the "
                                       "Play tab.")
                              : o.why.c_str()));
    return;
  }
  const std::string id = "local.disc." + slug(shown);
  std::string description =
      patch ? format("Made from the disc patch %s: the %d disc files it changes on your disc.", name.c_str(), o.files)
            : format("Made from the modded disc image %s: the %d disc files it changes from your disc.", name.c_str(),
                     o.files);
  const bool code = o.code > 0 || (o.system & PORT_DISC_DOL) != 0;
  if (code) {
    description += " " + appliesDescription(o.data, o.tweaks, o.left);
  }
  const Applies applies{o.data, o.tweaks, o.left};
  writeManifest(staged, id, shown, description, {o.gameId}, code ? &applies : nullptr);
  std::string note = format("Installed as a disc-file mod (%d files).", o.files);
  if (code) {
    note += " " + appliesNote(o.data, o.tweaks, o.left);
  } else if (!o.notImported.empty()) {
    note += " " + format("What couldn't be imported is listed in not_imported.txt in the mod's folder.");
  }
  if (o.removed > 0) {
    note += " " + format("Files it removes stay as your disc has them: %d.", o.removed);
  }
  note += " " + (patch ? format("The patched disc image isn't kept.")
                       : format("The disc image itself isn't kept or needed: it can be deleted."));
  note += restartNote(staged);
  std::printf("[mods] whole disc %s: %d files, %d code, %d removed, system %u, %d data, from %s (%s)\n", name.c_str(),
              o.files, o.code, o.removed, o.system, o.data, o.disc.c_str(), o.gameId.c_str());
  for (const std::string& line : o.notImported) {
    std::printf("[mods] whole disc %s: not imported: %s\n", name.c_str(), line.c_str());
  }
  std::fflush(stdout);
  place(staged, shown, id, shown, "", PORT_MOD_KIND_FILES | (o.data + o.tweaks > 0 ? PORT_MOD_KIND_DATA : 0), note);
}

// a folder: a mod, a language pack, a folder of mods, or a texture pack
void installFolder(const std::string& path, int depth) {
  const std::string name = baseName(path);
  const PortModProbe probe = portModsProbe(path, false);
  uint64_t done = 0;
  std::string why;
  if (probe.mod || probe.pack) {
    if (!probe.error.empty()) {
      report(false, format("%s: %s", name.c_str(), probe.error.c_str()));
      return;
    }
    setProgress(0, treeSize(path));
    const std::string staged = staging() + "/" + freeName(staging(), name, false);
    if (!copyTree(path, staged, done, why)) {
      removeTree(staged);
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      return;
    }
    const std::string note = restartNote(staged);
    place(staged, name, probe.mod ? probe.id : "pack:" + name, probe.name.empty() ? name : probe.name, probe.version,
          probe.pack ? PORT_MOD_KIND_LANG : 0, note.empty() ? note : note.substr(1));
    return;
  }
  std::string packDir = path;
  if (const std::vector<std::string> in = listDir(path); in.size() == 1 && exists(path + "/" + in[0] + "/character.txt")) {
    packDir = path + "/" + in[0]; // (the one folder an archive's pack is in)
  }
  if (std::string text; charPackText(packDir, false, text)) {
    // a character pack: its folder as it is (the game reads character packs from the mods folder at its start)
    setProgress(0, treeSize(packDir));
    const std::string staged = staging() + "/" + freeName(staging(), name, false);
    if (!copyTree(packDir, staged, done, why)) {
      removeTree(staged);
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      return;
    }
    placeCharPack(staged, name, text);
    return;
  }
  // a folder of mods: each one in it
  bool any = false;
  if (depth == 0) {
    for (const std::string& entry : listDir(path)) {
      const std::string sub = path + "/" + entry;
      const bool zip = endsWith(entry, ".ttydmod") || endsWith(entry, ".zip");
      if (zip || (isDir(sub) && (exists(sub + "/mod.json") || exists(sub + "/lang/pack.txt")))) {
        any = true;
        installPath(sub, depth + 1);
      }
    }
  }
  if (any) {
    return;
  }
  if (hasTextures(path)) {
    // a Dolphin texture pack's folder: a mod of its own, so it can be turned off and ordered
    setProgress(0, treeSize(path));
    const std::string staged = staging() + "/" + freeName(staging(), name, false);
    if (!SDL_CreateDirectory(staged.c_str()) || !copyTree(path, staged + "/textures", done, why)) {
      removeTree(staged);
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      return;
    }
    writeManifest(staged, "local.textures." + slug(name), name, "A texture pack.");
    place(staged, name, "local.textures." + slug(name), name, "", PORT_MOD_KIND_TEXTURES);
    return;
  }
  if (installDiscTreeFolder(path)) {
    return; // (an extracted disc's files: a mod made for Dolphin)
  }
  report(false, format("%s: no mod here (no mod.json, language pack, texture pack or disc files).", name.c_str()));
}

// A .7z or .rar (path: where it is, read in place): unpacked into mods_incoming, then installed as that folder would be
// (a mod, a folder of mods, a texture pack, an extracted disc's files), the unpacked copy deleted after.
void installArchive(const std::string& path, const std::string& name, int depth) {
  const std::string unpacked = staging() + "/" + freeName(staging(), stem(name), false);
  uint64_t size = 0;
  setProgress(0, portfile::pickedInfo(path, &size) ? size : 0);
  std::string why;
  if (!modarc::extract(path, unpacked, [](uint64_t done) {
        setProgress(done, 0);
        return true;
      }, why)) {
    removeTree(unpacked);
    report(false, format("%s: %s", name.c_str(), why.c_str()));
    return;
  }
  installFolder(unpacked, depth);
  removeTree(unpacked);
}

// The settings a code list turned on, set on the main thread (poll()), not the install's
std::vector<std::pair<std::string, std::string>> sSettingsToSet;

// A cheat code list (Dolphin's .ini, a Gecko .txt, a .gct): its known codes made what Paper Cut has (a Lua mod, a
// setting turned on, a pointer to its feature), the rest said plainly. false: not a code list.
bool installCodes(const std::string& staged, const std::string& name) {
  const modcode::CodeFile codes = modcode::readCodes(name, portfile::readFile(staged));
  if (!codes.codes) {
    return false;
  }
  if (codes.compiled) {
    report(false, format("%s: compiled codes (a .gct) have no names, so Paper Cut can't tell which they are: add "
                         "the codes' .txt or Dolphin's .ini instead.",
                         name.c_str()));
    return true;
  }
  const std::string lua = modcode::luaFor(codes);
  std::vector<std::string> made, set, own, unknown;
  for (const modcode::Code& c : codes.list) {
    if (c.known == nullptr) {
      unknown.push_back(c.name);
      continue;
    }
    const std::string what = portTr(c.known->what);
    std::vector<std::string>& into = c.known->kind == modcode::kLua      ? made
                                     : c.known->kind == modcode::kSetting ? set
                                                                          : own;
    const std::string line =
        c.known->kind == modcode::kLua ? what : what + " (" + std::string(portTr(c.known->where)) + ")";
    if (std::find(into.begin(), into.end(), line) == into.end()) {
      into.push_back(line);
    }
    if (c.known->kind == modcode::kSetting) {
      std::lock_guard lock(sLock);
      sSettingsToSet.emplace_back(c.known->key, c.known->value);
    }
  }
  const auto join = [](const std::vector<std::string>& v) {
    std::string s;
    for (size_t i = 0; i < v.size() && i < 6; i++) {
      s += (i == 0 ? "" : "; ") + v[i];
    }
    return v.size() > 6 ? s + "; ..." : s;
  };
  std::string note;
  if (!set.empty()) {
    note += " " + format("Turned on: %s.", join(set).c_str());
  }
  if (!own.empty()) {
    note += " " + format("Paper Cut has its own for: %s.", join(own).c_str());
  }
  if (!unknown.empty()) {
    note += " " + format("Not known to Paper Cut, %d: %s. Codes change the GameCube game's code, which Paper Cut "
                         "doesn't run; those need a Paper Cut version (a Lua mod).",
                         static_cast<int>(unknown.size()), join(unknown).c_str());
  }
  std::printf("[mods] codes %s: %d codes, %d Lua, %d settings, %d own, %d unknown\n", name.c_str(),
              static_cast<int>(codes.list.size()), static_cast<int>(made.size()), static_cast<int>(set.size()),
              static_cast<int>(own.size()), static_cast<int>(unknown.size()));
  std::fflush(stdout);
  // the codes Paper Cut doesn't know that write the game's memory: matched like a code mod (port/mods/code_import.cpp)
  PortCodeImportInput in;
  for (const modcode::Code& c : codes.list) {
    if (c.known == nullptr && !c.lines.empty()) {
      int other = 0;
      for (PortCodeImportInput::Write& w : portCodeImportGecko(c.lines, &other)) {
        in.writes.push_back(std::move(w));
      }
      in.otherCodes += other;
    }
  }
  const bool writes = !in.writes.empty() && modimg::releaseFile(userDir(), PORT_GAME_ID, "/main.dol", in.dol);
  if (lua.empty() && !writes) {
    const bool any = !set.empty() || !own.empty();
    report(any, format("%s: a cheat code list.", name.c_str()) + note, 0);
    return true;
  }
  const std::string shown = format("Codes from %s", stem(name).c_str());
  const std::string id = "local.codes." + slug(stem(name));
  const std::string dir = staging() + "/" + freeName(staging(), shown, false);
  if (!SDL_CreateDirectory(dir.c_str()) ||
      (!lua.empty() && (!SDL_CreateDirectory((dir + "/lua").c_str()) ||
                        !portfile::writeAll(dir + "/lua/main.lua", lua.data(), lua.size())))) {
    removeTree(dir);
    report(false, format("%s: can't make the folder %s: %s", name.c_str(), dir.c_str(), SDL_GetError()));
    return true;
  }
  modimg::Overlay o;
  if (writes && !modimg::importCode(in, dir, o)) {
    removeTree(dir);
    report(false, format("%s: %s", name.c_str(), o.why.c_str()));
    return true;
  }
  const Applies applies{o.data, o.tweaks, o.left, true};
  std::string description =
      lua.empty() ? format("Made from the cheat code list %s.", name.c_str())
                  : format("Made from the cheat code list %s: the codes Paper Cut knows, done in Lua: %s.",
                           name.c_str(), join(made).c_str());
  if (writes) {
    description += " " + appliesDescription(o.data, o.tweaks, o.left);
  }
  writeManifest(dir, id, shown, description, {}, writes ? &applies : nullptr);
  std::string said = lua.empty() ? std::string() : format("Made a Lua mod for: %s.", join(made).c_str());
  if (writes) {
    said += (said.empty() ? "" : " ") + appliesNote(o.data, o.tweaks, o.left);
  }
  place(dir, shown, id, shown, "", o.data + o.tweaks > 0 ? PORT_MOD_KIND_DATA : 0, said + note);
  return true;
}

// A memory card file of a REL loader's mod (Infinite Pit, Practice Codes): GameCube code Paper Cut doesn't run; what
// it has of its own said. false: not one (a save, for the Saves tab).
bool sayRelGci(const std::string& path, const std::string& name) {
  modcode::RelGci gci;
  if (!modcode::readRelGci(path, gci)) {
    return false;
  }
  std::printf("[mods] rel gci %s: file \"%s\" comment \"%s\": %s\n", name.c_str(), gci.file.c_str(),
              gci.comment.c_str(), gci.what);
  std::fflush(stdout);
  std::string text = format("%s is %s for the GameCube's REL loader: Paper Cut doesn't run GameCube code, so it "
                            "can't be installed.",
                            name.c_str(), portTr(gci.what));
  text += " " + (gci.where != nullptr ? format("Paper Cut has its own: %s.", portTr(gci.where))
                                      : format("Look for a Paper Cut version of the mod (a Lua or code mod)."));
  report(false, text);
  return true;
}

// a .ttydmod or .zip (staged: a copy in mods_incoming): a mod, a language
// pack or a texture pack
void installZip(const std::string& staged, const std::string& name) {
  const PortModProbe probe = portModsProbe(staged, true);
  if (probe.mod) {
    if (!probe.error.empty()) {
      SDL_RemovePath(staged.c_str());
      report(false, format("%s: %s", name.c_str(), probe.error.c_str()));
      return;
    }
    place(staged, endsWith(name, ".zip") || endsWith(name, ".ttydmod") ? name : slug(probe.id) + ".ttydmod", probe.id,
          probe.name.empty() ? probe.id : probe.name, probe.version, 0);
    return;
  }
  std::vector<std::pair<std::string, uint32_t>> files;
  std::string why;
  if (std::string text, prefix; !probe.pack && (endsWith(name, ".zip") || endsWith(name, ".ttydmod")) &&
                                charPackText(staged, true, text, &prefix)) {
    // a character pack: kept zipped when character.txt is at its top (the game reads it so), else its folder
    // unpacked
    if (prefix.empty()) {
      placeCharPack(staged, name, text);
      return;
    }
    const std::string out = staging() + "/" + freeName(staging(), stem(name), false);
    if (!portModsZipExtract(staged, prefix, out, [](uint64_t done) {
          setProgress(done, 0);
          return true;
        }, why)) {
      SDL_RemovePath(staged.c_str());
      removeTree(out);
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      return;
    }
    SDL_RemovePath(staged.c_str());
    placeCharPack(out, stem(name), text);
    return;
  }
  if (!endsWith(name, ".zip") && !endsWith(name, ".ttydmod") && modimg::patchFile(staged, nullptr)) {
    // a patch for the disc image (TTYD+'s xdelta, a BPS...): applied to the player's own disc, its files kept
    installWholeDisc(staged, name, true);
    SDL_RemovePath(staged.c_str());
    return;
  }
  if ((endsWith(name, ".ini") || endsWith(name, ".txt") || endsWith(name, ".gct")) && installCodes(staged, name)) {
    SDL_RemovePath(staged.c_str()); // (a cheat code list: what Paper Cut has for its codes)
    return;
  }
  if (endsWith(name, ".gci") && sayRelGci(staged, name)) {
    SDL_RemovePath(staged.c_str()); // (a REL loader's mod: what Paper Cut has of its own said)
    return;
  }
  if (!endsWith(name, ".zip") && !endsWith(name, ".ttydmod")) {
    // one loose file the disc has by its name (a_mario, a .tpl): a disc-file mod around it
    SDL_PathInfo info; // (the staged copy: a plain file of ours)
    const std::string copy = baseName(staged);
    if (SDL_GetPathInfo(staged.c_str(), &info)) { // (not a picked path: the staged copy)
      const modfmt::DiscTree tree =
          modfmt::detectDiscTree({{copy, info.size}}, modfmt::readDiscIndex(userDir()));
      if (tree.found && tree.unknown.empty()) {
        const std::string from = staged.substr(0, staged.size() - copy.size() - 1);
        installDiscTree(from, stem(name), tree);
        SDL_RemovePath(staged.c_str());
        return;
      }
    }
  }
  if (!portModsZipList(staged, files, why)) {
    SDL_RemovePath(staged.c_str());
    report(false, format("%s: %s", name.c_str(), why.c_str()));
    return;
  }
  uint64_t total = 0;
  bool textures = false;
  for (const auto& [file, size] : files) {
    total += size;
    textures = textures || textureName(file);
  }
  const std::string folder = stem(name);
  const std::string out = staging() + "/" + freeName(staging(), folder, false);
  setProgress(0, total);
  const auto step = [](uint64_t done) {
    setProgress(done, 0);
    return true;
  };
  bool ok = false;
  std::string id;
  unsigned kinds = 0;
  if (probe.pack) {
    // language packs are read from folders: unpacked
    ok = portModsZipExtract(staged, probe.prefix, out, step, why);
    id = "pack:" + folder;
    kinds = PORT_MOD_KIND_LANG;
  } else if (textures) {
    ok = SDL_CreateDirectory(out.c_str()) && portModsZipExtract(staged, probe.prefix, out + "/textures", step, why);
    if (ok) {
      id = "local.textures." + slug(folder);
      ok = writeManifest(out, id, folder, "A texture pack.");
      if (!ok) {
        why = format("can't write mod.json: %s", SDL_GetError());
      }
    }
    kinds = PORT_MOD_KIND_TEXTURES;
  } else if (const modfmt::DiscTree tree = modfmt::detectDiscTree(asFileList(files), modfmt::readDiscIndex(userDir()));
             tree.found) {
    // an extracted disc's files (a mod made for Dolphin): unpacked aside, its trees made mods
    const std::string unpacked = out + ".unpacked";
    ok = portModsZipExtract(staged, "", unpacked, step, why);
    SDL_RemovePath(staged.c_str());
    if (!ok) {
      removeTree(unpacked);
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      return;
    }
    installDiscTree(unpacked, folder,
                    withRiivolution(tree, asFileList(files), modfmt::readDiscIndex(userDir()),
                                    [&unpacked](const std::string& xml) {
                                      return portfile::readFile(unpacked + "/" + xml);
                                    }));
    removeTree(unpacked);
    return;
  } else {
    SDL_RemovePath(staged.c_str());
    report(false,
           format("%s: no mod in this zip (no mod.json, language pack, texture pack or disc files).", name.c_str()));
    return;
  }
  SDL_RemovePath(staged.c_str());
  if (!ok) {
    removeTree(out);
    report(false, format("%s: %s", name.c_str(), why.c_str()));
    return;
  }
  place(out, folder, id, folder, "", kinds);
}

#ifdef __ANDROID__
// A folder picked with Android's own picker (Add a folder...): a content:// tree, no path to read as a folder. Its
// name: the last part of the folder it is ("primary:Download/My mod" in its address: "My mod")
bool isPickedTree(const std::string& path) {
  return PORT_ANDROID_IS_CONTENT_URI(path.c_str()) && path.find("/tree/") != std::string::npos;
}

std::string pickedTreeName(const std::string& tree) {
  std::string id = tree.substr(tree.find("/tree/") + 6);
  id = id.substr(0, id.find('/'));
  std::string name;
  for (size_t i = 0; i < id.size(); i++) {
    if (id[i] == '%' && i + 2 < id.size() && std::isxdigit(static_cast<unsigned char>(id[i + 1])) &&
        std::isxdigit(static_cast<unsigned char>(id[i + 2]))) {
      name += static_cast<char>(std::strtol(id.substr(i + 1, 2).c_str(), nullptr, 16));
      i += 2;
    } else {
      name += id[i];
    }
  }
  const size_t cut = name.find_last_of("/:");
  name = cut == std::string::npos ? name : name.substr(cut + 1);
  for (char& c : name) {
    if (std::strchr("<>:\"/\\|?*", c) != nullptr || static_cast<unsigned char>(c) < 32) {
      c = '_';
    }
  }
  return name.empty() || name == "." || name == ".." ? std::string("mod") : name;
}

// its files copied into to (read through Android's content resolver, as the picker's tree lists them: six folders
// deep), so the folder is installed as a folder dropped on a computer is
bool copyPickedTree(const std::string& tree, const std::string& to, uint64_t& done, std::string& why) {
  char* list = portAndroidListTree(tree.c_str());
  if (list == nullptr) {
    why = format("can't read the folder picked: pick it again");
    return false;
  }
  bool ok = SDL_CreateDirectory(to.c_str());
  if (!ok) {
    why = format("can't make the folder %s: %s", to.c_str(), SDL_GetError());
  }
  for (char* line = list; ok && *line != '\0';) {
    char* nl = std::strchr(line, '\n');
    if (nl != nullptr) {
      *nl = '\0';
    }
    // each file a line: its name, a tab, its document URI, a tab, its path under the tree
    char* uri = std::strchr(line, '\t');
    char* rel = uri != nullptr ? std::strchr(uri + 1, '\t') : nullptr;
    if (rel != nullptr) {
      *rel++ = '\0';
      const std::string under = slashes(rel);
      if (!under.empty() && under[0] != '/' && ("/" + under + "/").find("/../") == std::string::npos) {
        const std::string dst = to + "/" + under;
        const size_t cut = dst.find_last_of('/');
        SDL_CreateDirectory(dst.substr(0, cut).c_str()); // (its folders, made as they come)
        ok = copyFile(uri + 1, dst, done, why);
      }
    }
    if (nl == nullptr) {
      break;
    }
    line = nl + 1;
  }
  std::free(list);
  return ok;
}
#endif

void installPath(const std::string& given, int depth) {
  const std::string path = slashes(given);
#ifdef __ANDROID__
  if (isPickedTree(path)) {
    // a folder picked with Android's picker: copied aside, then installed as that folder (as a .7z's unpacked copy)
    const std::string name = pickedTreeName(path);
    {
      std::lock_guard lock(sLock);
      sProgress.item = name;
      sProgress.done = sProgress.total = 0;
    }
    const std::string copied = staging() + "/" + freeName(staging(), name, false);
    uint64_t done = 0;
    std::string why;
    if (!copyPickedTree(given, copied, done, why)) {
      removeTree(copied);
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      return;
    }
    installFolder(copied, depth);
    removeTree(copied);
    return;
  }
#endif
  const std::string name = baseName(path);
  {
    std::lock_guard lock(sLock);
    sProgress.item = name;
    sProgress.done = sProgress.total = 0;
  }
  const std::string mods = slashes(modsDir());
  if (lower(path).rfind(lower(mods) + "/", 0) == 0) {
    report(false, format("%s is in the mods folder already.", name.c_str()));
    return;
  }
  if (isDir(path)) {
    installFolder(path, depth);
    return;
  }
  uint64_t done = 0;
  std::string why;
  if (endsWith(name, ".lua")) {
    // one Lua file: a Lua mod around it
    const std::string staged = staging() + "/" + freeName(staging(), stem(name), false);
    const std::string id = "local.lua." + slug(stem(name));
    if (!SDL_CreateDirectory((staged + "/lua").c_str()) || !copyFile(path, staged + "/lua/main.lua", done, why)) {
      removeTree(staged);
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      return;
    }
    writeManifest(staged, id, stem(name), "A Lua mod.");
    place(staged, stem(name), id, stem(name), "", 0);
    return;
  }
  if (textureName(name)) {
    const std::string dir = userDir() + "/textures";
    SDL_CreateDirectory(dir.c_str());
    if (!copyFile(path, dir + "/" + name, done, why)) {
      report(false, format("%s: %s", name.c_str(), why.c_str()));
      return;
    }
    report(true, format("%s is in the textures folder: it shows at once.", name.c_str()), PORT_MOD_KIND_TEXTURES);
    return;
  }
  if (modimg::plainGameImage(path, nullptr, nullptr)) {
    // a modded disc image (read where it is, never copied): what it changes from the player's disc kept
    installWholeDisc(path, name, false);
    return;
  }
  if (modimg::compressedImageName(name)) {
    report(false, format("%s is a compressed disc image: to make a mod of what it changes, convert it to a plain "
                         ".iso first (in Dolphin: right-click it, Convert File), then add that. A disc to play goes "
                         "on the Play tab as it is.",
                         name.c_str()));
    return;
  }
  if (endsWith(name, ".iso") || endsWith(name, ".gcm")) {
    report(false, format("%s isn't a disc image of this game.", name.c_str()));
    return;
  }
  if (modarc::archiveName(name)) {
    installArchive(path, name, depth); // (a .7z or .rar: read where it is, unpacked aside)
    return;
  }
  // a zip, or (Android) a content URI that may be one: copied first, then read
  uint64_t size = 0;
  if (portfile::pickedInfo(path, &size)) {
    setProgress(0, size);
  }
  const std::string staged = staging() + "/" + freeName(staging(), name, true);
  if (!copyFile(path, staged, done, why)) {
    report(false, format("%s: %s", name.c_str(), why.c_str()));
    return;
  }
  installZip(staged, name);
}

void worker() {
  for (;;) {
    std::string next;
    {
      std::lock_guard lock(sLock);
      if (sQueue.empty()) {
        sProgress = {};
        sWorker = false;
        return;
      }
      next = sQueue.front();
      sQueue.pop_front();
      sProgress.busy = true;
      sProgress.waiting = static_cast<int>(sQueue.size());
    }
    installPath(next, 0);
    portReleasePickedFolder(next.c_str()); // (iOS: a picked folder's access, kept until its copy is done)
#if defined(__APPLE__) && TARGET_OS_IPHONE
    portIosPickedDone(next.c_str()); // (a picked file's copy in tmp/: copied in, so gone)
#endif
  }
}

void SDLCALL picked(void*, const char* const* files, int) {
  if (files == nullptr) { // (the dialog couldn't show: said in the results, with the mods folder)
    char why[1200];
    report(false, portPickerError(why, sizeof(why), modsDir().c_str()));
    return;
  }
  for (int i = 0; files[i] != nullptr; i++) {
    modmgr::install(files[i]);
  }
}

// a dropped .gci that is a REL loader's mod, not a save: the Mods page says what it is (the Saves tab takes saves)
bool relGciDrop(const char* path) {
  modcode::RelGci gci;
  return endsWith(lower(path), ".gci") && modcode::readRelGci(path, gci);
}

// SDL's drop events: in the launcher and over the game. An invite link
// (papercut:) is online play's (invite.cpp).
int dropEvent(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  switch (e->type) {
  case SDL_EVENT_DROP_BEGIN:
  case SDL_EVENT_DROP_POSITION:
    sDragging = true;
    return 0;
  case SDL_EVENT_DROP_COMPLETE:
    sDragging = false;
    return 0;
  case SDL_EVENT_DROP_FILE:
    if (e->drop.data == nullptr || SDL_strncasecmp(e->drop.data, "papercut:", 9) == 0 ||
        (!relGciDrop(e->drop.data) &&
         portSaveManagerTakesDrop(e->drop.data)) || // a save or memory card: the Saves tab's (save_manager.cpp)
        portPm64LinkIsRom(e->drop.data)) {         // a Paper Mario ROM: linked (pm64_link.cpp)
      return 0;
    }
    sDragging = false;
    sDroppedAt = SDL_GetTicks();
    modmgr::install(e->drop.data);
    if (!gPortLauncherShown) {
      portSettingsOpenAt("Mods"); // over the game: the manager shows what came in
    }
    return 1;
  default:
    return 0;
  }
}

// Each frame over the game: a minute into play, safe mode's "this start is
// under way" file goes (port/include/port/mods.h).
void frame(int) {
  static Uint64 sStart;
  static bool sDone;
  if (sDone || gPortLauncherShown) {
    return;
  }
  const Uint64 now = SDL_GetTicks();
  if (sStart == 0) {
    sStart = now;
  } else if (now - sStart > 60000) {
    sDone = true;
    portModsStartedOk();
  }
}

struct Register {
  Register() { portSettingsAddOverlay(frame, dropEvent); }
} sRegister;

} // namespace

namespace modmgr {

void install(const std::string& path) {
  if (path.empty()) {
    return;
  }
  std::lock_guard lock(sLock);
  sQueue.push_back(path);
  if (!sWorker) {
    sWorker = true;
    sProgress.busy = true;
    portDetach(worker);
  } else {
    sProgress.waiting = static_cast<int>(sQueue.size());
  }
}

bool canPickFiles() {
  return true; // (iOS: the system's document picker, portShowOpenFileDialog; each mod copied in)
}

bool canPickFolder() {
  return true; // (Android: its own folder picker, its files copied in; iOS: the document picker's, opened in place)
}

void pickFiles() {
  static const SDL_DialogFileFilter kFilters[] = {
#if PORT_RAR
      {"Mods (.ttydmod, .zip, .7z, .rar, .lua)", "ttydmod;zip;7z;rar;lua"},
#else
      {"Mods (.ttydmod, .zip, .7z, .lua)", "ttydmod;zip;7z;lua"},
#endif
      {"Cheat codes and GameCube mods (.ini, .txt, .gci)", "ini;txt;gct;gci"},
      {"Disc patches and modded discs (.xdelta, .bps, .ips, .ppf, .iso)", "xdelta;vcdiff;delta;bps;ips;ppf;iso;gcm"},
      {"All files", "*"},
  };
  portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilters, 4, nullptr, true);
}

#ifdef __ANDROID__
bool sTreePicking = false; // (Android's folder picker asked: its answer, a content:// tree, taken by poll)
#endif

void pickFolder() {
#ifdef __ANDROID__
  sTreePicking = portAndroidPickTree() != 0; // (SDL has no folder dialog there)
  if (!sTreePicking) {
    report(false, format("Couldn't open the folder picker."));
  }
#else
  portShowOpenFolderDialog(picked, nullptr, SDL_GetKeyboardFocus(), nullptr, false);
#endif
}

Progress progress() {
  std::lock_guard lock(sLock);
  return sProgress;
}

std::vector<Result> results() {
  std::lock_guard lock(sLock);
  return sResults;
}

void clearResults() {
  std::lock_guard lock(sLock);
  sResults.clear();
}

bool poll() {
#ifdef __ANDROID__
  if (sTreePicking) {
    char tree[1024];
    const int state = portAndroidPickedTree(tree, sizeof(tree));
    if (state != 0) {
      sTreePicking = false;
      if (state == 1) {
        install(tree);
      }
    }
  }
#endif
  {
    // a code list's settings, turned on here on the main thread and saved
    std::vector<std::pair<std::string, std::string>> settings;
    {
      std::lock_guard lock(sLock);
      settings.swap(sSettingsToSet);
    }
    for (const auto& [key, value] : settings) {
      const int ok = portSettingsSetKey(key.c_str(), value.c_str());
      std::printf("[mods] setting %s=%s: %s\n", key.c_str(), value.c_str(), ok ? "on" : "not found");
    }
    if (!settings.empty()) {
      portSettingsSave();
      std::fflush(stdout);
    }
  }
  if (sFinished.exchange(0) == 0) {
    return false;
  }
  listChanged(sFinishedKinds.exchange(0) | PORT_MOD_KIND_LANG); // (a mod may carry a lang/ too)
  portModsReload();
  return true;
}

bool dragging() { return sDragging; }

uint64_t droppedAt() { return sDroppedAt; }

void listChanged(unsigned kinds) {
  if (kinds & PORT_MOD_KIND_LANG) {
    portTrReloadPacks();
  }
}

Recognised recognise(const std::string& given) {
  Recognised r;
  const std::string path = slashes(given);
  const std::string name = baseName(path);
  r.name = name;
  const auto fromProbe = [&r](const PortModProbe& probe) {
    if (!probe.error.empty()) {
      r.why = probe.error;
      return true;
    }
    if (probe.mod || probe.pack) {
      r.ok = true;
      r.kind = probe.mod ? kRecognisedMod : kRecognisedLangPack;
      if (probe.pack && (endsWith(r.name, ".zip") || endsWith(r.name, ".ttydmod"))) {
        r.name = stem(r.name); // (a zipped pack installs as a folder of the zip's name: shown and id'd so)
      }
      r.id = probe.mod ? probe.id : "pack:" + r.name;
      if (!probe.name.empty()) {
        r.name = probe.name;
      }
      return true;
    }
    return false;
  };
  const auto fromTree = [&r](const modfmt::DiscTree& tree, const std::string& shown) {
    if (!tree.found) {
      return false;
    }
    r.ok = true;
    r.kind = tree.riivolution.empty() ? kRecognisedDiscFiles : kRecognisedRiivolution;
    r.name = shown;
    r.id = "local.disc." + slug(shown);
    return true;
  };
  const auto fromCharPack = [&r](const std::string& text, const std::string& shown) {
    r.ok = true;
    r.kind = kRecognisedCharPack;
    r.name = charPackField(text, "name").empty() ? shown : charPackField(text, "name");
    r.id = charPackField(text, "id").empty() ? std::string() : "charpack:" + charPackField(text, "id");
    return true;
  };
  if (isDir(path)) {
    if (fromProbe(portModsProbe(path, false))) {
      return r;
    }
    if (std::string text; charPackText(path, false, text)) {
      fromCharPack(text, name);
      return r;
    }
    for (const std::string& entry : listDir(path)) {
      const std::string sub = path + "/" + entry;
      if (endsWith(entry, ".ttydmod") || endsWith(entry, ".zip") ||
          (isDir(sub) && (exists(sub + "/mod.json") || exists(sub + "/lang/pack.txt")))) {
        r.ok = true;
        r.kind = kRecognisedModFolder;
        return r;
      }
    }
    if (hasTextures(path)) {
      r.ok = true;
      r.kind = kRecognisedTexturePack;
      r.id = "local.textures." + slug(name);
      return r;
    }
    if (fromTree(modfmt::detectDiscTree(modfmt::listFolder(path), modfmt::readDiscIndex(userDir())),
                 folderModName(path))) {
      return r;
    }
    r.why = "no mod.json, language pack, texture pack or disc files";
    return r;
  }
  if (endsWith(name, ".lua")) {
    r.ok = true;
    r.kind = kRecognisedLua;
    r.name = stem(name);
    r.id = "local.lua." + slug(stem(name));
    return r;
  }
  if (textureName(name)) {
    r.ok = true;
    r.kind = kRecognisedTexture;
    return r;
  }
  if (modimg::plainGameImage(path, nullptr, nullptr)) {
    for (const modimg::Disc& d : modimg::playerDiscs(userDir())) {
      if (slashes(d.path) == path) {
        r.why = "your own disc image (it's on the Play tab), not a mod";
        return r;
      }
    }
    r.ok = true;
    r.kind = kRecognisedDiscImage;
    r.name = stem(name);
    r.id = "local.disc." + slug(stem(name));
    return r;
  }
  if (modimg::compressedImageName(name)) {
    r.why = "a compressed disc image: convert it to a plain .iso first, then add that";
    return r;
  }
  if (!endsWith(name, ".zip") && !endsWith(name, ".ttydmod") && modimg::patchFile(path, nullptr)) {
    r.ok = true;
    r.kind = kRecognisedDiscPatch;
    r.name = stem(name);
    r.id = "local.disc." + slug(stem(name));
    return r;
  }
  if (modarc::archiveName(name)) {
    // a .7z or .rar: what install would make of the folder it unpacks to, by its list of files
    std::vector<std::pair<std::string, uint64_t>> files;
    if (!modarc::list(path, files, r.why)) {
      return r;
    }
    // one mod (mod.json at the top, or in the one top folder everything is in): named and id'd from its mod.json
    // as a zip of one mod is; a language pack at the top as a zip's is
    std::string top;
    bool single = true, hasTopJson = false, hasTopPack = false;
    for (const auto& [file, size] : files) {
      hasTopJson = hasTopJson || file == "mod.json";
      hasTopPack = hasTopPack || file == "lang/pack.txt";
      const size_t slash = file.find('/');
      const std::string first = slash == std::string::npos ? std::string() : file.substr(0, slash + 1);
      single = single && !first.empty() && (top.empty() || first == top);
      top = first;
    }
    std::string json;
    if (hasTopJson) {
      json = "mod.json";
    } else if (single && !top.empty()) {
      for (const auto& [file, size] : files) {
        if (file == top + "mod.json") {
          json = file;
        }
      }
    }
    if (!json.empty()) {
      std::vector<uint8_t> bytes;
      if (!modarc::readFile(path, json, bytes, r.why)) {
        return r;
      }
      fromProbe(portModsProbeJson(bytes));
      return r;
    }
    if (hasTopPack) {
      PortModProbe pack;
      pack.pack = true;
      fromProbe(pack);
      return r;
    }
    for (const auto& [file, size] : files) {
      if (file == "character.txt" || (single && file == top + "character.txt")) {
        std::vector<uint8_t> bytes;
        if (!modarc::readFile(path, file, bytes, r.why)) {
          return r;
        }
        fromCharPack(std::string(bytes.begin(), bytes.end()), stem(name));
        return r;
      }
    }
    r.name = stem(name);
    for (const auto& [file, size] : files) {
      const std::string b = lower(baseName(file));
      if (b == "mod.json" || (b == "pack.txt" && lower(file).find("lang/") != std::string::npos)) {
        r.ok = true;
        r.kind = kRecognisedModFolder; // (each mod in it installed; its id is its mod.json's)
        return r;
      }
    }
    for (const auto& [file, size] : files) {
      if (textureName(file)) {
        r.ok = true;
        r.kind = kRecognisedTexturePack;
        r.id = "local.textures." + slug(stem(name));
        return r;
      }
    }
    if (fromTree(modfmt::detectDiscTree(files, modfmt::readDiscIndex(userDir())), stem(name))) {
      return r;
    }
    r.why = "no mod.json, language pack, texture pack or disc files";
    return r;
  }
  if (endsWith(name, ".ini") || endsWith(name, ".txt") || endsWith(name, ".gct")) {
    const modcode::CodeFile codes = modcode::readCodes(name, portfile::readFile(path));
    if (codes.codes) {
      r.ok = !codes.compiled;
      r.kind = r.ok ? kRecognisedCodes : kRecognisedNone;
      r.name = stem(name);
      r.id = modcode::luaFor(codes).empty() ? std::string() : "local.codes." + slug(stem(name));
      if (codes.compiled) {
        r.why = "compiled codes (a .gct) have no names: add the codes' .txt or Dolphin's .ini instead";
      }
      return r;
    }
  }
  if (endsWith(name, ".gci")) {
    modcode::RelGci gci;
    if (modcode::readRelGci(path, gci)) {
      r.why = std::string(gci.what) + " for the GameCube's REL loader: GameCube code Paper Cut doesn't run" +
              (gci.where != nullptr ? std::string("; Paper Cut has its own: ") + gci.where : std::string());
      return r;
    }
  }
  if (!endsWith(name, ".zip") && !endsWith(name, ".ttydmod")) {
    uint64_t size = 0;
    if (portfile::pickedInfo(path, &size)) {
      const modfmt::DiscTree tree = modfmt::detectDiscTree({{name, size}}, modfmt::readDiscIndex(userDir()));
      if (tree.found && tree.unknown.empty() && fromTree(tree, stem(name))) {
        return r;
      }
    }
    r.why = endsWith(name, ".rar") ? "a RAR archive: unpack it, then add the folder" : "not a mod file";
    return r;
  }
  if (fromProbe(portModsProbe(path, true))) {
    return r;
  }
  if (std::string text, prefix; charPackText(path, true, text, &prefix)) {
    fromCharPack(text, stem(name));
    return r;
  }
  std::vector<std::pair<std::string, uint32_t>> files;
  if (!portModsZipList(path, files, r.why)) {
    return r;
  }
  for (const auto& [file, size] : files) {
    if (textureName(file)) {
      r.ok = true;
      r.kind = kRecognisedTexturePack;
      r.name = stem(name);
      r.id = "local.textures." + slug(stem(name));
      return r;
    }
  }
  if (fromTree(modfmt::detectDiscTree(asFileList(files), modfmt::readDiscIndex(userDir())), stem(name))) {
    return r;
  }
  r.why = "no mod.json, language pack, texture pack or disc files";
  return r;
}

} // namespace modmgr

extern "C" int portModInstallIdle(void) { return modmgr::progress().busy ? 0 : 1; }

// tests (input script "practice mod drop|pick PATH", PATH in the user folder: a drop on the window, a pick in
// the Install mod dialog; "practice mod settle": the finished installs read in, as the page does each frame;
// "practice mod read DISCPATH": a disc file as the game reads it, the overlay's included; "practice mod remove
// ID": the page's Remove; "practice mod recognise PATH": modmgr::recognise). 1 done, else 0 and *why.
extern "C" int portModInstallTest(const char* what, const char* arg, const char** why) {
  static std::string sWhy;
  *why = "";
  const std::string full = userDir() + "/" + arg;
  if (std::strcmp(what, "drop") == 0) {
    SDL_Event e{};
    e.type = SDL_EVENT_DROP_FILE;
    e.drop.data = full.c_str();
    return dropEvent(&e);
  }
  if (std::strcmp(what, "pick") == 0) {
    const char* const files[] = {full.c_str(), nullptr};
    picked(nullptr, files, 0);
    return 1;
  }
  if (std::strcmp(what, "settle") == 0) {
    // (the installs run on their own thread in wall time, now with each mod's code import: wait for them, not for frames)
    for (int waited = 0; modmgr::progress().busy && waited < 6000; waited++) {
      SDL_Delay(20);
    }
    if (modmgr::progress().busy) {
      *why = "An install is still going.";
      return 0;
    }
    modmgr::poll();
    return portModManagerTest("list", "", why);
  }
  if (std::strcmp(what, "read") == 0) {
    DVDFileInfo info;
    if (!DVDOpen(arg, &info)) {
      *why = "No such disc file.";
      return 0;
    }
    const s32 length = static_cast<s32>(info.length);
    std::vector<char> bytes(((length + 31) & ~31) + 1, '\0');
    const s32 got = DVDReadPrio(&info, bytes.data(), static_cast<s32>(bytes.size() - 1), 0, 2);
    DVDClose(&info);
    std::string text(bytes.data(), static_cast<size_t>(std::clamp<s32>(std::min(got, length), 0, 60)));
    std::replace_if(text.begin(), text.end(), [](char c) { return static_cast<unsigned char>(c) < 32; }, ' ');
    std::printf("[mods] read %s: %d bytes: %s\n", arg, static_cast<int>(length), text.c_str());
    std::fflush(stdout);
    return 1;
  }
  if (std::strcmp(what, "remove") == 0) {
    for (int i = 0; i < portModsCount(); i++) {
      if (std::strcmp(portModsGet(i)->id, arg) == 0) {
        if (const char* failed = portModsRemove(i)) {
          sWhy = failed;
          *why = sWhy.c_str();
          return 0;
        }
        return portModManagerTest("list", "", why);
      }
    }
    *why = "No mod with that id in the list.";
    return 0;
  }
  if (std::strcmp(what, "recognise") == 0) {
    const modmgr::Recognised r = modmgr::recognise(full);
    std::printf("[mods] recognise %s: %s kind %u name \"%s\" id \"%s\"%s%s\n", arg, r.ok ? "yes" : "no", r.kind,
                r.name.c_str(), r.id.c_str(), r.why.empty() ? "" : " why: ", r.why.c_str());
    std::fflush(stdout);
    return 1;
  }
  *why = "practice mod drop|pick|recognise PATH | settle | read DISCPATH | remove ID";
  return 0;
}
