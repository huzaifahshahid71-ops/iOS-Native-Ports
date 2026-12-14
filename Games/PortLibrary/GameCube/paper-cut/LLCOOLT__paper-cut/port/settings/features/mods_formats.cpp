// The mod formats the mod manager recognises beyond mod.json (port/settings/mods_formats.h): what a dropped zip's
// or folder's files are, read from their names and the player's disc's file list. Nothing here copies or writes:
// mods_install.cpp makes the mod.
#include "../mods_formats.h"

#include "port/patch_apply.h"
#include "port/tr.h"
#include "../file_util.h"

#include <SDL3/SDL.h>
#include <dolphin/dvd.h>

#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>

namespace modfmt {
namespace {

// The game's top-level disc folders over its three releases (with no disc to read them from; the open disc's own
// are used as well)
constexpr const char* kKnownTops[] = {"a", "b", "battle", "e", "emsg", "f", "m", "msg", "rel", "sound", "w"};

std::string lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
  return s;
}

std::string format(const char* english, ...) {
  char text[600];
  va_list args;
  va_start(args, english);
  std::vsnprintf(text, sizeof(text), portTr(english), args);
  va_end(args);
  return text;
}

std::vector<std::string> split(const std::string& path) {
  std::vector<std::string> parts;
  size_t at = 0;
  while (at <= path.size()) {
    const size_t end = std::min(path.find('/', at), path.size());
    if (end > at) {
      parts.push_back(path.substr(at, end - at));
    }
    at = end + 1;
  }
  return parts;
}

// a readme, a picture or a page beside the files: never a disc file of this game
bool docLike(const std::string& name) {
  const std::string l = lower(name);
  if (l.rfind("readme", 0) == 0 || l.rfind("read me", 0) == 0 || l.rfind("license", 0) == 0 ||
      l.rfind("credits", 0) == 0) {
    return true;
  }
  static const char* const kDocs[] = {".txt", ".md",  ".pdf", ".url", ".html", ".htm", ".rtf", ".nfo",
                                      ".png", ".jpg", ".jpeg", ".gif", ".webp", ".xml",  ".ini", ".json"};
  for (const char* ext : kDocs) {
    const size_t n = std::strlen(ext);
    if (l.size() > n && l.compare(l.size() - n, n, ext) == 0) {
      return true;
    }
  }
  return false;
}

// a readme or a page by its name: never put on the disc, even where the disc has a file so named (a .txt or a
// picture beside a mod may still be a disc file: msg/US/global.txt dropped loose)
bool readmeLike(const std::string& name) {
  const std::string l = lower(name);
  if (l.rfind("readme", 0) == 0 || l.rfind("read me", 0) == 0 || l.rfind("license", 0) == 0 ||
      l.rfind("credits", 0) == 0 || l.rfind("changelog", 0) == 0 || l.rfind("install", 0) == 0) {
    return true;
  }
  static const char* const kPages[] = {".md", ".pdf", ".url", ".html", ".htm", ".rtf", ".nfo", ".xml", ".ini", ".json"};
  for (const char* ext : kPages) {
    const size_t n = std::strlen(ext);
    if (l.size() > n && l.compare(l.size() - n, n, ext) == 0) {
      return true;
    }
  }
  return false;
}

// --- the player's disc ---

void walkDvd(const std::string& dir, DiscIndex& out, int depth) {
  DVDDir d;
  DVDDirEntry e;
  if (depth > portfile::kMaxTreeDepth || !DVDOpenDir(dir.empty() ? "/" : dir.c_str(), &d)) {
    return;
  }
  std::vector<std::string> subdirs;
  while (DVDReadDir(&d, &e)) {
    if (e.name == nullptr) {
      continue;
    }
    const std::string path = dir + "/" + e.name;
    if (e.isDir) {
      subdirs.push_back(path);
      continue;
    }
    DVDFileInfo info;
    uint64_t size = 0;
    if (DVDFastOpen(static_cast<s32>(e.entryNum), &info)) {
      size = info.length;
      DVDClose(&info);
    }
    out.files.emplace_back(lower(path), size);
    out.cased[lower(path)] = path;
  }
  DVDCloseDir(&d);
  for (const std::string& sub : subdirs) {
    walkDvd(sub, out, depth + 1);
  }
}

int64_t ioRead(void* user, uint64_t at, void* out, size_t len) {
  SDL_IOStream* io = static_cast<SDL_IOStream*>(user);
  if (SDL_SeekIO(io, static_cast<Sint64>(at), SDL_IO_SEEK_SET) < 0) {
    return -1;
  }
  return static_cast<int64_t>(SDL_ReadIO(io, out, len));
}

int onDiscFile(void* user, const char* path, uint64_t, uint32_t size) {
  static_cast<DiscIndex*>(user)->files.emplace_back(lower(path), size);
  static_cast<DiscIndex*>(user)->cased[lower(path)] = path;
  return 0;
}

} // namespace

