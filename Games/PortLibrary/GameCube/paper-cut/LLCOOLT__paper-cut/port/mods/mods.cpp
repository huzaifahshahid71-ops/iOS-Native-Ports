// Mods (port/include/port/mods.h, docs/MODDING.md).
//
// A mod is a folder or a .ttydmod/.zip file in <user>/mods holding:
//   mod.json     {"id": "...", "name": "...", "version": "...", "author": "...",
//                 "description": "...", "games": ["G8ME01", "G8MJ01"]}
//   overlay/     files replacing or adding disc files, by disc path
//   textures/    texture replacements under Dolphin's names (tex1_...)
//   messages/    added or replaced messages: *.txt for every language,
//                <LANG>/*.txt for one (JP US DE FR SP IT; EN: the JP build's English)
//   patches/     game data changed by name: "itemDataTable[ITEM_MUSHROOM].sell_price = 10"
//   evt/         scripts in the game's script macros (port/mods/evt_asm.h), *.evt;
//                mod.json "maps": {"gor_99": {"init": "room_init", "files": "gor_01"}}
//                gives a map (new, or the game's) its init script, and a new one
//                another map's files
//   lua/         a Lua mod: main.lua and the modules it requires (docs/LUA_MODDING.md,
//                port/include/port/lua_mods.h); mod.json "lua": {"online": "hud"}
//                lets it run online as a display only when the players' Lua differs
// A zip may hold the mod in one top-level folder.
//
// Disc files go through Aurora's DVD overlay, textures through its texture
// replacement (both already in Aurora), messages through msgSearch, patches
// through the reflection table (port/include/port/reflect.h), which also
// keeps each patched place's original bytes to put back.
// <user>/textures holds loose texture packs (a Dolphin pack as it comes),
// below every mod.
//
// Apply keeps what it replaced alive: the game may hold a message pointer or
// an open file of the previous set.
#include "port/mods.h"
#include "port/code_import.h"
#include "port/rel_pc.h"
#include "port/translations.h"
#include "port/char_pack.h"
#include "port/lua_mods.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/versus.h"
#include "port/brothers.h"
#include "port/coop_abilities.h"
#include "port/coop_extras.h"
#include "port/coop_partners.h"
#include "port/story_test.h"
#include "port/dungeon_master.h"
#include "port/rules.h"
#include "port/reflect.h"
#include "port/json.h"
#include "port/map_edits.h"
#include "port/path_link.h"
#include "port/text_language.h"
#include "port/hd_textures.h"
#include "port/remake_icons.h"
#include "port/texture_packs.h"
#include "port/sound_pack.h"
#include "evt_asm.h"
#include "../archipelago/ttyd_ap.h"
#include "../archipelago/game_names.h"

#include <SDL3/SDL.h>
#include "../settings/file_util.h"
#include <aurora/aurora.h>
#include <aurora/dvd.h>
#include <dolphin/gx.h> // GXTexObj, for aurora/texture.hpp
#include <aurora/texture.hpp>
#include <zlib.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <new>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

// Aurora's start-up options (lib/internal.hpp): texture dumps can be turned
// on and off while the game runs (portModsSetTextureDumps).
namespace aurora {
extern AuroraConfig g_config;
}

// a game message's UTF-8 in the JP font's Shift-JIS (port/settings/tr.cpp): toGameText's on the JP build
std::string portTrJaMessage(const std::string& utf8);
// the same in the US and EU fonts' Latin-1, a letter past it as Paper Cut's bundled font's (port/include/port/font_ext.h)
std::string portTrUsMessage(const std::string& utf8);

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <dlfcn.h>
#endif


namespace {

// a UTF-8 path as a std::filesystem::path (a plain std::string's would be read in the ANSI code page on Windows:
// a user folder named José would become another folder)
std::filesystem::path u8Path(const std::string& s) {
  return std::filesystem::path(std::u8string(reinterpret_cast<const char8_t*>(s.data()), s.size()));
}

// --- mod.json: port/json.h's reader ---

using port_json::Json;
using port_json::parseJson;

// --- files: a folder, or a zip (stored or deflated entries, no zip64) ---

bool readHostFile(const std::string& path, std::vector<uint8_t>& out) {
  size_t size = 0;
  void* data = SDL_LoadFile(path.c_str(), &size);
  if (data == nullptr) {
    return false;
  }
  out.assign(static_cast<uint8_t*>(data), static_cast<uint8_t*>(data) + size);
  SDL_free(data);
  return true;
}

uint16_t le16(const uint8_t* p) { return uint16_t(p[0] | (p[1] << 8)); }
uint32_t le32(const uint8_t* p) { return uint32_t(p[0] | (p[1] << 8) | (p[2] << 16)) | (uint32_t(p[3]) << 24); }

struct ZipEntry {
  uint16_t method;
  uint32_t compressed;
  uint32_t size;
  uint32_t localHeader;
};

class Source {
public:
  // A folder (dir) or a zip file (path).
  static std::unique_ptr<Source> open(const std::string& path, bool isZip, std::string& error) {
    auto src = std::unique_ptr<Source>(new Source);
    src->mPath = path;
    src->mZip = isZip;
    // A damaged zip's sizes, or a huge folder, fail here (a bad_alloc caught),
    // never the start.
    try {
      if (isZip ? !src->readZip(error) : !src->readFolder(path, "", 0)) {
        return nullptr;
      }
    } catch (const std::bad_alloc&) {
      error = "damaged zip file (too big to read)";
      return nullptr;
    }
    // A zip of a folder: the mod (or a language pack, zipped with its folder as docs/LANGUAGE_PACKS.md says to
    // share one) is in its one top-level folder.
    if (src->mFiles.count("mod.json") == 0 && src->mFiles.count("lang/pack.txt") == 0) {
      std::string top;
      bool single = true;
      for (const auto& [name, size] : src->mFiles) {
        const size_t slash = name.find('/');
        const std::string first = slash == std::string::npos ? std::string() : name.substr(0, slash + 1);
        if (first.empty() || (!top.empty() && first != top)) {
          single = false;
          break;
        }
        top = first;
      }
      if (single && !top.empty() &&
          (src->mFiles.count(top + "mod.json") != 0 || src->mFiles.count(top + "lang/pack.txt") != 0)) {
        src->mPrefix = top;
      }
    }
    return src;
  }

  // Relative paths under dir ("overlay/"), with their sizes.
  std::vector<std::pair<std::string, uint32_t>> list(const std::string& dir) const {
    std::vector<std::pair<std::string, uint32_t>> out;
    const std::string full = mPrefix + dir;
    for (auto it = mFiles.lower_bound(full); it != mFiles.end() && it->first.compare(0, full.size(), full) == 0; ++it) {
      out.emplace_back(it->first.substr(mPrefix.size()), it->second);
    }
    return out;
  }
  bool has(const std::string& rel) const { return mFiles.count(mPrefix + rel) != 0; }
  uint32_t size(const std::string& rel) const {
    const auto it = mFiles.find(mPrefix + rel);
    return it == mFiles.end() ? 0 : it->second;
  }
  // Thread safe (overlay and texture reads come from Aurora's workers).
  bool read(const std::string& rel, std::vector<uint8_t>& out) const {
    if (!mZip) {
      return readHostFile(mPath + "/" + mPrefix + rel, out);
    }
    const auto it = mEntries.find(mPrefix + rel);
    return it != mEntries.end() && readZipEntry(it->second, out);
  }
  // A folder's file on disk, for streaming it instead of reading it whole.
  std::string hostPath(const std::string& rel) const { return mZip ? std::string() : mPath + "/" + mPrefix + rel; }
  const std::string& path() const { return mPath; }
  const std::string& prefix() const { return mPrefix; }
  bool zip() const { return mZip; }

private:
  std::string mPath;
  std::string mPrefix;
  bool mZip = false;
  uint64_t mSize = 0; // a zip's file size
  // the biggest file a mod's zip may hold (a disc file is at most a few hundred MB)
  static constexpr uint32_t kZipEntryMax = 1024u * 1024u * 1024u;
  std::map<std::string, uint32_t> mFiles; // relative path ('/'), size
  std::unordered_map<std::string, ZipEntry> mEntries;
  size_t mFolders = 0; // (readFolder's count)

  // Links (symlinks, junctions) are skipped: a loop would recurse until the
  // stack ran out. Capped as well: no deeper than 32 folders, and no more than
  // 200000 files and 20000 folders in all.
  bool readFolder(const std::string& root, const std::string& rel, int depth = 0) {
    static constexpr size_t kMaxFiles = 200000;
    if (depth > 32 || mFiles.size() >= kMaxFiles || mFolders >= 20000) {
      return true;
    }
    mFolders++;
    struct Ctx {
      Source* self;
      std::string root;
      std::string rel;
      std::vector<std::string> dirs;
    } ctx{this, root, rel, {}};
    const std::string dir = rel.empty() ? root : root + "/" + rel;
    auto cb = [](void* user, const char* dirname, const char* fname) -> SDL_EnumerationResult {
      auto* c = static_cast<Ctx*>(user);
      const std::string relPath = c->rel.empty() ? std::string(fname) : c->rel + "/" + fname;
      SDL_PathInfo info;
      const std::string full = std::string(dirname) + fname;
      if (!portPathIsLink(full.c_str()) && SDL_GetPathInfo(full.c_str(), &info)) {
        if (info.type == SDL_PATHTYPE_DIRECTORY) {
          c->dirs.push_back(relPath);
        } else if (info.type == SDL_PATHTYPE_FILE && info.size < 0xFFFFFFFFull) {
          c->self->mFiles[relPath] = uint32_t(info.size);
        }
      }
      return c->self->mFiles.size() < kMaxFiles ? SDL_ENUM_CONTINUE : SDL_ENUM_SUCCESS;
    };
    if (!SDL_EnumerateDirectory(dir.c_str(), cb, &ctx)) {
      return false;
    }
    for (const std::string& sub : ctx.dirs) {
      readFolder(root, sub, depth + 1);
    }
    return true;
  }

  bool readZip(std::string& error) {
    SDL_IOStream* io = SDL_IOFromFile(mPath.c_str(), "rb");
    if (io == nullptr) {
      error = "can't open the file";
      return false;
    }
    const Sint64 fileSize = SDL_GetIOSize(io);
    // The end-of-central-directory record: in the last 22 + 65535 bytes.
    const Sint64 tail = std::min<Sint64>(fileSize, 22 + 65535);
    std::vector<uint8_t> buf(size_t(tail > 0 ? tail : 0));
    bool ok = tail >= 22 && SDL_SeekIO(io, fileSize - tail, SDL_IO_SEEK_SET) >= 0 &&
              SDL_ReadIO(io, buf.data(), buf.size()) == buf.size();
    Sint64 eocd = -1;
    for (Sint64 i = Sint64(buf.size()) - 22; ok && i >= 0; i--) {
      if (le32(&buf[size_t(i)]) == 0x06054B50) {
        eocd = i;
        break;
      }
    }
    if (eocd < 0) {
      SDL_CloseIO(io);
      error = "not a zip file";
      return false;
    }
    const uint8_t* e = &buf[size_t(eocd)];
    const uint32_t count = le16(e + 10);
    const uint32_t cdSize = le32(e + 12);
    const uint32_t cdOffset = le32(e + 16);
    // (a damaged or hostile directory's sizes are checked against the file before anything is
    // allocated for them: a stray end record in a truncated download gives any size)
    if (cdOffset == 0xFFFFFFFF || Sint64(cdOffset) + Sint64(cdSize) > fileSize) {
      SDL_CloseIO(io);
      error = "zip64 or damaged zip file";
      return false;
    }
    mSize = uint64_t(fileSize);
    std::vector<uint8_t> cd(cdSize);
    ok = SDL_SeekIO(io, cdOffset, SDL_IO_SEEK_SET) >= 0 && SDL_ReadIO(io, cd.data(), cd.size()) == cd.size();
    SDL_CloseIO(io);
    if (!ok) {
      error = "zip64 or damaged zip file";
      return false;
    }
    size_t at = 0;
    for (uint32_t i = 0; i < count; i++) {
      if (at + 46 > cd.size() || le32(&cd[at]) != 0x02014B50) {
        error = "damaged zip directory";
        return false;
      }
      const uint8_t* h = &cd[at];
      const uint16_t flags = le16(h + 8);
      ZipEntry entry{le16(h + 10), le32(h + 20), le32(h + 24), le32(h + 42)};
      const uint16_t nameLen = le16(h + 28);
      const size_t next = at + 46 + nameLen + le16(h + 30) + le16(h + 32);
      if (next > cd.size()) {
        error = "damaged zip directory";
        return false;
      }
      std::string name(reinterpret_cast<const char*>(h + 46), nameLen);
      std::replace(name.begin(), name.end(), '\\', '/');
      at = next;
      if (name.empty() || name.back() == '/') {
        continue; // a folder
      }
      if ((flags & 1) != 0 || (entry.method != 0 && entry.method != 8) || entry.size == 0xFFFFFFFF) {
        error = "\"" + name + "\" is encrypted, zip64 or not deflated";
        return false;
      }
      // its data inside the file, and a size its data can give (deflate packs at most about
      // 1032 to 1; stored is as it is), no bigger than a mod's file can be: what a read
      // allocates is never more than that
      if (uint64_t(entry.localHeader) + 30 + entry.compressed > mSize ||
          (entry.method == 0 ? entry.size != entry.compressed
                             : uint64_t(entry.size) > uint64_t(entry.compressed) * 1032 + 1024) ||
          entry.size > kZipEntryMax) {
        error = "\"" + name + "\" is damaged (its sizes don't fit the zip)";
        return false;
      }
      mFiles[name] = entry.size;
      mEntries[name] = entry;
    }
    return true;
  }

  // Thread safe, and never throws: Aurora's texture workers and the DVD
  // overlay's thread read through it (a bad_alloc there was a terminate).
  bool readZipEntry(const ZipEntry& entry, std::vector<uint8_t>& out) const {
    try {
      return readZipEntryOrThrow(entry, out);
    } catch (const std::bad_alloc&) {
      out.clear();
      return false;
    }
  }

