// A code mod's import (port/include/port/code_import.h; docs/MODDING.md, "Code mods"). A disc mod made for the
// GameCube changes main.dol and the RELs, which Paper Cut never runs: it runs its own build of the decomp. But most
// of what such a mod changes is data (enemies' stats, items, shops, battle setups, scripts' numbers), and Paper
// Cut's build has the same tables, from the same source. So each byte the mod changes is compared with the
// player's own disc, put in the decomp's symbol it falls in (config/<version>/symbols.txt, generated into
// codemod_syms_gen.c), and:
//   data   a symbol whose type the patches' reflection knows (port/mods/reflect.spec) becomes patch lines, the
//          field by name and its value from the modded file ("hei/unit_kuriboo::unit_kuriboo.maxHp = 7"), applied
//          onto Paper Cut's own copy at load (port/mods/mods.cpp; a REL's copy too, through its fresh-data
//          snapshot). Pointers are relocation-aware: a REL's pointer is its relocation, and a changed one is only
//          taken where it points at new text for a text field; anything else pointing elsewhere is listed.
//   code   a known instruction tweak (an immediate the C code reads as a code knob, port/include/port/code_knobs.h)
//          becomes a patch line on portCodeKnobs; every other changed function is listed by name. No GameCube
//          code ever runs.
// Run on the player's device, on the player's own disc and mod; nothing of either is kept but the values.
#include "port/code_import.h"
#include "port/reflect.h"

#include "../archipelago/game_names.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <set>
#include <unordered_map>