bool DiscIndex::has(const std::string& lowerPath) const {
  const auto it = std::lower_bound(files.begin(), files.end(), lowerPath,
                                   [](const std::pair<std::string, uint64_t>& a, const std::string& b) { return a.first < b; });
  return it != files.end() && it->first == lowerPath;
}

bool DiscIndex::hasTop(const std::string& lowerName) const {
  return std::find(tops.begin(), tops.end(), lowerName) != tops.end();
}

DiscIndex readDiscIndex(const std::string& userDir) {
  DiscIndex out;
  // the disc the game has open (any image Dolphin's formats: the game reads its file table)
  walkDvd("", out, 0);
  if (out.files.empty()) {
    // the launcher: the plain image played last
    std::string last = portfile::readFile(userDir + "/last_disc.txt");
    while (!last.empty() && (last.back() == '\r' || last.back() == '\n' || last.back() == ' ')) {
      last.pop_back();
    }
    if (!last.empty()) {
      if (SDL_IOStream* io = SDL_IOFromFile(portfile::resolvePath(last).c_str(), "rb")) {
        const PortPatchReader r{io, ioRead, static_cast<uint64_t>(std::max<Sint64>(SDL_GetIOSize(io), 0))};
        char why[200];
        if (portDiscListFiles(&r, onDiscFile, &out, why, sizeof(why)) != PORT_PATCH_OK) {
          out.files.clear();
        }
        SDL_CloseIO(io);
      }
    }
  }
  out.known = !out.files.empty();
  std::sort(out.files.begin(), out.files.end());
  std::set<std::string> tops;
  for (const auto& [path, size] : out.files) {
    const size_t slash = path.find('/', 1);
    if (slash != std::string::npos) {
      tops.insert(path.substr(1, slash - 1));
    }
  }
  out.tops.assign(tops.begin(), tops.end());
  return out;
}

FileList listFolder(const std::string& dir) {
  FileList out;
  struct Walk {
    static void go(const std::string& root, const std::string& rel, FileList& out, int depth) {
      if (depth > portfile::kMaxTreeDepth) {
        return;
      }
      std::vector<std::string> names;
      SDL_EnumerateDirectory(
          (rel.empty() ? root : root + "/" + rel).c_str(),
          [](void* user, const char*, const char* name) -> SDL_EnumerationResult {
            static_cast<std::vector<std::string>*>(user)->emplace_back(name);
            return SDL_ENUM_CONTINUE;
          },
          &names);
      std::sort(names.begin(), names.end());
      for (const std::string& name : names) {
        const std::string sub = rel.empty() ? name : rel + "/" + name;
        const std::string full = root + "/" + sub;
        SDL_PathInfo info; // (a folder's entry, not a picked path: testpass.py lint)
        if (portfile::isLink(full) || !SDL_GetPathInfo(full.c_str(), &info)) {
          continue;
        }
        if (info.type == SDL_PATHTYPE_DIRECTORY) {
          go(root, sub, out, depth + 1);
        } else {
          out.emplace_back(sub, info.size);
        }
      }
    }
  };
  Walk::go(dir, "", out, 0);
  return out;
}