  bool readZipEntryOrThrow(const ZipEntry& entry, std::vector<uint8_t>& out) const {
    if (entry.size > kZipEntryMax || uint64_t(entry.localHeader) + 30 + entry.compressed > mSize) {
      return false;
    }
    if (entry.size == 0) {
      // an empty file (deflated or stored): nothing to inflate (zlib refuses
      // a null output buffer, which an empty vector's is)
      out.clear();
      return true;
    }
    SDL_IOStream* io = SDL_IOFromFile(mPath.c_str(), "rb");
    if (io == nullptr) {
      return false;
    }
    // (the file can have changed since its directory was read: its size checked again)
    if (Sint64(entry.localHeader) + 30 + Sint64(entry.compressed) > SDL_GetIOSize(io)) {
      SDL_CloseIO(io);
      return false;
    }
    uint8_t header[30];
    std::vector<uint8_t> data(entry.compressed);
    bool ok = SDL_SeekIO(io, entry.localHeader, SDL_IO_SEEK_SET) >= 0 && SDL_ReadIO(io, header, 30) == 30 &&
              le32(header) == 0x04034B50 &&
              SDL_SeekIO(io, Sint64(entry.localHeader) + 30 + le16(header + 26) + le16(header + 28), SDL_IO_SEEK_SET) >=
                  0 &&
              SDL_ReadIO(io, data.data(), data.size()) == data.size();
    SDL_CloseIO(io);
    if (!ok) {
      return false;
    }
    if (entry.method == 0) {
      out = std::move(data);
      return true;
    }
    out.resize(entry.size);
    z_stream z{};
    if (inflateInit2(&z, -MAX_WBITS) != Z_OK) {
      return false;
    }
    z.next_in = data.data();
    z.avail_in = uInt(data.size());
    z.next_out = out.data();
    z.avail_out = uInt(out.size());
    const int result = inflate(&z, Z_FINISH);
    inflateEnd(&z);
    return result == Z_STREAM_END && z.total_out == entry.size;
  }
};

// --- the mods ---

struct Option {
  std::string key, label, note;
  int type = PORT_MOD_OPTION_BOOL;
  int min = 0, max = 1, fallback = 0;
  bool nextStart = false;
  std::vector<std::string> choices;
  std::vector<const char*> choicePtrs;
  PortModOption info{};
};

// One thing a mod changes: what makes two mods' the same (a lower-case path,
// a texture's key, a patched address), and its name for display.
struct Change {
  std::string key, label;
  int kind = 0; // hooks: 0 pre, 1 post, 2 replace
};

struct Conflict {
  std::string what, other;
  PortModConflict info{};
};

struct Mod {
  std::string id, name, version, author, description, display, error;
  std::unique_ptr<Source> source; // NULL: built into the game, no folder
  bool enabled = true;
  PortModInfo info{};
  int files = 0, textures = 0, messages = 0, patches = 0;
  int applies = 0, appliedData = 0, appliedTweaks = 0, notApplied = 0; // mod.json "applies" (a code mod's import)
  std::string warning; // the first patch that could not be applied
  std::vector<std::unique_ptr<Option>> options;
  struct MapSpec {
    std::string name, init, files; // the map, its init script, another map's files
  };
  std::vector<MapSpec> maps;
  int scripts = 0;
  int mapEdits = 0;     // things its maps/*.json place (map edits)
  std::string mapsHash; // its maps/ files' CRC-32, for the online hello ("" none)
  bool luaHudOnline = false; // mod.json "lua": {"online": "hud"}
  int luaFiles = 0;          // lua/*.lua
  // What it changes (analyze()), and what another mod changes too.
  std::vector<Change> changes[PORT_MOD_CHANGE_COUNT];
  std::vector<Change> patchPlaces; // the addresses its patches wrote (apply)
  std::vector<std::unique_ptr<Conflict>> conflicts;
  // the mod manager: its icon (in the source), its name in the mods folder,
  // what it holds, a language pack only
  std::string icon, folder;
  unsigned kinds = 0;
  bool pack = false;
  int online = PORT_MOD_ONLINE_OWN;
  std::vector<std::string> startPaths; // its overlay files read only at the start (portModsReadAtStart), lower case
  int characterFiles = 0;              // its a/ files that win (characters' models and textures)
};

// A mod's code (a library in lib/<platform>/, or built into the game): it
// starts at the game's start and can't stop, so turning it on or off is
// noticed here and takes effect at the next start.
struct Code {
  bool running = false;
  std::string error;
};

std::string sUserPath;
std::string sModsDir;
std::string sDumpDir;
std::string sCachePath;
std::vector<std::unique_ptr<Mod>> sMods; // in order, the first winning
bool sDisabledAll;
bool sStarted; // the mods' code has been started (once, at the game's start)
bool sLive;    // portModsInit ran: changes are applied (else a preview: the launcher's)
// the files read only at the start (portModsReadAtStart), lower case: the mod whose copy wins, by id ("" none);
// as this start had them, and now
std::map<std::string, std::string> sStartWinners, sNowWinners;
bool sStartWinnersKept;
std::mutex sWinnersLock; // (sNowWinners: the game's file loads ask portModsOverlayOwner from their thread)
// the mods' a/ files (characters' models and textures), lower case: the mod whose copy wins (portModsCharacterOwner)
std::map<std::string, std::string> sCharacterFiles;
std::map<std::string, Code> sCode;        // by mod id
std::map<std::string, int> sOptionValues; // "id.key" -> value (mods/options.txt)
// Settings a mod's code added (papercut_mod_api.h's PcModSettingsApi), by mod id: added again to the mod
// each time the mods folder is read (a key its mod.json has is the mod.json's).
struct CodeOption {
  std::string key, label;
  int type, min, max, fallback;
  std::vector<std::string> choices;
};
std::map<std::string, std::vector<CodeOption>> sCodeOptions;

bool hasOption(const Mod& mod, const std::string& key) {
  return std::any_of(mod.options.begin(), mod.options.end(), [&](const auto& o) { return o->key == key; });
}

void addCodeOption(Mod& mod, const CodeOption& c) {
  if (hasOption(mod, c.key)) {
    return;
  }
  auto opt = std::make_unique<Option>();
  opt->key = c.key;
  opt->label = c.label.empty() ? c.key : c.label;
  opt->type = c.type;
  opt->min = c.min;
  opt->max = c.max;
  opt->fallback = c.fallback;
  opt->choices = c.choices;
  mod.options.push_back(std::move(opt));
}

void addCodeOptions(Mod& mod) {
  if (const auto it = sCodeOptions.find(mod.id); it != sCodeOptions.end()) {
    for (const CodeOption& c : it->second) {
      addCodeOption(mod, c);
    }
  }
}

// The applied set, with what earlier applies left behind (see the top).
struct OverlayFile {
  const Source* source;
  std::string rel;                            // in the source: "overlay/..."
  const std::vector<uint8_t>* bytes = nullptr; // or the host's own (sHostFiles)
  std::string host;                            // or a file on this device (a translation's: translations.h)
};
// Disc files the host itself adds (an Archipelago seed's), below every mod's.
std::map<std::string, std::vector<uint8_t>> sHostFiles; // disc path -> contents
std::vector<std::unique_ptr<Source>> sRetiredSources;
std::vector<std::unique_ptr<std::vector<OverlayFile>>> sOverlayGenerations;
std::vector<aurora::texture::ReplacementGroup> sTextureGroups;
// counts every change to the packs' registrations (portModsTexturesGeneration)
int sTexturesGeneration;
// language code ("" for all) -> tag -> text in the game's encoding
using Messages = std::unordered_map<std::string, std::unordered_map<std::string, std::string>>;
std::vector<std::unique_ptr<Messages>> sMessageGenerations;
Messages* sMessages;
std::mutex sMessageLock;

// Scripts: each apply's programs stay (a running script may be one of the
// last set's); the maps they give, by name.
struct ModMap {
  void* script = nullptr;
  std::string files; // the map whose files it reads, or empty
  std::string text;  // the map whose messages it reads, when not files' (portModsSetHostMapText)
};
std::vector<std::unique_ptr<port_evt::Program>> sPrograms;
std::map<std::string, ModMap> sMaps;
std::vector<std::pair<std::string, std::string>> sAliases; // "/m/gor_99/" -> "/m/gor_01/"...
// the host's maps' enemy set-up files ("/m/hei_w00/s"): never aliased, so the
// modes' rooms have the ground they borrow without its field enemies
std::vector<std::string> sNoSetup;
std::map<std::string, ModMap> sHostMaps; // the host's own new maps (the modes'), below every mod's
std::mutex sMapLock;

void* findExport(const std::string& name) {
#ifdef _WIN32
  return reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(nullptr), name.c_str()));
#else
  return dlsym(RTLD_DEFAULT, name.c_str());
#endif
}

// A script's game name (../archipelago/game_names.h: the randomizers' too)
bool gameName(const std::string& text, port_evt::Word& out, std::string& why) {
  void* p = nullptr;
  if (!portGameName(text, p, why)) {
    return false;
  }
  out = reinterpret_cast<port_evt::Word>(p);
  return true;
}
// Messages set by mods' code (api->setMessage): above every file's.
// msgSearch hands the game a pointer into the kept text, and some holders keep
// it while they are open (the battle command menu stores its rows' names and
// draws them every frame). So texts are kept by content: a text set again
// reuses its string (alternating texts don't grow anything), and a tag's
// texts go least recently set first only past kMessageKept, or past the total
// byte budget. A tag's current text is never freed.
// The budget and the tag limit are the mods' (Lua's ttyd.message, the code API's setMessage:
// portModsSetModMessage). Paper Cut's own texts (portModsSetMessage: the badge sets, PM64's moves and
// badges, the bosses' and post-game texts...) are outside both, so a mod that fills them never takes
// the port's own names away; theirs are bounded by the port's code itself, and the budget never frees one.
struct KeptMessage {
  const std::string* tag; // (the key in sCodeMessageText: unordered_map keys don't move)
  std::string text;
  bool mod; // set by a mod: counted in sKeptMessageBytes, and the budget may free it
};
std::unordered_map<std::string, const char*> sCodeMessages;
std::list<KeptMessage> sKeptMessages; // every tag's texts, least recently set first
// Per tag: its texts in sKeptMessages, least recently set first (back = current).
std::unordered_map<std::string, std::vector<std::list<KeptMessage>::iterator>> sCodeMessageText;
size_t sKeptMessageBytes = 0; // the mods' texts only
size_t sModMessageTags = 0;   // the tags a mod made (the port's own don't count)
constexpr size_t kMessageKept = 64;
constexpr size_t kMessageTags = 16384;
constexpr size_t kMessageMaxBytes = 64 * 1024;      // one text (a window shows a few KB at most)
constexpr size_t kMessageBudget = 16 * 1024 * 1024; // every mod's kept text together

struct OverlayHandle {
  SDL_IOStream* io = nullptr;
  std::vector<uint8_t> data;
  size_t pos = 0;
};

void* overlayOpen(void* userData) {
  const auto* file = static_cast<const OverlayFile*>(userData);
  auto* handle = new OverlayHandle;
  if (file->bytes != nullptr) {
    handle->data = *file->bytes;
    return handle;
  }
  if (file->source == nullptr) { // a translation's file (port/include/port/translations.h)
    handle->io = SDL_IOFromFile(file->host.c_str(), "rb");
    if (handle->io != nullptr) {
      return handle;
    }
    SDL_Log("translation: can't read %s", file->host.c_str());
    delete handle;
    return nullptr;
  }
  {
    // $TTYD_TRACE: each mod file the game opened, once (tests: a disc-file mod's file in use, not only installed)
    static const bool trace = getenv("TTYD_TRACE") != nullptr;
    static std::mutex traceLock;
    static std::unordered_map<std::string, bool> traced;
    if (trace) {
      std::lock_guard lock(traceLock);
      const std::string from = file->source->path();
      if (bool& seen = traced[from + "|" + file->rel]; !seen) {
        seen = true;
        printf("[trace] mod file %s from %s\n", file->rel.c_str(), from.substr(from.find_last_of("/\\") + 1).c_str());
        fflush(stdout);
      }
    }
  }
  const std::string host = file->source->hostPath(file->rel);
  if (!host.empty()) {
    handle->io = SDL_IOFromFile(host.c_str(), "rb");
    if (handle->io != nullptr) {
      return handle;
    }
  } else if (file->source->read(file->rel, handle->data)) {
    return handle;
  }
  SDL_Log("mods: can't read %s from %s", file->rel.c_str(), file->source->path().c_str());
  delete handle;
  return nullptr;
}

void overlayClose(void* h) {
  auto* handle = static_cast<OverlayHandle*>(h);
  if (handle->io != nullptr) {
    SDL_CloseIO(handle->io);
  }
  delete handle;
}

int64_t overlayRead(void* h, uint8_t* buf, size_t len) {
  auto* handle = static_cast<OverlayHandle*>(h);
  if (handle->io != nullptr) {
    const size_t n = SDL_ReadIO(handle->io, buf, len);
    return n == 0 && SDL_GetIOStatus(handle->io) == SDL_IO_STATUS_ERROR ? -1 : int64_t(n);
  }
  const size_t n = std::min(len, handle->data.size() - std::min(handle->pos, handle->data.size()));
  memcpy(buf, handle->data.data() + handle->pos, n);
  handle->pos += n;
  return int64_t(n);
}

int64_t overlaySeek(void* h, int64_t offset, int32_t whence) {
  auto* handle = static_cast<OverlayHandle*>(h);
  if (handle->io != nullptr) {
    return SDL_SeekIO(handle->io, offset, whence == 1 ? SDL_IO_SEEK_CUR : whence == 2 ? SDL_IO_SEEK_END : SDL_IO_SEEK_SET);
  }
  const int64_t base = whence == 1 ? int64_t(handle->pos) : whence == 2 ? int64_t(handle->data.size()) : 0;
  if (base + offset < 0) {
    return -1;
  }
  handle->pos = size_t(base + offset);
  return int64_t(handle->pos);
}

bool texturesVirtualRead(void* userData, const char* path, std::vector<uint8_t>& out) {
  return static_cast<const Source*>(userData)->read(path, out);
}

// The message folders' language codes, as mods name them.
std::string languageCode(const char* langDir) {
  if (langDir == nullptr) {
    return {};
  }
  const char* slash = strrchr(langDir, '/');
  std::string code = slash != nullptr ? slash + 1 : langDir;
  if (code == "msg") {
    return "JP"; // the JP build's folders: msg (Japanese), emsg (English)
  }
  if (code == "emsg") {
    return "EN";
  }
  return code;
}

// Strict UTF-8 with at least one letter past ASCII (no overlong forms, no
// surrogates): Shift-JIS or Latin-1 text is almost never that
bool utf8Text(const std::string& text) {
  bool high = false;
  for (size_t i = 0; i < text.size();) {
    const auto c = uint8_t(text[i]);
    if (c < 0x80) {
      i++;
      continue;
    }
    size_t len;
    unsigned cp;
    if (c >= 0xC2 && c <= 0xDF) {
      len = 2, cp = c & 0x1F;
    } else if (c >= 0xE0 && c <= 0xEF) {
      len = 3, cp = c & 0x0F;
    } else if (c >= 0xF0 && c <= 0xF4) {
      len = 4, cp = c & 0x07;
    } else {
      return false;
    }
    if (i + len > text.size()) {
      return false;
    }
    for (size_t k = 1; k < len; k++) {
      const auto t = uint8_t(text[i + k]);
      if ((t & 0xC0) != 0x80) {
        return false;
      }
      cp = (cp << 6) | (t & 0x3F);
    }
    if ((len == 3 && (cp < 0x800 || (cp >= 0xD800 && cp <= 0xDFFF))) || (len == 4 && (cp < 0x10000 || cp > 0x10FFFF))) {
      return false;
    }
    high = true;
    i += len;
  }
  return high;
}

// UTF-8 to the game's encoding: Latin-1 on the US and EU builds (their fonts'
// upper half), the JP font's Shift-JIS on the JP build (tr.cpp). Text that
// isn't UTF-8 is taken as already in the game's encoding (a mod's Shift-JIS
// message file on JP, a caller's portTrGame form) and kept as it is. Paper
// Cut's own texts come here as UTF-8 on every release (0.6.0: they reached the
// JP font as UTF-8 and showed as garbage, e.g. Goombella's Tattles of its own).
std::string toGameText(const std::string& text) {
  if (!utf8Text(text)) {
    return text;
  }
  if (strcmp(PORT_GAME_ID, "G8MJ01") == 0) {
    return portTrJaMessage(text);
  }
  // (Latin-1 where the font has the letter; a letter past it, Cyrillic or Korean, the bundled font's: tr.cpp)
  return portTrUsMessage(text);
}

// A mod's message as the game may use it: some messages are printf formats
// (the battle's announcements: sprintf(text, message, item name)), so of its
// conversions only the first %s or %d stays and any other % is escaped (a
// stray one would read a missing argument); and a '<' whose control tag never
// closes (cut short) becomes '[' so the game's parser doesn't run past the end;
// a page break (<p>) gets the key wait the game's own pages end with.
std::string safeMessage(const std::string& s) {
  std::string out;
  bool conversion = false;
  for (size_t i = 0; i < s.size(); i++) {
    const char c = s[i];
    const char next = i + 1 < s.size() ? s[i + 1] : 0;
    if (c == '%') {
      if (next == '%') {
        out += "%%";
        i++;
      } else if ((next == 's' || next == 'd') && !conversion) {
        conversion = true;
        out += c;
        out += next;
        i++;
      } else {
        out += "%%";
      }
      continue;
    }
    if (c == '<' && s.compare(i, 3, "<p>") == 0) {
      // A page: the game's texts end the one before with a key wait, "<k>\n<p>\n". A bare <p> after a
      // page's text made no page at all (its text ran on into the next), so the wait is put in.
      const size_t end = out.find_last_not_of(" \n");
      if (end != std::string::npos && (end < 2 || out.compare(end - 2, 3, "<k>") != 0)) {
        out.erase(end + 1);
        out += "\n<k>\n";
      }
      out += i + 3 >= s.size() || s[i + 3] == '\n' ? "<p>" : "<p>\n";
      i += 2;
      continue;
    }
    out += c == '<' && s.find('>', i) == std::string::npos ? '[' : c;
  }
  return out;
}

// A mod file's message as kept: a '<' whose control tag never closes (cut
// short) becomes '[' so the game's parser doesn't run past the end. Its %
// conversions are fitted to the game's own message when it is shown
// (portModsFitMessage), so a whole message file (a text pack) keeps every
// conversion the game's text has.
std::string closedTags(const std::string& s) {
  std::string out = s;
  for (size_t i = 0; i < out.size(); i++) {
    if (out[i] == '<' && out.find('>', i) == std::string::npos) {
      out[i] = '[';
    }
  }
  return out;
}

// the printf conversion at s[i] ('%'): its length (flags, width, precision, a letter), or 0
size_t conversionLength(const char* s, size_t i) {
  size_t j = i + 1;
  while (s[j] != '\0' && std::strchr("-+ #0", s[j]) != nullptr) {
    j++;
  }
  while (s[j] >= '0' && s[j] <= '9') {
    j++;
  }
  if (s[j] == '.') {
    j++;
    while (s[j] >= '0' && s[j] <= '9') {
      j++;
    }
  }
  return std::isalpha(uint8_t(s[j])) ? j + 1 - i : 0;
}

// A messages file: "[tag]" lines, each followed by its text up to the next
// one (the line break before the next tag isn't part of it). Lines before
// the first tag are comments.
int parseMessages(const std::vector<uint8_t>& bytes, std::unordered_map<std::string, std::string>& out) {
  std::string text(bytes.begin(), bytes.end());
  if (text.compare(0, 3, "\xEF\xBB\xBF") == 0) {
    text.erase(0, 3);
  }
  text.erase(std::remove(text.begin(), text.end(), '\r'), text.end());
  int count = 0;
  std::string tag, body;
  bool inEntry = false;
  auto flush = [&]() {
    if (inEntry) {
      if (!body.empty() && body.back() == '\n') {
        body.pop_back();
      }
      out[tag] = closedTags(toGameText(body));
      count++;
    }
  };
  size_t at = 0;
  while (at <= text.size()) {
    size_t eol = text.find('\n', at);
    if (eol == std::string::npos) {
      eol = text.size();
    }
    const std::string line = text.substr(at, eol - at);
    if (line.size() > 2 && line.front() == '[' && line.back() == ']' && line.find(' ') == std::string::npos) {
      flush();
      tag = line.substr(1, line.size() - 2);
      body.clear();
      inEntry = true;
    } else if (inEntry) {
      body += line;
      if (eol < text.size()) {
        body += '\n';
      }
    }
    at = eol + 1;
  }
  flush();
  return count;
}

