// Mod archives other than zip (port/settings/mods_archive.h). .7z: a reader of our own (the format as 7-Zip's
// 7zFormat.txt describes it: the signature header, the (often LZMA-packed) header, folders of coders), unpacking
// copy, LZMA and LZMA2 folders with the decoder in patch_apply_pc.c; a folder packed another way (BCJ for programs,
// a password) is left out, said. Read on the player's device; nothing is downloaded.
#include "../mods_archive.h"

#include "port/patch_apply.h" // portLzmaDecodeRaw
#include "port/tr.h"

#include <SDL3/SDL.h>

#if PORT_RAR
#if defined(_WIN32) && !defined(NOMINMAX)
#define NOMINMAX // (archive.h takes in windows.h)
#endif
#include <archive.h>
#include <archive_entry.h>
#endif

#include <algorithm>
#include <cctype>
#include <cstring>
#include <memory>

namespace modarc {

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

// --- 7z ---

constexpr uint64_t kMaxUnpacked = 1ull << 30; // (one folder unpacked in memory: more is unpacked with 7-Zip)

enum : uint8_t {
  kEnd = 0x00,
  kHeader = 0x01,
  kArchiveProperties = 0x02,
  kAdditionalStreamsInfo = 0x03,
  kMainStreamsInfo = 0x04,
  kFilesInfo = 0x05,
  kPackInfo = 0x06,
  kUnPackInfo = 0x07,
  kSubStreamsInfo = 0x08,
  kSize = 0x09,
  kCRC = 0x0A,
  kFolder = 0x0B,
  kCodersUnPackSize = 0x0C,
  kNumUnPackStream = 0x0D,
  kEmptyStream = 0x0E,
  kEmptyFile = 0x0F,
  kName = 0x11,
  kEncodedHeader = 0x17,
};

struct Reader {
  const uint8_t* p;
  size_t n, at = 0;
  bool bad = false;
  uint8_t u8() {
    if (at >= n) {
      bad = true;
      return 0;
    }
    return p[at++];
  }
  uint64_t num() { // 7z's numbers: the first byte's high bits say how many bytes follow
    const uint8_t first = u8();
    uint8_t mask = 0x80;
    uint64_t v = 0;
    for (int i = 0; i < 8; i++) {
      if ((first & mask) == 0) {
        return v | (static_cast<uint64_t>(first & (mask - 1)) << (8 * i));
      }
      v |= static_cast<uint64_t>(u8()) << (8 * i);
      mask >>= 1;
    }
    return v;
  }
  uint32_t u32() {
    uint32_t v = 0;
    for (int i = 0; i < 4; i++) {
      v |= static_cast<uint32_t>(u8()) << (8 * i);
    }
    return v;
  }
  void skip(uint64_t k) {
    if (k > n - at) {
      bad = true;
      at = n;
      return;
    }
    at += static_cast<size_t>(k);
  }
  std::vector<bool> bits(uint64_t count) {
    std::vector<bool> out;
    uint8_t b = 0;
    for (uint64_t i = 0; i < count && !bad; i++) {
      if ((i & 7) == 0) {
        b = u8();
      }
      out.push_back((b & (0x80 >> (i & 7))) != 0);
    }
    return out;
  }
  std::vector<bool> defined(uint64_t count) { // "all defined", else a bit for each
    if (u8() != 0) {
      // (a count from the header: never more than the bytes left could describe, a damaged or junk archive's
      // count was a bad_alloc on the Downloads watcher's thread, which ended the game)
      if (bad || count > uint64_t(n - at) * 8 + 8) {
        bad = true;
        return {};
      }
      return std::vector<bool>(static_cast<size_t>(count), true);
    }
    return bits(count);
  }
};

struct Coder {
  std::vector<uint8_t> id, props;
  uint64_t ins = 1, outs = 1;
};

struct Folder {
  std::vector<Coder> coders;
  std::vector<std::pair<uint64_t, uint64_t>> binds; // in index, out index
  std::vector<uint64_t> packed;                      // the folder's in indices fed by packed streams
  std::vector<uint64_t> sizes;                       // each out stream's size
  bool crcDefined = false;
  uint64_t firstPack = 0; // its first packed stream
  uint64_t size() const { // the out stream no coder takes in: the folder's result
    for (size_t i = 0; i < sizes.size(); i++) {
      if (std::none_of(binds.begin(), binds.end(), [i](const auto& b) { return b.second == i; })) {
        return sizes[i];
      }
    }
    return 0;
  }
};

struct Streams {
  uint64_t packPos = 0;
  std::vector<uint64_t> packSizes;
  std::vector<Folder> folders;
  std::vector<uint64_t> subCount; // files in each folder
  std::vector<uint64_t> subSizes; // each file's size, folder by folder
};

struct Entry {
  std::string name;
  uint64_t size = 0;
  bool hasStream = true, dir = false;
};

struct Archive {
  SDL_IOStream* io = nullptr;
  Streams streams;
  std::vector<Entry> entries;
  ~Archive() {
    if (io != nullptr) {
      SDL_CloseIO(io);
    }
  }
};

bool readFolder(Reader& r, Folder& f) {
  const uint64_t coders = r.num();
  if (coders == 0 || coders > 8) {
    return false;
  }
  uint64_t ins = 0, outs = 0;
  for (uint64_t i = 0; i < coders && !r.bad; i++) {
    Coder c;
    const uint8_t flags = r.u8();
    if (flags & 0x80) {
      return false; // (alternative methods: never written by 7-Zip)
    }
    for (int k = 0; k < (flags & 0x0F); k++) {
      c.id.push_back(r.u8());
    }
    if (flags & 0x10) {
      c.ins = r.num();
      c.outs = r.num();
      if (c.ins > 8 || c.outs > 8) {
        return false;
      }
    }
    if (flags & 0x20) {
      const uint64_t size = r.num();
      if (size > 1024) {
        return false;
      }
      for (uint64_t k = 0; k < size; k++) {
        c.props.push_back(r.u8());
      }
    }
    ins += c.ins;
    outs += c.outs;
    f.coders.push_back(std::move(c));
  }
  if (outs == 0) {
    return false;
  }
  for (uint64_t i = 0; i + 1 < outs && !r.bad; i++) {
    const uint64_t in = r.num();
    const uint64_t out = r.num();
    f.binds.emplace_back(in, out);
  }
  if (ins < f.binds.size()) {
    return false;
  }
  const uint64_t packed = ins - f.binds.size();
  if (packed == 1) {
    for (uint64_t i = 0; i < ins; i++) {
      if (std::none_of(f.binds.begin(), f.binds.end(), [i](const auto& b) { return b.first == i; })) {
        f.packed.push_back(i);
        break;
      }
    }
  } else {
    for (uint64_t i = 0; i < packed && !r.bad; i++) {
      f.packed.push_back(r.num());
    }
  }
  f.sizes.assign(static_cast<size_t>(outs), 0);
  return !r.bad;
}

bool readStreams(Reader& r, Streams& s) {
  bool haveSub = false;
  for (;;) {
    const uint64_t id = r.num();
    if (r.bad) {
      return false;
    }
    if (id == kEnd) {
      break;
    }
    if (id == kPackInfo) {
      s.packPos = r.num();
      const uint64_t count = r.num();
      if (count > 100000) {
        return false;
      }
      for (uint64_t t = r.num(); t != kEnd && !r.bad; t = r.num()) {
        if (t == kSize) {
          for (uint64_t i = 0; i < count; i++) {
            s.packSizes.push_back(r.num());
          }
        } else if (t == kCRC) {
          const std::vector<bool> d = r.defined(count);
          for (bool b : d) {
            if (b) {
              r.u32();
            }
          }
        } else {
          return false;
        }
      }
    } else if (id == kUnPackInfo) {
      if (r.num() != kFolder) {
        return false;
      }
      const uint64_t count = r.num();
      if (count > 100000 || r.u8() != 0) {
        return false; // (external: never written by 7-Zip)
      }
      uint64_t pack = 0;
      for (uint64_t i = 0; i < count; i++) {
        Folder f;
        if (!readFolder(r, f)) {
          return false;
        }
        f.firstPack = pack;
        pack += f.packed.size();
        s.folders.push_back(std::move(f));
      }
      if (r.num() != kCodersUnPackSize) {
        return false;
      }
      for (Folder& f : s.folders) {
        for (uint64_t& size : f.sizes) {
          size = r.num();
        }
      }
      for (uint64_t t = r.num(); t != kEnd && !r.bad; t = r.num()) {
        if (t != kCRC) {
          return false;
        }
        const std::vector<bool> d = r.defined(s.folders.size());
        for (size_t i = 0; i < d.size(); i++) {
          s.folders[i].crcDefined = d[i];
          if (d[i]) {
            r.u32();
          }
        }
      }
    } else if (id == kSubStreamsInfo) {
      haveSub = true;
      s.subCount.assign(s.folders.size(), 1);
      uint64_t t = r.num();
      if (t == kNumUnPackStream) {
        for (uint64_t& c : s.subCount) {
          c = r.num();
          if (c > 1000000) {
            return false;
          }
        }
        t = r.num();
      }
      for (size_t i = 0; i < s.folders.size(); i++) {
        const uint64_t n = s.subCount[i];
        if (n == 0) {
          continue;
        }
        uint64_t sum = 0;
        if (t == kSize) {
          for (uint64_t j = 0; j + 1 < n && !r.bad; j++) {
            if (s.subSizes.size() >= 1000000) {
              return false; // (more files than an archive this reads: a damaged one)
            }
            const uint64_t size = r.num();
            s.subSizes.push_back(size);
            sum += size;
          }
        } else if (n > 1) {
          return false;
        }
        if (sum > s.folders[i].size()) {
          return false;
        }
        s.subSizes.push_back(s.folders[i].size() - sum);
      }
      if (t == kSize) {
        t = r.num();
      }
      while (t != kEnd && !r.bad) {
        if (t != kCRC) {
          return false;
        }
        uint64_t digests = 0;
        for (size_t i = 0; i < s.folders.size(); i++) {
          digests += s.subCount[i] == 1 && s.folders[i].crcDefined ? 0 : s.subCount[i];
        }
        const std::vector<bool> d = r.defined(digests);
        for (bool b : d) {
          if (b) {
            r.u32();
          }
        }
        t = r.num();
      }
    } else {
      return false;
    }
  }
  if (!haveSub) {
    s.subCount.assign(s.folders.size(), 1);
    for (const Folder& f : s.folders) {
      s.subSizes.push_back(f.size());
    }
  }
  return !r.bad;
}

bool readFiles(Reader& r, std::vector<Entry>& entries) {
  const uint64_t count = r.num();
  if (count > 1000000) {
    return false;
  }
  entries.assign(static_cast<size_t>(count), Entry{});
  std::vector<bool> emptyStream(static_cast<size_t>(count), false), emptyFile;
  for (;;) {
    const uint64_t type = r.num();
    if (r.bad) {
      return false;
    }
    if (type == kEnd) {
      break;
    }
    const uint64_t size = r.num();
    const size_t start = r.at;
    if (type == kEmptyStream) {
      emptyStream = r.bits(count);
    } else if (type == kEmptyFile) {
      const uint64_t empties = static_cast<uint64_t>(std::count(emptyStream.begin(), emptyStream.end(), true));
      emptyFile = r.bits(empties);
    } else if (type == kName) {
      if (r.u8() != 0) {
        return false;
      }
      for (Entry& e : entries) {
        std::u16string name;
        for (;;) {
          const uint16_t c = static_cast<uint16_t>(r.u8() | (r.u8() << 8));
          if (r.bad || c == 0) {
            break;
          }
          name += static_cast<char16_t>(c);
        }
        // UTF-16 to UTF-8 (surrogate pairs joined)
        for (size_t i = 0; i < name.size(); i++) {
          uint32_t cp = name[i];
          if (cp >= 0xD800 && cp < 0xDC00 && i + 1 < name.size() && name[i + 1] >= 0xDC00 && name[i + 1] < 0xE000) {
            cp = 0x10000 + ((cp - 0xD800) << 10) + (name[++i] - 0xDC00);
          }
          if (cp < 0x80) {
            e.name += static_cast<char>(cp);
          } else if (cp < 0x800) {
            e.name += static_cast<char>(0xC0 | (cp >> 6));
            e.name += static_cast<char>(0x80 | (cp & 0x3F));
          } else if (cp < 0x10000) {
            e.name += static_cast<char>(0xE0 | (cp >> 12));
            e.name += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            e.name += static_cast<char>(0x80 | (cp & 0x3F));
          } else {
            e.name += static_cast<char>(0xF0 | (cp >> 18));
            e.name += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
            e.name += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            e.name += static_cast<char>(0x80 | (cp & 0x3F));
          }
        }
        std::replace(e.name.begin(), e.name.end(), '\\', '/');
      }
    }
    // (times, attributes and the rest: not needed; each property skipped by its size)
    if (r.at - start > size) {
      return false;
    }
    r.at = start;
    r.skip(size);
  }
  if (r.bad || emptyStream.size() < entries.size()) {
    return false; // (a short empty-stream list: a damaged archive, never read past)
  }
  size_t empty = 0;
  for (size_t i = 0; i < entries.size(); i++) {
    if (emptyStream[i]) {
      entries[i].hasStream = false;
      entries[i].dir = empty >= emptyFile.size() || !emptyFile[empty];
      empty++;
    }
  }
  return !r.bad;
}

bool readAt(SDL_IOStream* io, uint64_t at, void* out, size_t len) {
  if (SDL_SeekIO(io, static_cast<Sint64>(at), SDL_IO_SEEK_SET) < 0) {
    return false;
  }
  size_t got = 0;
  while (got < len) {
    const size_t n = SDL_ReadIO(io, static_cast<uint8_t*>(out) + got, len - got);
    if (n == 0) {
      return false;
    }
    got += n;
  }
  return true;
}

// A folder unpacked into out; 0 failed (why), -1 a way it's packed this reader doesn't read (why: the way)
int unpackFolder(SDL_IOStream* io, const Streams& s, size_t index, std::vector<uint8_t>& out, std::string& why) {
  const Folder& f = s.folders[index];
  if (f.coders.size() != 1 || f.packed.size() != 1 || f.coders[0].ins != 1 || f.coders[0].outs != 1) {
    const bool aes = std::any_of(f.coders.begin(), f.coders.end(), [](const Coder& c) {
      return c.id.size() == 4 && c.id[0] == 0x06 && c.id[1] == 0xF1 && c.id[2] == 0x07 && c.id[3] == 0x01;
    });
    why = aes ? portTr("it has a password") : portTr("files packed with a filter (as 7-Zip packs programs)");
    return -1;
  }
  const Coder& c = f.coders[0];
  const uint64_t size = f.size();
  if (size > kMaxUnpacked) {
    why = portTr("a part too big to unpack here: unpack it with 7-Zip, then add the folder");
    return 0;
  }
  uint64_t at = 32 + s.packPos;
  for (uint64_t i = 0; i < f.firstPack && i < s.packSizes.size(); i++) {
    at += s.packSizes[i];
  }
  if (f.firstPack >= s.packSizes.size() || s.packSizes[f.firstPack] > kMaxUnpacked) {
    why = portTr("This archive is damaged.");
    return 0;
  }
  std::vector<uint8_t> packed(static_cast<size_t>(s.packSizes[f.firstPack]));
  if (!readAt(io, at, packed.data(), packed.size())) {
    why = portTr("This archive ends too soon: it's incomplete.");
    return 0;
  }
  out.assign(static_cast<size_t>(size), 0);
  const auto is = [&c](std::initializer_list<uint8_t> id) {
    return c.id.size() == id.size() && std::equal(id.begin(), id.end(), c.id.begin());
  };
  bool ok;
  if (is({0x00})) {
    ok = packed.size() >= out.size();
    if (ok) {
      std::memcpy(out.data(), packed.data(), out.size());
    }
  } else if (is({0x03, 0x01, 0x01}) || is({0x21})) {
    ok = portLzmaDecodeRaw(is({0x21}) ? 1 : 0, c.props.data(), c.props.size(), packed.data(), packed.size(),
                           out.data(), out.size()) != 0;
  } else {
    why = portTr("a way of packing Paper Cut doesn't read (7-Zip's LZMA and LZMA2 are read)");
    return -1;
  }
  if (!ok) {
    why = portTr("This archive is damaged.");
    return 0;
  }
  return 1;
}

bool open7z(const std::string& path, Archive& a, std::string& why) {
  a.io = SDL_IOFromFile(path.c_str(), "rb");
  if (a.io == nullptr) {
    why = portTr("The archive couldn't be opened.");
    return false;
  }
  uint8_t sig[32];
  static const uint8_t kSig[6] = {'7', 'z', 0xBC, 0xAF, 0x27, 0x1C};
  if (!readAt(a.io, 0, sig, sizeof(sig)) || std::memcmp(sig, kSig, 6) != 0) {
    why = portTr("This isn't a 7z archive.");
    return false;
  }
  Reader h{sig + 12, 20};
  const uint64_t nextAt = h.u32() | (static_cast<uint64_t>(h.u32()) << 32);
  const uint64_t nextSize = h.u32() | (static_cast<uint64_t>(h.u32()) << 32);
  if (nextSize == 0) {
    return true; // (an empty archive)
  }
  if (nextSize > (64u << 20)) {
    why = portTr("This archive is damaged.");
    return false;
  }
  std::vector<uint8_t> header(static_cast<size_t>(nextSize));
  if (!readAt(a.io, 32 + nextAt, header.data(), header.size())) {
    why = portTr("This archive ends too soon: it's incomplete.");
    return false;
  }
  for (int depth = 0; depth < 4; depth++) {
    Reader r{header.data(), header.size()};
    const uint64_t id = r.num();
    if (id == kEncodedHeader) {
      // the header packed itself: its streams read, then the header in them
      Streams packed;
      std::vector<uint8_t> plain;
      if (!readStreams(r, packed) || packed.folders.empty()) {
        why = portTr("This archive is damaged.");
        return false;
      }
      const int u = unpackFolder(a.io, packed, 0, plain, why);
      if (u <= 0) {
        if (u < 0) {
          why = portTr("Its list of files can't be read") + std::string(": ") + why;
        }
        return false;
      }
      header = std::move(plain);
      continue;
    }
    if (id != kHeader) {
      why = portTr("This archive is damaged.");
      return false;
    }
    for (uint64_t t = r.num(); t != kEnd; t = r.num()) {
      if (r.bad) {
        why = portTr("This archive is damaged.");
        return false;
      }
      bool ok = true;
      if (t == kArchiveProperties) {
        for (uint64_t p = r.num(); p != kEnd && !r.bad; p = r.num()) {
          r.skip(r.num());
        }
      } else if (t == kAdditionalStreamsInfo) {
        Streams unused;
        ok = readStreams(r, unused);
      } else if (t == kMainStreamsInfo) {
        ok = readStreams(r, a.streams);
      } else if (t == kFilesInfo) {
        ok = readFiles(r, a.entries);
      } else {
        ok = false;
      }
      if (!ok) {
        why = portTr("This archive is damaged.");
        return false;
      }
    }
    // the files' sizes: each file with data takes the next of the streams' sizes
    size_t next = 0;
    for (Entry& e : a.entries) {
      if (e.hasStream) {
        if (next >= a.streams.subSizes.size()) {
          why = portTr("This archive is damaged.");
          return false;
        }
        e.size = a.streams.subSizes[next++];
      }
    }
    return true;
  }
  why = portTr("This archive is damaged.");
  return false;
}

// a path from the archive's own list, safe to put under the folder: no "..", no drive or root
bool safePath(const std::string& name) {
  if (name.empty() || name[0] == '/' || name.find(':') != std::string::npos) {
    return false;
  }
  size_t at = 0;
  while (at <= name.size()) {
    const size_t end = std::min(name.find('/', at), name.size());
    const std::string part = name.substr(at, end - at);
    if (part == ".." || part == ".") {
      return false;
    }
    at = end + 1;
  }
  return true;
}

bool writeFile(const std::string& path, const uint8_t* data, size_t len) {
  const size_t cut = path.find_last_of('/');
  if (cut != std::string::npos) {
    SDL_CreateDirectory(path.substr(0, cut).c_str());
  }
  SDL_IOStream* out = SDL_IOFromFile(path.c_str(), "wb");
  if (out == nullptr) {
    return false;
  }
  const bool ok = len == 0 || SDL_WriteIO(out, data, len) == len;
  return SDL_CloseIO(out) && ok;
}

bool extract7z(const std::string& path, const std::string& out, const std::function<bool(uint64_t)>& step,
               std::string& why) {
  Archive a;
  if (!open7z(path, a, why)) {
    return false;
  }
  SDL_CreateDirectory(out.c_str());
  uint64_t done = 0;
  int skipped = 0;
  std::string skippedWhy;
  size_t entry = 0;
  const auto nextWithStream = [&a, &entry]() -> Entry* {
    while (entry < a.entries.size()) {
      Entry& e = a.entries[entry++];
      if (e.hasStream) {
        return &e;
      }
    }
    return nullptr;
  };
  // the files without data first: folders and empty files
  for (const Entry& e : a.entries) {
    if (!e.hasStream && safePath(e.name)) {
      if (e.dir) {
        SDL_CreateDirectory((out + "/" + e.name).c_str());
      } else if (!writeFile(out + "/" + e.name, nullptr, 0)) {
        why = portTr("The unpacked files couldn't be written (is the storage full?).");
        return false;
      }
    }
  }
  for (size_t f = 0; f < a.streams.folders.size(); f++) {
    std::vector<uint8_t> data;
    std::string folderWhy;
    const int u = unpackFolder(a.io, a.streams, f, data, folderWhy);
    if (u == 0) {
      why = folderWhy;
      return false;
    }
    size_t at = 0;
    for (uint64_t k = 0; k < a.streams.subCount[f]; k++) {
      Entry* e = nextWithStream();
      if (e == nullptr) {
        why = portTr("This archive is damaged.");
        return false;
      }
      if (u < 0) {
        skipped++;
        skippedWhy = folderWhy;
        continue;
      }
      if (e->size > data.size() - at) {
        why = portTr("This archive is damaged.");
        return false;
      }
      if (safePath(e->name) && !writeFile(out + "/" + e->name, data.data() + at, static_cast<size_t>(e->size))) {
        why = portTr("The unpacked files couldn't be written (is the storage full?).");
        return false;
      }
      at += static_cast<size_t>(e->size);
      done += e->size;
      if (step && !step(done)) {
        why = portTr("Cancelled.");
        return false;
      }
    }
  }
  if (skipped > 0) {
    std::printf("[mods] 7z %s: %d files left out (%s)\n", path.c_str(), skipped, skippedWhy.c_str());
    std::fflush(stdout);
  }
  return true;
}

#if PORT_RAR
// --- rar (RAR 4 and RAR 5, through libarchive's reader; CMakeLists.txt TTYD_RAR) ---

// The archive read through SDL (UTF-8 paths and Android's content URIs, as every other file), with a note of a
// skip or seek past its end: a cut-short archive's last file (libarchive takes that for the archive's end).
struct RarFile {
  SDL_IOStream* io = nullptr;
  int64_t size = 0;
  bool cutShort = false;
  bool atEnd = false; // (read to its end: a file's data failing there is the archive cut short too)
  uint8_t buf[64 * 1024];
};

la_ssize_t rarRead(struct archive*, void* data, const void** out) {
  RarFile& f = *static_cast<RarFile*>(data);
  *out = f.buf;
  const size_t n = SDL_ReadIO(f.io, f.buf, sizeof(f.buf));
  f.atEnd = f.atEnd || SDL_GetIOStatus(f.io) == SDL_IO_STATUS_EOF;
  return n == 0 && SDL_GetIOStatus(f.io) == SDL_IO_STATUS_ERROR ? -1 : static_cast<la_ssize_t>(n);
}

la_int64_t rarSkip(struct archive*, void* data, la_int64_t n) {
  RarFile& f = *static_cast<RarFile*>(data);
  const int64_t at = SDL_TellIO(f.io);
  if (at < 0) {
    return 0;
  }
  if (n > f.size - at) {
    f.cutShort = true;
    n = f.size - at;
  }
  return SDL_SeekIO(f.io, n, SDL_IO_SEEK_CUR) < 0 ? 0 : n;
}

la_int64_t rarSeek(struct archive*, void* data, la_int64_t offset, int whence) {
  RarFile& f = *static_cast<RarFile*>(data);
  const int64_t base = whence == SEEK_SET ? 0 : whence == SEEK_END ? f.size : SDL_TellIO(f.io);
  if (base + offset > f.size) {
    f.cutShort = true;
  }
  const SDL_IOWhence w = whence == SEEK_SET ? SDL_IO_SEEK_SET : whence == SEEK_END ? SDL_IO_SEEK_END : SDL_IO_SEEK_CUR;
  const int64_t to = SDL_SeekIO(f.io, offset, w);
  return to < 0 ? ARCHIVE_FATAL : to;
}

// Each entry of the .rar in turn: visit(name, entry, archive) returns 1 to go on, 0 to stop (done), -1 failed
// (why set). false with why if the archive can't be read.
bool rarWalk(const std::string& path, std::string& why,
             const std::function<int(const std::string&, struct archive_entry*, struct archive*)>& visit) {
  auto f = std::make_unique<RarFile>();
  f->io = SDL_IOFromFile(path.c_str(), "rb");
  if (f->io == nullptr) {
    why = portTr("The archive couldn't be opened.");
    return false;
  }
  f->size = SDL_GetIOSize(f->io);
  struct archive* a = archive_read_new();
  archive_read_support_format_rar(a);
  archive_read_support_format_rar5(a);
  archive_read_set_read_callback(a, rarRead);
  archive_read_set_skip_callback(a, rarSkip);
  archive_read_set_seek_callback(a, rarSeek);
  archive_read_set_callback_data(a, f.get());
  bool ok = archive_read_open1(a) == ARCHIVE_OK;
  if (!ok) {
    why = portTr("This archive is damaged.");
  }
  while (ok) {
    struct archive_entry* e = nullptr;
    const int r = archive_read_next_header(a, &e);
    if (r == ARCHIVE_EOF) {
      break;
    }
    if (r < ARCHIVE_WARN) {
      std::printf("[mods] rar %s: %s\n", path.c_str(), archive_error_string(a));
      why = portTr("This archive is damaged.");
      ok = false;
      break;
    }
    const char* utf8 = archive_entry_pathname_utf8(e);
    const char* raw = utf8 != nullptr ? utf8 : archive_entry_pathname(e);
    std::string name = raw != nullptr ? raw : "";
    std::replace(name.begin(), name.end(), '\\', '/');
    while (!name.empty() && name.back() == '/') {
      name.pop_back();
    }
    const int v = visit(name, e, a);
    if (v <= 0) {
      ok = v == 0;
      break;
    }
  }
  const std::string damaged = portTr("This archive is damaged.");
  if (f->cutShort || (!ok && f->atEnd && why == damaged)) {
    why = portTr("This archive ends too soon: it's incomplete.");
    ok = false;
  }
  archive_read_free(a);
  SDL_CloseIO(f->io);
  return ok;
}

bool rarList(const std::string& path, std::vector<std::pair<std::string, uint64_t>>& files, std::string& why) {
  return rarWalk(path, why, [&files](const std::string& name, struct archive_entry* e, struct archive* a) {
    if (archive_entry_filetype(e) == AE_IFREG && safePath(name)) {
      files.emplace_back(name, static_cast<uint64_t>(archive_entry_size(e)));
    }
    archive_read_data_skip(a);
    return 1;
  });
}

// One entry's data, chunk by chunk (sink(bytes, n) false stops). -1 failed (why set).
int rarData(struct archive* a, struct archive_entry* e, std::string& why,
            const std::function<bool(const uint8_t*, size_t)>& sink) {
  if (archive_entry_is_encrypted(e)) {
    why = portTr("This kind of archive isn't read: unpack it, then add the folder.");
    return -1;
  }
  uint8_t chunk[64 * 1024];
  for (;;) {
    const la_ssize_t n = archive_read_data(a, chunk, sizeof(chunk));
    if (n == 0) {
      return 1;
    }
    if (n < 0) {
      std::printf("[mods] rar: %s\n", archive_error_string(a));
      why = portTr("This archive is damaged.");
      return -1;
    }
    if (!sink(chunk, static_cast<size_t>(n))) {
      return -1;
    }
  }
}

bool rarReadFile(const std::string& path, const std::string& want, std::vector<uint8_t>& out, std::string& why) {
  bool found = false;
  const bool ok = rarWalk(path, why, [&](const std::string& name, struct archive_entry* e, struct archive* a) {
    if (name != want || archive_entry_filetype(e) != AE_IFREG) {
      archive_read_data_skip(a);
      return 1;
    }
    found = true;
    out.clear();
    return rarData(a, e, why, [&out](const uint8_t* p, size_t n) {
      out.insert(out.end(), p, p + n);
      return true;
    }) < 0 ? -1 : 0;
  });
  if (ok && !found) {
    why = portTr("This archive is damaged.");
    return false;
  }
  return ok;
}

bool rarExtract(const std::string& path, const std::string& out, const std::function<bool(uint64_t)>& step,
                std::string& why) {
  SDL_CreateDirectory(out.c_str());
  uint64_t done = 0;
  return rarWalk(path, why, [&](const std::string& name, struct archive_entry* e, struct archive* a) {
    if (!safePath(name)) {
      archive_read_data_skip(a);
      return 1;
    }
    const std::string to = out + "/" + name;
    if (archive_entry_filetype(e) == AE_IFDIR) {
      SDL_CreateDirectory(to.c_str());
      return 1;
    }
    if (archive_entry_filetype(e) != AE_IFREG) {
      archive_read_data_skip(a); // (links and the like: left out)
      return 1;
    }
    const size_t cut = to.find_last_of('/');
    SDL_CreateDirectory(to.substr(0, cut).c_str());
    SDL_IOStream* file = SDL_IOFromFile(to.c_str(), "wb");
    if (file == nullptr) {
      why = portTr("The unpacked files couldn't be written (is the storage full?).");
      return -1;
    }
    const int r = rarData(a, e, why, [&](const uint8_t* p, size_t n) {
      if (SDL_WriteIO(file, p, n) != n) {
        why = portTr("The unpacked files couldn't be written (is the storage full?).");
        return false;
      }
      done += n;
      if (step && !step(done)) {
        why = portTr("Cancelled.");
        return false;
      }
      return true;
    });
    const bool closed = SDL_CloseIO(file);
    if (r < 0) {
      return -1;
    }
    if (!closed) {
      why = portTr("The unpacked files couldn't be written (is the storage full?).");
      return -1;
    }
    return 1;
  });
}
#endif

} // namespace

