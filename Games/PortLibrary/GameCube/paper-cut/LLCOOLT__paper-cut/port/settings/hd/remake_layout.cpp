// The remake's 2D layouts read at run time (port/include/port/remake_layout.h): a remake UI file is a BFRES model
// whose skeleton places the layout's parts, whose shapes are its pictures' boxes and whose skeletal animations move
// them. Read from the player's own folder when first asked for, kept in memory only. Written from the public BFRES
// format description (the first model's skeleton, shapes and the file's skeletal animations).
#include "remake_tex.h"
#include "remake_ui.h" // uiName: the callers' names may be keys (port/remake_names.h)

#include "port/remake_elf.h"
#include "port/remake_layout.h"
#include "port/remake_music.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct PortRemakeLayout {
  struct Bone {
    std::string name;
    int parent;
    float loc[10]; // scale x y z, rotation x y z w, translation x y z
    float box[4];  // the first shape's box on it (x0, y0, x1, y1); hasBox when one was read
    bool hasBox = false;
  };
  struct Curve {
    int value; // 0-9 (loc's index)
    int kind;  // 0 cubic, 1 linear, else one value a frame
    float start, end;
    std::vector<float> frames, coef;
  };
  struct BoneAnim {
    int bone;
    float base[10];
    std::vector<Curve> curves;
  };
  struct Anim {
    int frames;
    std::vector<BoneAnim> bones;
  };
  std::vector<Bone> bones;
  std::map<std::string, Anim> anims;
  // material (shader parameter) animations: anim -> "material/param" -> per component its constant or curve
  struct ParamAnim {
    float value[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    bool has[4] = {false, false, false, false};
    std::vector<Curve> curves; // (Curve::value: the component)
  };
  struct MatAnim {
    int frames = 0;
    std::map<std::string, ParamAnim> params;
  };
  std::map<std::string, MatAnim> matAnims;
  // each material's float parameters (diffuse, ambient, opacity, ...): material -> parameter -> values
  std::map<std::string, std::map<std::string, std::vector<float>>> params;
};

