// (included by room_deferred.cpp inside namespace rdef, its anonymous namespace open, after the character passes) the
// deferred decals' projection, as the remake projects them: a decal is never its shape's mesh but the renderer's own
// unit box (x, z in +-0.5, y from 0 down to -1) placed by its bone's matrix x diag(DP[1], DP[3], DP[2]). Each pixel
// under it rebuilds its G-buffer point from depth, carries it into the box (q = B^-1 P), is discarded outside the box,
// and samples the decal's picture at (q.x + 0.5, q.z + 0.5) through the DecalParams rect (texsrt0 dropped: the
// identity in all the data). Zero alpha discards; paste type 1 weighs alpha by saturate(N . A)^2 (A the box's +y in
// view space); use_distance_atten by _p0.r at (|q.y|, 0.5). The stencil tests by the decal's exclusion kind read the
// G-buffer's stencil bits (t4): our single G-buffer holds the after-reflection surfaces (0x08) beside the rest, so
// the main pass's table paints only the pixels without 0x08 and the AR re-run's table (AR_DeferredDecal: the
// unmasked default decals again, depth test off, no after-grass or receiver-only decal) is the only one painting the
// 0x08 pixels; both are one draw per decal, the table picked per pixel. Each draw rasterises the screen rect around
// the box's corners (a superset of its footprint; the whole screen with the camera inside the box, for every kind:
// the correct-looking choice over the remake's vanishing base decals). At most 80 decals a frame, the frustum's cull
// first. The light decals (after the light pass) and the shadow decals take the same projection. The formulas are
// port/include/port/remake_decal_math.h's.

// this frame's inverse projection, viewport and depth range for the pixels' points (pushed with the packet)
struct DecalU {
  float invProj[16];
  float vp[4];
  float dr[4];
};
static_assert(sizeof(DecalU) % 16 == 0);

constexpr const char* kBoxWgsl = R"(
// ---- the decals' projection (room_decal.inc) ----
struct DU {
  inv_proj: mat4x4f,
  vp: vec4f,
  dr: vec4f,
};
@group(2) @binding(10) var<uniform> bdu: DU;
@group(2) @binding(11) var bd_depth: texture_depth_2d;
@group(2) @binding(12) var bd_n: texture_2d<f32>;
@group(2) @binding(13) var bd_st: texture_2d<u32>;
@group(3) @binding(10) var<uniform> blu: DU;
@group(3) @binding(13) var bl_st: texture_2d<u32>;

