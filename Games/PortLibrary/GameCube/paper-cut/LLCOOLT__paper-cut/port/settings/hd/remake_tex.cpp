// Remake icons' reader (remake_tex.h). From public format descriptions only: Zstandard (RFC 8878, the reference
// library), BNTX and BFRES (as the community's format pages describe them), the Tegra X1
// block-linear layout (NVIDIA's Tegra X1 TRM) and BC1-BC7 (Microsoft's Direct3D 11 block compression docs).
#include "remake_tex.h"
#include "port/remake_names.h"

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <memory>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <new>
#include <string>
#include <system_error>
#include <thread>
#include <unordered_map>
#include <unordered_set>

#ifdef __ANDROID__
#include "port/remake_music.h" // (a picked tree as the remake's folder: PORT_REMAKE_TREE_ROOT)
#endif

#ifdef PORT_HAVE_ZSTD
#include <zstd.h>
#endif

namespace rtex {

namespace {

uint16_t le16(const uint8_t* p) { return uint16_t(p[0] | p[1] << 8); }
uint32_t le32(const uint8_t* p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }
uint64_t le64(const uint8_t* p) { return uint64_t(le32(p)) | uint64_t(le32(p + 4)) << 32; }

} // namespace

bool unzstd(const uint8_t* data, size_t size, std::vector<uint8_t>& out) {
#ifdef PORT_HAVE_ZSTD
  if (size < 4 || le32(data) != 0xFD2FB528u) {
    return false;
  }
  const unsigned long long known = ZSTD_getFrameContentSize(data, size);
  if (known != ZSTD_CONTENTSIZE_UNKNOWN && known != ZSTD_CONTENTSIZE_ERROR) {
    if (known > (1ull << 31)) {
      return false;
    }
    try {
      out.resize(size_t(known));
    } catch (const std::bad_alloc&) {
      // (a size from the file's own header, more than the device has: a damaged or junk file, never the end of
      // the reader's thread and the game with it)
      out.clear();
      return false;
    }
    const size_t got = ZSTD_decompress(out.data(), out.size(), data, size);
    if (ZSTD_isError(got) || got != known) {
      return false;
    }
    return true;
  }
  // no size in the frame: stream it
  ZSTD_DStream* ds = ZSTD_createDStream();
  if (!ds) {
    return false;
  }
  ZSTD_initDStream(ds);
  out.clear();
  std::vector<uint8_t> buf(ZSTD_DStreamOutSize());
  ZSTD_inBuffer in{data, size, 0};
  bool ok = true;
  while (in.pos < in.size) {
    ZSTD_outBuffer o{buf.data(), buf.size(), 0};
    const size_t r = ZSTD_decompressStream(ds, &o, &in);
    if (ZSTD_isError(r)) {
      ok = false;
      break;
    }
    if (out.size() + o.pos > (size_t(1) << 31)) {
      ok = false; // (more than any of the remake's files: a damaged or junk stream)
      break;
    }
    try {
      out.insert(out.end(), buf.data(), buf.data() + o.pos);
    } catch (const std::bad_alloc&) {
      ok = false;
      break;
    }
    if (r == 0 && in.pos >= in.size) {
      break;
    }
  }
  ZSTD_freeDStream(ds);
  return ok;
#else
  (void)data;
  (void)size;
  (void)out;
  return false;
#endif
}

// One allocation of the file's own size (no byte-at-a-time growth); a failed allocation or a short read is an
// unreadable file, never a crash (a remake run once died in std::bad_alloc here loading Luigi's model)
namespace {

// a picked tree's file read whole (Android: remake_music.h's PORT_REMAKE_TREE_ROOT); false if it can't be
bool readTreeFile(const std::string& path, std::vector<uint8_t>& raw, long long& size) {
#ifdef __ANDROID__
  std::FILE* f = portRemakeTreeOpen(path.c_str());
  if (f == nullptr) {
    return false;
  }
  // (each way it can't be read whole is said: a room's mesh or texture set left unread fell back to the GameCube's
  // with no line saying why. Android's stdout is line-buffered: each line is out at once)
  bool ok = false;
  const char* why = nullptr;
  if (std::fseek(f, 0, SEEK_END) == 0) {
    const long end = std::ftell(f);
    size = end;
    if (end < 0 || (unsigned long long)end > (1ull << 31)) {
      why = "its size can't be told or is over 2 GB";
    } else if (std::fseek(f, 0, SEEK_SET) != 0) {
      why = "it can't be read from its start";
    } else {
      raw.resize(size_t(end)); // (bad_alloc: the caller's catch)
      const size_t got = raw.empty() ? 0 : std::fread(raw.data(), 1, raw.size(), f);
      ok = got == raw.size();
      if (!ok) {
        std::printf("[remake3d] %s: read %zu of its %ld bytes through the picked folder (cut short: left unread)\n",
                    path.c_str(), got, end);
      }
    }
  } else {
    // a provider that hands a stream rather than a file (no seeking: some cloud or USB folders): read to its end
    std::clearerr(f);
    uint8_t buf[1 << 16];
    size_t n = 0;
    raw.clear();
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0 && raw.size() + n <= (size_t(1) << 31)) {
      raw.insert(raw.end(), buf, buf + n); // (bad_alloc: the caller's catch)
    }
    size = (long long)raw.size();
    ok = n == 0 && !std::ferror(f);
    if (!ok) {
      why = "its stream broke off or is over 2 GB";
    } else {
      static bool said = false;
      if (!said) {
        said = true;
        std::printf("[remake3d] the picked folder hands streams, not files (no seeking): read whole from the start "
                    "(%s, %lld bytes)\n",
                    path.c_str(), size);
      }
    }
  }
  if (why != nullptr) {
    std::printf("[remake3d] %s: can't be read whole through the picked folder: %s (left unread)\n", path.c_str(), why);
  }
  std::fclose(f);
  return ok;
#else
  (void)path;
  (void)raw;
  (void)size;
  return false;
#endif
}

bool treePath(const std::string& path) {
#ifdef __ANDROID__
  return portRemakeIsTreePath(path.c_str()) != 0;
#else
  (void)path;
  return false;
#endif
}

} // namespace

bool exists(const std::string& path) {
  if (treePath(path)) {
#ifdef __ANDROID__
    return portRemakeTreeStat(path.c_str()) != 0;
#endif
  }
  std::error_code ec;
  return std::filesystem::exists(std::filesystem::path(path), ec);
}

bool isDir(const std::string& path) {
  if (treePath(path)) {
#ifdef __ANDROID__
    return portRemakeTreeStat(path.c_str()) == 2;
#endif
  }
  std::error_code ec;
  return std::filesystem::is_directory(std::filesystem::path(path), ec);
}

bool isFile(const std::string& path) {
  if (treePath(path)) {
#ifdef __ANDROID__
    return portRemakeTreeStat(path.c_str()) == 1;
#endif
  }
  std::error_code ec;
  return std::filesystem::is_regular_file(std::filesystem::path(path), ec);
}

std::vector<Entry> listDir(const std::string& dir) {
  std::vector<Entry> out;
  if (treePath(dir)) {
#ifdef __ANDROID__
    if (char* list = portRemakeTreeList(dir.c_str())) {
      for (char* line = list; *line != '\0';) {
        char* nl = std::strchr(line, '\n');
        if (nl != nullptr) {
          *nl = '\0';
        }
        if (char* tab = std::strchr(line, '\t')) {
          *tab = '\0';
          out.push_back(Entry{line, tab[1] == '1'});
        }
        if (nl == nullptr) {
          break;
        }
        line = nl + 1;
      }
      std::free(list);
    }
#endif
    return out;
  }
  std::error_code ec;
  for (std::filesystem::directory_iterator it(std::filesystem::path(dir), ec), end; !ec && it != end; it.increment(ec)) {
    const auto& e = *it;
    std::error_code ec2;
    out.push_back(Entry{e.path().filename().string(), e.is_directory(ec2)});
  }
  return out;
}

namespace {
bool firstRead(const std::string& path, size_t size) {
  static std::mutex m;
  static std::unordered_set<std::string> seen;
  std::string key = path; // (one spelling for the same file: "a\b" and "a/b")
  std::replace(key.begin(), key.end(), '\\', '/');
  std::lock_guard<std::mutex> lock(m);
  return seen.insert(key + "|" + std::to_string(size)).second;
}

// the names in a file's bytes (rtNameSeen), its textures' pixels left out: a BNTX's (or one inside a model's) image
// data is most of its bytes and holds no name, and scanning it was up to 0.8 s of the game thread for one texture
// set at a room's load (MAR.M.bntx, 42 MB unpacked, 12-05). Everything else is scanned as before: the headers, the
// texture infos, the string tables.
void namesSeen(const uint8_t* d, size_t n) {
  std::vector<std::pair<size_t, size_t>> skip;
  for (const size_t off : findBntx(d, n)) {
    const size_t len = std::min<size_t>(n - off, std::max<size_t>(le32(d + off + 0x1C), 0x58));
    Bntx b;
    std::string err;
    if (!parseBntx(d + off, len, b, err)) {
      continue;
    }
    for (const Texture& t : b.textures) {
      if (t.dataSize >= 4096 && t.dataOffset < len && t.dataSize <= len - t.dataOffset) {
        skip.emplace_back(off + t.dataOffset, off + t.dataOffset + t.dataSize);
      }
    }
  }
  std::sort(skip.begin(), skip.end());
  size_t at = 0;
  for (const auto& [a, b] : skip) {
    if (a > at) {
      rtNameSeen(reinterpret_cast<const char*>(d + at), a - at);
    }
    at = std::max(at, b);
  }
  if (at < n) {
    rtNameSeen(reinterpret_cast<const char*>(d + at), n - at);
  }
}
} // namespace

