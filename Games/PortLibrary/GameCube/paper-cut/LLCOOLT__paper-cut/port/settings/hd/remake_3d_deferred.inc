// (included by remake_3d.cpp, after the reflection stage's room side) the deferred path's room side
// (port/include/port/room_deferred.h, port/settings/features/room_deferred.cpp): every lit opaque or cut-out
// surface the scene drew this frame handed to the G-buffer with the matrix the draw loaded and the positions it drew
// (integration rules 4.3, 4.8), its maps (_a0 through texsrt0, _d0 or the Dummy, _m0, the pattern's _p0) and its
// material's numbers (Q16, Q18, Q20a, Q20c, Q20d). Only surfaces the remake's G-buffer holds: no decals, sky, covers,
// paper characters, tracing paper, aurora sheets (not yet: their own albedo rule, Q18), fades or blends.

// the remake room's axes for the deferred path: a room's (sToRemakeOk), or a battle stage's, whose theatre units
// (the world / 10) hold with or without the stage's probes (stageDraw: sStageAxes). The view-to-room, the GameCube
// parts' and characters' marks, the forward translucents and the probe volume take them
extern bool sInBattleStage; // (remake_3d_stage.inc)
bool roomAxesOk() {
  return sToRemakeOk || (sInBattleStage && sStageAxes);
}

// the room's own rows (relay 483 / 488, audit G11): a material with use_extra >= 2 (or SpecularIBL) takes a row of
// its own from 30 up, a ring cleared per room; its values are its own: e0 its metal option, the tint and desaturation
// by its type (ext_colcorNo mod 4, never white-forced), e72 its ext_specularMaskByAlbedo; the rest as a plain row.
// Our light uniform holds 64 rows, so 34 own rows a room (30-63); past that a material falls back to row 0 (logged)
struct OwnRow {
  bool metal = false;
  int type = 0;
  float e72 = 0.0f;
  // a reflection-coated surface's row: row baseRow's values (as it would have drawn) with r2.w = coat (1 + its
  // detail map's red x 256 + green, as bytes: the light pass's resolve reads them); baseRow -1: an own row as above
  int baseRow = -1;
  float coat = 0.0f;
};
std::string sOwnRowRoom;
std::vector<std::pair<const void*, OwnRow>> sOwnRows; // (slot 30 + index)
int ownRowFor(const void* key, const OwnRow& want, const char* name) {
  if (sOwnRowRoom != sRoomName) {
    sOwnRowRoom = sRoomName;
    sOwnRows.clear();
  }
  for (size_t i = 0; i < sOwnRows.size(); i++) {
    if (sOwnRows[i].first == key) {
      return 30 + int(i);
    }
  }
  if (sOwnRows.size() >= 34) {
    static std::set<const void*> said;
    if (said.insert(key).second) {
      RLOG("own rows %s: more own-row materials than rows 30-63, drawn on row 0",
           sRoomName.c_str());
    }
    return 0;
  }
  sOwnRows.emplace_back(key, want);
  if (envOn("TTYD_REMAKE_DEFERRED_CHECK")) { // (the check's log: each own row once a room)
    RLOG("own row %s %zu: %s metal %d type %d e72 %.3f base %d coat %.0f", sRoomName.c_str(), 29 + sOwnRows.size(),
         name, want.metal ? 1 : 0, want.type, want.e72, want.baseRow, want.coat);
  }
  return 29 + int(sOwnRows.size());
}

// a remake texture for the deferred path (0: not one it can read: GameCube tiles). raw: read through a UNORM view
// whatever the file's format (the bake map _m0: the remake's G-buffer holds its raw bytes, the audit's 6d correction)
uint32_t deferredTex(Tex* t, const GXTexObj* obj, bool raw = false) {
  if (t == nullptr || !t->ok || t->gx.empty() || (!t->packed && !t->linear)) {
    return 0;
  }
  rdef::TexDesc d;
  d.key = raw ? static_cast<const void*>(&t->srgb) : static_cast<const void*>(t); // (a raw view: its own entry)
  d.bytes = t->gx.data();
  d.size = t->gx.size();
  d.w = t->w;
  d.h = t->h;
  d.levels = std::max(1, t->levels);
  d.fmt = t->packed ? uint32_t(t->pcFmt) : uint32_t(GX_TF_RGBA8_PC);
  d.srgb = t->srgb && !raw;
  d.wrapS = int(GXGetTexObjWrapS(obj != nullptr ? obj : &t->obj));
  d.wrapT = int(GXGetTexObjWrapT(obj != nullptr ? obj : &t->obj));
  d.keep = t->weak_from_this().lock(); // (read in place, no copy; none: a texture of its own, copied)
  return rdef::tex(d);
}

// ---- the normal maps: a BC5 SNORM normal map's own blocks for the deferred path (0: the texture has none; its key
// its blocks, so the same picture's decoded copy keeps an id of its own)
uint32_t deferredNormalTex(Tex* t) {
  if (t == nullptr || !t->ok || t->bc5s.empty() || t->bc5Levels <= 0) {
    return 0;
  }
  rdef::TexDesc d;
  d.key = &t->bc5s;
  d.bytes = t->bc5s.data();
  d.size = t->bc5s.size();
  d.w = t->bc5W;
  d.h = t->bc5H;
  d.levels = t->bc5Levels;
  d.fmt = rdef::kTexBc5Snorm;
  d.srgb = false;
  d.wrapS = int(GXGetTexObjWrapS(&t->obj));
  d.wrapT = int(GXGetTexObjWrapT(&t->obj));
  d.keep = t->weak_from_this().lock();
  return rdef::tex(d);
}
// ---- (the normal maps)

// a field item's icon (GX data) as RGBA8 rows for the deferred path, decoded once per picture (sRGB-encoded, as the
// GameCube's colours are display values)
uint32_t deferredItemTex(const PortTexInfo& in, const GXTexObj* obj) {
  if (in.data == nullptr || in.width <= 0 || in.height <= 0 || in.width > 1024 || in.height > 1024) {
    return 0;
  }
  auto& pics = sItemPics; // (cleared with the room: a freed picture's address is reused)
  auto it = pics.find(in.data);
  if (it == pics.end()) {
    if (pics.size() > 256) {
      pics.clear(); // (a bound: the textures already given keep their own copies)
    }
    PortBoxTex bt{};
    bt.hasTex = 1;
    bt.data = static_cast<const u8*>(in.data);
    bt.width = in.width;
    bt.height = in.height;
    bt.format = in.format;
    bt.tlut = static_cast<const u8*>(in.tlut);
    bt.tlutFormat = in.tlutFormat;
    bt.tlutCount = in.tlutCount;
    std::vector<uint8_t> px(size_t(in.width) * size_t(in.height) * 4);
    for (int y = 0; y < in.height; y++) {
      for (int x = 0; x < in.width; x++) {
        portBoxTexelRgba(&bt, x, y, &px[(size_t(y) * size_t(in.width) + size_t(x)) * 4]);
      }
    }
    it = pics.emplace(in.data, std::move(px)).first;
  }
  rdef::TexDesc d;
  d.key = in.data;
  d.bytes = it->second.data();
  d.size = it->second.size();
  d.w = in.width;
  d.h = in.height;
  d.levels = 1;
  d.fmt = uint32_t(GX_TF_RGBA8_PC);
  d.srgb = true;
  d.wrapS = obj != nullptr ? int(GXGetTexObjWrapS(obj)) : 0;
  d.wrapT = obj != nullptr ? int(GXGetTexObjWrapT(obj)) : 0;
  return rdef::tex(d);
}

