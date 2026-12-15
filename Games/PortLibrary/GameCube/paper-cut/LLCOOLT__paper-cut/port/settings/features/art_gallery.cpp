// The remake's Art Gallery (port/include/port/art_gallery.h): the reader. The pieces are found in the linked folder's
// gallery texture sets (their headers only, a few kilobytes unpacked each), and a piece looked at is read on a thread
// of its own: its set unpacked whole (kept while the wall is up, one set at a time), the piece decoded, made at most
// 1920 across (an area average) and laid out as the game's GX texture. Nothing is written anywhere. Its switch's
// row: Games and mods > Remake, "Art gallery".
#include "../hd/remake_tex.h"
#include "port/art_gallery.h"
#include "port/discover.h"
#include "port/remake_elf.h"
#include "port/remake_music.h"
#include "port/settings.h"

#include <SDL3/SDL_timer.h>

#ifdef PORT_HAVE_ZSTD
#include <zstd.h>
#endif

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {

constexpr int kGroups = 10; // the prologue, the eight chapters, the specials
constexpr int kMaxWidth = 1920;

struct Piece {
  int group = 0, number = 0;
  int file = 0;     // its set (kGroups' order)
  int tex = -1;     // its texture in the set
  int thumb = -1;   // its thumbnail's, -1 none
};

struct Made {
  std::vector<uint8_t> tiled; // GX RGBA8
  int w = 0, h = 0, tw = 0, th = 0;
  bool failed = false;
  uint64_t used = 0;
};

struct ArtGalleryShared {
  std::mutex lock;
  std::vector<Piece> pieces;
  std::string scannedFor = "\x01";
  std::map<int, std::unique_ptr<Made>> made; // key: piece * 2 + thumb
  std::deque<std::pair<uint64_t, std::unique_ptr<Made>>> gone; // let go, freed a moment later (queued draws)
  std::vector<int> wanted; // keys asked for, newest last
  std::vector<uint8_t> set;
};
// Heap-allocated so detached worker threads never touch destroyed statics on exit().
ArtGalleryShared& sArtShared = *new ArtGalleryShared;
std::mutex& sLock = sArtShared.lock;
std::vector<Piece>& sPieces = sArtShared.pieces;
std::atomic<int> sCount{-2}; // -2 not looked, -1 looking, else the pieces found
std::string& sScannedFor = sArtShared.scannedFor;
std::map<int, std::unique_ptr<Made>>& sMade = sArtShared.made;
std::deque<std::pair<uint64_t, std::unique_ptr<Made>>>& sGone = sArtShared.gone;
std::atomic<bool> sBusy{false};
std::vector<int>& sWanted = sArtShared.wanted;
uint64_t sTick = 0;

// the worker's own: one set unpacked
int sSetFile = -1;
std::vector<uint8_t>& sSet = sArtShared.set;

const char* setPath(int group, char* out, size_t size) {
  if (group == kGroups - 1) {
    std::snprintf(out, size, "ui/gallery/special.bntx.zst");
  } else {
    std::snprintf(out, size, "ui/gallery/stage%d.bntx.zst", group);
  }
  return out;
}

uint32_t le32(const uint8_t* p) {
  return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24;
}
uint64_t le64(const uint8_t* p) {
  return uint64_t(le32(p)) | uint64_t(le32(p + 4)) << 32;
}

// a file's bytes, read whole or its first max (a content:// document on Android through portRemakeOpenRead)
bool readRaw(const char* path, std::vector<uint8_t>& out, size_t max = 512u << 20) {
  FILE* f = portRemakeOpenRead(path);
  if (f == nullptr) {
    return false;
  }
  uint8_t buf[1 << 16];
  size_t n;
  out.clear();
  try {
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) {
      out.insert(out.end(), buf, buf + n);
      if (out.size() >= max) {
        break;
      }
    }
  } catch (const std::bad_alloc&) {
    out.clear();
  }
  std::fclose(f);
  return !out.empty();
}