namespace {
bool readFileNow(const std::string& path, std::vector<uint8_t>& out) {
  long long end = 0;
  // ($TTYD_REMAKE_PERF=1) a read slower than 50 ms is said with its parts: the file's read, its unpacking, the names
  static const bool perf = [] {
    const char* e = std::getenv("TTYD_REMAKE_PERF");
    return e != nullptr && e[0] == '1';
  }();
  const auto t0 = std::chrono::steady_clock::now();
  try {
    std::vector<uint8_t> raw;
    if (treePath(path)) {
      if (!readTreeFile(path, raw, end)) {
        return false;
      }
    } else {
      std::ifstream f(path, std::ios::binary | std::ios::ate);
      if (!f) {
        return false;
      }
      end = f.tellg();
      if (end < 0 || (unsigned long long)end > (1ull << 31)) {
        return false;
      }
      f.seekg(0);
      raw.resize(static_cast<size_t>(end));
      if (!raw.empty() && !f.read(reinterpret_cast<char*>(raw.data()), std::streamsize(raw.size()))) {
        return false;
      }
    }
    const auto t1 = std::chrono::steady_clock::now();
    bool ok = true;
    if (raw.size() >= 4 && le32(raw.data()) == 0xFD2FB528u) {
      ok = unzstd(raw.data(), raw.size(), out);
#ifdef PORT_HAVE_ZSTD
      if (!ok) {
        // (a copy cut short, or an incomplete transfer to a phone: said, not a silent GameCube fallback)
        std::printf("[remake3d] %s: %lld bytes read but they don't unpack (the file cut short or damaged?)\n",
                    path.c_str(), end);
      }
#endif
      std::vector<uint8_t>().swap(raw); // (the packed bytes go before the scan below: not both at once)
    } else {
      out = std::move(raw);
    }
    const auto t2 = std::chrono::steady_clock::now();
    // (the names in it answer the committed tables' keys: port/remake_names.h). Once a file a run: the same bytes
    // read again (a model let go and loaded again, an area's set, the light cubes each light state reads) have no
    // name the first read didn't add, and the scan of every byte was a tenth of a room change's load (12-05)
    if (ok && !out.empty() && firstRead(path, out.size())) {
      namesSeen(out.data(), out.size());
    }
    if (perf) {
      const auto t3 = std::chrono::steady_clock::now();
      const auto ms = [](auto a, auto b) { return std::chrono::duration<double, std::milli>(b - a).count(); };
      if (ms(t0, t3) >= 50.0) {
        std::printf("[remakeperf] slow read %s: %.1f ms (%lld bytes read %.1f ms, %zu unpacked %.1f ms, names "
                    "%.1f ms)\n",
                    path.c_str(), ms(t0, t3), end, ms(t0, t1), out.size(), ms(t1, t2), ms(t2, t3));
      }
    }
    return ok;
  } catch (const std::bad_alloc&) {
    std::fprintf(stderr, "[remake3d] %s: out of memory reading it (%lld bytes)\n", path.c_str(), (long long)end);
    out.clear();
    return false;
  }
}

// ---- Files read ahead (readAhead): a queue two threads of their own read from, whole and unpacked, names scanned
struct Ahead {
  std::string path;
  int state = 0; // 0 queued, 1 being read, 2 read, 3 taken or let go
  bool dropped = false;
  bool claimed = false;
  bool ok = false;
  std::vector<uint8_t> bytes;
};
std::mutex sAheadM;
std::condition_variable sAheadCv;
std::deque<std::shared_ptr<Ahead>> sAheadQ;
std::unordered_map<std::string, std::shared_ptr<Ahead>> sAhead; // (by aheadKey: the queued, being read and read)
size_t sAheadBytes = 0;                                          // (the read ones' bytes, not taken yet)
int sAheadThreads = 0;
constexpr int kAheadThreads = 2;
// (at most this much read and not taken: past it the rest are left to their readers, as before)
constexpr size_t kAheadCap = size_t(160) << 20;

std::string aheadKey(const std::string& path) {
  std::string key = path;
  std::replace(key.begin(), key.end(), '\\', '/');
  return key;
}

void aheadWorker() {
  std::unique_lock<std::mutex> lk(sAheadM);
  for (;;) {
    if (sAheadQ.empty()) {
      if (!sAheadCv.wait_for(lk, std::chrono::seconds(2), [] { return !sAheadQ.empty(); })) {
        sAheadThreads--; // (idle: the thread ends; the next readAhead starts one)
        return;
      }
      continue;
    }
    const std::shared_ptr<Ahead> a = sAheadQ.front();
    sAheadQ.pop_front();
    if (a->state != 0) {
      continue; // (taken by its reader before its turn, or let go)
    }
    if (sAheadBytes >= kAheadCap) {
      a->state = 3;
      sAhead.erase(aheadKey(a->path));
      continue;
    }
    a->state = 1;
    lk.unlock();
    std::vector<uint8_t> b;
    const bool ok = readFileNow(a->path, b);
    lk.lock();
    a->ok = ok;
    if (!a->dropped) {
      a->bytes = std::move(b);
      if (!a->claimed) {
        sAheadBytes += a->bytes.size();
      }
    }
    a->state = 2;
    sAheadCv.notify_all();
  }
}

bool aheadOff() {
  static const bool off = [] {
    const char* e = std::getenv("TTYD_REMAKE_READAHEAD");
    return e != nullptr && e[0] == '0';
  }();
  return off;
}
} // namespace

void readAhead(const std::string& path) {
  if (path.empty() || aheadOff()) {
    return;
  }
  std::lock_guard<std::mutex> lk(sAheadM);
  const std::string key = aheadKey(path);
  if (sAhead.count(key) != 0 || sAheadBytes >= kAheadCap) {
    return;
  }
  auto a = std::make_shared<Ahead>();
  a->path = path;
  sAhead[key] = a;
  sAheadQ.push_back(a);
  if (sAheadThreads < kAheadThreads) {
    sAheadThreads++;
    std::thread(aheadWorker).detach();
  }
  sAheadCv.notify_one();
}

void readAheadDrop() {
  std::lock_guard<std::mutex> lk(sAheadM);
  for (auto& [key, a] : sAhead) {
    a->dropped = true;
    if (a->state == 0 || a->state == 2) {
      a->state = 3;
    }
    std::vector<uint8_t>().swap(a->bytes);
  }
  sAhead.clear();
  sAheadQ.clear();
  sAheadBytes = 0;
}

bool readFile(const std::string& path, std::vector<uint8_t>& out) {
  if (!aheadOff()) {
    std::unique_lock<std::mutex> lk(sAheadM);
    if (!sAhead.empty()) {
      const std::string key = aheadKey(path);
      if (const auto it = sAhead.find(key); it != sAhead.end()) {
        const std::shared_ptr<Ahead> a = it->second;
        sAhead.erase(it);
        if (a->state == 0) {
          a->dropped = true;
          a->state = 3; // (not begun: read here, not after the queue ahead of it)
        } else {
          const bool wasDone = (a->state >= 2);
          a->claimed = true;
          sAheadCv.wait(lk, [&] { return a->state >= 2; }); // (being read: its thread's read waited for)
          if (wasDone) {
            sAheadBytes -= std::min(sAheadBytes, a->bytes.size());
          }
          out = std::move(a->bytes);
          a->state = 3;
          return a->ok;
        }
      }
    }
  }
  return readFileNow(path, out);
}

bool fmtBlock(uint32_t fmt, int& bw, int& bh, int& bytes) {
  const uint32_t t = fmt >> 8;
  bw = bh = 1;
  switch (t) {
  case kR8:
    bytes = 1;
    return true;
  case kR8G8:
    bytes = 2;
    return true;
  case kR8G8B8A8:
  case kB8G8R8A8:
    bytes = 4;
    return true;
  case kBC1:
  case kBC4:
    bw = bh = 4;
    bytes = 8;
    return true;
  case kBC2:
  case kBC3:
  case kBC5:
  case kBC7:
    bw = bh = 4;
    bytes = 16;
    return true;
  default:
    break;
  }
  if (t >= kASTC4x4 && t <= kASTC12x12) {
    static const int dims[14][2] = {{4, 4}, {5, 4}, {5, 5}, {6, 5}, {6, 6}, {8, 5}, {8, 6},
                                    {8, 8}, {10, 5}, {10, 6}, {10, 8}, {10, 10}, {12, 10}, {12, 12}};
    bw = dims[t - kASTC4x4][0];
    bh = dims[t - kASTC4x4][1];
    bytes = 16;
    return true;
  }
  return false;
}