namespace {

struct Reader {
  const std::vector<uint8_t>& d;
  bool ok = true;
  bool in(uint64_t o, size_t n) {
    if (o + n > d.size() || o + n < o) {
      ok = false;
      return false;
    }
    return true;
  }
  uint8_t u8(uint64_t o) { return in(o, 1) ? d[o] : 0; }
  uint16_t u16(uint64_t o) {
    uint16_t v = 0;
    if (in(o, 2)) std::memcpy(&v, &d[o], 2);
    return v;
  }
  int16_t s16(uint64_t o) { return int16_t(u16(o)); }
  uint32_t u32(uint64_t o) {
    uint32_t v = 0;
    if (in(o, 4)) std::memcpy(&v, &d[o], 4);
    return v;
  }
  uint64_t u64(uint64_t o) {
    uint64_t v = 0;
    if (in(o, 8)) std::memcpy(&v, &d[o], 8);
    return v;
  }
  float f(uint64_t o) {
    float v = 0.0f;
    if (in(o, 4)) std::memcpy(&v, &d[o], 4);
    return v;
  }
  float half(uint64_t o) {
    const uint16_t h = u16(o);
    const int e = (h >> 10) & 0x1F, m = h & 0x3FF;
    const float v = e == 0 ? std::ldexp(float(m), -24) : e == 31 ? 65504.0f : std::ldexp(float(m | 0x400), e - 25);
    return (h & 0x8000) ? -v : v;
  }
  std::string str(uint64_t o) {
    const uint16_t n = u16(o);
    if (!in(o + 2, n)) return std::string();
    return std::string(reinterpret_cast<const char*>(&d[o + 2]), n);
  }
};

// a curve's byte offset in the bone's values (scale, rotation, translation) to loc's index
int curveValue(uint32_t target) {
  switch (target) {
  case 0x04: return 0;
  case 0x08: return 1;
  case 0x0C: return 2;
  case 0x10: return 7;
  case 0x14: return 8;
  case 0x18: return 9;
  case 0x20: return 3;
  case 0x24: return 4;
  case 0x28: return 5;
  case 0x2C: return 6;
  default: return -1;
  }
}

// one float curve at co (its value: the caller's); false when it is not one this reader evaluates
bool readCurve(Reader& r, uint64_t co, PortRemakeLayout::Curve& cu) {
  const uint64_t fr = r.u64(co), ky = r.u64(co + 8);
  const uint16_t cf = r.u16(co + 0x10), nk = r.u16(co + 0x12);
  const int kind = (cf >> 4) & 7, ft = cf & 3, kt = (cf >> 2) & 3;
  if (kind >= 3 || nk == 0 || nk > 4096) {
    return false;
  }
  cu.start = r.f(co + 0x18);
  cu.end = r.f(co + 0x1C);
  float sc = r.f(co + 0x20);
  const float off = r.f(co + 0x24);
  if (sc == 0.0f) {
    sc = 1.0f;
  }
  cu.kind = kind;
  const int per = kind == 0 ? 4 : kind == 1 ? 2 : 1;
  for (int j = 0; j < nk; j++) {
    cu.frames.push_back(kind == 2 ? float(j)
                        : ft == 0  ? r.f(fr + 4 * j)
                        : ft == 1  ? float(r.s16(fr + 2 * j)) / 32.0f
                                   : float(r.u8(fr + j)));
  }
  for (int j = 0; j < nk * per; j++) {
    const float raw = kt == 0 ? r.f(ky + 4 * j) : kt == 1 ? float(r.s16(ky + 2 * j)) : float(int8_t(r.u8(ky + j)));
    cu.coef.push_back(raw * sc + (j % per == 0 ? off : 0.0f));
  }
  return r.ok;
}

bool parse(const std::vector<uint8_t>& data, PortRemakeLayout& l) {
  Reader r{data};
  if (data.size() < 0x100 || std::memcmp(data.data(), "FRES", 4) != 0) {
    return false;
  }
  const uint64_t mdl = r.u64(0x28);
  const uint64_t pool = r.u64(r.u64(0xB0) + 8);
  const uint64_t sk = r.u64(mdl + 0x18);
  const uint32_t nb = r.u32(r.u64(sk + 8) + 4);
  const uint64_t ba = r.u64(sk + 0x10);
  if (!r.ok || nb == 0 || nb > 4096) {
    return false;
  }
  l.bones.resize(nb);
  for (uint32_t i = 0; i < nb; i++) {
    const uint64_t b = ba + uint64_t(i) * 0x60;
    PortRemakeLayout::Bone& bone = l.bones[i];
    bone.name = r.str(r.u64(b));
    const uint16_t p = r.u16(b + 0x2A);
    bone.parent = p == 0xFFFF || p >= nb ? -1 : int(p);
    for (int k = 0; k < 3; k++) bone.loc[k] = r.f(b + 0x38 + 4 * k);
    for (int k = 0; k < 4; k++) bone.loc[3 + k] = r.f(b + 0x44 + 4 * k);
    for (int k = 0; k < 3; k++) bone.loc[7 + k] = r.f(b + 0x54 + 4 * k);
  }
  // each shape's box (its positions' bounds) on its bone: the first one read for a bone
  const uint64_t sh = r.u64(mdl + 0x28);
  const int ns = r.u16(mdl + 0x6A);
  for (int i = 0; i < ns && r.ok; i++) {
    const uint64_t so = sh + uint64_t(i) * 0x60;
    const uint16_t boneIx = r.u16(so + 0x54);
    const uint64_t fv = r.u64(so + 0x10);
    const int na = r.u8(fv + 0x4C), nbuf = r.u8(fv + 0x4D);
    const uint32_t nv = r.u32(fv + 0x50);
    if (boneIx >= nb || l.bones[boneIx].hasBox || nv == 0 || nv > 65536 || nbuf > 16) {
      continue;
    }
    uint64_t at = pool + r.u32(fv + 0x48);
    uint64_t bufs[16];
    for (int k = 0; k < nbuf; k++) {
      bufs[k] = at;
      at += (uint64_t(r.u32(r.u64(fv + 0x30) + 16 * k)) + 7) & ~uint64_t(7);
    }
    const uint64_t aa = r.u64(fv + 8);
    for (int k = 0; k < na; k++) {
      const uint64_t ao = aa + 16 * uint64_t(k);
      if (r.str(r.u64(ao)) != "_p0") {
        continue;
      }
      const uint32_t fmt = r.u32(ao + 8) >> 8;
      const uint16_t off = r.u16(ao + 0xC), buf = r.u16(ao + 0xE);
      if (buf >= nbuf) {
        break;
      }
      const uint32_t stride = r.u32(r.u64(fv + 0x38) + 16 * buf);
      float lo[2] = {1e30f, 1e30f}, hi[2] = {-1e30f, -1e30f};
      for (uint32_t v = 0; v < nv && r.ok; v++) {
        const uint64_t p = bufs[buf] + uint64_t(v) * stride + off;
        float x, y;
        if (fmt == 0x18 || fmt == 0x17) {
          x = r.f(p);
          y = r.f(p + 4);
        } else if (fmt == 0x15) {
          x = r.half(p);
          y = r.half(p + 2);
        } else {
          break;
        }
        lo[0] = std::fmin(lo[0], x);
        lo[1] = std::fmin(lo[1], y);
        hi[0] = std::fmax(hi[0], x);
        hi[1] = std::fmax(hi[1], y);
      }
      if (r.ok && lo[0] <= hi[0]) {
        PortRemakeLayout::Bone& bone = l.bones[boneIx];
        bone.box[0] = lo[0];
        bone.box[1] = lo[1];
        bone.box[2] = hi[0];
        bone.box[3] = hi[1];
        bone.hasBox = true;
      }
      break;
    }
  }
  if (!r.ok) {
    return false;
  }
  // the materials' float parameters (a text's colour is its material's diffuse)
  {
    const uint64_t ma = r.u64(mdl + 0x38);
    const int nm = r.u16(mdl + 0x6C);
    for (int i = 0; i < nm && r.ok; i++) {
      const uint64_t m = ma + uint64_t(i) * 0xA8;
      const std::string mn = r.str(r.u64(m + 8));
      const uint64_t prm = r.u64(m + 0x50), dic = r.u64(m + 0x58), vals = r.u64(m + 0x60);
      const uint32_t cnt = dic != 0 ? r.u32(dic + 4) : 0;
      for (uint32_t k = 0; k < cnt && k < 256 && r.ok; k++) {
        const uint64_t e = prm + uint64_t(k) * 0x20;
        const uint8_t size = r.u8(e + 0x11);
        const uint16_t at = r.u16(e + 0x12);
        if (size == 0 || size % 4 != 0 || size > 16) {
          continue;
        }
        std::vector<float> v;
        for (int j = 0; j < size / 4; j++) {
          v.push_back(r.f(vals + at + 4 * j));
        }
        l.params[mn][r.str(r.u64(e + 8))] = std::move(v);
      }
    }
  }
  // the skeletal animations
  const uint64_t sa = r.u64(0x58);
  const int nanim = r.u16(0xE2);
  for (int i = 0; i < nanim && r.ok; i++) {
    const uint64_t o = sa + uint64_t(i) * 0x50;
    const std::string an = r.str(r.u64(o + 8));
    PortRemakeLayout::Anim anim;
    anim.frames = int(r.u32(o + 0x40));
    const uint64_t bao = r.u64(o + 0x28);
    const int nbanim = r.u16(o + 0x4C);
    for (int k = 0; k < nbanim && r.ok; k++) {
      const uint64_t bo = bao + uint64_t(k) * 0x38;
      const std::string bn = r.str(r.u64(bo));
      int bi = -1;
      for (uint32_t j = 0; j < nb; j++) {
        if (l.bones[j].name == bn) {
          bi = int(j);
          break;
        }
      }
      if (bi < 0) {
        continue;
      }
      PortRemakeLayout::BoneAnim ba2;
      ba2.bone = bi;
      std::memcpy(ba2.base, l.bones[bi].loc, sizeof(ba2.base));
      const uint32_t fl = r.u32(bo + 0x28);
      uint64_t bd = r.u64(bo + 0x10);
      if (fl & 8) {
        for (int c = 0; c < 3; c++, bd += 4) ba2.base[c] = r.f(bd);
      }
      if (fl & 0x10) {
        for (int c = 0; c < 4; c++, bd += 4) ba2.base[3 + c] = r.f(bd);
      }
      if (fl & 0x20) {
        for (int c = 0; c < 3; c++, bd += 4) ba2.base[7 + c] = r.f(bd);
      }
      const uint64_t cv = r.u64(bo + 8);
      const int nc = r.u8(bo + 0x2E);
      for (int c = 0; c < nc && r.ok; c++) {
        const uint64_t co = cv + uint64_t(c) * 0x30;
        const uint64_t fr = r.u64(co), ky = r.u64(co + 8);
        const uint16_t cf = r.u16(co + 0x10), nk = r.u16(co + 0x12);
        PortRemakeLayout::Curve cu;
        cu.value = curveValue(r.u32(co + 0x14));
        cu.start = r.f(co + 0x18);
        cu.end = r.f(co + 0x1C);
        const int kind = (cf >> 4) & 7, ft = cf & 3, kt = (cf >> 2) & 3;
        if (cu.value < 0 || kind >= 3 || nk == 0 || nk > 4096) {
          continue; // (only float curves move a layout's bones)
        }
        float sc = r.f(co + 0x20);
        const float off = r.f(co + 0x24);
        if (sc == 0.0f) {
          sc = 1.0f;
        }
        cu.kind = kind;
        const int per = kind == 0 ? 4 : kind == 1 ? 2 : 1;
        for (int j = 0; j < nk; j++) {
          cu.frames.push_back(kind == 2 ? float(j)
                              : ft == 0  ? r.f(fr + 4 * j)
                              : ft == 1  ? float(r.s16(fr + 2 * j)) / 32.0f
                                         : float(r.u8(fr + j)));
        }
        for (int j = 0; j < nk * per; j++) {
          const float raw = kt == 0 ? r.f(ky + 4 * j) : kt == 1 ? float(r.s16(ky + 2 * j)) : float(int8_t(r.u8(ky + j)));
          cu.coef.push_back(raw * sc + (j % per == 0 ? off : 0.0f));
        }
        ba2.curves.push_back(std::move(cu));
      }
      anim.bones.push_back(std::move(ba2));
    }
    l.anims[an] = std::move(anim);
  }
  // the material animations' shader parameters (a fade's opacity, a button's flash)
  const uint64_t maa = r.u64(0x68);
  const int nmaa = r.u16(0xE4);
  for (int i = 0; i < nmaa && r.ok; i++) {
    const uint64_t o = maa + uint64_t(i) * 0x70;
    PortRemakeLayout::MatAnim ma;
    ma.frames = int(r.u32(o + 0x58));
    const uint64_t md = r.u64(o + 0x28);
    const int nm = r.u16(o + 0x62);
    for (int k = 0; k < nm && k < 256 && r.ok; k++) {
      const uint64_t mo = md + uint64_t(k) * 0x40;
      const std::string mn = r.str(r.u64(mo));
      const uint64_t pi = r.u64(mo + 8), cv = r.u64(mo + 0x18), cs = r.u64(mo + 0x20);
      const int np = r.u16(mo + 0x32);
      for (int p = 0; p < np && p < 64 && r.ok; p++) {
        const uint64_t po = pi + uint64_t(p) * 0x18;
        const std::string pn = r.str(r.u64(po));
        const int cb = r.u16(po + 8), cc = r.u16(po + 0xA), kb = r.u16(po + 0xE), kc = r.u16(po + 0x10);
        PortRemakeLayout::ParamAnim pa;
        for (int c = 0; c < kc && c < 16; c++) {
          const uint64_t co = cs + uint64_t(kb + c) * 8;
          const uint32_t tgt = r.u32(co) / 4;
          if (tgt < 4) {
            pa.value[tgt] = r.f(co + 4);
            pa.has[tgt] = true;
          }
        }
        for (int c = 0; c < cc && c < 16; c++) {
          const uint64_t co = cv + uint64_t(cb + c) * 0x30;
          PortRemakeLayout::Curve cu;
          cu.value = int(r.u32(co + 0x14) / 4);
          if (cu.value < 4 && readCurve(r, co, cu)) {
            pa.has[cu.value] = true;
            pa.curves.push_back(std::move(cu));
          }
        }
        ma.params[mn + "/" + pn] = std::move(pa);
      }
    }
    l.matAnims[r.str(r.u64(o + 8))] = std::move(ma);
  }
  return r.ok;
}

float evalCurve(const PortRemakeLayout::Curve& c, float f) {
  const int nk = int(c.frames.size());
  if (c.kind == 2) {
    int i = int(f - c.start);
    i = i < 0 ? 0 : i >= nk ? nk - 1 : i;
    return c.coef[i];
  }
  int i = 0;
  while (i + 1 < nk && c.frames[i + 1] <= f) {
    i++;
  }
  const int per = c.kind == 0 ? 4 : 2;
  const float* k = &c.coef[size_t(i) * per];
  const float f0 = c.frames[i], f1 = i + 1 < nk ? c.frames[i + 1] : c.end;
  float t = f1 > f0 ? (f - f0) / (f1 - f0) : 0.0f;
  t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
  return per == 2 ? k[0] + k[1] * t : k[0] + t * (k[1] + t * (k[2] + t * k[3]));
}

const PortRemakeLayout::Bone* findBone(const PortRemakeLayout* l, const char* name, int* index) {
  if (l == nullptr || name == nullptr) {
    return nullptr;
  }
  const std::string want = rtex::uiName(name);
  for (size_t i = 0; i < l->bones.size(); i++) {
    if (l->bones[i].name == want) {
      if (index != nullptr) {
        *index = int(i);
      }
      return &l->bones[i];
    }
  }
  return nullptr;
}

std::map<std::string, std::unique_ptr<PortRemakeLayout>>& cache() {
  static std::map<std::string, std::unique_ptr<PortRemakeLayout>> c;
  return c;
}

} // namespace

