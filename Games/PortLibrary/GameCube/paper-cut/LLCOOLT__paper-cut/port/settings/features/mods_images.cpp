// Mods that come as a whole disc (port/settings/mods_images.h): a patch for the player's disc image, or a modded
// plain image, made into a disc-file mod of only the files it changes. Read where they are, on the player's device;
// the patched image is a temporary file deleted again, and a modded image is only read.
#include "../mods_images.h"

#include "port/mods.h"
#include "port/code_import.h"
#include "port/patch_apply.h"
#include "port/tr.h"
#include "../file_util.h"

#include <SDL3/SDL.h>
#include <dolphin/dvd.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <mutex>
#include <system_error>
#include <vector>

namespace modimg {

namespace {

std::string lower(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool endsWith(const std::string& s, const char* suffix) {
  const size_t n = std::strlen(suffix);
  return s.size() >= n && lower(s.substr(s.size() - n)) == suffix;
}

// a file read at an offset (the patch may read the source and the image it writes from more than one place)
struct IoFile {
  SDL_IOStream* io = nullptr;
  std::mutex m;
  ~IoFile() {
    if (io != nullptr) {
      SDL_CloseIO(io);
    }
  }
};

int64_t ioRead(void* user, uint64_t at, void* out, size_t len) {
  auto* f = static_cast<IoFile*>(user);
  std::lock_guard<std::mutex> lock(f->m);
  if (SDL_SeekIO(f->io, static_cast<Sint64>(at), SDL_IO_SEEK_SET) < 0) {
    return -1;
  }
  size_t got = 0;
  while (got < len) {
    const size_t n = SDL_ReadIO(f->io, static_cast<uint8_t*>(out) + got, len - got);
    if (n == 0) {
      break;
    }
    got += n;
  }
  return static_cast<int64_t>(got);
}

int ioWrite(void* user, uint64_t at, const void* data, size_t len) {
  auto* f = static_cast<IoFile*>(user);
  std::lock_guard<std::mutex> lock(f->m);
  if (SDL_SeekIO(f->io, static_cast<Sint64>(at), SDL_IO_SEEK_SET) < 0) {
    return 0;
  }
  return SDL_WriteIO(f->io, data, len) == len ? 1 : 0;
}

struct ProgressCtx {
  const Progress* fn;
};

int onProgress(void* user, uint64_t done, uint64_t total) {
  const ProgressCtx* c = static_cast<const ProgressCtx*>(user);
  if (c != nullptr && c->fn != nullptr && *c->fn) {
    (*c->fn)(done, total);
  }
  return 0;
}

// The files a modded image changes, each written to <out>/overlay/<path>; code files counted, not kept.
struct KeepCtx {
  IoFile* image;
  std::string out;
  Overlay* result;
  bool failed = false;
  std::vector<std::string> code; // the code files it changed, by path
  std::vector<std::pair<uint64_t, uint32_t>> codeAt; // and where each is in the image
};

bool codeFile(const std::string& path) {
  return endsWith(path, ".rel") || endsWith(path, ".dol") || endsWith(path, ".map") || endsWith(path, ".elf");
}

int keepFile(void* user, const char* path, uint64_t at, uint32_t size) {
  auto* c = static_cast<KeepCtx*>(user);
  const std::string p = path;
  // (a path from the modded image's own file table: only plain names go in the folder)
  if (p.empty() || p[0] != '/' || p.find("/../") != std::string::npos || p.find("/./") != std::string::npos ||
      p.find('\\') != std::string::npos || p.find(':') != std::string::npos) {
    c->failed = true;
    return 1;
  }
  if (codeFile(p)) {
    c->result->code++; // (Paper Cut runs its own build of the game's code: a changed .rel is imported, not kept)
    c->code.push_back(p.substr(1));
    c->codeAt.emplace_back(at, size);
    return 0;
  }
  const std::string host = c->out + "/overlay" + p;
  SDL_CreateDirectory(host.substr(0, host.rfind('/')).c_str());
  SDL_IOStream* out = SDL_IOFromFile(host.c_str(), "wb");
  if (out == nullptr) {
    c->failed = true;
    return 1;
  }
  std::vector<uint8_t> buf(1 << 20);
  uint64_t left = size;
  while (left > 0) {
    const size_t n = static_cast<size_t>(std::min<uint64_t>(left, buf.size()));
    if (ioRead(c->image, at, buf.data(), n) != static_cast<int64_t>(n) || SDL_WriteIO(out, buf.data(), n) != n) {
      SDL_CloseIO(out);
      c->failed = true;
      return 1;
    }
    at += n;
    left -= n;
  }
  if (!SDL_CloseIO(out)) {
    c->failed = true;
    return 1;
  }
  c->result->files++;
  c->result->bytes += size;
  return 0;
}

// an image's main.dol (its offset in the disc header, its length from its sections)
bool readDol(IoFile& image, uint64_t imageSize, std::vector<uint8_t>& out) {
  uint8_t at[4];
  if (ioRead(&image, 0x420, at, sizeof(at)) != sizeof(at)) {
    return false;
  }
  const uint64_t dol = uint64_t(at[0]) << 24 | uint32_t(at[1]) << 16 | uint32_t(at[2]) << 8 | at[3];
  uint8_t head[0x100];
  if (dol == 0 || dol + sizeof(head) > imageSize || ioRead(&image, dol, head, sizeof(head)) != sizeof(head)) {
    return false;
  }
  const auto be = [&head](size_t k) {
    return uint32_t(head[k]) << 24 | uint32_t(head[k + 1]) << 16 | uint32_t(head[k + 2]) << 8 | head[k + 3];
  };
  uint64_t size = sizeof(head);
  for (int i = 0; i < 18; i++) {
    if (be(0x90 + i * 4) != 0) {
      size = std::max<uint64_t>(size, uint64_t(be(i * 4)) + be(0x90 + i * 4));
    }
  }
  if (size > (64u << 20) || dol + size > imageSize) {
    return false;
  }
  out.resize(size_t(size));
  return ioRead(&image, dol, out.data(), out.size()) == static_cast<int64_t>(out.size());
}

// source's files against target's, the changed ones kept in out (result filled; false with why)
bool diff(IoFile& source, uint64_t sourceSize, IoFile& target, uint64_t targetSize, const std::string& out,
          const Progress& progress, Overlay& result) {
  PortPatchReader s{&source, ioRead, sourceSize};
  PortPatchReader t{&target, ioRead, targetSize};
  KeepCtx ctx{&target, out, &result};
  ProgressCtx pc{&progress};
  char why[300] = "";
  SDL_CreateDirectory(out.c_str());
  const int d =
      portDiscDiff(&s, &t, keepFile, &ctx, &result.system, &result.removed, onProgress, &pc, why, sizeof(why));
  if (ctx.failed) {
    result.why = portTr("The mod's files couldn't be written (is the storage full?).");
    return false;
  }
  if (d != PORT_PATCH_OK) {
    result.why = why[0] != '\0' ? portTr(why) : portTr("The disc images couldn't be compared.");
    return false;
  }
  // main.dol and the RELs: their data and known code tweaks imported, the rest listed (port/mods/code_import.cpp)
  PortCodeImportInput in;
  if (result.system & PORT_DISC_DOL) {
    if (!readDol(source, sourceSize, in.dol) || !readDol(target, targetSize, in.moddedDol)) {
      in.dol.clear();
      in.moddedDol.clear();
      result.codeLeft = true;
      result.left++;
      result.notImported.push_back("main.dol: it couldn't be read as the game's code, so nothing in it is applied.");
    }
  }
  std::vector<std::string> otherCode;
  if (!ctx.code.empty()) {
    // the release's files where its image has them
    struct Found {
      std::map<std::string, std::pair<uint64_t, uint32_t>> at;
      static int add(void* user, const char* path, uint64_t offset, uint32_t size) {
        static_cast<Found*>(user)->at[lower(path)] = {offset, size};
        return 0;
      }
    } found;
    char why[200] = "";
    portDiscListFiles(&s, Found::add, &found, why, sizeof(why));
    const auto read = [](IoFile& f, uint64_t at, uint32_t size, std::vector<uint8_t>& out) {
      out.resize(size);
      return ioRead(&f, at, out.data(), size) == static_cast<int64_t>(size);
    };
    for (size_t i = 0; i < ctx.code.size(); i++) {
      const std::string path = lower(ctx.code[i]);
      const auto it = found.at.find("/" + path);
      PortCodeImportInput::Rel rel;
      if (path.rfind("rel/", 0) == 0 && endsWith(path, ".rel") && path.find('/', 4) == std::string::npos &&
          it != found.at.end() && read(source, it->second.first, it->second.second, rel.release) &&
          read(target, ctx.codeAt[i].first, ctx.codeAt[i].second, rel.modded)) {
        rel.area = path.substr(4, path.size() - 8);
        in.rels.push_back(std::move(rel));
      } else {
        otherCode.push_back(ctx.code[i]);
      }
    }
  }
  if (!in.moddedDol.empty() || !in.rels.empty()) {
    if (!importCode(in, out, result)) {
      return false;
    }
  }
  if (!otherCode.empty()) {
    result.codeLeft = true;
    result.left += int(otherCode.size());
    std::string names;
    for (size_t i = 0; i < otherCode.size() && i < 8; i++) {
      names += (i == 0 ? "" : ", ") + otherCode[i];
    }
    if (otherCode.size() > 8) {
      names += " and " + std::to_string(otherCode.size() - 8) + " more";
    }
    result.notImported.push_back(std::to_string(otherCode.size()) + " of the game's code files (" + names +
                                 ") that aren't on your disc, or not as the game's areas: Paper Cut runs its own "
                                 "build of the game's code, so their changes don't run.");
  }
  if (!result.notImported.empty()) {
    std::string text = "What this mod's disc changes that Paper Cut couldn't import:\n\n";
    for (const std::string& line : result.notImported) {
      text += (line.rfind("  ", 0) == 0 ? "  " : "- ") + line + "\n";
    }
    portfile::writeAll(out + "/not_imported.txt", text.data(), text.size());
  }
  if (result.files == 0 && result.data == 0 && result.tweaks == 0) {
    result.why = result.code > 0 || (result.system & PORT_DISC_DOL)
                     ? portTr("It only changes the game's code, which Paper Cut doesn't run: there's nothing to add. "
                              "Look for a Paper Cut version of this mod.")
                     : portTr("It doesn't change any of the game's files: there's nothing to add.");
    return false;
  }
  return true;
}

} // namespace

bool plainGameImage(const std::string& path, std::string* id, uint64_t* size) {
  SDL_IOStream* io = SDL_IOFromFile(path.c_str(), "rb");
  if (io == nullptr) {
    return false;
  }
  uint8_t h[0x20] = {};
  const bool read = SDL_ReadIO(io, h, sizeof(h)) == sizeof(h);
  const Sint64 bytes = SDL_GetIOSize(io);
  SDL_CloseIO(io);
  if (!read || bytes <= 0 || h[0x1C] != 0xC2 || h[0x1D] != 0x33 || h[0x1E] != 0x9F || h[0x1F] != 0x3D ||
      std::memcmp(h, "G8M", 3) != 0) {
    return false;
  }
  if (id != nullptr) {
    id->assign(reinterpret_cast<const char*>(h), 6);
  }
  if (size != nullptr) {
    *size = static_cast<uint64_t>(bytes);
  }
  return true;
}

bool compressedImageName(const std::string& name) {
  static const char* const kExts[] = {".rvz", ".wia", ".ciso", ".gcz", ".wbfs", ".nfs", ".tgc"};
  return std::any_of(std::begin(kExts), std::end(kExts), [&name](const char* e) { return endsWith(name, e); });
}

bool patchFile(const std::string& path, int* format) {
  SDL_IOStream* io = SDL_IOFromFile(path.c_str(), "rb");
  if (io == nullptr) {
    return false;
  }
  uint8_t head[16] = {};
  const size_t n = SDL_ReadIO(io, head, sizeof(head));
  SDL_CloseIO(io);
  const int f = n >= 8 ? portPatchDetect(head, n) : PORT_PATCH_UNKNOWN;
  if (format != nullptr) {
    *format = f;
  }
  return f != PORT_PATCH_UNKNOWN;
}

std::vector<Disc> playerDiscs(const std::string& userDir) {
  std::vector<std::string> paths;
  const auto add = [&paths](std::string p) {
    while (!p.empty() && (p.back() == '\r' || p.back() == ' ' || p.back() == '\n')) {
      p.pop_back();
    }
    if (!p.empty()) {
      p = portfile::resolvePath(p);
      if (std::find(paths.begin(), paths.end(), p) == paths.end()) {
        paths.push_back(p);
      }
    }
  };
  if (const char* forced = SDL_getenv("TTYD_MOD_DISC")) { // (tests: the disc image the player would have)
    add(forced);
  } else {
    add(portfile::readFile(userDir + "/last_disc.txt"));
    const std::string lib = portfile::readFile(userDir + "/library.txt");
    size_t at = 0;
    while (at < lib.size()) {
      const size_t end = std::min(lib.find('\n', at), lib.size());
      add(lib.substr(at, end - at));
      at = end + 1;
    }
  }
  std::vector<Disc> out;
  for (const std::string& p : paths) {
    Disc d;
    if (plainGameImage(p, &d.id, &d.size)) {
      d.path = p;
      out.push_back(d);
    }
  }
  return out;
}

Overlay fromPatch(const std::string& patch, const std::string& userDir, const std::string& temp,
                  const std::string& out, const Progress& progress) {
  Overlay result;
  std::vector<Disc> discs = playerDiscs(userDir);
  if (discs.empty()) {
    result.why = portTr("A disc patch goes on a plain disc image (.iso or .gcm) of your game: add one on the Play "
                        "tab first. (A compressed image, .rvz or .ciso, can't take a patch.)");
    return result;
  }
  // this release's discs first
  std::stable_sort(discs.begin(), discs.end(), [](const Disc& a, const Disc& b) {
    return (a.id == PORT_GAME_ID) > (b.id == PORT_GAME_ID);
  });
  {
    IoFile pat;
    pat.io = SDL_IOFromFile(patch.c_str(), "rb");
    if (pat.io == nullptr) {
      result.why = portTr("The patch file couldn't be opened.");
      return result;
    }
    PortPatchReader p{&pat, ioRead, static_cast<uint64_t>(std::max<Sint64>(SDL_GetIOSize(pat.io), 0))};
    PortPatchInfo info;
    char why[300] = "";
    if (!portPatchProbe(&p, &info, why, sizeof(why))) {
      result.why = portTr(why);
      return result;
    }
  }
  SDL_CreateDirectory(temp.c_str());
  const std::string image = temp + "/.mod-applying.iso";
  std::string lastWhy;
  for (const Disc& disc : discs) {
    // room for a whole image for a moment (then only the changed files stay)
    std::error_code ec;
    const auto space = std::filesystem::space(std::filesystem::path(std::u8string(temp.begin(), temp.end())), ec);
    const uint64_t need = disc.size + disc.size / 8 + (256ull << 20);
    if (!ec && space.available < need) {
      char text[300];
      std::snprintf(text, sizeof(text),
                    portTr("Not enough free space: adding it needs about %.1f GB free for a moment (%.1f GB is)."),
                    double(need) / 1e9, double(space.available) / 1e9);
      result.why = text;
      return result;
    }
    IoFile src, pat, img;
    src.io = SDL_IOFromFile(disc.path.c_str(), "rb");
    pat.io = SDL_IOFromFile(patch.c_str(), "rb");
    img.io = SDL_IOFromFile(image.c_str(), "w+b");
    if (src.io == nullptr || pat.io == nullptr || img.io == nullptr) {
      result.why = portTr("The patch, your disc image or the user folder couldn't be opened.");
      SDL_RemovePath(image.c_str());
      return result;
    }
    PortPatchReader s{&src, ioRead, disc.size};
    PortPatchReader p{&pat, ioRead, static_cast<uint64_t>(std::max<Sint64>(SDL_GetIOSize(pat.io), 0))};
    PortPatchWriter w{&img, ioWrite, ioRead};
    uint64_t targetSize = 0;
    char why[300] = "";
    ProgressCtx pc{&progress};
    const int r = portPatchApply(&p, &s, &w, &targetSize, onProgress, &pc, why, sizeof(why));
    std::printf("[mods] patch %s on %s (%s): %s\n", patch.c_str(), disc.path.c_str(), disc.id.c_str(),
                r == PORT_PATCH_OK ? "applied" : why);
    std::fflush(stdout);
    if (r != PORT_PATCH_OK) {
      lastWhy = why;
      SDL_CloseIO(img.io);
      img.io = nullptr;
      SDL_RemovePath(image.c_str());
      continue; // (another disc of the player's may be the one)
    }
    Overlay tried;
    tried.gameId = disc.id;
    tried.disc = disc.path;
    const bool ok = diff(src, disc.size, img, targetSize, out, progress, tried);
    SDL_CloseIO(img.io);
    img.io = nullptr;
    SDL_RemovePath(image.c_str());
    tried.ok = ok;
    return tried;
  }
  result.why = portTr("None of your disc images is the one this patch is for.");
  if (!lastWhy.empty()) {
    result.why += " (" + std::string(portTr(lastWhy.c_str())) + ")";
  }
  return result;
}

Overlay fromImage(const std::string& image, const std::string& userDir, const std::string& out,
                  const Progress& progress) {
  Overlay result;
  std::string id;
  uint64_t size = 0;
  if (!plainGameImage(image, &id, &size)) {
    result.why = portTr("It isn't a plain disc image of the game.");
    return result;
  }
  // the player's disc of the same release: the same ID, else the same region (a mod that renamed its ID); never one
  // the launcher found modded (its code files not the release's: disc_code.txt, launcher_ui.cpp's codeCheck)
  const std::vector<Disc> discs = playerDiscs(userDir);
  std::vector<std::string> modded;
  {
    const std::string text = portfile::readFile(userDir + "/disc_code.txt");
    size_t at = 0;
    while (at < text.size()) {
      const size_t end = std::min(text.find('\n', at), text.size());
      std::string line = text.substr(at, end - at);
      at = end + 1;
      while (!line.empty() && line.back() == '\r') {
        line.pop_back();
      }
      // size, modified, differ, files, answered, path
      size_t tab = 0, field = 0, differAt = 0;
      for (size_t k = 0; k < line.size() && field < 5; k++) {
        if (line[k] == '\t') {
          field++;
          if (field == 2) {
            differAt = k + 1;
          }
          tab = k + 1;
        }
      }
      if (field == 5 && std::atoi(line.c_str() + differAt) > 0) {
        modded.push_back(portfile::resolvePath(line.substr(tab)));
      }
    }
  }
  const Disc* best = nullptr;
  for (const Disc& d : discs) {
    if (d.path == image || std::find(modded.begin(), modded.end(), d.path) != modded.end()) {
      continue;
    }
    if (d.id == id) {
      best = &d;
      break;
    }
    if (best == nullptr && d.id[3] == id[3]) {
      best = &d;
    }
  }
  if (best == nullptr) {
    char text[300];
    std::snprintf(text, sizeof(text),
                  portTr("A modded disc image is compared with your own disc to keep only what it changes: add your "
                         "plain disc image (.iso) of the same release (%s) on the Play tab first."),
                  id.c_str());
    result.why = text;
    return result;
  }
  IoFile src, img;
  src.io = SDL_IOFromFile(best->path.c_str(), "rb");
  img.io = SDL_IOFromFile(image.c_str(), "rb");
  if (src.io == nullptr || img.io == nullptr) {
    result.why = portTr("The modded image or your disc image couldn't be opened.");
    return result;
  }
  result.gameId = best->id;
  result.disc = best->path;
  result.ok = diff(src, best->size, img, size, out, progress, result);
  return result;
}

bool importCode(const PortCodeImportInput& in, const std::string& out, Overlay& result) {
  const PortCodeImport im = portCodeImport(in);
  for (const std::string& line : im.log) {
    std::printf("%s\n", line.c_str());
  }
  std::fflush(stdout);
  if (!im.patches.empty()) {
    const std::string dir = out + "/patches";
    SDL_CreateDirectory(dir.c_str());
    if (!portfile::writeAll(dir + "/code_import.txt", im.patches.data(), im.patches.size())) {
      result.why = portTr("The mod's files couldn't be written (is the storage full?).");
      return false;
    }
  }
  result.data += im.data;
  result.tweaks += im.tweaks;
  result.left += im.left;
  result.codeLeft = result.codeLeft || im.left > 0;
  for (const std::string& line : im.notApplied) {
    result.notImported.push_back(line);
  }
  if (!result.notImported.empty()) {
    std::string text = "What this mod changes that doesn't apply in Paper Cut:\n\n";
    for (const std::string& line : result.notImported) {
      text += (line.rfind("  ", 0) == 0 ? "  " : "- ") + line + "\n";
    }
    portfile::writeAll(out + "/not_imported.txt", text.data(), text.size());
  }
  return true;
}

bool releaseFile(const std::string& userDir, const std::string& gameId, const std::string& discPath,
                 std::vector<uint8_t>& out) {
  const std::string want = lower(discPath);
  for (const Disc& disc : playerDiscs(userDir)) {
    if (disc.id != gameId) {
      continue;
    }
    IoFile f;
    f.io = SDL_IOFromFile(disc.path.c_str(), "rb");
    if (f.io == nullptr) {
      continue;
    }
    if (want == "/main.dol") {
      if (readDol(f, disc.size, out)) {
        return true;
      }
      continue;
    }
    struct Find {
      std::string want;
      uint64_t at = 0;
      uint32_t size = 0;
      bool found = false;
      static int on(void* user, const char* path, uint64_t offset, uint32_t size) {
        auto* fd = static_cast<Find*>(user);
        if (lower(path) == fd->want) {
          fd->at = offset;
          fd->size = size;
          fd->found = true;
          return 1;
        }
        return 0;
      }
    } find{want};
    const PortPatchReader r{&f, ioRead, disc.size};
    char why[200] = "";
    portDiscListFiles(&r, Find::on, &find, why, sizeof(why));
    if (find.found) {
      out.resize(find.size);
      if (ioRead(&f, find.at, out.data(), find.size) == static_cast<int64_t>(find.size)) {
        return true;
      }
    }
  }
  if (want == "/main.dol" || gameId != PORT_GAME_ID) {
    return false;
  }
  // the disc the game has open (its code files are never a mod's: the overlay keeps none)
  DVDFileInfo info;
  if (!DVDOpen(discPath.c_str(), &info)) {
    return false;
  }
  const s32 length = static_cast<s32>(info.length);
  out.assign((size_t(length) + 31) & ~size_t(31), 0);
  const bool ok = DVDReadPrio(&info, out.data(), static_cast<s32>(out.size()), 0, 2) >= length;
  DVDClose(&info);
  out.resize(ok ? size_t(length) : 0);
  return ok;
}

} // namespace modimg