// a Zstandard file's first bytes only (a set's header: its texture table), up to want; false if it isn't one
bool unzstdHead(const std::vector<uint8_t>& raw, size_t want, std::vector<uint8_t>& out) {
#ifdef PORT_HAVE_ZSTD
  if (raw.size() < 4 || le32(raw.data()) != 0xFD2FB528u) {
    return false;
  }
  ZSTD_DStream* ds = ZSTD_createDStream();
  if (ds == nullptr) {
    return false;
  }
  ZSTD_initDStream(ds);
  out.assign(want, 0);
  ZSTD_inBuffer in{raw.data(), raw.size(), 0};
  ZSTD_outBuffer o{out.data(), out.size(), 0};
  bool ok = true;
  while (o.pos < o.size && in.pos < in.size) {
    const size_t r = ZSTD_decompressStream(ds, &o, &in);
    if (ZSTD_isError(r)) {
      ok = false;
      break;
    }
    if (r == 0) {
      break;
    }
  }
  ZSTD_freeDStream(ds);
  out.resize(o.pos);
  return ok && o.pos >= 0x40;
#else
  (void)raw;
  (void)want;
  (void)out;
  return false;
#endif
}

// a set's textures from its header (the BNTX's texture-info table: each one's size, in order); false if it isn't one
bool headSizes(const std::vector<uint8_t>& d, std::vector<std::pair<int, int>>& sizes) {
  if (d.size() < 0x40 || std::memcmp(d.data(), "BNTX", 4) != 0 || std::memcmp(d.data() + 0x20, "NX  ", 4) != 0) {
    return false;
  }
  const uint32_t count = le32(d.data() + 0x24);
  const uint64_t arr = le64(d.data() + 0x28);
  if (count == 0 || count > 4096 || arr + uint64_t(count) * 8 > d.size()) {
    return false;
  }
  for (uint32_t i = 0; i < count; i++) {
    const uint64_t ti = le64(d.data() + arr + i * 8);
    if (ti + 0x30 > d.size() || std::memcmp(d.data() + ti, "BRTI", 4) != 0) {
      return false;
    }
    sizes.emplace_back(int(le32(d.data() + ti + 0x24)), int(le32(d.data() + ti + 0x28)));
  }
  return true;
}

// the pieces: each set's large textures in order, each with the small one after it as its thumbnail
void scan() {
  std::vector<Piece> found;
  if (rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    std::printf("[art] the remake's files are of a release Paper Cut doesn't read: no gallery\n");
  } else {
    for (int g = 0; g < kGroups; g++) {
      char rel[64], path[1400];
      std::vector<uint8_t> raw, head;
      std::vector<std::pair<int, int>> sizes;
      if (!portRemakeFolderFile(setPath(g, rel, sizeof(rel)), path, sizeof(path)) || !readRaw(path, raw, 512u << 10) ||
          !unzstdHead(raw, 256 * 1024, head) || !headSizes(head, sizes)) {
        continue;
      }
      int number = 0;
      for (size_t t = 0; t < sizes.size(); t++) {
        if (sizes[t].first < 512 || sizes[t].second < 256) {
          continue; // (a thumbnail: its piece's, before it)
        }
        Piece p;
        p.group = g;
        p.number = ++number;
        p.file = g;
        p.tex = int(t);
        if (t + 1 < sizes.size() && sizes[t + 1].first < 512) {
          p.thumb = int(t + 1);
        }
        found.push_back(p);
      }
    }
    std::printf("[art] %d pieces found in the remake's gallery\n", int(found.size()));
  }
  std::fflush(stdout);
  std::lock_guard<std::mutex> g(sLock);
  sPieces = std::move(found);
  sCount = int(sPieces.size());
}

void tile(const hd::Image& img, Made& m) {
  m.w = img.w;
  m.h = img.h;
  m.tw = (img.w + 3) / 4 * 4;
  m.th = (img.h + 3) / 4 * 4;
  m.tiled.assign(size_t(m.tw) * size_t(m.th) * 4, 0);
  const int tilesX = m.tw / 4;
  for (int ty = 0; ty < m.th / 4; ty++) {
    for (int tx = 0; tx < tilesX; tx++) {
      uint8_t* t = m.tiled.data() + (size_t(ty) * tilesX + tx) * 64;
      for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
          const int px = tx * 4 + x, py = ty * 4 + y, k = y * 4 + x;
          if (px < img.w && py < img.h) {
            const uint8_t* p = img.px.data() + (size_t(py) * img.w + px) * 4;
            t[k * 2] = 255; // (the art is opaque)
            t[k * 2 + 1] = p[0];
            t[32 + k * 2] = p[1];
            t[32 + k * 2 + 1] = p[2];
          }
        }
      }
    }
  }
}

