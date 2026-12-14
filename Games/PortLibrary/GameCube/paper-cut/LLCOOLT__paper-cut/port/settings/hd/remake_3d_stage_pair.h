// Remake maps, battle stages: the pairing of every GameCube stage with the remake's stage of its area and of every
// remake set piece with the GameCube stage object it stands for or moves with, made on the device from the player's
// data/battle/dispos/<area>/data_BattleDispos.elf and the committed GameCube side (port/src/common/
// remake_3d_stages.inc: stages, their objects' layers and places, the enemy groups fought on each). Nothing of the
// remake's is committed. The rules are tools/port/gen_remake_stages.py's (its --pairs writes the same table on a dev
// machine to compare with $TTYD_REMAKE_STAGE_DUMP). Standalone (no game or remake_3d types), so a host test can run it.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace rstage {

// an ELF64 (little-endian) as the remake's data tables are: sections, symbols, relocations (their pointers)
struct StageElf {
  std::vector<uint8_t> d;
  struct Sec {
    std::string name;
    uint32_t type = 0;
    uint64_t off = 0, size = 0;
    uint32_t link = 0, info = 0;
  };
  struct Sym {
    std::string name;
    uint16_t sec = 0;
    uint64_t value = 0, size = 0;
  };
  std::vector<Sec> secs;
  std::vector<Sym> syms;
  std::unordered_map<uint64_t, std::pair<uint32_t, int64_t>> rel; // (section << 40 | offset) -> symbol, addend

  template <class T> T at(uint64_t o) const {
    T v{};
    if (o + sizeof(T) <= d.size()) {
      std::memcpy(&v, d.data() + o, sizeof(T));
    }
    return v;
  }
  std::string cstr(uint64_t o) const {
    std::string s;
    while (o < d.size() && d[o] != 0) {
      s.push_back(char(d[o++]));
    }
    return s;
  }
  // d holds the (decompressed) file
  bool parse() {
    if (d.size() < 0x40 || std::memcmp(d.data(), "\x7f" "ELF", 4) != 0) {
      return false;
    }
    const uint64_t shoff = at<uint64_t>(0x28);
    const uint16_t shentsize = at<uint16_t>(0x3A), shnum = at<uint16_t>(0x3C), shstrndx = at<uint16_t>(0x3E);
    std::vector<uint32_t> nameAt;
    for (uint16_t i = 0; i < shnum; i++) {
      const uint64_t h = shoff + uint64_t(i) * shentsize;
      Sec s;
      nameAt.push_back(at<uint32_t>(h));
      s.type = at<uint32_t>(h + 4);
      s.off = at<uint64_t>(h + 24);
      s.size = at<uint64_t>(h + 32);
      s.link = at<uint32_t>(h + 40);
      s.info = at<uint32_t>(h + 44);
      secs.push_back(s);
    }
    if (shstrndx >= secs.size()) {
      return false;
    }
    for (size_t i = 0; i < secs.size(); i++) {
      secs[i].name = cstr(secs[shstrndx].off + nameAt[i]);
    }
    for (const auto& s : secs) {
      if (s.type == 2 && s.link < secs.size()) { // the symbol table
        for (uint64_t k = 0; k + 24 <= s.size; k += 24) {
          Sym y;
          y.name = cstr(secs[s.link].off + at<uint32_t>(s.off + k));
          y.sec = at<uint16_t>(s.off + k + 6);
          y.value = at<uint64_t>(s.off + k + 8);
          y.size = at<uint64_t>(s.off + k + 16);
          syms.push_back(y);
        }
      }
    }
    for (const auto& s : secs) {
      if (s.type == 4) { // RELA: offset, info (symbol << 32), addend
        for (uint64_t k = 0; k + 24 <= s.size; k += 24) {
          const uint64_t off = at<uint64_t>(s.off + k), info = at<uint64_t>(s.off + k + 8);
          rel[(uint64_t(s.info) << 40) | off] = {uint32_t(info >> 32), at<int64_t>(s.off + k + 16)};
        }
      }
    }
    return !syms.empty();
  }
  const Sym* symEnding(const char* tail) const {
    const size_t n = std::strlen(tail);
    for (const auto& y : syms) {
      if (y.name.size() >= n && y.name.compare(y.name.size() - n, n, tail) == 0) {
        return &y;
      }
    }
    return nullptr;
  }
  // the pointer stored at (section, offset): a string's text, or (in-section address) a data pointer's target
  bool ptr(uint16_t sec, uint64_t off, std::string* str, uint64_t* addr, bool* isStr = nullptr) const {
    auto it = rel.find((uint64_t(sec) << 40) | off);
    if (it == rel.end() || it->second.first >= syms.size()) {
      return false;
    }
    const Sym& y = syms[it->second.first];
    if (y.sec >= secs.size()) {
      return false;
    }
    const uint64_t a = y.value + uint64_t(it->second.second);
    const bool s = secs[y.sec].name.rfind(".rodata.str", 0) == 0;
    if (isStr != nullptr) {
      *isStr = s;
    }
    if (s) {
      if (str != nullptr) {
        *str = cstr(secs[y.sec].off + a);
      }
      return true;
    }
    if (addr != nullptr) {
      *addr = a;
    }
    return true;
  }
};

