// (included by remake_3d.cpp, after the baked light boost's target) the reflection stage's room side
// (port/include/port/room_refl.h, port/settings/features/room_refl.cpp): the room's lit opaque surfaces drawn again
// into the stage's reflectance target, each its reflectance map's F0 (red), its roughness (1 - the map's gloss,
// green) and its metal option (blue), depth tested among themselves; the room's two environment cubes (the specular
// one and the metal one, by the set's names) read from the player's files; and the frame's values: the cubes'
// multipliers (colour x exposure) and turns, the screen-space reflection's (ssrFill's), the view's axes into the
// cubes'. The pass resolves the reflection per pixel: the cube's specular light (split sum, LOD 5 x roughness, the
// lobe's dominant direction), the trace over it by its weight, the direct mirror gain, all into the HDR frame.
// REMAKE_GAP(4.5 / 12.7): not read here: a material's own cube, its specular tint, tint-by-albedo and desaturation
// (extra-material rows: 1), the specular groups, the shadow term on the cube's light, the parallax reflection map,
// the trace's own lengths and thickness (ssrFill's), the side-face term; the albedo of a metal is the drawn colour
// over the light the draws took (as the lamps'); paper characters take none (the after-reflection pass is not
// drawn). A material whose reflectance map is the stand-in (Dummy) or that has none takes no reflection.
// $TTYD_REMAKE_REFL=0: the stage off (the room light's own trace again)
struct ReflItem {
  Shape* s = nullptr;
  Mtx mv;
  const float* pos = nullptr;
  GXTexObj* d0 = nullptr;
  int uv = 1; // the reflectance map's UV set: 0 or 1 (the fourth set falls back to the first)
  GXColor flat{0, 0, 0, 0}; // with no map (d0 null): its F0 and gloss as constants (red, green)
  bool metal = false;
  GXTexObj* cut = nullptr;
  u8 cutRef = 0;
  bool cullFront = false;
  bool aurora = false;     // an aurora sheet: _d0 read at (0.25, 0.5) and (0.75, 0.5), mixed by _a0's alpha (Q20b)
  GXTexObj* a0 = nullptr;  // (the aurora sheet's _a0: its leaf alpha on the first UVs)
  bool edge = false;       // the paper edge: R 0, G 255 where the third UVs' u >= 0.5 (Q20c)
  u8 code = 128;           // the specular row (rmc::Class::specCode; Q16, Q20a)
  int lod = 0;             // the level of detail its draw took (remake_3d_lod.inc)
};
std::vector<ReflItem> sReflItems;
unsigned sReflItemFrame = ~0u, sReflItemGen = 0; // (passListFresh)
unsigned sReflFails = 0;     // (its target refused: after a few the stage stays off)
bool sReflDrawn = false;     // (this frame's target drawn)
// (the parity dump: what the stage drew with last)
struct ReflLast {
  bool on = false;
  float spec[3] = {0, 0, 0}, metal[3] = {0, 0, 0};
  float rotHMetal = 0.0f, rotVMetal = 0.0f;
  std::string specCubeName, metalName;
} sReflLast;

bool reflWanted() {
  static const bool off = envOff("TTYD_REMAKE_REFL");
  return !off && sCastWanted && sReflFails < 8 && rprm::room().ok;
}

