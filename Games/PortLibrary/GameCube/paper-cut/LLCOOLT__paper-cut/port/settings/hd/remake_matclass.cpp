// Remake maps and models: one material system (remake_matclass.h).
//
// What the census of the player's files found (12,625 materials in the rooms,
// battle stages, objects and items, every one read):
// - The shader program (FMAT +0x20: archive @0, program @8) sorts them: base/base 68% (the lit surfaces),
//   decal/* 20% (multimap, light, base, shadow, occlusion, detail, fake reflection, dark flame, kururin), forward/*
//   8% (glass, water, skies, clearcolor covers), then the extended base archive/its emission program, basic/basic (the grass boxes),
//   the extended base archive/meshfog (fog cards), base/its vertex colour program (Gobj grass), translucency, tracing paper, aurora sheets.
// - Decals have no render infos and are quads laid on a surface: light adds a colour (black where nothing), shadow and
//   occlusion multiply a white-backed picture, multimap writes the surface's baked map (red occlusion, green sun
//   shadow) through a picture in its _m0 slot, base and detail lay an albedo picture with alpha. A decal whose picture
//   is one flat colour (an 8x8 constant) takes its footprint from the remake's projection, which isn't drawn here:
//   those are left out (the drawer checks the texture; jin_04's flat blue, hei_07's green quad).
// - Vertex colours: a material uses them only when its shader assign binds "_c0". Where it does (base/base and its
//   kin), they are NOT the albedo's tint: the albedo already holds the colour (aaa_00's bottles are coloured in the
//   atlas, their vertex colours are other colours), and ground, cliffs and trunks carry black ones (hei_00 grass ground,
//   nok_00 Cliff, the tree object Trunk, the battle floor StgFloorA). With the edge option they are the paper edge's
//   colour (the edge drawn through the common edge texture on the third UV set; a guess). base/its vertex colour program (Gobj grass, carpets)
//   binds a one-channel weight (179,0,0: likely wind). forward/* never binds them though meshes carry some (black glass
//   corners). So rooms and objects never multiply them; characters keep theirs.
// - _m0 with the occlusion option / the bake shadow option (51% of materials have a real one, not the dummy bake map): a baked map
//   on the second UV set (_u1), red = occlusion, green = sun shadow, blue unused (the dummy bake map is (1,1,0): neutral).
// - Render infos: blend opaque / trans / transadd / its other trans mode / blend / addmul / mul; culling back / none.
//   Option alpha test with the parameter alpha reference.
#include "remake_matclass.h"
#include "port/remake_names.h"
#include "port/remake_nmap_math.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <vector>

#include <dolphin/mtx.h>

namespace rmc {
namespace {

struct Rd {
  const uint8_t* d;
  size_t n;
  bool ok(uint64_t o, size_t len) const { return o + len <= n && o + len >= o; }
  uint8_t u8(uint64_t o) const { return ok(o, 1) ? d[o] : 0; }
  uint16_t u16(uint64_t o) const { return ok(o, 2) ? uint16_t(d[o] | d[o + 1] << 8) : 0; }
  uint32_t u32(uint64_t o) const {
    return ok(o, 4) ? uint32_t(d[o]) | uint32_t(d[o + 1]) << 8 | uint32_t(d[o + 2]) << 16 | uint32_t(d[o + 3]) << 24 : 0;
  }
  uint64_t u64(uint64_t o) const { return uint64_t(u32(o)) | uint64_t(u32(o + 4)) << 32; }
  float f32(uint64_t o) const {
    const uint32_t v = u32(o);
    float f;
    std::memcpy(&f, &v, 4);
    return f;
  }
  std::string str(uint64_t o) const {
    if (o == 0 || !ok(o, 2)) {
      return {};
    }
    const uint16_t len = u16(o);
    return ok(o + 2, len) ? std::string(reinterpret_cast<const char*>(d + o + 2), len) : std::string();
  }
  // a dictionary's keys in order (u32 magic, u32 count, (count + 1) 16-byte nodes, key at +8; node 0 the root)
  std::vector<std::string> dict(uint64_t o) const {
    std::vector<std::string> out;
    if (o == 0) {
      return out;
    }
    const uint32_t cnt = std::min<uint32_t>(u32(o + 4), 256);
    for (uint32_t i = 0; i < cnt; i++) {
      out.push_back(str(u64(o + 8 + 16 * uint64_t(i + 1) + 8)));
    }
    return out;
  }
};

bool envOn(const char* k) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] != '\0' && v[0] != '0';
}

bool has(const std::string& s, const char* w) { return s.find(w) != std::string::npos; }

} // namespace