const char* fmtName(uint32_t fmt) {
  static char buf[16];
  switch (fmt >> 8) {
  case kR8: return "R8";
  case kR8G8: return "RG8";
  case kR8G8B8A8: return "RGBA8";
  case kB8G8R8A8: return "BGRA8";
  case kBC1: return "BC1";
  case kBC2: return "BC2";
  case kBC3: return "BC3";
  case kBC4: return "BC4";
  case kBC5: return "BC5";
  case kBC6: return "BC6H";
  case kBC7: return "BC7";
  default: break;
  }
  int bw, bh, by;
  if (fmtBlock(fmt, bw, bh, by) && bw > 1) {
    std::snprintf(buf, sizeof buf, "ASTC%dx%d", bw, bh);
    return buf;
  }
  std::snprintf(buf, sizeof buf, "fmt%04X", fmt);
  return buf;
}

// ---- BNTX ----
// Header: "BNTX", version, byte-order mark, then the "NX  " block at 0x20: texture count (u32), the texture-info
// pointer array (u64), the data block "BRTD" (u64), the name dictionary (u64), ... Each texture info "BRTI": flags,
// dimension, tile mode, swizzle, mip count, sample count, format, access flags, width, height, depth, array count,
// layout (block height log2 in its low bits), image size, alignment, channel mapping, texture dimension, then u64
// pointers to the name (a u16-length string), the parent, and the mip offsets array.
bool parseBntx(const uint8_t* d, size_t size, Bntx& out, std::string& err) {
  out = Bntx{};
  if (size < 0x58 || std::memcmp(d, "BNTX", 4) != 0) {
    err = "not a BNTX";
    return false;
  }
  if (le16(d + 0x0C) != 0xFEFF) {
    err = "big-endian BNTX";
    return false;
  }
  if (std::memcmp(d + 0x20, "NX  ", 4) != 0) {
    err = "no NX block";
    return false;
  }
  const uint32_t count = le32(d + 0x24);
  const uint64_t infoArr = le64(d + 0x28);
  if (count > 65536 || infoArr + uint64_t(count) * 8 > size) {
    err = "texture table out of range";
    return false;
  }
  out.base = d;
  out.size = size;
  for (uint32_t i = 0; i < count; i++) {
    const uint64_t ti = le64(d + infoArr + i * 8);
    if (ti + 0xA0 > size || std::memcmp(d + ti, "BRTI", 4) != 0) {
      err = "bad texture info";
      return false;
    }
    const uint8_t* b = d + ti;
    Texture t;
    t.dim = b[0x11];
    t.tileMode = le16(b + 0x12);
    t.mips = le16(b + 0x16);
    t.format = le32(b + 0x1C);
    t.w = int(le32(b + 0x24));
    t.h = int(le32(b + 0x28));
    t.depth = int(le32(b + 0x2C));
    t.arrays = int(le32(b + 0x30));
    t.blockHeightLog2 = int(le32(b + 0x34) & 7);
    t.dataSize = le32(b + 0x50);
    t.compSel = le32(b + 0x58);
    const uint64_t nameOff = le64(b + 0x60);
    const uint64_t mipArr = le64(b + 0x70);
    if (nameOff + 2 <= size) {
      const uint16_t n = le16(d + nameOff);
      if (nameOff + 2 + n <= size) {
        t.name.assign(reinterpret_cast<const char*>(d + nameOff + 2), n);
      }
    }
    if (mipArr + 8 > size) {
      err = "bad mip table";
      return false;
    }
    t.dataOffset = size_t(le64(d + mipArr));
    if (t.mips >= 1 && t.mips <= 16 && mipArr + uint64_t(t.mips) * 8 <= size) {
      for (int k = 0; k < t.mips; k++) {
        t.mipOffsets.push_back(size_t(le64(d + mipArr + uint64_t(k) * 8)));
      }
    }
    if (t.w <= 0 || t.h <= 0 || t.w > 16384 || t.h > 16384 || t.dataOffset >= size) {
      err = "bad texture size";
      return false;
    }
    out.textures.push_back(std::move(t));
  }
  return true;
}

std::vector<size_t> findBntx(const uint8_t* d, size_t size) {
  std::vector<size_t> found;
  if (size >= 4 && std::memcmp(d, "BNTX", 4) == 0) {
    found.push_back(0);
    return found;
  }
  // BFRES and SARC both keep their embedded files aligned; the BNTX header is checked whole before it counts
  for (size_t off = 0; off + 0x58 <= size; off += 8) {
    if (d[off] == 'B' && std::memcmp(d + off, "BNTX", 4) == 0 && std::memcmp(d + off + 0x20, "NX  ", 4) == 0 &&
        le16(d + off + 0x0C) == 0xFEFF) {
      const uint32_t fileSize = le32(d + off + 0x1C);
      if (fileSize >= 0x58 && off + fileSize <= size) {
        found.push_back(off);
        off += (fileSize & ~size_t(7)) - 8;
      }
    }
  }
  return found;
}

// ---- Tegra X1 block-linear ----
// A GOB is 64 bytes by 8 rows (512 bytes); a block is one GOB wide and 2^bhLog2 GOBs tall; blocks run left to
// right, then down. Inside a GOB, bytes are laid out in 16-byte by 2-row sectors as below.
std::vector<uint8_t> deswizzle(const uint8_t* src, size_t srcSize, int w, int h, int bpb, int bhLog2) {
  const int rowBytes = w * bpb;
  std::vector<uint8_t> out(size_t(rowBytes) * size_t(h));
  const int gobRows = 8 << bhLog2; // rows in one block
  const int gobsWide = (rowBytes + 63) / 64;
  const size_t blockBytes = size_t(512) << bhLog2;
  for (int y = 0; y < h; y++) {
    const size_t rowBase = size_t(y / gobRows) * blockBytes * size_t(gobsWide) + size_t((y % gobRows) / 8) * 512;
    const int yg = y % 8;
    for (int xb = 0; xb < rowBytes; xb += bpb) {
      // bpb divides 16, so one texel/block never straddles a sector
      const int x = xb;
      const size_t a = rowBase + size_t(x / 64) * blockBytes + size_t((x % 64) / 32) * 256 + size_t(yg / 2) * 64 +
                       size_t((x % 32) / 16) * 32 + size_t(yg % 2) * 16 + size_t(x % 16);
      if (a + size_t(bpb) <= srcSize) {
        std::memcpy(&out[size_t(y) * size_t(rowBytes) + size_t(xb)], src + a, size_t(bpb));
      }
    }
  }
  return out;
}

// ---- BC1-BC5 ----
namespace {
void rgb565(uint16_t c, uint8_t* o) {
  const int r = c >> 11 & 31, g = c >> 5 & 63, b = c & 31;
  o[0] = uint8_t(r << 3 | r >> 2);
  o[1] = uint8_t(g << 2 | g >> 4);
  o[2] = uint8_t(b << 3 | b >> 2);
  o[3] = 255;
}
void bcAlphaBlock(const uint8_t* blk, uint8_t* out, int stride, int chan) {
  uint8_t a[8];
  a[0] = blk[0];
  a[1] = blk[1];
  if (a[0] > a[1]) {
    for (int i = 1; i < 7; i++) {
      a[i + 1] = uint8_t(((7 - i) * a[0] + i * a[1] + 3) / 7);
    }
  } else {
    for (int i = 1; i < 5; i++) {
      a[i + 1] = uint8_t(((5 - i) * a[0] + i * a[1] + 2) / 5);
    }
    a[6] = 0;
    a[7] = 255;
  }
  uint64_t bits = 0;
  for (int i = 0; i < 6; i++) {
    bits |= uint64_t(blk[2 + i]) << (8 * i);
  }
  for (int i = 0; i < 16; i++) {
    out[i * stride + chan] = a[bits >> (3 * i) & 7];
  }
}
// BC4's block, signed: endpoints -127..127, the result moved to 0..255
void bcAlphaBlockS(const uint8_t* blk, uint8_t* out, int stride, int chan) {
  int a[8];
  a[0] = std::max(int(int8_t(blk[0])), -127);
  a[1] = std::max(int(int8_t(blk[1])), -127);
  if (a[0] > a[1]) {
    for (int i = 1; i < 7; i++) {
      a[i + 1] = ((7 - i) * a[0] + i * a[1]) / 7;
    }
  } else {
    for (int i = 1; i < 5; i++) {
      a[i + 1] = ((5 - i) * a[0] + i * a[1]) / 5;
    }
    a[6] = -127;
    a[7] = 127;
  }
  uint64_t bits = 0;
  for (int i = 0; i < 6; i++) {
    bits |= uint64_t(blk[2 + i]) << (8 * i);
  }
  for (int i = 0; i < 16; i++) {
    out[i * stride + chan] = uint8_t((a[bits >> (3 * i) & 7] + 127) * 255 / 254);
  }
}
} // namespace

void decodeBc1(const uint8_t* blk, uint8_t* out, bool punchThrough) {
  uint8_t c[4][4];
  const uint16_t c0 = le16(blk), c1 = le16(blk + 2);
  rgb565(c0, c[0]);
  rgb565(c1, c[1]);
  if (c0 > c1 || !punchThrough) {
    for (int k = 0; k < 3; k++) {
      c[2][k] = uint8_t((2 * c[0][k] + c[1][k] + 1) / 3);
      c[3][k] = uint8_t((c[0][k] + 2 * c[1][k] + 1) / 3);
    }
    c[2][3] = c[3][3] = 255;
  } else {
    for (int k = 0; k < 3; k++) {
      c[2][k] = uint8_t((c[0][k] + c[1][k]) / 2);
      c[3][k] = 0;
    }
    c[2][3] = 255;
    c[3][3] = 0;
  }
  const uint32_t idx = le32(blk + 4);
  for (int i = 0; i < 16; i++) {
    std::memcpy(out + i * 4, c[idx >> (2 * i) & 3], 4);
  }
}