namespace {

uint32_t be32(const uint8_t* p) {
  return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
}
uint16_t be16(const uint8_t* p) {
  return uint16_t(p[0] << 8 | p[1]);
}

// ---- the maps ------------------------------------------------------------------------------------------------

const PortCmModule* findModule(const std::string& name) {
  for (int i = 0; i < portCmModuleCount; i++) {
    if (name == portCmModules[i].name) {
      return &portCmModules[i];
    }
  }
  return nullptr;
}

bool codeSection(const PortCmModule& m, int section) {
  return section > 0 && section < 32 && (m.codeSections >> section & 1) != 0;
}

// the range (and so the section and source file) holding at; for main.dol by address alone (section 0)
const PortCmRange* rangeAt(const PortCmModule& m, int section, uint32_t at) {
  for (int i = 0; i < m.rangeCount; i++) {
    const PortCmRange& r = m.ranges[i];
    if ((section == 0 || r.section == section) && at >= r.start && at < r.end) {
      return &r;
    }
  }
  return nullptr;
}

// the symbol holding at in section (sorted by section, start)
const PortCmSym* symAt(const PortCmModule& m, int section, uint32_t at) {
  const PortCmSym* begin = m.syms;
  const PortCmSym* end = m.syms + m.symCount;
  const PortCmSym* it = std::upper_bound(begin, end, std::make_pair(section, at),
                                         [](const std::pair<int, uint32_t>& k, const PortCmSym& s) {
                                           return k.first != s.section ? k.first < s.section : k.second < s.start;
                                         });
  while (it != begin) {
    --it;
    if (it->section != section) {
      return nullptr;
    }
    if (at - it->start < it->size) {
      return it;
    }
    if (it->kind == PORT_CM_FUNCTION || at >= it->start + it->size) {
      return nullptr; // (data may nest: a struct's symbol over its arrays; functions don't)
    }
  }
  return nullptr;
}

std::string stemOf(const std::string& tu) {
  const size_t slash = tu.find_last_of('/');
  std::string s = slash == std::string::npos ? tu : tu.substr(slash + 1);
  if (s.size() > 2 && s.compare(s.size() - 2, 2, ".c") == 0) {
    s.resize(s.size() - 2);
  }
  return s;
}

const char* tuOf(const PortCmModule& m, unsigned tu) {
  return tu < unsigned(m.tuCount) ? m.tus[tu] : "?";
}

// a patch's name for a data symbol: main.dol's globals by their own name, its statics "file::name", a REL's
// "area/file::name"
std::string targetName(const PortCmModule& m, const PortCmSym& s) {
  const std::string stem = stemOf(tuOf(m, s.tu));
  if (std::strcmp(m.name, "dol") == 0) {
    return s.isStatic ? stem + "::" + s.name : std::string(s.name);
  }
  return std::string(m.name) + "/" + stem + "::" + s.name;
}

// ---- types ---------------------------------------------------------------------------------------------------

struct TypeInfo {
  int kind = PORT_REFL_OPAQUE;
  const PortReflStruct* st = nullptr;
  uint32_t gcElem = 0;
  size_t pcElem = 0;
};

bool typeOf(const char* name, TypeInfo& t) {
  if (name == nullptr) {
    return false;
  }
  struct Scalar {
    const char* name;
    int kind;
    uint32_t gc;
    size_t pc;
  };
  static const Scalar kScalars[] = {
      {"EvtWord", PORT_REFL_SIGNED, 4, sizeof(intptr_t)}, // (PC: script words hold pointers)
      {"s32", PORT_REFL_SIGNED, 4, 4},   {"int", PORT_REFL_SIGNED, 4, sizeof(int)},
      {"BOOL", PORT_REFL_SIGNED, 4, 4},  {"u32", PORT_REFL_UNSIGNED, 4, 4},
      {"s16", PORT_REFL_SIGNED, 2, 2},   {"short", PORT_REFL_SIGNED, 2, 2},
      {"u16", PORT_REFL_UNSIGNED, 2, 2}, {"s8", PORT_REFL_SIGNED, 1, 1},
      {"u8", PORT_REFL_UNSIGNED, 1, 1},  {"char", PORT_REFL_UNSIGNED, 1, 1},
      {"f32", PORT_REFL_FLOAT, 4, 4},    {"float", PORT_REFL_FLOAT, 4, 4},
      {"f64", PORT_REFL_FLOAT, 8, 8},    {"double", PORT_REFL_FLOAT, 8, 8},
      {"char*", PORT_REFL_STRING, 4, sizeof(char*)},
  };
  for (const Scalar& s : kScalars) {
    if (std::strcmp(name, s.name) == 0) {
      t = TypeInfo{s.kind, nullptr, s.gc, s.pc};
      return true;
    }
  }
  for (int i = 0; i < portReflTypeCount; i++) {
    if (std::strcmp(name, portReflTypes[i].name) == 0 && portReflTypes[i].type->gcSize != 0) {
      t = TypeInfo{PORT_REFL_STRUCT, portReflTypes[i].type, portReflTypes[i].type->gcSize,
                   portReflTypes[i].type->size};
      return true;
    }
  }
  return false;
}

// one field (or element) of a data symbol, from the start of one element: its path, kind and size on the disc;
// false in padding or a field the disc hasn't
bool leafAt(const PortReflStruct* t, uint32_t off, std::string& path, int& kind, uint32_t& size, uint32_t& start) {
  for (int f = 0; t != nullptr && f < t->fieldCount; f++) {
    const PortReflField& field = t->fields[f];
    if (field.gcOffset == PORT_REFL_NOT_ON_DISC || field.gcSize == 0 || off < field.gcOffset ||
        off - field.gcOffset >= uint64_t(field.gcSize) * uint32_t(field.count)) {
      continue;
    }
    const uint32_t j = (off - field.gcOffset) / field.gcSize;
    path += std::string(".") + field.name;
    if (field.count > 1) {
      path += "[" + std::to_string(j) + "]";
    }
    const uint32_t base = field.gcOffset + j * field.gcSize;
    if (field.kind == PORT_REFL_STRUCT && field.type != nullptr && field.type->gcSize != 0) {
      uint32_t inner = 0;
      if (!leafAt(field.type, off - base, path, kind, size, inner)) {
        return false;
      }
      start = base + inner;
      return true;
    }
    kind = field.kind;
    size = field.gcSize;
    start = base;
    return true;
  }
  return false;
}

std::string quoted(const std::string& s) {
  std::string out = "\"";
  for (char c : s) {
    if (c == '"' || c == '\\') {
      out += '\\';
      out += c;
    } else if (c == '\n') {
      out += "\\n";
    } else {
      out += c;
    }
  }
  return out + "\"";
}

// a number of a leaf's kind from its big-endian bytes; "" when a patch can't hold it
std::string numberText(int kind, const uint8_t* b, uint32_t size) {
  if (size == 0 || size > 8) {
    return "";
  }
  uint64_t u = 0;
  for (uint32_t k = 0; k < size; k++) {
    u = u << 8 | b[k];
  }
  char num[64] = "";
  if (kind == PORT_REFL_UNSIGNED) {
    std::snprintf(num, sizeof(num), "%llu", static_cast<unsigned long long>(u));
  } else if (kind == PORT_REFL_SIGNED) {
    const int bits = int(size * 8);
    const long long v = bits >= 64 ? static_cast<long long>(u) : static_cast<long long>(u << (64 - bits)) >> (64 - bits);
    std::snprintf(num, sizeof(num), "%lld", v);
  } else if (kind == PORT_REFL_FLOAT && size == 4) {
    const uint32_t w = uint32_t(u);
    float f;
    std::memcpy(&f, &w, sizeof(f));
    std::snprintf(num, sizeof(num), "%.9g", double(f));
  } else if (kind == PORT_REFL_FLOAT && size == 8) {
    double d;
    std::memcpy(&d, &u, sizeof(d));
    std::snprintf(num, sizeof(num), "%.17g", d);
  }
  const std::string s = num;
  return s.find_first_of("ni") != std::string::npos ? "" : s; // (inf, nan: a patch refuses them)
}

// plain text (a message tag, a sound's name) of at most 4096 bytes, NUL-ended
bool plainText(const uint8_t* p, size_t left, std::string& out, uint32_t* length) {
  out.clear();
  for (size_t k = 0; k < left && k < 4096; k++) {
    const uint8_t c = p[k];
    if (c == 0) {
      *length = uint32_t(k + 1);
      return true;
    }
    if ((c < 0x20 || c > 0x7E) && c != '\n') {
      return false;
    }
    out += char(c);
  }
  return false;
}

// ---- the files -------------------------------------------------------------------------------------------------

struct Dol {
  const std::vector<uint8_t>* bytes = nullptr;
  uint32_t offset[18] = {}, address[18] = {}, size[18] = {};
  bool parse(const std::vector<uint8_t>& b) {
    bytes = &b;
    if (b.size() < 0x100) {
      return false;
    }
    bool any = false;
    for (int i = 0; i < 18; i++) {
      offset[i] = be32(&b[i * 4]);
      address[i] = be32(&b[0x48 + i * 4]);
      size[i] = be32(&b[0x90 + i * 4]);
      if (size[i] == 0) {
        continue;
      }
      if (uint64_t(offset[i]) + size[i] > b.size() || uint64_t(address[i]) + size[i] > 0x100000000ull) {
        return false;
      }
      any = true;
    }
    return any;
  }
  int at(uint32_t a) const {
    for (int i = 0; i < 18; i++) {
      if (size[i] != 0 && a >= address[i] && a - address[i] < size[i]) {
        return (*bytes)[offset[i] + (a - address[i])];
      }
    }
    return -1;
  }
  bool read(uint32_t a, uint8_t* out, uint32_t n) const {
    for (uint32_t k = 0; k < n; k++) {
      const int v = at(a + k);
      if (v < 0) {
        return false;
      }
      out[k] = uint8_t(v);
    }
    return true;
  }
  // a writable copy's byte (patches by address); false outside the DOL's sections
  static bool poke(std::vector<uint8_t>& b, const Dol& d, uint32_t a, uint8_t v) {
    for (int i = 0; i < 18; i++) {
      if (d.size[i] != 0 && a >= d.address[i] && a - d.address[i] < d.size[i]) {
        b[d.offset[i] + (a - d.address[i])] = v;
        return true;
      }
    }
    return false;
  }
};

struct Reloc {
  uint8_t type = 0, section = 0;
  uint32_t module = 0, addend = 0;
  bool operator==(const Reloc& o) const {
    return type == o.type && section == o.section && module == o.module && addend == o.addend;
  }
};

struct Rel {
  const std::vector<uint8_t>* bytes = nullptr;
  uint32_t id = 0;
  struct Section {
    uint32_t offset = 0, size = 0;
    bool exec = false;
  };
  std::vector<Section> sections;
  std::map<std::pair<int, uint32_t>, Reloc> relocs; // by (section, offset)
  bool parse(const std::vector<uint8_t>& b) {
    bytes = &b;
    if (b.size() < 0x40) {
      return false;
    }
    id = be32(&b[0]);
    const uint32_t n = be32(&b[0x0C]), at = be32(&b[0x10]);
    if (n > 64 || uint64_t(at) + n * 8 > b.size()) {
      return false;
    }
    sections.resize(n);
    for (uint32_t i = 0; i < n; i++) {
      const uint32_t off = be32(&b[at + i * 8]), size = be32(&b[at + i * 8 + 4]);
      sections[i].exec = (off & 1) != 0;
      sections[i].offset = off & ~3u;
      sections[i].size = size;
      if (sections[i].offset != 0 && uint64_t(sections[i].offset) + size > b.size()) {
        return false;
      }
    }
    const uint32_t imp = be32(&b[0x28]), impSize = be32(&b[0x2C]);
    if (uint64_t(imp) + impSize > b.size()) {
      return false;
    }
    for (uint32_t k = 0; k + 8 <= impSize; k += 8) {
      const uint32_t module = be32(&b[imp + k]);
      uint32_t p = be32(&b[imp + k + 4]);
      int section = -1;
      uint32_t offset = 0;
      while (uint64_t(p) + 8 <= b.size()) {
        const uint16_t delta = be16(&b[p]);
        const uint8_t type = b[p + 2], tsec = b[p + 3];
        const uint32_t addend = be32(&b[p + 4]);
        p += 8;
        offset += delta;
        if (type == 203) { // R_DOLPHIN_END
          break;
        }
        if (type == 202) { // R_DOLPHIN_SECTION
          section = tsec;
          offset = 0;
          continue;
        }
        if (type == 201) { // R_DOLPHIN_NOP
          continue;
        }
        relocs[{section, offset}] = Reloc{type, tsec, module, addend};
      }
    }
    return true;
  }
  const uint8_t* data(int i) const {
    return i >= 0 && size_t(i) < sections.size() && sections[i].offset != 0 ? bytes->data() + sections[i].offset
                                                                             : nullptr;
  }
  uint32_t size(int i) const {
    return i >= 0 && size_t(i) < sections.size() ? sections[i].size : 0;
  }
};

// ---- the code knobs ----------------------------------------------------------------------------------------------

// Where each knob is in main.dol: in function, the "lha rD, disp(rX); addi rT, rD, value; sth rT, disp(rX)" of a
// field changed by a constant (each such addi in it; MWCC unrolls loops, so there may be two).
struct KnobSite {
  const char* function;
  uint16_t disp;
  int16_t value;
  const char* knob;
  const char* what; // English, for the log and not_imported.txt
};
const KnobSite kKnobs[] = {
    {"pouchReviseMarioParam", 0x72, 5, "hpPlusHp", "the max HP each HP Plus gives"},
    {"pouchReviseMarioParam", 0x76, 5, "fpPlusFp", "the max FP each FP Plus gives"},
    {"btlseqEnd", 0x8E, 5, "levelUpHp", "the HP a level-up's HP choice gives"},
    {"btlseqEnd", 0x90, 5, "levelUpFp", "the FP a level-up's FP choice gives"},
    {"btlseqEnd", 0x94, 3, "levelUpBp", "the BP a level-up's BP choice gives"},
};

// the knob an instruction is (old: the release's words around it), or nullptr
const KnobSite* knobAt(const char* function, uint32_t before, uint32_t old, uint32_t after) {
  for (const KnobSite& k : kKnobs) {
    if (std::strcmp(function, k.function) != 0) {
      continue;
    }
    const uint32_t rD = old >> 16 & 31, rT = old >> 21 & 31;
    const bool load = before >> 26 == 42 && (before >> 21 & 31) == rD && (before & 0xFFFF) == k.disp; // lha
    const bool store = after >> 26 == 44 && (after >> 21 & 31) == rT && (after & 0xFFFF) == k.disp &&  // sth
                       (after >> 16 & 31) == (before >> 16 & 31);
    if (old >> 26 == 14 && int16_t(old & 0xFFFF) == k.value && load && store) {
      return &k;
    }
  }
  return nullptr;
}

// ---- the import ------------------------------------------------------------------------------------------------

struct Leaf {
  std::string path;
  std::string value; // "" when it can't be a patch
  std::string why;   // then: why
};

struct Import {
  PortCodeImport out;
  std::map<std::string, Leaf> leaves;                     // by target path
  std::map<std::string, std::set<std::string>> functions; // changed and not applied: "dol" or area -> "f (file.c)"
  std::map<std::string, std::set<std::string>> otherData; // data not mapped: module -> "name (file.c)" / "file.c"
  std::map<std::string, int> knobs;                       // knob -> value
  std::map<std::string, std::string> knobWhat;
  std::vector<std::string> notes; // whole-file problems (a rebuilt REL...), in plain words
  uint64_t outside = 0;
  int bytes = 0, dataBytes = 0, codeBytes = 0;
};

// One changed data word or byte range of a typed symbol: its leaf found and valued (read from the modded bytes,
// big-endian, the leaf's GameCube size). readMod(at, out, n): the modded file's bytes by the module's address.
template <typename ReadFn, typename TextFn, typename PtrFn>
void dataChange(Import& im, const PortCmModule& m, const PortCmSym& s, uint32_t at, ReadFn&& readMod,
                TextFn&& textAt, PtrFn&& pointerAt, std::set<std::pair<const PortCmSym*, uint32_t>>& done) {
  TypeInfo t;
  const std::string where = std::string(s.name) + " (" + tuOf(m, s.tu) + ")";
  if (!typeOf(s.type, t) || t.gcElem == 0 || s.size % t.gcElem != 0) {
    im.otherData[m.name].insert(where);
    return;
  }
  const uint32_t count = s.size / t.gcElem;
  const uint32_t i = (at - s.start) / t.gcElem;
  const uint32_t base = s.start + i * t.gcElem;
  std::string path = targetName(m, s) + (count > 1 ? "[" + std::to_string(i) + "]" : "");
  int kind = t.kind;
  uint32_t size = t.gcElem, start = 0;
  if (t.kind == PORT_REFL_STRUCT && !leafAt(t.st, at - base, path, kind, size, start)) {
    return; // (padding: nothing the game reads)
  }
  if (!done.insert({&s, base + start}).second) {
    return;
  }
  Leaf leaf;
  leaf.path = path;
  const uint32_t leafAt = base + start;
  uint8_t b[8] = {};
  if (kind == PORT_REFL_STRING) {
    std::string text;
    if (textAt(leafAt, text)) {
      leaf.value = quoted(text);
    } else {
      leaf.why = "points at something other than new text";
    }
  } else if (kind == PORT_REFL_POINTER || kind == PORT_REFL_OPAQUE || kind == PORT_REFL_STRUCT) {
    leaf.why = kind == PORT_REFL_POINTER ? "points at other data" : "isn't a number or text";
  } else if (pointerAt(leafAt, size)) {
    leaf.why = "points at other data";
  } else if (size > 8 || !readMod(leafAt, b, size)) {
    leaf.why = "isn't a number or text";
  } else {
    leaf.value = numberText(kind, b, size);
    if (leaf.value.empty()) {
      leaf.why = "isn't a number a patch can hold";
    }
  }
  im.leaves[path] = leaf;
}

void importDol(Import& im, const std::vector<uint8_t>& release, const std::vector<uint8_t>& modded) {
  const PortCmModule* m = findModule("dol");
  Dol clean, mod;
  if (m == nullptr || !clean.parse(release) || !mod.parse(modded)) {
    im.notes.push_back("main.dol couldn't be read as the game's code, so nothing in it is applied.");
    im.out.left++;
    return;
  }
  std::vector<uint32_t> changed;
  for (int i = 0; i < 18; i++) {
    for (uint32_t k = 0; k < mod.size[i]; k++) {
      const uint32_t a = mod.address[i] + k;
      if (clean.at(a) != modded[mod.offset[i] + k]) {
        changed.push_back(a);
      }
    }
  }
  std::sort(changed.begin(), changed.end());
  changed.erase(std::unique(changed.begin(), changed.end()), changed.end());
  const auto readMod = [&mod](uint32_t a, uint8_t* out, uint32_t n) { return mod.read(a, out, n); };
  const auto isAddress = [](uint32_t v) { return v >= 0x80000000u && v < 0x81800000u; };
  // a text field: its pointer (or the text it points at) changed; the modded text, if plain
  const auto textAt = [&mod](uint32_t at, std::string& text) {
    uint8_t p[4];
    if (!mod.read(at, p, 4) || be32(p) == 0) {
      return false;
    }
    std::vector<uint8_t> buf;
    for (uint32_t k = 0; k < 4096; k++) {
      const int c = mod.at(be32(p) + k);
      if (c < 0) {
        return false;
      }
      buf.push_back(uint8_t(c));
      if (c == 0) {
        break;
      }
    }
    uint32_t length = 0;
    return plainText(buf.data(), buf.size(), text, &length);
  };
  // main.dol has no relocations: a number field that is, or becomes, an address in RAM holds a pointer
  const auto pointerAt = [&](uint32_t at, uint32_t size) {
    uint8_t o[4], n[4];
    return size == 4 && clean.read(at, o, 4) && mod.read(at, n, 4) && (isAddress(be32(o)) || isAddress(be32(n)));
  };
  std::set<std::pair<const PortCmSym*, uint32_t>> done;
  // the text a text field newly points at, or that changed in place under one: those bytes are the field's
  std::set<uint32_t> textBytes;
  for (size_t c = 0; c < changed.size(); c++) {
    const uint32_t a = changed[c];
    im.bytes++;
    const PortCmRange* r = rangeAt(*m, 0, a);
    if (r == nullptr) {
      im.outside++;
      continue;
    }
    const PortCmSym* s = symAt(*m, r->section, a);
    if (codeSection(*m, r->section)) {
      im.codeBytes++;
      const uint32_t w = a & ~3u;
      if (c > 0 && (changed[c - 1] & ~3u) == w) {
        continue; // (one instruction, counted once)
      }
      if (s == nullptr || s->kind != PORT_CM_FUNCTION) {
        im.functions["dol"].insert(std::string("code in ") + tuOf(*m, r->tu));
        continue;
      }
      uint8_t ob[12] = {}, nb[4] = {};
      const bool around = clean.read(w - 4, ob, 12) && mod.read(w, nb, 4);
      const KnobSite* k = around ? knobAt(s->name, be32(ob), be32(ob + 4), be32(ob + 8)) : nullptr;
      const uint32_t nw = be32(nb);
      if (k != nullptr && nw >> 16 == be32(ob + 4) >> 16) {
        im.knobs[k->knob] = int16_t(nw & 0xFFFF);
        im.knobWhat[k->knob] = std::string(k->what) + " (" + s->name + ")";
        continue;
      }
      im.functions["dol"].insert(std::string(s->name) + " (" + tuOf(*m, s->tu) + ")");
      continue;
    }
    im.dataBytes++;
    TypeInfo t;
    if (s == nullptr || s->kind != PORT_CM_DATA || !typeOf(s->type, t)) {
      textBytes.insert(a); // (maybe text a mapped table's text field now points at: else other data, below)
      continue;
    }
    dataChange(im, *m, *s, a, readMod, textAt, pointerAt, done);
  }
  // text changed in place: a text field of a mapped table pointing at it takes it (else it's other data)
  if (!textBytes.empty()) {
    std::set<uint32_t> covered;
    for (int i = 0; i < m->symCount; i++) {
      const PortCmSym& s = m->syms[i];
      TypeInfo t;
      if (s.kind != PORT_CM_DATA || !typeOf(s.type, t) || t.kind != PORT_REFL_STRUCT || t.gcElem == 0) {
        continue;
      }
      // each text field of each element
      struct Walk {
        static void go(const PortReflStruct* st, uint32_t base, std::vector<std::pair<uint32_t, uint32_t>>& out) {
          for (int f = 0; st != nullptr && f < st->fieldCount; f++) {
            const PortReflField& fd = st->fields[f];
            if (fd.gcOffset == PORT_REFL_NOT_ON_DISC || fd.gcSize == 0) {
              continue;
            }
            for (int j = 0; j < fd.count; j++) {
              const uint32_t at = base + fd.gcOffset + uint32_t(j) * fd.gcSize;
              if (fd.kind == PORT_REFL_STRUCT && fd.type != nullptr && fd.type->gcSize != 0) {
                go(fd.type, at, out);
              } else if (fd.kind == PORT_REFL_STRING && fd.gcSize == 4) {
                out.emplace_back(at, 0);
              }
            }
          }
        }
      };
      std::vector<std::pair<uint32_t, uint32_t>> sites;
      for (uint32_t e = 0; e < s.size / t.gcElem; e++) {
        Walk::go(t.st, s.start + e * t.gcElem, sites);
      }
      for (const auto& [at, unused] : sites) {
        uint8_t p[4];
        if (!mod.read(at, p, 4) || be32(p) == 0) {
          continue;
        }
        const uint32_t to = be32(p);
        const auto it = textBytes.lower_bound(to);
        if (it == textBytes.end() || *it >= to + 4096) {
          continue;
        }
        std::string text;
        if (!textAt(at, text) || *it >= to + text.size() + 1) {
          continue;
        }
        dataChange(im, *m, s, at, readMod, textAt, pointerAt, done);
        for (uint32_t k = to; k <= to + text.size(); k++) {
          covered.insert(k);
        }
      }
    }
    for (uint32_t a : textBytes) {
      if (covered.count(a) == 0) {
        const PortCmRange* r = rangeAt(*m, 0, a);
        const PortCmSym* s = r != nullptr ? symAt(*m, r->section, a) : nullptr;
        im.otherData["dol"].insert(s != nullptr ? std::string(s->name) + " (" + tuOf(*m, s->tu) + ")"
                                   : r != nullptr ? tuOf(*m, r->tu) : "?");
      }
    }
  }
}

void importRel(Import& im, const std::string& area, const std::vector<uint8_t>& release,
               const std::vector<uint8_t>& modded) {
  const PortCmModule* m = findModule(area);
  Rel clean, mod;
  if (m == nullptr) {
    im.notes.push_back("rel/" + area + ".rel isn't one of the game's areas, so nothing in it is applied.");
    im.out.left++;
    return;
  }
  if (!clean.parse(release) || !mod.parse(modded)) {
    im.notes.push_back("rel/" + area + ".rel couldn't be read as the game's code, so nothing in it is applied.");
    im.out.left++;
    return;
  }
  // a REL built again (sections of other sizes): its offsets aren't the decomp's, so nothing maps
  bool rebuilt = clean.sections.size() != mod.sections.size();
  for (size_t i = 0; !rebuilt && i < clean.sections.size(); i++) {
    rebuilt = clean.sections[i].size != mod.sections[i].size || (clean.data(int(i)) == nullptr) !=
                                                                   (mod.data(int(i)) == nullptr);
  }
  if (rebuilt) {
    im.notes.push_back("rel/" + area + ".rel is built again from changed code (its parts have other sizes), so "
                       "none of its changes can be matched to the game's own: none of them apply.");
    im.functions[area].insert("the whole area's code and data");
    im.bytes += int(modded.size());
    im.codeBytes += int(modded.size());
    return;
  }
  // the pointer sites of each section (either file's), and which of them the mod changed
  std::map<std::pair<int, uint32_t>, bool> sites;
  for (const auto& [at, r] : clean.relocs) {
    const auto it = mod.relocs.find(at);
    sites[at] = it == mod.relocs.end() || !(it->second == r);
  }
  for (const auto& [at, r] : mod.relocs) {
    if (clean.relocs.count(at) == 0) {
      sites[at] = true;
    }
  }
  // site lookups: the word at (section, w) is a pointer; it changed
  const auto siteAt = [&sites](int section, uint32_t w, bool* changedSite) {
    const auto it = sites.find({section, w});
    if (it == sites.end()) {
      return false;
    }
    *changedSite = it->second;
    return true;
  };
  for (int sec = 0; sec < int(mod.sections.size()); sec++) {
    const uint8_t* o = clean.data(sec);
    const uint8_t* n = mod.data(sec);
    const uint32_t size = mod.size(sec);
    if (o == nullptr || n == nullptr) {
      continue;
    }
    const bool code = codeSection(*m, sec) || mod.sections[sec].exec;
    const auto readMod = [n, size](uint32_t a, uint8_t* out, uint32_t k) {
      if (uint64_t(a) + k > size) {
        return false;
      }
      std::memcpy(out, n + a, k);
      return true;
    };
    // a text field's pointer that the mod changed: taken when it points at plain text in the mod's own REL
    const auto textAt = [&](uint32_t at, std::string& text) {
      const auto it = mod.relocs.find({sec, at});
      if (it == mod.relocs.end() || it->second.type != 1 || it->second.module != mod.id) {
        return false;
      }
      const uint8_t* t = mod.data(it->second.section);
      const uint32_t tsize = mod.size(it->second.section);
      uint32_t length = 0;
      return t != nullptr && it->second.addend < tsize &&
             plainText(t + it->second.addend, tsize - it->second.addend, text, &length);
    };
    const auto pointerAt = [&](uint32_t at, uint32_t n4) {
      bool changedSite = false;
      return n4 == 4 && siteAt(sec, at, &changedSite);
    };
    std::set<std::pair<const PortCmSym*, uint32_t>> done;
    std::set<uint32_t> words;
    for (uint32_t k = 0; k < size; k++) {
      bool changedSite = false;
      const bool site = siteAt(sec, k & ~3u, &changedSite);
      if (o[k] == n[k] && !(site && changedSite && (k & 3) == 0)) {
        continue;
      }
      if (site && !changedSite) {
        continue; // (the loader writes the pointer there: the file's bytes don't count)
      }
      im.bytes++;
      const PortCmSym* s = symAt(*m, sec, k);
      const PortCmRange* r = rangeAt(*m, sec, k);
      if (code) {
        im.codeBytes++;
        if (!words.insert(k & ~3u).second) {
          continue;
        }
        im.functions[area].insert(s != nullptr && s->kind == PORT_CM_FUNCTION
                                      ? std::string(s->name) + " (" + tuOf(*m, s->tu) + ")"
                                      : std::string("code in ") + (r != nullptr ? tuOf(*m, r->tu) : "?"));
        continue;
      }
      im.dataBytes++;
      if (s == nullptr || s->kind != PORT_CM_DATA) {
        im.otherData[area].insert(r != nullptr ? tuOf(*m, r->tu) : "?");
        continue;
      }
      dataChange(im, *m, *s, site ? (k & ~3u) : k, readMod, textAt, pointerAt, done);
    }
  }
}

std::string listed(const std::set<std::string>& names, size_t shown) {
  std::string out;
  size_t i = 0;
  for (const std::string& n : names) {
    if (i == shown) {
      return out + " and " + std::to_string(names.size() - shown) + " more";
    }
    out += (i == 0 ? "" : ", ") + n;
    i++;
  }
  return out;
}

} // namespace