struct BOut {
  @builtin(position) clip: vec4f,
  @location(0) @interpolate(flat) inst: u32,
};
struct DOut {
  @location(0) t0: vec4f,
  @location(1) t1: vec4f,
  @location(2) t2: vec4f,
  @location(3) t3: vec4f,
};
// the check's tap ($TTYD_REMAKE_DEFERRED_CHECK): fs_box_decal's fragments on the every-8th-pixel lattice (x, y = 4 mod
// 8), up to 12 kept and 4 rejected, 23 vec4s each; written only when bound at full size
struct DTap {
  n: atomic<u32>,
  m: atomic<u32>,
  p1: u32,
  p2: u32,
  rec: array<vec4f>,
};
@group(2) @binding(14) var<storage, read_write> dtap: DTap;
fn dtap_claim(p: vec2i, kept: bool) -> i32 {
  if (arrayLength(&dtap.rec) < 368u || (p.x & 7) != 4 || (p.y & 7) != 4) {
    return -1;
  }
  if (kept) {
    let k = atomicAdd(&dtap.n, 1u);
    return select(-1, i32(k) * 23, k < 12u);
  }
  let k = atomicAdd(&dtap.m, 1u);
  return select(-1, i32(12u + k) * 23, k < 4u);
}
// a record's outputs (how: 2 the zero-alpha discard, 3 written)
fn dtap_out(tb: i32, o: DOut, how: f32) {
  if (tb >= 0) {
    dtap.rec[tb + 17] = o.t0;
    dtap.rec[tb + 18] = o.t1;
    dtap.rec[tb + 19] = o.t2;
    dtap.rec[tb + 20] = o.t3;
    dtap.rec[tb + 22].w = how;
  }
}
// the screen rect around the box (its NDC corners in the item's edge: x0, y0, x1, y1), two triangles
@vertex
fn vs_box(@builtin(vertex_index) vi: u32, @builtin(instance_index) inst: u32) -> BOut {
  let r = items[inst].edge;
  var k = array<vec2f, 6>(vec2f(0.0, 0.0), vec2f(1.0, 0.0), vec2f(0.0, 1.0), vec2f(0.0, 1.0), vec2f(1.0, 0.0),
                          vec2f(1.0, 1.0));
  let c = k[vi];
  var o: BOut;
  o.clip = vec4f(mix(r.x, r.z, c.x), mix(r.y, r.w, c.y), 0.0, 1.0);
  o.inst = inst;
  return o;
}
// the pixel's point (view space): NDC from the viewport, the depth as NDC z through the depth range, the inverse
// projection, divided
fn box_view(ip: mat4x4f, vp: vec4f, dr: vec4f, px: vec2f, d: f32) -> vec3f {
  let ndc = vec2f((px.x - vp.x) / vp.z * 2.0 - 1.0, 1.0 - (px.y - vp.y) / vp.w * 2.0);
  let z = (d - dr.x) / max(dr.y - dr.x, 1e-6);
  let h = vec4f(ndc, z, 1.0) * ip;
  return h.xyz / h.w;
}
// q = B^-1 P (B^-1's rows in the item's nm)
fn box_q(it: Item, pv: vec3f) -> vec3f {
  let h = vec4f(pv, 1.0);
  return vec3f(dot(it.nm0, h), dot(it.nm1, h), dot(it.nm2, h));
}
// kept inside the box, a point on a face kept (NaN from an empty pixel fails)
fn box_in(q: vec3f) -> bool {
  return abs(q.x) <= 0.5 && abs(q.y + 0.5) <= 0.5 && abs(q.z) <= 0.5;
}
// u0 = q.x + 0.5, v0 = q.z + 0.5 through the rect (DP6 - DP4, DP7 - DP5, DP4, DP5)
fn box_uv(it: Item, q: vec3f) -> vec2f {
  return (vec2f(q.x, q.z) + vec2f(0.5)) * it.srt0.xy + it.srt0.zw;
}
// the stencil tables (rdcl passPixel): flags.w bits 0-3 the exclusion state, bit 4 after grass. A pixel with 0x08 by
// the AR re-run's table (read masks with 0x08, ref 0x08; exclude obj: the AR map or chara pixels), else the main's
// (ref 0); 9 receiver only (our 0x20), main only
fn box_pass(fw: u32, st: u32) -> bool {
  let s = fw & 15u;
  if ((st & 8u) != 0u) {
    if ((fw & 16u) != 0u) {
      return false;
    }
    if (s == 0u) {
      return true;
    }
    if (s == 3u) {
      return (st & 0x88u) == 0x08u;
    }
    if (s == 4u) {
      return (st & 0xc0u) != 0u;
    }
    if (s == 5u) {
      return (st & 0x48u) == 0x08u;
    }
    if (s == 6u) {
      return (st & 0xc8u) == 0x48u;
    }
    if (s == 7u) {
      return (st & 0xc8u) == 0x08u;
    }
    if (s == 8u) {
      return (st & 0xc8u) == 0x88u;
    }
    return false;
  }
  if (s == 0u) {
    return true;
  }
  if (s == 3u) {
    return (st & 0x80u) == 0u;
  }
  if (s == 4u) {
    return 0u < (st & 0xc0u);
  }
  if (s == 5u) {
    return (st & 0x40u) == 0u;
  }
  if (s == 6u) {
    return (st & 0xc0u) == 0x40u;
  }
  if (s == 7u) {
    return (st & 0xc0u) == 0u;
  }
  if (s == 8u) {
    return (st & 0xc0u) == 0x80u;
  }
  if (s == 9u) {
    return (st & 0x20u) != 0u;
  }
  return false;
}
// our t1's view normal (the spheremap of |z|, its sign in the alpha)
fn box_normal(t: vec4f) -> vec3f {
  let e = t.xy - vec2f(0.5);
  let az = clamp(1.0 - 8.0 * dot(e, e), 0.0, 1.0);
  let s = sqrt(8.0 * az + 8.0);
  return vec3f(e * s, select(az, -az, t.w < 0.5));
}