extern "C" const PortRemakeLayout* portRemakeLayout(const char* rel) {
  if (rel == nullptr || rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    return nullptr; // (another release of the remake: its layouts aren't read; the game's own are drawn)
  }
  // (kept by the file's name: a path whose keys are not known yet is asked for again once they are)
  const std::string name = rtex::uiName(rel);
  auto& c = cache();
  auto it = c.find(name);
  if (it != c.end()) {
    return it->second.get();
  }
  std::unique_ptr<PortRemakeLayout> l;
  char path[1400];
  std::vector<uint8_t> raw, data;
  if (portRemakeFolderFile(name.c_str(), path, sizeof(path))) {
    if (FILE* f = portRemakeOpenRead(path)) {
      uint8_t buf[1 << 16];
      size_t n;
      while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0 && raw.size() < (64u << 20)) {
        raw.insert(raw.end(), buf, buf + n);
      }
      std::fclose(f);
    }
  }
  const bool zst = raw.size() >= 4 && raw[0] == 0x28 && raw[1] == 0xB5 && raw[2] == 0x2F && raw[3] == 0xFD;
  if (zst ? rtex::unzstd(raw.data(), raw.size(), data) : (data = std::move(raw), !data.empty())) {
    l = std::make_unique<PortRemakeLayout>();
    if (!parse(data, *l)) {
      l.reset();
    }
  }
  std::printf("[remake layout] %s: %s\n", rel, l ? "read" : "none"); // (the path as the caller gave it: keys)
  std::fflush(stdout);
  return (c[name] = std::move(l)).get();
}