namespace {

bool endsWithLower(const std::string& s, const char* suffix) {
  const std::string l = lower(s);
  const size_t n = std::strlen(suffix);
  return l.size() >= n && l.compare(l.size() - n, n, suffix) == 0;
}

// a root by its folder's name: root/ (GC Rebuilder), files/ or DATA/files/ (Dolphin, Riivolution)
bool namedRoot(const std::string& prefix) {
  if (prefix.empty()) {
    return false;
  }
  const std::vector<std::string> parts = split(prefix);
  const std::string last = lower(parts.back());
  return last == "root" || last == "files";
}

// The disc path (no leading '/') a file at a root's top goes to: its own name when the disc has it there, else
// the one disc file of that name anywhere (two of the same name: the one of the same size), else "".
std::string looseTarget(const std::string& name, uint64_t size, const DiscIndex& disc) {
  const std::string l = lower(name);
  if (disc.has("/" + l)) {
    return name;
  }
  std::string found;
  int named = 0, sized = 0;
  std::string sizedPath;
  for (const auto& [path, discSize] : disc.files) {
    const size_t cut = path.find_last_of('/');
    if (path.compare(cut + 1, std::string::npos, l) == 0) {
      named++;
      found = path;
      if (discSize == size) {
        sized++;
        sizedPath = path;
      }
    }
  }
  if (named == 1) {
    return found.substr(1);
  }
  return sized == 1 ? sizedPath.substr(1) : std::string();
}

std::string labelOf(const std::string& prefix) {
  std::vector<std::string> parts = split(prefix);
  while (parts.size() > 1 && (lower(parts.back()) == "root" || lower(parts.back()) == "files" ||
                              lower(parts.back()) == "data")) {
    parts.pop_back();
  }
  return parts.empty() ? std::string("option") : parts.back(); // (its own folder's name: "Mario Fix")
}

bool isTopName(const std::string& name, const DiscIndex& disc) {
  const std::string l = lower(name);
  return disc.hasTop(l) || std::find(std::begin(kKnownTops), std::end(kKnownTops), l) != std::end(kKnownTops);
}

void addFile(DiscTree& tree, const std::string& f, std::string target, const DiscIndex& disc);
void finish(DiscTree& tree, const DiscIndex& disc);

// One tree from its root: the files to put where, what's left out, its versions, what the disc hasn't.
void fill(DiscTree& tree, const std::string& prefix, const FileList& all, const DiscIndex& disc,
          const std::vector<std::string>& otherRoots, std::set<std::string>& taken) {
  tree.prefix = prefix;
  for (const auto& [f, size] : all) {
    if (f.empty() || f.back() == '/' || f.rfind(prefix, 0) != 0 || taken.count(f) != 0) {
      continue;
    }
    // (a file of a root inside this one is that root's)
    bool other = false;
    for (const std::string& r : otherRoots) {
      other = other || (r.size() > prefix.size() && f.rfind(r, 0) == 0);
    }
    if (other) {
      continue;
    }
    const std::string rel = f.substr(prefix.size());
    const std::string l = lower(rel);
    const size_t cut = l.find('/');
    std::string target;
    if (cut == std::string::npos) {
      if (!readmeLike(rel)) {
        target = looseTarget(rel, size, disc);
      }
      if (target.empty() && !disc.known && !docLike(rel)) {
        target = rel; // (no list to check against: where it is)
      }
    } else if (l.substr(0, cut) != "&&systemdata" && l.substr(0, cut) != "sys" &&
               (namedRoot(prefix) || isTopName(l.substr(0, cut), disc))) {
      target = rel; // (a root found by the disc's folders: only what's in them)
    }
    if (target.empty() || f == tree.riivolution) {
      tree.skipped.push_back(rel);
      continue;
    }
    taken.insert(f);
    addFile(tree, f, target, disc);
  }
  finish(tree, disc);
}

} // namespace

namespace {

// a file of the list put at a disc path (no '/' in front), as the disc writes it
void addFile(DiscTree& tree, const std::string& f, std::string target, const DiscIndex& disc) {
  if (const auto it = disc.cased.find("/" + lower(target)); it != disc.cased.end()) {
    target = it->second.substr(1); // (as the disc writes it: msg/US, not msg/us)
  }
  tree.map.emplace_back(f, target);
  tree.files++;
  if (disc.known && !disc.has("/" + lower(target))) {
    tree.unknown.push_back("/" + target);
  }
}

// the tree's versions from its msg/ folders; found once it has a file
void finish(DiscTree& tree, const DiscIndex& disc) {
  bool us = false, eu = false, jp = false;
  for (const auto& [f, target] : tree.map) {
    const std::string lt = lower(target);
    if (lt.rfind("msg/us/", 0) == 0) {
      us = true;
    } else if (lt.rfind("msg/de/", 0) == 0 || lt.rfind("msg/fr/", 0) == 0 || lt.rfind("msg/sp/", 0) == 0 ||
               lt.rfind("msg/it/", 0) == 0) {
      eu = true;
    } else if (lt.rfind("emsg/", 0) == 0 || (lt.rfind("msg/", 0) == 0 && lt.find('/', 4) == std::string::npos)) {
      jp = true;
    }
  }
  tree.checked = disc.known;
  // (the European disc has msg/US too, as its English: a mod with only msg/US is the US release's)
  if (us && !eu) {
    tree.games.push_back("G8ME01");
  }
  if (jp) {
    tree.games.push_back("G8MJ01");
  }
  if (eu) {
    tree.games.push_back("G8MP01");
  }
  tree.found = tree.files > 0;
}

} // namespace

