// The player's data kept safe around the universal app: port/include/port/app_data_core.h.
#include "port/app_data_core.h"

#include <zlib.h>

#include <algorithm>
#include <atomic>
#include <mutex>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <system_error>

#ifndef _WIN32
#include <unistd.h>
#endif

namespace fs = std::filesystem;

namespace appdata {
namespace {

// --- SHA-256 (FIPS 180-4) ---
struct Sha256 {
  uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
  uint8_t buf[64];
  size_t used = 0;
  uint64_t total = 0;
  static uint32_t rotr(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }
  void block(const uint8_t* p) {
    static const uint32_t k[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98,
        0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
        0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8,
        0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
        0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819,
        0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
        0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7,
        0xc67178f2};
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
      w[i] = uint32_t(p[i * 4]) << 24 | uint32_t(p[i * 4 + 1]) << 16 | uint32_t(p[i * 4 + 2]) << 8 | p[i * 4 + 3];
    }
    for (int i = 16; i < 64; i++) {
      const uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
      const uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
      w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
    for (int i = 0; i < 64; i++) {
      const uint32_t t1 = hh + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) + ((e & f) ^ (~e & g)) + k[i] + w[i];
      const uint32_t t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
      hh = g;
      g = f;
      f = e;
      e = d + t1;
      d = c;
      c = b;
      b = a;
      a = t1 + t2;
    }
    h[0] += a, h[1] += b, h[2] += c, h[3] += d, h[4] += e, h[5] += f, h[6] += g, h[7] += hh;
  }
  void update(const void* data, size_t n) {
    const uint8_t* p = static_cast<const uint8_t*>(data);
    total += n;
    while (n > 0) {
      const size_t take = std::min(n, size_t(64) - used);
      std::memcpy(buf + used, p, take);
      used += take, p += take, n -= take;
      if (used == 64) {
        block(buf);
        used = 0;
      }
    }
  }
  std::string hex() {
    const uint64_t bits = total * 8;
    const uint8_t one = 0x80, zero = 0;
    update(&one, 1);
    while (used != 56) {
      update(&zero, 1);
    }
    uint8_t len[8];
    for (int i = 0; i < 8; i++) {
      len[i] = uint8_t(bits >> (56 - i * 8));
    }
    update(len, 8);
    char out[65];
    for (int i = 0; i < 8; i++) {
      std::snprintf(out + i * 8, 9, "%08x", h[i]);
    }
    return std::string(out, 64);
  }
};

// --- files ---
bool readText(const std::string& path, std::string& out) {
  std::ifstream f(fs::path(path), std::ios::binary);
  if (!f) {
    return false;
  }
  std::ostringstream s;
  s << f.rdbuf();
  out = s.str();
  return true;
}

// written through a .part file, synced, then renamed over path
bool writeText(const std::string& path, const std::string& text) {
  const std::string part = path + ".part";
  FILE* f = std::fopen(part.c_str(), "wb");
  if (f == nullptr) {
    return false;
  }
  bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size() && std::fflush(f) == 0;
#ifndef _WIN32
  ok = ok && fsync(fileno(f)) == 0;
#endif
  ok = std::fclose(f) == 0 && ok;
  std::error_code ec;
  if (ok) {
    fs::rename(fs::path(part), fs::path(path), ec);
  }
  if (!ok || ec) {
    fs::remove(fs::path(part), ec);
    return false;
  }
  return true;
}

bool isFile(const std::string& path) {
  std::error_code ec;
  return fs::is_regular_file(fs::path(path), ec);
}

void makeDirs(const std::string& dir) {
  std::error_code ec;
  fs::create_directories(fs::path(dir), ec);
}

std::string parentOf(const std::string& path) {
  const size_t slash = path.find_last_of('/');
  return slash == std::string::npos ? std::string() : path.substr(0, slash);
}

bool endsWith(const std::string& s, const std::string& end) {
  return s.size() >= end.size() && s.compare(s.size() - end.size(), end.size(), end) == 0;
}

std::string lower(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool isDiscImage(const std::string& rel) {
  const std::string n = lower(rel);
  for (const char* ext : {".iso", ".gcm", ".rvz", ".ciso", ".gcz", ".wbfs", ".wia", ".tgc", ".nkit", ".z64", ".n64", ".v64"}) {
    if (endsWith(n, ext)) {
      return true;
    }
  }
  return false;
}

bool skipped(const std::string& rel) {
  const std::string first = rel.substr(0, rel.find('/'));
  // (what the game makes again from the player's own copies: the art recipes' images, texture pack caches, the
  // remake's music taken from the player's remake; and the disc images, never changed)
  // (and the GPU's caches, made again: the shader and pipeline databases, each app its own)
  return first == "art_cache" || first == "pack_cache" || first == "remake_music" || (first == "remake" && rel.size() > 7) || first == "spm_disc" || first == "cache" ||
         first.rfind(".papercut-", 0) == 0 || first.rfind("dawn_cache.db", 0) == 0 ||
         first.rfind("pipeline_cache.db", 0) == 0 || isDiscImage(rel) || endsWith(rel, ".part");
}

// Not brought over by a move either (each app's own, and asking about them would only be noise): the run records
// (crash and memory notes) and the window layout
bool notMoved(const std::string& rel) {
  return skipped(rel) || rel.rfind("flight_record", 0) == 0 || rel.rfind("memory_record", 0) == 0 || rel == "imgui.ini";
}

// a backup's name not taken yet: two backups in the same second (a restore undone at once) mustn't meet
std::string freeName(const std::string& dir, const std::string& base) {
  std::string name = base + ".zip";
  for (int n = 2; isFile(dir + "/" + name) || isFile(dir + "/" + name + ".part"); n++) {
    name = base + "-" + std::to_string(n) + ".zip";
  }
  return name;
}

std::string stamp() {
  const std::time_t now = std::time(nullptr);
  std::tm tm{};
#ifdef _WIN32
  localtime_s(&tm, &now);
#else
  localtime_r(&now, &tm);
#endif
  char out[32];
  std::strftime(out, sizeof(out), "%Y%m%d-%H%M%S", &tm);
  return out;
}

// --- zip ---
void put16(std::string& s, uint32_t v) {
  s += char(v & 0xff);
  s += char((v >> 8) & 0xff);
}
void put32(std::string& s, uint32_t v) {
  put16(s, v & 0xffff);
  put16(s, v >> 16);
}
uint32_t le16(const uint8_t* p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8; }
uint32_t le32(const uint8_t* p) { return le16(p) | le16(p + 2) << 16; }

struct Entry {
  std::string name;
  uint32_t crc, csize, size, offset;
  uint16_t method;
};

bool readEntries(const std::string& zip, std::vector<Entry>& out, std::string& why) {
  std::ifstream f(fs::path(zip), std::ios::binary);
  if (!f) {
    why = "the file can't be read";
    return false;
  }
  f.seekg(0, std::ios::end);
  const std::streamoff size = f.tellg();
  const std::streamoff tail = std::min<std::streamoff>(size, 65536 + 22);
  std::vector<uint8_t> end(static_cast<size_t>(tail));
  f.seekg(size - tail);
  f.read(reinterpret_cast<char*>(end.data()), tail);
  int at = -1;
  for (int i = int(tail) - 22; i >= 0; i--) {
    if (le32(&end[i]) == 0x06054b50) {
      at = i;
      break;
    }
  }
  if (at < 0) {
    why = "it isn't a whole zip file (cut short?)";
    return false;
  }
  const uint32_t count = le16(&end[at + 10]), dirSize = le32(&end[at + 12]), dirAt = le32(&end[at + 16]);
  if (std::streamoff(dirAt) + dirSize > size) {
    why = "the zip is damaged";
    return false;
  }
  std::vector<uint8_t> dir(dirSize);
  f.seekg(dirAt);
  f.read(reinterpret_cast<char*>(dir.data()), dirSize);
  size_t p = 0;
  for (uint32_t i = 0; i < count; i++) {
    if (p + 46 > dir.size() || le32(&dir[p]) != 0x02014b50) {
      why = "the zip is damaged";
      return false;
    }
    Entry e;
    e.method = uint16_t(le16(&dir[p + 10]));
    e.crc = le32(&dir[p + 16]);
    e.csize = le32(&dir[p + 20]);
    e.size = le32(&dir[p + 24]);
    const uint32_t n = le16(&dir[p + 28]), x = le16(&dir[p + 30]), c = le16(&dir[p + 32]);
    e.offset = le32(&dir[p + 42]);
    if (p + 46 + n > dir.size()) {
      why = "the zip is damaged";
      return false;
    }
    e.name.assign(reinterpret_cast<const char*>(&dir[p + 46]), n);
    p += 46 + n + x + c;
    if (std::streamoff(e.offset) + e.csize > size) {
      why = "the zip is cut short";
      return false;
    }
    out.push_back(e);
  }
  return true;
}

// an entry's bytes, streamed to sink (CRC checked at the end)
template <typename Sink> bool readEntry(std::ifstream& f, const Entry& e, Sink sink, std::string& why) {
  uint8_t head[30];
  f.clear();
  f.seekg(e.offset);
  if (!f.read(reinterpret_cast<char*>(head), 30) || le32(head) != 0x04034b50) {
    why = "the zip is damaged at " + e.name;
    return false;
  }
  f.seekg(std::streamoff(e.offset) + 30 + le16(head + 26) + le16(head + 28));
  uLong crc = crc32(0L, Z_NULL, 0);
  uint64_t got = 0;
  std::vector<char> in(1 << 16), out(1 << 16);
  uint32_t left = e.csize;
  if (e.method == 0) {
    while (left > 0) {
      const uint32_t n = std::min<uint32_t>(left, uint32_t(in.size()));
      if (!f.read(in.data(), n)) {
        why = e.name + " is cut short";
        return false;
      }
      crc = crc32(crc, reinterpret_cast<const Bytef*>(in.data()), n);
      if (!sink(in.data(), n)) {
        why = "couldn't write " + e.name;
        return false;
      }
      got += n;
      left -= n;
    }
  } else if (e.method == 8) {
    z_stream z{};
    if (inflateInit2(&z, -MAX_WBITS) != Z_OK) {
      why = "zlib";
      return false;
    }
    int r = Z_OK;
    while (r != Z_STREAM_END) {
      if (z.avail_in == 0 && left > 0) {
        const uint32_t n = std::min<uint32_t>(left, uint32_t(in.size()));
        if (!f.read(in.data(), n)) {
          inflateEnd(&z);
          why = e.name + " is cut short";
          return false;
        }
        left -= n;
        z.next_in = reinterpret_cast<Bytef*>(in.data());
        z.avail_in = n;
      }
      z.next_out = reinterpret_cast<Bytef*>(out.data());
      z.avail_out = uInt(out.size());
      r = inflate(&z, Z_NO_FLUSH);
      if (r != Z_OK && r != Z_STREAM_END) {
        inflateEnd(&z);
        why = e.name + " is damaged";
        return false;
      }
      const size_t n = out.size() - z.avail_out;
      crc = crc32(crc, reinterpret_cast<const Bytef*>(out.data()), uInt(n));
      if (n > 0 && !sink(out.data(), n)) {
        inflateEnd(&z);
        why = "couldn't write " + e.name;
        return false;
      }
      got += n;
      if (r != Z_STREAM_END && z.avail_in == 0 && left == 0 && n == 0) {
        inflateEnd(&z);
        why = e.name + " is cut short";
        return false;
      }
    }
    inflateEnd(&z);
  } else {
    why = e.name + " is packed in a way this can't read";
    return false;
  }
  if (got != e.size || crc != e.crc) {
    why = e.name + " doesn't read back whole (its CRC differs)";
    return false;
  }
  return true;
}

// --- the journal ---
std::string journalPath(const Places& p) { return p.work + "/journal.txt"; }

bool renameOver(const std::string& from, const std::string& to) {
  makeDirs(parentOf(to));
  std::error_code ec;
  fs::rename(fs::path(from), fs::path(to), ec);
  return !ec;
}

bool rollForward(const Places& p, std::string& done) {
  const std::string j = journalPath(p);
  std::string text;
  bool ok = true;
  if (readText(j, text)) {
    if (endsWith(text, "commit\n")) {
      std::istringstream in(text);
      std::string line;
      int moved = 0;
      while (std::getline(in, line)) {
        if (line.rfind("M ", 0) == 0) {
          const size_t tab = line.find('\t');
          const std::string from = line.substr(2, tab - 2), to = line.substr(tab + 1);
          if (!isFile(from)) {
            continue; // (put in place before an end part way)
          }
          if (renameOver(from, to)) {
            moved++;
          } else {
            ok = false;
          }
        } else if (line.rfind("K ", 0) == 0) {
          const size_t tab = line.find('\t');
          writeText(line.substr(2, tab - 2), tab == std::string::npos ? "" : line.substr(tab + 1));
        } else if (line.rfind("N ", 0) == 0) {
          done = line.substr(2);
        }
      }
      std::printf("[appdata] journal done: %d files put in place\n", moved);
    } else {
      std::printf("[appdata] an unfinished journal dropped: nothing had been changed\n");
    }
    if (ok) {
      std::error_code ec;
      fs::remove(fs::path(j), ec);
    }
  }
  if (ok && !isFile(p.work + "/import.txt")) { // (an import waiting for this start keeps its checked files)
    dropStaging(p);
  }
  return ok;
}

bool commit(const Places& p, const std::vector<std::pair<std::string, std::string>>& moves, const std::string& marker,
            const std::string& markerText, const std::string& note, std::string& done,
            const std::vector<std::pair<std::string, std::string>>& writes = {} /* path, text: with the marker */) {
  std::string text = "papercut-journal 1\n";
  for (const auto& m : moves) {
    text += "M " + m.first + "\t" + m.second + "\n";
  }
  if (!marker.empty()) {
    text += "K " + marker + "\t" + markerText + "\n";
  }
  for (const auto& w : writes) {
    text += "K " + w.first + "\t" + w.second + "\n";
  }
  if (!note.empty()) {
    text += "N " + note + "\n";
  }
  text += "commit\n";
  makeDirs(p.work);
  if (!writeText(journalPath(p), text)) {
    return false;
  }
  return rollForward(p, done);
}

} // namespace

std::string sha256Bytes(const void* data, size_t size) {
  Sha256 s;
  s.update(data, size);
  return s.hex();
}

std::string sha256File(const std::string& path) {
  std::ifstream f(fs::path(path), std::ios::binary);
  if (!f) {
    return {};
  }
  Sha256 s;
  std::vector<char> buf(1 << 17);
  while (f) {
    f.read(buf.data(), buf.size());
    s.update(buf.data(), size_t(f.gcount()));
  }
  return s.hex();
}

std::vector<std::string> listUserFiles(const std::string& user) {
  std::vector<std::string> out;
  std::error_code ec;
  const fs::path base = fs::path(user);
  for (fs::recursive_directory_iterator it(base, ec), end; !ec && it != end; it.increment(ec)) {
    if (!it->is_regular_file(ec)) {
      continue;
    }
    std::string rel = fs::relative(it->path(), base, ec).generic_string();
    if (!ec && !skipped(rel)) {
      out.push_back(rel);
    }
  }
  std::sort(out.begin(), out.end());
  return out;
}

static std::atomic<int> sPercent{0};
static std::mutex sStepLock;
static std::string sStep;

static void setStep(const std::string& step) {
  std::lock_guard<std::mutex> g(sStepLock);
  sStep = step;
}

int progress(std::string& step) {
  std::lock_guard<std::mutex> g(sStepLock);
  step = sStep;
  return sPercent.load();
}

bool writeZip(const std::string& zip, const std::vector<std::pair<std::string, std::string>>& entries,
              const std::vector<std::pair<std::string, std::string>>& texts, std::string& why) {
  const std::string part = zip + ".part";
  FILE* f = std::fopen(part.c_str(), "wb");
  if (f == nullptr) {
    why = "the file can't be made there";
    return false;
  }
  std::string dir;
  uint32_t offset = 0, count = 0;
  bool ok = true;
  uint64_t total = 0, written = 0;
  for (const auto& e : entries) {
    std::error_code ec;
    total += fs::file_size(fs::path(e.second), ec);
  }
  // one entry: a text, or a file read in parts (its CRC first, then its bytes: never all of it in memory)
  std::vector<char> buf(1 << 20);
  auto add = [&](const std::string& name, const std::string* text, const std::string* file) {
    uint64_t size = 0;
    uLong crc = crc32(0L, Z_NULL, 0);
    FILE* in = nullptr;
    if (text != nullptr) {
      size = text->size();
      crc = crc32(crc, reinterpret_cast<const Bytef*>(text->data()), uInt(text->size()));
    } else {
      in = std::fopen(file->c_str(), "rb");
      if (in == nullptr) {
        why = "couldn't read " + name;
        return false;
      }
      size_t n;
      while ((n = std::fread(buf.data(), 1, buf.size(), in)) > 0) {
        crc = crc32(crc, reinterpret_cast<const Bytef*>(buf.data()), uInt(n));
        size += n;
      }
      if (std::ferror(in)) {
        std::fclose(in);
        why = "couldn't read " + name;
        return false;
      }
      std::rewind(in);
    }
    if (size > 0xFFFFFFF0u || uint64_t(offset) + size + 1024 > 0xFFFFFFF0u) {
      if (in != nullptr) {
        std::fclose(in);
      }
      why = name + " is too big for this backup";
      return false;
    }
    std::string h;
    put32(h, 0x04034b50), put16(h, 20), put16(h, 0x0800), put16(h, 0), put16(h, 0), put16(h, 0x21);
    put32(h, uint32_t(crc)), put32(h, uint32_t(size)), put32(h, uint32_t(size));
    put16(h, uint32_t(name.size())), put16(h, 0);
    h += name;
    bool good = std::fwrite(h.data(), 1, h.size(), f) == h.size();
    if (good && text != nullptr) {
      good = std::fwrite(text->data(), 1, text->size(), f) == text->size();
    } else if (good) {
      uint64_t copied = 0;
      size_t n;
      while (good && (n = std::fread(buf.data(), 1, buf.size(), in)) > 0) {
        good = std::fwrite(buf.data(), 1, n, f) == n;
        copied += n;
        written += n;
        sPercent = total > 0 ? int(written * 90 / total) : 0; // (the read-back is the last tenth)
      }
      good = good && copied == size; // (a file that changed under it: not this backup's)
    }
    if (in != nullptr) {
      std::fclose(in);
    }
    if (!good) {
      why = "the disk is full or the file can't be written";
      return false;
    }
    put32(dir, 0x02014b50), put16(dir, 20), put16(dir, 20), put16(dir, 0x0800), put16(dir, 0), put16(dir, 0);
    put16(dir, 0x21), put32(dir, uint32_t(crc)), put32(dir, uint32_t(size)), put32(dir, uint32_t(size));
    put16(dir, uint32_t(name.size())), put16(dir, 0), put16(dir, 0), put16(dir, 0), put16(dir, 0), put32(dir, 0);
    put32(dir, offset);
    dir += name;
    offset += uint32_t(h.size() + size);
    count++;
    return true;
  };
  for (const auto& t : texts) {
    ok = ok && add(t.first, &t.second, nullptr);
  }
  for (const auto& e : entries) {
    ok = ok && add(e.first, nullptr, &e.second);
  }
  sPercent = 90;
  if (ok) {
    std::string end;
    put32(end, 0x06054b50), put16(end, 0), put16(end, 0), put16(end, count), put16(end, count);
    put32(end, uint32_t(dir.size())), put32(end, offset), put16(end, 0);
    ok = std::fwrite(dir.data(), 1, dir.size(), f) == dir.size() && std::fwrite(end.data(), 1, end.size(), f) == end.size() &&
         std::fflush(f) == 0;
#ifndef _WIN32
    ok = ok && fsync(fileno(f)) == 0;
#endif
    if (!ok) {
      why = "the disk is full or the file can't be written";
    }
  }
  ok = std::fclose(f) == 0 && ok;
  std::error_code ec;
  if (ok) {
    const std::string bad = checkZip(part, int(count));
    if (!bad.empty()) {
      why = "it didn't read back whole (" + bad + ")";
      ok = false;
    }
  }
  if (ok) {
    fs::rename(fs::path(part), fs::path(zip), ec);
    ok = !ec;
  }
  if (!ok) {
    fs::remove(fs::path(part), ec);
  }
  return ok;
}

std::string checkZip(const std::string& zip, int count) {
  std::vector<Entry> entries;
  std::string why;
  if (!readEntries(zip, entries, why)) {
    return why;
  }
  if (count >= 0 && int(entries.size()) != count) {
    return std::to_string(entries.size()) + " entries of " + std::to_string(count);
  }
  std::ifstream f(fs::path(zip), std::ios::binary);
  for (const Entry& e : entries) {
    if (!readEntry(f, e, [](const char*, size_t) { return true; }, why)) {
      return why;
    }
  }
  return {};
}

bool listZip(const std::string& zip, std::vector<ZipItem>& out, std::string& why) {
  std::vector<Entry> entries;
  if (!readEntries(zip, entries, why)) {
    return false;
  }
  for (const Entry& e : entries) {
    out.push_back({e.name, e.size});
  }
  return true;
}

bool extractZip(const std::string& zip, const std::string& name, const std::string& to, std::string* text,
                std::string& why) {
  std::vector<Entry> entries;
  if (!readEntries(zip, entries, why)) {
    return false;
  }
  for (const Entry& e : entries) {
    if (e.name != name) {
      continue;
    }
    std::ifstream f(fs::path(zip), std::ios::binary);
    if (text != nullptr) {
      text->clear();
      return readEntry(f, e, [&](const char* d, size_t n) { text->append(d, n); return true; }, why);
    }
    makeDirs(parentOf(to));
    FILE* out = std::fopen(to.c_str(), "wb");
    if (out == nullptr) {
      why = "couldn't make " + to;
      return false;
    }
    bool ok = readEntry(f, e, [&](const char* d, size_t n) { return std::fwrite(d, 1, n, out) == n; }, why);
    ok = std::fflush(out) == 0 && ok;
#ifndef _WIN32
    ok = ok && fsync(fileno(out)) == 0;
#endif
    ok = std::fclose(out) == 0 && ok;
    if (!ok && why.empty()) {
      why = "the disk is full";
    }
    return ok;
  }
  why = name + " isn't in it";
  return false;
}

std::string backupLabel(const std::string& name) {
  // papercut-backup-YYYYMMDD-HHMMSS-<reason>.zip
  const std::string pre = "papercut-backup-";
  if (name.rfind(pre, 0) != 0 || !endsWith(name, ".zip") || name.size() < pre.size() + 4 + 15) {
    return name;
  }
  const std::string rest = name.substr(pre.size(), name.size() - pre.size() - 4);
  const std::string when = rest.substr(0, 4) + "-" + rest.substr(4, 2) + "-" + rest.substr(6, 2) + " " +
                           rest.substr(9, 2) + ":" + rest.substr(11, 2);
  std::string reason = rest.size() > 16 ? rest.substr(16) : std::string();
  const size_t dash = reason.find_last_of('-'); // (a second backup in the same second: "-2")
  if (dash != std::string::npos && dash + 1 < reason.size() &&
      reason.find_first_not_of("0123456789", dash + 1) == std::string::npos && reason.compare(0, 12, "before-0.7.0") != 0) {
    reason.erase(dash);
  }
  std::string up = reason.size() > 17 ? reason.substr(17) : std::string();
  for (char& c : up) {
    c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
  }
  const std::string why = reason == "before-0.7.0"                       ? "before the update to one app for every release"
                          : reason.rfind("before-move-from-", 0) == 0    ? "before the move from Paper Cut (" + up + ")"
                          : reason == "before-restore"                   ? "before a restore"
                          : reason.rfind("moved-from-", 0) == 0          ? "what a move brought and wasn't used"
                                                                         : reason;
  return when + ", " + why;
}

std::string backup(const Places& p, const std::string& reason, std::string& why) {
  makeDirs(p.backups);
  const std::string name = freeName(p.backups, "papercut-backup-" + stamp() + "-" + reason);
  std::vector<std::pair<std::string, std::string>> entries;
  std::string notes = "Paper Cut backup (" + reason + ")\nSaves/: the user folder (saves, settings, library). "
                      "No disc image: it is never changed.\n";
  for (const std::string& rel : listUserFiles(p.user)) {
    std::error_code ec;
    if (fs::file_size(fs::path(p.user + "/" + rel), ec) > (256u << 20)) { // (a file this big: listed, not kept)
      notes += "not in this backup (very large): " + rel + "\n";
      continue;
    }
    entries.push_back({"Saves/" + rel, p.user + "/" + rel});
  }
  if (!writeZip(p.backups + "/" + name, entries, {{"papercut-backup.txt", notes}}, why)) {
    return {};
  }
  std::printf("[appdata] backup %s (%zu files)\n", name.c_str(), entries.size());
  return name;
}

std::string listBackups(const Places& p) {
  std::vector<std::string> names;
  std::error_code ec;
  for (fs::directory_iterator it(fs::path(p.backups), ec), end; !ec && it != end; it.increment(ec)) {
    const std::string n = it->path().filename().string();
    if (n.rfind("papercut-backup-", 0) == 0 && endsWith(n, ".zip")) {
      names.push_back(n);
    }
  }
  std::sort(names.rbegin(), names.rend());
  std::string out;
  for (const std::string& n : names) {
    out += n + "\t" + backupLabel(n) + "\n";
  }
  return out;
}

bool writeMoveArchive(const std::string& user, const std::string& from, const std::string& zip, int* files,
                      std::string& why) {
  std::vector<std::pair<std::string, std::string>> entries;
  std::string manifest = "papercut-move 1\nfrom " + from + "\n";
  for (const std::string& rel : listUserFiles(user)) {
    const std::string path = user + "/" + rel;
    const std::string sum = sha256File(path);
    std::error_code ec;
    const auto size = fs::file_size(fs::path(path), ec);
    if (sum.empty() || ec) {
      why = "couldn't read " + rel;
      return false;
    }
    manifest += sum + " " + std::to_string(size) + " " + rel + "\n";
    entries.push_back({"Saves/" + rel, path});
  }
  if (files != nullptr) {
    *files = int(entries.size());
  }
  return writeZip(zip, entries, {{"papercut-move.txt", manifest}}, why);
}

std::string checkContent(const std::string& rel, const std::string& path) {
  const std::string n = lower(rel);
  std::string data;
  if (endsWith(n, ".gci")) {
    std::error_code ec;
    const auto len = fs::file_size(fs::path(path), ec);
    if (ec || len < 0x40 || (len - 0x40) % 0x2000 != 0) {
      return rel + " isn't a whole memory card file";
    }
    std::ifstream f(fs::path(path), std::ios::binary);
    char head[4] = {};
    f.read(head, 4);
    if (head[0] != 'G' || head[1] != '8' || head[2] != 'M') {
      return rel + " isn't a Paper Mario save";
    }
  } else if (rel == "settings.txt") {
    if (!readText(path, data)) {
      return "settings.txt can't be read";
    }
    std::istringstream in(data);
    std::string line;
    while (std::getline(in, line)) {
      while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
        line.pop_back();
      }
      if (!line.empty() && line[0] != '#' && (line.find('=') == std::string::npos || line.find('=') == 0)) {
        return "settings.txt has a line that isn't a setting";
      }
    }
  }
  return {};
}