void reflOffer(Model& m, const Material& mt, Shape& s, const float (*mv)[4], const DrawOpts& o, bool lit,
               const float* pos, Tex* t) {
  // every G-buffer material writes its reflectance (Q18: every listed material has a _d0): its map; the stand-in
  // Cmn_Dummy_DM's texels decoded (F0 0.0097, roughness 0.990: Q16); an aurora sheet's two tones (Q20b)
  const bool aurora = mt.cls.aurora;
  const bool hasD0 = mt.cls.detailSlot >= 0 && size_t(mt.cls.detailSlot) < mt.tex.size();
  if (!lit || o.paper || o.capture || o.fadePass != 0 || o.regionPass == 1 || mt.blend != kOpaque ||
      mt.cls.kind != rmc::Kind::Surface || mt.sky || s.uv.empty() || !reflWanted() ||
      (!hasD0 && !mt.cls.detailDummy) || (aurora && (!hasD0 || t == nullptr))) {
    return;
  }
  if (passListFresh(sReflItemFrame, sReflItemGen)) {
    sReflItems.clear();
  }
  if (sReflItems.size() >= 4096) {
    return;
  }
  Tex* d0 = hasD0 ? texture(m, mt.tex[size_t(mt.cls.detailSlot)]) : nullptr;
  if (hasD0 && (d0 == nullptr || !d0->ok)) {
    return;
  }
  static const bool noCull = envOn("TTYD_REMAKE_NOCULL");
  sReflItems.emplace_back();
  ReflItem& it = sReflItems.back();
  it.s = &s;
  it.lod = s.lodCur; // (the level of detail: the draw's)
  PSMTXCopy(mv, it.mv);
  it.pos = pos;
  it.d0 = d0 != nullptr ? &d0->obj : nullptr;
  // (the stand-in's BC7 sRGB texels (25, 25): 0.0097 linear, 2.48 of 255)
  it.flat = GXColor{2, 2, 0, 255};
  it.uv = mt.cls.detailUv == 1 && !s.uv1.empty() ? 1 : 0;
  it.metal = mt.cls.metalMask && !aurora;
  it.aurora = aurora;
  it.a0 = aurora ? &t->obj : nullptr;
  it.edge = mt.cls.edge && !s.uv2.empty();
  it.code = mt.cls.specCode;
  it.cut = mt.cls.alphaTest && t != nullptr ? &t->obj : nullptr;
  it.cutRef = mt.cls.alphaRef;
  it.cullFront = mt.cullBack && !noCull;
}