DiscTree detectDiscTree(const FileList& all, const DiscIndex& disc) {
  DiscTree tree;
  std::vector<std::pair<std::string, uint64_t>> files;
  for (const auto& [path, size] : all) {
    if (!path.empty() && path.back() != '/') {
      files.emplace_back(path, size);
    }
  }
  if (files.empty()) {
    return tree;
  }
  for (const auto& [f, size] : files) {
    const std::vector<std::string> parts = split(f);
    for (size_t i = 0; i + 1 < parts.size(); i++) {
      if (lower(parts[i]) == "riivolution" && endsWithLower(f, ".xml")) {
        tree.riivolution = f;
      }
    }
  }
  const auto isTop = [&disc](const std::string& name) { return isTopName(name, disc); };
  // Every folder a few deep that holds the disc's top-level folders, or disc files by name, or is named root/,
  // files/ or DATA/files/: a root, with the files that say so (its votes). Roots are found up to 4 folders deep
  // (Mod/Main/DATA/files/), as mods come in a wrapper, with options beside the main tree and a readme around.
  constexpr size_t kDeepest = 4;
  std::map<std::string, int> votes;
  std::map<std::string, bool> named;
  for (const auto& [f, size] : files) {
    const std::vector<std::string> parts = split(f);
    // in a folder named root/ or files/ (the first on its path): that root's, whatever a wrapper is called ("w/")
    std::string prefix;
    bool voted = false;
    for (size_t k = 0; k + 1 < parts.size() && k <= kDeepest; k++) {
      prefix += parts[k] + "/";
      if (namedRoot(prefix)) {
        named[prefix] = true;
        votes[prefix]++;
        voted = true;
        break;
      }
    }
    const std::string lf = "/" + lower(f);
    if (voted || lf.find("/sys/") != std::string::npos || lf.find("/&&systemdata/") != std::string::npos) {
      continue; // (Dolphin's sys/ and GC Rebuilder's &&SystemData: never the disc's files)
    }
    // under one of the disc's top-level folders; or a file the disc has by name, at the top or in one wrapper
    prefix.clear();
    for (size_t k = 0; k < parts.size() && k <= kDeepest; k++) {
      const bool last = k + 1 == parts.size();
      if (last ? k <= 1 && !readmeLike(parts[k]) && !looseTarget(parts[k], size, disc).empty() : isTop(parts[k])) {
        votes[prefix]++;
        break;
      }
      prefix += parts[k] + "/";
    }
  }
  // a folder holding a named root isn't a root by the disc's folders too (a wrapper called w/, a/ or m/)
  for (auto it = votes.begin(); it != votes.end();) {
    bool holds = false;
    for (const auto& [n, yes] : named) {
      holds = holds || (named.count(it->first) == 0 && n.size() > it->first.size() && n.rfind(it->first, 0) == 0);
    }
    it = holds ? votes.erase(it) : std::next(it);
  }
  if (votes.empty()) {
    return tree;
  }
  // a root inside another root's tree (a/e/ under root/) isn't one of its own
  std::vector<std::pair<std::string, int>> roots;
  for (const auto& [p, n] : votes) {
    bool inside = false;
    for (const auto& [q, m] : votes) {
      if (q.size() < p.size() && p.rfind(q, 0) == 0) {
        const std::string next = split(p.substr(q.size()))[0];
        inside = inside || named.count(q) != 0 || (named.count(p) == 0 && isTop(next));
      }
    }
    if (!inside) {
      roots.emplace_back(p, n);
    }
  }
  std::sort(roots.begin(), roots.end(), [](const auto& a, const auto& b) {
    return a.second != b.second ? a.second > b.second : a.first.size() < b.first.size();
  });
  std::vector<std::string> rootNames;
  for (const auto& [p, n] : roots) {
    rootNames.push_back(p);
  }
  std::set<std::string> taken;
  fill(tree, roots[0].first, files, disc, rootNames, taken);
  for (size_t i = 1; i < roots.size(); i++) {
    DiscTree option;
    option.riivolution = tree.riivolution;
    fill(option, roots[i].first, files, disc, rootNames, taken);
    if (option.found) {
      option.label = labelOf(roots[i].first);
      tree.options.push_back(std::move(option));
    }
  }
  // A stray folder named like the disc's (e/, m/) in a zip of something else isn't a mod: the files going on the
  // disc must be at least as many as the rest (readmes and system files apart), and a tree found by the disc's
  // folders (not by root/ or files/) must replace at least one of the disc's files.
  int rest = 0;
  for (const auto& [f, size] : files) {
    const size_t cut = f.find_last_of('/');
    const std::string l = "/" + lower(f);
    const bool system = l.find("/sys/") != std::string::npos || l.find("/&&systemdata/") != std::string::npos;
    if (taken.count(f) == 0 && !system && !docLike(cut == std::string::npos ? f : f.substr(cut + 1)) &&
        f != tree.riivolution) {
      rest++;
    }
  }
  const bool replaces = !disc.known || named.count(tree.prefix) != 0 || tree.unknown.size() < size_t(tree.files);
  if (!tree.found || static_cast<int>(taken.size()) < rest || !replaces) {
    return DiscTree{};
  }
  return tree;
}