void dropStaging(const Places& p) {
  std::error_code ec;
  fs::remove_all(fs::path(p.staging), ec);
}

bool stageImport(const Places& p, const std::string& zip, Staged& out, std::string& why) {
  out = Staged{};
  dropStaging(p);
  std::string manifest;
  if (!extractZip(zip, "papercut-move.txt", "", &manifest, why)) {
    why = "this isn't a Paper Cut move file (" + why + ")";
    return false;
  }
  std::istringstream in(manifest);
  std::string line;
  std::getline(in, line);
  if (line != "papercut-move 1") {
    why = "this move file is from a newer Paper Cut";
    return false;
  }
  std::getline(in, line);
  out.from = line.rfind("from ", 0) == 0 ? line.substr(5) : std::string();
  if (out.from != "jp" && out.from != "eu" && out.from != "us") {
    why = "this move file doesn't say which app it came from";
    return false;
  }
  std::map<std::string, std::pair<std::string, uint64_t>> want; // rel -> sha, size
  while (std::getline(in, line)) {
    const size_t a = line.find(' '), b = a == std::string::npos ? a : line.find(' ', a + 1);
    if (b == std::string::npos) {
      continue;
    }
    const std::string rel = line.substr(b + 1);
    if (rel.empty() || rel.find("..") != std::string::npos || rel[0] == '/') {
      why = "the move file names a file outside Paper Cut's folder";
      return false;
    }
    want[rel] = {line.substr(0, a), std::stoull(line.substr(a + 1, b - a - 1))};
  }
  std::vector<ZipItem> items;
  if (!listZip(zip, items, why)) {
    return false;
  }
  std::set<std::string> seen;
  for (const ZipItem& it : items) {
    if (it.name == "papercut-move.txt") {
      continue;
    }
    if (it.name.rfind("Saves/", 0) != 0 || want.find(it.name.substr(6)) == want.end()) {
      why = "the move file has " + it.name + ", which its list doesn't";
      return false;
    }
  }
  for (const auto& w : want) {
    if (notMoved(w.first)) {
      continue; // (run records, the window layout: this app has its own)
    }
    const std::string staged = p.staging + "/" + w.first;
    if (!extractZip(zip, "Saves/" + w.first, staged, nullptr, why)) {
      dropStaging(p);
      return false;
    }
    if (sha256File(staged) != w.second.first) {
      dropStaging(p);
      why = w.first + " didn't arrive whole (its checksum differs)";
      return false;
    }
    const std::string bad = checkContent(w.first, staged);
    if (!bad.empty()) {
      dropStaging(p);
      why = "a file to move doesn't look right: " + bad;
      return false;
    }
    seen.insert(w.first);
    const std::string have = p.user + "/" + w.first;
    if (isFile(have) && w.first != "library.txt" && sha256File(have) != w.second.first) {
      out.conflicts.push_back(w.first);
    }
    out.files++;
  }
  return true;
}