// the reflectance target: per shape, PREV = the map (its first or second UVs); then out = (R, 1 - G, metal):
//   d + (1 - c) a + c b with a = K0 (0, 1, 0), b = C0 (1, 0, 0), c = PREV, d = C1 (0, 0, metal)
void reflDraw() {
  sReflDrawn = false;
  if (!reflWanted() || sReflItemFrame != sStatFrame || sReflItems.empty()) {
    return;
  }
  if (!portRoomReflBegin()) {
    if (++sReflFails == 8) {
      RLOG("reflection stage: no target here, off");
    }
    return;
  }
  GXSetNumChans(0);
  GXSetNumTexGens(5);
  GXSetNumIndStages(0);
  GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
  GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
  GXSetZCompLoc(GX_FALSE);
  GXSetColorUpdate(GX_TRUE);
  GXSetAlphaUpdate(GX_TRUE);
  GXSetDstAlpha(GX_DISABLE, 0);
  GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, GXColor{0, 0, 0, 0});
  GXSetCurrentMtx(GX_PNMTX0);
  GXSetTevKColor(GX_KCOLOR0, GXColor{0, 255, 0, 255});
  GXSetTevColor(GX_TEVREG0, GXColor{255, 0, 0, 255});
  // the coordinates: 0 the first UVs (the cut, the aurora's leaf alpha), 1 the map's set, 2 and 3 the aurora's fixed
  // points (0.25, 0.5) ground and (0.75, 0.5) leaf (Q20b: the UVs and texsrt ignored), 4 the third UVs (the edge)
  {
    const float ground[2][4] = {{0, 0, 0, 0.25f}, {0, 0, 0, 0.5f}}, leaf[2][4] = {{0, 0, 0, 0.75f}, {0, 0, 0, 0.5f}};
    GXLoadTexMtxImm(const_cast<float(*)[4]>(ground), GX_TEXMTX8, GX_MTX2x4);
    GXLoadTexMtxImm(const_cast<float(*)[4]>(leaf), GX_TEXMTX9, GX_MTX2x4);
  }
  GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
  GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX8);
  GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX9);
  GXSetTexCoordGen(GX_TEXCOORD4, GX_TG_MTX2x4, GX_TG_TEX3, GX_IDENTITY);
  // a stage: colour = d + (1 - c) a + c b into `out`; alpha passed on
  auto stage = [](int st, GXTexCoordID tc, GXTexMapID map, GXTevColorArg a, GXTevColorArg b, GXTevColorArg cc,
                  GXTevColorArg d, GXTevRegID out) {
    const GXTevStageID g = GXTevStageID(st);
    GXSetTevDirect(g);
    GXSetTevSwapMode(g, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(g, tc, map, GX_COLOR_NULL);
    GXSetTevColorIn(g, a, b, cc, d);
    GXSetTevColorOp(g, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, out);
    GXSetTevAlphaIn(g, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(g, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  };
  int drawn = 0;
  for (ReflItem& it : sReflItems) {
    Shape& s = *it.s;
    lodUse(s, it.lod); // (the level of detail its draw took; the finest back below)
    const int desc = (it.uv == 1 ? kDescUv1 : 0) | (it.edge ? kDescUv2 : 0);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, it.uv == 1 ? GX_TG_TEX1 : GX_TG_TEX0, GX_IDENTITY);
    // REG2: the flat values (rgb) and the cut's reference less one (alpha)
    GXSetTevColor(GX_TEVREG2, GXColor{it.flat.r, it.flat.g, 0, u8(it.cutRef > 0 ? it.cutRef - 1 : 0)});
    int st = 0;
    if (it.aurora) {
      // PREV.a = the leaf alpha; REG2 = the ground's texel; PREV = lerp(REG2, the leaf's texel, PREV.a) (Q20b)
      GXLoadTexObj(it.a0, GX_TEXMAP2);
      GXLoadTexObj(it.d0, GX_TEXMAP0);
      const GXTevStageID g0 = GXTevStageID(st);
      GXSetTevDirect(g0);
      GXSetTevSwapMode(g0, GX_TEV_SWAP0, GX_TEV_SWAP0);
      GXSetTevOrder(g0, GX_TEXCOORD0, GX_TEXMAP2, GX_COLOR_NULL);
      GXSetTevColorIn(g0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
      GXSetTevColorOp(g0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      GXSetTevAlphaIn(g0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
      GXSetTevAlphaOp(g0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      st++;
      stage(st++, GX_TEXCOORD2, GX_TEXMAP0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC, GX_TEVREG2);
      stage(st++, GX_TEXCOORD3, GX_TEXMAP0, GX_CC_C2, GX_CC_TEXC, GX_CC_APREV, GX_CC_ZERO, GX_TEVPREV);
    } else if (it.d0 != nullptr) {
      GXLoadTexObj(it.d0, GX_TEXMAP0);
      stage(st++, GX_TEXCOORD1, GX_TEXMAP0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC, GX_TEVPREV);
    } else {
      stage(st++, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C2, GX_TEVPREV);
    }
    if (it.edge) {
      // the edge: the map's numbers to 0 there (out: F0 0, roughness 1; Q20c)
      GXLoadTexObj(edgeMask(), GX_TEXMAP3);
      stage(st++, GX_TEXCOORD4, GX_TEXMAP3, GX_CC_CPREV, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ZERO, GX_TEVPREV);
    }
    // out = (R, 1 - G, metal): d + (1 - c) a + c b with a = K0 (0, 1, 0), b = C0 (1, 0, 0), c = PREV, d = C1 (0, 0,
    // metal); alpha: the row's code (KCOLOR1's alpha), 0 where the cut cuts (the cut's alpha > its reference - 1)
    const u8 mv = it.metal ? 255 : 0;
    GXSetTevColor(GX_TEVREG1, GXColor{0, 0, mv, 0});
    GXSetTevKColor(GX_KCOLOR1, GXColor{0, 0, 0, it.code});
    const GXTevStageID gl = GXTevStageID(st++);
    GXSetTevDirect(gl);
    GXSetTevSwapMode(gl, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKColorSel(gl, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(gl, GX_TEV_KASEL_K1_A);
    GXSetTevColorIn(gl, GX_CC_KONST, GX_CC_C0, GX_CC_CPREV, GX_CC_C1);
    GXSetTevColorOp(gl, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    if (it.cut != nullptr) {
      GXLoadTexObj(it.cut, GX_TEXMAP1);
      GXSetTevOrder(gl, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
      GXSetTevAlphaIn(gl, GX_CA_TEXA, GX_CA_A2, GX_CA_KONST, GX_CA_ZERO);
      GXSetTevAlphaOp(gl, GX_TEV_COMP_A8_GT, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    } else {
      GXSetTevOrder(gl, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
      GXSetTevAlphaIn(gl, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
      GXSetTevAlphaOp(gl, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
      GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    }
    GXSetNumTevStages(u8(st));
    GXSetCullMode(it.cullFront ? GX_CULL_FRONT : GX_CULL_NONE);
    GXLoadPosMtxImm(it.mv, GX_PNMTX0);
    GXSetArray(GX_VA_POS, const_cast<float*>(it.pos), u32(s.pos.size() * 4), 12, true);
    GXSetArray(GX_VA_TEX0, s.uv.data(), u32(s.uv.size() * 4), 8, true);
    if (it.uv == 1) {
      GXSetArray(GX_VA_TEX1, s.uv1.data(), u32(s.uv1.size() * 4), 8, true);
    }
    if (it.edge) {
      GXSetArray(GX_VA_TEX3, s.uv2.data(), u32(s.uv2.size() * 4), 8, true);
    }
    if (s.reflDesc != desc) {
      buildDl(s, desc, s.reflBuf, s.reflOff, s.reflSize);
      s.reflDesc = desc;
    }
    setDesc(desc);
    GXCallDisplayList(s.reflBuf.data() + s.reflOff, s.reflSize);
    rperf::add(rperf::kTris, s.idx.size() / 3);
    lodUse(s, 0);
    drawn++;
  }
  GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
  GXSetCullMode(GX_CULL_NONE);
  if (portRoomReflEnd() != 0) {
    sReflFails = 0;
    sReflDrawn = true;
  } else if (++sReflFails == 8) {
    RLOG("reflection stage: its target not kept here, off");
  }
  static unsigned told = ~0u;
  if (told != sLightFrame0 && sStatFrame - sLightFrame0 > 120) {
    told = sLightFrame0;
    RLOG("reflection stage %s: %d shapes in the reflectance target (%s)", sRoomName.c_str(), drawn,
         sReflDrawn ? "kept" : "not kept");
  }
}

// the cube `which` (0 specular, 1 metal) named `name` handed to the stage when it changed (each name read once;
// one not in the player's files falls back to `fallback`)
void reflCube(int which, const std::string& name, const char* fallback) {
  struct Levels {
    bool ok = false;
    int size = 0, mips = 0;
    std::vector<uint32_t> texels;
  };
  static std::map<std::string, Levels> cache;
  auto get = [&](const std::string& n) -> const Levels& {
    auto it = cache.find(n);
    if (it == cache.end()) {
      if (cache.size() >= 8) {
        cache.clear();
      }
      Levels l;
      l.ok = rset::cubeLevels(root(), rprm::room().name, n, l.size, l.mips, l.texels);
      it = cache.emplace(n, std::move(l)).first;
    }
    return it->second;
  };
  std::string use = name;
  const Levels* l = &get(use);
  if (!l->ok) {
    use = fallback;
    l = &get(use);
  }
  if (use == portRoomReflCubeName(which)) {
    return;
  }
  portRoomReflCube(which, use.c_str(), l->size, l->mips, l->ok ? l->texels.data() : nullptr);
}

// this frame's values for the stage (after ssrFill: its trace's)
void reflFill(const PortRoomLight& in, Mtx camView) {
  PortRoomRefl r{};
  sReflLast.on = false;
  if (!sReflDrawn || !reflWanted()) {
    portRoomReflSet(&r);
    return;
  }
  const rprm::Block& b = rprm::live();
  // (the environment's names: an empty metal takes the specular name as read; a name not found, the slot's fallback)
  reflCube(0, rset::iblName(b.iblSpec, b.iblDiff, b.iblMetal, 0), rset::iblFallback(0));
  reflCube(1, rset::iblName(b.iblSpec, b.iblDiff, b.iblMetal, 2), rset::iblFallback(2));
  r.on = 1;
  // view to the room's axes: the camera's rotation undone (its transpose), then the world into the remake room's
  Mtx inv;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      inv[i][j] = camView[j][i];
    }
    inv[i][3] = 0.0f;
  }
  for (int j = 0; j < 3; j++) {
    float c[3] = {inv[0][j], inv[1][j], inv[2][j]};
    float o[3];
    parityDirToRoom(c, o); // (unit: the room's scale taken out)
    for (int i = 0; i < 3; i++) {
      r.viewToRoom[i * 3 + j] = o[i];
    }
  }
  for (int k = 0; k < 3; k++) {
    r.specMul[k] = b.specAmb[k] * b.specExp;
    r.metalMul[k] = b.metalIbl[k] * b.metalExp;
    r.albedo[k] = in.lampAlbedo[k];
    r.upView[k] = in.upView[k];
  }
  std::copy(b.specGroup, b.specGroup + 4, r.specGroup);
  std::copy(b.specGray, b.specGray + 2, r.specGray);
  r.rotH = b.rotH;
  r.rotV = b.rotV;
  r.rotHMetal = b.rotHMetal;
  r.rotVMetal = b.rotVMetal;
  r.exposure = in.exposure;
  r.gain = in.gain;
  r.ssr = in.ssr;
  r.ssrNormalY = in.ssrNormalY;
  r.ssrNormalYAbs = in.ssrNormalYAbs;
  r.ssrRayZ = in.ssrRayZ;
  r.ssrLength = in.ssrLength;
  r.ssrThick = in.ssrThick;
  r.ssrFade = in.ssrFade;
  r.ssrDirect = in.ssrDirect;
  r.ssrRange = in.ssrRange;
  std::copy(in.ssrStrength, in.ssrStrength + 3, r.ssrStrength);
  r.ssrModel = in.ssrModel;
  std::copy(in.ssrModelStrength, in.ssrModelStrength + 3, r.ssrModelStrength);
  r.ssrModelAlpha = in.ssrModelAlpha;
  r.ssrEdgeFill = b.ssrFillEdge ? 1 : 0;
  std::copy(b.ssrBlur, b.ssrBlur + 5, r.blur);
  r.roomScale = roomScale();
  std::copy(b.ssrRay, b.ssrRay + 5, r.ray);
  // (the deferred path's trace: the remake's other keys; off with the object's visible or deferred switch off)
  using SN = rprm::Block;
  r.ssrBufDiv = b.ssrBufDiv;
  r.ssrBufDivY = b.ssrNew[SN::kSnDivY];
  r.ssrLengthFade[0] = b.ssrNew[SN::kSnFadeShort];
  r.ssrLengthFade[1] = b.ssrNew[SN::kSnFadeLong];
  r.ssrLinearRatio = b.ssrNew[SN::kSnLinear];
  r.ssrSideFace = b.ssrNew[SN::kSnSideFace];
  r.ssrStrideNear = b.ssrNew[SN::kSnStrideNear];
  r.ssrStride[0] = b.ssrNew[SN::kSnStrideShort];
  r.ssrStride[1] = b.ssrNew[SN::kSnStrideLong];
  r.ssrStartStep = b.ssrNew[SN::kSnStartStep];
  r.ssrStepLimit = b.ssrNew[SN::kSnStepLimit];
  r.ssrHideShortStep = b.ssrNew[SN::kSnHideShort];
  r.ssrScreenFade = b.ssrNew[SN::kSnScreenFade];
  r.ssrScreenEndCorrect = b.ssrNew[SN::kSnScreenEnd] != 0.0f ? 1 : 0;
  r.ssrClearAlpha = b.ssrNew[SN::kSnClearAlpha];
  r.ssrBlurEx = b.ssrNew[SN::kSnBlurEx] != 0.0f ? 1 : 0;
  if (b.ssrNew[SN::kSnVisible] == 0.0f || b.ssrNew[SN::kSnDeferred] == 0.0f) {
    r.ssr = 0;
  }
  portRoomReflSet(&r);
  sReflLast.on = true;
  std::copy(r.specMul, r.specMul + 3, sReflLast.spec);
  std::copy(r.metalMul, r.metalMul + 3, sReflLast.metal);
  sReflLast.rotHMetal = b.rotHMetal;
  sReflLast.rotVMetal = b.rotVMetal;
  sReflLast.specCubeName = portRoomReflCubeName(0);
  sReflLast.metalName = portRoomReflCubeName(1);
}