// a G-buffer decal (kind 1 base, 2 detail, 6 detail's replaces, 3 occlusion, 4 shadow, 5 multimap): the blend states
// do the over / min / max per target (boxBuild), as the mesh decals did
fn fs_box_decal_body(in: BOut, rep: bool) -> DOut {
  let it = items[in.inst];
  let f = it.flags.x;
  let fw = it.flags.w;
  let p = vec2i(in.clip.xy);
  let dz = textureLoad(bd_depth, p, 0);
  let st = textureLoad(bd_st, p, 0).r;
  let nt = textureLoad(bd_n, p, 0);
  let pv = box_view(bdu.inv_proj, bdu.vp, bdu.dr, in.clip.xy, dz);
  let q = box_q(it, pv);
  let uv = box_uv(it, q);
  // (every map sampled in uniform control flow: _a0 at LOD 0, _d0 at its own LOD, the distance ramp)
  let a = textureSampleLevel(a0_t, a0_s, uv, 0.0);
  let d = textureSample(d0_t, d0_s, uv);
  let ramp = textureSampleLevel(p0_t, p0_s, vec2f(abs(q.y), 0.5), 0.0).r;
  let inb = box_in(q);
  let stp = box_pass(fw, st);
  var tb = -1;
  if (dz > 0.0) {
    tb = dtap_claim(p, inb && stp);
  }
  if (tb >= 0) {
    dtap.rec[tb + 0] = vec4f(in.clip.xy, dz, f32(st));
    dtap.rec[tb + 1] = vec4f(pv, f32(fw));
    dtap.rec[tb + 2] = vec4f(q, select(0.0, 1.0, inb));
    dtap.rec[tb + 3] = vec4f(uv, a.a, select(0.0, 1.0, stp));
    dtap.rec[tb + 7] = it.nm0;
    dtap.rec[tb + 8] = it.nm1;
    dtap.rec[tb + 9] = it.nm2;
    dtap.rec[tb + 10] = it.srt0;
    dtap.rec[tb + 11] = bdu.vp;
    dtap.rec[tb + 12] = bdu.dr;
    dtap.rec[tb + 13] = bdu.inv_proj[0];
    dtap.rec[tb + 14] = bdu.inv_proj[1];
    dtap.rec[tb + 15] = bdu.inv_proj[2];
    dtap.rec[tb + 16] = bdu.inv_proj[3];
    dtap.rec[tb + 21] = a;
    dtap.rec[tb + 22] = vec4f(d.r, d.g, it.misc.x, 1.0);
  }
  if (dz <= 0.0 || !inb || !stp) {
    discard;
  }
  // the strength: the opacity; x the distance ramp; x saturate(N . A)^2 with paste type 1
  var w = clamp(it.misc.w, 0.0, 1.0);
  if ((fw & 32u) != 0u) {
    w = w * ramp;
  }
  var fc_rec = -1.0; // (the check's: the facing term, -1 without paste type 1)
  if (it.srt1.w > 0.5) {
    let fc = clamp(dot(box_normal(nt), it.srt1.xyz), 0.0, 1.0);
    w = w * fc * fc;
    fc_rec = fc * fc;
  }
  let kind = select((f >> 8u) & 15u, 6u, rep);
  let al = a.a * w;
  var o: DOut;
  o.t0 = vec4f(0.0);
  o.t1 = vec4f(0.0);
  o.t2 = vec4f(0.0);
  o.t3 = vec4f(0.0);
  if (tb >= 0) {
    dtap.rec[tb + 4] = vec4f(it.misc.w, ramp, fc_rec, w);
    dtap.rec[tb + 5] = vec4f(box_normal(nt), it.srt1.w);
    dtap.rec[tb + 6] = vec4f(it.srt1.xyz, f32(kind));
  }
  if (kind == 1u || kind == 2u || kind == 6u) {
    if (al == 0.0) {
      dtap_out(tb, o, 2.0);
      discard;
    }
    if (kind == 6u) {
      // (the detail decal's replaces, Q25b: t2.a 0, t1.b its emission)
      o.t0 = vec4f(0.0);
      o.t1 = vec4f(0.0, 0.0, clamp(al * it.misc.x * 0.1, 0.0, 1.0), 0.0);
      o.t2 = vec4f(0.0);
      o.t3 = vec4f(0.0);
      dtap_out(tb, o, 3.0);
      return o;
    }
    o.t0 = vec4f(a.rgb, al);
    o.t1 = vec4f(0.0);
    o.t2 = vec4f(d.r, 1.0 - d.g, 0.0, al);
    o.t3 = vec4f(0.0, 0.0, 1.0, al);
    dtap_out(tb, o, 3.0);
    return o;
  }
  var occ = 1.0;
  var sun = 1.0;
  var sh = 1.0;
  if (kind == 3u || kind == 4u) {
    if (al == 0.0) {
      dtap_out(tb, o, 2.0);
      discard;
    }
    if (kind == 3u) {
      occ = 1.0 - al * (1.0 - a.r);
    } else {
      sh = 1.0 - al * (1.0 - a.r);
    }
  } else {
    // (a multimap: its neutral values outside, the same as a discard under min / max)
    occ = mix(1.0, a.r, w);
    sun = mix(1.0, a.g, w);
  }
  o.t0 = vec4f(0.0, 0.0, 0.0, occ);
  o.t1 = vec4f(0.0);
  o.t2 = vec4f(0.0, 0.0, 1.0 - sun, 0.0);
  o.t3 = vec4f(1.0, sun, occ, sh);
  dtap_out(tb, o, 3.0);
  return o;
}

// (the detail decal's second draw, its hard replaces: kind 6 by its own entry point; the item's flags say 2)
@fragment
fn fs_box_decal(in: BOut) -> DOut {
  return fs_box_decal_body(in, false);
}

@fragment
fn fs_box_decal_rep(in: BOut) -> DOut {
  return fs_box_decal_body(in, true);
}

// a light decal (Q26a) by the box: added into the HDR frame on the deferred surfaces under it (the G-buffer's and the
// scene's depth the same there): tex_c x I x tex.a x opacity x dA_c x e24 x Sh x AO, then the frame's exposure;
// facing 1, r0 1; x the distance ramp
@fragment
fn fs_box_light(in: BOut) -> @location(0) vec4f {
  let it = items[in.inst];
  let fw = it.flags.w;
  let p = vec2i(in.clip.xy);
  let gd = textureLoad(lgd, p, 0);
  let sd = textureLoad(lsd, p, 0).r;
  let st = textureLoad(bl_st, p, 0).r;
  let q = box_q(it, box_view(blu.inv_proj, blu.vp, blu.dr, in.clip.xy, gd));
  let uv = box_uv(it, q);
  let tex = textureSampleLevel(a0_t, a0_s, uv, 0.0);
  let ramp = textureSampleLevel(p0_t, p0_s, vec2f(abs(q.y), 0.5), 0.0).r;
  let tol = max(1e-7, ld.mode.y * sd);
  if (gd <= 0.0 || abs(gd - sd) > tol || !box_in(q) || !box_pass(fw, st)) {
    discard;
  }
  var w = clamp(it.misc.w, 0.0, 1.0);
  if ((fw & 32u) != 0u) {
    w = w * ramp;
  }
  if (tex.a * w == 0.0) {
    discard;
  }
  let g0 = textureLoad(lt0, p, 0);
  let g2 = textureLoad(lt2, p, 0);
  let g3 = textureLoad(lt3, p, 0);
  let xw = textureLoad(lxw, p, 0);
  let row_raw = u32(g2.a * 255.0 + 1e-3);
  if (row_raw == 255u) {
    discard;
  }
  let r0 = ld.rows[min(row_raw, 63u) * 4u];
  let da = g0.rgb * (1.0 - g2.r * r0.x);
  let vb = select(1.0, min(1.0, (1.0 - g2.b) / (1.0 - view.misc.y)), view.misc.y < 1.0); // (2.4: (1 - z) / (1 - W))
  let vg = 1.0 + r0.y * (vb - 1.0);
  let sh = clamp(1.0 - it.p1v.y * (1.0 - min(vg, xw.x)), 0.0, 1.0);
  let ao = min(xw.y, g3.z);
  let add = tex.rgb * da * (it.p1v.x * tex.a * w * r0.w * sh * ao * ld.rot.z);
  return vec4f(max(add, vec3f(0.0)), 0.0);
}
)";