namespace {

// --- Riivolution XML (wiibrew.org/wiki/Riivolution/XML): a tag scanner, no more (no entities in paths) ---

struct XmlTag {
  std::string name;                          // lower case
  std::map<std::string, std::string> attrs;  // names lower case
  bool closing = false;                      // </name>
  bool empty = false;                        // <name/>
};

std::vector<XmlTag> xmlTags(const std::string& text) {
  std::vector<XmlTag> tags;
  size_t at = 0;
  while ((at = text.find('<', at)) != std::string::npos) {
    if (text.compare(at, 4, "<!--") == 0) {
      const size_t end = text.find("-->", at);
      at = end == std::string::npos ? text.size() : end + 3;
      continue;
    }
    const size_t end = text.find('>', at);
    if (end == std::string::npos) {
      break;
    }
    std::string body = text.substr(at + 1, end - at - 1);
    at = end + 1;
    if (body.empty() || body[0] == '?' || body[0] == '!') {
      continue;
    }
    XmlTag tag;
    if (body[0] == '/') {
      tag.closing = true;
      body.erase(0, 1);
    }
    if (!body.empty() && body.back() == '/') {
      tag.empty = true;
      body.pop_back();
    }
    size_t i = 0;
    while (i < body.size() && !std::isspace(static_cast<unsigned char>(body[i]))) {
      i++;
    }
    tag.name = lower(body.substr(0, i));
    while (i < body.size()) {
      while (i < body.size() && std::isspace(static_cast<unsigned char>(body[i]))) {
        i++;
      }
      const size_t eq = body.find('=', i);
      if (eq == std::string::npos) {
        break;
      }
      std::string key = body.substr(i, eq - i);
      while (!key.empty() && std::isspace(static_cast<unsigned char>(key.back()))) {
        key.pop_back();
      }
      size_t q = eq + 1;
      while (q < body.size() && std::isspace(static_cast<unsigned char>(body[q]))) {
        q++;
      }
      if (q >= body.size() || (body[q] != '"' && body[q] != '\'')) {
        break;
      }
      const size_t close = body.find(body[q], q + 1);
      if (close == std::string::npos) {
        break;
      }
      tag.attrs[lower(key)] = body.substr(q + 1, close - q - 1);
      i = close + 1;
    }
    tags.push_back(std::move(tag));
  }
  return tags;
}

std::string attr(const XmlTag& tag, const char* name) {
  const auto it = tag.attrs.find(name);
  return it == tag.attrs.end() ? std::string() : it->second;
}

// a path joined and cleaned: no "." or "..", no doubled '/', no '/' at either end
std::string joinPath(const std::string& a, const std::string& b) {
  std::vector<std::string> out;
  for (const std::string& part : split(a + "/" + b)) {
    if (part == "..") {
      if (!out.empty()) {
        out.pop_back();
      }
    } else if (part != ".") {
      out.push_back(part);
    }
  }
  std::string s;
  for (const std::string& p : out) {
    s += (s.empty() ? "" : "/") + p;
  }
  return s;
}

struct RiivoEntry {
  bool folder = false;
  bool recursive = true;
  std::string external; // from the SD card's root, no '/' at the ends
  std::string disc;     // "" (by name), else from the disc's root, no '/' at the ends ("" root: "/")
  bool byName = false;  // disc names a file, not a path: wherever the disc has it
};

struct RiivoPatch {
  std::vector<RiivoEntry> entries;
  int memory = 0;
};

} // namespace