// kept opaque GameCube parts on row 0 (integration Q-4): drawn with their texture alone (no vertex colour, no GC
// light, no GX fog) and the scene's alpha marked 96, so the deferred path lights them from the scene's colour and
// normal. $TTYD_REMAKE_DEFERRED_GC=0: left to their own GC light and the room light, for A/B
bool deferredGc() {
  static const bool off = envOff("TTYD_REMAKE_DEFERRED_GC");
  return !off && deferredLive();
}
bool sGcMarking = false;
} // namespace
extern "C" int portRemakeDeferredGcBegin(void) {
  if (!deferredGc() || !roomAxesOk() || !lightPassAllowed()) {
    return 0;
  }
  GXSetAlphaUpdate(GX_TRUE);
  GXSetDstAlpha(GX_ENABLE, 96);
  sGcMarking = true;
  static std::string told;
  if (told != sRoomName) {
    told = sRoomName;
    RLOG("deferred: kept GameCube parts on row 0 in %s", sRoomName.c_str());
  }
  return 1;
}
extern "C" void portRemakeDeferredGcPart(void) {
  if (!sGcMarking) {
    return;
  }
  GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
  GXSetChanMatColor(GX_COLOR0, GXColor{255, 255, 255, 255});
  GXSetChanCtrl(GX_COLOR1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
  GXSetChanMatColor(GX_COLOR1, GXColor{255, 255, 255, 255});
  GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, GXColor{0, 0, 0, 0});
}
// a GameCube-drawn character in the remake room (animdrv.c; port/remake_3d.h portRemakeDeferredCharBegin): the
// port's own characters (PM64, SPM and SS ones, the dojo, the Toadettes) and any with no remake model. Unmarked, the
// HDR frame took their pixels as drawn x the remake draws' headroom (fs_hdr's gain: they never drew at 1/h) and past
// the tone curve, so they stood out bright against the remake's characters, which the light pass lights. Marked
// (kCharMark), the light pass lights them as those: rows 14 / 15's chain from their drawn colour (texture x vertex x
// the pose's tint), the paper bit's occlusion and baked shade, after reflection. $TTYD_REMAKE_DEFERRED_CHARS=0: as
// before, for A/B
namespace {
constexpr u8 kCharMark = 112; // (room_light.cpp is_gc_char, room_deferred.cpp light_px)
bool sCharMarking = false;
} // namespace
extern "C" int portRemakeDeferredCharBegin(void) {
  static const bool off = envOff("TTYD_REMAKE_DEFERRED_CHARS");
  if (off || sGcMarking || sCharMarking || !deferredGc() || !roomAxesOk() || !lightPassAllowed() ||
      camGetCurNo() != 4 /* CAMERA_3D */) {
    return 0;
  }
  lightMarkEnd(); // (a remake shape's mark left on: ended, as the next unmarked shape would)
  GXSetAlphaUpdate(GX_TRUE);
  GXSetDstAlpha(GX_ENABLE, kCharMark);
  sCharMarking = true;
  static std::string told;
  if (told != sRoomName) {
    told = sRoomName;
    RLOG("deferred: GameCube-drawn characters lit as the remake's in %s", sRoomName.c_str());
  }
  return 1;
}
extern "C" void portRemakeDeferredCharLight(int materialLightFlag) {
  if (!sCharMarking) {
    return;
  }
  // (mapSetMaterialLight's channel with its lights off: its colour source as it set it; the GX fog off, as the
  // light pass's screen fog is the remake characters' fog)
  // (driver/animdrv.h ANIM_MATERIAL_LIGHT_*: PAPER 0x1, CHARA 0x2, PAPER_CRAFT 0x8, PAPER_NO_AMB 0x10 light it;
  // NO_VTX_COLOR 0x4: its material white, not the vertex colours)
  if ((materialLightFlag & (0x1 | 0x2 | 0x8 | 0x10)) != 0) {
    const GXColorSrc src = (materialLightFlag & 0x4) != 0 ? GX_SRC_REG : GX_SRC_VTX;
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_REG, src, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
  }
  GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, GXColor{0, 0, 0, 0});
}
extern "C" void portRemakeDeferredCharEnd(void) {
  if (!sCharMarking) {
    return;
  }
  sCharMarking = false;
  GXSetDstAlpha(GX_DISABLE, 0);
  const int cam = camGetCurNo();
  GXSetAlphaUpdate(cam == 4 || cam == 5 || cam == 7 ? GX_FALSE : GX_TRUE);
}
extern "C" void portRemakeDeferredGcEnd(void) {
  if (!sGcMarking) {
    return;
  }
  sGcMarking = false;
  GXSetDstAlpha(GX_DISABLE, 0);
  const int cam = camGetCurNo();
  GXSetAlphaUpdate(cam == 4 || cam == 5 || cam == 7 ? GX_FALSE : GX_TRUE);
}
// ---- the character passes (room_chars.inc): who the pose being drawn is, and a field item's draw ----
namespace {
int sCharRole = 0;         // 1 the field player, 2 his partner (portRemake3dCharRole); 0 anyone else
bool sPlayerStop = false;  // the field player in the Stop state (an event has him): his silhouette hidden
bool sItemDrawing = false; // a field item's own model is being drawn (portRemake3dItemDrawing)
} // namespace
extern "C" void portRemake3dCharRole(int role, int stop) {
  sCharRole = role;
  if (role == 1) {
    sPlayerStop = stop != 0;
  }
}
extern "C" void portRemake3dItemDrawing(int on) { sItemDrawing = on != 0; }
extern "C" void portRemake3dCharMenu(int menu) { sCharMenu = menu != 0; }
// ---- the decals' projection / the after-reflection item: icondrv.c's world icon being drawn carries the
// after-reflection mark (usu_00's Vivian join-up event's Superbombomb, portEvtItemAfterReflection) ----
extern "C" int portIconDrawingAr(void);
// ---- (end of the character passes' block) ----
namespace {

// paper characters in the G-buffer (6.2, rows 14 / 15): on with the path ($TTYD_REMAKE_DEFERRED_PAPER=0: left to GX
// and the room light, for A/B)
bool deferredPaper() {
  static const bool off = envOff("TTYD_REMAKE_DEFERRED_PAPER");
  return !off;
}

// ---- the character passes (room_chars.inc) ----
// a bone's stencil-shadow kind (its #h9b7aa806d546a3e9, else the older "shadow" key: 2 ellipse, 3 box, 4 circle, 5 rounded
// box), or 0
int stencilKind(const Bone& b) {
  const int t = b.shadowType >= 0 ? b.shadowType : b.altShadow;
  return t >= 2 && t <= 5 ? t : 0;
}
// the model has a stencil-shadow record (a caster: its own shapes never receive one, and a field mobj with one casts
// no sun shadow)
bool modelStencil(Model& m) {
  if (m.stencilRecs < 0) {
    m.stencilRecs = 0;
    for (const Bone& b : m.bones) {
      if (stencilKind(b) != 0) {
        m.stencilRecs = 1;
      }
    }
  }
  return m.stencilRecs > 0;
}
// a character's model fade (the remake's ModelFadeRenderer) driven by the GameCube's own alpha on it (its pose's
// script colour, the map's blend): one per model and pose, stepped once a calc. In a battle too, now that the stage
// takes the deferred pass: a unit the GameCube draws see-through (a Boo, a fading foe) went into the G-buffer opaque.
// $TTYD_REMAKE_MODELFADE=0: off
struct CharFade {
  rchm::FadeDriver d;
  uint64_t tick = 0;
  unsigned frame = ~0u, seen = 0;
  bool shown = true;
};
std::unordered_map<uint64_t, CharFade> sCharFades;
CharFade* charFade(const Model& m, const DrawOpts& o) {
  static const bool off = envOff("TTYD_REMAKE_MODELFADE");
  if (off || (sInBattle && !sStageAxes) || !roomAxesOk() || o.capture) {
    return nullptr;
  }
  const uint64_t key = uint64_t(reinterpret_cast<uintptr_t>(&m)) * 0x9E3779B97F4A7C15ull ^ uint64_t(uint32_t(sCharInst));
  CharFade& f = sCharFades[key];
  if (f.frame != sStatFrame) {
    const uint64_t now = rdef::logicTick();
    const int n = f.frame == ~0u ? 1 : int(std::min<uint64_t>(now - f.tick, 30));
    for (int k = 0; k < n; k++) {
      f.shown = rchm::fadeDrive(f.d, float(o.tint.a) / 255.0f);
    }
    if (n > 0) {
      f.tick = now;
    }
    f.frame = sStatFrame;
  }
  f.seen = sStatFrame;
  static unsigned pruned = 0;
  if (sStatFrame - pruned > 600) {
    pruned = sStatFrame;
    for (auto it = sCharFades.begin(); it != sCharFades.end();) {
      it = sStatFrame - it->second.seen > 300 ? sCharFades.erase(it) : std::next(it);
    }
    return &sCharFades[key];
  }
  return &f;
}
// this draw's stencil-shadow caster records (B.3): every visible bone with a record, its world matrix as loaded (the
// view's), its StencilShadowParams; a field item's records 2 long and end-faded (Item::setup without a parameter).
// Not in a battle (its items and units cast none), a capture, a cast pass or a second pass of the same draw
void stencilRecord(const Model& m, const Pose& p, const std::vector<std::array<float, 12>>& world, Mtx place,
                   const DrawOpts& o, Mtx view) {
  static const bool off = envOff("TTYD_REMAKE_STENCILSHADOW");
  if (off || !deferredLive() || !sToRemakeOk || sInBattle || sCapture || o.capture || o.caster || o.meshFog != 0 ||
      o.fadePass != 0 || o.regionPass == 1 || o.blendPass == 2 || o.matPass == 2 || !lightPassAllowed()) {
    return;
  }
  for (size_t i = 0; i < m.bones.size() && i < world.size() && i < p.vis.size(); i++) {
    const int k = stencilKind(m.bones[i]);
    // (a character's own circle: the pera Shadow models', which nothing draws; the GameCube's shadow stays)
    if (k == 0 || !p.vis[i] || (o.character && k == rchm::kCircle)) {
      continue;
    }
    Mtx w, pw, mv;
    std::memcpy(w, world[i].data(), sizeof(Mtx));
    PSMTXConcat(place, w, pw);
    PSMTXConcat(view, pw, mv);
    rdef::StencilCaster c;
    std::memcpy(c.mv, mv, sizeof c.mv);
    c.kind = k;
    c.len = m.bones[i].ssParams[0];
    c.dark = m.bones[i].ssParams[1];
    c.blur = m.bones[i].ssParams[2];
    c.radius = m.bones[i].ssParams[3];
    if (sItemDrawing) {
      c.len = -rchm::kSsItemLength;
    }
    rdef::stencilCaster(c);
  }
}
// ---- (end of the character passes' block) ----

// the shadow type on a shape's bone, its own or its nearest ancestor's (-1: none; the sun's casters)
int shadowTypeOf(const Model& m, int bone) {
  for (int b = bone, n = 0; b >= 0 && size_t(b) < m.bones.size() && n < 64; b = m.bones[size_t(b)].parent, n++) {
    if (m.bones[size_t(b)].shadowType >= 0) {
      return m.bones[size_t(b)].shadowType;
    }
  }
  return -1;
}

// ---- the reflection coating (the remake's coating planes and coated surfaces): a plane's bone (its #h17a29a073214b72a
// Type=Plane) is never drawn; its model-view's inverse and its material's _a0 (the picture) are this frame's plane
// for the light pass's resolve, which projects it over the coated surfaces' pixels (room_deferred.cpp light_px).
// One plane a frame (REMAKE_GAP: the remake takes every one over each coated pixel; the shipped rooms' data not
// counted here)
struct CoatPlaneRec {
  bool on = false;
  float inv[3][4]{};
  uint32_t tex = 0;
  const void* key = nullptr;
};
CoatPlaneRec sCoatPlane;
void coatPlaneSeen(Model& m, const Material& mt, const Shape& s, const float (*boneMv)[4], const DrawOpts& o) {
  if (!deferredLive() || o.paper || o.capture || o.caster || o.meshFog != 0 || o.fadePass != 0 || o.regionPass == 1) {
    return;
  }
  if (sCoatPlane.on) {
    static std::set<const void*> told;
    if (sCoatPlane.key != &s && told.insert(&s).second) {
      RLOG("reflection coating: %s %s a second plane this frame, not read", RK(m.file), RK(s.name));
    }
    return;
  }
  Mtx mv, inv;
  std::memcpy(mv, boneMv, sizeof mv);
  if (!PSMTXInverse(mv, inv)) {
    return;
  }
  Tex* t = mt.texA0 >= 0 && size_t(mt.texA0) < mt.tex.size() ? texture(m, mt.tex[size_t(mt.texA0)]) : nullptr;
  const uint32_t id = deferredTex(t, nullptr);
  static std::set<const void*> toldPlane;
  if (toldPlane.insert(&s).second) {
    RLOG("reflection coating: %s %s the plane (picture %s, %s), scale %.1f %.1f %.1f", RK(m.file), RK(s.name),
         mt.tex.empty() ? "-" : RK(mt.tex[size_t(std::max(mt.texA0, 0)) % mt.tex.size()]), id != 0 ? "taken" : "none",
         std::sqrt(mv[0][0] * mv[0][0] + mv[1][0] * mv[1][0] + mv[2][0] * mv[2][0]),
         std::sqrt(mv[0][1] * mv[0][1] + mv[1][1] * mv[1][1] + mv[2][1] * mv[2][1]),
         std::sqrt(mv[0][2] * mv[0][2] + mv[1][2] * mv[1][2] + mv[2][2] * mv[2][2]));
  }
  if (id == 0) {
    return;
  }
  sCoatPlane.on = true;
  std::memcpy(sCoatPlane.inv, inv, sizeof sCoatPlane.inv);
  sCoatPlane.tex = id;
  sCoatPlane.key = &s;
}
// a coated material's detail map ("DM=" in its user data): its texels' mean red and green as bytes, packed for its
// row (1 + red x 256 + green); 1 + 0 when it has none (REMAKE_GAP: a map that isn't one colour throughout is read
// as its mean, the remake samples it at the surface's UV)
float coatRowValue(const Model& m, const Material& mt) {
  auto& held = sCoatRowHeld; // (cleared with the room and the memory guard: Materials are freed with their models)
  if (auto it = held.find(&mt); it != held.end()) {
    return it->second;
  }
  float v = 1.0f;
  const rtex::Bntx* b = nullptr;
  const rtex::Texture* bt = nullptr;
  std::string nm;
  hd::Image im;
  std::string err;
  if (mt.coat.dm[0] != 0 && findTex(m, mt.coat.dm, b, bt, nm) && rtex::decodeTexture(*b, *bt, im, err) && im.w > 0 &&
      im.h > 0) {
    double sr = 0.0, sg = 0.0;
    int lo[2] = {255, 255}, hi[2] = {0, 0};
    for (int y = 0; y < im.h; y++) {
      for (int x = 0; x < im.w; x++) {
        const uint8_t* q = im.at(x, y);
        sr += q[0];
        sg += q[1];
        for (int c = 0; c < 2; c++) {
          lo[c] = std::min(lo[c], int(q[c]));
          hi[c] = std::max(hi[c], int(q[c]));
        }
      }
    }
    const double n = double(im.w) * double(im.h);
    const int r = int(sr / n + 0.5), g = int(sg / n + 0.5);
    v = 1.0f + float(r * 256 + g);
    RLOG("reflection coating: %s %s detail %s red %d green %d%s", RK(m.file), RK(mt.name), RK(std::string(mt.coat.dm)),
         r, g, lo[0] == hi[0] && lo[1] == hi[1] ? "" : " (not one colour: its mean)");
  } else {
    RLOG("reflection coating: %s %s detail %s not found", RK(m.file), RK(mt.name), RK(std::string(mt.coat.dm)));
  }
  held[&mt] = v;
  return v;
}
// ---- (the reflection coating)

// (returns true for a forward translucent the deferred path took: GX doesn't draw it, Q29)
bool deferredOffer(Model& m, const Material& mt, Shape& s, const float (*mv)[4], const DrawOpts& o, bool lit,
                   const float* pos, const float* nrm, const float* tan, bool posed, Tex* t, Tex* bake, const float (*boneMv)[4]) {
  // a decal (Q22(1)): base / detail (DecalAlbedo by program), occlusion and shadow (DecalMul), multimap (DecalMM);
  // a light decal (DecalAdd) is not the G-buffer's. Every one drawn as the remake's box at its bone (below)
  int decal = 0;
  const rmc::Kind kind = mt.cls.kind;
  if (kind == rmc::Kind::DecalAlbedo) {
    decal = mt.cls.program == "decal/detail" ? 2 : 1;
  } else if (kind == rmc::Kind::DecalMul) {
    decal = mt.cls.program == "decal/shadow" ? 4 : 3; // (the shadow decal: the realtime shadow's x, Q25a)
  } else if (kind == rmc::Kind::DecalMM) {
    decal = 5; // (its footprint: the box; a distance ramp only by use_distance_atten)
  } else if (kind == rmc::Kind::DecalAdd) {
    decal = 8; // (a light decal: added after the light, Q26a)
  } else if (kind == rmc::Kind::Surface && mt.blend != kOpaque && mt.cls.forward && roomAxesOk() &&
             lightPassAllowed()) {
    decal = 10; // (a forward translucent, Q29: the deferred path's, after the light)
  } else if (kind == rmc::Kind::Surface && mt.blend != kOpaque) {
    decal = 7; // (another blended surface: marked, the scene's light kept there)
  }
  // ---- the tracing-paper leaves (remake_leaf_math.h): a card whose group has its layer lights' picture this frame
  // (leafRamp) is the deferred path's forward one, after the light and every other forward draw (the remake's
  // tracing paper at 0x88, before the bloom); GX doesn't draw it
  const bool leafFwd = mt.cls.greenGrey && sLeafCur != nullptr && sLeafCur->dkey != nullptr && sToRemakeOk &&
                       lightPassAllowed();
  if (leafFwd) {
    decal = 10;
  }
  // ---- (the tracing-paper leaves)
  // a paper character's card (6.2): the G-buffer's like any surface, on row 14 (15 with a self-light of its own). A
  // field item (its icon on the card: sItemAlbedo) goes in on its own rows, never after reflection (Q30-4), its
  // icon's GX texels copied for the G-buffer
  const bool item = o.paper && sItemAlbedo != nullptr;
  const bool card = item && rtNameEq("#h37ece27eac0612c8/#h1ca6a21bed950a6f", mt.cls.program.c_str());
  if (card && sItemPicture == nullptr) {
    return false;
  }
  const bool paper = o.paper && deferredPaper();
  // (a character in a menu's camera, the Start menu's Mario: not the room's; GX draws it at its own colour)
  if (charMenuUnlit()) {
    return false;
  }
  // (an aurora sheet: drawn into the G-buffer by its own branch, relay 489; $TTYD_REMAKE_AURORADEF=0: left to GX)
  static const bool auroraOff = envOff("TTYD_REMAKE_AURORADEF");
  if (!deferredLive() || (o.paper && !paper) || o.capture || o.caster || o.meshFog != 0 || o.fadePass != 0 ||
      o.regionPass == 1 || mt.sky || mt.cover || (mt.cls.aurora && auroraOff) || (mt.cls.greenGrey && !leafFwd) || s.uv.empty() ||
      s.idx.empty() || t == nullptr) {
    return false;
  }
  if (paper) {
    decal = mt.paperEye ? 11 : 0; // (Q30-1: an eye's coverage over the card's albedo)
  } else if (decal == 0 && (!lit || mt.blend != kOpaque || kind != rmc::Kind::Surface)) {
    return false;
  }
  // ---- the character passes (room_chars.inc): an #h692e6c1367649064 surface is never drawn itself (0x10); a fading
  // character goes through the model fade, neither the G-buffer nor GX (0x18), and isn't drawn after its fade-out ----
  if (m.bones[size_t(s.bone)].effectMask) {
    return true;
  }
  const CharFade* fade = o.character ? charFade(m, o) : nullptr;
  // (H.2.6 ModelTranslucentRenderer: a map model whose control's alpha is under 1, a see-through arch while its clip
  // has it so (seeAlpha), is composited over the frame at that alpha, not drawn into the G-buffer opaque. Its resolve
  // shaders weren't decoded; the nearest stated rule is the steady-alpha one: the model fade at type 4 at that alpha.
  // $TTYD_REMAKE_SEEFADE=0: drawn opaque, as before)
  static const bool seeFadeOff = envOff("TTYD_REMAKE_SEEFADE");
  CharFade seeFade;
  if (fade == nullptr && !o.character && o.seeAlpha < 0xFF && !seeFadeOff) {
    seeFade.d.s.type = 4;
    seeFade.d.opacity = float(o.seeAlpha) / 255.0f;
    rchm::fadeCalc(seeFade.d.s);
    fade = &seeFade;
  }
  if (fade != nullptr && !fade->shown) {
    return true;
  }
  const bool fading = fade != nullptr && (fade->d.s.type == 1 || fade->d.s.type == 2 || fade->d.s.type == 4);
  if (fading && !(decal == 0 || decal == 7 || decal == 10 || decal == 11)) {
    return true; // (a fading character's decals: left out with it)
  }
  // ---- (end of the character passes' block) ----
  rdef::Item it;
  it.decal = decal;
  bool mtDistAtten = false; // (the decals' projection: the ramp's texture taken)
  // (a sun caster: the surfaces the shadow passes draw, not the grass tufts', Q27 a; nor a base/base translucent the
  // deferred path draws opaque after the opaques (Q29): tik_03's see-through arches, #hd510ffa05c860984 / #hfbcc85c1da437617, cast a
  // blocky gate over the stairs. $TTYD_REMAKE_TRANSCAST=1: they cast, as before)
  static const bool transCast = envOn("TTYD_REMAKE_TRANSCAST");
  it.casts = decal == 0 && !o.noCast && o.blendPass != 2 && (!mt.deferredTrans || transCast);
  it.additive = kind == rmc::Kind::DecalAdd || mt.blend == kAdd;
  // (Q25c: the opacity, x r0 / r1 (script-set, 1 here); X = 1 in the deferred path; the bone's intensity is the
  // light decals' only)
  it.decalStrength = mt.cls.opacity;
  if (decal == 8) {
    const Bone& db = m.bones[size_t(s.bone)];
    it.decalI = db.decalParams ? db.decalI : 1.0f;
    it.decalShadow = db.decalParams ? db.decalShadow : 0.0f;
  }
  // (Q25b: a detail decal's emission x, 1 when the material has none)
  it.emission = rmat::lastEmissionSet() ? rmat::lastEmission() : decal == 2 ? 1.0f : 0.0f;
  std::memcpy(it.mv, mv, sizeof it.mv);
  it.srtOn = rmat::lastSrt(it.srt);
  it.a0 = card ? deferredItemTex(*sItemPicture, sItemAlbedo) : deferredTex(t, nullptr);
  if (it.a0 == 0) {
    return false;
  }
  // _d0 (Q16): the material's own, else the Dummy (F0 0.0097, roughness 0.990)
  if (mt.cls.detailSlot >= 0 && size_t(mt.cls.detailSlot) < mt.tex.size() && !mt.cls.detailDummy) {
    it.d0 = deferredTex(texture(m, mt.tex[size_t(mt.cls.detailSlot)]), nullptr);
  }
  it.d0Uv = mt.cls.detailUv;
  if (bake != nullptr && (decal == 0 || decal == 10)) {
    // (raw bytes, not sRGB-decoded: the remake's own G-buffer t2.b is 1 - the raw _m0.g byte, bin for bin the sRGB
    // decode of what decoding gave (gor_01, audit 6d). $TTYD_REMAKE_M0DECODE=1: decoded, as relay 488 said)
    static const bool m0Decode = envOn("TTYD_REMAKE_M0DECODE");
    it.m0 = deferredTex(bake, &bake->clampObj, !m0Decode);
    it.bakeOcc = mt.cls.bakeOcc;
    it.bakeShadow = mt.cls.bakeShadow;
    it.bakeLum = mt.cls.bakeLum;
  }
  // the pattern lerp (Q20d): the pattern option alone, _p0 on the raw fourth UVs
  if (decal == 0 && mt.cls.usePattern && mt.mulPatternTex >= 0 && !s.uv3.empty()) {
    it.p0 = deferredTex(texture(m, mt.tex[size_t(mt.mulPatternTex)]), nullptr);
    it.pattern = it.p0 != 0;
    std::copy(mt.cls.param1v, mt.cls.param1v + 3, it.param1v);
    it.k = mt.cls.patternK;
  }
  // an aurora sheet (relay 489): #h5c250355f2b03fec and contrast_param.x, _p0 the UV3 mask (its glint picture; none: white),
  // no alpha test (its alpha is the leaf pattern), no pattern lerp
  if (decal == 0 && mt.cls.aurora) {
    it.aurora = true;
    it.pattern = false;
    it.p0 = mt.cls.auroraGlint && mt.cls.patternSlot >= 0 && size_t(mt.cls.patternSlot) < mt.tex.size() && !s.uv3.empty()
                ? deferredTex(texture(m, mt.tex[size_t(mt.cls.patternSlot)]), nullptr)
                : 0;
    std::copy(mt.cls.param1v, mt.cls.param1v + 3, it.param1v);
    it.k = mt.cls.patternK;
  }
  // (the decals' projection: use_distance_atten's ramp in the decal's _p0)
  if (decal != 0 && mt.cls.distAtten && mt.cls.distAttenSlot >= 0 && size_t(mt.cls.distAttenSlot) < mt.tex.size()) {
    it.p0 = deferredTex(texture(m, mt.tex[size_t(mt.cls.distAttenSlot)]), nullptr);
    mtDistAtten = it.p0 != 0;
  }
  it.edge = decal == 0 && mt.cls.edge && !s.uv2.empty();
  std::copy(mt.cls.edgeLinear, mt.cls.edgeLinear + 3, it.edgeColour);
  it.alphaTest = mt.cls.alphaTest && !it.aurora;
  it.alphaRef = float(mt.cls.alphaRef) / 255.0f;
  static const bool noCull = envOn("TTYD_REMAKE_NOCULL");
  it.cull = mt.cullBack && !noCull ? 1 : 0; // (the remake's back is GX's front: the reflectance target's rule)
  it.emission = rmat::lastEmission();
  // the emissive pattern program (rooms spec 2.2, 12.2): its _p0 on the albedo's UVs; the glow its alpha x emission.x
  // as animated (raw, not the GX draw's clamped x times y), the pattern's colour painted in by its alpha x emission.y.
  // Not a decal's or a paper card's. $TTYD_REMAKE_EXEMIT=0: the whole surface glows by the GX draw's value, as before
  static const bool exEmitOff = envOff("TTYD_REMAKE_EXEMIT");
  if (decal == 0 && !paper && !exEmitOff && mt.cls.exEmitSlot >= 0 && size_t(mt.cls.exEmitSlot) < mt.tex.size()) {
    const uint32_t pe = deferredTex(texture(m, mt.tex[size_t(mt.cls.exEmitSlot)]), nullptr);
    if (pe != 0) {
      float ex = 0.0f, ey = 0.0f;
      rmat::lastEmissionXY(ex, ey);
      it.p0 = pe;
      it.pattern = false;
      it.exEmit = true;
      it.emission = ex;
      it.exEmitY = ey;
    }
  }
  rdm::RowIn ri;
  ri.useExtra = mt.cls.useExtra;
  ri.colcorNo = mt.cls.colcorNo;
  ri.metalMask = mt.cls.metalMask;
  ri.applyBloomOff = mt.cls.applyBloomOff;
  static const bool ownRowsOff = envOff("TTYD_REMAKE_OWNROWS");
  if (mt.cls.useExtra >= 2 && !ownRowsOff) {
    OwnRow orw;
    orw.metal = mt.cls.metalMask;
    orw.type = (mt.cls.specCode >> 4) & 3;
    orw.e72 = float(mt.cls.specCode & 15) / 15.0f;
    ri.ownRow = ownRowFor(&mt, orw, mt.name.c_str());
  }
  it.row = rdm::rowId(ri);
  // (a reflection-coated surface: its row's copy with its detail map's numbers, for the light pass's resolve)
  static const bool coatOff = envOff("TTYD_REMAKE_REFLCOAT");
  if (decal == 0 && !paper && mt.coat.refPlane && !coatOff) {
    OwnRow orw;
    orw.baseRow = it.row;
    orw.coat = coatRowValue(m, mt);
    if (const int own = ownRowFor(&mt.coat, orw, mt.name.c_str()); own != 0) {
      it.row = own;
    }
  }
  // after reflection (Q30-4): a character's every deferred-opaque shape (paper or not, its own row kept), and the
  // shapes on a bone whose mask words hold the after-reflection word (#h53d3bb91994e59d5' Gallows1 / 2, #h9db198788a580cca's
  // ropes); never a decal, forward or translucent one. A field item (a card, or its own model: the coin, the heart,
  // the Superbombomb, drawn as characters) isn't AR, but for usu_00's Vivian join-up event's Superbombomb (its icon
  // marked by the event): its opaque shapes AR (0x08, not the paper characters' 0x40) while it's drawn
  const bool fieldItem = item || sItemDrawing;
  const bool itemAr = fieldItem && portIconDrawingAr() != 0;
  it.ar = decal == 0 && (fieldItem ? itemAr : (paper || o.character || m.bones[size_t(s.bone)].afterRefl));
  it.noPaperBit = it.ar && itemAr;
  // ---- the decals' projection (room_decal.inc): the remake's unit box at the decal's bone, B = the bone's
  // model-view x diag(DP1, DP3, DP2) (its mesh never drawn), the rect DP[4..7], the paste type DP[8], the exclusion
  // state from the kind DP[11] (5: the Decal_Exclude_* keys), Decal_DrawPass 1 (after grass), use_distance_atten
  // with its _p0; a surface's stencil bits: the map model (not an object, character or item), a decal receiver ----
  {
    const Bone& db = m.bones[size_t(s.bone)];
    if ((decal >= 1 && decal <= 5) || decal == 8) {
      // (no #h0e31ec3668d93a34: the unit sizes, the whole picture, paste type 0, kind 3 (no exclusion); logged)
      const auto dp = [&](int q, float dflt) { return q < db.decalN ? db.decalP[q] : dflt; };
      const rdcl::A34 b = rdcl::boxMatrix(boneMv, dp(1, 1.0f), dp(2, 1.0f), dp(3, 1.0f));
      std::memcpy(it.boxMv, b.m, sizeof it.boxMv);
      it.rect[0] = dp(4, 0.0f);
      it.rect[1] = dp(5, 0.0f);
      it.rect[2] = dp(6, 1.0f);
      it.rect[3] = dp(7, 1.0f);
      it.paste = int(dp(8, 0.0f) + 0.5f);
      const int dkind = int(dp(11, 3.0f) + 0.5f);
      it.excl = rdcl::stateOf(dkind, (db.decalExcl & 1) != 0, (db.decalExcl & 2) != 0, (db.decalExcl & 4) != 0);
      it.afterGrass = db.decalDrawPass == 1 && decal != 8;
      it.distAtten = mtDistAtten;
      it.box = true;
      if (decal == 8 && envOn("TTYD_REMAKE_DEFERRED_CHECK")) {
        static std::set<const void*> toldBox;
        if (toldBox.insert(&s).second) {
          float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
          for (size_t v = 0; v + 2 < s.pos.size(); v += 3) {
            for (int q = 0; q < 3; q++) {
              lo[q] = std::min(lo[q], s.pos[v + q]);
              hi[q] = std::max(hi[q], s.pos[v + q]);
            }
          }
          RLOG("light decal box %s %s: DP %d (%.2f %.2f %.2f %.2f), mesh %.2f..%.2f %.2f..%.2f %.2f..%.2f, posed %d, "
               "boneMv cols %.2f %.2f %.2f",
               RK(m.file), RK(s.name), db.decalN, dp(0, 0), dp(1, 0), dp(2, 0), dp(3, 0), lo[0], hi[0], lo[1], hi[1],
               lo[2], hi[2], int(posed),
               std::sqrt(boneMv[0][0] * boneMv[0][0] + boneMv[1][0] * boneMv[1][0] + boneMv[2][0] * boneMv[2][0]),
               std::sqrt(boneMv[0][1] * boneMv[0][1] + boneMv[1][1] * boneMv[1][1] + boneMv[2][1] * boneMv[2][1]),
               std::sqrt(boneMv[0][2] * boneMv[0][2] + boneMv[1][2] * boneMv[1][2] + boneMv[2][2] * boneMv[2][2]));
        }
      }
      static int toldNone = 0;
      if (db.decalN < 12 && toldNone < 20) {
        toldNone++;
        RLOG("decal box: %s %s has %d decal floats (missing ones: unit size, whole picture, paste 0, kind 3)",
             RK(m.file), RK(s.name), db.decalN);
      }
    }
    it.mapModel = decal == 0 && !paper && !o.object && !o.character && !fieldItem;
    it.decalReceiver = decal == 0 && db.decalReceiver;
  }
  // ---- the sun's casters: of the map model's own shapes only those whose bone says #h9b7aa806d546a3e9 1 cast (mri_01's and
  // usu_00's ground); its shadow models (type 9) cast through deferredCastOnly; its other shapes never do (the
  // remake's tik_03 cascades hold nothing; usu_00's backdrop, cliffs and mountains stretched our cascades' depth until
  // the houses' shadows washed out). $TTYD_REMAKE_MAPCAST=1: every map shape casts, as before
  static const bool mapCastAll = envOn("TTYD_REMAKE_MAPCAST");
  if (it.mapModel && !mapCastAll && shadowTypeOf(m, s.bone) != 1) {
    it.casts = false;
  }
  // ---- (the sun's casters)
  // ---- (the decals' projection)
  it.noSunShadow = decal == 0 && m.bones[size_t(s.bone)].noSunShadow;
  if (paper && decal == 11) {
    it.cull = 0;
    it.casts = false;
  } else if (paper) {
    // (6.2: both faces, the lit one the camera's; its self-light max(paperCharEmissive, the material's own); a hard
    // cut at #hf0542e314070be61, the fetch at LOD bias -0.5, opacity not read (Q30-1); no bake, no sun cast while the
    // set shows paper shadows (Q27 a))
    const float own = rmat::lastEmissionSet() ? rmat::lastEmission() : 0.0f;
    if (!item) {
      it.row = own > 0.0f ? 15 : 14;
      it.emission = std::max(rprm::chara().emission, own);
    }
    // (a field item's card, #h1ca6a21bed950a6f: double sided with its geometric normal, cut at its #hf0542e314070be61 on the plain
    // fetch, stencil 0 (no paper bit, so no SSAO), its own rows 6-8 by the row rule)
    it.face = !item;
    it.cull = 0;
    it.alphaTest = true;
    if (!item) {
      it.alphaRef = mt.paperRef; // (Q30-1: the hard cut, at 0.5 or 0)
    }
    it.m0 = 0;
    it.bakeOcc = it.bakeShadow = it.bakeLum = false;
    it.pattern = false;
    it.p0 = 0;
    it.edge = false;
    it.casts = !rprm::room().psVisible;
  }
  // ---- the coating (room_coating.cpp): a surface whose material names the aniso coating, with its tangent map
  if (decal == 0 && !paper && mt.coat.on) {
    it.coat = mt.coat;
    if (mt.coat.tmSlot >= 0 && size_t(mt.coat.tmSlot) < mt.tex.size()) {
      it.tm = deferredTex(texture(m, mt.tex[size_t(mt.coat.tmSlot)]), nullptr);
    }
  }
  // ---- (the coating)
  // ---- the normal maps (use_normal_map): a surface or forward translucent with its map and its tangents; not a
  // paper card, a decal or a fading shape (their own programs)
  if ((decal == 0 || decal == 10) && !paper && !fading && mt.cls.normalMap && tan != nullptr &&
      mt.cls.normalSlot >= 0 && size_t(mt.cls.normalSlot) < mt.tex.size() && !s.nrm.empty() &&
      (mt.cls.normalUv0 || !s.uv1.empty())) {
    it.n0 = deferredNormalTex(texture(m, mt.tex[size_t(mt.cls.normalSlot)]));
    it.nmUv0 = mt.cls.normalUv0;
    std::copy(mt.cls.normalSrt, mt.cls.normalSrt + 6, it.nmSrt);
  }
  // ---- (the normal maps)
  // ---- the character passes (room_chars.inc): the silhouette's source; a caster's own shapes ----
  it.silRole = paper && decal == 0 && !item ? sCharRole : 0;
  if (!paper && modelStencil(m)) {
    it.noStencilRecv = true;
    it.casts = false;
  }
  // ---- (end of the character passes' block) ----
  rdef::MeshDesc md;
  md.key = &s;
  md.pos = pos;
  md.nrm = nrm;
  md.uv[0] = s.uv.data();
  md.uv[1] = s.uv1.empty() ? nullptr : s.uv1.data();
  md.uv[2] = s.uv2.empty() ? nullptr : s.uv2.data();
  md.uv[3] = s.uv3.empty() ? nullptr : s.uv3.data();
  md.tan = tan; // (the normal maps, the coating: _t0 posed as the normal)
  md.nv = s.pos.size() / 3;
  md.idx = s.idx.data();
  md.ni = s.idx.size();
  if (fading) {
    // ---- the character passes: a fading shape (decal 12), its constants this calc (S4.0, S4.1.2) ----
    it.decal = 12;
    it.casts = false;
    it.ar = false;
    it.silRole = 0;
    it.noStencilRecv = false;
    it.fadeF = fade->d.s.f;
    it.fadeT4 = fade->d.s.t4;
    it.fadeProgram = paper ? 0 : 1;
    it.fadeOpacity = mt.cls.opacity * (fade->d.s.type == 4 ? fade->d.opacity : 1.0f);
    it.fadeClass = (paper && decal == 0) || (!paper && mt.blend == kOpaque) ? 0 : 1;
    it.fadeOpts = uint8_t(paper ? 3 : 7); // (sun and its shadow; a lit model its specular IBL too)
    return rdef::offer(md, posed, it);
  }
  if (decal == 10) {
    // (Q29: its class, depth write and sort keys; its options; its normal map above (use_normal_map); lamps and
    // probe shadow not yet (the lamps stage))
    it.fwdClass = mt.cls.fwdClass;
    it.fwdBlendString = mt.cls.fwdBlendString;
    it.renderOrder = mt.cls.renderOrder;
    it.fwdOpts = mt.cls.fwdOpts;
    it.bloomMask = rdm::rowBase(it.row).bloomMask; // (the row's e8; rows 14 / 15 aren't forward)
    it.model = &m;
    it.emission = rmat::lastEmissionSet() ? rmat::lastEmission() : 0.0f;
    if (leafFwd) {
      // ---- the tracing-paper leaves: blended over, no depth write, its light the group's picture; its alpha test
      // the set's alphaTestThreshold on _a0's alpha; no bake, pattern, normal map or bloom mask (the leaves feed
      // the bloom); not a sun caster
      rdef::TexDesc td;
      td.key = sLeafCur->dkey;
      td.bytes = sLeafCur->dpx.data();
      td.size = sLeafCur->dpx.size();
      td.w = td.h = rlf::kN;
      td.levels = 1;
      td.fmt = uint32_t(GX_TF_RGBA8_PC);
      td.srgb = true;
      td.wrapS = td.wrapT = int(GX_CLAMP);
      it.d0 = rdef::tex(td);
      td.key = sLeafCur->bkey;
      td.bytes = sLeafCur->bpx.data();
      td.size = sLeafCur->bpx.size();
      const uint32_t back = rdef::tex(td); // (the back light's picture, in the p0 slot)
      if (it.d0 == 0 || back == 0) {
        return false;
      }
      const rlf::Layer& L = sLeafCur->layer;
      const rdm::V3 rst = rlf::rest(L);
      it.leafRest[0] = rst.x, it.leafRest[1] = rst.y, it.leafRest[2] = rst.z;
      it.leafFloor = 1.0f - L.maxLayerAlpha;
      it.leafAlphaScale = rprm::room().layerAlphaScale;
      it.leaf = true;
      it.leafGroup = sLeafCurGroup;
      it.leafMap[0] = L.zlo;
      it.leafMap[1] = 1.0f / std::max(L.zhi - L.zlo, 1e-3f);
      it.leafMap[2] = L.ylo;
      it.leafMap[3] = 1.0f / std::max(L.yhi - L.ylo, 1e-3f);
      it.m0 = it.n0 = 0;
      it.p0 = back;
      it.bakeOcc = it.bakeShadow = it.bakeLum = false;
      it.pattern = false;
      it.edge = false;
      it.casts = false;
      it.alphaTest = true;
      it.alphaRef = rprm::room().layerAlphaTest;
      it.fwdClass = rdm::kFwdOver;
      it.fwdBlendString = false;
      it.fwdOpts = 0;
      it.bloomMask = 0.0f;
      it.emission = 0.0f;
      // ---- (the tracing-paper leaves)
    }
    return rdef::offer(md, posed, it);
  }
  const bool took = rdef::offer(md, posed, it);
  // a decal the deferred path took as its box is its own: GX's quad of it, drawn too, was covered by the light pass on
  // the G-buffer's pixels but stayed over everything else (usu_00's tree decal standing over the sky as a dark
  // column). The remake projects it onto the G-buffer only. $TTYD_REMAKE_DECALGXTOO=1: GX draws it too, as before
  static const bool gxToo = envOn("TTYD_REMAKE_DECALGXTOO");
  return took && it.box && !gxToo;
}

// ---- the sun's casters: a shadow model (a shape whose bone's #h9b7aa806d546a3e9 is 9: gor_01's Shadow, win_00's
// #hce152464f2136628 / R2, #hdb10ac8c85976031's #hacc733771c372190..12) casts the sun shadow and is never drawn (its triangles in castIdx); into
// the cascades as a caster alone. pos / nrm: its vertices as drawn (posed when skinned); mv its model view
void deferredCastOnly(const Model& m, const Shape& s, const float (*mv)[4], const DrawOpts& o, const float* pos,
                      const float* nrm, bool posed) {
  static const bool off = envOff("TTYD_REMAKE_SHADOWMODELCAST");
  if (off || !deferredLive() || s.castIdx.empty() || o.capture || o.caster || o.meshFog != 0 || o.fadePass != 0 ||
      o.regionPass == 1 || o.blendPass == 2 || o.noCast || pos == nullptr || shadowTypeOf(m, s.bone) != 9) {
    return; // (castIdx also holds the blocks' and coins' stencil-shadow shapes, types 5 and 2: not sun casters)
  }
  rdef::Item it;
  it.casts = true;
  it.castOnly = true;
  std::memcpy(it.mv, mv, sizeof it.mv);
  static const bool noCull = envOn("TTYD_REMAKE_NOCULL");
  const bool cullBack = size_t(s.mat) < m.mats.size() && m.mats[size_t(s.mat)].cullBack;
  it.cull = cullBack && !noCull ? 1 : 0;
  rdef::MeshDesc md;
  md.key = &s.castIdx;
  md.pos = pos;
  md.nrm = nrm;
  md.uv[0] = s.uv.empty() ? nullptr : s.uv.data();
  md.nv = s.pos.size() / 3;
  md.idx = s.castIdx.data();
  md.ni = s.castIdx.size();
  rdef::offer(md, posed, it);
}
// ---- (the sun's casters)

// the diffuse IBL's cube (4.5): the set's own name, its levels read once from the player's files
void deferredCube(const std::string& name) {
  static std::string held = "";
  if (name == held) {
    return;
  }
  held = name;
  int size = 0, mips = 0;
  std::vector<uint32_t> texels;
  if (!name.empty() && rset::cubeLevels(root(), rprm::room().name, name, size, mips, texels)) {
    rdef::diffuseCube(name.c_str(), size, mips, texels.data());
    RLOG("deferred: diffuse cube %s (%d, %d mips)", name.c_str(), size, mips);
  } else if (rset::cubeLevels(root(), rprm::room().name, rset::iblFallback(1), size, mips, texels)) {
    // (a name not found: the slot's fallback, env0Diffuse-CC)
    rdef::diffuseCube(rset::iblFallback(1), size, mips, texels.data());
    RLOG("deferred: diffuse cube %s (%s not found: the fallback)", rset::iblFallback(1), name.c_str());
  } else {
    rdef::diffuseCube(name.c_str(), 0, 0, nullptr);
    RLOG("deferred: no diffuse cube (%s)", name.empty() ? "no name" : name.c_str());
  }
}

// (room_lamps.cpp) this frame's lamps for the deferred path
extern "C" void portRemakeDeferredLamps(const float camView[3][4], const rdef::Light* light, const char* root);

// this frame's G-buffer task and its light, the 3D camera's projection and viewport current (lightPass)
void deferredFrame(const PortRoomLight& in, Mtx camView) {
  if (!rdef::on()) {
    return;
  }
  // (the coatings' clock: the environment's running time, in whole game ticks of 1/30 s; sStatFrame counts the 60 a
  // second frames)
  rcoat::setTime(float(sStatFrame / 2u) / 30.0f);
  // the probe volumes, once a set (4.2; the floor heights only where the set has them, Q22)
  static unsigned giHeld = ~0u;
  if (giHeld != sGiGen) {
    giHeld = sGiGen;
    // (a battle stage's probes only when its set has a probe file of its own: the remake has none for most stages
    // and runs them on the default cubes with the probes reset (rooms spec 12.4), so the theatre's borrowed ones,
    // baked for the red hall, tinted every unit brown. $TTYD_REMAKE_STAGEGIBORROW=1: borrowed, for A/B)
    static const bool borrowGi = envOn("TTYD_REMAKE_STAGEGIBORROW");
    const bool ok = roomAxesOk() && (sStageAxes || !sStageGi) && !(sInBattleStage && sStageGiBorrowed && !borrowGi) && sGi.nx > 0 && sGi.ny > 0 && sGi.nz > 0 &&
                    sGi.lobes.size() == size_t(sGi.nx) * size_t(sGi.ny) * size_t(sGi.nz) * 12;
    rdef::gi(sGiGen, ok ? sGi.nx : 0, sGi.ny, sGi.nz, sGi.org, sGi.step, ok ? sGi.lobes.data() : nullptr,
             ok && sGi.yoffOn && !sGi.yoff.empty() ? sGi.yoff.data() : nullptr,
             ok && sGi.sunVisRaw.size() == size_t(sGi.nx) * size_t(sGi.ny) * size_t(sGi.nz) ? sGi.sunVisRaw.data()
                                                                                             : nullptr);
  }
  const rprm::Block& b = rprm::live();
  const rprm::Room& r = rprm::room();
  deferredCube(r.ok ? rset::iblName(b.iblSpec, b.iblDiff, b.iblMetal, 1) : std::string());
  rdef::Light L;
  // view to the room's axes (as the reflection stage's), and view points into the room's units: the camera undone,
  // then the world into the remake room
  {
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
      parityDirToRoom(c, o);
      for (int i = 0; i < 3; i++) {
        L.viewToRoom[i][j] = o[i];
      }
    }
    Mtx camInv, m;
    if (PSMTXInverse(camView, camInv) != 0) {
      if (roomAxesOk()) {
        PSMTXConcat(sToRemake, camInv, m);
      } else {
        PSMTXCopy(camInv, m);
      }
      std::memcpy(L.viewToRoomPos, m, sizeof L.viewToRoomPos);
    }
  }
  std::copy(in.sunView, in.sunView + 3, L.sunView);
  L.gcParts = deferredGc();
  L.ssrForward = r.ok && b.ssrFwd;
  L.ssao = r.ok && r.ssaoVisible && rperf::roomLight() == 0; // (none at the lighter room light: ssaoMode's note)
  // (Q30-2: the set's probe shadow values, the character set's Ipera)
  L.shadeP = r.ok ? b.bakedShade : 1.0f;
  L.shadeBright = r.ok && b.probeShadowBright;
  L.shadeEl = r.ok ? b.probeEnhLo : 0.0f;
  L.shadeEh = r.ok ? b.probeEnhHi : 0.0f;
  L.shadeIpera = rprm::chara().bakedShade;
  L.shadeW = r.ok && b.glowGain != 0.0f ? b.hlLevel / 255.0f : 0.0f;
  for (int c = 0; c < 3; c++) {
    L.shadowColor[c] = r.ok && r.evShadow ? std::clamp(r.evShadowRgb[c], 0.0f, 1.0f) : 1.0f;
  }
  L.shadeBs = r.ok ? b.shCorrScale : 1.0f;
  L.shadeBegin = r.ok ? std::min(b.shCorrBegin, 0.99f) : 0.0f;
  L.ssaoRadius = r.ssaoRadius;
  L.ssaoBias = r.ssaoBias;
  L.ssaoPower = r.ssaoPower;
  float toward[3];
  if (r.ok) {
    rprm::sunNow(toward, L.sunRgb);
  }
  L.sunShadow = r.ok && b.sunShadow && r.dynShadow;
  if (r.ok) {
    // the cascades (Q26b, Q27, Q28-4): their own direction where the set has one (gor_01's), else the event's
    // shadow light when on, else the env sun's (the receive's N.L and normal offset always the env sun's); the
    // scene box: the fixed box (Manual: centre +- size / 2, Battle: the built-in one), else the casters' (the map's
    // collision box, useMapAabbForSceneAabb: not had, the casters')
    rdef::Light::Shadow& sh = L.shadow;
    if (r.dsOwnDir) {
      const rdm::V3 t = rdm::shadowTravel(r.dsAz, r.dsAlt);
      sh.travel[0] = t.x, sh.travel[1] = t.y, sh.travel[2] = t.z;
    } else if (r.evShadow) {
      const rdm::V3 t = rdm::shadowTravel(r.evShadowAz, r.evShadowAlt);
      sh.travel[0] = t.x, sh.travel[1] = t.y, sh.travel[2] = t.z;
    } else {
      for (int k = 0; k < 3; k++) {
        sh.travel[k] = -toward[k];
      }
    }
    sh.mapSet = r.dsMapSet;
    std::copy(r.dsFlags, r.dsFlags + 4, sh.flags);
    std::copy(r.dsFar, r.dsFar + 4, sh.far);
    std::copy(r.dsParams, r.dsParams + 4, sh.params);
    std::copy(r.dsBias, r.dsBias + 3, sh.bias);
    sh.blendBand = r.dsBand;
    // (the map box first, Q28-5: preset 12 or useMapAabbForSceneAabb; the map's collision box isn't had: the
    // casters')
    const bool mapBox = r.dsMapBox || (r.dsFlags[0] != 0.0f && int(r.dsFlags[3]) == 12);
    if (r.dsFixedBox && !mapBox) {
      const bool battle = r.dsFixedPreset == 1;
      for (int k = 0; k < 3; k++) {
        const float c = battle ? rdm::kBattleBoxCentre[k] : r.dsFixedCenter[k];
        const float z = battle ? rdm::kBattleBoxSize[k] : r.dsFixedSize[k];
        sh.boxMin[k] = c - 0.5f * z;
        sh.boxMax[k] = c + 0.5f * z;
      }
      sh.box = 1;
    }
    sh.ddT1 = r.ddOn ? r.ddEnd : 0.0f;
    sh.ddT0 = rdm::ddClampT0(r.ddStart, r.ddEnd);
    sh.extNew = r.dsExtNew;
    sh.extBias = r.dsExtBias;
  }
  if (r.ok) {
    std::copy(b.ambient, b.ambient + 3, L.ambient);
    for (int k = 0; k < 3; k++) {
      L.diffMul[k] = b.diffIbl[k] * b.diffExp;
    }
    L.rotH = b.rotH * 0.017453293f;
    L.rotV = b.rotV * 0.017453293f;
    L.indirect = b.indirect;
    L.indirectSat = b.indirectSat;
    L.darkness = b.sunShadowDark;
    L.toOcclusion = r.rsToOcclusion;
    L.mulRatio = b.dynMulBake;
    L.iblK = r.diffIblWrap;
    L.iblKexp = r.diffIblExp;
    L.aoMix = b.ao;
  }
  for (int i = 0; i < 64; i++) {
    const rdm::Row w = rdm::rowBase(i);
    float tint = 1.0f, desat = 0.0f;
    rdm::rowSpec(i, b.specGroup, b.specGray, tint, desat);
    const float v[16] = {w.metal, w.bake,    w.bloomMask, w.overall, w.ratio, w.unlit, w.h,  w.giScale,
                         w.add[0], w.add[1], w.add[2],    0.0f,      tint,    desat,   0.0f, 1.0f};
    std::copy(v, v + 16, L.rows[i]);
  }
  if (sOwnRowRoom == sRoomName) {
    for (size_t i = 0; i < sOwnRows.size() && i < 34; i++) {
      const OwnRow& o = sOwnRows[i].second;
      if (o.baseRow >= 0 && o.baseRow < 64) {
        std::copy(L.rows[o.baseRow], L.rows[o.baseRow] + 16, L.rows[30 + i]);
        L.rows[30 + i][11] = o.coat;
        continue;
      }
      const float desat = o.type < 2 ? b.specGray[o.type] : 0.0f;
      const float v[16] = {o.metal ? 1.0f : 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                           b.specGroup[o.type], desat, o.e72, 1.0f};
      std::copy(v, v + 16, L.rows[30 + i]);
    }
  }
  {
    // the characters' rows 14 / 15 (6.2), rewritten each frame from the character set: direct intensity (the
    // overall scale), the lighting ratio / 100, the shading type (the wrap), the indirect intensity (the probes'
    // share), the add colour when on; the baked sun shade applies (direction 0.2 >= 0): the baked shade
    // b, sampled from shadowLight per pixel in the light pass (Q30-2)
    const rprm::Chara& ch = rprm::chara();
    for (int i : {14, 15}) {
      L.rows[i][1] = 1.0f;
      L.rows[i][3] = ch.direct;
      L.rows[i][4] = ch.ratio / 100.0f;
      L.rows[i][6] = ch.shading;
      L.rows[i][7] = ch.indirect;
      for (int k = 0; k < 3; k++) {
        L.rows[i][8 + k] = ch.addOn ? ch.add[k] : 0.0f;
      }
    }
  }
  if (r.ok) {
    for (int k = 0; k < 3; k++) {
      L.specMul[k] = b.specAmb[k] * b.specExp;
      L.metalMul[k] = b.metalIbl[k] * b.metalExp;
      L.upView[k] = in.upView[k];
    }
    L.rotHMetal = b.rotHMetal * 0.017453293f;
    L.exposure = in.exposure;
    L.rotVMetal = b.rotVMetal * 0.017453293f;
    L.ssr = in.ssr != 0;
    L.ssrNy = in.ssrNormalY;
    L.ssrNyAbs = in.ssrNormalYAbs;
    L.ssrRayZ = in.ssrRayZ;
    L.ssrDirect = in.ssrDirect;
  }
  // the lamps (room_lamps.cpp): their list, shadow casters and darkness filter for this frame, before the frame takes
  // them
  portRemakeDeferredLamps(camView, &L, root().c_str());
  // (the character passes: the silhouette off by the set's /etc/disablePlayerSil or a battle; the Stop state)
  L.silOff = r.noSilhouette || sInBattle;
  L.silStop = sPlayerStop;
  // the reflection coating: this frame's plane (its draw's record) and the set's resolve values
  L.coat.on = sCoatPlane.on;
  std::memcpy(L.coat.toPlane, sCoatPlane.inv, sizeof L.coat.toPlane);
  L.coat.tex = sCoatPlane.tex;
  for (int c = 0; c < 3; c++) {
    L.coat.intensity[c] = b.rmapI * b.rmapIv[c];
  }
  L.coat.bakeK = b.rmapBake;
  L.coat.dynK = b.rmapDyn;
  L.coat.useDetail = b.rmapDetail;
  static const bool sunSpecToo = envOn("TTYD_REMAKE_SUNSPECTOO");
  L.skipSun = b.skipSun && !sunSpecToo;
  if (sCoatPlane.on) {
    static std::string told;
    if (told != sRoomName) {
      told = sRoomName;
      RLOG("reflection coating %s: intensity %.2f x (%.2f %.2f %.2f), bake %.2f, dynamic %.2f, detail %.2f, skip sun %d",
           sRoomName.c_str(), b.rmapI, b.rmapIv[0], b.rmapIv[1], b.rmapIv[2], b.rmapBake, b.rmapDyn, b.rmapDetail,
           b.skipSun ? 1 : 0);
    }
  }
  sCoatPlane = {};
  rdef::frame(L);
}