void decodeBc2(const uint8_t* blk, uint8_t* out) {
  decodeBc1(blk + 8, out, false);
  for (int i = 0; i < 16; i++) {
    const int a = blk[i / 2] >> (4 * (i & 1)) & 15;
    out[i * 4 + 3] = uint8_t(a * 17);
  }
}

void decodeBc3(const uint8_t* blk, uint8_t* out) {
  decodeBc1(blk + 8, out, false);
  bcAlphaBlock(blk, out, 4, 3);
}

void decodeBc4(const uint8_t* blk, uint8_t* out) {
  bcAlphaBlock(blk, out, 4, 0);
  for (int i = 0; i < 16; i++) {
    out[i * 4 + 1] = out[i * 4 + 2] = out[i * 4];
    out[i * 4 + 3] = 255;
  }
}

void decodeBc5(const uint8_t* blk, uint8_t* out) {
  bcAlphaBlock(blk, out, 4, 0);
  bcAlphaBlock(blk + 8, out, 4, 1);
  for (int i = 0; i < 16; i++) {
    out[i * 4 + 2] = 0;
    out[i * 4 + 3] = 255;
  }
}

void decodeBc5s(const uint8_t* blk, uint8_t* out) {
  bcAlphaBlockS(blk, out, 4, 0);
  bcAlphaBlockS(blk + 8, out, 4, 1);
  for (int i = 0; i < 16; i++) {
    out[i * 4 + 2] = 0;
    out[i * 4 + 3] = 255;
  }
}

