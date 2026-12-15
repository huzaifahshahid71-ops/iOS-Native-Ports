// (included by remake_3d.cpp, after the deferred path's room side) the stage curtain's planar shadow
// (port/include/port/room_curtain.h, port/settings/features/room_curtain.cpp): the curtain model's shapes handed
// over as they reach their draw. Its shadow shapes (ui/basic, a material named for a shadow: the same ones the plain
// path multiplies over what is under them) are the casters, taken from GX; its other shapes, the cloth, are the
// receivers, drawn by GX as usual. The material's planar-shadow marks (its user data) are not read here: the shadow
// materials are the curtain's casters and the rest its receivers, which is what those marks say for this model.

// the remake's stage curtain (the one model with planar-shadow shapes)
bool curtainModel(const Model& m) {
  const size_t sl = m.file.find_last_of('/');
  std::string leaf = m.file.substr(sl == std::string::npos ? 0 : sl + 1);
  leaf = leaf.substr(0, leaf.find('.'));
  return leaf == "OFF_d_maku_center";
}

bool curtainTake(Model& m, const Material& mt, Shape& s, const float (*mv)[4], const DrawOpts& o, const float* pos,
                 Tex* t) {
  if (!rcur::on() || o.capture || o.caster || o.meshFog != 0 || o.fadePass != 0 || s.uv.empty() || s.idx.empty() ||
      pos == nullptr || !curtainModel(m)) {
    return false;
  }
  rcur::Shape cs;
  cs.name = s.name.c_str();
  cs.caster = mt.cls.program == "ui/basic" && mt.blend == kMul && mt.name.find("Shadow") != std::string::npos;
  // (the casters' red without their picture: the upper swags' plateau, else the side shadows')
  cs.fallback = rtNameEq("#h220a270af07259df", mt.name.c_str()) ? roffm::kUpperShadowR : roffm::kSideShadowR;
  std::memcpy(cs.mv, mv, sizeof cs.mv);
  cs.srtOn = rmat::lastSrt(cs.srt);
  cs.pos = pos;
  cs.uv = s.uv.data();
  cs.nv = s.pos.size() / 3;
  cs.idx = s.idx.data();
  cs.ni = s.idx.size();
  if (t != nullptr && t->ok && !t->gx.empty()) {
    cs.tex.key = t;
    cs.tex.bytes = t->gx.data();
    cs.tex.size = t->gx.size();
    cs.tex.w = t->w;
    cs.tex.h = t->h;
    cs.tex.packed = t->packed;
    cs.tex.rows = t->linear;
    cs.tex.fmt = t->packed ? uint32_t(t->pcFmt) : uint32_t(t->linear ? GX_TF_RGBA8_PC : GX_TF_RGBA8);
    cs.tex.srgb = t->srgb;
    cs.tex.wrapS = int(GXGetTexObjWrapS(&t->obj));
    cs.tex.wrapT = int(GXGetTexObjWrapT(&t->obj));
  }
  // (a cloth shape's cut-out: its alpha test, as gxBlend sets it for an opaque material)
  cs.alphaRef = !cs.caster && mt.cls.alphaTest ? float(mt.cls.alphaRef) / 255.0f : -1.0f;
  return rcur::take(cs);
}

void curtainFlush() { rcur::flush(); }