// ---- the shader-equals-spec gate ($TTYD_REMAKE_DEFERRED_CHECK) for fs_box_decal: up to 12 kept and 4 rejected
// fragments on the every-8th-pixel lattice, every term recomputed with remake_decal_math.h from what the shader
// recorded (a 16-byte header: the two claim counts, then the records) ----
constexpr uint64_t kDecalTapOff = 32; // (the header and one vec4: the shader writes nothing at this size)
constexpr int kDecalTapVec4s = 23;
rstap::Tap sDecalTap{"Remake decal boxes check", 16 + 16 * kDecalTapVec4s * 16, kDecalTapOff};

void checkDecalTap(const float* rec) {
  rstap::Term terms[8] = {{"decal P (viewAt)"}, {"decal q (B^-1 P)"}, {"decal uv"},  {"decal inside"},
                          {"decal stencil pass"}, {"decal facing, A"}, {"decal w"}, {"decal outputs"}};
  int pixels = 0;
  for (int k = 0; rec != nullptr && k < 16; k++) {
    const float* r = rec + 4 + k * kDecalTapVec4s * 4;
    auto v4 = [&](int i) { return r + i * 4; };
    const float how = v4(22)[3]; // 1 rejected, 2 the zero-alpha discard, 3 the outputs written
    if (how < 0.5f) {
      continue;
    }
    pixels++;
    const float* a0 = v4(0); // the pixel (its centre), dz, the stencil bits
    const float* vp = v4(11);
    const float* dr = v4(12);
    float m[16];
    for (int c = 0; c < 4; c++) {
      std::copy(v4(13 + c), v4(13 + c) + 4, m + c * 4); // (the WGSL's v * M: its columns are mul4's rows)
    }
    const float z = (a0[2] - dr[0]) / std::max(dr[1] - dr[0], 1e-6f);
    const rdcl::V3 P = rdcl::viewAt(m, (a0[0] - vp[0]) / vp[2] * 2.0f - 1.0f, 1.0f - (a0[1] - vp[1]) / vp[3] * 2.0f, z);
    terms[0].cmp(v4(1), &P.x, 3);
    rdcl::A34 inv;
    for (int i = 0; i < 3; i++) {
      std::copy(v4(7 + i), v4(7 + i) + 4, inv.m[i]);
    }
    const rdcl::V3 q = rdcl::apply(inv, rdcl::v3(v4(1)[0], v4(1)[1], v4(1)[2]));
    terms[1].cmp(v4(2), &q.x, 3);
    const rdcl::V3 sq = rdcl::v3(v4(2)[0], v4(2)[1], v4(2)[2]); // (the shader's, for the next terms)
    float uv[2];
    rdcl::uvOf(sq, v4(10), uv[0], uv[1]);
    terms[2].cmp(v4(3), uv, 2);
    terms[3].cmp1(v4(2)[3], rdcl::inside(sq) ? 1.0f : 0.0f);
    const unsigned fw = unsigned(v4(1)[3] + 0.5f);
    const unsigned st = unsigned(a0[3] + 0.5f);
    terms[4].cmp1(v4(3)[3], rdcl::passPixel(int(fw & 15u), st, (fw & 16u) != 0u) ? 1.0f : 0.0f);
    if (how < 1.5f) {
      continue; // (rejected: no strength, no outputs)
    }
    const float* wr = v4(4); // the opacity, the ramp, the facing term (-1: none), w
    const rdcl::V3 n = rdcl::v3(v4(5)[0], v4(5)[1], v4(5)[2]);
    const rdcl::V3 A = rdcl::v3(v4(6)[0], v4(6)[1], v4(6)[2]);
    float want = rdcl::sat(wr[0]);
    if ((fw & 32u) != 0u) {
      want *= wr[1];
    }
    if (v4(5)[3] > 0.5f) {
      const float fc = rdcl::facing(n, A);
      terms[5].cmp1(wr[2], fc);
      const rdcl::V3 up = rdcl::boxUp(inv);
      terms[5].cmp(&A.x, &up.x, 3);
      want *= fc;
    }
    terms[6].cmp1(wr[3], want);
    // the kind's outputs from the shader's w and the picture's texels
    const int kind = int(v4(6)[3] + 0.5f);
    const float* a = v4(21);
    const float dR = v4(22)[0], dG = v4(22)[1], em = v4(22)[2];
    const float w = wr[3];
    const float al = a[3] * w;
    float o[16] = {};
    if (how < 2.5f) {
      // (the zero-alpha discard: only the kinds that discard, only at exactly 0)
      terms[7].cmp1(rdcl::keeps(al) ? 1.0f : 0.0f, 0.0f);
      terms[7].cmp1((kind >= 1 && kind <= 4) || kind == 6 ? 1.0f : 0.0f, 1.0f);
      continue;
    }
    if (kind == 6) {
      o[6] = rdcl::sat(al * em * 0.1f);
    } else if (kind == 1 || kind == 2) {
      const float t[16] = {a[0], a[1], a[2], al, 0, 0, 0, 0, dR, 1.0f - dG, 0, al, 0, 0, 1.0f, al};
      std::copy(t, t + 16, o);
    } else {
      float occ = 1.0f, sun = 1.0f, sh = 1.0f;
      if (kind == 3) {
        occ = 1.0f - al * (1.0f - a[0]);
      } else if (kind == 4) {
        sh = 1.0f - al * (1.0f - a[0]);
      } else {
        occ = a[0] * w + (1.0f - w); // (mix(1, a.r, w))
        sun = a[1] * w + (1.0f - w);
      }
      const float t[16] = {0, 0, 0, occ, 0, 0, 0, 0, 0, 0, 1.0f - sun, 0, 1.0f, sun, occ, sh};
      std::copy(t, t + 16, o);
    }
    terms[7].cmp(v4(17), o, 16);
  }
  rstap::report("decal boxes", terms, pixels);
}