std::string lower(std::string s) {
  for (char& c : s) {
    c = char(tolower(uint8_t(c)));
  }
  return s;
}

bool endsWith(const std::string& s, const char* suffix) {
  const size_t n = strlen(suffix);
  return s.size() >= n && lower(s.substr(s.size() - n)) == suffix;
}

// --- data patches ---
//
// A patches file: one "target = value" per line, '#' starting a comment.
//   target  a variable of the reflection table, then fields and indexes:
//           itemDataTable[ITEM_MUSHROOM].sell_price, unitdata_Mario.maxHp,
//           ItemWeaponData_Kinoko.damage_function_params[0]; [*] is every element
//   value   an integer (12, -3, 0x1F), a number (1.5), an enum constant
//           (ITEM_MUSHROOM), true/false, or "text" for a text field (a
//           message tag, a sound name)

std::unordered_map<std::string, const PortReflSymbol*> sSymbols;
std::unordered_map<std::string, long long> sEnums;
std::map<uint8_t*, std::vector<uint8_t>> sOriginal; // patched bytes as they were
std::deque<std::string> sPatchStrings;              // text the game now points at (never freed)

void indexReflection() {
  if (!sSymbols.empty()) {
    return;
  }
  for (int i = 0; i < portReflSymbolCount; i++) {
    sSymbols[portReflSymbols[i].name] = &portReflSymbols[i];
  }
  sSymbols["portCodeKnobs"] = portCodeKnobsSymbol(); // (a code mod's tweaks, port/include/port/code_knobs.h)
  for (int i = 0; i < portReflEnumCount; i++) {
    sEnums[portReflEnums[i].name] = portReflEnums[i].value;
  }
}

void restorePatched() {
  for (auto& [address, bytes] : sOriginal) {
    memcpy(address, bytes.data(), bytes.size());
  }
  sOriginal.clear();
}

void write(uint8_t* address, const void* data, size_t size) {
  if (sOriginal.count(address) == 0) {
    sOriginal[address].assign(address, address + size);
  }
  memcpy(address, data, size);
  // a REL's data: its fresh copy too, which each link of the REL starts from (port/include/port/rel_pc.h)
  if (auto* fresh = reinterpret_cast<uint8_t*>(portRelSnapshotAt(address, size))) {
    if (sOriginal.count(fresh) == 0) {
      sOriginal[fresh].assign(fresh, fresh + size);
    }
    memcpy(fresh, data, size);
  }
}

// The data a code mod's import names that the reflection table hasn't (a REL's, main.dol's other tables:
// port/include/port/code_import.h), found once each.
std::unordered_map<std::string, PortReflSymbol> sCodeSymbols;

const PortReflSymbol* findSymbol(const std::string& name, std::string& why) {
  if (const auto it = sSymbols.find(name); it != sSymbols.end()) {
    return it->second;
  }
  if (const auto it = sCodeSymbols.find(name); it != sCodeSymbols.end()) {
    return &it->second;
  }
  PortReflSymbol s{};
  std::string whyNot;
  if (!portCodeImportSymbol(name, &s, whyNot)) {
    why = name.find("::") != std::string::npos ? whyNot : "no game data called " + name + " (docs/MOD_DATA.md lists them)";
    return nullptr;
  }
  return &(sCodeSymbols[name] = s);
}

struct PatchValue {
  enum { Int, Real, Text } type = Int;
  long long i = 0;
  double f = 0;
  std::string s;
};

bool parseValue(const std::string& text, PatchValue& v, std::string& why) {
  if (text.size() >= 2 && text.front() == '"' && text.back() == '"') {
    v.type = PatchValue::Text;
    for (size_t k = 1; k + 1 < text.size(); k++) {
      if (text[k] == '\\' && k + 2 < text.size()) {
        const char e = text[++k];
        v.s += e == 'n' ? '\n' : e;
      } else {
        v.s += text[k];
      }
    }
    v.s = toGameText(v.s);
    return true;
  }
  if (text == "true" || text == "false") {
    v.i = text == "true";
    return true;
  }
  if (const auto it = sEnums.find(text); it != sEnums.end()) {
    v.i = it->second;
    return true;
  }
  char* end = nullptr;
  errno = 0;
  const long long i = strtoll(text.c_str(), &end, 0);
  if (end != text.c_str() && *end == '\0' && errno == 0) {
    v.i = i;
    return true;
  }
  const double f = strtod(text.c_str(), &end);
  if (end != text.c_str() && *end == '\0') {
    v.type = PatchValue::Real;
    v.f = f;
    return true;
  }
  why = "\"" + text + "\" is not a number, \"text\" or a known constant";
  return false;
}

// One element of the target: its address, kind and size.
struct Place {
  uint8_t* address;
  int kind;
  size_t size;
  const PortReflStruct* type;
};

// Splits "a[1].b[*]" into names and indexes ("" for none).
bool parseTarget(const std::string& text, std::vector<std::pair<std::string, std::string>>& parts) {
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find_first_of(".[", at);
    std::string name = text.substr(at, end == std::string::npos ? std::string::npos : end - at);
    std::string index;
    at = end == std::string::npos ? text.size() : end;
    if (at < text.size() && text[at] == '[') {
      const size_t close = text.find(']', at);
      if (close == std::string::npos) {
        return false;
      }
      index = text.substr(at + 1, close - at - 1);
      at = close + 1;
      if (index.empty()) {
        return false;
      }
    }
    if (name.empty()) {
      return false;
    }
    parts.emplace_back(name, index);
    if (at < text.size()) {
      if (text[at] != '.') {
        return false;
      }
      at++;
    }
  }
  return !parts.empty();
}

// The elements an index names, of count: [all] for "*".
bool resolveIndex(const std::string& index, int count, std::vector<int>& out, std::string& why) {
  out.clear();
  if (index.empty()) {
    if (count != 1) {
      why = "needs an index (0 to " + std::to_string(count - 1) + ", or *)";
      return false;
    }
    out.push_back(0);
    return true;
  }
  if (index == "*") {
    for (int i = 0; i < count; i++) {
      out.push_back(i);
    }
    return true;
  }
  PatchValue v;
  if (!parseValue(index, v, why) || v.type != PatchValue::Int) {
    why = "index " + index + " is not a number or a known constant";
    return false;
  }
  if (v.i < 0 || v.i >= count) {
    why = "index " + index + " is past the end (" + std::to_string(count) + ")";
    return false;
  }
  out.push_back(int(v.i));
  return true;
}

bool resolveTarget(const std::string& text, std::vector<Place>& places, std::string& why) {
  std::vector<std::pair<std::string, std::string>> parts;
  if (!parseTarget(text, parts)) {
    why = "\"" + text + "\" is not a target (name, name[index], name.field...)";
    return false;
  }
  const PortReflSymbol* s = findSymbol(parts[0].first, why);
  if (s == nullptr) {
    return false;
  }
  std::vector<int> indexes;
  if (!resolveIndex(parts[0].second, s->count, indexes, why)) {
    why = parts[0].first + " " + why;
    return false;
  }
  places.clear();
  for (int i : indexes) {
    places.push_back({static_cast<uint8_t*>(s->address) + size_t(i) * s->size, s->kind, s->size, s->type});
  }
  for (size_t p = 1; p < parts.size(); p++) {
    const auto& [name, index] = parts[p];
    std::vector<Place> next;
    for (const Place& place : places) {
      if (place.kind != PORT_REFL_STRUCT || place.type == nullptr) {
        why = parts[p - 1].first + " has no fields";
        return false;
      }
      const PortReflField* field = nullptr;
      for (int f = 0; f < place.type->fieldCount; f++) {
        if (name == place.type->fields[f].name) {
          field = &place.type->fields[f];
        }
      }
      if (field == nullptr) {
        why = std::string(place.type->name) + " has no field " + name;
        return false;
      }
      if (!resolveIndex(index, field->count, indexes, why)) {
        why = name + " " + why;
        return false;
      }
      for (int i : indexes) {
        next.push_back({place.address + field->offset + size_t(i) * field->size, field->kind, field->size, field->type});
      }
    }
    places = std::move(next);
  }
  return true;
}

bool store(const Place& place, const PatchValue& v, std::string& why) {
  switch (place.kind) {
  case PORT_REFL_UNSIGNED:
  case PORT_REFL_SIGNED: {
    if (v.type != PatchValue::Int) {
      why = "needs a whole number";
      return false;
    }
    if (place.size == 0 || place.size > 8) {
      why = "can't be changed by a patch (a whole number of " + std::to_string(place.size) + " bytes)";
      return false;
    }
    const int bits = int(place.size * 8);
    const bool fits = place.kind == PORT_REFL_UNSIGNED
                          ? v.i >= 0 && (bits >= 64 || v.i < (1LL << bits))
                          : bits >= 64 || (v.i >= -(1LL << (bits - 1)) && v.i < (1LL << (bits - 1)));
    // An unsigned field also takes a negative value's bits (e.g. -1 for 0xFFFF).
    // (64 bits: any negative value, without shifting into the sign bit)
    if (!fits && !(place.kind == PORT_REFL_UNSIGNED && v.i < 0 && (bits >= 64 || v.i >= -(1LL << (bits - 1))))) {
      why = std::to_string(v.i) + " does not fit in " + std::to_string(place.size) + " byte(s)";
      return false;
    }
    uint8_t bytes[8];
    const unsigned long long u = static_cast<unsigned long long>(v.i);
    for (size_t b = 0; b < place.size; b++) {
      bytes[b] = uint8_t(u >> (8 * b)); // little-endian hosts (every target the port builds for)
    }
    write(place.address, bytes, place.size);
    return true;
  }
  case PORT_REFL_FLOAT: {
    if (v.type == PatchValue::Text) {
      why = "needs a number";
      return false;
    }
    const double d = v.type == PatchValue::Real ? v.f : double(v.i);
    if (!std::isfinite(d) || (place.size == sizeof(float) && std::fabs(d) > 3.4e38)) {
      why = "needs a finite number"; // ("inf", "nan" or past a float: the game's maths would spread it)
      return false;
    }
    if (place.size != sizeof(float) && place.size != sizeof(double)) {
      why = "can't be changed by a patch (a number of " + std::to_string(place.size) + " bytes)";
      return false;
    }
    if (place.size == sizeof(float)) {
      const float f = float(d);
      write(place.address, &f, sizeof(f));
    } else {
      write(place.address, &d, sizeof(d));
    }
    return true;
  }
  case PORT_REFL_STRING: {
    if (v.type != PatchValue::Text) {
      why = "needs \"text\"";
      return false;
    }
    if (place.size != sizeof(const char*)) {
      why = "can't be changed by a patch (text in place)";
      return false;
    }
    sPatchStrings.push_back(v.s);
    const char* text = sPatchStrings.back().c_str();
    write(place.address, &text, sizeof(text));
    return true;
  }
  default:
    why = place.kind == PORT_REFL_STRUCT ? "is a group of fields: name one of them"
                                         : "can't be changed by a patch (a pointer)";
    return false;
  }
}

// Applies one patches file; returns the lines applied. The first problem
// goes to warning ("file:line: ..."). Each place written goes to changes (by
// address); with write false nothing is written and changes get the targets
// (by name: a mod turned off, the launcher's preview).
int applyPatchFile(const std::vector<uint8_t>& bytes, const std::string& name, std::string& warning,
                   std::vector<Change>& changes, bool write = true) {
  indexReflection();
  const std::string text(bytes.begin(), bytes.end());
  int applied = 0;
  int lineNo = 0;
  size_t at = 0;
  while (at < text.size()) {
    size_t eol = text.find('\n', at);
    if (eol == std::string::npos) {
      eol = text.size();
    }
    std::string line = text.substr(at, eol - at);
    at = eol + 1;
    lineNo++;
    // '#' outside quotes starts a comment
    bool quoted = false;
    for (size_t k = 0; k < line.size(); k++) {
      if (line[k] == '"') {
        quoted = !quoted;
      } else if (line[k] == '#' && !quoted) {
        line.resize(k);
        break;
      }
    }
    auto trim = [](std::string s) {
      const size_t b = s.find_first_not_of(" \t\r");
      const size_t e = s.find_last_not_of(" \t\r");
      return b == std::string::npos ? std::string() : s.substr(b, e - b + 1);
    };
    line = trim(line);
    if (line.empty()) {
      continue;
    }
    const size_t eq = line.find('=');
    std::string why;
    std::vector<Place> places;
    PatchValue value;
    bool ok = eq != std::string::npos;
    if (!ok) {
      why = "expected \"target = value\"";
    }
    std::string target = ok ? trim(line.substr(0, eq)) : std::string();
    target.erase(std::remove(target.begin(), target.end(), ' '), target.end());
    if (!write) {
      if (ok) {
        changes.push_back({target, target});
      }
      continue;
    }
    ok = ok && resolveTarget(target, places, why) && parseValue(trim(line.substr(eq + 1)), value, why);
    for (size_t p = 0; ok && p < places.size(); p++) {
      ok = store(places[p], value, why);
      if (!ok) {
        why = target + " " + why;
      }
    }
    if (ok) {
      applied++;
      for (const Place& place : places) {
        char key[32];
        std::snprintf(key, sizeof(key), "%p", static_cast<void*>(place.address));
        changes.push_back({key, target});
      }
    } else if (warning.empty()) {
      warning = name + ":" + std::to_string(lineNo) + ": " + why;
    }
  }
  return applied;
}

// What mod.json says: id, name, ..., options, the versions it is for.
void describe(Mod& m, const Json& root) {
  Mod* mod = &m;
  mod->id = root.str("id");
  mod->name = root.str("name");
  mod->version = root.str("version");
  mod->author = root.str("author");
  mod->description = root.str("description");
  mod->icon = root.str("icon"); // a PNG in the mod (the mod manager); else its icon.png
  // what a GameCube code mod's import made of it (mods_install.cpp writes it): {"data": N, "tweaks": M, "left": K}
  if (const Json* a = root.get("applies"); a != nullptr && a->type == Json::Object) {
    const auto count = [a](const char* key) {
      const Json* v = a->get(key);
      return v != nullptr && v->type == Json::Number && v->n >= 0 && v->n < 1e9 ? int(v->n) : 0;
    };
    mod->applies = 1;
    mod->appliedData = count("data");
    mod->appliedTweaks = count("tweaks");
    mod->notApplied = count("left");
  }
  if (mod->id.empty()) {
    mod->error = "mod.json has no \"id\"";
  } else if (mod->id == "." || mod->id == ".." ||
             std::any_of(mod->id.begin(), mod->id.end(), [](char c) {
               return static_cast<unsigned char>(c) < 0x20 || c == '/' || c == '\\' || c == ':';
             })) {
    // (the id names its folders: mods_data/<id>, the cache's mod_libs/<id>)
    mod->error = "mod.json's \"id\" can't be a folder's name (no / \\ or :)";
  }
  // "options": [{"key", "label", "type": "bool"|"int"|"choice", "default",
  // "min", "max", "choices": [...]}], for the mod's code (api->optionInt)
  if (const Json* options = root.get("options"); options != nullptr && options->type == Json::Array) {
    for (const Json& o : options->items) {
      auto opt = std::make_unique<Option>();
      opt->key = o.str("key");
      opt->label = o.str("label").empty() ? opt->key : o.str("label");
      opt->note = o.str("note");
      if (const Json* r = o.get("restart"); r != nullptr && r->type == Json::Bool) {
        opt->nextStart = r->b;
      }
      const std::string type = o.str("type");
      // a JSON number as an int: within int's range (1e20 cast was undefined), NaN 0
      auto toInt = [](const Json* v, int fallback) {
        if (v == nullptr || v->type != Json::Number || std::isnan(v->n)) {
          return fallback;
        }
        return int(std::clamp(v->n, -2147483647.0, 2147483647.0));
      };
      if (const Json* d = o.get("default"); d != nullptr) {
        opt->fallback = d->type == Json::Bool ? int(d->b) : toInt(d, 0);
      }
      if (type == "int") {
        opt->type = PORT_MOD_OPTION_INT;
        opt->min = toInt(o.get("min"), 0);
        opt->max = toInt(o.get("max"), 100);
        if (opt->min > opt->max) {
          std::swap(opt->min, opt->max);
        }
      } else if (type == "choice") {
        opt->type = PORT_MOD_OPTION_CHOICE;
        if (const Json* c = o.get("choices"); c != nullptr && c->type == Json::Array) {
          for (const Json& item : c->items) {
            opt->choices.push_back(item.s);
          }
        }
        opt->max = std::max(0, int(opt->choices.size()) - 1);
      }
      if (!opt->key.empty()) {
        mod->options.push_back(std::move(opt));
      }
    }
  }
  // "maps": {"gor_99": {"init": "script", "files": "gor_01"}} (or just the
  // init script's name): a map's init script, a new map's files
  if (const Json* maps = root.get("maps"); maps != nullptr && maps->type == Json::Object) {
    for (const auto& [name, spec] : maps->fields) {
      if (spec.type == Json::String) {
        mod->maps.push_back({name, spec.s, {}});
      } else if (spec.type == Json::Object) {
        mod->maps.push_back({name, spec.str("init"), spec.str("files")});
      }
    }
  }
  // "lua": {"online": "hud"}: its Lua only draws, so it may run online whatever the other player has
  if (const Json* lua = root.get("lua"); lua != nullptr && lua->type == Json::Object) {
    mod->luaHudOnline = lua->str("online") == "hud";
  }
  if (const Json* games = root.get("games"); games != nullptr && games->type == Json::Array) {
    bool found = false;
    for (const Json& g : games->items) {
      found |= g.type == Json::String && g.s == PORT_GAME_ID;
    }
    if (!found) {
      mod->error = std::string("is not for this version (") + PORT_GAME_ID + ")";
    }
  }
}