constexpr uint32_t kRecSize = 496, kStageSize = 192, kGroupSize = 128;

// ------------------------------------------------------------------------------- the committed GameCube side ---

struct GcObj {
  const char* name;
  int layer; // 0 A1, 1 A2, 2 B, 3 C
  double x, z;
};
struct GcStage {
  const char* area;
  int index;
  const char* dir; // its stage map (nullptr none)
  const char* sig;
  const char* groups; // "a,b,c"
  std::vector<GcObj> objs;
};

// ---------------------------------------------------------------------------------------- the remake side ---

struct DisposRec {
  std::string name, model;
  double x = 0, z = 0;
};
struct DisposStage {
  std::string name, gcMap;
  std::vector<DisposRec> recs;
};
struct Dispos {
  std::vector<DisposStage> stages;              // the table's order
  std::map<std::string, std::string> groups;    // enemy group -> the stage it is fought on
};

// an area's dispos table (false: not one)
inline bool readDisposTable(const StageElf& e, Dispos& out) {
  const StageElf::Sym* tbl = e.symEnding("btlstage_tblE");
  const StageElf::Sym* objs = e.symEnding("btlobject_dataE");
  if (tbl == nullptr || objs == nullptr || tbl->sec >= e.secs.size() || objs->sec >= e.secs.size()) {
    return false;
  }
  const uint64_t objOff = e.secs[objs->sec].off;
  for (uint64_t r = 0; r + kStageSize <= tbl->size; r += kStageSize) {
    const uint64_t o = tbl->value + r;
    DisposStage st;
    if (!e.ptr(tbl->sec, o, &st.name, nullptr)) {
      continue;
    }
    std::string gc;
    if (e.ptr(tbl->sec, o + 8, &gc, nullptr)) {
      const size_t k = gc.find_first_not_of('/');
      st.gcMap = k == std::string::npos ? std::string() : gc.substr(k);
    }
    const uint32_t cnt = e.at<uint32_t>(e.secs[tbl->sec].off + o + 40);
    uint64_t first = 0;
    bool firstStr = false;
    if (cnt != 0 && e.ptr(tbl->sec, o + 48, nullptr, &first, &firstStr) && !firstStr && first >= objs->value) {
      const uint64_t base = (first - objs->value) / kRecSize;
      for (uint64_t k = base; k < base + cnt; k++) {
        const uint64_t ro = objs->value + k * kRecSize;
        DisposRec rec;
        e.ptr(objs->sec, ro, &rec.name, nullptr);
        e.ptr(objs->sec, ro + 16, &rec.model, nullptr);
        rec.x = double(e.at<float>(objOff + ro + 32));
        rec.z = double(e.at<float>(objOff + ro + 40));
        st.recs.push_back(rec);
      }
    }
    out.stages.push_back(std::move(st));
  }
  if (const StageElf::Sym* gt = e.symEnding("btlgrp_tblE"); gt != nullptr && gt->sec < e.secs.size()) {
    for (uint64_t r = 0; r + kGroupSize <= gt->size; r += kGroupSize) {
      std::string gn, sn;
      bool gs = false, ss = false;
      if (e.ptr(gt->sec, gt->value + r, &gn, nullptr, &gs) && e.ptr(gt->sec, gt->value + r + 24, &sn, nullptr, &ss) &&
          gs && ss) {
        out.groups[gn] = sn;
      }
    }
  }
  return true;
}