PortCodeImport portCodeImport(const PortCodeImportInput& in) {
  Import im;
  // main.dol: the mod's, with the patches by address on it
  if (!in.dol.empty() && (!in.moddedDol.empty() || !in.writes.empty())) {
    std::vector<uint8_t> modded = in.moddedDol.empty() ? in.dol : in.moddedDol;
    Dol base;
    int outside = 0;
    if (!in.writes.empty() && base.parse(modded)) {
      for (const PortCodeImportInput::Write& w : in.writes) {
        bool ok = true;
        for (size_t k = 0; k < w.bytes.size() && ok; k++) {
          ok = Dol::poke(modded, base, w.address + uint32_t(k), w.bytes[k]);
        }
        outside += ok ? 0 : 1;
      }
    }
    if (outside > 0) {
      im.notes.push_back(std::to_string(outside) +
                         " of its patches by address are outside main.dol (an area's code or data in memory): "
                         "those don't apply.");
      im.out.left += outside;
    }
    importDol(im, in.dol, modded);
  } else if (!in.writes.empty()) {
    im.notes.push_back("Its patches by address need your disc's main.dol to be matched, which couldn't be read: "
                       "none of them apply.");
    im.out.left += int(in.writes.size());
  }
  for (const PortCodeImportInput::Rel& r : in.rels) {
    importRel(im, r.area, r.release, r.modded);
  }
  if (in.otherCodes > 0) {
    im.notes.push_back(std::to_string(in.otherCodes) +
                       " of its code lines aren't plain writes (conditions, or code they add): those don't run.");
    im.out.left += in.otherCodes;
  }

  // the patches
  std::string text;
  std::vector<std::string> cant;
  for (const auto& [path, leaf] : im.leaves) {
    if (leaf.value.empty()) {
      cant.push_back(path + " (it " + leaf.why + ")");
      continue;
    }
    text += path + " = " + leaf.value + "\n";
    im.out.data++;
  }
  std::string knobText;
  for (const auto& [knob, value] : im.knobs) {
    knobText += "portCodeKnobs." + knob + " = " + std::to_string(value) + "  # " + im.knobWhat[knob] + "\n";
    im.out.tweaks++;
  }
  if (!text.empty() || !knobText.empty()) {
    im.out.patches = "# What a code mod changes, imported from it on this device against your disc: the values it\n"
                     "# gives the game's data, and its code tweaks Paper Cut knows (docs/MODDING.md, \"Code mods\").\n";
    if (!text.empty()) {
      im.out.patches += "\n" + text;
    }
    if (!knobText.empty()) {
      im.out.patches += "\n" + knobText;
    }
  }

  // what isn't applied, by name
  std::vector<std::string>& na = im.out.notApplied;
  for (const std::string& n : im.notes) {
    na.push_back(n);
  }
  for (const auto& [module, names] : im.functions) {
    const std::string file = module == "dol" ? "main.dol" : "rel/" + module + ".rel";
    na.push_back("Code changed in " + file + ", which Paper Cut doesn't run (" + std::to_string(names.size()) +
                 (names.size() == 1 ? " function" : " functions") + "):");
    for (const std::string& n : names) {
      na.push_back("  " + n);
    }
    im.out.left += int(names.size());
  }
  if (!cant.empty()) {
    na.push_back("Data fields a patch can't change (" + std::to_string(cant.size()) + "):");
    for (const std::string& c : cant) {
      na.push_back("  " + c);
    }
    im.out.left += int(cant.size());
  }
  for (const auto& [module, names] : im.otherData) {
    const std::string file = module == "dol" ? "main.dol" : "rel/" + module + ".rel";
    na.push_back("Other data changed in " + file + ", of a kind Paper Cut can't match to its own (" +
                 std::to_string(names.size()) + "):");
    for (const std::string& n : names) {
      na.push_back("  " + n);
    }
    im.out.left += int(names.size());
  }
  if (im.outside > 0) {
    na.push_back(std::to_string(im.outside) + " bytes outside the game's own code and data (code or data the mod "
                                              "adds): they don't run.");
    im.out.left++;
  }

  char line[400];
  std::snprintf(line, sizeof(line),
                "[mods] code import: %d bytes changed (%d data, %d code, %llu outside): %d data fields, %d code "
                "tweaks applied; %d not applied",
                im.bytes, im.dataBytes, im.codeBytes, static_cast<unsigned long long>(im.outside), im.out.data,
                im.out.tweaks, im.out.left);
  im.out.log.push_back(line);
  for (const auto& [module, names] : im.functions) {
    im.out.log.push_back("[mods] code import: " + module + " code not applied: " + listed(names, 12));
  }
  for (const auto& [knob, value] : im.knobs) {
    im.out.log.push_back("[mods] code import: knob " + knob + " = " + std::to_string(value));
  }
  for (const std::string& c : cant) {
    im.out.log.push_back("[mods] code import: field not applied: " + c);
  }
  for (const auto& [module, names] : im.otherData) {
    im.out.log.push_back("[mods] code import: " + module + " other data not applied: " + listed(names, 12));
  }
  return im.out;
}