void readMod(const std::string& path, bool isZip, const std::string& display) {
  auto mod = std::make_unique<Mod>();
  mod->display = display;
  std::string error;
  mod->source = Source::open(path, isZip, error);
  std::vector<uint8_t> json;
  Json root;
  if (mod->source == nullptr) {
    mod->error = error.empty() ? "can't be read" : error;
  } else if (!mod->source->read("mod.json", json)) {
    std::vector<uint8_t> pack;
    if (!isZip && mod->source->read("lang/pack.txt", pack)) {
      // a language pack (docs/LANGUAGE_PACKS.md): listed by its folder's name, its pack.txt name= shown
      mod->pack = true;
      mod->id = display;
      const std::string text(pack.begin(), pack.end());
      for (size_t at = 0; at < text.size();) {
        size_t eol = text.find('\n', at);
        eol = eol == std::string::npos ? text.size() : eol;
        std::string line = text.substr(at, eol - at);
        at = eol + 1;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
          line.pop_back();
        }
        if (line.rfind("name=", 0) == 0) {
          mod->name = line.substr(5);
        }
      }
      mod->description = "A language pack for Paper Cut's own menus.";
    } else if (!isZip) {
      return; // a folder without mod.json isn't a mod (e.g. one being made, or a character pack)
    } else if (mod->source->has("character.txt")) {
      return; // a zipped character pack (char_pack_pc.c reads it: Play as's settings list it)
    } else {
      mod->error = "has no mod.json";
    }
  } else if (!parseJson(json, root, error) || root.type != Json::Object) {
    mod->error = "mod.json: " + (error.empty() ? std::string("not an object") : error);
  } else {
    describe(*mod, root);
  }
  if (mod->id.empty()) {
    mod->id = display; // to list it with its error
  }
  if (mod->name.empty()) {
    mod->name = mod->id;
  }
  mod->folder = display;
  if (mod->icon.empty() && mod->source != nullptr && mod->source->has("icon.png")) {
    mod->icon = "icon.png";
  }
  for (const auto& other : sMods) {
    if (other->id == mod->id && mod->error.empty()) {
      mod->error = "has the same id as " + other->display;
    }
  }
  addCodeOptions(*mod); // (the settings its code added)
  sMods.push_back(std::move(mod));
}

void scan() {
  std::vector<std::unique_ptr<Mod>> old = std::move(sMods);
  for (auto& mod : old) {
    if (mod->source != nullptr) {
      sRetiredSources.push_back(std::move(mod->source)); // open overlay files may still read it
    }
  }
  sMods.clear();
  SDL_CreateDirectory(sModsDir.c_str());
  std::vector<std::string> names;
  SDL_EnumerateDirectory(
      sModsDir.c_str(),
      [](void* user, const char*, const char* fname) -> SDL_EnumerationResult {
        static_cast<std::vector<std::string>*>(user)->emplace_back(fname);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  std::sort(names.begin(), names.end());
  for (const std::string& name : names) {
    const std::string path = sModsDir + "/" + name;
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(path.c_str(), &info)) {
      continue;
    }
    if (info.type == SDL_PATHTYPE_DIRECTORY) {
      readMod(path, false, name);
    } else if (endsWith(name, ".ttydmod") || endsWith(name, ".zip")) {
      readMod(path, true, name);
    }
  }
  // Mods built into the game without a folder of their own (iOS, where
  // the code has to be in the app): listed too.
  for (int i = 0; portModHostBuiltinId(i) != nullptr; i++) {
    const char* id = portModHostBuiltinId(i);
    if (std::none_of(sMods.begin(), sMods.end(), [&](const auto& m) { return m->id == id; })) {
      auto mod = std::make_unique<Mod>();
      const char* text = portModHostBuiltinJson(i);
      const std::vector<uint8_t> json(text, text + strlen(text));
      Json root;
      std::string error;
      if (parseJson(json, root, error) && root.type == Json::Object) {
        describe(*mod, root);
      }
      mod->id = id;
      if (mod->name.empty()) {
        mod->name = id;
      }
      mod->display = "(built in)";
      addCodeOptions(*mod); // (the settings its code added)
      sMods.push_back(std::move(mod));
    }
  }
  // mods.txt: the order, the first winning; "-" in front: turned off. Mods
  // it doesn't name yet go after the ones it does, turned on.
  std::vector<uint8_t> list;
  std::vector<std::unique_ptr<Mod>> ordered;
  if (readHostFile(sModsDir + "/mods.txt", list)) {
    std::string text(list.begin(), list.end());
    size_t at = 0;
    while (at < text.size()) {
      size_t eol = text.find('\n', at);
      if (eol == std::string::npos) {
        eol = text.size();
      }
      std::string line = text.substr(at, eol - at);
      at = eol + 1;
      while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
        line.pop_back();
      }
      if (line.empty() || line[0] == '#') {
        continue;
      }
      const bool off = line[0] == '-';
      const std::string id = off ? line.substr(1) : line;
      for (auto& mod : sMods) {
        if (mod != nullptr && mod->id == id) {
          mod->enabled = !off;
          ordered.push_back(std::move(mod));
          break;
        }
      }
    }
  }
  for (auto& mod : sMods) {
    if (mod != nullptr) {
      ordered.push_back(std::move(mod));
    }
  }
  sMods = std::move(ordered);
}

void writeList() {
  std::string text =
      "# The mods in order: the first wins over the ones after it.\n"
      "# A \"-\" in front of an id turns that mod off. The settings page (Mods) writes this file.\n";
  for (const auto& mod : sMods) {
    text += (mod->enabled ? "" : "-") + mod->id + "\n";
  }
  portfile::writeAll((sModsDir + "/mods.txt"), text.data(), text.size());
}

bool usable(const Mod& mod) { return mod.enabled && mod.error.empty() && !sDisabledAll; }

// Its library for this platform and version: lib/<platform>/<game ID>/ first
// (a mod built for each version, linked against that version's executable,
// as the Paper Cut packages hold all three), then lib/<platform>/ itself;
// *.dll|so|dylib, or "".
std::string libraryOf(const Mod& mod) {
  if (mod.source == nullptr) {
    return {};
  }
  const std::string base = std::string("lib/") + TTYD_MOD_PLATFORM + "/";
  for (const std::string& dir : {base + PORT_GAME_ID + "/", base}) {
    for (const auto& [rel, size] : mod.source->list(dir)) {
      const bool library = endsWith(rel, ".dll") || endsWith(rel, ".so") || endsWith(rel, ".dylib");
      // in lib/<platform>/ itself, not another version's folder below it
      if (library && rel.find('/', dir.size()) == std::string::npos) {
        return rel;
      }
    }
  }
  return {};
}

bool hasCode(const Mod& mod) { return portModHostHasBuiltin(mod.id.c_str()) || !libraryOf(mod).empty(); }

// At the game's start: each usable mod's code.
void startCode() {
  for (auto& m : sMods) {
    Mod& mod = *m;
    if (!usable(mod) || !hasCode(mod)) {
      continue;
    }
    const std::string dataDir = sUserPath + "/mods_data/" + mod.id;
    SDL_CreateDirectory((sUserPath + "/mods_data").c_str());
    const char* why;
    if (portModHostHasBuiltin(mod.id.c_str())) {
      why = portModHostStartBuiltin(mod.id.c_str(), dataDir.c_str());
    } else {
      // A zip's library is copied out to the cache first (it is loaded from disk).
      const std::string rel = libraryOf(mod);
      std::string path = mod.source->hostPath(rel);
      if (path.empty()) {
        const std::string dir = sCachePath + "/mod_libs/" + mod.id;
        SDL_CreateDirectory((sCachePath + "/mod_libs").c_str());
        SDL_CreateDirectory(dir.c_str());
        path = dir + "/" + rel.substr(rel.rfind('/') + 1);
        std::vector<uint8_t> bytes;
        if (!mod.source->read(rel, bytes) || !portfile::writeAll(path, bytes.data(), bytes.size())) {
          sCode[mod.id].error = "its library can't be copied out of the zip";
          continue;
        }
      }
      why = portModHostLoadLibrary(mod.id.c_str(), path.c_str(), dataDir.c_str());
    }
    sCode[mod.id].running = why == nullptr;
    sCode[mod.id].error = why != nullptr ? why : "";
    if (why != nullptr) {
      SDL_Log("mods: %s %s", mod.id.c_str(), why);
    }
  }
}

void readOptions() {
  std::vector<uint8_t> bytes;
  if (!readHostFile(sModsDir + "/options.txt", bytes)) {
    return;
  }
  std::string text(bytes.begin(), bytes.end());
  size_t at = 0;
  while (at < text.size()) {
    size_t eol = text.find('\n', at);
    if (eol == std::string::npos) {
      eol = text.size();
    }
    const std::string line = text.substr(at, eol - at);
    at = eol + 1;
    const size_t eq = line.find('=');
    if (eq != std::string::npos && line[0] != '#') {
      sOptionValues[line.substr(0, eq)] = atoi(line.c_str() + eq + 1);
    }
  }
}

void writeOptions() {
  std::string text = "# The mods' options (mod id.option = value); the settings page (Mods) writes this file.\n";
  for (const auto& [key, value] : sOptionValues) {
    text += key + "=" + std::to_string(value) + "\n";
  }
  portfile::writeAll((sModsDir + "/options.txt"), text.data(), text.size());
}

int optionValue(const Mod& mod, const Option& opt) {
  const auto it = sOptionValues.find(mod.id + "." + opt.key);
  const int v = it != sOptionValues.end() ? it->second : opt.fallback;
  return std::clamp(v, opt.min, opt.max);
}

// Map-scoped texture sets: a set applies only while the map's name matches
// its pattern ("muj_l1,muj_l2", "muj_l*": alternatives, with * and ?), and
// is registered as the map changes to one it matches and dropped as it
// leaves (Aurora keeps what it decoded until then). The host's own
// (portModsAddMapTexture: Luigi's faces) sit above every mod's global
// textures; a mod's textures/@<pattern>/ folders (~ for *, as folder names
// can't hold one) above the host's, so a mod can re-skin those too.
struct MapTexFile {
  std::string path;              // its virtual path; the last part is the pack name
  const void* data = nullptr;    // the host's bytes
  size_t size = 0;
  const Source* source = nullptr; // or a mod's file
};
struct MapTexSet {
  std::string pattern;
  int priority = 0;
  bool host = false;
  std::vector<std::unique_ptr<MapTexFile>> files;
  bool on = false;
  aurora::texture::ReplacementGroup group;
};
std::vector<std::unique_ptr<MapTexSet>> sMapTexSets;
std::string sMapTexMap; // the map the sets were last matched to

bool mapTexRead(void* userData, const char* path, std::vector<uint8_t>& out) {
  const auto* f = static_cast<const MapTexFile*>(userData);
  // Aurora asks for the texture by its own path, then for sidecar mips beside it
  // (<name>_mip1.png ...): a mod's file of that name, and none of the host's (its
  // bytes are the one image: served as a mip they were the wrong size)
  if (f->source != nullptr) {
    return f->source->read(path != nullptr ? std::string{path} : f->path, out);
  }
  if (path != nullptr && f->path != path) {
    return false;
  }
  const auto* p = static_cast<const uint8_t*>(f->data);
  out.assign(p, p + f->size);
  return true;
}

bool wildMatch(const char* p, const char* s) {
  for (; *p != '\0' && *p != ','; p++, s++) {
    if (*p == '*') {
      for (;; s++) {
        if (wildMatch(p + 1, s)) {
          return true;
        }
        if (*s == '\0') {
          return false;
        }
      }
    }
    if (*s == '\0' || (*p != '?' && *p != *s)) {
      return false;
    }
  }
  return *s == '\0';
}

// map: the map's name, then "#luigi" while Luigi is the player (mod_game_aurora.c).
// An alternative with a '#' is matched against all of it ("*#luigi": any map,
// with Luigi), any other against the name alone.
bool mapMatches(const std::string& pattern, const std::string& map) {
  const std::string name = map.substr(0, map.find('#'));
  for (size_t at = 0; at <= pattern.size();) {
    const size_t end = pattern.find(',', at);
    const bool flagged = pattern.substr(at, end == std::string::npos ? std::string::npos : end - at).find('#') !=
                         std::string::npos;
    if (wildMatch(pattern.c_str() + at, flagged ? map.c_str() : name.c_str())) {
      return true;
    }
    const size_t comma = pattern.find(',', at);
    if (comma == std::string::npos) {
      break;
    }
    at = comma + 1;
  }
  return false;
}

void mapTexOff(MapTexSet& set) {
  if (set.on) {
    aurora::texture::unregister_replacements(set.group);
    set.group.registrations.clear();
    set.on = false;
  }
}

void mapTexUpdate(const std::string& map) {
  sMapTexMap = map;
  for (auto& set : sMapTexSets) {
    const bool want = !map.empty() && !sDisabledAll && mapMatches(set->pattern, map);
    if (want && !set->on) {
      const aurora::texture::ReplacementOptions options{.priority = set->priority};
      for (auto& f : set->files) {
        const auto reg = aurora::texture::register_virtual_replacement(f->path, {mapTexRead, f.get()}, options);
        if (reg.id != 0) {
          set->group.registrations.push_back(reg);
        }
      }
      set->on = true;
      sTexturesGeneration++;
      SDL_Log("mods: map %s: texture set %s on (%d textures)", map.c_str(), set->pattern.c_str(),
              int(set->group.registrations.size()));
    } else if (!want && set->on) {
      mapTexOff(*set);
      sTexturesGeneration++;
    }
  }
}

bool isTextureFile(const std::string& rel) {
  const std::string name = lower(rel);
  return (endsWith(name, ".png") || endsWith(name, ".dds")) && name.find("_mip") == std::string::npos;
}

// "textures/@muj_l~/tex1_..." -> "muj_l*" (else "")
std::string mapTexPattern(const std::string& rel) {
  if (rel.compare(0, 10, "textures/@") != 0) {
    return {};
  }
  const size_t slash = rel.find('/', 10);
  if (slash == std::string::npos) {
    return {};
  }
  std::string pattern = rel.substr(10, slash - 10);
  std::replace(pattern.begin(), pattern.end(), '~', '*');
  return pattern;
}

// The loose folder's files and folders, but not the HD textures' (textures/_hd: their set is registered by
// portHdTexturesRegister, below the player's own packs, and only the one chosen) or the remake icons'
// (textures/_remake: portRemakeIconsRegister)
bool readLooseTexture(void* user, const char* path, std::vector<uint8_t>& out) {
  out = portfile::readAll(*static_cast<const std::string*>(user) + "/" + path);
  return !out.empty();
}