bool requestImport(const Places& p, const Staged& s, bool useMoved, std::string& why) {
  makeDirs(p.work);
  std::string text = "from " + s.from + "\nuse " + (useMoved ? "moved" : "mine") + "\nfiles " +
                     std::to_string(s.files) + "\n";
  for (const std::string& c : s.conflicts) {
    text += "C " + c + "\n";
  }
  if (!writeText(p.work + "/import.txt", text)) {
    why = "the move couldn't be written down";
    return false;
  }
  return true;
}

bool requestRestore(const Places& p, const std::string& name, std::string& why) {
  if (name.find('/') != std::string::npos || !isFile(p.backups + "/" + name)) {
    why = "that backup isn't there";
    return false;
  }
  makeDirs(p.work);
  if (!writeText(p.work + "/restore.txt", name)) {
    why = "the restore couldn't be written down";
    return false;
  }
  return true;
}

std::string importedMarker(const Places& p, const std::string& from) { return p.work + "/imported-" + from + ".txt"; }

namespace {

// library.txt: the moved one becomes both lists (this app's lines first), so no disc of either is lost
void mergeLibrary(const std::string& have, const std::string& moved) {
  std::string a, b;
  readText(have, a);
  readText(moved, b);
  std::vector<std::string> lines;
  std::set<std::string> seen;
  for (const std::string* t : {&a, &b}) {
    std::istringstream in(*t);
    std::string l;
    while (std::getline(in, l)) {
      if (!l.empty() && seen.insert(l).second) {
        lines.push_back(l);
      }
    }
  }
  std::string out;
  for (const std::string& l : lines) {
    out += l + "\n";
  }
  writeText(moved, out);
}

// A moved library.txt's disc images in an app's own folder ("~/Documents/disc.iso", or an older build's
// .../Containers/Data/Application/<UUID>/...): the old app's, which iOS's sandbox doesn't let this app read, and the
// discs stay behind there. Left out, never listed as discs that work (a "~/" path would even name a file of this
// app's by that name); a path outside any app's folder stays. The lines left out: their count.
int sLeftBehind = 0;

int dropOldAppDiscs(const std::string& path) {
  std::string text, out;
  readText(path, text);
  std::istringstream in(text);
  std::string l;
  int dropped = 0;
  while (std::getline(in, l)) {
    if (l.rfind("~/", 0) == 0 || l.find("/Containers/Data/Application/") != std::string::npos) {
      std::printf("[appdata] library: %s left out (in the old app's folder: the disc stays there)\n", l.c_str());
      dropped++;
    } else if (!l.empty()) {
      out += l + "\n";
    }
  }
  if (dropped > 0) {
    writeText(path, out);
  }
  return dropped;
}

std::string doImport(const Places& p) {
  sLeftBehind = 0;
  std::string req;
  readText(p.work + "/import.txt", req);
  std::error_code ec;
  fs::remove(fs::path(p.work + "/import.txt"), ec);
  std::istringstream in(req);
  std::string line, from, use;
  std::set<std::string> conflicts;
  while (std::getline(in, line)) {
    if (line.rfind("from ", 0) == 0) {
      from = line.substr(5);
    } else if (line.rfind("use ", 0) == 0) {
      use = line.substr(4);
    } else if (line.rfind("C ", 0) == 0) {
      conflicts.insert(line.substr(2));
    }
  }
  std::vector<std::string> staged = listUserFiles(p.staging);
  if (staged.empty()) {
    return "The move found nothing to bring in. Nothing was changed.";
  }
  std::string why;
  const std::string before = backup(p, "before-move-from-" + from, why);
  if (before.empty()) {
    dropStaging(p);
    return "Nothing was moved: the backup that comes first couldn't be made (" + why + "). Free some space and "
           "import again.";
  }
  std::vector<std::pair<std::string, std::string>> moves, aside;
  for (const std::string& rel : staged) {
    const std::string s = p.staging + "/" + rel, have = p.user + "/" + rel;
    if (rel == "library.txt") {
      sLeftBehind = dropOldAppDiscs(s);
      if (isFile(have)) {
        mergeLibrary(have, s);
      }
      std::string left;
      if (!isFile(have) && (!readText(s, left) || left.empty())) {
        continue; // (only the old app's discs were in it: no empty list brought in)
      }
    }
    if (conflicts.count(rel) && use != "moved") {
      aside.push_back({"Saves/" + rel, s});
      continue;
    }
    if (isFile(have) && sha256File(have) == sha256File(s)) {
      continue;
    }
    moves.push_back({s, have});
  }
  if (!aside.empty() && !writeZip(p.backups + "/" + freeName(p.backups, "papercut-backup-" + stamp() + "-moved-from-" + from), aside,
                                  {{"papercut-backup.txt", "The moved files not used (this app's were kept).\n"}},
                                  why)) {
    dropStaging(p);
    return "Nothing was moved: the files not used couldn't be kept in a backup (" + why + ").";
  }
  std::string done;
  const std::string marker = importedMarker(p, from);
  // (the release moved from plays at the next start, as Android's move has it: written with the marker, in the journal)
  std::vector<std::pair<std::string, std::string>> writes;
  if (!p.region.empty() && (from == "jp" || from == "eu" || from == "us")) {
    makeDirs(parentOf(p.region));
    writes.push_back({p.region, from});
  }
  if (!commit(p, moves, marker, std::to_string(std::time(nullptr)) + " " + std::to_string(staged.size()), "", done,
              writes)) {
    return "The move didn't finish: it finishes at the next start. Your saves are safe in " + before + ".";
  }
  std::string up = from;
  for (char& c : up) {
    c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
  }
  return "Moved your Paper Cut (" + up + ") saves and settings here (" + std::to_string(staged.size()) +
         " files, each checked). What was here before is in the backup " + before + ".";
}

std::string doRestore(const Places& p) {
  std::string name;
  readText(p.work + "/restore.txt", name);
  std::error_code ec;
  fs::remove(fs::path(p.work + "/restore.txt"), ec);
  const std::string zip = p.backups + "/" + name;
  std::string bad = checkZip(zip, -1);
  if (!bad.empty()) {
    return "That backup is damaged (" + bad + "). Nothing was changed.";
  }
  std::string why;
  const std::string before = backup(p, "before-restore", why);
  if (before.empty()) {
    return "Nothing was restored: " + why + ". Free some space and try again.";
  }
  std::vector<ZipItem> items;
  listZip(zip, items, why);
  std::vector<std::pair<std::string, std::string>> moves;
  for (const ZipItem& it : items) {
    if (it.name.rfind("Saves/", 0) != 0 || it.name.find("..") != std::string::npos) {
      continue;
    }
    const std::string rel = it.name.substr(6), s = p.staging + "/" + rel;
    if (!extractZip(zip, it.name, s, nullptr, why)) {
      dropStaging(p);
      return "Nothing was restored: the backup couldn't be unpacked (" + why + ").";
    }
    moves.push_back({s, p.user + "/" + rel});
  }
  std::string done;
  if (!commit(p, moves, "", "", "", done)) {
    return "The restore didn't finish: it finishes at the next start.";
  }
  return "Restored the backup from " + backupLabel(name) + ". What was there before is in " + before + ".";
}

} // namespace