// ---- patches by address ---------------------------------------------------------------------------------------

std::vector<PortCodeImportInput::Write> portCodeImportRiivolution(const std::string& xml) {
  std::vector<PortCodeImportInput::Write> out;
  size_t at = 0;
  while ((at = xml.find("<memory", at)) != std::string::npos) {
    const size_t end = xml.find('>', at);
    if (end == std::string::npos) {
      break;
    }
    const std::string tag = xml.substr(at, end - at);
    at = end;
    const auto attr = [&tag](const char* name) {
      const std::string key = std::string(" ") + name + "=\"";
      size_t p = tag.find(key);
      if (p == std::string::npos) {
        return std::string();
      }
      p += key.size();
      const size_t q = tag.find('"', p);
      return q == std::string::npos ? std::string() : tag.substr(p, q - p);
    };
    const std::string offset = attr("offset"), value = attr("value");
    if (offset.empty() || value.empty() || value.size() % 2 != 0) {
      continue;
    }
    PortCodeImportInput::Write w;
    w.address = uint32_t(std::strtoul(offset.c_str(), nullptr, 16));
    w.from = "Riivolution";
    bool ok = true;
    for (size_t k = 0; k + 1 < value.size() && ok; k += 2) {
      char hex[3] = {value[k], value[k + 1], 0};
      char* e = nullptr;
      const long v = std::strtol(hex, &e, 16);
      ok = e == hex + 2;
      w.bytes.push_back(uint8_t(v));
    }
    if (ok) {
      out.push_back(std::move(w));
    }
  }
  return out;
}