extern "C" int portRemakeLayoutBone(const PortRemakeLayout* l, const char* bone, float* x, float* y) {
  int i;
  if (findBone(l, bone, &i) == nullptr) {
    return 0;
  }
  float px = l->bones[i].loc[7], py = l->bones[i].loc[8];
  for (int p = l->bones[i].parent; p >= 0; p = l->bones[p].parent) {
    px = px * l->bones[p].loc[0] + l->bones[p].loc[7];
    py = py * l->bones[p].loc[1] + l->bones[p].loc[8];
  }
  if (x != nullptr) *x = px;
  if (y != nullptr) *y = py;
  return 1;
}

extern "C" int portRemakeLayoutScale(const PortRemakeLayout* l, const char* bone, float* sx, float* sy) {
  int i;
  if (findBone(l, bone, &i) == nullptr) {
    return 0;
  }
  float ax = 1.0f, ay = 1.0f;
  for (int p = i; p >= 0; p = l->bones[p].parent) {
    ax *= l->bones[p].loc[0];
    ay *= l->bones[p].loc[1];
  }
  if (sx != nullptr) *sx = ax;
  if (sy != nullptr) *sy = ay;
  return 1;
}

extern "C" int portRemakeLayoutBox(const PortRemakeLayout* l, const char* bone, float* x0, float* y0, float* x1,
                                   float* y1) {
  const PortRemakeLayout::Bone* b = findBone(l, bone, nullptr);
  if (b == nullptr || !b->hasBox) {
    return 0;
  }
  if (x0 != nullptr) *x0 = b->box[0];
  if (y0 != nullptr) *y0 = b->box[1];
  if (x1 != nullptr) *x1 = b->box[2];
  if (y1 != nullptr) *y1 = b->box[3];
  return 1;
}