wgpu::BindGroupLayout sBoxLayout;
wgpu::ShaderModule sBoxModule;
// (render worker) a copy of t1 (the decals read its normals while the detail decals write its blue)
wgpu::Texture sBoxN;
wgpu::TextureView sBoxNV;
uint32_t sBoxNW = 0, sBoxNH = 0;

// (main thread, under sGpuMutex, after ensureShared) the decals' frame inputs and module
void ensureBox(const wgpu::Device& dev) {
  if (sBoxModule) {
    return;
  }
  wgpu::BindGroupLayoutEntry e[5] = {};
  e[0] = {.binding = 10,
          .visibility = wgpu::ShaderStage::Fragment,
          .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(DecalU)}};
  e[1] = {.binding = 11,
          .visibility = wgpu::ShaderStage::Fragment,
          .texture = {.sampleType = wgpu::TextureSampleType::Depth, .viewDimension = wgpu::TextureViewDimension::e2D}};
  e[2] = {.binding = 12,
          .visibility = wgpu::ShaderStage::Fragment,
          .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                      .viewDimension = wgpu::TextureViewDimension::e2D}};
  e[3] = {.binding = 13,
          .visibility = wgpu::ShaderStage::Fragment,
          .texture = {.sampleType = wgpu::TextureSampleType::Uint, .viewDimension = wgpu::TextureViewDimension::e2D}};
  e[4] = rstap::layoutEntry(14, kDecalTapOff); // (the check's tap: fs_box_decal)
  const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake decal boxes", .entryCount = 5, .entries = e};
  sBoxLayout = dev.CreateBindGroupLayout(&ld);
  static const std::string code = std::string(kGbufWgsl) + kBoxWgsl;
  sBoxModule = moduleOf(dev, code.c_str(), "Remake decal boxes");
}