std::vector<PortCodeImportInput::Write> portCodeImportGecko(const std::string& text, int* other) {
  std::vector<PortCodeImportInput::Write> out;
  int others = 0;
  size_t at = 0;
  while (at < text.size()) {
    size_t eol = text.find('\n', at);
    if (eol == std::string::npos) {
      eol = text.size();
    }
    std::string ln = text.substr(at, eol - at);
    at = eol + 1;
    unsigned a = 0, v = 0;
    char tail = 0;
    const char* p = ln.c_str();
    while (*p == ' ' || *p == '\t' || *p == '*') {
      p++;
    }
    if (std::strlen(p) < 17 || std::sscanf(p, "%8x %8x%c", &a, &v, &tail) < 2 || (tail != 0 && tail != '\r' &&
                                                                                    tail != ' ')) {
      continue;
    }
    bool hex = true;
    for (int k = 0; k < 17; k++) {
      hex = hex && (k == 8 ? (p[k] == ' ' || p[k] == '\t') : std::isxdigit(static_cast<unsigned char>(p[k])) != 0);
    }
    if (!hex) {
      continue;
    }
    const unsigned op = a >> 24 & 0xFE;
    PortCodeImportInput::Write w;
    w.address = 0x80000000u | (a & 0x01FFFFFFu);
    w.from = "Gecko";
    if (op == 0x04) {
      w.bytes = {uint8_t(v >> 24), uint8_t(v >> 16), uint8_t(v >> 8), uint8_t(v)};
    } else if (op == 0x02 && v >> 16 == 0) {
      w.bytes = {uint8_t(v >> 8), uint8_t(v)};
    } else if (op == 0x00 && v >> 8 == 0) {
      w.bytes = {uint8_t(v)};
    } else {
      others++;
      continue;
    }
    out.push_back(std::move(w));
  }
  if (other != nullptr) {
    *other = others;
  }
  return out;
}

