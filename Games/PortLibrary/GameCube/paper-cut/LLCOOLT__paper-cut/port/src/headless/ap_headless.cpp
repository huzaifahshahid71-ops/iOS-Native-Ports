// The headless build's side of what Archipelago's client (ttyd_ap_headless, CMakeLists.txt) asks of Aurora's
// code: no mods (TTYD AP mod or any other), no save files' own runs, no modes running, the English texts, and a
// seed file's zip read where its files are stored (a test's seed, tests/port/ap_test_seed.py; Python's zip
// stores by default). Headless is for tests: a deflated seed (a real server's) says so and isn't read.
#include "port/mode_leave.h"
#include "port/mods.h"
#include "port/pause_forms.h"
#include "port/save_files.h"
#include "port/tr.h"

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

// the low memory the TTYD AP mod's words live in (sdk_aurora.c on Aurora): only the mod reads them
extern "C" uint32_t portGcLowMem[0x5000 / 4];
uint32_t portGcLowMem[0x5000 / 4];

extern "C" {

int portModsCount(void) {
  return 0;
}

const PortModInfo* portModsGet(int index) {
  (void)index;
  return nullptr;
}

const char* portModsCharacterOwner(const char* name) {
  (void)name;
  return nullptr;
}

void portSaveFilesRunBoot(void) {
}

const char* portSaveFilesRunApSeed(void) {
  return nullptr;
}

const char* portModeLeaveLabel(void) {
  return nullptr;
}

const char* portTrf(const char* english, ...) {
  static char sOut[4][1024];
  static int sAt;
  char* out = sOut[sAt++ & 3];
  va_list ap;
  va_start(ap, english);
  std::vsnprintf(out, sizeof(sOut[0]), portTr(english), ap);
  va_end(ap);
  return out;
}

void portPauseWrapCols(const char* text, char* out, size_t size, int cols) {
  // words onto lines of at most cols letters
  size_t n = 0;
  int col = 0;
  if (size == 0) return;
  while (*text != '\0' && n + 1 < size) {
    const char* end = text;
    while (*end != '\0' && *end != ' ' && *end != '\n') end++;
    const int len = int(end - text);
    if (col > 0 && cols > 0 && col + 1 + len > cols) {
      out[n++] = '\n';
      col = 0;
    } else if (col > 0 && n + 1 < size) {
      out[n++] = ' ';
      col++;
    }
    for (int i = 0; i < len && n + 1 < size; i++) out[n++] = text[i];
    col += len;
    text = end;
    if (*text == '\n') {
      if (n + 1 < size) out[n++] = '\n';
      col = 0;
      text++;
    } else if (*text == ' ') {
      text++;
    }
  }
  out[n] = '\0';
}

} // extern "C"

namespace {

uint32_t le32(const uint8_t* p) {
  return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24;
}
uint16_t le16(const uint8_t* p) {
  return uint16_t(p[0] | p[1] << 8);
}

bool readAll(const std::string& path, std::vector<uint8_t>& out) {
  FILE* f = std::fopen(path.c_str(), "rb");
  if (f == nullptr) return false;
  std::fseek(f, 0, SEEK_END);
  const long n = std::ftell(f);
  std::fseek(f, 0, SEEK_SET);
  out.resize(n > 0 ? size_t(n) : 0);
  const bool ok = n <= 0 || std::fread(out.data(), 1, out.size(), f) == out.size();
  std::fclose(f);
  return ok;
}

// each member of the zip's central directory: its name, method, sizes and local header's place
template <class F> bool eachMember(const std::vector<uint8_t>& z, F f) {
  if (z.size() < 22) return false;
  size_t e = z.size() - 22;
  while (e > 0 && le32(&z[e]) != 0x06054b50u) e--;
  if (le32(&z[e]) != 0x06054b50u) return false;
  const uint16_t count = le16(&z[e + 10]);
  size_t p = le32(&z[e + 16]);
  for (int i = 0; i < count; i++) {
    if (p + 46 > z.size() || le32(&z[p]) != 0x02014b50u) return false;
    const uint16_t method = le16(&z[p + 10]);
    const uint32_t csize = le32(&z[p + 20]), usize = le32(&z[p + 24]);
    const uint16_t nlen = le16(&z[p + 28]), xlen = le16(&z[p + 30]), clen = le16(&z[p + 32]);
    const uint32_t local = le32(&z[p + 42]);
    if (p + 46 + nlen > z.size()) return false;
    const std::string name(reinterpret_cast<const char*>(&z[p + 46]), nlen);
    if (!f(name, method, csize, usize, local)) return true;
    p += 46 + nlen + xlen + clen;
  }
  return true;
}

} // namespace

bool portModsReadZip(const std::string& zip, const std::string& member, std::vector<uint8_t>& out) {
  std::vector<uint8_t> z;
  bool found = false;
  if (!readAll(zip, z)) return false;
  eachMember(z, [&](const std::string& name, uint16_t method, uint32_t csize, uint32_t usize, uint32_t local) {
    if (name != member) return true;
    if (method != 0 || csize != usize) {
      std::printf("archipelago: %s's %s is compressed; the headless build reads stored zips only\n", zip.c_str(),
                  member.c_str());
      std::fflush(stdout);
      return false;
    }
    if (size_t(local) + 30 > z.size() || le32(&z[local]) != 0x04034b50u) return false;
    const size_t data = size_t(local) + 30 + le16(&z[local + 26]) + le16(&z[local + 28]);
    if (data + usize > z.size()) return false;
    out.assign(z.begin() + std::ptrdiff_t(data), z.begin() + std::ptrdiff_t(data + usize));
    found = true;
    return false;
  });
  return found;
}

bool portModsZipList(const std::string& zip, std::vector<std::pair<std::string, uint32_t>>& out, std::string& why) {
  std::vector<uint8_t> z;
  if (!readAll(zip, z)) {
    why = "can't be read";
    return false;
  }
  out.clear();
  if (!eachMember(z, [&](const std::string& name, uint16_t, uint32_t, uint32_t usize, uint32_t) {
        out.emplace_back(name, usize);
        return true;
      })) {
    why = "not a zip";
    return false;
  }
  return true;
}