// an area average down to w x h (each output pixel the mean of the source pixels it covers, by their share)
hd::Image shrink(const hd::Image& in, int w, int h) {
  hd::Image out;
  out.resize(w, h);
  const double sx = double(in.w) / w, sy = double(in.h) / h;
  std::vector<double> row(size_t(w) * 3);
  for (int y = 0; y < h; y++) {
    std::fill(row.begin(), row.end(), 0.0);
    const double y0 = y * sy, y1 = (y + 1) * sy;
    double wsum = 0.0;
    for (int iy = int(y0); iy < in.h && iy < y1; iy++) {
      const double wy = std::min(y1, double(iy + 1)) - std::max(y0, double(iy));
      wsum += wy;
      const uint8_t* src = in.px.data() + size_t(iy) * in.w * 4;
      for (int x = 0; x < w; x++) {
        const double x0 = x * sx, x1 = (x + 1) * sx;
        double r = 0, g = 0, b = 0;
        for (int ix = int(x0); ix < in.w && ix < x1; ix++) {
          const double wx = std::min(x1, double(ix + 1)) - std::max(x0, double(ix));
          r += wx * src[ix * 4];
          g += wx * src[ix * 4 + 1];
          b += wx * src[ix * 4 + 2];
        }
        row[x * 3] += wy * r / sx;
        row[x * 3 + 1] += wy * g / sx;
        row[x * 3 + 2] += wy * b / sx;
      }
    }
    for (int x = 0; x < w; x++) {
      uint8_t* o = out.at(x, y);
      for (int c = 0; c < 3; c++) {
        o[c] = uint8_t(std::clamp(row[x * 3 + c] / std::max(wsum, 1e-6) + 0.5, 0.0, 255.0));
      }
      o[3] = 255;
    }
  }
  return out;
}

void make(int key) {
  Piece p;
  {
    std::lock_guard<std::mutex> g(sLock);
    if (key / 2 >= int(sPieces.size())) {
      return;
    }
    p = sPieces[size_t(key / 2)];
  }
  auto m = std::make_unique<Made>();
  const int tex = key % 2 == 1 ? p.thumb : p.tex;
  std::string err;
  if (sSetFile != p.file) {
    char rel[64], path[1400];
    std::vector<uint8_t> raw;
    sSet.clear();
    sSet.shrink_to_fit();
    sSetFile = -1;
    if (portRemakeFolderFile(setPath(p.file, rel, sizeof(rel)), path, sizeof(path)) && readRaw(path, raw) &&
        rtex::unzstd(raw.data(), raw.size(), sSet)) {
      sSetFile = p.file;
    }
  }
  rtex::Bntx b;
  hd::Image img;
  if (tex < 0 || sSetFile != p.file || !rtex::parseBntx(sSet.data(), sSet.size(), b, err) ||
      tex >= int(b.textures.size()) || !rtex::decodeTexture(b, b.textures[size_t(tex)], img, err)) {
    std::printf("[art] piece %d (%d-%d) can't be read%s%s\n", key / 2 + 1, p.group, p.number,
                err.empty() ? "" : ": ", err.c_str());
    m->failed = true;
  } else {
    if (img.w > kMaxWidth) {
      img = shrink(img, kMaxWidth, std::max(1, int(double(img.h) * kMaxWidth / img.w + 0.5)));
    }
    tile(img, *m);
    std::printf("[art] piece %d (%d-%d)%s: %d x %d\n", key / 2 + 1, p.group, p.number, key % 2 ? " thumbnail" : "",
                m->w, m->h);
  }
  std::fflush(stdout);
  std::lock_guard<std::mutex> g(sLock);
  m->used = sTick;
  sMade[key] = std::move(m);
}

// the reader's thread: the newest wish first, until none is left
void work() {
  for (;;) {
    int key = -1;
    {
      std::lock_guard<std::mutex> g(sLock);
      while (!sWanted.empty()) {
        const int k = sWanted.back();
        sWanted.pop_back();
        if (sMade.find(k) == sMade.end()) {
          key = k;
          break;
        }
      }
      if (key < 0) {
        sBusy = false;
        return;
      }
    }
    make(key);
  }
}

void freeGone(bool all) {
  const uint64_t now = SDL_GetTicks();
  while (!sGone.empty() && (all || now - sGone.front().first > 400)) {
    sGone.pop_front();
  }
}

int* sSwitch;

} // namespace

extern "C" int portArtGalleryOn(void) {
  if (sSwitch == nullptr) {
    sSwitch = portSettingsDeclare("remake_gallery", 1, 0, 1);
  }
  return sSwitch != nullptr && *sSwitch != 0 && portRemakeMusicFolder()[0] != '\0' &&
         rtRemakeVersion() != RT_REMAKE_UNSUPPORTED;
}