extern "C" int portRemakeLayoutAnim(const PortRemakeLayout* l, const char* anim, const char* bone, int value,
                                    float frame, float* out) {
  int bi;
  if (findBone(l, bone, &bi) == nullptr || anim == nullptr || value < 0 || value > 9) {
    return 0;
  }
  auto it = l->anims.find(rtex::uiName(anim));
  if (it == l->anims.end()) {
    return 0;
  }
  float v = l->bones[bi].loc[value];
  for (const auto& ba : it->second.bones) {
    if (ba.bone != bi) {
      continue;
    }
    v = ba.base[value];
    for (const auto& c : ba.curves) {
      if (c.value == value) {
        v = evalCurve(c, frame);
      }
    }
  }
  if (out != nullptr) *out = v;
  return 1;
}

extern "C" int portRemakeLayoutAnimFrames(const PortRemakeLayout* l, const char* anim) {
  if (l == nullptr || anim == nullptr) {
    return -1;
  }
  auto it = l->anims.find(rtex::uiName(anim));
  return it == l->anims.end() ? -1 : it->second.frames;
}

extern "C" int portRemakeLayoutParam(const PortRemakeLayout* l, const char* material, const char* param, float* out,
                                     int n) {
  if (l == nullptr || material == nullptr || param == nullptr) {
    return 0;
  }
  auto m = l->params.find(rtex::uiName(material));
  if (m == l->params.end()) {
    return 0;
  }
  auto p = m->second.find(rtex::uiName(param));
  if (p == m->second.end()) {
    return 0;
  }
  const int k = int(p->second.size());
  for (int i = 0; i < n && i < k; i++) {
    out[i] = p->second[i];
  }
  return k;
}

extern "C" int portRemakeLayoutMatAnim(const PortRemakeLayout* l, const char* anim, const char* material,
                                       const char* param, int component, float frame, float* out) {
  if (l == nullptr || anim == nullptr || material == nullptr || param == nullptr || component < 0 || component > 3) {
    return 0;
  }
  auto a = l->matAnims.find(rtex::uiName(anim));
  if (a == l->matAnims.end()) {
    return 0;
  }
  auto p = a->second.params.find(rtex::uiName(material) + "/" + rtex::uiName(param));
  if (p == a->second.params.end() || !p->second.has[component]) {
    return 0;
  }
  float v = p->second.value[component];
  for (const auto& c : p->second.curves) {
    if (c.value == component) {
      v = evalCurve(c, frame);
    }
  }
  if (out != nullptr) *out = v;
  return 1;
}

extern "C" int portRemakeLayoutMatAnimFrames(const PortRemakeLayout* l, const char* anim) {
  if (l == nullptr || anim == nullptr) {
    return -1;
  }
  auto a = l->matAnims.find(rtex::uiName(anim));
  return a == l->matAnims.end() ? -1 : a->second.frames;
}