aurora::texture::ReplacementGroup looseTextures(const std::string& root) {
  SDL_PathInfo info;
  if (!SDL_GetPathInfo((root + "/" PORT_HD_FOLDER).c_str(), &info) &&
      !SDL_GetPathInfo((root + "/" PORT_REMAKE_FOLDER).c_str(), &info)) {
    return aurora::texture::load_replacement_directory(u8Path(root), {.priority = 0}); // (as before)
  }
  static std::string sRoot;
  sRoot = root;
  aurora::texture::ReplacementGroup group;
  std::vector<std::string> names; // (the folder's own entries, not below)
  SDL_EnumerateDirectory(
      root.c_str(),
      [](void* user, const char*, const char* name) {
        static_cast<std::vector<std::string>*>(user)->push_back(name);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  std::sort(names.begin(), names.end());
  for (const std::string& name : names) {
    if (name == PORT_HD_FOLDER || name == PORT_REMAKE_FOLDER) {
      continue;
    }
    if (SDL_GetPathInfo((root + "/" + name).c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY) {
      auto sub = aurora::texture::load_replacement_directory(u8Path(root + "/" + name), {.priority = 0});
      group.registrations.insert(group.registrations.end(), sub.registrations.begin(), sub.registrations.end());
    } else if (isTextureFile(name)) {
      const auto reg = aurora::texture::register_virtual_replacement(name, {readLooseTexture, &sRoot}, {.priority = 0});
      if (reg.id != 0) {
        group.registrations.push_back(reg);
      }
    }
  }
  return group;
}

// Sound packs (port/include/port/sound_pack.h): each mod's sounds/ files by the game's sound name (the file's own
// name, any case, its extension off), the higher mod first; read when the game first plays one
struct SoundFile {
  const Source* source;
  std::string rel;
};
std::map<std::string, SoundFile> sSounds;
PortSoundPackSource sSoundSource;

std::string soundKey(const std::string& name) {
  std::string key = name;
  for (char& c : key) {
    c = char(std::toupper(static_cast<unsigned char>(c)));
  }
  return key;
}

int soundHas(const char* name) { return sSounds.count(soundKey(name)) != 0 ? 1 : 0; }

unsigned char* soundRead(const char* name, size_t* size) {
  const auto it = sSounds.find(soundKey(name));
  std::vector<uint8_t> bytes;
  if (it == sSounds.end() || !it->second.source->read(it->second.rel, bytes) || bytes.empty()) {
    return nullptr;
  }
  auto* out = static_cast<unsigned char*>(std::malloc(bytes.size()));
  if (out != nullptr) {
    std::memcpy(out, bytes.data(), bytes.size());
    *size = bytes.size();
  }
  return out;
}

void applySounds() {
  sSounds.clear();
  for (size_t i = 0; i < sMods.size() && !sDisabledAll; i++) {
    Mod& mod = *sMods[i];
    if (!usable(mod) || mod.source == nullptr) {
      continue;
    }
    for (const auto& [rel, size] : mod.source->list("sounds/")) {
      const size_t slash = rel.find_last_of('/');
      std::string file = slash == std::string::npos ? rel : rel.substr(slash + 1);
      const size_t dot = file.find_last_of('.');
      if (dot == std::string::npos || soundKey(file.substr(dot)) != ".WAV") {
        continue;
      }
      sSounds.emplace(soundKey(file.substr(0, dot)), SoundFile{mod.source.get(), rel}); // (the higher mod's kept)
    }
  }
  sSoundSource.has = soundHas;
  sSoundSource.read = soundRead;
  sSoundSource.generation++;
  portSoundPackSetSource(&sSoundSource);
  if (!sSounds.empty()) {
    std::printf("[mods] sound packs: %zu sounds replaced\n", sSounds.size());
    std::fflush(stdout);
  }
}

// Textures: priority by order; the loose folder below every mod.
void applyTextures() {
  for (auto& group : sTextureGroups) {
    aurora::texture::unregister_replacements(group);
  }
  sTextureGroups.clear();
  // the mods' map-scoped sets are made again; the host's stay, off until the next match
  for (auto& set : sMapTexSets) {
    mapTexOff(*set);
  }
  std::erase_if(sMapTexSets, [](const std::unique_ptr<MapTexSet>& set) { return !set->host; });
  if (!sDisabledAll) {
    // (the texture pack list, Experimental: each pack of the folder on or off, zips, compressed for the GPU;
    // port/settings/features/texture_packs.cpp. Else the folder as before.)
    sTextureGroups.push_back(portTexPacksActive() ? portTexPacksGroup(sUserPath + "/textures")
                                                  : looseTextures(sUserPath + "/textures"));
  }
  portHdTexturesRegister(); // the HD textures prepared from the disc, below all of these (Labs)
  portRemakeIconsRegister(); // the remake's icons, above the HD textures (same priority, later wins)
  portRemakeUiRegister(); // the remake's menus and windows, beside its icons
  for (size_t i = 0; i < sMods.size(); i++) {
    Mod& mod = *sMods[i];
    if (!usable(mod) || mod.source == nullptr) {
      continue;
    }
    const aurora::texture::ReplacementOptions options{.priority = int32_t(1000 - i)};
    aurora::texture::ReplacementGroup group;
    mod.textures = 0;
    const auto list = mod.source->list("textures/");
    bool scoped = false;
    for (const auto& [rel, size] : list) {
      scoped = scoped || !mapTexPattern(rel).empty();
    }
    const std::string host = mod.source->hostPath("textures");
    if (!host.empty() && !scoped) {
      SDL_PathInfo info;
      if (SDL_GetPathInfo(host.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY) {
        group = aurora::texture::load_replacement_directory(u8Path(host), options);
      }
    } else {
      for (const auto& [rel, size] : list) {
        if (!isTextureFile(rel)) {
          continue;
        }
        const std::string pattern = mapTexPattern(rel);
        if (!pattern.empty()) {
          MapTexSet* set = nullptr;
          for (auto& s : sMapTexSets) {
            if (!s->host && s->pattern == pattern && s->priority == int(2000 - i)) {
              set = s.get();
            }
          }
          if (set == nullptr) {
            sMapTexSets.push_back(std::make_unique<MapTexSet>());
            set = sMapTexSets.back().get();
            set->pattern = pattern;
            set->priority = int(2000 - i);
          }
          auto f = std::make_unique<MapTexFile>();
          f->path = rel;
          f->source = mod.source.get();
          set->files.push_back(std::move(f));
          mod.textures++;
          continue;
        }
        const auto reg = aurora::texture::register_virtual_replacement(
            rel, {texturesVirtualRead, const_cast<Source*>(mod.source.get())}, options);
        if (reg.id != 0) {
          group.registrations.push_back(reg);
        }
      }
    }
    mod.textures += int(group.registrations.size());
    sTextureGroups.push_back(std::move(group));
  }
  mapTexUpdate(sMapTexMap);
  sTexturesGeneration++;
}

void analyze();
void publish();

// Lua mods: each usable mod's lua/ files, for the Lua host (live) or just
// the set's hash (the launcher's, for the online hello).
void applyLua() {
  std::vector<PortLuaModSpec> specs;
  for (auto& m : sMods) {
    Mod& mod = *m;
    mod.luaFiles = 0;
    if (mod.source == nullptr) {
      continue;
    }
    PortLuaModSpec spec;
    for (const auto& [rel, size] : mod.source->list("lua/")) {
      std::vector<uint8_t> bytes;
      if (endsWith(rel, ".lua") && mod.source->read(rel, bytes)) {
        spec.files[rel].assign(bytes.begin(), bytes.end());
        mod.luaFiles++;
      }
    }
    if (!usable(mod) || spec.files.count("lua/main.lua") == 0) {
      continue;
    }
    spec.id = mod.id;
    spec.name = mod.name;
    spec.folder = mod.source->hostPath("");
    if (!spec.folder.empty() && spec.folder.back() == '/') {
      spec.folder.pop_back();
    }
    spec.hudOnline = mod.luaHudOnline;
    for (const auto& opt : mod.options) {
      spec.options += opt->key + "=" + std::to_string(optionValue(mod, *opt)) + "\n";
    }
    specs.push_back(std::move(spec));
  }
  portLuaSetMods(std::move(specs)); // (the launcher never runs a frame: only its hash counts there)
}

// Disc files: the first mod with a path wins, then the host's own files (portModsSetHostFile), then the player's
// translation. Alone (portModsHostFilesApply) when only the host's files changed: no mods folder scan, no texture
// re-register and no texture cache flush (a Super Paper Mario model handed over did a whole portModsReload, up to
// seven in a room's first frames with the Pixl party on: every texture of the room made again on a phone)
void applyOverlay() {
  auto files = std::make_unique<std::vector<OverlayFile>>();
  std::unordered_map<std::string, size_t> byPath; // lower-case disc path
  std::vector<AuroraOverlayFile> overlay;
  std::map<std::string, std::string> winners, characters;
  for (auto& mod : sMods) {
    mod->files = 0;
    mod->startPaths.clear();
    mod->characterFiles = 0;
    if (mod->source == nullptr) {
      continue;
    }
    const bool use = usable(*mod);
    for (const auto& [rel, size] : mod->source->list("overlay/")) {
      const std::string disc = lower(rel.substr(strlen("overlay")));
      if (portModsReadAtStart(disc.c_str())) {
        mod->startPaths.push_back(disc); // (an off mod's too: turned on, they wait for the next start)
        if (use) {
          winners.emplace(disc, mod->id);
        }
      }
      if (use && byPath.emplace(disc, files->size()).second) {
        files->push_back({mod->source.get(), rel});
        overlay.push_back({nullptr, nullptr, size});
        mod->files++;
        if (disc.rfind("/a/", 0) == 0) {
          characters.emplace(disc, mod->id); // (a character's model or textures: portModsCharacterOwner)
          mod->characterFiles++;
        }
      }
    }
  }
  {
    std::lock_guard lock(sWinnersLock);
    sNowWinners.swap(winners);
    sCharacterFiles.swap(characters);
  }
  for (const auto& [path, bytes] : sHostFiles) {
    if (byPath.emplace(lower(path), files->size()).second) {
      files->push_back({nullptr, "overlay" + path, &bytes});
      overlay.push_back({nullptr, nullptr, bytes.size()});
    }
  }
  // The player's translation (port/include/port/translations.h): below every mod and the host's own files,
  // so a mod's text still wins where it has the file. Read from the translation's folder when opened.
  for (int i = 0, n = portTranslationOverlayCount(); i < n; i++) {
    const char* path = nullptr;
    const char* host = nullptr;
    uint64_t size = 0;
    if (portTranslationOverlayFile(i, &path, &size, &host) && byPath.emplace(lower(path), files->size()).second) {
      files->push_back({nullptr, std::string("overlay") + path, nullptr, host});
      overlay.push_back({nullptr, nullptr, static_cast<size_t>(size)});
    }
  }
  for (size_t i = 0; i < overlay.size(); i++) {
    overlay[i].userData = &(*files)[i];
  }
  std::vector<std::string> discPaths(files->size());
  for (size_t i = 0; i < files->size(); i++) {
    discPaths[i] = (*files)[i].rel.substr(strlen("overlay"));
    overlay[i].fileName = discPaths[i].c_str();
  }
  static const AuroraOverlayCallbacks kCallbacks = {overlayOpen, overlayClose, overlayRead, overlaySeek};
  aurora_dvd_overlay_callbacks(&kCallbacks);
  aurora_dvd_overlay_files(overlay.data(), overlay.size(), nullptr);
  sOverlayGenerations.push_back(std::move(files));
}

void apply() {
  applyLua();
  if (!sLive) {
    analyze(); // the launcher's preview: nothing is applied
    publish();
    return;
  }
  for (auto& mod : sMods) {
    mod->textures = mod->messages = 0;
  }
  applyOverlay();

  applyTextures();
  applySounds();

  // Messages: the first mod with a tag wins.
  auto messages = std::make_unique<Messages>();
  for (auto it = sMods.rbegin(); it != sMods.rend(); ++it) {
    Mod& mod = **it;
    if (!usable(mod) || mod.source == nullptr) {
      continue;
    }
    for (const auto& [rel, size] : mod.source->list("messages/")) {
      if (!endsWith(rel, ".txt")) {
        continue;
      }
      const std::string inner = rel.substr(strlen("messages/"));
      const size_t slash = inner.find('/');
      const std::string lang = slash == std::string::npos ? std::string() : inner.substr(0, slash);
      std::vector<uint8_t> bytes;
      if (mod.source->read(rel, bytes)) {
        mod.messages += parseMessages(bytes, (*messages)[lang]);
      }
    }
  }
  {
    std::lock_guard lock(sMessageLock);
    sMessages = messages.get();
    sMessageGenerations.push_back(std::move(messages));
  }

  // Data patches: the original values back, then every mod's from the
  // last to the first, so the first wins.
  restorePatched();
  for (auto it = sMods.rbegin(); it != sMods.rend(); ++it) {
    Mod& mod = **it;
    mod.patches = 0;
    mod.warning.clear();
    mod.patchPlaces.clear();
    if (!usable(mod) || mod.source == nullptr) {
      continue;
    }
    for (const auto& [rel, size] : mod.source->list("patches/")) {
      std::vector<uint8_t> bytes;
      if (endsWith(rel, ".txt") && mod.source->read(rel, bytes)) {
        mod.patches += applyPatchFile(bytes, rel, mod.warning, mod.patchPlaces);
      }
    }
  }

  // Scripts: each mod's evt/*.evt, assembled and linked; the maps they give,
  // the first mod's winning.
  std::map<std::string, ModMap> maps;
  for (auto& mod : sMods) {
    mod->scripts = 0;
    if (!usable(*mod) || mod->source == nullptr) {
      continue;
    }
    auto program = std::make_unique<port_evt::Program>();
    bool any = false;
    for (const auto& [rel, size] : mod->source->list("evt/")) {
      std::vector<uint8_t> bytes;
      if (!endsWith(rel, ".evt") || !mod->source->read(rel, bytes)) {
        continue;
      }
      std::string error;
      if (!program->add(std::string(bytes.begin(), bytes.end()), rel, error)) {
        SDL_Log("mods: %s: %s", mod->id.c_str(), error.c_str());
        if (mod->warning.empty()) {
          mod->warning = error;
        }
      }
      any = true;
    }
    if (!any) {
      continue;
    }
    std::vector<std::string> errors;
    program->link(gameName, errors);
    for (const std::string& e : errors) {
      SDL_Log("mods: %s: %s", mod->id.c_str(), e.c_str());
    }
    if (!errors.empty() && mod->warning.empty()) {
      mod->warning = errors[0];
    }
    mod->scripts = int(program->size());
    for (const Mod::MapSpec& m : mod->maps) {
      void* script = m.init.empty() ? nullptr : program->find(m.init);
      if (!m.init.empty() && script == nullptr) {
        SDL_Log("mods: %s: map %s: no script %s", mod->id.c_str(), m.name.c_str(), m.init.c_str());
        continue;
      }
      maps.emplace(m.name, ModMap{script, m.files});
    }
    sPrograms.push_back(std::move(program));
  }
  // Map edits: each mod's maps/*.json (port/include/port/map_edits.h), in
  // the mods' order; the room runtime has them from the next room.
  portMapEditsBegin();
  for (auto& mod : sMods) {
    mod->mapEdits = 0;
    mod->mapsHash.clear();
    if (!usable(*mod) || mod->source == nullptr) {
      continue;
    }
    uLong crc = crc32(0L, Z_NULL, 0);
    bool any = false;
    for (const auto& [rel, size] : mod->source->list("maps/")) {
      std::vector<uint8_t> bytes;
      if (!endsWith(rel, ".json") || !mod->source->read(rel, bytes)) {
        continue;
      }
      any = true;
      crc = crc32(crc, reinterpret_cast<const Bytef*>(rel.data()), uInt(rel.size()));
      crc = crc32(crc, bytes.data(), uInt(bytes.size()));
      std::string room;
      std::vector<PortMapThing> things;
      std::vector<std::string> errors;
      portMapEditsParse(std::string(bytes.begin(), bytes.end()), rel, room, things, errors);
      for (const std::string& e : errors) {
        SDL_Log("mods: %s: %s", mod->id.c_str(), e.c_str());
      }
      if (!errors.empty() && mod->warning.empty()) {
        mod->warning = errors[0];
      }
      for (const PortMapThing& t : things) {
        portMapEditsAdd(mod->id.c_str(), room.c_str(), &t);
      }
      mod->mapEdits += int(things.size());
    }
    if (any) {
      char hex[16];
      std::snprintf(hex, sizeof(hex), "%08lx", (unsigned long)crc);
      mod->mapsHash = hex;
    }
  }
  portMapEditsCommit();
  for (const auto& [name, map] : sHostMaps) {
    maps.emplace(name, map); // below every mod's
  }
  {
    std::lock_guard lock(sMapLock);
    sMaps = std::move(maps);
    sAliases.clear();
    sNoSetup.clear();
    for (const auto& [name, m] : sMaps) {
      if (!m.files.empty()) {
        if (const auto host = sHostMaps.find(name); host != sHostMaps.end() && host->second.script == m.script) {
          sNoSetup.push_back("m/" + name + "/s");
        }
        sAliases.push_back({"/m/" + name + "/", "/m/" + m.files + "/"});
        sAliases.push_back({"/b/" + name + ".", "/b/" + m.files + "."});
        // its text too: the game loads a map's messages by the map's name
        // (msg/US/tik_02.txt), and its scripts and battles print them
        sAliases.push_back({"/" + name + ".txt", "/" + (m.text.empty() ? m.files : m.text) + ".txt"});
      }
    }
  }

  analyze();
  publish();
}

// What a mod holds (the mod manager's badges), and so what online play asks
// of it: textures and a language pack only draw (each player's own); Lua
// alone runs by the Lua mods' hash; anything else every player needs on.
void classify(Mod& mod) {
  mod.kinds = 0;
  if (mod.source != nullptr) {
    const auto any = [&](const char* dir) { return !mod.source->list(dir).empty(); };
    mod.kinds |= any("overlay/") ? PORT_MOD_KIND_FILES : 0;
    mod.kinds |= any("textures/") ? PORT_MOD_KIND_TEXTURES : 0;
    mod.kinds |= any("messages/") ? PORT_MOD_KIND_TEXT : 0;
    mod.kinds |= any("patches/") ? PORT_MOD_KIND_DATA : 0;
    mod.kinds |= any("evt/") || !mod.maps.empty() ? PORT_MOD_KIND_SCRIPTS : 0;
    mod.kinds |= any("maps/") ? PORT_MOD_KIND_MAPS : 0;
    mod.kinds |= any("sounds/") ? PORT_MOD_KIND_SOUNDS : 0;
    mod.kinds |= any("creations/") ? PORT_MOD_KIND_CREATIONS : 0;
    mod.kinds |= mod.source->has("lua/main.lua") ? PORT_MOD_KIND_LUA : 0;
    mod.kinds |= mod.source->has("lang/pack.txt") ? PORT_MOD_KIND_LANG : 0;
  }
  mod.kinds |= hasCode(mod) ? PORT_MOD_KIND_CODE : 0;
  // (a sound pack is heard only, and creations are only offered in their lists: each player's own online)
  const unsigned drawOnly =
      PORT_MOD_KIND_TEXTURES | PORT_MOD_KIND_LANG | PORT_MOD_KIND_SOUNDS | PORT_MOD_KIND_CREATIONS;
  mod.online = (mod.kinds & ~drawOnly) == 0                     ? PORT_MOD_ONLINE_OWN
               : (mod.kinds & ~(drawOnly | PORT_MOD_KIND_LUA)) == 0 ? PORT_MOD_ONLINE_LUA
                                                                    : PORT_MOD_ONLINE_SHARED;
}

// Each mod's info for the settings page (and the log).
void publish() {
  for (auto& mod : sMods) {
    int code = PORT_MOD_CODE_NONE;
    const char* codeError = nullptr;
    if (hasCode(*mod)) {
      const auto it = sCode.find(mod->id);
      const bool running = it != sCode.end() && it->second.running;
      if (it != sCode.end() && !it->second.error.empty()) {
        code = PORT_MOD_CODE_FAILED;
        codeError = it->second.error.c_str();
      } else if (running) {
        code = usable(*mod) ? PORT_MOD_CODE_RUNNING : PORT_MOD_CODE_STOPS_NEXT_START;
      } else {
        code = usable(*mod) && sStarted ? PORT_MOD_CODE_STARTS_NEXT_START : PORT_MOD_CODE_OFF;
      }
    }
    for (auto& opt : mod->options) {
      opt->choicePtrs.clear();
      for (const auto& c : opt->choices) {
        opt->choicePtrs.push_back(c.c_str());
      }
      opt->info = {opt->key.c_str(), opt->label.c_str(), opt->type, opt->min, opt->max, optionValue(*mod, *opt),
                   int(opt->choicePtrs.size()), opt->choicePtrs.data(), opt->note.c_str(),
                   std::clamp(opt->fallback, opt->min, opt->max), opt->nextStart ? 1 : 0};
    }
    classify(*mod);
    mod->info = {mod->id.c_str(), mod->name.c_str(), mod->version.c_str(), mod->author.c_str(),
                 mod->description.c_str(), mod->display.c_str(), mod->error.empty() ? nullptr : mod->error.c_str(),
                 mod->enabled ? 1 : 0, mod->files, mod->textures, mod->messages, mod->patches,
                 mod->warning.empty() ? nullptr : mod->warning.c_str(), code, codeError, int(mod->options.size()),
                 mod->luaFiles, mod->kinds, mod->pack ? 1 : 0, mod->online,
                 mod->source != nullptr ? mod->folder.c_str() : "",
                 mod->applies, mod->appliedData, mod->appliedTweaks, mod->notApplied};
    if (usable(*mod)) {
      const std::string scripts = (mod->scripts ? ", " + std::to_string(mod->scripts) + " scripts" : "") +
                                  (mod->mapEdits ? ", " + std::to_string(mod->mapEdits) + " map edits" : "");
      SDL_Log("mods: %s%s%s: %d files, %d textures, %d messages, %d patches%s", mod->id.c_str(),
              mod->version.empty() ? "" : " ", mod->version.c_str(), mod->files, mod->textures, mod->messages,
              mod->patches, scripts.c_str());
      if (!mod->warning.empty()) {
        SDL_Log("mods: %s: %s", mod->id.c_str(), mod->warning.c_str());
      }
    } else if (!mod->error.empty()) {
      SDL_Log("mods: %s %s", mod->display.c_str(), mod->error.c_str());
    }
  }
}

// --- what each mod changes, and where two change the same (the mod manager) ---

// A texture file's name to its key ("" if it isn't a pack's name): two
// files with the same key replace the same texture.
std::string textureKey(const std::string& rel, std::string* label = nullptr) {
  const std::string base = rel.substr(rel.rfind('/') + 1);
  const std::string name = lower(base);
  if ((!endsWith(name, ".png") && !endsWith(name, ".dds")) || name.find("_mip") != std::string::npos) {
    return {};
  }
  const auto key = aurora::texture::parse_replacement_filename(base);
  if (!key) {
    return {};
  }
  if (label != nullptr) {
    *label = base;
  }
  char text[96];
  // (_m: Dolphin keeps a mipmapped texture's name apart from the same picture's without mipmaps)
  std::snprintf(text, sizeof(text), "%ux%u%s_%016llx_%016llx_%u", key->width, key->height, key->mipmapped ? "_m" : "",
                static_cast<unsigned long long>(key->textureHash),
                static_cast<unsigned long long>(key->hasTlut ? key->tlutHash : 0), key->format);
  return text;
}

void analyze() {
  for (auto& m : sMods) {
    Mod& mod = *m;
    for (auto& list : mod.changes) {
      list.clear();
    }
    mod.conflicts.clear();
    if (mod.source != nullptr) {
      std::set<std::string> seen;
      for (const auto& [rel, size] : mod.source->list("overlay/")) {
        const std::string disc = rel.substr(strlen("overlay"));
        mod.changes[PORT_MOD_CHANGE_FILE].push_back({lower(disc), disc});
      }
      for (const auto& [rel, size] : mod.source->list("textures/")) {
        std::string label;
        const std::string key = textureKey(rel, &label);
        if (!key.empty() && seen.insert(key).second) {
          mod.changes[PORT_MOD_CHANGE_TEXTURE].push_back({key, label});
        }
      }
      seen.clear();
      for (const auto& [rel, size] : mod.source->list("messages/")) {
        std::vector<uint8_t> bytes;
        if (!endsWith(rel, ".txt") || !mod.source->read(rel, bytes)) {
          continue;
        }
        const std::string inner = rel.substr(strlen("messages/"));
        const size_t slash = inner.find('/');
        const std::string lang = slash == std::string::npos ? std::string() : inner.substr(0, slash) + "/";
        std::unordered_map<std::string, std::string> tags;
        parseMessages(bytes, tags);
        std::vector<std::string> names;
        for (const auto& [tag, text] : tags) {
          names.push_back(tag);
        }
        std::sort(names.begin(), names.end());
        for (const std::string& n : names) {
          if (seen.insert(lang + n).second) {
            mod.changes[PORT_MOD_CHANGE_MESSAGE].push_back({n, lang + n}); // by tag: see the conflicts
          }
        }
      }
      if (usable(mod) && sLive) {
        mod.changes[PORT_MOD_CHANGE_PATCH] = mod.patchPlaces;
      } else {
        std::string ignored;
        for (const auto& [rel, size] : mod.source->list("patches/")) {
          std::vector<uint8_t> bytes;
          if (endsWith(rel, ".txt") && mod.source->read(rel, bytes)) {
            applyPatchFile(bytes, rel, ignored, mod.changes[PORT_MOD_CHANGE_PATCH], false);
          }
        }
      }
    }
    for (const Mod::MapSpec& map : mod.maps) {
      mod.changes[PORT_MOD_CHANGE_MAP].push_back({map.name, map.name});
    }
  }
  static const char* const kHookKinds[] = {"pre", "post", "replace"};
  const char* slot;
  int kind;
  for (int i = 0; const char* id = portModHostHookUse(i, &slot, &kind); i++) {
    for (auto& m : sMods) {
      if (m->id == id) {
        m->changes[PORT_MOD_CHANGE_HOOK].push_back({slot, std::string(slot) + " (" + kHookKinds[kind] + ")", kind});
      }
    }
  }

  // Conflicts: the enabled mods changing the same thing, in list order.
  for (int k = 0; k < PORT_MOD_CHANGE_COUNT; k++) {
    std::unordered_map<std::string, std::vector<std::pair<size_t, const Change*>>> owners;
    for (size_t i = 0; i < sMods.size(); i++) {
      if (!usable(*sMods[i])) {
        continue;
      }
      for (const Change& c : sMods[i]->changes[k]) {
        auto& list = owners[c.key];
        if (list.empty() || list.back().first != i) { // a patch may write one place twice
          list.push_back({i, &c});
        }
      }
    }
    // per mod pair: how many, the first few
    std::map<std::pair<size_t, size_t>, Conflict> pairs;
    for (const auto& [key, list] : owners) {
      for (size_t a = 0; a < list.size(); a++) {
        for (size_t b = 0; b < list.size(); b++) {
          // messages for two different languages ("DE/tag", "FR/tag") don't meet
          const std::string& la = list[a].second->label;
          const std::string& lb = list[b].second->label;
          if (a == b || (k == PORT_MOD_CHANGE_MESSAGE && la.find('/') != std::string::npos &&
                         lb.find('/') != std::string::npos && la.substr(0, la.find('/')) != lb.substr(0, lb.find('/')))) {
            continue;
          }
          Conflict& c = pairs[{list[a].first, list[b].first}];
          c.info.kind = k;
          c.info.count++;
          // hooks: pre and post hooks both run; of two replacements, the first's
          c.info.wins = k == PORT_MOD_CHANGE_HOOK ? !(list[a].second->kind == 2 && list[b].second->kind == 2) || a < b
                                                  : a < b;
          if (c.info.count <= 3) {
            c.what += (c.what.empty() ? "" : ", ") + list[a].second->label;
          }
        }
      }
    }
    for (auto& [ab, c] : pairs) {
      auto conflict = std::make_unique<Conflict>(std::move(c));
      conflict->other = sMods[ab.second]->name;
      if (conflict->info.count > 3) {
        conflict->what += ", ...";
      }
      sMods[ab.first]->conflicts.push_back(std::move(conflict));
    }
  }
  for (auto& m : sMods) {
    for (auto& c : m->conflicts) {
      c->info.what = c->what.c_str();
      c->info.other = c->other.c_str();
    }
  }
}

// Texture packs: the loose folder's top folders (or the folder itself) and
// the enabled mods' textures, the mods first.
struct TextureCollision {
  std::string name, packs;
};
std::vector<TextureCollision> sTextureCollisions;

// --- safe mode (mods.h) ---

bool sSafeMode;    // this start: every mod off
bool sSafeDecided; // the launcher (or portModsInit) chose already
int (*sSafeAsk)(const char* names);
void (*sBeforeScan)(const char* userPath); // (portModsSetBeforeScan)
std::string sStartingFile; // <user>/mods_starting.txt while this start is under way
std::string sLastFailed;

std::string startingPath(const std::string& user) { return user + "/mods_starting.txt"; }

void clearStart() {
  if (!sStartingFile.empty()) {
    SDL_RemovePath(sStartingFile.c_str());
    sStartingFile.clear();
  }
}

void saveStart(const std::string& path, const std::string& names) {
  if (portfile::writeAll(path, names, portfile::kNoSync)) {
    sStartingFile = path;
    static bool sHooked;
    if (!sHooked) {
      sHooked = true;
      std::atexit(clearStart); // a quit isn't a failed start (a crash ends without atexit)
    }
  }
}

// Each start with mods on names them in the file until the game gets going
// (or quits): left behind, the next start offers safe mode. Not in the mods
// folder itself, whose names online play compares.
void markStart() {
  const std::string path = startingPath(sUserPath);
  SDL_RemovePath(path.c_str()); // (the last one's: asked about by now)
  std::string names;
  for (const auto& mod : sMods) {
    if (usable(*mod) && !mod->pack) {
      names += mod->name + "\n";
    }
  }
  if (names.empty()) {
    return;
  }
  saveStart(path, names);
}

// Before the scan (whose zip and folder reading a damaged mod could end): the
// mods folder's entries named in the file, so a start that ends while
// scanning offers safe mode too. markStart puts the mods' names in after.
void markScanning() {
  if (sDisabledAll) {
    return;
  }
  struct Ctx {
    std::string names;
  } ctx;
  SDL_EnumerateDirectory(
      sModsDir.c_str(),
      [](void* user, const char*, const char* fname) -> SDL_EnumerationResult {
        auto* c = static_cast<Ctx*>(user);
        if (fname[0] != '.') {
          c->names += std::string(fname) + "\n";
        }
        return c->names.size() < 4096 ? SDL_ENUM_CONTINUE : SDL_ENUM_SUCCESS;
      },
      &ctx);
  if (!ctx.names.empty()) {
    saveStart(startingPath(sUserPath), ctx.names);
  }
}

} // namespace

extern "C" {

void portModsInit(const char* userPath, const char* cachePath) {
  sLive = true;
  if (sBeforeScan != nullptr) {
    sBeforeScan(userPath);
  }
  sUserPath = userPath;
  sModsDir = sUserPath + "/mods";
  sDumpDir = std::string(cachePath) + "/texture_dumps";
  sCachePath = cachePath;
  sDisabledAll = getenv("TTYD_NO_MODS") != nullptr;
  if (!sSafeDecided && !sDisabledAll) {
    // the last start with mods on didn't get going (no launcher asked): ask here
    if (const char* names = portModsLastStartFailed(userPath); names != nullptr && sSafeAsk != nullptr) {
      sSafeMode = sSafeAsk(names) != 0;
    }
  }
  sSafeDecided = true;
  sDisabledAll = sDisabledAll || sSafeMode;
  SDL_CreateDirectory((sUserPath + "/textures").c_str());
  portModHostInit();
  portModesRegisterMaps(); // the modes' maps (port/include/port/modes.h)
  portVersusRegisterMaps(); // the versus fight's map and hooks (port/include/port/versus.h)
  portBrothersRegister(); // Brothers mode's battle hooks (port/include/port/brothers.h)
  portCoopPartnersRegister(); // co-op's own partners in battle (port/include/port/coop_partners.h)
  portCoopExtrasRegister(); // players 3 and 4's own fighters in battle (port/include/port/coop_extras.h)
  portCoopExtrasHudRegister(); // their HP bars (port/src/aurora/coop_extras_hud_aurora.c)
  portCoopAbilitiesRegister(); // their companions' field moves (port/include/port/coop_abilities.h)
  portCoopRelayRegister(); // the partner relay's free switch for players 3 and 4 (port/include/port/coop_partners.h)
  portDmRegister(); // dungeon master: player 2 plays the enemies (port/include/port/dungeon_master.h)
  portStoryModeRegister(); // story mode: battles that play themselves (port/include/port/rules.h)
  portStoryTestInit(); // tests: the story sweep's hooks, each only when its variable is set (port/include/port/story_test.h)
  portApInit(userPath); // an Archipelago seed: its options and files, before the mods (and their code)
  markScanning(); // safe mode's file from here: a damaged mod could end the scan itself
  scan();
  readOptions();
  markStart(); // safe mode's file, while this start is under way (before any mod's code runs)
  apply();
  sStartWinners = sNowWinners; // (the game's start: what Mario's model and the main text are read from)
  sStartWinnersKept = true;
  startCode();
  sStarted = true;
  apply(); // the code's state, for the Mods tab
}

int portModsAddCodeOption(const char* modId, const char* key, const char* label, int type, int min, int max,
                          int fallback, const char* const* choices, int count) {
  if (modId == nullptr || key == nullptr || key[0] == '\0' || strlen(key) > 64) {
    return -1;
  }
  CodeOption c;
  c.key = key;
  c.label = label != nullptr ? label : "";
  c.type = type;
  if (type == PORT_MOD_OPTION_CHOICE) {
    for (int i = 0; choices != nullptr && i < count && i < 64; i++) {
      c.choices.emplace_back(choices[i] != nullptr ? choices[i] : "");
    }
    if (c.choices.empty()) {
      return -1;
    }
    min = 0, max = int(c.choices.size()) - 1;
  } else if (type == PORT_MOD_OPTION_BOOL) {
    min = 0, max = 1;
  } else if (type != PORT_MOD_OPTION_INT) {
    return -1;
  }
  c.min = std::min(min, max);
  c.max = std::max(min, max);
  c.fallback = std::clamp(fallback, c.min, c.max);
  auto& list = sCodeOptions[modId];
  if (std::any_of(list.begin(), list.end(), [&](const CodeOption& o) { return o.key == c.key; })) {
    return -1; // (added twice)
  }
  list.push_back(c);
  for (auto& mod : sMods) {
    if (mod->id == modId) {
      addCodeOption(*mod, c); // (a key its mod.json has stays the mod.json's)
    }
  }
  return 0;
}

const char* portModsGameText(const char* utf8) {
  // kept: the game may hold a message's pointer while its window is open, so the last 256 stay
  static std::array<std::string, 256> sKept;
  static size_t sNext;
  if (utf8 == nullptr) {
    return nullptr;
  }
  std::string game = safeMessage(toGameText(utf8));
  for (const std::string& k : sKept) {
    if (k == game) {
      return k.c_str();
    }
  }
  std::string& slot = sKept[sNext++ % sKept.size()];
  slot = std::move(game);
  return slot.c_str();
}

int portModsOptionInt(const char* modId, const char* key, int fallback) {
  for (const auto& mod : sMods) {
    if (mod->id == modId) {
      for (const auto& opt : mod->options) {
        if (opt->key == key) {
          return optionValue(*mod, *opt);
        }
      }
    }
  }
  return fallback;
}

const PortModOption* portModsGetOption(int index, int option) {
  if (index < 0 || index >= int(sMods.size()) || option < 0 || option >= int(sMods[size_t(index)]->options.size())) {
    return nullptr;
  }
  return &sMods[size_t(index)]->options[size_t(option)]->info;
}

void portModsSetOption(int index, int option, int value) {
  if (portModsGetOption(index, option) == nullptr) {
    return;
  }
  Mod& mod = *sMods[size_t(index)];
  Option& opt = *mod.options[size_t(option)];
  sOptionValues[mod.id + "." + opt.key] = std::clamp(value, opt.min, opt.max);
  opt.info.value = optionValue(mod, opt);
  writeOptions();
}

namespace {
void dropKeptMessage(std::vector<std::list<KeptMessage>::iterator>& texts, size_t at) {
  if (texts[at]->mod) {
    sKeptMessageBytes -= texts[at]->text.size() + 1;
  }
  sKeptMessages.erase(texts[at]);
  texts.erase(texts.begin() + std::ptrdiff_t(at));
}

// Frees the least recently set mod texts that aren't their tag's current one until
// `need` more bytes fit in the budget. False if they can't. (Paper Cut's own texts
// aren't in the budget, so it never frees one.)
bool makeMessageRoom(size_t need) {
  for (auto it = sKeptMessages.begin(); it != sKeptMessages.end() && sKeptMessageBytes + need > kMessageBudget;) {
    auto& texts = sCodeMessageText[*it->tag];
    if (!it->mod || texts.back() == it) {
      ++it; // (the port's own text, or a tag's current one: stays)
      continue;
    }
    const auto next = std::next(it);
    dropKeptMessage(texts, size_t(std::find(texts.begin(), texts.end(), it) - texts.begin()));
    it = next;
  }
  return sKeptMessageBytes + need <= kMessageBudget;
}

int setMessage(const char* tag, const char* text, bool mod) {
  std::lock_guard lock(sMessageLock);
  if (text == nullptr) {
    sCodeMessages.erase(tag); // (its texts stay kept: a menu may still show one)
    return 1;
  }
  std::string game = safeMessage(toGameText(text));
  if (game.size() >= kMessageMaxBytes) {
    return 0;
  }
  auto found = sCodeMessageText.find(tag);
  if (found == sCodeMessageText.end()) {
    if (mod && sModMessageTags >= kMessageTags) {
      return 0; // (that many tags of the mods' own: no more)
    }
    found = sCodeMessageText.emplace(tag, std::vector<std::list<KeptMessage>::iterator>()).first;
    sModMessageTags += mod ? 1 : 0;
  }
  auto& texts = found->second;
  for (size_t i = 0; i < texts.size(); ++i) {
    if (texts[i]->text == game) { // set before: the same string again, now the most recent
      const auto it = texts[i];
      texts.erase(texts.begin() + std::ptrdiff_t(i));
      texts.push_back(it);
      sKeptMessages.splice(sKeptMessages.end(), sKeptMessages, it);
      sCodeMessages[tag] = it->text.c_str();
      return 1;
    }
  }
  if (mod && !makeMessageRoom(game.size() + 1)) {
    if (texts.empty()) { // (made by this call: a mod's tag)
      sCodeMessageText.erase(found);
      sModMessageTags--;
    }
    return 0;
  }
  if (mod) {
    sKeptMessageBytes += game.size() + 1;
  }
  sKeptMessages.push_back(KeptMessage{&found->first, std::move(game), mod});
  texts.push_back(std::prev(sKeptMessages.end()));
  if (texts.size() > kMessageKept) {
    dropKeptMessage(texts, 0); // (std::list: every other text stays where it is)
  }
  sCodeMessages[tag] = texts.back()->text.c_str();
  return 1;
}
} // namespace

int portModsSetMessage(const char* tag, const char* text) {
  if (setMessage(tag, text, false)) {
    return 1;
  }
  // (only a text past 64 KB: the mods' budget and tag limit don't apply to Paper Cut's own)
  SDL_Log("mods: Paper Cut's own message %s refused (a text over %u KB)", tag != nullptr ? tag : "(null)",
          unsigned(kMessageMaxBytes / 1024));
  return 0;
}

unsigned short FontGetMessageWidth(const char* message); // manager/fontmgr.h

unsigned portModsMessageWidth(const char* text) {
  if (text == nullptr) {
    return 0;
  }
  return FontGetMessageWidth(toGameText(text).c_str());
}

int portModsSetModMessage(const char* tag, const char* text) {
  if (setMessage(tag, text, true)) {
    return 1;
  }
  static int sLogged = 0; // (a mod may set one every frame: the first few are enough)
  if (sLogged < 20) {
    sLogged++;
    SDL_Log("mods: a mod's message %s refused (a text over 64 KB, over 16 MB of mods' texts kept, or over %u tags)",
            tag != nullptr ? tag : "(null)", unsigned(kMessageTags));
  }
  return 0;
}

int portModsReadAtStart(const char* path) {
  std::string p = lower(path != nullptr ? path : "");
  if (!p.empty() && p[0] == '/') {
    p.erase(0, 1);
  }
  if (p.rfind("msg/", 0) == 0) {
    return endsWith(p, "/global.txt") ? 1 : 0;
  }
  if (p.rfind("a/", 0) != 0) {
    return 0;
  }
  const std::string name = p.substr(2);
  static const char* const kKept[] = {"a_mario", "b_mario", "c_mario", "d_mario", "e_mario", "c_pkr",
                                      "c_pnk", "c_bomt_n", "c_babyyoshi", "c_windy", "c_vivian", "c_tyutyu",
                                      "c_marco", "c_pguide", "c_kuri_h", "c_monban"};
  for (const char* k : kKept) {
    const size_t n = std::strlen(k);
    // (the model, its textures "-", and its looks "_l", "_w"...: a Yoshi's colours "c_babyyoshi1"...)
    if (name.compare(0, n, k) == 0 && (name.size() == n || name[n] == '-' || name[n] == '_' ||
                                       std::isdigit(static_cast<unsigned char>(name[n])))) {
      return 1;
    }
  }
  return 0;
}

const char* portModsOverlayOwner(const char* path) {
  std::string p = lower(path != nullptr ? path : "");
  if (p.empty() || p[0] != '/') {
    p.insert(0, "/");
  }
  static thread_local std::string sOwner;
  std::lock_guard lock(sWinnersLock);
  const auto it = sNowWinners.find(p);
  if (it == sNowWinners.end()) {
    return nullptr;
  }
  sOwner = it->second;
  return sOwner.c_str();
}

const char* portModsCharacterOwner(const char* name) {
  if (name == nullptr || name[0] == '\0') {
    return nullptr;
  }
  static thread_local std::string sOwner;
  std::lock_guard lock(sWinnersLock);
  if (sCharacterFiles.empty()) {
    return nullptr; // (no mod changes a character: asked per remake draw, so nothing made)
  }
  const std::string model = "/a/" + lower(name);
  auto it = sCharacterFiles.find(model);
  if (it == sCharacterFiles.end()) {
    it = sCharacterFiles.find(model + "-");
  }
  if (it == sCharacterFiles.end()) {
    return nullptr;
  }
  sOwner = it->second;
  return sOwner.c_str();
}

int portModsCharacterFiles(int index) {
  return sLive && index >= 0 && index < int(sMods.size()) ? sMods[size_t(index)]->characterFiles : 0;
}

int portModsRestartFiles(int index) {
  if (!sLive || !sStartWinnersKept || index < 0 || index >= int(sMods.size())) {
    return 0;
  }
  const Mod& mod = *sMods[size_t(index)];
  const auto winner = [&mod](const std::map<std::string, std::string>& m, const std::string& p) {
    const auto it = m.find(p);
    return it != m.end() && it->second == mod.id;
  };
  int n = 0;
  for (const std::string& p : mod.startPaths) {
    n += winner(sStartWinners, p) != winner(sNowWinners, p) ? 1 : 0;
  }
  return n;
}

int portModsCount(void) { return int(sMods.size()); }

extern "C++" std::string portModsPeek(const std::string& target) { // (C++: inside the C block)
  indexReflection();
  std::vector<Place> places;
  std::string why;
  if (!resolveTarget(target, places, why)) {
    return "? " + why;
  }
  std::string out;
  for (const Place& p : places) {
    char num[64] = "?";
    if ((p.kind == PORT_REFL_SIGNED || p.kind == PORT_REFL_UNSIGNED) && p.size >= 1 && p.size <= 8) {
      unsigned long long u = 0;
      memcpy(&u, p.address, p.size); // (little-endian hosts)
      if (p.kind == PORT_REFL_SIGNED && p.size < 8) {
        const int bits = int(p.size * 8);
        std::snprintf(num, sizeof(num), "%lld", static_cast<long long>(u << (64 - bits)) >> (64 - bits));
      } else {
        std::snprintf(num, sizeof(num), p.kind == PORT_REFL_SIGNED ? "%lld" : "%llu", u);
      }
    } else if (p.kind == PORT_REFL_FLOAT && p.size == sizeof(float)) {
      float f;
      memcpy(&f, p.address, sizeof(f));
      std::snprintf(num, sizeof(num), "%g", double(f));
    } else if (p.kind == PORT_REFL_STRING && p.size == sizeof(const char*)) {
      const char* s;
      memcpy(&s, p.address, sizeof(s));
      out += (out.empty() ? "" : ", ") + std::string("\"") + (s != nullptr ? s : "") + "\"";
      continue;
    }
    out += (out.empty() ? "" : ", ") + std::string(num);
  }
  return out;
}

const PortModInfo* portModsGet(int index) {
  return index >= 0 && index < int(sMods.size()) ? &sMods[size_t(index)]->info : nullptr;
}

void portModsSetEnabled(int index, int enabled) {
  if (index < 0 || index >= int(sMods.size())) {
    return;
  }
  sMods[size_t(index)]->enabled = enabled != 0;
  writeList();
  apply();
}

void portModsMove(int index, int delta) {
  const int to = index + delta;
  if (index < 0 || index >= int(sMods.size()) || to < 0 || to >= int(sMods.size())) {
    return;
  }
  std::swap(sMods[size_t(index)], sMods[size_t(to)]);
  writeList();
  apply();
}

void portModsReload(void) {
  scan();
  apply();
}

void portModsHostFilesApply(void) {
  if (!sLive) {
    return; // (the launcher: portModsInit's apply takes them)
  }
  applyOverlay();
}

const char* portModsDir(void) { return sModsDir.c_str(); }

const char* portModsDumpDir(void) { return sDumpDir.c_str(); }

void portModsPreview(const char* userPath) {
  if (sLive || !sModsDir.empty()) {
    return;
  }
  if (sBeforeScan != nullptr) {
    sBeforeScan(userPath);
  }
  sUserPath = userPath;
  sModsDir = sUserPath + "/mods";
  scan();
  readOptions();
  apply();
}

const char* portModsLastStartFailed(const char* userPath) {
  if (userPath == nullptr) {
    return nullptr;
  }
  if (!sStartingFile.empty()) {
    return nullptr; // this run's own file: the last start's was asked about already
  }
  std::vector<uint8_t> bytes;
  if (!readHostFile(startingPath(userPath), bytes) || bytes.empty()) {
    return nullptr;
  }
  sLastFailed.assign(bytes.begin(), bytes.end());
  return sLastFailed.c_str();
}

void portModsSetSafeMode(int on) {
  sSafeMode = on != 0;
  sSafeDecided = true;
  if (!sLive && !sModsDir.empty()) {
    sDisabledAll = sSafeMode || getenv("TTYD_NO_MODS") != nullptr; // the launcher's preview (the online hello)
    apply();
  }
}

int portModsSafeMode(void) { return sSafeMode ? 1 : 0; }

void portModsStartedOk(void) { clearStart(); }

void portModsSetSafeAsk(int (*ask)(const char* names)) { sSafeAsk = ask; }
void portModsSetBeforeScan(void (*before)(const char* userPath)) { sBeforeScan = before; }

const char* portModsOnlineList(void) {
  static std::string sList;
  std::vector<std::string> ids;
  for (const auto& mod : sMods) {
    if (usable(*mod) && mod->online == PORT_MOD_ONLINE_SHARED) {
      // (a mod's map edits by their files too: the same id with other maps doesn't play together)
      ids.push_back(mod->mapsHash.empty() ? mod->id : mod->id + "#" + mod->mapsHash);
    }
  }
  // a translation that changes more than text and pictures (port/include/port/translations.h): the same one
  if (const char* tr = portTranslationOnlineToken(); tr[0] != '\0') {
    ids.push_back(tr);
  }
  std::sort(ids.begin(), ids.end());
  sList.clear();
  for (const std::string& id : ids) {
    sList += (sList.empty() ? "" : ",") + id;
  }
  return sList.c_str();
}

int portModsFolderOff(const char* userPath, const char* folder) {
  if (userPath == nullptr || folder == nullptr) {
    return 0;
  }
  const std::string dir = std::string(userPath) + "/mods";
  std::string id = folder;
  std::vector<uint8_t> bytes;
  if (readHostFile(dir + "/" + folder + "/mod.json", bytes)) {
    Json root;
    std::string error;
    if (parseJson(bytes, root, error) && root.type == Json::Object && !root.str("id").empty()) {
      id = root.str("id");
    }
  }
  bytes.clear();
  if (!readHostFile(dir + "/mods.txt", bytes)) {
    return 0;
  }
  const std::string text(bytes.begin(), bytes.end());
  for (size_t at = 0; at < text.size();) {
    size_t eol = text.find('\n', at);
    eol = eol == std::string::npos ? text.size() : eol;
    std::string line = text.substr(at, eol - at);
    at = eol + 1;
    while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
      line.pop_back();
    }
    if (line == "-" + id) {
      return 1;
    }
  }
  return 0;
}

const char* portModsPath(int index) {
  if (index < 0 || index >= int(sMods.size()) || sMods[size_t(index)]->source == nullptr) {
    return "";
  }
  return sMods[size_t(index)]->source->path().c_str();
}

const char* portModsRemove(int index) {
  static std::string sWhy;
  const std::string path = portModsPath(index);
  if (path.empty()) {
    return "It is built into the game.";
  }
  const std::string old = sUserPath + "/mods_old";
  SDL_CreateDirectory(old.c_str());
  const std::string name = sMods[size_t(index)]->folder;
  std::string to = old + "/" + name;
  for (int n = 2; SDL_GetPathInfo(to.c_str(), nullptr); n++) {
    // an older one of the same name there already: this one beside it
    const size_t dot = name.rfind('.');
    const bool file = sMods[size_t(index)]->source->zip() && dot != std::string::npos;
    to = old + "/" + (file ? name.substr(0, dot) : name) + " (" + std::to_string(n) + ")" + (file ? name.substr(dot) : "");
  }
  if (!SDL_RenamePath(path.c_str(), to.c_str())) {
    sWhy = std::string("It couldn't be moved (is a file of it open?): ") + SDL_GetError();
    return sWhy.c_str();
  }
  portModsReload();
  return nullptr;
}

int portModsChangeCount(int index, int kind) {
  if (index < 0 || index >= int(sMods.size()) || kind < 0 || kind >= PORT_MOD_CHANGE_COUNT) {
    return 0;
  }
  return int(sMods[size_t(index)]->changes[kind].size());
}

const char* portModsChange(int index, int kind, int i) {
  if (i < 0 || i >= portModsChangeCount(index, kind)) {
    return nullptr;
  }
  return sMods[size_t(index)]->changes[kind][size_t(i)].label.c_str();
}

int portModsConflictCount(int index) {
  return index >= 0 && index < int(sMods.size()) ? int(sMods[size_t(index)]->conflicts.size()) : 0;
}

const PortModConflict* portModsGetConflict(int index, int i) {
  if (i < 0 || i >= portModsConflictCount(index)) {
    return nullptr;
  }
  return &sMods[size_t(index)]->conflicts[size_t(i)]->info;
}

void portModsTextureStats(PortTextureStats* out) {
  *out = {};
  out->dumping = sLive && aurora::g_config.allowTextureDumps ? 1 : 0;
  sTextureCollisions.clear();
  // every pack's names, the first pack first: the enabled mods, then the
  // loose folder's (each top folder a pack, as a Dolphin pack is unzipped)
  std::map<std::string, std::pair<std::string, std::vector<std::string>>> packsOf; // key -> a name, packs
  std::set<std::string> anyTlut, anyTexture; // names with "$" hashes: key without them
  auto add = [&](const std::string& pack, const std::string& rel) {
    const std::string base = rel.substr(rel.rfind('/') + 1);
    const std::string name = lower(base);
    if ((!endsWith(name, ".png") && !endsWith(name, ".dds")) || name.find("_mip") != std::string::npos) {
      return;
    }
    const auto key = aurora::texture::parse_replacement_filename(base);
    if (!key) {
      return;
    }
    out->files++;
    char loose[64];
    std::snprintf(loose, sizeof(loose), "%ux%u%s_%u", key->width, key->height, key->mipmapped ? "_m" : "",
                  key->format);
    if (key->textureHash == aurora::texture::kWildcardTextureHash) {
      anyTexture.insert(loose);
    } else if (key->hasTlut && key->tlutHash == aurora::texture::kWildcardTlutHash) {
      anyTlut.insert(std::string(loose) + "_" + std::to_string(key->textureHash));
    }
    auto& entry = packsOf[textureKey(rel)];
    entry.first = base;
    entry.second.push_back(pack);
  };
  for (const auto& mod : sMods) {
    if (usable(*mod) && mod->source != nullptr) {
      for (const auto& [rel, size] : mod->source->list("textures/")) {
        add(mod->name, rel);
      }
    }
  }
  std::string error;
  if (auto loose = Source::open(sUserPath + "/textures", false, error); loose != nullptr && !sDisabledAll) {
    for (const auto& [rel, size] : loose->list("")) {
      const size_t slash = rel.find('/');
      add(slash == std::string::npos ? "the textures folder" : "textures/" + rel.substr(0, slash), rel);
    }
  }
  out->replacements = int(packsOf.size());
  for (const auto& [key, entry] : packsOf) {
    if (entry.second.size() > 1) {
      std::string list;
      for (const std::string& p : entry.second) {
        list += (list.empty() ? "" : ", ") + p;
      }
      sTextureCollisions.push_back({entry.first, list});
    }
  }
  out->collisions = int(sTextureCollisions.size());
  if (!sDumpDir.empty()) {
    if (auto dumps = Source::open(sDumpDir, false, error); dumps != nullptr) {
      for (const auto& [rel, size] : dumps->list("")) {
        const std::string k = textureKey(rel);
        if (k.empty()) {
          continue;
        }
        out->dumped++;
        const auto key = aurora::texture::parse_replacement_filename(rel.substr(rel.rfind('/') + 1));
        char loose[64];
        std::snprintf(loose, sizeof(loose), "%ux%u%s_%u", key->width, key->height, key->mipmapped ? "_m" : "",
                      key->format);
        if (packsOf.count(k) != 0 || anyTexture.count(loose) != 0 ||
            anyTlut.count(std::string(loose) + "_" + std::to_string(key->textureHash)) != 0) {
          out->dumpedCovered++;
        }
      }
    }
  }
}

const char* portModsTextureCollision(int i, const char** packs) {
  if (i < 0 || i >= int(sTextureCollisions.size())) {
    return nullptr;
  }
  *packs = sTextureCollisions[size_t(i)].packs.c_str();
  return sTextureCollisions[size_t(i)].name.c_str();
}

void portModsAddMapTexture(const char* pattern, const char* path, const void* data, size_t size) {
  MapTexSet* set = nullptr;
  if (pattern == nullptr || path == nullptr || data == nullptr) {
    return;
  }
  for (auto& s : sMapTexSets) {
    if (s->host && s->pattern == pattern) {
      set = s.get();
    }
  }
  if (set == nullptr) {
    sMapTexSets.push_back(std::make_unique<MapTexSet>());
    set = sMapTexSets.back().get();
    set->pattern = pattern;
    set->priority = 1500;
    set->host = true;
  }
  mapTexOff(*set); // made again at the next match, with this one
  auto f = std::make_unique<MapTexFile>();
  f->path = path;
  f->data = data;
  f->size = size;
  set->files.push_back(std::move(f));
  sMapTexMap.clear();
}

void portModsMapTextures(const char* map) {
  if (!sLive || map == nullptr || sMapTexMap == map) {
    return;
  }
  mapTexUpdate(map);
}

int portModsTexturesGeneration(void) {
  return sTexturesGeneration;
}

void portModsReloadTextures(void) {
  if (!sLive) {
    return;
  }
  applyTextures();
  // the textures already in use looked up again (a raw replacement's
  // registration clears Aurora's texture cache)
  static const uint8_t kPixel[4] = {};
  const auto reg = aurora::texture::register_replacement(aurora::texture::TexturePointerKey{kPixel},
                                                         {.bytes = kPixel, .width = 1, .height = 1, .gxFormat = 6});
  aurora::texture::unregister_replacement(reg);
  analyze();
  publish();
}

void portModsRemakeTexturesAgain(void) {
  if (!sLive) {
    return;
  }
  // only the remake's two sets, the packs and mods left registered as they are (same priority -1 as before, and
  // still after the HD textures, so the order between them holds)
  portRemakeIconsAgain();
  portRemakeUiAgain();
  sTexturesGeneration++;
  static const uint8_t kPixel[4] = {}; // (Aurora's texture cache cleared, as above)
  const auto reg = aurora::texture::register_replacement(aurora::texture::TexturePointerKey{kPixel},
                                                         {.bytes = kPixel, .width = 1, .height = 1, .gxFormat = 6});
  aurora::texture::unregister_replacement(reg);
}

void portModsSetTextureDumps(int on) {
  if (!sLive || aurora::g_config.allowTextureDumps == (on != 0)) {
    return;
  }
  if (on) {
    SDL_CreateDirectory(sDumpDir.c_str());
  }
  aurora::g_config.allowTextureDumps = on != 0;
  portModsReloadTextures(); // what was looked up before is looked up (and dumped) again
}

// $TTYD_TRACE: each tag a mod answered, once (local_ci's mods stage)
static const char* traced(const char* tag, const char* text) {
  static const bool trace = getenv("TTYD_TRACE") != nullptr;
  static std::unordered_map<std::string, bool> seen;
  if (trace && !seen[tag]) {
    seen[tag] = true;
    printf("[trace] mod message %s\n", tag);
    fflush(stdout);
  }
  return text;
}

void portModsSetHostFile(const char* discPath, const void* data, size_t size) {
  const uint8_t* p = static_cast<const uint8_t*>(data);
  sHostFiles[discPath[0] == '/' ? discPath : std::string("/") + discPath] = std::vector<uint8_t>(p, p + size);
}

} // extern "C"

// (portModsGameAddress: ../archipelago/game_names.cpp)

bool portModsReadZip(const std::string& zip, const std::string& member, std::vector<uint8_t>& out) {
  std::string error;
  const auto src = Source::open(zip, true, error);
  return src != nullptr && src->read(member, out);
}

bool portModsZipList(const std::string& zip, std::vector<std::pair<std::string, uint32_t>>& out, std::string& why) {
  const auto src = Source::open(zip, true, why);
  if (src == nullptr) {
    return false;
  }
  // (from the zip's top: Source lists below its prefix, so put it back)
  for (const auto& [rel, size] : src->list("")) {
    out.emplace_back(src->prefix() + rel, size);
  }
  return true;
}

// A zip held open for its reads (the texture pack list's zip packs): its files from the zip's top, and a member
// read (thread safe, as a mod's); null and why if it can't be read
std::shared_ptr<const void> portModsZipOpen(const std::string& zip, std::vector<std::pair<std::string, uint32_t>>& out,
                                            std::string& why) {
  std::shared_ptr<const Source> src = Source::open(zip, true, why);
  if (src == nullptr) {
    return nullptr;
  }
  for (const auto& [rel, size] : src->list("")) {
    out.emplace_back(src->prefix() + rel, size);
  }
  return src;
}

bool portModsZipRead(const void* zip, const std::string& member, std::vector<uint8_t>& out) {
  const auto* src = static_cast<const Source*>(zip);
  if (src == nullptr) {
    return false;
  }
  const std::string& prefix = src->prefix();
  if (member.compare(0, prefix.size(), prefix) != 0) {
    return false;
  }
  return src->read(member.substr(prefix.size()), out);
}

// A zip member's path, to be written under a folder: relative, '/'-separated, and every part
// a plain name. Not "..", nor one Windows reads as it ("..." or ".. ", its trailing dots and
// spaces dropped), no drive or stream (':'), no control characters, no device name (CON, NUL...).
static bool safeRelative(const std::string& path) {
  if (path.empty() || path[0] == '/') {
    return false;
  }
  size_t at = 0;
  while (at <= path.size()) {
    size_t end = path.find('/', at);
    if (end == std::string::npos) {
      end = path.size();
    }
    const std::string part = path.substr(at, end - at);
    if (part.empty() || part.back() == '.' || part.back() == ' ') {
      return false; // ("a//b", ".", "..", "x." and "x ": Windows would read some as another)
    }
    for (const char c : part) {
      if (static_cast<unsigned char>(c) < 0x20 || c == ':' || c == '\\' || c == '*' || c == '?' || c == '"' ||
          c == '<' || c == '>' || c == '|') {
        return false;
      }
    }
    std::string stem = part.substr(0, part.find('.'));
    for (char& c : stem) {
      c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    if (stem == "CON" || stem == "PRN" || stem == "AUX" || stem == "NUL" ||
        (stem.size() == 4 && (stem.compare(0, 3, "COM") == 0 || stem.compare(0, 3, "LPT") == 0) &&
         stem[3] >= '0' && stem[3] <= '9')) {
      return false;
    }
    at = end + 1;
  }
  return true;
}

bool portModsZipExtract(const std::string& zip, const std::string& from, const std::string& to,
                        const std::function<bool(uint64_t)>& progress, std::string& why) {
  const auto src = Source::open(zip, true, why);
  if (src == nullptr) {
    return false;
  }
  uint64_t done = 0;
  for (const auto& [rel, size] : src->list("")) {
    const std::string full = src->prefix() + rel;
    if (full.compare(0, from.size(), from) != 0) {
      continue;
    }
    const std::string out = full.substr(from.size());
    if (!safeRelative(out)) {
      why = "\"" + full + "\" would be written outside the mod's folder";
      return false;
    }
    std::vector<uint8_t> bytes;
    if (!src->read(rel, bytes)) {
      why = "\"" + full + "\" can't be read (a damaged zip?)";
      return false;
    }
    const std::string path = to + "/" + out;
    const size_t slash = path.rfind('/');
    SDL_CreateDirectory(path.substr(0, slash).c_str());
    if (!portfile::writeAll(path, bytes.data(), bytes.size(), portfile::kNoSync)) {
      why = std::string("can't write ") + path + ": " + SDL_GetError();
      return false;
    }
    done += bytes.size();
    if (progress && !progress(done)) {
      why = "stopped";
      return false;
    }
  }
  return true;
}

PortModProbe portModsProbe(const std::string& path, bool isZip) {
  PortModProbe probe;
  const auto src = Source::open(path, isZip, probe.error);
  if (src == nullptr) {
    if (probe.error.empty()) {
      probe.error = "can't be read";
    }
    return probe;
  }
  std::vector<uint8_t> json;
  if (src->read("mod.json", json)) {
    probe = portModsProbeJson(json);
  } else if (src->has("lang/pack.txt")) {
    probe.pack = true;
  }
  probe.prefix = src->prefix();
  return probe;
}

PortModProbe portModsProbeJson(const std::vector<uint8_t>& json) {
  PortModProbe probe;
  probe.mod = true;
  Json root;
  std::string error;
  if (!parseJson(json, root, error) || root.type != Json::Object) {
    probe.error = "mod.json: " + (error.empty() ? std::string("not an object") : error);
  } else {
    probe.id = root.str("id");
    probe.name = root.str("name");
    probe.version = root.str("version");
    if (probe.id.empty()) {
      probe.error = "mod.json has no \"id\"";
    }
  }
  return probe;
}

std::vector<std::string> portModsFiles(int index, const std::string& dir) {
  std::vector<std::string> out;
  if (index < 0 || index >= int(sMods.size()) || sMods[size_t(index)]->source == nullptr) {
    return out;
  }
  for (const auto& [rel, size] : sMods[size_t(index)]->source->list(dir)) {
    out.push_back(rel);
  }
  return out;
}

bool portModsReadFile(int index, const std::string& rel, std::vector<uint8_t>& out) {
  if (index < 0 || index >= int(sMods.size()) || sMods[size_t(index)]->source == nullptr) {
    return false;
  }
  const Source& src = *sMods[size_t(index)]->source;
  return src.has(rel) && src.size(rel) <= 16u * 1024 * 1024 && src.read(rel, out);
}

bool portModsReadIcon(int index, std::vector<uint8_t>& out) {
  if (index < 0 || index >= int(sMods.size())) {
    return false;
  }
  const Mod& mod = *sMods[size_t(index)];
  return mod.source != nullptr && !mod.icon.empty() && mod.source->size(mod.icon) <= 4u * 1024 * 1024 &&
         mod.source->read(mod.icon, out);
}

extern "C" {

void portModsAddHostMap(const char* map, void* initScript, const char* files) {
  sHostMaps[map] = ModMap{initScript, files != nullptr ? files : ""};
}

int portModsIsHostMap(const char* map) {
  // (filled at start-up, as the modes register: only read after)
  return map != nullptr && map[0] != '\0' && sHostMaps.count(map) != 0;
}

void portModsSetHostMapText(const char* map, const char* text) {
  if (const auto it = sHostMaps.find(map); it != sHostMaps.end()) {
    it->second.text = text != nullptr ? text : "";
  }
}

const char* portModsMapFiles(const char* map) {
  std::lock_guard lock(sMapLock);
  const auto it = sMaps.find(map);
  return it == sMaps.end() || it->second.files.empty() ? nullptr : it->second.files.c_str();
}

void* portModsMapScript(const char* map) {
  std::lock_guard lock(sMapLock);
  const auto it = sMaps.find(map);
  return it == sMaps.end() ? nullptr : it->second.script;
}

const char* portModsPathAlias(const char* path) {
  std::lock_guard lock(sMapLock);
  if (sAliases.empty()) {
    return path;
  }
  static thread_local std::string out;
  out = path;
  for (const std::string& s : sNoSetup) {
    if (out.size() >= s.size() && out.compare(out.size() - s.size(), s.size(), s) == 0) {
      return path; // the room's field enemies: not read (no such file)
    }
  }
  for (const auto& [from, to] : sAliases) {
    const std::string bare = from.substr(1); // "m/gor_99/" at the start too
    if (const size_t at = out.find(from); at != std::string::npos) {
      out.replace(at, from.size(), to);
      return out.c_str();
    }
    if (out.compare(0, bare.size(), bare) == 0) {
      out.replace(0, bare.size(), to.substr(1));
      return out.c_str();
    }
  }
  return path;
}

const char* portModsFitMessage(const char* modded, const char* original) {
  if (modded == nullptr) {
    return nullptr;
  }
  // the game's message's conversions, in order; a mod's own tag (no original): one %s or %d, as before
  std::vector<std::string> allowed;
  if (original != nullptr) {
    for (size_t i = 0; original[i] != '\0'; i++) {
      if (original[i] == '%') {
        if (original[i + 1] == '%') {
          i++;
          continue;
        }
        if (const size_t n = conversionLength(original, i)) {
          allowed.emplace_back(original + i, n);
          i += n - 1;
        }
      }
    }
  }
  std::string out;
  size_t used = 0;
  bool loose = original == nullptr;
  for (size_t i = 0; modded[i] != '\0'; i++) {
    const char c = modded[i];
    if (c != '%') {
      out += c;
      continue;
    }
    if (modded[i + 1] == '%') {
      out += "%%";
      i++;
      continue;
    }
    const size_t n = conversionLength(modded, i);
    const std::string conv = n != 0 ? std::string(modded + i, n) : std::string();
    if (loose ? (used == 0 && (conv == "%s" || conv == "%d"))
              : (used < allowed.size() && conv == allowed[used])) {
      out += conv;
      used++;
      i += n - 1;
    } else {
      out += "%%"; // a stray one would read a missing argument
    }
  }
  if (out == modded) {
    return modded;
  }
  // kept by the fitted text itself (not the modded pointer, which a freed and
  // reused message string would bring back stale). The game holds a message's
  // pointer while it shows it (a menu's description asks again each frame),
  // so the least recently asked-for goes first, past the last 4096 distinct
  // texts: one asked for again moves to the back, and a Lua mod's message
  // changing each frame can't grow it without end, nor push out a text still
  // being asked for (a first-in-first-out order freed one a window showed).
  std::lock_guard lock(sMessageLock);
  static std::list<std::string> sFittedOrder; // (oldest use first; a list: each text stays where it is)
  static std::unordered_map<std::string_view, std::list<std::string>::iterator> sFitted;
  if (const auto it = sFitted.find(std::string_view(out)); it != sFitted.end()) {
    sFittedOrder.splice(sFittedOrder.end(), sFittedOrder, it->second);
    return it->second->c_str();
  }
  sFittedOrder.push_back(std::move(out));
  const auto last = std::prev(sFittedOrder.end());
  sFitted.emplace(std::string_view(*last), last);
  if (sFittedOrder.size() > 4096) {
    sFitted.erase(std::string_view(sFittedOrder.front()));
    sFittedOrder.pop_front();
  }
  return last->c_str();
}

const char* portModMsgSearch(const char* tag, const char* langDir) {
  if (tag == nullptr) {
    return nullptr;
  }
  std::lock_guard lock(sMessageLock);
  if (!sCodeMessages.empty()) {
    if (const auto it = sCodeMessages.find(tag); it != sCodeMessages.end()) {
      return traced(tag, it->second);
    }
  }
  if (sMessages == nullptr || sMessages->empty()) {
    return nullptr;
  }
  std::string code = languageCode(langDir);
  if (const char* chosen = portTextLanguageDir(); chosen != nullptr && code == "US") {
    code = chosen; // the European disc's text in its place: that language's pack files
  }
  for (const std::string& lang : {code, std::string()}) {
    const auto table = sMessages->find(lang);
    if (table != sMessages->end()) {
      const auto it = table->second.find(tag);
      if (it != table->second.end()) {
        return traced(tag, it->second.c_str());
      }
    }
  }
  return nullptr;
}

} // extern "C"

// Character packs zipped (port/include/port/char_pack.h): their files read through the zip reader here;
// char_pack_pc.c (common to every backend) checks them whole. Set before main, so before the packs load.
namespace {
void* charPackZipRead(const char* zip, const char* member, size_t max, size_t* size) {
  std::string error;
  std::vector<uint8_t> data;
  *size = 0;
  const auto src = Source::open(zip, true, error);
  if (src == nullptr || !src->read(member, data) || data.size() > max) {
    return nullptr;
  }
  void* out = std::malloc(data.size() + 1);
  if (out != nullptr) {
    std::memcpy(out, data.data(), data.size());
    static_cast<uint8_t*>(out)[data.size()] = 0;
    *size = data.size();
  }
  return out;
}

const char* charPackZipList(const char* zip, int k) {
  static std::string sZip;
  static std::vector<std::string> sNames;
  if (sZip != zip) {
    std::string error;
    sZip = zip;
    sNames.clear();
    if (const auto src = Source::open(zip, true, error); src != nullptr) {
      for (const auto& [rel, size] : src->list("")) {
        sNames.push_back(rel);
      }
    }
  }
  return k >= 0 && size_t(k) < sNames.size() ? sNames[size_t(k)].c_str() : nullptr;
}

struct CharPackZip {
  CharPackZip() { portCharPackSetZip(charPackZipRead, charPackZipList); }
} sCharPackZip;
} // namespace