extern "C" int portArtGalleryCount(void) {
  const char* folder = portRemakeMusicFolder();
  if (sScannedFor != folder && !sBusy.exchange(true)) {
    // (a new folder: looked at again, on the reader's thread)
    sScannedFor = folder;
    {
      std::lock_guard<std::mutex> g(sLock);
      sPieces.clear();
      for (auto& it : sMade) {
        sGone.emplace_back(SDL_GetTicks(), std::move(it.second));
      }
      sMade.clear();
    }
    sCount = -1;
    std::thread([] {
      scan();
      sSetFile = -1;
      sSet.clear();
      sSet.shrink_to_fit();
      sBusy = false;
    }).detach();
  }
  const int n = sCount.load();
  if (n > 0) {
    portDiscoverReady("remake_gallery");
  }
  return n < 0 ? -1 : n;
}

extern "C" int portArtGalleryGroup(int i) {
  std::lock_guard<std::mutex> g(sLock);
  return i >= 0 && i < int(sPieces.size()) ? sPieces[size_t(i)].group : 0;
}

extern "C" int portArtGalleryNumber(int i) {
  std::lock_guard<std::mutex> g(sLock);
  return i >= 0 && i < int(sPieces.size()) ? sPieces[size_t(i)].number : 0;
}

extern "C" const void* portArtGalleryTexture(int i, int thumb, int* w, int* h, int* texW, int* texH) {
  const int key = i * 2 + (thumb ? 1 : 0);
  std::lock_guard<std::mutex> g(sLock);
  sTick++;
  freeGone(false);
  if (i < 0 || i >= int(sPieces.size())) {
    return nullptr;
  }
  auto it = sMade.find(key);
  if (it != sMade.end()) {
    Made& m = *it->second;
    m.used = sTick;
    if (m.failed) {
      return nullptr;
    }
    *w = m.w;
    *h = m.h;
    *texW = m.tw;
    *texH = m.th;
    return m.tiled.data();
  }
  // asked for: on the reader's thread (the newest first); the oldest made ones let go past a few
  if (std::find(sWanted.begin(), sWanted.end(), key) == sWanted.end()) {
    sWanted.push_back(key);
    if (sWanted.size() > 6) {
      sWanted.erase(sWanted.begin());
    }
  }
  int fulls = 0, thumbs = 0;
  for (auto& m : sMade) {
    (m.first % 2 ? thumbs : fulls)++;
  }
  while (fulls > 2 || thumbs > 24) {
    auto oldest = sMade.end();
    for (auto m = sMade.begin(); m != sMade.end(); ++m) {
      if ((fulls > 2 ? m->first % 2 == 0 : m->first % 2 == 1) &&
          (oldest == sMade.end() || m->second->used < oldest->second->used)) {
        oldest = m;
      }
    }
    if (oldest == sMade.end()) {
      break;
    }
    (oldest->first % 2 ? thumbs : fulls)--;
    sGone.emplace_back(SDL_GetTicks(), std::move(oldest->second));
    sMade.erase(oldest);
  }
  if (!sBusy.exchange(true)) {
    std::thread(work).detach();
  }
  return nullptr;
}

extern "C" void portArtGalleryRelease(void) {
  std::lock_guard<std::mutex> g(sLock);
  freeGone(false);
  if (sMade.empty() && sWanted.empty()) {
    return;
  }
  for (auto& it : sMade) {
    sGone.emplace_back(SDL_GetTicks(), std::move(it.second));
  }
  sMade.clear();
  sWanted.clear();
  if (!sBusy.exchange(true)) {
    std::thread([] { // (the set unpacked let go on the reader's own thread, never under it)
      sSetFile = -1;
      sSet.clear();
      sSet.shrink_to_fit();
      sBusy = false;
    }).detach();
  }
  std::printf("[art] the wall closed: the pieces let go\n");
  std::fflush(stdout);
}

namespace {

const bool sAdded = [] {
  sSwitch = portSettingsDeclare("remake_gallery", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Art gallery",
                        "With the remake linked: the trophy room's wall has the remake's Art Gallery, its concept art "
                        "and sketches read from your own copy. A piece opens with each few Star Pieces you find.",
                        0, "remake_gallery", "art gallery remake concept art sketches trophy room star pieces");
  return true;
}();

} // namespace