Class read(const uint8_t* data, size_t size, uint64_t o, bool character) {
  const Rd r{data, size};
  Class c;
  const std::string name = r.str(r.u64(o + 8));
  // render infos (0x18 each: name, data, count u16 @0x10, type u8 @0x12: 0 int, 1 float, 2 string)
  std::string blend, culling;
  const uint64_t ri = r.u64(o + 0x10);
  const int nRi = r.u16(o + 0x9A);
  // (the specular row's render infos, Q16 / Q20a: numbers, not strings)
  int useExtra = 0, colcorNo = 0, applyBloom = 1;
  float maskByAlbedo = 0.0f;
  for (int k = 0; k < nRi && k < 64; k++) {
    const uint64_t e = ri + uint64_t(k) * 0x18;
    if (r.u8(e + 0x12) != 2 && r.u16(e + 0x10) >= 1) {
      const std::string key = r.str(r.u64(e));
      const uint64_t at = r.u64(e + 8);
      const bool isFloat = r.u8(e + 0x12) == 1;
      const float fv = isFloat ? r.f32(at) : float(int32_t(r.u32(at)));
      if (key == "use_extra") {
        useExtra = int(fv);
      } else if (key == "ext_colcorNo") {
        colcorNo = int(fv);
      } else if (key == "apply_bloom") {
        applyBloom = int(fv);
      } else if (key == "ext_specularMaskByAlbedo") {
        maskByAlbedo = fv;
      } else if (rtNameEq("#h2ca5fd57bc747ab6", key.c_str())) {
        c.renderOrder = int(fv); // (Q29 5)
      }
      continue;
    }
    if (r.u8(e + 0x12) != 2 || r.u16(e + 0x10) < 1) {
      continue;
    }
    const std::string key = r.str(r.u64(e));
    if (key == "blend") {
      blend = r.str(r.u64(r.u64(e + 8)));
    } else if (key == "culling") {
      culling = r.str(r.u64(r.u64(e + 8)));
    }
  }
  c.useExtra = useExtra; // (the deferred G-buffer's row, Q20a)
  c.colcorNo = colcorNo;
  c.applyBloomOff = applyBloom == 0;
  // shader assign: archive, program, vertex attributes bound, options (string values)
  const uint64_t sa = r.u64(o + 0x20);
  const std::string archive = sa != 0 ? r.str(r.u64(sa)) : std::string();
  const std::string program = sa != 0 ? r.str(r.u64(sa + 8)) : std::string();
  c.program = archive + "/" + program;
  bool assignsC0 = false;
  auto opt = [&](const char* want) {
    if (sa == 0) {
      return std::string();
    }
    const auto keys = r.dict(r.u64(sa + 0x38));
    const uint64_t vals = r.u64(sa + 0x30);
    for (size_t i = 0; i < keys.size() && i < r.u16(sa + 0x46); i++) {
      if (rtNameEq(want, keys[i].c_str())) { // (want: a name, or a key: port/remake_names.h)
        return r.str(r.u64(vals + 8 * i));
      }
    }
    return std::string();
  };
  if (sa != 0) {
    for (const std::string& a : r.dict(r.u64(sa + 0x18))) {
      assignsC0 = assignsC0 || a == "_c0";
    }
    // the vertex UVs its shader's bake input (_u1) is assigned (the assign's values @0x10, its count u8 @0x44): the
    // bake reads its own UV set, which a material may give another name. $TTYD_REMAKE_BAKEUV=0: _u1 always
    static const bool bakeUvOff = [] {
      const char* e = std::getenv("TTYD_REMAKE_BAKEUV");
      return e != nullptr && e[0] == '0';
    }();
    const auto keys = r.dict(r.u64(sa + 0x18));
    const uint64_t vals = r.u64(sa + 0x10);
    for (size_t i = 0; !bakeUvOff && vals != 0 && i < keys.size() && i < r.u8(sa + 0x44); i++) {
      if (keys[i] == "_u1") {
        const std::string v = r.str(r.u64(vals + 8 * i));
        if (v.size() == 3 && v[0] == '_' && v[1] == 'u' && v[2] >= '0' && v[2] <= '9' && v != "_u1") {
          std::memcpy(c.bakeUv, v.c_str(), 4);
        }
      }
    }
  }
  // samplers (dict @0x48) and their textures (names @0x30), in the same order
  const auto samplers = r.dict(r.u64(o + 0x48));
  const int nTex = r.u8(o + 0x9D);
  std::vector<std::string> tex;
  for (int k = 0; k < nTex; k++) {
    tex.push_back(r.str(r.u64(r.u64(o + 0x30) + 8 * uint64_t(k))));
  }
  auto slot = [&](const char* s) {
    for (size_t i = 0; i < samplers.size() && i < tex.size(); i++) {
      if (samplers[i] == s) {
        return int(i);
      }
    }
    return -1;
  };
  // the reflectance map and its UV set, the metal option (the reflection stage)
  if (const int d0 = slot("_d0"); d0 >= 0 && tex[size_t(d0)].find("Dummy") == std::string::npos) {
    c.detailSlot = d0;
  } else if (d0 >= 0) {
    c.detailDummy = true;
  }
  c.detailUv = opt("#hfeed480f303cf4de") == "1" ? 0 : opt("#hfeed470f303cf32b") == "1" ? 3 : 1;
  c.metalMask = opt("#hd6b8f2377fa89635") == "1";
  {
    // the specular row (Q16, Q20a): type = ext_colcorNo, read only with use_extra; v = 1 with the metal option, else 2
    // when apply_bloom is 0, else 0; row = 3 type + v (use_extra 0 or 1), the rows 0, 2, 12, 14, 24, 26, 27 and 29
    // forced white, e72 0. use_extra 2 or more: the material's own row, tinted by its type, e72 its own
    const int type = useExtra != 0 ? std::max(colcorNo, 0) : 0;
    bool tinted = true;
    float e72 = 0.0f;
    if (useExtra >= 2) {
      e72 = std::clamp(maskByAlbedo, 0.0f, 1.0f);
    } else {
      const int v = c.metalMask ? 1 : applyBloom == 0 ? 2 : 0;
      const int row = 3 * type + v;
      for (const int w : {0, 2, 12, 14, 24, 26, 27, 29}) {
        tinted = tinted && row != w;
      }
    }
    c.specCode = uint8_t(128 + (tinted ? 64 : 0) + 16 * (type % 4) + int(e72 * 15.0f + 0.5f));
  }
  // shader parameters (0x20 each: name @8, size @0x11, value offset u16 @0x12 into the values @0x60)
  float alphaRef = 0.5f, param0f = 0.0f;
  const uint64_t pa = r.u64(o + 0x50), pv = r.u64(o + 0x60);
  for (int k = 0; k < r.u16(o + 0x9E) && k < 256; k++) {
    const uint64_t e = pa + uint64_t(k) * 0x20;
    const std::string pn = r.str(r.u64(e + 8));
    if (rtNameEq("#hf0542e314070be61", pn.c_str())) {
      alphaRef = r.f32(pv + r.u16(e + 0x12));
    } else if (pn == "opacity") {
      c.opacity = std::clamp(r.f32(pv + r.u16(e + 0x12)), 0.0f, 1.0f);
    } else if (rtNameEq("#h5c27f555f2b25df9", pn.c_str())) {
      param0f = std::clamp(r.f32(pv + r.u16(e + 0x12)), 0.0f, 1.0f); // (the bake blend's mix)
    } else if (rtNameEq("#h5c250355f2b03fec", pn.c_str()) && r.u8(e + 0x11) >= 12) {
      // (linear albedo, used as stored (Q21-2): encoded for our display-valued draws)
      for (int k = 0; k < 3; k++) {
        const float l = std::clamp(r.f32(pv + r.u16(e + 0x12) + 4 * uint64_t(k)), 0.0f, 1.0f);
        const float d = l <= 0.0031308f ? l * 12.92f : 1.055f * std::pow(l, 1.0f / 2.4f) - 0.055f;
        c.patternColour[k] = uint8_t(std::clamp(d, 0.0f, 1.0f) * 255.0f + 0.5f);
      }
    } else if (pn == "contrast_param" && r.u8(e + 0x11) >= 4) {
      c.patternK = std::max(r.f32(pv + r.u16(e + 0x12)), 0.0f);
    }
    if (rtNameEq("#h5c250355f2b03fec", pn.c_str()) && r.u8(e + 0x11) >= 12) {
      for (int k = 0; k < 3; k++) { // (the deferred G-buffer's: linear as stored, Q21-2)
        c.param1v[k] = r.f32(pv + r.u16(e + 0x12) + 4 * uint64_t(k));
      }
    }
    if (pn == "edge_color" && r.u8(e + 0x11) >= 12) {
      for (int k = 0; k < 3; k++) {
        c.edgeLinear[k] = r.f32(pv + r.u16(e + 0x12) + 4 * uint64_t(k));
      }
      // (written to the albedo target linear, as is (Q20c): our draws hold display values, so it is encoded)
      for (int k = 0; k < 3; k++) {
        const float l = std::clamp(r.f32(pv + r.u16(e + 0x12) + 4 * uint64_t(k)), 0.0f, 1.0f);
        const float d = l <= 0.0031308f ? l * 12.92f : 1.055f * std::pow(l, 1.0f / 2.4f) - 0.055f;
        c.edgeColour[k] = uint8_t(std::clamp(d, 0.0f, 1.0f) * 255.0f + 0.5f);
      }
    }
  }

  c.usePattern = opt("#hc97df45622d650a0") == "1";
  c.distAtten = opt("#h531fc242de59a9f5") == "1"; // (use_distance_atten: the decals' projection)
  c.distAttenSlot = c.distAtten ? slot("_p0") : -1;
  c.cullBack = culling == "back";
  c.alphaTest = opt("#h67661c80f0a69838") == "1";
  c.alphaRef = uint8_t(std::clamp(alphaRef, 0.0f, 1.0f) * 255.0f + 0.5f);
  // the translucent classes by the blend string: "blend", "trans" and the G-buffer one laid over (src x a + dst x
  // (1 - a)), "mul" multiplied (dst x src), "addmul" added and multiplied (src x a + dst x src, the only one writing
  // depth), "opaque" (or none) opaque, and any other string added (src x a + dst: "transadd"). The G-buffer kind
  // blends only colour there (keeps the target's alpha): ours have no G-buffer alpha to keep. Note: an older reading
  // had "blend" writing depth; the draw states say it doesn't. $TTYD_REMAKE_BLENDCLASS=0: "addmul" taken as added
  // and unknown strings as opaque, as before
  static const bool classes = [] {
    const char* e = std::getenv("TTYD_REMAKE_BLENDCLASS");
    return e == nullptr || e[0] != '0';
  }();
  const bool over = blend == "trans" || rtNameEq("#hf5b8b1e1aeb390c7", blend.c_str()) || blend == "blend";
  if (classes) {
    c.blend = over                                     ? Blend::Trans
              : blend == "mul"                         ? Blend::Mul
              : blend == "addmul"                      ? Blend::AddMul
              : blend.empty() || blend == "opaque"     ? Blend::Opaque
                                                       : Blend::Add;
  } else {
    c.blend = over                                     ? Blend::Trans
              : blend == "transadd" || blend == "addmul" ? Blend::Add
              : blend == "mul"                         ? Blend::Mul
                                                       : Blend::Opaque;
  }
  // the forward translucents (Q29): the archive decides; the class by the blend string, transadd and any other
  // string added
  c.forward = archive == "forward";
  c.fwdBlendString = blend == "blend";
  c.fwdClass = over ? 0 : blend == "mul" ? 2 : blend == "addmul" ? 3 : 1;
  c.fwdOpts = uint8_t((opt("#hea2439f0fe8bcdf7") == "1" ? 1 : 0) | (opt("#h30a65f986fbdb148") == "1" ? 2 : 0) |
                      (opt("#h5dfc146724dbe28b") == "1" ? 4 : 0) | (opt("#he53cf6558e2638b4") == "1" ? 8 : 0) |
                      (opt("#h824dc8e66d72ad4a") == "1" ? 16 : 0) | (opt("#h82ba33fe7768e333") == "1" ? 32 : 0) |
                      (opt("#habe3634274b82763") == "1" ? 64 : 0));
  // ---- the normal map (use_normal_map, port/include/port/remake_nmap_math.h): the _n0 sampler's texture, else the
  // first one named *_NM; use_normal_uv picks _u0 through texsrt2 or _u1 through #h6a3ba0e1d88d6fa0 (the parameter's mode,
  // scale, rotation and translation as our texsrt0's matrix)
  c.normalMap = opt("#habe3634274b82763") == "1";
  if (c.normalMap) {
    c.normalSlot = slot("_n0");
    for (size_t i = 0; c.normalSlot < 0 && i < tex.size(); i++) {
      if (tex[i].size() >= 3 && tex[i].compare(tex[i].size() - 3, 3, "_NM") == 0) {
        c.normalSlot = int(i);
      }
    }
    c.normalUv0 = opt("#hb3419e64c945000c") == "1";
    const char* want = c.normalUv0 ? "#h6a3ba3e1d88d74b9" : "#h6a3ba0e1d88d6fa0"; // (texsrt2, #h6a3ba0e1d88d6fa0)
    for (int k = 0; k < r.u16(o + 0x9E) && k < 256; k++) {
      const uint64_t e = pa + uint64_t(k) * 0x20;
      if (rtNameEq(want, r.str(r.u64(e + 8)).c_str()) && r.u8(e + 0x11) >= 24) {
        const uint64_t at = pv + r.u16(e + 0x12);
        rnmm::srtMatrix(r.f32(at + 4), r.f32(at + 8), r.f32(at + 12), r.f32(at + 16), r.f32(at + 20), c.normalSrt);
      }
    }
  }
  // ---- (the normal map)
  c.colourSlot = slot("_a0"); // (-1: none named so; the drawer keeps its own pick)
  // vertex colours: characters keep theirs; rooms and objects never multiply them (see the top)
  c.vtxColour = character && (assignsC0 || sa == 0);
  c.why = "surface";
  // forward/base without the sun shading option (193 opaque, the skies, backdrop mountains, clouds, lamps): the
  // remake draws texture x (1 + emission), no light. $TTYD_REMAKE_FWDLIT=1: lit
  static const bool fwdLit = [] {
    const char* e = std::getenv("TTYD_REMAKE_FWDLIT");
    return e != nullptr && e[0] == '1';
  }();
  if (!fwdLit && !character && archive == "forward" && program == "base" && opt("#hea2439f0fe8bcdf7") != "1") {
    c.unlit = true;
    c.why = "forward unlit";
  }

  // the baked map: _m0 when the options read it and it isn't the stand-in
  const int m0 = slot("_m0");
  // (each channel only when its option reads it: 204 occlusion-only maps (hei_00's StoneMonumentA/B) hold green 0, which
  // read as sun shadow halved them; $TTYD_REMAKE_BAKEBOTH=1 reads both channels whatever the options, the old way)
  static const bool both = [] {
    const char* e = std::getenv("TTYD_REMAKE_BAKEBOTH");
    return e != nullptr && e[0] == '1';
  }();
  c.bakeOcc = both || opt("#hcad8360e13e3a143") == "1";
  c.bakeShadow = both || opt("#h48a78f58381aabd9") == "1";
  if (m0 >= 0 && (c.bakeOcc || c.bakeShadow) && !has(tex[size_t(m0)], "Dummy")) {
    c.bakeSlot = m0;
  }
  c.bakeWant = m0 >= 0 && (c.bakeOcc || c.bakeShadow);
  // two bakes blended (the bake blend option: 255 materials, gor_00 20, tou_03 16, gon_11 11, end_00 9, the ships and the
  // houses' insides): _m0 is <name>_Bld1_MM, _l0 <name>_Bld2_MM, the second another lighting (end_00's curtain: red
  // 0..255 in Bld1, 171..255 in Bld2: lit). Every channel is read as _m0 + param_0f x (_l0 - _m0): the material's
  // param_0f at rest, the fades (a level-up's picked plate, a house door) moving it (DrawOpts::bakeBlend).
  // $TTYD_REMAKE_BAKEBLEND=0: _m0 alone whatever the mix (the old way); =2: _l0 alone, to see the other state
  static const char blendMode = [] {
    const char* e = std::getenv("TTYD_REMAKE_BAKEBLEND");
    return e != nullptr && (e[0] == '0' || e[0] == '2') ? e[0] : '1';
  }();
  // (the luminance map option: _m0's blue, the baked extra light; read only by the unlit plates' reading)
  c.bakeLum = opt("#h30726b9d9f64eaa8") == "1";
  if (blendMode != '0' && opt("#h2ee597fe9d3040bc") == "1") {
    const int l0 = slot("_l0");
    // (a blend whose maps carry the extra light alone keeps _m0 bound too: the lit stages read it as 1, no change)
    if (c.bakeSlot < 0 && blendMode == '1' && c.bakeLum && m0 >= 0 && !has(tex[size_t(m0)], "Dummy") && l0 >= 0 &&
        !has(tex[size_t(l0)], "Dummy")) {
      c.bakeSlot = m0;
    }
    if (c.bakeSlot >= 0 && l0 >= 0 && !has(tex[size_t(l0)], "Dummy")) {
      if (blendMode == '2') {
        c.bakeSlot = l0;
      } else {
        c.bakeBlendSlot = l0;
        c.bakeBlend = param0f;
      }
    }
  }
  // las_10's star tiles: the albedo's alpha cuts the stars, and through them shows _p0 (a rainbow wave pattern)
  if (rtNameEq("#hcfae8bfd45cf2e55", program.c_str())) {
    const int p0 = slot("_p0");
    if (p0 >= 0 && !has(tex[size_t(p0)], "Dummy")) {
      c.patternSlot = p0;
      c.why = "pattern through alpha";
    }
  }
  // the extended base archive's emissive program (95 materials: lit windows, signs, the Pianta Parlor's crowd-stand bulbs):
  // _p0, on the albedo's own UVs, marks where it glows (its alpha) and the colour painted in there. The
  // emission is that alpha x emission.x (up to 10 x the albedo), not the whole surface's: taken over the whole stand,
  // x 3.5-5, the deferred light blew the crowd stands out white
  if (rtNameEq("#h37ece27eac0612c8", archive.c_str()) && rtNameEq("#h867609274a06b4de", program.c_str())) {
    const int p0 = slot("_p0");
    if (p0 >= 0 && !has(tex[size_t(p0)], "Dummy")) {
      c.exEmitSlot = p0;
      c.why = "emission through its pattern";
    }
  }
  // mri's and win's aurora sheets (36: the grounds, win's mountain aurora sheet hedge sheen): the albedo's left half is
  // the rainbow ramp (two strips), its right half one flat grey, the base colour (win ground 52, mri ground 21,
  // ground 38, mri_00 and mountain aurora sheet 0: transadd adds only the sheen), its alpha the leaf-vine pattern; _p0
  // (Cmn_*_GroundA_Mask, a streaked grey, mean 176) the glint over the sheen; the vertex colour, where bound, on
  // the base too
  if (rtNameEq("#h7d152f10d9a07bb5", archive.c_str()) && rtNameEq("#h7d152f10d9a07bb5", program.c_str())) {
    const int p0 = slot("_p0"), d0 = slot("_d0");
    c.aurora = true;
    c.auroraGlint = p0 >= 0 && !has(tex[size_t(p0)], "Dummy");
    c.patternSlot = c.auroraGlint ? p0 : d0; // (d0: bound, unused, so the drawer runs the stages)
    c.vtxColour = assignsC0;
    c.why = "aurora sheet";
  }
  // tracing-paper leaves (mri's big tree, win's tree): _a0 holds R 206 and B 255 throughout, the shading in green and
  // the leaf (translucent, alpha to ~0.6) in alpha: white paper, layered see-through
  if (rtNameEq("#h9840d489ae87943e", archive.c_str())) {
    c.greenGrey = true;
    c.leafSun = opt("#hea2439f0fe8bcdf7") == "1";
    c.blend = Blend::Trans;
    c.why = "tracing paper";
  }
  // the paper pattern (the pattern option: 1363 materials; the gradation ramp 467, a 1x512 ramp white to black;
  // the battle back face pattern 410; the crosshatches 117, nok_00's river crosshatch grey 189..255): _p0 on the fourth
  // UVs (_u3: nok_00 river's run -12..14, 25 repeats across the river where its _u0 picks one swatch of an 8x8
  // four-colour river texture, which drew as flat cyan; aji_00 wall's 0..0.95 a wall-high gradation; gor_01's Ground
  // copies _u0). Where the pattern is black the surface takes the material's pattern colour, the pattern's colour: the
  // "?" block's question-mark pattern (a black "?" on white, u 0..3 round the block) with pattern colour (0.95, 0.90, 0.58) is the cream
  // "?" of the remake's own render (a gallery picture), and the badge block's same "?" with (0.86, 0.53,
  // 0.56) its pink one; the frost pattern white, keyhole pattern black, the gradations and dirt maps near-black (pattern colour is 0.3
  // grey, unused, in 8120 materials without the option). So: lerp(pattern colour lit, result, pattern).
  // Drawn by default only for the marks printed on the common blocks and locks (question-mark pattern, keyhole pattern: las_19's "?"
  // block drew blank); the ramps and dirt (walls, floors, battle backs) wait for captures: $TTYD_REMAKE_PATTERN=1 draws
  // every one, =0 none
  static const int patternMode = [] {
    const char* e = std::getenv("TTYD_REMAKE_PATTERN");
    return e == nullptr || e[0] == 0 ? 2 : e[0] == '0' ? 0 : std::strcmp(e, "marks") == 0 ? 1 : 2;
  }();
  // (Q20d: every base/base material with the pattern option takes the lerp, its pattern's red through the contrast
  // curve; $TTYD_REMAKE_PATTERN=marks the blocks' marks alone, the old default; =0 none)
  if (patternMode != 0 && !character && c.program == "base/base" && c.patternSlot < 0 && !c.aurora &&
      opt("#hc97df45622d650a0") == "1") {
    const int p0 = slot("_p0");
    if (p0 >= 0 && !has(tex[size_t(p0)], "Dummy") &&
        (patternMode == 2 || rtNameEq("#h791ae3406b2707ae", tex[size_t(p0)].c_str()) ||
         rtNameEq("#hab87cf7c44cbb4bc", tex[size_t(p0)].c_str()))) {
      c.mulPatternSlot = p0;
    }
  }
  // the paper edge (the edge option: 6683 materials, 6531 of them base/base): the third UVs (_u2) put each vertex at
  // u ~0.2 or ~0.77 of the common edge texture (graphics/textures/common/default.bntx: 8x8, its left half 0, its right half 1).
  // The white ones are the paper's cut edge: on thin pieces (aaa_00's bed sheets, hei_00's ground sheet) their normals
  // lie across the sheet's thin axis (|n . thin| ~0.1), the black ones' along it (~0.8..1; scratch mat8/edgeuv.py).
  // Vertex colours are the same on both, so the edge's colour is the parameter edge_color. $TTYD_REMAKE_EDGE=1 draws
  // it (A/B, off until captures judge it)
  // (Q20c: the option alone selects the edge test, on the third UVs' u >= 0.5; _e0 is never read)
  // (the forward programs (glass, water) bind no edge input though their options carry the option: left out)
  if (edgeOn() && !character && archive != "decal" && program.rfind("forward/", 0) != 0 &&
      opt("#h25f054ccbc96bbe4") == "1") {
    c.edge = true;
  }
  if (archive == "decal") {
    c.cullBack = false;
    c.bakeSlot = -1;
    c.bakeBlendSlot = -1;
    c.bakeWant = false;
    const bool dummyA = c.colourSlot < 0 || has(tex[size_t(c.colourSlot)], "Dummy");
    if (program == "light" || rtNameEq("#hd38b81de52e26188", program.c_str())) {
      c.kind = Kind::DecalAdd;
      c.blend = Blend::Add;
      c.unlit = true;
      c.why = "decal adds light";
    } else if (program == "shadow" || program == "occlusion" || rtNameEq("#hde43b634628fde01", program.c_str())) {
      c.kind = Kind::DecalMul;
      c.blend = Blend::Mul;
      c.unlit = true;
      c.why = "decal darkens";
    } else if (program == "multimap" || rtNameEq("#h23eedb6d01b0cd55", program.c_str())) {
      c.kind = Kind::DecalMM;
      c.blend = Blend::Mul;
      c.unlit = true;
      c.colourSlot = m0 >= 0 ? m0 : c.colourSlot;
      c.why = "decal bakes shadow";
      // the flat ones (aji_03's a decal: R 129..140, G 255 throughout) come with the decay ramp in _p0, a 256x1
      // ramp from 1 down to 0: the soft footprint the flat map lacks; the shaped ones (the pipe object's mouths, aji_03's
      // fence shadow) come with the dummy pattern stand-in. Read here as a falloff from the decal's middle (radial
      // in its quad: GUESS at the ramp's coordinate; the shader isn't in the dump); $TTYD_REMAKE_DECAY=0 leaves it
      static const bool decayOff = [] {
        const char* e = std::getenv("TTYD_REMAKE_DECAY");
        return e != nullptr && e[0] == '0';
      }();
      const int p0 = slot("_p0");
      c.decay = !decayOff && p0 >= 0 && has(tex[size_t(p0)], "DecalDecay");
      if (m0 < 0 || has(tex[size_t(m0)], "Dummy")) {
        c.kind = Kind::Hidden;
        c.why = "decal map is a stand-in";
      }
    } else if (program == "base" || program == "detail") {
      c.kind = Kind::DecalAlbedo;
      c.blend = Blend::Trans;
      c.why = "decal picture";
    } else {
      c.kind = Kind::Hidden; // kururin and anything new: not drawn by us
      c.why = "decal of its own kind";
    }
    if (c.kind != Kind::DecalMM && dummyA && c.kind != Kind::Hidden) {
      c.kind = Kind::Hidden; // (normal-only details; their colour slot is the stand-in)
      c.why = "decal has no picture";
    }
  } else if (program == "meshfog") {
    c.kind = Kind::Fog;
    c.why = "fog card";
  } else if (program == "clearcolor") {
    c.kind = Kind::Cover;
    c.why = "backdrop cover";
  } else if (archive == "basic" && program == "basic") {
    c.kind = Kind::Hidden;
    c.why = "grass boxes";
  } else if (sa == 0 && nRi == 0 && !character) {
    c.kind = Kind::Hidden;
    c.why = "no shader";
  }
  // the battle theatre's lighting rig (Mobj_StgIllumination*_btl): its glass and bulb colours (Mt_Glass_Cover,
  // Mt_Glass_Cover2, Mt_StgPurple, Mt_StgYellow) are forward translucent, lit by the stage like its frame
  // (Mt_StgBlack, an ordinary opaque surface by the rules above), with no emission: the bulbs' glow is their colour
  // and their animations. Without the sun shading option the forward unlit rule above would draw them as painted,
  // bright in the level-up's dark. $TTYD_REMAKE_RIGGLASS=0: as the rules above leave them
  static const bool rigGlass = [] {
    const char* e = std::getenv("TTYD_REMAKE_RIGGLASS");
    return !(e != nullptr && e[0] == '0');
  }();
  if (rigGlass && !character && c.kind == Kind::Surface && archive == "forward" &&
      (rtNameEq("#h9854d9a66b279eeb", name.c_str()) || rtNameEq("#hffccaec81452eabb", name.c_str()) ||
       rtNameEq("#h5e64f4cda1472971", name.c_str()) || rtNameEq("#he8e0be5da9f80a87", name.c_str()))) {
    c.unlit = false;
    c.blend = Blend::Trans;
    c.why = "stage rig glass";
  }
  return c;
}