int discsLeftBehind() { return sLeftBehind; }

bool needsWork(const Places& p) {
  std::error_code ec;
  return isFile(journalPath(p)) || isFile(p.work + "/restore.txt") || isFile(p.work + "/import.txt") ||
         fs::exists(fs::path(p.staging), ec) || // (a check cut off: its staging goes)
         (!isFile(p.work + "/backup-before-0.7.0.txt") && !listUserFiles(p.user).empty());
}

std::string atStart(const Places& p) {
  makeDirs(p.work);
  std::string done, notice;
  if (!rollForward(p, done)) {
    return "A change to your data couldn't finish: it is tried again at the next start. Your saves are safe.";
  }
  { // backups a process ended part way left as .part files (killed while one was written): only taking space
    std::error_code ec;
    for (fs::directory_iterator it(fs::path(p.backups), ec), end; !ec && it != end; it.increment(ec)) {
      const std::string n = it->path().filename().string();
      if (n.rfind("papercut-backup-", 0) == 0 && endsWith(n, ".zip.part")) {
        std::error_code rm;
        fs::remove(it->path(), rm);
        std::printf("[appdata] a backup cut off part way dropped: %s\n", n.c_str());
      }
    }
  }
  if (isFile(p.work + "/restore.txt")) {
    setStep("restore");
    notice = doRestore(p);
  } else if (isFile(p.work + "/import.txt")) {
    setStep("import");
    notice = doImport(p);
  }
  const std::string first = p.work + "/backup-before-0.7.0.txt";
  if (!isFile(first)) {
    if (listUserFiles(p.user).empty()) {
      writeText(first, "nothing to back up (a new install)");
    } else {
      std::string why;
      setStep("backup");
      const std::string name = backup(p, "before-0.7.0", why);
      sPercent = 100;
      if (!name.empty()) {
        writeText(first, name);
      } else {
        std::printf("[appdata] the first start's backup wasn't made: %s (tried again next start)\n", why.c_str());
        // (the player is told in Settings > Saves: nothing was changed, and why)
        notice += std::string(notice.empty() ? "" : "\n") + "Paper Cut couldn't back up your saves before the update: " +
                  why + ". Nothing was changed. Free some space; it tries again at the next start.";
      }
    }
  }
  return notice;
}

} // namespace appdata