// the G-buffer decals' pass: t0..t3 (blended), no depth target (the box test per pixel)
const aurora::gfx::RenderTargetLayout& boxLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D44434C4231ull;
    l.colorAttachmentCount = 4;
    const wgpu::TextureFormat f[4] = {kT0, kT1, kT2, kT3};
    for (int i = 0; i < 4; i++) {
      l.colorAttachments[size_t(i)].format = f[i];
    }
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
// variants: the decal kind (1 base, 2 detail, 3 occlusion, 4 shadow, 5 multimap, 6 detail's replaces); the targets'
// blends and masks as the G-buffer's mesh decals had them (gbufBuild)
wgpu::RenderPipeline boxBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::lock_guard lock{sGpuMutex};
  ensureShared(dev);
  ensureBox(dev);
  using BF = wgpu::BlendFactor;
  using BO = wgpu::BlendOperation;
  using BC = decltype(wgpu::BlendState::color);
  using CW = wgpu::ColorWriteMask;
  const BC over{.operation = BO::Add, .srcFactor = BF::SrcAlpha, .dstFactor = BF::OneMinusSrcAlpha};
  const BC raise{.operation = BO::Add, .srcFactor = BF::One, .dstFactor = BF::OneMinusSrcAlpha};
  const BC mn{.operation = BO::Min, .srcFactor = BF::One, .dstFactor = BF::One};
  const BC mx{.operation = BO::Max, .srcFactor = BF::One, .dstFactor = BF::One};
  const wgpu::BlendState sOver{.color = over, .alpha = raise};
  const wgpu::BlendState sOverRgb{.color = over, .alpha = over};
  const wgpu::BlendState sMin{.color = mn, .alpha = mn};
  const wgpu::BlendState sMax{.color = mx, .alpha = mx};
  wgpu::ColorTargetState targets[4] = {{.format = kT0}, {.format = kT1}, {.format = kT2}, {.format = kT3}};
  switch (variant) {
  case 1: // base: albedo over, O raised (slot [0])
    targets[0].blend = &sOver;
    targets[1].writeMask = CW::None;
    targets[2].writeMask = CW::None;
    targets[3].blend = &sOverRgb;
    targets[3].writeMask = CW::Blue;
    break;
  case 2: // detail: albedo over, F0 / roughness over
    targets[0].blend = &sOverRgb;
    targets[0].writeMask = CW::Red | CW::Green | CW::Blue;
    targets[1].writeMask = CW::None;
    targets[2].blend = &sOverRgb;
    targets[2].writeMask = CW::Red | CW::Green;
    targets[3].writeMask = CW::None;
    break;
  case 6: // detail's replaces: t2.a 0, t1.b the emission
    targets[0].writeMask = CW::None;
    targets[1].writeMask = CW::Blue;
    targets[2].writeMask = CW::Alpha;
    targets[3].writeMask = CW::None;
    break;
  default: // 3 occlusion (min O), 4 shadow (min t3.w), 5 multimap (min O and bake sun)
    targets[0].blend = &sMin;
    targets[0].writeMask = variant == 4 ? CW::None : CW::Alpha;
    targets[1].writeMask = CW::None;
    targets[2].blend = &sMax;
    targets[2].writeMask = variant == 5 ? CW::Blue : CW::None;
    targets[3].blend = &sMin;
    targets[3].writeMask = variant == 3 ? CW::Blue : variant == 4 ? CW::Alpha : CW::Green | CW::Blue;
    break;
  }
  const wgpu::FragmentState fragment{.module = sBoxModule,
                                     .entryPoint = variant == 6 ? "fs_box_decal_rep" : "fs_box_decal",
                                     .targetCount = 4, .targets = targets};
  const wgpu::BindGroupLayout groups[3] = {sViewLayout, sTexLayout, sBoxLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 3, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake decal boxes",
      .layout = pl,
      .vertex = {.module = sBoxModule, .entryPoint = "vs_box"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList, .cullMode = wgpu::CullMode::None},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sBoxCache{"remake_decal_boxes", boxBuild};

// the light decals by the box: added into the HDR frame (the light decals' layout, decalLayout)
wgpu::RenderPipeline boxLightBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int) {
  std::lock_guard lock{sGpuMutex};
  ensureShared(dev);
  ensureBox(dev);
  using BC = decltype(wgpu::BlendState::color);
  const BC add{.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::One,
                 .dstFactor = wgpu::BlendFactor::One};
  const wgpu::BlendState blend{.color = add, .alpha = add};
  const wgpu::ColorTargetState target{.format = kHdr,
                                      .blend = &blend,
                                      .writeMask = wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green |
                                                   wgpu::ColorWriteMask::Blue};
  const wgpu::FragmentState fragment{.module = sBoxModule, .entryPoint = "fs_box_light", .targetCount = 1,
                                     .targets = &target};
  const wgpu::BindGroupLayout groups[4] = {sViewLayout, sTexLayout, sDecalLayout, sBoxLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 4, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake light decal boxes",
      .layout = pl,
      .vertex = {.module = sBoxModule, .entryPoint = "vs_box"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList, .cullMode = wgpu::CullMode::None},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sBoxLightCache{"remake_light_decal_boxes", boxLightBuild};

// (game thread, the frame's push, before the items go) the decals' screen rects, the frustum's cull and the frame's
// cap of 80 (in the order offered), the camera-inside test, and the pixels' inverse projection
void decalsFrame(const AuroraSceneView& view, Packet& p) {
  float ip[16];
  if (!rdcl::inverse4(view.proj, ip)) {
    for (Draw& d : p.draws) {
      d.boxOff = d.boxOff || d.box;
    }
    return;
  }
  // (the near distance: the nearer of the depth range's two ends, unprojected at the middle of the screen)
  const rdcl::V3 e0 = rdcl::viewAt(ip, 0.0f, 0.0f, 0.0f), e1 = rdcl::viewAt(ip, 0.0f, 0.0f, 1.0f);
  float nearDist = 1e30f;
  for (float z : {std::fabs(e0.z), std::fabs(e1.z)}) {
    if (std::isfinite(z) && z > 0.0f) {
      nearDist = std::min(nearDist, z);
    }
  }
  if (!(nearDist < 1e30f)) {
    nearDist = 1.0f;
  }
  int n = 0, over = 0, inside = 0;
  for (size_t i = 0; i < p.draws.size() && i < sG.items.size(); i++) {
    Draw& d = p.draws[i];
    if (!d.box || d.boxOff) {
      continue;
    }
    GpuItem& g = sG.items[i];
    if ((g.flags[3] & 15u) == uint32_t(rdcl::kForward)) {
      d.boxOff = true; // (a forward-only decal: not the deferred passes')
      continue;
    }
    rdcl::A34 b, inv;
    std::memcpy(b.m, g.mv, sizeof b.m);
    std::memcpy(inv.m, g.nm, sizeof inv.m);
    float rect[4];
    bool full = false;
    if (!rdcl::screenRect(b, view.proj, nearDist, rect, full)) {
      d.boxOff = true;
      continue;
    }
    if (n >= rdcl::kMaxDecals) {
      d.boxOff = true;
      over++;
      continue;
    }
    n++;
    if (rdcl::cameraInside(b, inv, nearDist)) {
      rect[0] = rect[1] = -1.0f;
      rect[2] = rect[3] = 1.0f;
      inside++;
    }
    std::copy(rect, rect + 4, g.edge);
  }
  static int toldOver = 0, toldInside = 0;
  if (over > 0 && toldOver < 8) {
    toldOver++;
    DLOG("decals: %d past the frame's 80 left out", over);
  }
  if (inside > 0 && toldInside < 4) {
    toldInside++;
    DLOG("decals: %d with the camera inside their box, drawn over the whole screen (every kind)", inside);
  }
  // (the light decals' census, a few frames a room: drawn by the box, off, or not boxes at all)
  static int toldLight = 0;
  if (toldLight < 3 && std::getenv("TTYD_REMAKE_DEFERRED_CHECK") != nullptr) {
    int lb = 0, loff = 0, lnot = 0;
    for (const Draw& d : p.draws) {
      if (d.decal == 8) {
        (d.box ? (d.boxOff ? loff : lb) : lnot)++;
      }
    }
    if (lb + loff + lnot > 0) {
      toldLight++;
      DLOG("light decals: %d by the box, %d off (culled / forward / over), %d not boxes", lb, loff, lnot);
    }
  }
  DecalU u{};
  std::memcpy(u.invProj, ip, sizeof u.invProj);
  std::memcpy(u.vp, view.viewport, sizeof u.vp);
  u.dr[0] = view.depthRange[0];
  u.dr[1] = view.depthRange[1];
  p.decalU = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&u), sizeof u);
}