bool decalMulOn() {
  static const bool on = [] {
    const char* e = std::getenv("TTYD_REMAKE_DECALMUL");
    return e != nullptr && e[0] == '1';
  }();
  return on;
}

namespace {
float sDecalI = 1.0f; // the next decal's intensity (decalIntensityNext)
}
void decalIntensityNext(float i) { sDecalI = std::max(i, 0.0f); }

void decalStages(const Class& c, GXColor post, int sunEighths) {
  auto common = [](int st) {
    GXSetTevDirect(GXTevStageID(st));
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevKAlphaSel(GXTevStageID(st), GX_TEV_KASEL_1);
  };
  // the opacity in eighths (the TEV's fixed konst fractions)
  static const GXTevKColorSel kFrac[9] = {GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_4, GX_TEV_KCSEL_3_8,
                                          GX_TEV_KCSEL_1_2, GX_TEV_KCSEL_5_8, GX_TEV_KCSEL_3_4, GX_TEV_KCSEL_7_8,
                                          GX_TEV_KCSEL_1};
  const GXTevKColorSel op = kFrac[std::clamp(int(c.opacity * 8.0f + 0.5f), 0, 8)];
  GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
  GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
  GXSetNumTexGens(1);
  GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  if (c.kind == Kind::DecalMul) {
    // lerp(1, picture's red, opacity): a white-backed shadow (one-channel pictures hold it in red)
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE0, op);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ONE, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    common(0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
    // a shadow decal lowers the sun's shadow input and an occlusion decal the baked occlusion, before the lighting:
    // the shadow darkens only the sun's share of the light (sunEighths), the occlusion the rest, as bakeStage splits
    // a lit shape's bake. Both took the whole colour. Other programs as before.
    // $TTYD_REMAKE_DECALMUL_SHARE=0: the whole colour, as before
    static const bool shareOn = [] {
      const char* e = std::getenv("TTYD_REMAKE_DECALMUL_SHARE");
      return e == nullptr || e[0] != '0';
    }();
    const int ks = std::clamp(sunEighths, 0, 8);
    const int share = !shareOn                             ? 8
                      : c.program == "decal/shadow"        ? ks
                      : c.program == "decal/occlusion"     ? 8 - ks
                                                           : 8;
    if (share < 8) {
      // lerp(1, that, share)
      GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevKColorSel(GX_TEVSTAGE1, kFrac[share]);
      GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ONE, share == 0 ? GX_CC_ONE : GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
      common(1);
      GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
    GXSetNumTevStages(share < 8 ? 2 : 1);
  } else if (c.kind == Kind::DecalMM) {
    // the map's occlusion (red) x shadow (green), then lerp(1, that, opacity)
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    // ($TTYD_REMAKE_MMR=0 leaves the red out: if the remake's occlusion only dims the ambient, R x G overdarkens. A
    // guess either way)
    static const bool mmR = [] {
      const char* e = std::getenv("TTYD_REMAKE_MMR");
      return e == nullptr || e[0] != '0';
    }();
    // lighting #9: the shadow (green) darkens the sun's share of the light only and the occlusion (red) the rest,
    // shadow x Ks + occlusion x Ka, as bakeStage does a lit shape's bake. R x G took both to 0 where the sun's
    // shadow fell in the open: moo_01's long black wedge from the big rock, tou_06's black polygon under the stairs
    // (r60_r3dmap2), none of them in the remake. $TTYD_REMAKE_DECALSPLIT=0: R x G (the old way)
    static const bool split = [] {
      const char* e = std::getenv("TTYD_REMAKE_DECALSPLIT");
      return e == nullptr || e[0] != '0';
    }();
    if (split) {
      const int ks = std::clamp(sunEighths, 0, 8), ka = 8 - ks;
      // PREV = shadow x Ks
      GXSetTevKColorSel(GX_TEVSTAGE0, kFrac[ks]);
      GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, ks == 0 ? GX_CC_ZERO : GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
      common(0);
      GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP2);
      // PREV += occlusion x Ka (no occlusion read: Ka)
      GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
      GXSetTevKColorSel(GX_TEVSTAGE1, kFrac[ka]);
      if (ka == 0) {
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
      } else {
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, mmR ? GX_CC_TEXC : GX_CC_ONE, GX_CC_KONST, GX_CC_CPREV);
      }
      common(1);
      GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP1);
    } else {
      GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, mmR ? GX_CC_TEXC : GX_CC_ONE);
      common(0);
      GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
      GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
      GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
      common(1);
      GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP2);
    }
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE2, op);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ONE, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    common(2);
    GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
    if (c.decay) {
      // lerp(1, that, footprint): the decay ramp as a weight from the quad's middle (the drawer binds it on TEXMAP5)
      GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD0, GX_TEXMAP5, GX_COLOR_NULL);
      GXSetTevColorIn(GX_TEVSTAGE3, GX_CC_ONE, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
      common(3);
      GXSetTevSwapMode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP1);
    }
    GXSetNumTevStages(c.decay ? 4 : 3);
  } else if (c.kind == Kind::DecalAdd && decalMulOn()) {
    // a light decal's colour for the frame to be multiplied by (the drawer's blend): the picture x its alpha x the
    // material's opacity x the room's post colour, at half (the blend doubles it). REMAKE_GAP(12.6): its intensity
    // (the first #h0e31ec3668d93a34 value), the script's apply rate, the pixel's diffuse albedo and the shadow and AO terms
    // are not in it: the intensity and rate are not read (1 here), and the albedo, shadow and AO are the lit
    // frame's own under a GX blend
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
    common(0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_DIVIDE_2, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE1, op);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    common(1);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    const bool p = postHeld() || post.r != 0xFF || post.g != 0xFF || post.b != 0xFF;
    if (p) {
      GXSetTevKColor(GX_KCOLOR0, post);
      GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevKColorSel(GX_TEVSTAGE2, GX_TEV_KCSEL_K0);
      GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
      common(2);
      GXSetTevSwapMode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
    GXSetNumTevStages(p ? 3 : 2);
  } else if (c.kind == Kind::DecalAdd) {
    // the picture x opacity x the room's post colour, added
    // Linear: the remake adds texture x intensity in linear light to the lit frame's linear light (frame + albedo x
    // T); ours multiplies the drawn (display-encoded) frame by 1 + the colour, the drawer's (DSTCLR, ONE) blend. The
    // picture as stored is display-encoded, so x its intensity in display values a faint channel came out far too
    // strong against the strong one (rsh_04's night pillar decal, linear (0.001, 0.006, 0.112) x 30, drew x (1.16,
    // 1.4, 2): cyan, where the remake's floor turns blue). The frame wants 1 + colour = (1 + T)^(1/2.2) for a linear
    // gain of 1 + T; T is the picture squared (its linear light, near enough) x the intensity, and (1 + T)^(1/2.2) -
    // 1 is taken as 0.4 T (ours: within a tenth from T 0 to 1, clamped at 1 past T 2.5). REMAKE_GAP(12.6): the
    // shadow reception (#h0e31ec3668d93a34 entry 10) is not read here: the frame's own shadow always weighs the decal, as
    // a reception of 1 (every rsh_04 light decal's); one of 0 still fades in shadow
    // $TTYD_REMAKE_DECALLINEAR=0: the picture x intensity as stored, as before
    static const bool linearOn = [] {
      const char* e = std::getenv("TTYD_REMAKE_DECALLINEAR");
      return e == nullptr || e[0] != '0';
    }();
    if (linearOn) {
      // stage 0: the picture squared (alpha: its alpha); stage 1: x its alpha
      GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
      GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXC, GX_CC_ZERO);
      common(0);
      GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
      GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
      GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_APREV, GX_CC_ZERO);
      common(1);
      GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
      GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
      // x 0.4 x its opacity x its intensity: the fraction first (a konst eighth, a scale of 1, 2 or 4), then up to
      // two more x 4 (the colour stops at 1 after each stage)
      float r = std::min(0.4f * c.opacity * sDecalI, 64.0f);
      sDecalI = 1.0f;
      int fours = 0;
      while (r > 4.0f && fours < 2) {
        r /= 4.0f;
        fours++;
      }
      const int sc = r > 2.0f ? 4 : r > 1.0f ? 2 : 1;
      int n = 2;
      auto scaleStage = [&](GXTevKColorSel ks, int scale) {
        GXSetTevOrder(GXTevStageID(n), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevKColorSel(GXTevStageID(n), ks);
        GXSetTevColorIn(GXTevStageID(n), GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
        common(n);
        GXSetTevColorOp(GXTevStageID(n), GX_TEV_ADD, GX_TB_ZERO,
                        scale == 4 ? GX_CS_SCALE_4 : scale == 2 ? GX_CS_SCALE_2 : GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GXTevStageID(n), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevSwapMode(GXTevStageID(n), GX_TEV_SWAP0, GX_TEV_SWAP0);
        n++;
      };
      const int eighths = std::clamp(int(r / float(sc) * 8.0f + 0.5f), 0, 8);
      if (eighths == 0) {
        // (an intensity of 0, BedFrame's: nothing added)
        GXSetTevOrder(GXTevStageID(n), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(GXTevStageID(n), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        common(n);
        GXSetTevAlphaIn(GXTevStageID(n), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevSwapMode(GXTevStageID(n), GX_TEV_SWAP0, GX_TEV_SWAP0);
        n++;
        fours = 0;
      } else if (eighths < 8 || sc > 1) {
        scaleStage(kFrac[eighths], sc);
      }
      for (int f = 0; f < fours; f++) {
        scaleStage(GX_TEV_KCSEL_1, 4);
      }
      const bool p = postHeld() || post.r != 0xFF || post.g != 0xFF || post.b != 0xFF;
      if (p) {
        GXSetTevKColor(GX_KCOLOR0, post);
        scaleStage(GX_TEV_KCSEL_K0, 1);
      }
      GXSetNumTevStages(u8(n));
      return;
    }
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO); // (its alpha weighs it)
    common(0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    // x its opacity x its intensity: a konst eighth, then a scale of 1, 2 or 4 (the colour stops at 1)
    const float k = std::min(c.opacity * sDecalI, 4.0f);
    sDecalI = 1.0f;
    const int sc = k > 2.0f ? 4 : k > 1.0f ? 2 : 1;
    int n = 1;
    if (k < 0.999f || sc > 1) {
      GXSetTevOrder(GXTevStageID(n), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevKColorSel(GXTevStageID(n), kFrac[std::clamp(int(k / float(sc) * 8.0f + 0.5f), 0, 8)]);
      GXSetTevColorIn(GXTevStageID(n), GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
      common(n);
      GXSetTevColorOp(GXTevStageID(n), GX_TEV_ADD, GX_TB_ZERO,
                      sc == 4 ? GX_CS_SCALE_4 : sc == 2 ? GX_CS_SCALE_2 : GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      GXSetTevAlphaIn(GXTevStageID(n), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
      GXSetTevSwapMode(GXTevStageID(n), GX_TEV_SWAP0, GX_TEV_SWAP0);
      n++;
    }
    const bool p = postHeld() || post.r != 0xFF || post.g != 0xFF || post.b != 0xFF;
    if (p) {
      GXSetTevKColor(GX_KCOLOR0, post);
      GXSetTevOrder(GXTevStageID(n), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevKColorSel(GXTevStageID(n), GX_TEV_KCSEL_K0);
      GXSetTevColorIn(GXTevStageID(n), GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
      common(n);
      GXSetTevAlphaIn(GXTevStageID(n), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
      GXSetTevSwapMode(GXTevStageID(n), GX_TEV_SWAP0, GX_TEV_SWAP0);
      n++;
    }
    GXSetNumTevStages(u8(n));
  }
}

// the decals' post stage drawn always, white when nothing darkens (as the drawer's, remake_3d.cpp postStageOn): a
// house door's blend to black gave every decal in view a new pipeline at once. $TTYD_REMAKE_POSTHELD=0: as before
bool postHeld() {
  static const bool held = [] {
    const char* e = std::getenv("TTYD_REMAKE_POSTHELD");
    return e == nullptr || e[0] != '0';
  }();
  return held;
}

void restore(int baseStages) {
  GXSetNumTexGens(1);
  GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
  GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
  GXSetTevDirect(GX_TEVSTAGE0);
  GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
  if (baseStages >= 2) {
    // the drawer's post stage (its colour still in K0)
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
  }
  GXSetNumTevStages(u8(std::max(1, baseStages)));
}

int patternStage(int st) {
  // PREV = lerp(pattern, PREV, APREV) (the pattern as painted: the stars glow); alpha 1
  GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD0, GX_TEXMAP4, GX_COLOR_NULL);
  GXSetTevColorIn(GXTevStageID(st), GX_CC_TEXC, GX_CC_CPREV, GX_CC_APREV, GX_CC_ZERO);
  GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
  GXSetTevKAlphaSel(GXTevStageID(st), GX_TEV_KASEL_1);
  GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(GXTevStageID(st));
  GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP0);
  return 1;
}

int mulPatternStage(int st, bool bake) {
  // REG2 = the pattern's colour (KCOLOR2, the drawer's: pattern colour x the post colour) x the lit channel; then
  // PREV = lerp(REG2, PREV, pattern) (the pattern's RGB: black takes the colour; alpha kept)
  if (!bake) {
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  }
  GXSetTexCoordGen(GX_TEXCOORD4, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTexCoordGen(GX_TEXCOORD5, GX_TG_MTX2x4, GX_TG_TEX2, GX_IDENTITY);
  GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
  GXSetTevKColorSel(GXTevStageID(st), GX_TEV_KCSEL_K2);
  GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_RASC, GX_CC_KONST, GX_CC_ZERO);
  GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
  GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(GXTevStageID(st));
  GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP0);
  const int s2 = st + 1;
  GXSetTevOrder(GXTevStageID(s2), GX_TEXCOORD5, GX_TEXMAP6, GX_COLOR_NULL);
  GXSetTevColorIn(GXTevStageID(s2), GX_CC_C2, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
  GXSetTevAlphaIn(GXTevStageID(s2), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXSetTevColorOp(GXTevStageID(s2), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(GXTevStageID(s2), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(GXTevStageID(s2));
  GXSetTevSwapMode(GXTevStageID(s2), GX_TEV_SWAP0, GX_TEV_SWAP0);
  return 2;
}

bool edgeOn() {
  // (Q20c: the remake draws the edge wherever the option says; $TTYD_REMAKE_EDGE=0 leaves it off)
  static const bool on = [] {
    const char* e = std::getenv("TTYD_REMAKE_EDGE");
    return e == nullptr || e[0] != '0';
  }();
  return on;
}

bool edgeMul() {
  static const bool mul = [] {
    const char* e = std::getenv("TTYD_REMAKE_EDGE");
    return e != nullptr && std::strcmp(e, "mul") == 0;
  }();
  return mul;
}

int edgeStages(int st, bool mul) {
  GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX3, GX_IDENTITY);
  // REG2 = KCOLOR1 x (the lit channel, or the result so far)
  GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, mul ? GX_COLOR_NULL : GX_COLOR0A0);
  GXSetTevKColorSel(GXTevStageID(st), GX_TEV_KCSEL_K1);
  GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, mul ? GX_CC_CPREV : GX_CC_RASC, GX_CC_KONST, GX_CC_ZERO);
  GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
  GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(GXTevStageID(st));
  GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP0);
  // PREV = lerp(PREV, REG2, the mask)
  GXSetTevOrder(GXTevStageID(st + 1), GX_TEXCOORD1, GX_TEXMAP5, GX_COLOR_NULL);
  GXSetTevColorIn(GXTevStageID(st + 1), GX_CC_CPREV, GX_CC_C2, GX_CC_TEXC, GX_CC_ZERO);
  GXSetTevAlphaIn(GXTevStageID(st + 1), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXSetTevColorOp(GXTevStageID(st + 1), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(GXTevStageID(st + 1), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(GXTevStageID(st + 1));
  GXSetTevSwapMode(GXTevStageID(st + 1), GX_TEV_SWAP0, GX_TEV_SWAP0);
  return 2;
}

int auroraStages(int st, bool vertexColour, bool glint) {
  // stage 0: the lit channel (the vertex colour's where bound) times the base, the albedo's right half: one flat
  // grey (win ground 52, mri 21/38, mri_00 and win's mountain aurora sheet 0), read at u 0.75 whatever the UVs (they
  // tile the whole picture). Drawn without it, the transadd hedge sheen (win_00..06 mountain aurora sheet) added a
  // quarter of the light over the hedges, and the grounds took the vertex colour (mri_03 yellow 0.67) or a quarter
  // of the light as their colour. $TTYD_REMAKE_AURORABASE=0: the old way (the channel alone, or a quarter of it)
  static const bool oldBase = [] {
    const char* e = std::getenv("TTYD_REMAKE_AURORABASE");
    return e != nullptr && e[0] == '0';
  }();
  if (oldBase) {
    if (vertexColour) {
      GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    } else {
      GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_1_4);
      GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_KONST, GX_CC_ZERO);
    }
  } else {
    Mtx base = {{0.0f, 0.0f, 0.0f, 0.75f}, {0.0f, 0.0f, 0.0f, 0.5f}, {0.0f, 0.0f, 1.0f, 0.0f}};
    GXLoadTexMtxImm(base, GX_TEXMTX4, GX_MTX2x4);
    GXSetTexCoordGen(GX_TEXCOORD5, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX4);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD5, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
  }
  GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
  GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
  if (oldBase) {
    GXSetTexCoordGen(GX_TEXCOORD5, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY); // (generated, unused)
  }
  // REG2 = the pattern mask (_a0's alpha) x the sheen's strength. The remake's own render of mri_00 (a gallery
  // picture) shows dark leaves with a soft rainbow drifting slowly across the floor, not every leaf in
  // full colour (r60_matastc A4: far too strong): $TTYD_REMAKE_AURORA=<eighths> (default 3; 8 = the old full add),
  // $TTYD_REMAKE_AURORAF=<ramp cycles per unit along u + v> (default 0.25; the old 2)
  static const int eighths = [] {
    const char* e = std::getenv("TTYD_REMAKE_AURORA");
    return e != nullptr && e[0] != '\0' ? std::clamp(std::atoi(e), 0, 8) : 3;
  }();
  static const float freq = [] {
    const char* e = std::getenv("TTYD_REMAKE_AURORAF");
    return e != nullptr && e[0] != '\0' ? float(std::atof(e)) : 0.25f;
  }();
  static const GXTevKColorSel kFrac[9] = {GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_4, GX_TEV_KCSEL_3_8,
                                          GX_TEV_KCSEL_1_2, GX_TEV_KCSEL_5_8, GX_TEV_KCSEL_3_4, GX_TEV_KCSEL_7_8,
                                          GX_TEV_KCSEL_1};
  GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
  GXSetTevKColorSel(GXTevStageID(st), kFrac[eighths]);
  GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_TEXA, GX_CC_KONST, GX_CC_ZERO);
  GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
  GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(GXTevStageID(st));
  GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP0);
  // the glint: REG2 x 2 x _p0 (Cmn_win/ground mask: vertical streaks of grey, 11..255, mean 176), on the first
  // UVs (TEXCOORD0: the ground's 1..17 across, the streaks tiled 16 times along the floor): the remake's gallery
  // (a gallery picture, win_00) shows the leaves glinting in sparkles and streaks, not one even sheen. x2 keeps the
  // mean strength near the old (2 x 0.69). A guess at the combine. $TTYD_REMAKE_AURORAGLINT=0: no glint
  static const bool glintOff = [] {
    const char* e = std::getenv("TTYD_REMAKE_AURORAGLINT");
    return e != nullptr && e[0] == '0';
  }();
  int n = 0;
  if (glint && !glintOff) {
    const GXTevStageID g = GXTevStageID(st + 1);
    GXSetTevOrder(g, GX_TEXCOORD0, GX_TEXMAP4, GX_COLOR_NULL);
    GXSetTevColorIn(g, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
    GXSetTevAlphaIn(g, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(g, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVREG2);
    GXSetTevAlphaOp(g, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevDirect(g);
    GXSetTevSwapMode(g, GX_TEV_SWAP0, GX_TEV_SWAP0);
    n = 1;
  }
  st += n;
  // PREV += the rainbow ramp (_a0's RGB, its left strip) x REG2: indexed along the surface (TEXCOORD4: u fixed at the
  // strip, v running with u + v), where the remake indexes it by the view (a guess at its shimmer, still)
  Mtx ramp = {{0.0f, 0.0f, 0.0f, 0.125f}, {freq, freq, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}};
  GXLoadTexMtxImm(ramp, GX_TEXMTX3, GX_MTX2x4);
  GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTexCoordGen(GX_TEXCOORD4, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX3);
  GXSetTevOrder(GXTevStageID(st + 1), GX_TEXCOORD4, GX_TEXMAP0, GX_COLOR_NULL);
  GXSetTevColorIn(GXTevStageID(st + 1), GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_CPREV);
  GXSetTevAlphaIn(GXTevStageID(st + 1), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
  GXSetTevColorOp(GXTevStageID(st + 1), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(GXTevStageID(st + 1), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevDirect(GXTevStageID(st + 1));
  GXSetTevSwapMode(GXTevStageID(st + 1), GX_TEV_SWAP0, GX_TEV_SWAP0);
  return 2 + n;
}

bool bakeOn() {
  static const bool off = envOn("TTYD_REMAKE_NOBAKE");
  return !off;
}

bool bakeRgbOn() {
  static const bool v = [] {
    const char* e = std::getenv("TTYD_REMAKE_BAKERGB");
    return e == nullptr || e[0] != '0';
  }();
  return v && bakeOn();
}

namespace {

// the bake blend the drawer set for the next bake stages (bakeBlendNext), taken by them
struct BlendNext {
  GXTexObj* l0 = nullptr;
  float w = 0.0f;
  bool unlit = false;
  bool lum = false;
};
BlendNext sBlendNext;

BlendNext takeBlend() {
  const BlendNext b = sBlendNext;
  sBlendNext = BlendNext{};
  return b;
}

// a blend between the two maps to draw (an unlit shape always comes here: its reading differs)
bool blendWanted(const BlendNext& b) { return b.unlit || (b.l0 != nullptr && b.w > 0.0f && b.w < 1.0f); }

// the bake blend's stages (bakeBlendNext): both maps read once each, through swap table 3, which puts the sun
// visibility (green) in the alpha and the occlusion (red; unlit: the extra light, blue) in the colour, so one register
// (REG2: colour and alpha) holds both mixed channels:
//   REG2 = _m0; REG2 = lerp(REG2, _l0, w) (w: REG0's alpha);
//   lit: REG2 = lerp(occlusion, sun visibility, ks), the same split as bakeStageRgb's; unlit: REG2 = G + B (clamped);
//   PREV x REG2
int blendStages(int st, bool occ, bool shadow, GXColor ks, const BlendNext& b) {
  const uint8_t w = uint8_t(std::clamp(b.w, 0.0f, 1.0f) * 255.0f + 0.5f);
  GXSetTevColor(GX_TEVREG0, GXColor{ks.r, ks.g, ks.b, w});
  const GXTevColorChan c = b.unlit ? GX_CH_BLUE : GX_CH_RED;
  GXSetTevSwapModeTable(GX_TEV_SWAP3, c, c, c, GX_CH_GREEN);
  GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY); // (unused: TEXCOORD3 is ours)
  GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY);
  const bool mix = b.l0 != nullptr && w > 0;
  if (mix) {
    GXLoadTexObj(b.l0, GX_TEXMAP2);
  }
  const int st0 = st;
  auto read = [&](GXTexMapID map, bool first) {
    const GXTevStageID s = GXTevStageID(st++);
    GXSetTevDirect(s);
    GXSetTevOrder(s, GX_TEXCOORD3, map, GX_COLOR_NULL);
    if (first) {
      GXSetTevColorIn(s, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
      GXSetTevAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    } else {
      GXSetTevColorIn(s, GX_CC_C2, GX_CC_TEXC, GX_CC_A0, GX_CC_ZERO);
      GXSetTevAlphaIn(s, GX_CA_A2, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    }
    GXSetTevColorOp(s, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    GXSetTevAlphaOp(s, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2); // (PREV's alpha kept)
    GXSetTevSwapMode(s, GX_TEV_SWAP0, GX_TEV_SWAP3);
  };
  auto tail = [](int s0, GXTevColorArg a, GXTevColorArg bb, GXTevColorArg cc, GXTevColorArg d, GXTevRegID out) {
    const GXTevStageID s = GXTevStageID(s0);
    GXSetTevDirect(s);
    GXSetTevOrder(s, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(s, a, bb, cc, d);
    GXSetTevColorOp(s, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, out);
    GXSetTevAlphaIn(s, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(s, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(s, GX_TEV_SWAP0, GX_TEV_SWAP0);
  };
  read(GX_TEXMAP3, true);
  if (mix) {
    read(GX_TEXMAP2, false);
  }
  if (b.unlit) {
    // REG2 = B + G, up to 1 (the remake's baked visibility, min(G + B, 1); an option off: G 1, B 0). REMAKE_GAP(12.4):
    // the remake lights the plates in its deferred pass; drawn unlit here, the map's visibility alone stands for it
    tail(st++, GX_CC_ZERO, shadow ? GX_CC_A2 : GX_CC_ONE, GX_CC_ONE, b.lum ? GX_CC_C2 : GX_CC_ZERO, GX_TEVREG2);
  } else {
    // REG2 = occlusion x (1 - ks) + sun visibility x ks (an option off reads 1)
    tail(st++, occ ? GX_CC_C2 : GX_CC_ONE, shadow ? GX_CC_A2 : GX_CC_ONE, GX_CC_C0, GX_CC_ZERO, GX_TEVREG2);
  }
  // PREV x REG2
  tail(st++, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C2, GX_CC_ZERO, GX_TEVPREV);
  return st - st0;
}

} // namespace

void bakeBlendNext(GXTexObj* l0, float w, bool unlit, bool lum) { sBlendNext = BlendNext{l0, w, unlit, lum}; }

int bakeStageRgb(int st, bool occ, bool shadow, GXColor ks, float visScale, bool lum, float boostK) {
  const BlendNext blend = takeBlend();
  if (!bakeOn()) {
    return 0;
  }
  if (blendWanted(blend)) {
    if (blend.unlit || !(shadow && visScale > 1.001f)) {
      return blendStages(st, occ, shadow, blend.unlit ? GXColor{0xFF, 0xFF, 0xFF, 0xFF} : ks, blend);
    }
    // REMAKE_GAP(2.4): a mix in a room with baked light headroom (the decode below): no register is left for both,
    // so the mix steps at a half (the second map from w 0.5)
    if (blend.w >= 0.5f) {
      GXLoadTexObj(blend.l0, GX_TEXMAP3);
    }
  }
  // the decode (visScale > 1): REG2 = the shadow read x visScale, up to 1, first (REG0's alpha: a quarter of it, x 4)
  const bool decode = shadow && visScale > 1.001f;
  const int st0 = st;
  if (decode) {
    GXSetTevColor(GX_TEVREG0, GXColor{ks.r, ks.g, ks.b, u8(std::clamp(visScale * 0.25f, 0.0f, 1.0f) * 255.0f + 0.5f)});
  }
  // light' = ambient x occlusion + sun x shadow, per channel. bakeStage's one number (Ks from the luma) took the
  // sun's hue into the shade: dou_08's yellow-green low sun (0.7 0.8 0.3) over blue probes (0.10 0.25 1.51) left a
  // Ka share of the sun on every shadowed rock (olive, where the remake's grotto, gallery dou_09, is brown rock in
  // blue light); rsh_04's orange evening sun reddened its shaded walls the same way. With ks per channel the shade
  // keeps the ambient's colour exactly at full face (N.L 1), lit pixels are as before.
  // REG2 = shadow x ks + occlusion x (1 - ks) (ks: REG0's constant); PREV x REG2
  if (!decode) {
    GXSetTevColor(GX_TEVREG0, GXColor{ks.r, ks.g, ks.b, 0xFF});
  }
  GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
  GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
  GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY); // (unused: TEXCOORD3 is ours)
  GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY);
  auto common = [](int s) {
    GXSetTevDirect(GXTevStageID(s));
    GXSetTevAlphaIn(GXTevStageID(s), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(GXTevStageID(s), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  };
  if (decode) {
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_ZERO);
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_4, GX_TRUE, GX_TEVREG2);
    common(st);
    GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP2);
    st++;
  }
  // the luminance map (the blue): REG2 = min(G + B, 1) (Vbake), REG2's alpha = max(0, G + B - 1) (b), read through
  // swap tables 2 (all green) and 3 (all blue)
  static const bool lumOff = [] {
    const char* e = std::getenv("TTYD_REMAKE_LUMMAP");
    return e != nullptr && e[0] == '0';
  }();
  const bool lumRead = lum && shadow && !decode && !lumOff;
  const bool boost = lumRead && boostK > 0.004f;
  if (lumRead) {
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN);
    GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE);
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
    GXSetTevDirect(GXTevStageID(st));
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP2);
    st++;
    // (colour: G + B, up to 1; alpha: B - (1 - G))
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
    GXSetTevDirect(GXTevStageID(st));
    GXSetTevColorIn(GXTevStageID(st), GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C2);
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    GXSetTevKAlphaSel(GXTevStageID(st), GX_TEV_KASEL_1);
    GXSetTevAlphaIn(GXTevStageID(st), GX_CA_KONST, GX_CA_ZERO, GX_CA_A2, GX_CA_TEXA);
    GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP3);
    st++;
    if (boost) {
      // REG2's alpha = b x the lift (a konst eighth x a scale of 1, 2 or 4), unclamped
      static const GXTevKAlphaSel kA[9] = {GX_TEV_KASEL_1_8, GX_TEV_KASEL_1_8, GX_TEV_KASEL_1_4, GX_TEV_KASEL_3_8,
                                           GX_TEV_KASEL_1_2, GX_TEV_KASEL_5_8, GX_TEV_KASEL_3_4, GX_TEV_KASEL_7_8,
                                           GX_TEV_KASEL_1};
      const float k = std::min(boostK, 4.0f);
      const int sc = k > 2.0f ? 4 : k > 1.0f ? 2 : 1;
      GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevDirect(GXTevStageID(st));
      GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C2);
      GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
      GXSetTevKAlphaSel(GXTevStageID(st), kA[std::clamp(int(k / float(sc) * 8.0f + 0.5f), 1, 8)]);
      GXSetTevAlphaIn(GXTevStageID(st), GX_CA_ZERO, GX_CA_A2, GX_CA_KONST, GX_CA_ZERO);
      GXSetTevAlphaOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO,
                      sc == 4 ? GX_CS_SCALE_4 : sc == 2 ? GX_CS_SCALE_2 : GX_CS_SCALE_1, GX_FALSE, GX_TEVREG2);
      GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP0);
      st++;
    }
  }
  // REG2 = shadow x ks (no shadow read: ks)
  GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
  if (decode || lumRead) {
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_C2, GX_CC_C0, GX_CC_ZERO);
  } else if (shadow) {
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
  } else {
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
  }
  GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
  common(st);
  GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP2);
  if (boost) {
    // the sun's (and the diffuse IBL's) share lifted: REG2 = REG2 + REG2 x the alpha's lift, unclamped
    st++;
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_C2, GX_CC_A2, GX_CC_C2);
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG2);
    common(st);
    GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP0);
  }
  // REG2 += occlusion x (1 - ks): lerp(occlusion, 0, ks) (no occlusion read: 1 - ks)
  GXSetTevOrder(GXTevStageID(st + 1), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
  GXSetTevColorIn(GXTevStageID(st + 1), occ ? GX_CC_TEXC : GX_CC_ONE, GX_CC_ZERO, GX_CC_C0, GX_CC_C2);
  GXSetTevColorOp(GXTevStageID(st + 1), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, boost ? GX_FALSE : GX_TRUE,
                  GX_TEVREG2);
  common(st + 1);
  GXSetTevSwapMode(GXTevStageID(st + 1), GX_TEV_SWAP0, GX_TEV_SWAP1);
  // PREV x REG2
  GXSetTevOrder(GXTevStageID(st + 2), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
  GXSetTevColorIn(GXTevStageID(st + 2), GX_CC_ZERO, GX_CC_CPREV, GX_CC_C2, GX_CC_ZERO);
  GXSetTevColorOp(GXTevStageID(st + 2), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  common(st + 2);
  GXSetTevSwapMode(GXTevStageID(st + 2), GX_TEV_SWAP0, GX_TEV_SWAP0);
  return st + 3 - st0;
}

int bakeStage(int st, bool occ, bool shadow, int sunEighths) {
  const BlendNext blend = takeBlend();
  if (!bakeOn()) {
    return 0;
  }
  if (blendWanted(blend)) {
    // (the split as one grey share, the same mix)
    const uint8_t k = uint8_t(std::clamp(sunEighths, 0, 8) * 255 / 8);
    return blendStages(st, occ, shadow, blend.unlit ? GXColor{0xFF, 0xFF, 0xFF, 0xFF} : GXColor{k, k, k, 0xFF}, blend);
  }
  // how dark the sun's baked shadow leaves a surface (the ambient still lights it): $TTYD_REMAKE_BAKE=<eighths>, 4
  static const int floorEighths = [] {
    const char* e = std::getenv("TTYD_REMAKE_BAKE");
    return e != nullptr && e[0] != '\0' ? std::clamp(std::atoi(e), 0, 8) : 4;
  }();
  static const GXTevKColorSel kFrac[9] = {GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_8, GX_TEV_KCSEL_1_4, GX_TEV_KCSEL_3_8,
                                          GX_TEV_KCSEL_1_2, GX_TEV_KCSEL_5_8, GX_TEV_KCSEL_3_4, GX_TEV_KCSEL_7_8,
                                          GX_TEV_KCSEL_1};
  GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
  GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
  GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY); // (unused: TEXCOORD3 is ours)
  GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY);
  auto common = [](int s) {
    GXSetTevDirect(GXTevStageID(s));
    GXSetTevAlphaIn(GXTevStageID(s), GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(GXTevStageID(s), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  };
  // our split (the default; the textbook one, ambient occlusion on the indirect light only, the shadow on the
  // direct): the sun shadow (green) masks the sun's light, the occlusion (red) the ambient and the probes' bounce
  // light, so light' = ambient x occlusion + sun x shadow, here as a factor on the lit result:
  // REG2 = shadow x Ks + occlusion x Ka (Ks: the shape's sun share at full face, Ka = 1 - Ks, in eighths). The old
  // occlusion x lerp(1/2, 1, shadow) over all of it took aji_15 (an inside: almost no sun, green near 0 everywhere)
  // down a quarter (r60_light_AA: 64 against NOBAKE 83).
  static const bool split = [] {
    const char* e = std::getenv("TTYD_REMAKE_BAKESPLIT");
    return e == nullptr || e[0] != '0';
  }();
  if (split) {
    const int ks = std::clamp(sunEighths, 0, 8), ka = 8 - ks;
    // REG2 = shadow x Ks (no shadow read: Ks)
    GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
    GXSetTevKColorSel(GXTevStageID(st), kFrac[ks]);
    if (ks == 0) {
      GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    } else if (shadow) {
      GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    } else {
      GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
    }
    GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    common(st);
    GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP2);
    // REG2 += occlusion x Ka (no occlusion read: Ka)
    GXSetTevOrder(GXTevStageID(st + 1), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
    GXSetTevKColorSel(GXTevStageID(st + 1), kFrac[ka]);
    if (ka == 0) {
      GXSetTevColorIn(GXTevStageID(st + 1), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C2);
    } else if (occ) {
      GXSetTevColorIn(GXTevStageID(st + 1), GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_C2);
    } else {
      GXSetTevColorIn(GXTevStageID(st + 1), GX_CC_ZERO, GX_CC_KONST, GX_CC_ONE, GX_CC_C2);
    }
    GXSetTevColorOp(GXTevStageID(st + 1), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    common(st + 1);
    GXSetTevSwapMode(GXTevStageID(st + 1), GX_TEV_SWAP0, GX_TEV_SWAP1);
    // PREV x REG2
    GXSetTevOrder(GXTevStageID(st + 2), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(GXTevStageID(st + 2), GX_CC_ZERO, GX_CC_CPREV, GX_CC_C2, GX_CC_ZERO);
    GXSetTevColorOp(GXTevStageID(st + 2), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    common(st + 2);
    GXSetTevSwapMode(GXTevStageID(st + 2), GX_TEV_SWAP0, GX_TEV_SWAP0);
    return 3;
  }
  // REG2 = lerp(floor, 1, shadow) (REG2: emission writes its own before reading it)
  GXSetTevOrder(GXTevStageID(st), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
  GXSetTevKColorSel(GXTevStageID(st), kFrac[floorEighths]);
  if (shadow) {
    GXSetTevColorIn(GXTevStageID(st), GX_CC_KONST, GX_CC_ONE, GX_CC_TEXC, GX_CC_ZERO);
  } else {
    GXSetTevColorIn(GXTevStageID(st), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
  }
  GXSetTevColorOp(GXTevStageID(st), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
  common(st);
  GXSetTevSwapMode(GXTevStageID(st), GX_TEV_SWAP0, GX_TEV_SWAP2);
  // REG2 = occlusion x REG2
  GXSetTevOrder(GXTevStageID(st + 1), GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR_NULL);
  if (occ) {
    GXSetTevColorIn(GXTevStageID(st + 1), GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_ZERO);
  } else {
    GXSetTevColorIn(GXTevStageID(st + 1), GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C2);
  }
  GXSetTevColorOp(GXTevStageID(st + 1), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
  common(st + 1);
  GXSetTevSwapMode(GXTevStageID(st + 1), GX_TEV_SWAP0, GX_TEV_SWAP1);
  // PREV x REG2
  GXSetTevOrder(GXTevStageID(st + 2), GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
  GXSetTevColorIn(GXTevStageID(st + 2), GX_CC_ZERO, GX_CC_CPREV, GX_CC_C2, GX_CC_ZERO);
  GXSetTevColorOp(GXTevStageID(st + 2), GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  common(st + 2);
  GXSetTevSwapMode(GXTevStageID(st + 2), GX_TEV_SWAP0, GX_TEV_SWAP0);
  return 3;
}

} // namespace rmc