// --------------------------------------------------------------------------------------------- the pairing ---

enum PairMode { kPairAt, kPairWith, kPairNear };
struct PairPiece {
  std::string rec, anchor;
  int mode = kPairWith;
};
struct PairStage {
  bool ok = false;
  std::string rStage, how;
  std::vector<PairPiece> pieces;
};

constexpr double kMaxAt = 60.0; // GameCube units: a pair further apart keeps the remake's place (by eye)

// "A1_BE_<piece>_000" -> 0..3 (its layer), -1 none (X_ records: lighting, the curtain's pattern)
inline int recLayer(const std::string& name) {
  const size_t u = name.find('_');
  if (u == std::string::npos) {
    return -1;
  }
  const std::string p = name.substr(0, u);
  return p == "A1" ? 0 : p == "A2" ? 1 : p == "B" ? 2 : p == "C" ? 3 : -1;
}

inline std::vector<PairPiece> pairPieces(const std::vector<GcObj>& gc, const std::vector<DisposRec>& recs) {
  std::vector<const GcObj*> byLayer[4];
  for (const GcObj& g : gc) {
    if (g.layer >= 0 && g.layer < 4) {
      byLayer[g.layer].push_back(&g);
    }
  }
  std::vector<const DisposRec*> pieces;
  for (const DisposRec& r : recs) {
    if (!r.model.empty() && recLayer(r.name) >= 0) {
      pieces.push_back(&r);
    }
  }
  struct Cand {
    double dist;
    const std::string* rn;
    const char* gn;
  };
  std::vector<Cand> cand;
  for (const DisposRec* r : pieces) {
    for (const GcObj* g : byLayer[recLayer(r->name)]) {
      cand.push_back({std::hypot(r->x - g->x, r->z - g->z), &r->name, g->name});
    }
  }
  std::stable_sort(cand.begin(), cand.end(), [](const Cand& a, const Cand& b) {
    if (a.dist != b.dist) {
      return a.dist < b.dist;
    }
    if (*a.rn != *b.rn) {
      return *a.rn < *b.rn;
    }
    return std::strcmp(a.gn, b.gn) < 0;
  });
  std::set<std::string> usedR, usedG;
  std::map<std::string, std::pair<std::string, double>> paired;
  for (const Cand& c : cand) {
    if (usedR.count(*c.rn) != 0 || usedG.count(c.gn) != 0) {
      continue;
    }
    usedR.insert(*c.rn);
    usedG.insert(c.gn);
    paired[*c.rn] = {c.gn, c.dist};
  }
  std::map<std::string, std::pair<double, double>> at; // (the last of a name)
  for (const GcObj& g : gc) {
    at[g.name] = {g.x, g.z};
  }
  std::vector<PairPiece> out;
  for (const DisposRec* r : pieces) {
    PairPiece p;
    p.rec = r->name;
    auto it = paired.find(r->name);
    if (it != paired.end()) {
      const std::string& gn = it->second.first;
      const auto& place = at[gn];
      // a piece where the GameCube one stands: drawn there; a whole layer (placed at 0 or named for its layer, its
      // pieces inside) or a piece the remake moved far: at the remake's place, moving with it
      const bool whole = (place.first == 0.0 && place.second == 0.0) || gn == "A1" || gn == "A2" || gn == "B" ||
                         gn == "C";
      p.anchor = gn;
      p.mode = whole || it->second.second > kMaxAt ? kPairWith : kPairAt;
    } else {
      const std::vector<const GcObj*>& l = byLayer[recLayer(r->name)];
      const GcObj* best = nullptr;
      double bd = 0;
      for (const GcObj* g : l) { // (the first of the nearest)
        const double dd = std::hypot(r->x - g->x, r->z - g->z);
        if (best == nullptr || dd < bd) {
          best = g;
          bd = dd;
        }
      }
      p.anchor = best != nullptr ? best->name : "";
      p.mode = kPairNear;
    }
    out.push_back(p);
  }
  return out;
}