// ---- names for the patches ------------------------------------------------------------------------------------

const PortReflSymbol* portCodeKnobsSymbol() {
#define KNOB(f) {#f, PORT_REFL_SIGNED, offsetof(PortCodeKnobs, f), sizeof(int), 1, nullptr, PORT_REFL_NOT_ON_DISC, 0}
  static const PortReflField kFields[] = {KNOB(hpPlusHp), KNOB(fpPlusFp), KNOB(levelUpHp), KNOB(levelUpFp),
                                          KNOB(levelUpBp)};
#undef KNOB
  static const PortReflStruct kType = {"PortCodeKnobs", sizeof(PortCodeKnobs), int(sizeof(kFields) / sizeof(kFields[0])),
                                       kFields, 0};
  static const PortReflSymbol kSymbol = {"portCodeKnobs", &portCodeKnobs, PORT_REFL_STRUCT, sizeof(PortCodeKnobs), 1,
                                         &kType, 0, 0};
  return &kSymbol;
}

bool portCodeImportSymbol(const std::string& name, PortReflSymbol* out, std::string& why) {
  static std::deque<std::string> sNames;
  std::string scope, sym = name;
  if (const size_t c = name.find("::"); c != std::string::npos) {
    scope = name.substr(0, c);
    sym = name.substr(c + 2);
  }
  std::string area = "dol", stem;
  if (const size_t slash = scope.find('/'); slash != std::string::npos) {
    area = scope.substr(0, slash);
    stem = scope.substr(slash + 1);
  } else {
    stem = scope;
  }
  const PortCmModule* m = findModule(area);
  if (m == nullptr) {
    why = "no game data called " + name;
    return false;
  }
  const PortCmSym* found = nullptr;
  for (int i = 0; i < m->symCount; i++) {
    const PortCmSym& s = m->syms[i];
    if (s.kind == PORT_CM_DATA && sym == s.name && (stem.empty() ? !s.isStatic : stem == stemOf(tuOf(*m, s.tu)))) {
      found = &s;
      break;
    }
  }
  TypeInfo t;
  if (found == nullptr) {
    why = "no game data called " + name;
    return false;
  }
  if (!typeOf(found->type, t) || t.gcElem == 0 || found->size % t.gcElem != 0) {
    why = name + " is of a kind a patch can't change (" + (found->type ? found->type : "unknown") + ")";
    return false;
  }
  void* address = nullptr;
  const std::string gameName = area == "dol" ? (stem.empty() ? sym : stem + "::" + sym) : area + "/" + stem + "::" + sym;
  if (!portGameName(gameName, address, why) || address == nullptr) {
    why = name + ": Paper Cut's build has no such variable";
    return false;
  }
  sNames.push_back(name);
  *out = PortReflSymbol{sNames.back().c_str(), address, t.kind, t.pcElem, int(found->size / t.gcElem), t.st, 0,
                        t.gcElem};
  return true;
}