bool archiveName(const std::string& name) {
#if PORT_RAR
  if (endsWith(name, ".rar")) {
    return true;
  }
#endif
  return endsWith(name, ".7z");
}

bool list(const std::string& path, std::vector<std::pair<std::string, uint64_t>>& files, std::string& why) {
#if PORT_RAR
  if (endsWith(path, ".rar")) {
    return rarList(path, files, why);
  }
#endif
  if (endsWith(path, ".7z")) {
    Archive a;
    if (!open7z(path, a, why)) {
      return false;
    }
    for (const Entry& e : a.entries) {
      if (!e.dir && safePath(e.name)) {
        files.emplace_back(e.name, e.size);
      }
    }
    return true;
  }
  why = portTr("This kind of archive isn't read: unpack it, then add the folder.");
  return false;
}

bool readFile(const std::string& path, const std::string& name, std::vector<uint8_t>& out, std::string& why) {
#if PORT_RAR
  if (endsWith(path, ".rar")) {
    return rarReadFile(path, name, out, why);
  }
#endif
  if (!endsWith(path, ".7z")) {
    why = portTr("This kind of archive isn't read: unpack it, then add the folder.");
    return false;
  }
  Archive a;
  if (!open7z(path, a, why)) {
    return false;
  }
  // the folder holding it, and where in that folder's unpacked data it starts: only that folder is unpacked
  size_t entry = 0;
  for (size_t f = 0; f < a.streams.folders.size(); f++) {
    uint64_t at = 0;
    for (uint64_t k = 0; k < a.streams.subCount[f]; k++) {
      while (entry < a.entries.size() && !a.entries[entry].hasStream) {
        entry++;
      }
      if (entry >= a.entries.size()) {
        why = portTr("This archive is damaged.");
        return false;
      }
      const Entry& e = a.entries[entry++];
      if (e.name == name) {
        std::vector<uint8_t> data;
        if (unpackFolder(a.io, a.streams, f, data, why) <= 0 || e.size > data.size() || at > data.size() - e.size) {
          if (why.empty()) {
            why = portTr("This archive is damaged.");
          }
          return false;
        }
        out.assign(data.begin() + static_cast<ptrdiff_t>(at), data.begin() + static_cast<ptrdiff_t>(at + e.size));
        return true;
      }
      at += e.size;
    }
  }
  for (const Entry& e : a.entries) {
    if (e.name == name && !e.hasStream && !e.dir) {
      out.clear(); // an empty file
      return true;
    }
  }
  why = portTr("This archive is damaged.");
  return false;
}

bool extract(const std::string& path, const std::string& out, const std::function<bool(uint64_t)>& step,
             std::string& why) {
#if PORT_RAR
  if (endsWith(path, ".rar")) {
    return rarExtract(path, out, step, why);
  }
#endif
  if (endsWith(path, ".7z")) {
    return extract7z(path, out, step, why);
  }
  why = portTr("This kind of archive isn't read: unpack it, then add the folder.");
  return false;
}

} // namespace modarc