DiscTree detectRiivolution(const FileList& list, const std::string& xmlPath, const std::string& xml,
                           const DiscIndex& disc) {
  DiscTree none;
  // the SD card's root in the list: the folder holding riivolution/
  std::string sd;
  {
    const std::string l = lower(xmlPath);
    const size_t at = l.rfind("riivolution/");
    if (at == std::string::npos) {
      return none;
    }
    sd = xmlPath.substr(0, at);
  }
  std::map<std::string, std::string> byLower; // lower-case path from the SD root -> the list's path
  std::map<std::string, uint64_t> sizes;
  for (const auto& [f, size] : list) {
    if (!f.empty() && f.back() != '/' && f.rfind(sd, 0) == 0) {
      byLower[lower(f.substr(sd.size()))] = f;
      sizes[f] = size;
    }
  }
  const std::vector<XmlTag> tags = xmlTags(xml);
  std::string wiidiscRoot;
  std::map<std::string, RiivoPatch> patches;
  std::vector<std::string> patchOrder;
  // the options' choices: "option: choice" -> the patches it turns on
  std::vector<std::pair<std::string, std::vector<std::string>>> choices;
  std::string option, patchId, patchRoot;
  bool inOptions = false, inChoice = false, inPatch = false;
  for (const XmlTag& t : tags) {
    if (t.name == "wiidisc" && !t.closing) {
      wiidiscRoot = attr(t, "root");
    } else if (t.name == "options") {
      inOptions = !t.closing && !t.empty;
    } else if (inOptions && t.name == "option" && !t.closing) {
      option = attr(t, "name");
    } else if (inOptions && t.name == "choice") {
      inChoice = !t.closing && !t.empty;
      if (!t.closing) {
        // ("Extra" for its choice On or Enabled, else "Extra Red": an option's name as the mod list shows it)
        const std::string choice = attr(t, "name");
        const std::string lc = lower(choice);
        const bool plain = lc == "on" || lc == "enabled" || lc == "enable" || lc == "yes" || lc.empty();
        choices.push_back({option.empty() ? choice : plain ? option : option + " " + choice, {}});
      }
    } else if (inOptions && inChoice && t.name == "patch" && !t.closing) {
      choices.back().second.push_back(attr(t, "id"));
    } else if (!inOptions && t.name == "patch") {
      inPatch = !t.closing && !t.empty;
      if (!t.closing) {
        patchId = attr(t, "id");
        patchRoot = t.attrs.count("root") != 0 ? attr(t, "root") : wiidiscRoot;
        if (patches.count(patchId) == 0) {
          patchOrder.push_back(patchId);
        }
        patches[patchId];
      }
    } else if (inPatch && !t.closing && (t.name == "folder" || t.name == "file")) {
      std::string external = attr(t, "external");
      if (external.empty()) {
        continue;
      }
      RiivoEntry e;
      e.folder = t.name == "folder";
      e.recursive = lower(attr(t, "recursive")) != "false";
      e.external = external[0] == '/' ? joinPath("", external) : joinPath(patchRoot, external);
      const std::string d = attr(t, "disc");
      e.byName = t.attrs.count("disc") == 0 || (!e.folder && d.find('/') == std::string::npos);
      e.disc = e.byName && !e.folder ? d : joinPath("", d);
      patches[patchId].entries.push_back(e);
    } else if (inPatch && !t.closing && t.name == "memory") {
      patches[patchId].memory++;
    }
  }
  // each choice a tree (the patches no choice names together, as one); the largest the mod, the others its options
  std::set<std::string> named;
  for (const auto& [label, ids] : choices) {
    named.insert(ids.begin(), ids.end());
  }
  std::vector<std::pair<std::string, std::vector<std::string>>> groups;
  std::vector<std::string> loose;
  for (const std::string& id : patchOrder) {
    if (named.count(id) == 0) {
      loose.push_back(id);
    }
  }
  if (!loose.empty()) {
    groups.push_back({"", loose});
  }
  groups.insert(groups.end(), choices.begin(), choices.end());
  std::vector<DiscTree> trees;
  for (const auto& [label, ids] : groups) {
    DiscTree tree;
    tree.label = label;
    tree.riivolution = xmlPath;
    std::set<std::string> placed; // disc paths (lower): the first entry for one wins, as Riivolution's do
    for (const std::string& id : ids) {
      const auto it = patches.find(id);
      if (it == patches.end()) {
        continue;
      }
      tree.memoryPatches += it->second.memory;
      for (const RiivoEntry& e : it->second.entries) {
        const auto put = [&](const std::string& listPath, const std::string& discPath) {
          if (!discPath.empty() && placed.insert(lower(discPath)).second) {
            addFile(tree, listPath, discPath, disc);
          }
        };
        // (the external path from the SD card's root; else without its first folder: the pack's own folder
        // dropped or zipped as the top, riivolution/ inside it)
        std::string external = lower(e.external);
        const auto exists = [&byLower](const std::string& p, bool folder) {
          if (!folder) {
            return byLower.count(p) != 0;
          }
          const auto it = byLower.lower_bound(p + "/");
          return it != byLower.end() && it->first.rfind(p + "/", 0) == 0;
        };
        if (!exists(external, e.folder) && external.find('/') != std::string::npos &&
            exists(external.substr(external.find('/') + 1), e.folder)) {
          external = external.substr(external.find('/') + 1);
        }
        if (!e.folder) {
          const auto f = byLower.find(external);
          if (f != byLower.end()) {
            put(f->second, e.byName ? looseTarget(e.disc.empty() ? split(e.external).back() : e.disc,
                                                  sizes[f->second], disc)
                                    : e.disc);
          }
          continue;
        }
        const std::string from = external + "/";
        for (const auto& [l, f] : byLower) {
          if (l.rfind(from, 0) != 0 || (!e.recursive && l.find('/', from.size()) != std::string::npos)) {
            continue;
          }
          const std::string rel = f.substr(sd.size() + from.size());
          put(f, e.byName ? looseTarget(split(rel).back(), sizes[f], disc) : joinPath(e.disc, rel));
        }
      }
    }
    finish(tree, disc);
    if (tree.found || tree.memoryPatches > 0) {
      trees.push_back(std::move(tree));
    }
  }
  if (trees.empty()) {
    return none;
  }
  std::stable_sort(trees.begin(), trees.end(),
                   [](const DiscTree& a, const DiscTree& b) { return a.files > b.files; });
  DiscTree main = std::move(trees[0]);
  if (!main.found) {
    return none; // (memory patches only: nothing Paper Cut can use)
  }
  for (size_t i = 1; i < trees.size(); i++) {
    if (trees[i].found) {
      main.options.push_back(std::move(trees[i]));
    } else {
      main.memoryPatches += trees[i].memoryPatches; // (an option of code only: said with the main one's)
    }
  }
  main.label.clear();
  return main;
}

std::string discTreeDescription(const DiscTree& tree) {
  std::string text = format("A disc-file mod (made for Dolphin): %d files over your disc's, no rebuild needed.",
                            tree.files);
  if (tree.memoryPatches > 0) {
    text += " " + format("Memory patches in its Riivolution XML, not applied (code changes need a Paper Cut "
                         "version of the mod): %d.",
                         tree.memoryPatches);
  } else if (tree.memoryPatches < 0) {
    text += " " + format("Its Riivolution XML's memory patches aren't applied, only its files.");
  }
  if (!tree.checked) {
    text += " " + format("It couldn't be checked against your disc's files (start the game once, then install it "
                         "again to check).");
  } else if (!tree.unknown.empty()) {
    std::string list;
    const size_t shown = std::min<size_t>(tree.unknown.size(), 12);
    for (size_t i = 0; i < shown; i++) {
      list += (i == 0 ? "" : ", ") + tree.unknown[i];
    }
    if (tree.unknown.size() > shown) {
      list += " " + format("and %d more", static_cast<int>(tree.unknown.size() - shown));
    }
    text += " " + format("Not on your disc (added as new files): %d.", static_cast<int>(tree.unknown.size())) + " " +
            list;
  }
  return text;
}

} // namespace modfmt