// ---- BC7 (all eight modes) ----
namespace {
struct Bits {
  const uint8_t* p;
  int pos = 0;
  uint32_t get(int n) {
    uint32_t v = 0;
    for (int i = 0; i < n; i++, pos++) {
      v |= uint32_t(p[pos >> 3] >> (pos & 7) & 1) << i;
    }
    return v;
  }
};
// partition tables (2 and 3 subsets, 64 shapes each), per texel: the subset
const uint8_t kP2[64][16] = {
    {0,0,1,1,0,0,1,1,0,0,1,1,0,0,1,1},{0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1},{0,1,1,1,0,1,1,1,0,1,1,1,0,1,1,1},
    {0,0,0,1,0,0,1,1,0,0,1,1,0,1,1,1},{0,0,0,0,0,0,0,1,0,0,0,1,0,0,1,1},{0,0,1,1,0,1,1,1,0,1,1,1,1,1,1,1},
    {0,0,0,1,0,0,1,1,0,1,1,1,1,1,1,1},{0,0,0,0,0,0,0,1,0,0,1,1,0,1,1,1},{0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,1},
    {0,0,1,1,0,1,1,1,1,1,1,1,1,1,1,1},{0,0,0,0,0,0,0,1,0,1,1,1,1,1,1,1},{0,0,0,0,0,0,0,0,0,0,0,1,0,1,1,1},
    {0,0,0,1,0,1,1,1,1,1,1,1,1,1,1,1},{0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1},{0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1},
    {0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1},{0,0,0,0,1,0,0,0,1,1,1,0,1,1,1,1},{0,1,1,1,0,0,0,1,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,1,0,0,0,1,1,1,0},{0,1,1,1,0,0,1,1,0,0,0,1,0,0,0,0},{0,0,1,1,0,0,0,1,0,0,0,0,0,0,0,0},
    {0,0,0,0,1,0,0,0,1,1,0,0,1,1,1,0},{0,0,0,0,0,0,0,0,1,0,0,0,1,1,0,0},{0,1,1,1,0,0,1,1,0,0,1,1,0,0,0,1},
    {0,0,1,1,0,0,0,1,0,0,0,1,0,0,0,0},{0,0,0,0,1,0,0,0,1,0,0,0,1,1,0,0},{0,1,1,0,0,1,1,0,0,1,1,0,0,1,1,0},
    {0,0,1,1,0,1,1,0,0,1,1,0,1,1,0,0},{0,0,0,1,0,1,1,1,1,1,1,0,1,0,0,0},{0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
    {0,1,1,1,0,0,0,1,1,0,0,0,1,1,1,0},{0,0,1,1,1,0,0,1,1,0,0,1,1,1,0,0},{0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1},
    {0,0,0,0,1,1,1,1,0,0,0,0,1,1,1,1},{0,1,0,1,1,0,1,0,0,1,0,1,1,0,1,0},{0,0,1,1,0,0,1,1,1,1,0,0,1,1,0,0},
    {0,0,1,1,1,1,0,0,0,0,1,1,1,1,0,0},{0,1,0,1,0,1,0,1,1,0,1,0,1,0,1,0},{0,1,1,0,1,0,0,1,0,1,1,0,1,0,0,1},
    {0,1,0,1,1,0,1,0,1,0,1,0,0,1,0,1},{0,1,1,1,0,0,1,1,1,1,0,0,1,1,1,0},{0,0,0,1,0,0,1,1,1,1,0,0,1,0,0,0},
    {0,0,1,1,0,0,1,0,0,1,0,0,1,1,0,0},{0,0,1,1,1,0,1,1,1,1,0,1,1,1,0,0},{0,1,1,0,1,0,0,1,1,0,0,1,0,1,1,0},
    {0,0,1,1,1,1,0,0,1,1,0,0,0,0,1,1},{0,1,1,0,0,1,1,0,1,0,0,1,1,0,0,1},{0,0,0,0,0,1,1,0,0,1,1,0,0,0,0,0},
    {0,1,0,0,1,1,1,0,0,1,0,0,0,0,0,0},{0,0,1,0,0,1,1,1,0,0,1,0,0,0,0,0},{0,0,0,0,0,0,1,0,0,1,1,1,0,0,1,0},
    {0,0,0,0,0,1,0,0,1,1,1,0,0,1,0,0},{0,1,1,0,1,1,0,0,1,0,0,1,0,0,1,1},{0,0,1,1,0,1,1,0,1,1,0,0,1,0,0,1},
    {0,1,1,0,0,0,1,1,1,0,0,1,1,1,0,0},{0,0,1,1,1,0,0,1,1,1,0,0,0,1,1,0},{0,1,1,0,1,1,0,0,1,1,0,0,1,0,0,1},
    {0,1,1,0,0,0,1,1,0,0,1,1,1,0,0,1},{0,1,1,1,1,1,1,0,1,0,0,0,0,0,0,1},{0,0,0,1,1,0,0,0,1,1,1,0,0,1,1,1},
    {0,0,0,0,1,1,1,1,0,0,1,1,0,0,1,1},{0,0,1,1,0,0,1,1,1,1,1,1,0,0,0,0},{0,0,1,0,0,0,1,0,1,1,1,0,1,1,1,0},
    {0,1,0,0,0,1,0,0,0,1,1,1,0,1,1,1}};
const uint8_t kP3[64][16] = {
    {0,0,1,1,0,0,1,1,0,2,2,1,2,2,2,2},{0,0,0,1,0,0,1,1,2,2,1,1,2,2,2,1},{0,0,0,0,2,0,0,1,2,2,1,1,2,2,1,1},
    {0,2,2,2,0,0,2,2,0,0,1,1,0,1,1,1},{0,0,0,0,0,0,0,0,1,1,2,2,1,1,2,2},{0,0,1,1,0,0,1,1,0,0,2,2,0,0,2,2},
    {0,0,2,2,0,0,2,2,1,1,1,1,1,1,1,1},{0,0,1,1,0,0,1,1,2,2,1,1,2,2,1,1},{0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2},
    {0,0,0,0,1,1,1,1,1,1,1,1,2,2,2,2},{0,0,0,0,1,1,1,1,2,2,2,2,2,2,2,2},{0,0,1,2,0,0,1,2,0,0,1,2,0,0,1,2},
    {0,1,1,2,0,1,1,2,0,1,1,2,0,1,1,2},{0,1,2,2,0,1,2,2,0,1,2,2,0,1,2,2},{0,0,1,1,0,1,1,2,1,1,2,2,1,2,2,2},
    {0,0,1,1,2,0,0,1,2,2,0,0,2,2,2,0},{0,0,0,1,0,0,1,1,0,1,1,2,1,1,2,2},{0,1,1,1,0,0,1,1,2,0,0,1,2,2,0,0},
    {0,0,0,0,1,1,2,2,1,1,2,2,1,1,2,2},{0,0,2,2,0,0,2,2,0,0,2,2,1,1,1,1},{0,1,1,1,0,1,1,1,0,2,2,2,0,2,2,2},
    {0,0,0,1,0,0,0,1,2,2,2,1,2,2,2,1},{0,0,0,0,0,0,1,1,0,1,2,2,0,1,2,2},{0,0,0,0,1,1,0,0,2,2,1,0,2,2,1,0},
    {0,1,2,2,0,1,2,2,0,0,1,1,0,0,0,0},{0,0,1,2,0,0,1,2,1,1,2,2,2,2,2,2},{0,1,1,0,1,2,2,1,1,2,2,1,0,1,1,0},
    {0,0,0,0,0,1,1,0,1,2,2,1,1,2,2,1},{0,0,2,2,1,1,0,2,1,1,0,2,0,0,2,2},{0,1,1,0,0,1,1,0,2,0,0,2,2,2,2,2},
    {0,0,1,1,0,1,2,2,0,1,2,2,0,0,1,1},{0,0,0,0,2,0,0,0,2,2,1,1,2,2,2,1},{0,0,0,0,0,0,0,2,1,1,2,2,1,2,2,2},
    {0,2,2,2,0,0,2,2,0,0,1,2,0,0,1,1},{0,0,1,1,0,0,1,2,0,0,2,2,0,2,2,2},{0,1,2,0,0,1,2,0,0,1,2,0,0,1,2,0},
    {0,0,0,0,1,1,1,1,2,2,2,2,0,0,0,0},{0,1,2,0,1,2,0,1,2,0,1,2,0,1,2,0},{0,1,2,0,2,0,1,2,1,2,0,1,0,1,2,0},
    {0,0,1,1,2,2,0,0,1,1,2,2,0,0,1,1},{0,0,1,1,1,1,2,2,2,2,0,0,0,0,1,1},{0,1,0,1,0,1,0,1,2,2,2,2,2,2,2,2},
    {0,0,0,0,0,0,0,0,2,1,2,1,2,1,2,1},{0,0,2,2,1,1,2,2,0,0,2,2,1,1,2,2},{0,0,2,2,0,0,1,1,0,0,2,2,0,0,1,1},
    {0,2,2,0,1,2,2,1,0,2,2,0,1,2,2,1},{0,1,0,1,2,2,2,2,2,2,2,2,0,1,0,1},{0,0,0,0,2,1,2,1,2,1,2,1,2,1,2,1},
    {0,1,0,1,0,1,0,1,0,1,0,1,2,2,2,2},{0,2,2,2,0,1,1,1,0,2,2,2,0,1,1,1},{0,0,0,2,1,1,1,2,0,0,0,2,1,1,1,2},
    {0,0,0,0,2,1,1,2,2,1,1,2,2,1,1,2},{0,2,2,2,0,1,1,1,0,1,1,1,0,2,2,2},{0,0,0,2,1,1,1,2,1,1,1,2,0,0,0,2},
    {0,1,1,0,0,1,1,0,0,1,1,0,2,2,2,2},{0,0,0,0,0,0,0,0,2,1,1,2,2,1,1,2},{0,1,1,0,0,1,1,0,2,2,2,2,2,2,2,2},
    {0,0,2,2,0,0,1,1,0,0,1,1,0,0,2,2},{0,0,2,2,1,1,2,2,1,1,2,2,0,0,2,2},{0,0,0,0,0,0,0,0,0,0,0,0,2,1,1,2},
    {0,0,0,2,0,0,0,1,0,0,0,2,0,0,0,1},{0,2,2,2,1,2,2,2,0,2,2,2,1,2,2,2},{0,1,0,1,2,2,2,2,2,2,2,2,2,2,2,2},
    {0,1,1,1,2,0,1,1,2,2,0,1,2,2,2,0}};
// anchor texel of subset 1 (2 subsets), of subsets 1 and 2 (3 subsets)
const uint8_t kA2[64] = {15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15, 2, 8, 2, 2, 8, 8,15, 2, 8, 2, 2, 8, 8, 2, 2,
                         15,15, 6, 8, 2, 8,15,15, 2, 8, 2, 2, 2,15,15, 6, 6, 2, 6, 8,15,15, 2, 2,15,15,15,15,15, 2, 2,15};
const uint8_t kA3a[64] = { 3, 3,15,15, 8, 3,15,15, 8, 8, 6, 6, 6, 5, 3, 3, 3, 3, 8,15, 3, 3, 6,10, 5, 8, 8, 6, 8, 5,15,15,
                           8,15, 3, 5, 6,10, 8,15,15, 3,15, 5,15,15,15,15, 3,15, 5, 5, 5, 8, 5,10, 5,10, 8,13,15,12, 3, 3};
const uint8_t kA3b[64] = {15, 8, 8, 3,15,15, 3, 8,15,15,15,15,15,15,15, 8,15, 8,15, 3,15, 8,15, 8, 3,15, 6,10,15,15,10, 8,
                          15, 3,15,10,10, 8, 9,10, 6,15, 8,15, 3, 6, 6, 8,15, 3,15,15,15,15,15,15,15,15,15,15, 3,15,15, 8};
const uint8_t kW2[4] = {0, 21, 43, 64};
const uint8_t kW3[8] = {0, 9, 18, 27, 37, 46, 55, 64};
const uint8_t kW4[16] = {0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64};
int interp(int a, int b, int w) { return (a * (64 - w) + b * w + 32) >> 6; }
const uint8_t* weights(int bits) { return bits == 2 ? kW2 : bits == 3 ? kW3 : kW4; }
} // namespace

bool decodeBc7(const uint8_t* blk, uint8_t* out) {
  int mode = 0;
  while (mode < 8 && !(blk[0] >> mode & 1)) {
    mode++;
  }
  if (mode == 8) {
    std::memset(out, 0, 64);
    return false;
  }
  static const struct {
    int ns, pb, rb, isb, cb, ab, epb, spb, ib, ib2;
  } M[8] = {{3, 4, 0, 0, 4, 0, 1, 0, 3, 0}, {2, 6, 0, 0, 6, 0, 0, 1, 3, 0}, {3, 6, 0, 0, 5, 0, 0, 0, 2, 0},
            {2, 6, 0, 0, 7, 0, 1, 0, 2, 0}, {1, 0, 2, 1, 5, 6, 0, 0, 2, 3}, {1, 0, 2, 0, 7, 8, 0, 0, 2, 2},
            {1, 0, 0, 0, 7, 7, 1, 0, 4, 0}, {2, 6, 0, 0, 5, 5, 1, 0, 2, 0}};
  const auto& m = M[mode];
  Bits bs{blk};
  bs.get(mode + 1);
  const int part = int(bs.get(m.pb));
  const int rot = int(bs.get(m.rb));
  const int isel = int(bs.get(m.isb));
  int ep[6][4] = {};
  const int ne = m.ns * 2;
  for (int c = 0; c < 3; c++) {
    for (int e = 0; e < ne; e++) {
      ep[e][c] = int(bs.get(m.cb));
    }
  }
  for (int e = 0; e < ne; e++) {
    ep[e][3] = m.ab ? int(bs.get(m.ab)) : 255;
  }
  int cb = m.cb, ab = m.ab;
  if (m.epb) {
    for (int e = 0; e < ne; e++) {
      const int p = int(bs.get(1));
      for (int c = 0; c < 4; c++) {
        if (c < 3 || ab) {
          ep[e][c] = ep[e][c] << 1 | p;
        }
      }
    }
    cb++;
    if (ab) {
      ab++;
    }
  } else if (m.spb) {
    for (int s = 0; s < m.ns; s++) {
      const int p = int(bs.get(1));
      for (int e = s * 2; e < s * 2 + 2; e++) {
        for (int c = 0; c < 3; c++) {
          ep[e][c] = ep[e][c] << 1 | p;
        }
      }
    }
    cb++;
  }
  for (int e = 0; e < ne; e++) {
    for (int c = 0; c < 4; c++) {
      const int bits = c < 3 ? cb : ab;
      if (c == 3 && !ab) {
        continue;
      }
      ep[e][c] = ep[e][c] << (8 - bits) | ep[e][c] >> (2 * bits - 8);
    }
  }
  auto subsetOf = [&](int i) { return m.ns == 1 ? 0 : m.ns == 2 ? kP2[part][i] : kP3[part][i]; };
  auto isAnchor = [&](int i) {
    if (i == 0) {
      return true;
    }
    if (m.ns == 2) {
      return i == kA2[part];
    }
    if (m.ns == 3) {
      return i == kA3a[part] || i == kA3b[part];
    }
    return false;
  };
  int idx1[16], idx2[16] = {};
  for (int i = 0; i < 16; i++) {
    idx1[i] = int(bs.get(isAnchor(i) ? m.ib - 1 : m.ib));
  }
  if (m.ib2) {
    for (int i = 0; i < 16; i++) {
      idx2[i] = int(bs.get(i == 0 ? m.ib2 - 1 : m.ib2));
    }
  }
  const uint8_t* w1 = weights(m.ib);
  const uint8_t* w2 = weights(m.ib2 ? m.ib2 : m.ib);
  for (int i = 0; i < 16; i++) {
    const int s = subsetOf(i);
    const int* a = ep[s * 2];
    const int* b = ep[s * 2 + 1];
    int px[4];
    if (m.ib2) {
      const int ci = isel ? idx2[i] : idx1[i];
      const int ai = isel ? idx1[i] : idx2[i];
      const uint8_t* cw = isel ? w2 : w1;
      const uint8_t* aw = isel ? w1 : w2;
      for (int c = 0; c < 3; c++) {
        px[c] = interp(a[c], b[c], cw[ci]);
      }
      px[3] = interp(a[3], b[3], aw[ai]);
    } else {
      for (int c = 0; c < 4; c++) {
        px[c] = interp(a[c], b[c], w1[idx1[i]]);
      }
    }
    if (rot) {
      std::swap(px[3], px[rot - 1]);
    }
    for (int c = 0; c < 4; c++) {
      out[i * 4 + c] = uint8_t(px[c]);
    }
  }
  return true;
}

// ---- ASTC (LDR, 2D), from the Khronos Data Format Specification's ASTC chapter ----
namespace {

// the block's bits, read from the bottom (colour data) or, in a bit-reversed copy, from the top (weights)
struct AstcBits {
  uint8_t b[16];
  uint32_t get(int at, int n) const {
    uint32_t v = 0;
    for (int i = 0; i < n; i++) {
      const int k = at + i;
      if (k >= 0 && k < 128) {
        v |= uint32_t(b[k >> 3] >> (k & 7) & 1) << i;
      }
    }
    return v;
  }
};

// an integer sequence's range: its bit count and whether a trit (3) or quint (5) is on top
struct Range {
  int bits = 0, tq = 0; // tq: 0, 3 or 5
};
// the 21 ranges, small to large: 2, 3, 4, 5, 6, 8, 10, 12, 16, 20, 24, 32, 40, 48, 64, 80, 96, 128, 160, 192, 256
const Range kRanges[21] = {{1, 0}, {0, 3}, {2, 0}, {0, 5}, {1, 3}, {3, 0}, {1, 5}, {2, 3}, {4, 0}, {2, 5}, {3, 3},
                           {5, 0}, {3, 5}, {4, 3}, {6, 0}, {4, 5}, {5, 3}, {7, 0}, {5, 5}, {6, 3}, {8, 0}};
int iseBits(const Range& r, int n) {
  return n * r.bits + (r.tq == 3 ? (n * 8 + 4) / 5 : r.tq == 5 ? (n * 7 + 2) / 3 : 0);
}

int bitOf(int v, int k) { return v >> k & 1; }

// n values of range r from bits at bit 'at'
void iseDecode(const AstcBits& bits, int at, const Range& r, int n, int* out) {
  const int b = r.bits;
  int i = 0;
  while (i < n) {
    if (r.tq == 3) {
      int m[5] = {}, T = 0, sh = 0;
      const int tb[5] = {2, 2, 1, 2, 1}; // the trit block's bits after each value
      for (int k = 0; k < 5; k++) {
        m[k] = int(bits.get(at, b));
        at += b;
        T |= int(bits.get(at, tb[k])) << sh;
        at += tb[k];
        sh += tb[k];
      }
      int t[5], C;
      if ((T >> 2 & 7) == 7) {
        C = (T >> 5 & 7) << 2 | (T & 3);
        t[4] = t[3] = 2;
      } else {
        C = T & 0x1F;
        if ((T >> 5 & 3) == 3) {
          t[4] = 2;
          t[3] = bitOf(T, 7);
        } else {
          t[4] = bitOf(T, 7);
          t[3] = T >> 5 & 3;
        }
      }
      if ((C & 3) == 3) {
        t[2] = 2;
        t[1] = bitOf(C, 4);
        t[0] = bitOf(C, 3) << 1 | (bitOf(C, 2) & (1 - bitOf(C, 3)));
      } else if ((C >> 2 & 3) == 3) {
        t[2] = t[1] = 2;
        t[0] = C & 3;
      } else {
        t[2] = bitOf(C, 4);
        t[1] = C >> 2 & 3;
        t[0] = bitOf(C, 1) << 1 | (bitOf(C, 0) & (1 - bitOf(C, 1)));
      }
      for (int k = 0; k < 5 && i < n; k++) {
        out[i++] = t[k] << b | m[k];
      }
    } else if (r.tq == 5) {
      int m[3] = {}, Q = 0, sh = 0;
      const int qb[3] = {3, 2, 2};
      for (int k = 0; k < 3; k++) {
        m[k] = int(bits.get(at, b));
        at += b;
        Q |= int(bits.get(at, qb[k])) << sh;
        at += qb[k];
        sh += qb[k];
      }
      int q[3];
      if ((Q >> 1 & 3) == 3 && (Q >> 5 & 3) == 0) {
        const int n0 = 1 - bitOf(Q, 0);
        q[2] = bitOf(Q, 0) << 2 | (bitOf(Q, 4) & n0) << 1 | (bitOf(Q, 3) & n0);
        q[1] = q[0] = 4;
      } else {
        int C;
        if ((Q >> 1 & 3) == 3) {
          q[2] = 4;
          C = (Q >> 3 & 3) << 3 | (~(Q >> 5) & 3) << 1 | bitOf(Q, 0);
        } else {
          q[2] = Q >> 5 & 3;
          C = Q & 0x1F;
        }
        if ((C & 7) == 5) {
          q[1] = 4;
          q[0] = C >> 3 & 3;
        } else {
          q[1] = C >> 3 & 3;
          q[0] = C & 7;
        }
      }
      for (int k = 0; k < 3 && i < n; k++) {
        out[i++] = q[k] << b | m[k];
      }
    } else {
      out[i++] = int(bits.get(at, b));
      at += b;
    }
  }
}

// a pattern of the value's bits (letters: 'a' bit 0, 'b' bit 1, ...; '0' a zero), most significant first
int bitPattern(const char* p, int m) {
  int v = 0;
  for (; *p; p++) {
    v = v << 1 | (*p == '0' ? 0 : m >> (*p - 'a') & 1);
  }
  return v;
}

// bits repeated to fill 'to' bits
int replicate(int v, int b, int to) {
  int out = 0, have = 0;
  while (have < to) {
    const int take = std::min(b, to - have);
    out = out << take | v >> (b - take);
    have += take;
  }
  return out;
}

int unquantColour(const Range& r, int v) {
  const int b = r.bits;
  if (r.tq == 0) {
    return replicate(v, b, 8);
  }
  const int m = v & ((1 << b) - 1), D = v >> b;
  if (b == 0) { // (no colour range is that small)
    return D * 255 / (r.tq - 1);
  }
  const int A = m & 1 ? 0x1FF : 0;
  int B, C;
  if (r.tq == 3) {
    static const int kC[7] = {0, 204, 93, 44, 22, 11, 5};
    static const char* const kB[7] = {"", "", "b000b0bb0", "cb000cbcb", "dcb000dcb", "edcb000ed", "fedcb000f"};
    C = kC[std::min(b, 6)];
    B = b >= 2 ? bitPattern(kB[std::min(b, 6)], m) : 0;
  } else {
    static const int kC[6] = {0, 113, 54, 26, 13, 6};
    static const char* const kB[6] = {"", "", "b0000bb00", "cb0000cbc", "dcb0000dc", "edcb0000e"};
    C = kC[std::min(b, 5)];
    B = b >= 2 ? bitPattern(kB[std::min(b, 5)], m) : 0;
  }
  int T = D * C + B;
  T ^= A;
  return (A & 0x80) | T >> 2;
}

int unquantWeight(const Range& r, int v) {
  const int b = r.bits;
  int T;
  if (r.tq == 0) {
    T = replicate(v, b, 6);
  } else if (b == 0) {
    static const int k3[3] = {0, 32, 63}, k5[5] = {0, 16, 32, 47, 63};
    T = r.tq == 3 ? k3[v % 3] : k5[v % 5];
  } else {
    const int m = v & ((1 << b) - 1), D = v >> b;
    const int A = m & 1 ? 0x7F : 0;
    int B = 0, C;
    if (r.tq == 3) {
      C = b == 1 ? 50 : b == 2 ? 23 : 11;
      B = b == 2 ? bitPattern("b000b0b", m) : b == 3 ? bitPattern("cb000cb", m) : 0;
    } else {
      C = b == 1 ? 28 : 13;
      B = b == 2 ? bitPattern("b0000b0", m) : 0;
    }
    T = D * C + B;
    T ^= A;
    T = (A & 0x20) | T >> 2;
  }
  return T > 32 ? T + 1 : T;
}

uint32_t astcHash(uint32_t p) {
  p ^= p >> 15;
  p -= p << 17;
  p += p << 7;
  p += p << 4;
  p ^= p >> 5;
  p += p << 16;
  p ^= p >> 7;
  p ^= p >> 3;
  p ^= p << 6;
  p ^= p >> 17;
  return p;
}

int partitionOf(int seed, int count, int x, int y, bool small) {
  if (small) {
    x <<= 1;
    y <<= 1;
  }
  seed += (count - 1) * 1024;
  const uint32_t rnum = astcHash(uint32_t(seed));
  uint32_t s[8];
  for (int k = 0; k < 8; k++) {
    s[k] = rnum >> (k * 4) & 0xF;
    s[k] *= s[k];
  }
  int sh1, sh2;
  if (seed & 1) {
    sh1 = (seed & 2) ? 4 : 5;
    sh2 = count == 3 ? 6 : 5;
  } else {
    sh1 = count == 3 ? 6 : 5;
    sh2 = (seed & 2) ? 4 : 5;
  }
  for (int k = 0; k < 8; k++) {
    s[k] >>= (k & 1) ? sh2 : sh1;
  }
  int a = int((s[0] * uint32_t(x) + s[1] * uint32_t(y) + (rnum >> 14)) & 0x3F);
  int b = int((s[2] * uint32_t(x) + s[3] * uint32_t(y) + (rnum >> 10)) & 0x3F);
  int c = int((s[4] * uint32_t(x) + s[5] * uint32_t(y) + (rnum >> 6)) & 0x3F);
  int d = int((s[6] * uint32_t(x) + s[7] * uint32_t(y) + (rnum >> 2)) & 0x3F);
  if (count < 4) {
    d = 0;
  }
  if (count < 3) {
    c = 0;
  }
  if (a >= b && a >= c && a >= d) {
    return 0;
  }
  if (b >= c && b >= d) {
    return 1;
  }
  return c >= d ? 2 : 3;
}

int clamp255(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }
// (the first is the offset, made signed; the second the base, given the offset's top bit)
void bitTransferSigned(int& a, int& b) {
  b >>= 1;
  b |= a & 0x80;
  a >>= 1;
  a &= 0x3F;
  if (a & 0x20) {
    a -= 0x40;
  }
}
void blueContract(int* e) {
  e[0] = (e[0] + e[2]) >> 1;
  e[1] = (e[1] + e[2]) >> 1;
}
void setEndpoint(int* e, int r, int g, int b, int a) {
  e[0] = clamp255(r);
  e[1] = clamp255(g);
  e[2] = clamp255(b);
  e[3] = clamp255(a);
}

// one endpoint pair of a colour endpoint mode; false for HDR modes
bool endpoints(int mode, const int* v, int* e0, int* e1) {
  int a[8];
  std::memcpy(a, v, sizeof(a));
  switch (mode) {
  case 0:
    setEndpoint(e0, a[0], a[0], a[0], 255);
    setEndpoint(e1, a[1], a[1], a[1], 255);
    return true;
  case 1: {
    const int l0 = (a[0] >> 2) | (a[1] & 0xC0), l1 = std::min(l0 + (a[1] & 0x3F), 255);
    setEndpoint(e0, l0, l0, l0, 255);
    setEndpoint(e1, l1, l1, l1, 255);
    return true;
  }
  case 4:
    setEndpoint(e0, a[0], a[0], a[0], a[2]);
    setEndpoint(e1, a[1], a[1], a[1], a[3]);
    return true;
  case 5:
    bitTransferSigned(a[1], a[0]);
    bitTransferSigned(a[3], a[2]);
    setEndpoint(e0, a[0], a[0], a[0], a[2]);
    setEndpoint(e1, a[0] + a[1], a[0] + a[1], a[0] + a[1], a[2] + a[3]);
    return true;
  case 6:
  case 10:
    setEndpoint(e0, a[0] * a[3] >> 8, a[1] * a[3] >> 8, a[2] * a[3] >> 8, mode == 10 ? a[4] : 255);
    setEndpoint(e1, a[0], a[1], a[2], mode == 10 ? a[5] : 255);
    return true;
  case 8:
  case 12: {
    const int al0 = mode == 12 ? a[6] : 255, al1 = mode == 12 ? a[7] : 255;
    if (a[1] + a[3] + a[5] >= a[0] + a[2] + a[4]) {
      setEndpoint(e0, a[0], a[2], a[4], al0);
      setEndpoint(e1, a[1], a[3], a[5], al1);
    } else {
      setEndpoint(e0, a[1], a[3], a[5], al1);
      setEndpoint(e1, a[0], a[2], a[4], al0);
      blueContract(e0);
      blueContract(e1);
    }
    return true;
  }
  case 9:
  case 13: {
    bitTransferSigned(a[1], a[0]);
    bitTransferSigned(a[3], a[2]);
    bitTransferSigned(a[5], a[4]);
    if (mode == 13) {
      bitTransferSigned(a[7], a[6]);
    }
    const int al0 = mode == 13 ? a[6] : 255, al1 = mode == 13 ? a[6] + a[7] : 255;
    if (a[1] + a[3] + a[5] >= 0) {
      setEndpoint(e0, a[0], a[2], a[4], al0);
      setEndpoint(e1, a[0] + a[1], a[2] + a[3], a[4] + a[5], al1);
    } else {
      int c0[4] = {a[0] + a[1], a[2] + a[3], a[4] + a[5], al1}, c1[4] = {a[0], a[2], a[4], al0};
      blueContract(c0);
      blueContract(c1);
      setEndpoint(e0, c0[0], c0[1], c0[2], c0[3]);
      setEndpoint(e1, c1[0], c1[1], c1[2], c1[3]);
    }
    return true;
  }
  default:
    return false;
  }
}

bool astcError(int bw, int bh, uint8_t* out) {
  for (int i = 0; i < bw * bh; i++) {
    out[i * 4 + 0] = 255;
    out[i * 4 + 1] = 0;
    out[i * 4 + 2] = 255;
    out[i * 4 + 3] = 255;
  }
  return false;
}

} // namespace

bool decodeAstc(const uint8_t* blk, int bw, int bh, uint8_t* out) {
  AstcBits bits, rev;
  std::memcpy(bits.b, blk, 16);
  for (int i = 0; i < 16; i++) {
    const uint8_t v = blk[15 - i];
    uint8_t r = 0;
    for (int k = 0; k < 8; k++) {
      r = uint8_t(r << 1 | (v >> k & 1));
    }
    rev.b[i] = r;
  }
  const int mode = int(bits.get(0, 11));
  // void extent: one colour (LDR: 16-bit UNORM per channel)
  if ((mode & 0x1FF) == 0x1FC) {
    if (mode & 0x200) {
      return astcError(bw, bh, out);
    }
    for (int i = 0; i < bw * bh; i++) {
      for (int c = 0; c < 4; c++) {
        out[i * 4 + c] = uint8_t(bits.get(64 + c * 16 + 8, 8));
      }
    }
    return true;
  }
  // the block mode: the weight grid, its range, dual plane
  int gw, gh, r, hp, dual;
  if ((mode & 3) != 0) {
    r = bitOf(mode, 4) | bitOf(mode, 0) << 1 | bitOf(mode, 1) << 2;
    hp = bitOf(mode, 9);
    dual = bitOf(mode, 10);
    const int A = mode >> 5 & 3, B = mode >> 7 & 3;
    switch (mode >> 2 & 3) {
    case 0: gw = B + 4; gh = A + 2; break;
    case 1: gw = B + 8; gh = A + 2; break;
    case 2: gw = A + 2; gh = B + 8; break;
    default:
      if (bitOf(mode, 8)) {
        gw = bitOf(mode, 7) + 2;
        gh = A + 2;
      } else {
        gw = A + 2;
        gh = bitOf(mode, 7) + 6;
      }
      break;
    }
  } else {
    if ((mode & 0xF) == 0) {
      return astcError(bw, bh, out);
    }
    r = bitOf(mode, 4) | bitOf(mode, 2) << 1 | bitOf(mode, 3) << 2;
    hp = bitOf(mode, 9);
    dual = bitOf(mode, 10);
    const int A = mode >> 5 & 3, B = mode >> 9 & 3;
    switch (mode >> 7 & 3) {
    case 0: gw = 12; gh = A + 2; break;
    case 1: gw = A + 2; gh = 12; break;
    case 2:
      gw = A + 6;
      gh = B + 6;
      hp = dual = 0;
      break;
    default:
      if (A == 0) {
        gw = 6;
        gh = 10;
      } else if (A == 1) {
        gw = 10;
        gh = 6;
      } else {
        return astcError(bw, bh, out);
      }
      break;
    }
  }
  if (r < 2 || gw > bw || gh > bh) {
    return astcError(bw, bh, out);
  }
  // the weights' range from R and H: 2 3 4 5 6 8 (H 0), 10 12 16 20 24 32 (H 1)
  static const int kWeightRange[2][8] = {{0, 0, 0, 1, 2, 3, 4, 5}, {0, 0, 6, 7, 8, 9, 10, 11}};
  const Range wr = kRanges[kWeightRange[hp][r]];
  const int planes = dual ? 2 : 1;
  const int nWeights = gw * gh * planes;
  const int weightBits = iseBits(wr, nWeights);
  if (nWeights > 64 || weightBits < 24 || weightBits > 96) {
    return astcError(bw, bh, out);
  }
  const int parts = int(bits.get(11, 2)) + 1;
  if (dual && parts == 4) {
    return astcError(bw, bh, out);
  }
  // the colour endpoint modes
  int cem[4] = {};
  int colourAt, extraBits = 0, partSeed = 0;
  if (parts == 1) {
    cem[0] = int(bits.get(13, 4));
    colourAt = 17;
  } else {
    partSeed = int(bits.get(13, 10));
    const int sel = int(bits.get(23, 2));
    colourAt = 29;
    if (sel == 0) {
      for (int p = 0; p < parts; p++) {
        cem[p] = int(bits.get(25, 4));
      }
    } else {
      extraBits = 3 * parts - 4;
      const uint32_t enc = bits.get(25, 4) | bits.get(128 - weightBits - extraBits, extraBits) << 4;
      for (int p = 0; p < parts; p++) {
        cem[p] = (sel - 1 + int(enc >> p & 1)) << 2 | int(enc >> (parts + 2 * p) & 3);
      }
    }
  }
  const int plane2Comp = dual ? int(bits.get(128 - weightBits - extraBits - 2, 2)) : -1;
  int nColours = 0;
  for (int p = 0; p < parts; p++) {
    nColours += ((cem[p] >> 2) + 1) * 2;
  }
  const int colourBits = 128 - colourAt - weightBits - extraBits - (dual ? 2 : 0);
  if (nColours > 18) {
    return astcError(bw, bh, out);
  }
  int cr = -1;
  for (int k = 20; k >= 0; k--) {
    if (iseBits(kRanges[k], nColours) <= colourBits) {
      cr = k;
      break;
    }
  }
  if (cr < 0) {
    return astcError(bw, bh, out);
  }
  int cv[18];
  iseDecode(bits, colourAt, kRanges[cr], nColours, cv);
  for (int k = 0; k < nColours; k++) {
    cv[k] = unquantColour(kRanges[cr], cv[k]);
  }
  int e[4][2][4];
  for (int p = 0, at = 0; p < parts; p++) {
    int v[8] = {};
    const int n = ((cem[p] >> 2) + 1) * 2;
    for (int k = 0; k < n; k++) {
      v[k] = cv[at + k];
    }
    at += n;
    if (!endpoints(cem[p], v, e[p][0], e[p][1])) {
      return astcError(bw, bh, out);
    }
  }
  // the weights (from the top, bits reversed), unquantised, then spread over the block
  int wv[64];
  iseDecode(rev, 0, wr, nWeights, wv);
  for (int k = 0; k < nWeights; k++) {
    wv[k] = unquantWeight(wr, wv[k]);
  }
  const int ds = (1024 + bw / 2) / (bw - 1), dt = (1024 + bh / 2) / (bh - 1);
  const bool small = bw * bh < 31;
  for (int t = 0; t < bh; t++) {
    for (int s = 0; s < bw; s++) {
      const int gs = (ds * s * (gw - 1) + 32) >> 6, gt = (dt * t * (gh - 1) + 32) >> 6;
      const int js = gs >> 4, fs = gs & 15, jt = gt >> 4, ft = gt & 15;
      const int w11 = (fs * ft + 8) >> 4, w10 = ft - w11, w01 = fs - w11, w00 = 16 - fs - ft + w11;
      int w[2] = {0, 0};
      for (int pl = 0; pl < planes; pl++) {
        auto at = [&](int x, int y) { return wv[(std::min(y, gh - 1) * gw + std::min(x, gw - 1)) * planes + pl]; };
        w[pl] = (at(js, jt) * w00 + at(js + 1, jt) * w01 + at(js, jt + 1) * w10 + at(js + 1, jt + 1) * w11 + 8) >> 4;
      }
      const int p = parts > 1 ? partitionOf(partSeed, parts, s, t, small) : 0;
      uint8_t* o = out + (t * bw + s) * 4;
      for (int c = 0; c < 4; c++) {
        const int ww = c == plane2Comp ? w[1] : w[0];
        const int c0 = e[p][0][c] << 8 | e[p][0][c], c1 = e[p][1][c] << 8 | e[p][1][c];
        o[c] = uint8_t(((c0 * (64 - ww) + c1 * ww + 32) >> 6) >> 8);
      }
    }
  }
  return true;
}

// ---- texture decode ----
namespace {
bool decodeAt(const Bntx& b, const Texture& t, int level, hd::Image& out, std::string& err);
}

bool decodeTexture(const Bntx& b, const Texture& t, hd::Image& out, std::string& err) {
  return decodeAt(b, t, 0, out, err);
}

bool decodeTextureLevel(const Bntx& b, const Texture& t, int level, hd::Image& out, std::string& err) {
  if (level <= 0) {
    return decodeAt(b, t, 0, out, err);
  }
  if (size_t(level) >= t.mipOffsets.size() || t.tileMode != 0 || t.depth > 1 || t.dim > 2) {
    err = "no such mip";
    return false;
  }
  return decodeAt(b, t, level, out, err);
}

// mip `level` of t (level 0: the stored picture): smaller levels are block-linear surfaces of their own, at their
// offset in the mip table, whose block height shrinks as the Tegra layout picks it: halved while the level's height
// in format blocks fits in half a block (8 rows a GOB)
bool levelBlocks(const Bntx& b, const Texture& tex, int level, std::vector<uint8_t>& lin, int& w, int& h,
                 std::string& err) {
  Texture t = tex;
  int bw, bh, bpb;
  if (!fmtBlock(t.format, bw, bh, bpb)) {
    err = std::string("format not read: ") + fmtName(t.format);
    return false;
  }
  if (level > 0 && (size_t(level) >= t.mipOffsets.size() || t.tileMode != 0 || t.depth > 1 || t.dim > 2)) {
    err = "no such mip";
    return false;
  }
  size_t offset = t.dataOffset;
  int bhLog2 = t.blockHeightLog2;
  if (level > 0) {
    offset = t.mipOffsets[size_t(level)];
    t.w = std::max(1, t.w >> level);
    t.h = std::max(1, t.h >> level);
    const int hbl = (t.h + bh - 1) / bh;
    while (bhLog2 > 0 && hbl <= (1 << (bhLog2 - 1)) * 8) {
      bhLog2--;
    }
  }
  const int wb = (t.w + bw - 1) / bw, hb = (t.h + bh - 1) / bh;
  if (offset >= b.size) {
    err = "data out of range";
    return false;
  }
  const uint8_t* src = b.base + offset;
  const size_t avail = b.size - offset;
  if (level > 0) {
    // the whole level must be there (a smaller level past the file's end is a misread table, not a picture)
    const size_t gobsWide = (size_t(wb) * size_t(bpb) + 63) / 64;
    const size_t rows = size_t(8) << bhLog2;
    const size_t need = gobsWide * ((size_t(hb) + rows - 1) / rows) * (size_t(512) << bhLog2);
    if (need > avail) {
      err = "mip out of range";
      return false;
    }
  }
  if (t.tileMode == 1) {
    lin.assign(src, src + std::min(avail, size_t(wb) * size_t(hb) * size_t(bpb)));
    lin.resize(size_t(wb) * size_t(hb) * size_t(bpb));
  } else {
    // the block height shrinks for small textures (as the Tegra layout picks it), but mip 0 keeps the stored one
    lin = deswizzle(src, avail, wb, hb, bpb, bhLog2);
  }
  w = t.w;
  h = t.h;
  return true;
}

namespace {
bool decodeAt(const Bntx& b, const Texture& tex, int level, hd::Image& out, std::string& err) {
  Texture t = tex;
  int bw, bh, bpb;
  std::vector<uint8_t> lin;
  if (!levelBlocks(b, tex, level, lin, t.w, t.h, err)) {
    return false;
  }
  fmtBlock(t.format, bw, bh, bpb);
  const int wb = (t.w + bw - 1) / bw, hb = (t.h + bh - 1) / bh;
  out.resize(t.w, t.h);
  const uint32_t ty = t.format >> 8;
  uint8_t tmp[144 * 4];
  for (int by = 0; by < hb; by++) {
    for (int bx = 0; bx < wb; bx++) {
      const uint8_t* blk = &lin[(size_t(by) * size_t(wb) + size_t(bx)) * size_t(bpb)];
      switch (ty) {
      case kR8: tmp[0] = blk[0]; tmp[1] = tmp[2] = 0; tmp[3] = 255; break;
      case kR8G8: tmp[0] = blk[0]; tmp[1] = blk[1]; tmp[2] = 0; tmp[3] = 255; break;
      case kR8G8B8A8: std::memcpy(tmp, blk, 4); break;
      case kB8G8R8A8: tmp[0] = blk[2]; tmp[1] = blk[1]; tmp[2] = blk[0]; tmp[3] = blk[3]; break;
      case kBC1: decodeBc1(blk, tmp, true); break;
      case kBC2: decodeBc2(blk, tmp); break;
      case kBC3: decodeBc3(blk, tmp); break;
      case kBC4: decodeBc4(blk, tmp); break;
      case kBC5: ((t.format & 0xFF) == 2 ? decodeBc5s : decodeBc5)(blk, tmp); break;
      case kBC7: decodeBc7(blk, tmp); break;
      default:
        if (ty >= kASTC4x4 && ty <= kASTC12x12) {
          decodeAstc(blk, bw, bh, tmp); // (a damaged block shows magenta, as GPUs draw it)
          break;
        }
        err = std::string("format not read: ") + fmtName(t.format);
        return false;
      }
      for (int y = 0; y < bh; y++) {
        const int py = by * bh + y;
        if (py >= t.h) {
          break;
        }
        for (int x = 0; x < bw; x++) {
          const int pxx = bx * bw + x;
          if (pxx >= t.w) {
            break;
          }
          std::memcpy(out.at(pxx, py), tmp + (y * bw + x) * 4, 4);
        }
      }
    }
  }
  // channel mapping: per output channel R, G, B, A, a source: 0 zero, 1 one, 2 R, 3 G, 4 B, 5 A
  const uint8_t sel[4] = {uint8_t(t.compSel & 0xFF), uint8_t(t.compSel >> 8 & 0xFF), uint8_t(t.compSel >> 16 & 0xFF),
                          uint8_t(t.compSel >> 24 & 0xFF)};
  const bool identity = sel[0] == 2 && sel[1] == 3 && sel[2] == 4 && sel[3] == 5;
  if (!identity && t.compSel != 0) {
    for (size_t i = 0; i < out.px.size(); i += 4) {
      uint8_t s[4];
      std::memcpy(s, &out.px[i], 4);
      for (int c = 0; c < 4; c++) {
        const uint8_t k = sel[c];
        out.px[i + c] = k == 0 ? 0 : k == 1 ? 255 : k <= 5 ? s[k - 2] : s[c];
      }
    }
  }
  return true;
}
} // namespace

} // namespace rtex