// every GameCube stage of one area (in index order) with the remake's stage of that area and its pieces
inline std::vector<PairStage> pairArea(const std::vector<const GcStage*>& gc, const Dispos& rk) {
  std::map<std::string, const DisposStage*> byName; // (the last of a name)
  for (const DisposStage& s : rk.stages) {
    byName[s.name] = &s;
  }
  auto split = [](const char* list) {
    std::vector<std::string> v;
    for (const char* n = list; n != nullptr && *n != '\0';) {
      const char* e = std::strchr(n, ',');
      v.emplace_back(e != nullptr ? std::string(n, size_t(e - n)) : std::string(n));
      n = e != nullptr ? e + 1 : nullptr;
    }
    return v;
  };
  auto sameMap = [](const std::string& m, const GcStage* st) { return st->dir != nullptr && m == st->dir; };
  // the remake stages its enemy groups are fought on (a vote; most first, then by name)
  auto vote = [&](const GcStage* st, bool same) {
    std::map<std::string, int> votes;
    std::set<std::string> seen;
    for (const std::string& g : split(st->groups)) {
      if (!seen.insert(g).second) {
        continue;
      }
      auto gi = rk.groups.find(g);
      if (gi == rk.groups.end()) {
        continue;
      }
      auto bi = byName.find(gi->second);
      if (bi != byName.end() && (!same || sameMap(bi->second->gcMap, st))) {
        votes[gi->second]++;
      }
    }
    std::vector<std::pair<std::string, int>> v(votes.begin(), votes.end());
    std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
      return a.second != b.second ? a.second > b.second : a.first < b.first;
    });
    return v;
  };
  std::vector<PairStage> out(gc.size());
  std::set<std::string> taken;
  // 1. the remake stage its enemy groups are fought on there, on the same stage map
  for (size_t i = 0; i < gc.size(); i++) {
    const auto best = vote(gc[i], true);
    if (!best.empty()) {
      out[i].ok = true;
      out[i].rStage = best[0].first;
      out[i].how = "its groups are fought there";
      taken.insert(best[0].first);
    }
  }
  // 2. the rest (groups the remake dropped or moved): a stage on its map no other takes, then any on its map, then
  //    the one the remake moved its groups to
  for (size_t i = 0; i < gc.size(); i++) {
    if (out[i].ok) {
      continue;
    }
    std::vector<std::string> same, freeOnes;
    for (const DisposStage& s : rk.stages) {
      if (sameMap(s.gcMap, gc[i])) {
        same.push_back(s.name);
        if (taken.count(s.name) == 0) {
          freeOnes.push_back(s.name);
        }
      }
    }
    const auto moved = vote(gc[i], false);
    if (!freeOnes.empty()) {
      out[i] = {true, freeOnes[0], "guess: the stage on its map no other takes", {}};
      taken.insert(freeOnes[0]);
    } else if (!same.empty()) {
      out[i] = {true, same[0], "guess: the first stage on its map", {}};
    } else if (!moved.empty()) {
      out[i] = {true, moved[0].first, "guess: the remake fights its groups there (another stage map)", {}};
    }
  }
  for (size_t i = 0; i < gc.size(); i++) {
    if (out[i].ok) {
      out[i].pieces = pairPieces(gc[i]->objs, byName[out[i].rStage]->recs);
    }
  }
  return out;
}

// the old committed form (tools/port/gen_remake_stages.py --pairs), one area's rows
inline void dumpArea(std::string& text, const std::vector<const GcStage*>& gc, const std::vector<PairStage>& got,
                     int& nStage, int& nPiece) {
  static const char* const kMode[] = {"kAt", "kWith", "kNear"};
  char line[1024];
  for (size_t i = 0; i < gc.size(); i++) {
    if (!got[i].ok) {
      continue;
    }
    std::snprintf(line, sizeof(line), "REMAKE_STAGE(\"%s\", %d, \"%s\", \"%s\", \"%s\") // %s\n", gc[i]->area,
                  gc[i]->index, gc[i]->sig, gc[i]->area, got[i].rStage.c_str(), got[i].how.c_str());
    text += line;
    for (const PairPiece& p : got[i].pieces) {
      std::snprintf(line, sizeof(line), "    REMAKE_PIECE(\"%s\", \"%s\", %s)\n", p.rec.c_str(), p.anchor.c_str(),
                    kMode[p.mode]);
      text += line;
      nPiece++;
    }
    nStage++;
  }
}

} // namespace rstage