// a draw's maps (_a0, _d0, _m0, _p0) as the G-buffer binds them
wgpu::BindGroup boxTexGroup(const wgpu::Device& dev, const Draw& d, const wgpu::BindGroupLayout& texLayout,
                            const wgpu::TextureView& dummy, const wgpu::TextureView& white) {
  wgpu::BindGroupEntry te[10];
  mapsEntries(dev, d, dummy, white, te); // (the maps group's 10 entries: + the normal map)
  const wgpu::BindGroupDescriptor tgd{.layout = texLayout, .entryCount = 10, .entries = te};
  return dev.CreateBindGroup(&tgd);
}

bool boxDrawn(const Draw& d) {
  auto ai = sTexs.find(d.a0);
  return d.box && !d.boxOff && ai != sTexs.end() && ai->second.view;
}

// (render worker, right after the G-buffer pass) t1's copy, then the G-buffer decals by their boxes, in the order
// offered (the main pass's and the AR re-run's tables per pixel)
void boxDecalsRun(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const Packet& p,
                  const wgpu::BindGroup& viewGroup) {
  bool any = false, gbuf = false;
  for (const Draw& d : p.draws) {
    if (boxDrawn(d)) {
      any = true;
      gbuf = gbuf || (d.decal >= 1 && d.decal <= 5);
    }
  }
  if (!any || p.decalU.size == 0 || !sT.t[1]) {
    return;
  }
  if (!sBoxN || sBoxNW != sT.w || sBoxNH != sT.h) {
    const wgpu::TextureDescriptor td{.label = "Remake decal normals",
                                     .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
                                     .size = {sT.w, sT.h, 1},
                                     .format = kT1};
    sBoxN = ctx.device.CreateTexture(&td);
    if (!sBoxN) {
      sBoxNV = {};
      return;
    }
    sBoxNV = sBoxN.CreateView();
    sBoxNW = sT.w;
    sBoxNH = sT.h;
  }
  const wgpu::TexelCopyTextureInfo src{.texture = sT.t[1]};
  const wgpu::TexelCopyTextureInfo dst{.texture = sBoxN};
  const wgpu::Extent3D ext{sT.w, sT.h, 1};
  cmd.CopyTextureToTexture(&src, &dst, &ext);
  if (!gbuf) {
    return;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = boxLayout();
  wgpu::RenderPipeline pl[7];
  wgpu::BindGroupLayout texLayout, boxLay;
  wgpu::TextureView dummy, white;
  {
    std::lock_guard lock{sGpuMutex};
    texLayout = sTexLayout;
    boxLay = sBoxLayout;
    dummy = sDummyD0;
    white = sWhite;
  }
  if (!boxLay) {
    pl[1] = sBoxCache.get(dc, 1); // (its layout made with the first pipeline: next frame)
    return;
  }
  const wgpu::BindGroupEntry be[5] = {
      {.binding = 10, .buffer = ctx.uniformBuffer, .offset = p.decalU.offset, .size = sizeof(DecalU)},
      {.binding = 11, .textureView = sT.depthV},
      {.binding = 12, .textureView = sBoxNV},
      {.binding = 13, .textureView = sT.v[4]},
      rstap::groupEntry(14, ctx.device, sDecalTap),
  };
  const wgpu::BindGroupDescriptor bgd{.layout = boxLay, .entryCount = 5, .entries = be};
  rstap::before(cmd, sDecalTap); // (the check's tap: fs_box_decal writes it)
  const auto boxGroup = ctx.device.CreateBindGroup(&bgd);
  wgpu::RenderPassColorAttachment att[4];
  for (int i = 0; i < 4; i++) {
    att[i] = {.view = sT.v[i], .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store};
  }
  const wgpu::RenderPassDescriptor rp{.label = "Remake decal boxes", .colorAttachmentCount = 4, .colorAttachments = att};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetViewport(p.viewport[0], p.viewport[1], std::max(p.viewport[2], 1.0f), std::max(p.viewport[3], 1.0f),
                   std::clamp(p.depthRange[0], 0.0f, 1.0f), std::clamp(p.depthRange[1], 0.0f, 1.0f));
  pass.SetBindGroup(0, viewGroup, 0, nullptr);
  pass.SetBindGroup(2, boxGroup, 0, nullptr);
  int bound = -1;
  for (size_t i = 0; i < p.draws.size(); i++) {
    const Draw& d = p.draws[i];
    if (!boxDrawn(d) || d.decal < 1 || d.decal > 5) {
      continue;
    }
    pass.SetBindGroup(1, boxTexGroup(ctx.device, d, texLayout, dummy, white), 0, nullptr);
    for (const int v : {d.decal, d.decal == 2 ? 6 : 0}) {
      if (v == 0) {
        continue;
      }
      if (!pl[v]) {
        pl[v] = sBoxCache.get(dc, v);
        if (!pl[v]) {
          continue; // (its pipeline next frame)
        }
      }
      if (v != bound) {
        pass.SetPipeline(pl[v]);
        bound = v;
      }
      pass.Draw(6, 1, 0, uint32_t(i));
    }
  }
  pass.End();
}

void boxDecals(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const Packet& p,
               const wgpu::BindGroup& viewGroup) {
  boxDecalsRun(ctx, cmd, p, viewGroup);
  rstap::after(cmd, sDecalTap, checkDecalTap); // (the check, once a frame; no decal drawn: none drawn)
}

// (render worker, in the apply, with the light decals) the light decals by their boxes, added into the HDR frame
void boxLightDecals(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                    const wgpu::TextureView& hdr, const wgpu::TextureView& sceneDepth,
                    const std::shared_ptr<Packet>& p) {
  if (!p || p->view.size == 0 || p->items.size == 0 || p->decalU.size == 0 || !sBoxNV) {
    return;
  }
  bool any = false;
  for (const Draw& d : p->draws) {
    any = any || (d.decal == 8 && boxDrawn(d));
  }
  if (!any) {
    return;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = decalLayout();
  const wgpu::RenderPipeline pl = sBoxLightCache.get(dc, 0);
  wgpu::BindGroupLayout viewLayout, texLayout, decalLay, boxLay;
  wgpu::TextureView dummy, white;
  {
    std::lock_guard lock{sGpuMutex};
    viewLayout = sViewLayout;
    texLayout = sTexLayout;
    decalLay = sDecalLayout;
    boxLay = sBoxLayout;
    dummy = sDummyD0;
    white = sWhite;
  }
  if (!pl || !viewLayout || !texLayout || !decalLay || !boxLay) {
    return;
  }
  const wgpu::BindGroupEntry ve[2] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->view.offset, .size = sizeof(ViewU)},
      {.binding = 1, .buffer = ctx.storageBuffer, .offset = p->items.offset, .size = p->items.size},
  };
  const wgpu::BindGroupDescriptor vgd{.layout = viewLayout, .entryCount = 2, .entries = ve};
  const wgpu::BindGroupEntry fe[7] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->light.offset, .size = sizeof(LightU)},
      {.binding = 1, .textureView = sT.v[0]},
      {.binding = 2, .textureView = sT.v[2]},
      {.binding = 3, .textureView = sT.v[3]},
      {.binding = 4, .textureView = sT.xwV},
      {.binding = 5, .textureView = sT.depthV},
      {.binding = 6, .textureView = sceneDepth},
  };
  const wgpu::BindGroupDescriptor fgd{.layout = decalLay, .entryCount = 7, .entries = fe};
  const wgpu::BindGroupEntry be[5] = {
      {.binding = 10, .buffer = ctx.uniformBuffer, .offset = p->decalU.offset, .size = sizeof(DecalU)},
      {.binding = 11, .textureView = sT.depthV},
      {.binding = 12, .textureView = sBoxNV},
      {.binding = 13, .textureView = sT.v[4]},
      rstap::groupEntry(14, ctx.device, sDecalTap), // (the layout's; fs_box_light doesn't write it)
  };
  const wgpu::BindGroupDescriptor bgd{.layout = boxLay, .entryCount = 5, .entries = be};
  const wgpu::RenderPassColorAttachment att{
      .view = hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
  const wgpu::RenderPassDescriptor rp{
      .label = "Remake light decal boxes", .colorAttachmentCount = 1, .colorAttachments = &att};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetViewport(p->viewport[0], p->viewport[1], std::max(p->viewport[2], 1.0f), std::max(p->viewport[3], 1.0f),
                   std::clamp(p->depthRange[0], 0.0f, 1.0f), std::clamp(p->depthRange[1], 0.0f, 1.0f));
  pass.SetPipeline(pl);
  pass.SetBindGroup(0, ctx.device.CreateBindGroup(&vgd), 0, nullptr);
  pass.SetBindGroup(2, ctx.device.CreateBindGroup(&fgd), 0, nullptr);
  pass.SetBindGroup(3, ctx.device.CreateBindGroup(&bgd), 0, nullptr);
  for (size_t i = 0; i < p->draws.size(); i++) {
    const Draw& d = p->draws[i];
    if (d.decal != 8 || !boxDrawn(d)) {
      continue;
    }
    pass.SetBindGroup(1, boxTexGroup(ctx.device, d, texLayout, dummy, white), 0, nullptr);
    pass.Draw(6, 1, 0, uint32_t(i));
  }
  pass.End();
}
