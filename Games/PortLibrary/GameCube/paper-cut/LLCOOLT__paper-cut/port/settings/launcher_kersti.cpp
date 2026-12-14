// Sticker Star on the launcher's stage (launcher_kersti.h). The game isn't running in the launcher, so Kersti is her
// own model from the player's linked Sticker Star (Graphics/party/p_lucie02, as ss_kersti_pc.c finds her) read and
// posed off the main thread: the file read and unpacked (portSsLoad), its CGFX opened (ctr_cgfx.h), her stand loop
// (her model's "_s" animation, else "_w") sampled into a few dozen poses of textured triangles, her textures decoded.
// The main thread then only makes the textures (in a frame of its own) and draws the poses on the stage's draw list,
// as the Pixls are drawn. Read once for each link a run (a link changed reads again); nothing is written.
//
// The stickers: while Sticker Star is linked, up to four of the game's own battle sticker pictures (its NWTexture
// bank's "sl_" textures, as its sticker album shows them, cut to what isn't clear; read on a thread too, once a link) stay stuck on the proscenium's sides, a little tilted, with a paper shadow. Linked as
// the launcher opens, they are there as soon as they are read (a short fade, no pop); linked while it is open, they
// press on with a short peel; unlinked, they peel off. None read as stickers: logged, none shown (Kersti stays). They
// are decoration only: no press is ever taken. With less motion asked for (launcherStageStill) they fade in and out,
// unbent, and Kersti hovers still.
#include "launcher_kersti.h"
#include "launcher_look.h"
#include "launcher_pixls.h"
#include "launcher_stage.h"

#include "port/labs.h"

#if PORT_STICKER_STAR
#include "port/ctr_cgfx.h"
#include "port/ctr_rom.h" // (ctrUnpackOwned: the sticker bank's packed entries)
#include "port/sticker_star.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace {

constexpr const char* kModel = "p_lucie02"; // (Graphics/party/: Kersti, every release)
constexpr int kPosesMax = 48;
constexpr size_t kFileMax = size_t(48) << 20;

float smooth(float t) {
  t = std::clamp(t, 0.f, 1.f);
  return t * t * (3.f - 2.f * t);
}

bool endsWithNoCase(const char* s, const char* end) {
  const size_t n = std::strlen(s), m = std::strlen(end);
  return n >= m && SDL_strcasecmp(s + n - m, end) == 0;
}

std::string lower(const char* s) {
  std::string out = s != nullptr ? s : "";
  for (char& c : out) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return out;
}

// ---- Kersti ----

struct KVtx {
  float x, y, z; // model units, Y up, z toward the viewer
  float u, v;    // the texture's, its top row v 0
  ImU32 col;
  int tex;       // the pose's texture (Kersti::tex), -1 none
};
struct KTex {
  int w = 0, h = 0;
  std::vector<unsigned char> rgba;
};
struct Kersti {
  std::vector<std::vector<KVtx>> poses; // 3 a triangle
  std::vector<KTex> tex;
  float lo[2]{}, hi[2]{}; // the first pose's x and y
  float step = 1.f;       // seconds a pose
};

std::mutex& sLock = *new std::mutex;  // sMade between the reader and the main thread
std::atomic<bool> sBusy{false};       // a reader running
std::atomic<int> sState{0};           // 0 not read, 1 reading, 2 read (sMade), 3 none (nothing shows)
Kersti& sMade = *new Kersti;          // the reader's (sLock)
Kersti& sHer = *new Kersti;           // the main thread's, once taken
std::vector<ImTextureID>& sTexIds = *new std::vector<ImTextureID>;
std::string& sSourceRead = *new std::string; // the link she was read from
bool sTaken = false;
float sStart = -1.f; // when she set off (the launcher's time)
std::vector<int>& sOrder = *new std::vector<int>;

int findAnim(const CtrCgfx* c, int kind, const char* ending) {
  const int n = ctrCgfxAnimCount(c, kind);
  for (int i = 0; i < n; i++) {
    const char* name = ctrCgfxAnimName(c, kind, i);
    if (name != nullptr && endsWithNoCase(name, ending)) {
      return i;
    }
  }
  return -1;
}

void applyMtx(const float m[3][4], const float* p, float* out) {
  for (int i = 0; i < 3; i++) {
    out[i] = m[i][0] * p[0] + m[i][1] * p[1] + m[i][2] * p[2] + m[i][3];
  }
}

// her poses read from the linked game (the reader's thread): true when there is one to draw
bool readKersti(Kersti& out) {
  size_t size = 0;
  void* data = portSsLoad(kModel, kFileMax, &size);
  if (data == nullptr || size == 0) {
    std::printf("[launcher] Kersti: her model isn't in the linked Sticker Star\n");
    std::free(data);
    return false;
  }
  char why[256] = "";
  CtrCgfx* c = ctrCgfxOpen(static_cast<uint8_t*>(data), size, why, sizeof(why)); // (owns data from here)
  if (c == nullptr) {
    std::printf("[launcher] Kersti: her model can't be read: %s\n", why);
    return false;
  }
  if (!ctrCgfxHasModel(c)) {
    ctrCgfxClose(c);
    return false;
  }
  const int bones = ctrCgfxBoneCount(c), meshes = ctrCgfxMeshCount(c), mats = ctrCgfxMaterialCount(c);
  const int texCount = ctrCgfxTextureCount(c);
  // her hover: her stand loop ("_s"), else her flight ("_w"), else her rest pose
  int anim = findAnim(c, CTR_ANIM_SKELETAL, "_s");
  if (anim < 0) {
    anim = findAnim(c, CTR_ANIM_SKELETAL, "_w");
  }
  const char* animName = anim >= 0 ? ctrCgfxAnimName(c, CTR_ANIM_SKELETAL, anim) : nullptr;
  const std::string animShown = animName != nullptr ? animName : "her rest pose"; // (kept: the file goes before the log)
  const int vis = animName != nullptr ? ctrCgfxAnimFind(c, CTR_ANIM_VISIBILITY, animName) : -1;
  // her eyes: each one a cell of an atlas its material's texture coordinates pick, set by the animation's material
  // track (her rest values pick another cell, a half-shut one); sampled with the pose, as the field's model does
  const int matAnim = animName != nullptr ? ctrCgfxAnimFind(c, CTR_ANIM_MATERIAL, animName) : -1;
  const float len = anim >= 0 ? ctrCgfxAnimFrames(c, CTR_ANIM_SKELETAL, anim) : 0.f;
  const int poses = len >= 2.f ? std::clamp(static_cast<int>(std::ceil(len / 2.f)), 1, kPosesMax) : 1;
  out.step = poses > 1 ? len / static_cast<float>(poses) / 60.f : 1.f; // (its frames 60 a second)

  // which meshes: all she shows, but a see-through card reaching well past her body (her sheen, which the game
  // blends by a shader of its own) left out
  std::vector<char> use(static_cast<size_t>(std::max(meshes, 0)), 1);
  {
    float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
    bool any = false;
    auto see = [&](int m) {
      const CtrMesh* me = ctrCgfxMesh(c, m);
      return me != nullptr && me->material >= 0 && me->material < mats &&
             ctrCgfxMaterial(c, me->material)->translucent == 1;
    };
    for (int m = 0; m < meshes; m++) {
      const CtrMesh* me = ctrCgfxMesh(c, m);
      if (me == nullptr || !me->visible || see(m)) {
        continue;
      }
      for (int i = 0; i < me->vertexCount; i++) {
        for (int a = 0; a < 3; a++) {
          lo[a] = std::fmin(lo[a], me->vertices[i].pos[a]);
          hi[a] = std::fmax(hi[a], me->vertices[i].pos[a]);
        }
        any = true;
      }
    }
    for (int m = 0; any && m < meshes; m++) {
      const CtrMesh* me = ctrCgfxMesh(c, m);
      if (me == nullptr || !see(m)) {
        continue;
      }
      bool past = false;
      for (int i = 0; i < me->vertexCount && !past; i++) {
        for (int a = 0; a < 2; a++) { // (x and y: as she is seen)
          const float pad = (hi[a] - lo[a]) * 0.25f;
          past |= me->vertices[i].pos[a] < lo[a] - pad || me->vertices[i].pos[a] > hi[a] + pad;
        }
      }
      if (past) {
        use[static_cast<size_t>(m)] = 0;
        std::printf("[launcher] Kersti: mesh %s left out (a see-through card past her body)\n", me->name);
      }
    }
  }

  std::vector<int> texSlot(static_cast<size_t>(std::max(texCount, 0)), -1); // -2: couldn't be decoded
  std::vector<CtrSrt> local(static_cast<size_t>(std::max(bones, 1)));
  std::vector<float> worldStore(static_cast<size_t>(std::max(bones, 1)) * 12);
  float (*world)[3][4] = reinterpret_cast<float (*)[3][4]>(worldStore.data());
  std::vector<uint8_t> visible(static_cast<size_t>(std::max(meshes, 1)));
  std::vector<float> five(static_cast<size_t>(std::max(mats, 1)) * 5);
  std::vector<float> uvmStore(static_cast<size_t>(std::max(mats, 1)) * 6);
  float (*uvm)[2][3] = reinterpret_cast<float (*)[2][3]>(uvmStore.data());
  for (int f = 0; f < poses; f++) {
    const float frame = poses > 1 ? len * static_cast<float>(f) / static_cast<float>(poses) : 0.f;
    ctrCgfxSampleSkeleton(c, anim, frame, local.data());
    for (int m = 0; m < mats; m++) {
      std::memcpy(uvm[m], ctrCgfxMaterial(c, m)->uvMatrix, sizeof(uvm[m]));
    }
    if (matAnim >= 0) {
      ctrCgfxSampleMaterials(c, matAnim, frame, five.data(), nullptr);
      for (int m = 0; m < mats; m++) {
        ctrCgfxUvMatrix(ctrCgfxMaterial(c, m)->matrixMode, &five[static_cast<size_t>(m) * 5], uvm[m]);
      }
      if (f == 0) {
        for (int m = 0; m < mats; m++) {
          const CtrMaterial* em = ctrCgfxMaterial(c, m);
          if (em->texture >= 0 && std::strstr(em->name, "eye") != nullptr &&
              (five[static_cast<size_t>(m) * 5] != em->uvTranslate[0] ||
               five[static_cast<size_t>(m) * 5 + 1] != em->uvTranslate[1])) {
            std::printf("[launcher] Kersti: her eye %s on the cell at %g,%g (%s), not her rest's %g,%g\n", em->name,
                        five[static_cast<size_t>(m) * 5], five[static_cast<size_t>(m) * 5 + 1], animShown.c_str(),
                        em->uvTranslate[0], em->uvTranslate[1]);
          }
        }
      }
    }
    ctrCgfxWorld(c, local.data(), world);
    for (int m = 0; m < meshes; m++) {
      const CtrMesh* me = ctrCgfxMesh(c, m);
      visible[static_cast<size_t>(m)] = me != nullptr && me->visible ? 1 : 0;
    }
    if (vis >= 0) {
      ctrCgfxSampleVisibility(c, vis, frame, visible.data());
    }
    std::vector<KVtx> tris;
    for (int m = 0; m < meshes; m++) {
      const CtrMesh* me = ctrCgfxMesh(c, m);
      if (me == nullptr || !use[static_cast<size_t>(m)] || !visible[static_cast<size_t>(m)]) {
        continue;
      }
      const CtrMaterial* mt = me->material >= 0 && me->material < mats ? ctrCgfxMaterial(c, me->material) : nullptr;
      int slot = -1;
      if (mt != nullptr && mt->texture >= 0 && mt->texture < texCount) {
        int& known = texSlot[static_cast<size_t>(mt->texture)];
        if (known == -1) {
          int w = 0, h = 0;
          unsigned char* px = ctrCgfxTextureDecode(c, mt->texture, &w, &h);
          if (px != nullptr && w > 0 && h > 0) {
            KTex t;
            t.w = w;
            t.h = h;
            t.rgba.assign(px, px + static_cast<size_t>(w) * h * 4);
            out.tex.push_back(std::move(t));
            known = static_cast<int>(out.tex.size()) - 1;
          } else {
            known = -2;
          }
          std::free(px);
        }
        slot = known >= 0 ? known : -1;
      }
      for (int t = 0; t + 2 < me->triangleCount * 3; t += 3) {
        bool ok = true;
        KVtx tri[3];
        for (int q = 0; q < 3 && ok; q++) {
          const int idx = me->triangles[t + q];
          if (idx < 0 || idx >= me->vertexCount) {
            ok = false;
            break;
          }
          const CtrVertex& v = me->vertices[idx];
          float p[3] = {v.pos[0], v.pos[1], v.pos[2]};
          if (v.bone >= 0 && v.bone < bones) {
            applyMtx(world[v.bone], v.local, p);
          }
          float s = v.uv[0], tt = v.uv[1];
          if (mt != nullptr) {
            const float(&u)[2][3] = uvm[me->material];
            const float s2 = u[0][0] * s + u[0][1] * tt + u[0][2];
            const float t2 = u[1][0] * s + u[1][1] * tt + u[1][2];
            s = s2;
            tt = t2;
          }
          tri[q] = KVtx{p[0], p[1], p[2], s, 1.f - tt, IM_COL32(v.color[0], v.color[1], v.color[2], v.color[3]), slot};
        }
        if (ok && mt != nullptr && mt->cull != 0) {
          // culled as Sticker Star culls it, seen from the front (z toward the viewer): her back sheet sits a hair
          // behind her front, and painted by depth it showed through it wherever a pose bent her
          const float area =
              (tri[1].x - tri[0].x) * (tri[2].y - tri[0].y) - (tri[1].y - tri[0].y) * (tri[2].x - tri[0].x);
          ok = mt->cull == 2 ? area >= 0.f : area <= 0.f;
        }
        if (ok && mt != nullptr) {
          // the sampler's wrap, done here: the launcher's renderer may clamp its textures at their edges, and her
          // eyes' cells lie a whole texture or more away (her stand's left eye at v 1.23 to 1.47), so clamped they
          // drew the atlas's clear edge, no face at all. Each triangle is brought into the texture by the whole textures its middle
          // is away (mirrored back on odd ones for a mirrored wrap), as the game's repeat samples it.
          auto wrap = [&](float KVtx::*axis, int mode) {
            if (mode != 1 && mode != 2) {
              return;
            }
            const float k = std::floor((tri[0].*axis + tri[1].*axis + tri[2].*axis) / 3.f);
            const bool flip = mode == 2 && std::fmod(std::fabs(k), 2.f) == 1.f;
            for (KVtx& corner : tri) {
              corner.*axis = flip ? 1.f - (corner.*axis - k) : corner.*axis - k;
            }
          };
          wrap(&KVtx::u, mt->wrapS);
          wrap(&KVtx::v, mt->wrapT);
        }
        if (ok) {
          tris.insert(tris.end(), tri, tri + 3);
        }
      }
    }
    out.poses.push_back(std::move(tris));
  }
  ctrCgfxClose(c);
  if (out.poses.empty() || out.poses[0].empty()) {
    std::printf("[launcher] Kersti: nothing of her to draw\n");
    return false;
  }
  out.lo[0] = out.lo[1] = 1e30f;
  out.hi[0] = out.hi[1] = -1e30f;
  for (const KVtx& v : out.poses[0]) {
    out.lo[0] = std::fmin(out.lo[0], v.x);
    out.lo[1] = std::fmin(out.lo[1], v.y);
    out.hi[0] = std::fmax(out.hi[0], v.x);
    out.hi[1] = std::fmax(out.hi[1], v.y);
  }
  std::printf("[launcher] Kersti: %d poses of %s, %zu triangles, %zu textures\n", poses,
              animShown.c_str(), out.poses[0].size() / 3, out.tex.size());
  return true;
}

void startKersti() {
  sBusy = true;
  sState = 1;
  sSourceRead = portSsSource();
  std::printf("[launcher] Kersti: reading her model from the linked Sticker Star\n");
  std::fflush(stdout);
  std::thread([] {
    Kersti k;
    const bool ok = readKersti(k);
    {
      std::lock_guard<std::mutex> lock(sLock);
      sMade = ok ? std::move(k) : Kersti{};
    }
    std::fflush(stdout);
    sState = ok ? 2 : 3;
    sBusy = false;
  }).detach();
}

void drawPose(ImDrawList* dl, const std::vector<KVtx>& tris, ImVec2 c, float s, float alpha) {
  const int n = static_cast<int>(tris.size() / 3);
  if (n <= 0) {
    return;
  }
  const float cx = (sHer.lo[0] + sHer.hi[0]) * 0.5f, cy = (sHer.lo[1] + sHer.hi[1]) * 0.5f;
  // back to front by each triangle's middle (the painter's), the file's order kept among layers at one depth
  sOrder.resize(static_cast<size_t>(n));
  for (int i = 0; i < n; i++) {
    sOrder[static_cast<size_t>(i)] = i;
  }
  std::stable_sort(sOrder.begin(), sOrder.end(), [&](int a, int b) {
    const float za = tris[a * 3].z + tris[a * 3 + 1].z + tris[a * 3 + 2].z;
    const float zb = tris[b * 3].z + tris[b * 3 + 1].z + tris[b * 3 + 2].z;
    return za < zb - 1e-3f;
  });
  const ImTextureID font = ImGui::GetIO().Fonts->TexID;
  const ImVec2 white = ImGui::GetFontTexUvWhitePixel();
  int i = 0;
  while (i < n) {
    const int texIdx = tris[sOrder[i] * 3].tex;
    const ImTextureID id =
        texIdx >= 0 && texIdx < static_cast<int>(sTexIds.size()) && sTexIds[texIdx] ? sTexIds[texIdx] : font;
    const bool textured = id != font;
    int j = i;
    while (j < n && tris[sOrder[j] * 3].tex == texIdx) {
      j++;
    }
    dl->PushTextureID(id);
    dl->PrimReserve((j - i) * 3, (j - i) * 3);
    for (int k = i; k < j; k++) {
      const KVtx* v = &tris[static_cast<size_t>(sOrder[k]) * 3];
      for (int q = 0; q < 3; q++) {
        dl->PrimWriteIdx(static_cast<ImDrawIdx>(dl->_VtxCurrentIdx));
        const unsigned a = static_cast<unsigned>(((v[q].col >> IM_COL32_A_SHIFT) & 0xFF) * alpha + 0.5f);
        const ImU32 col = (v[q].col & ~IM_COL32_A_MASK) | (std::min(a, 255u) << IM_COL32_A_SHIFT);
        dl->PrimWriteVtx(ImVec2(c.x + (v[q].x - cx) * s, c.y - (v[q].y - cy) * s),
                         textured ? ImVec2(v[q].u, v[q].v) : white, col);
      }
    }
    dl->PopTextureID();
    i = j;
  }
}

// ---- the stickers stuck on the stage ----

struct Sticker {
  int w = 0, h = 0;
  std::vector<unsigned char> rgba;
};
constexpr int kStickers = 4;
constexpr float kPeelOn = 0.45f, kPeelGap = 0.15f, kPeelOff = 0.4f, kFadeIn = 0.25f;

std::mutex& sPeelLock = *new std::mutex;
std::atomic<bool> sPeelBusy{false};
std::atomic<int> sPeelState{0}; // 0 nothing waiting, 1 reading, 2 read (sPeelMade), 3 none found
std::vector<Sticker>& sPeelMade = *new std::vector<Sticker>;
std::vector<ImTextureID>& sPeelTex = *new std::vector<ImTextureID>;
std::vector<ImVec2>& sPeelSize = *new std::vector<ImVec2>;
std::string& sPeelTexFor = *new std::string;  // the link the made stickers are of ("" none)
std::string& sPeelReadFor = *new std::string; // the link last read (or being read) for them
std::string& sPeelSeen = *new std::string;    // the link the last frame saw ("" none)
bool sPeelSeenKnown = false;
bool sPeelLaunch = false; // the link the launcher opened with, unchanged: its stickers just there (a short fade)
bool sPeelInstant = false;
float sPeelAt = -1.f;    // when they began to show (-1 not up)
float sPeelOffAt = -1.f; // when they began to peel off (unlinked or another link; -1 not)

// a sticker's picture (RGBA, w x h) cut to what isn't clear: false when nothing of it shows
bool cropSticker(const unsigned char* px, int w, int h, Sticker& out) {
  if (px == nullptr || w < 8 || h < 8 || w > 1024 || h > 1024) {
    return false;
  }
  int x0 = w, y0 = h, x1 = -1, y1 = -1;
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      if (px[(static_cast<size_t>(y) * w + x) * 4 + 3] >= 128) {
        x0 = std::min(x0, x);
        y0 = std::min(y0, y);
        x1 = std::max(x1, x);
        y1 = std::max(y1, y);
      }
    }
  }
  const int bw = x1 - x0 + 1, bh = y1 - y0 + 1;
  if (x1 < x0 || bw < 8 || bh < 8) {
    return false;
  }
  out.w = bw;
  out.h = bh;
  out.rgba.resize(static_cast<size_t>(bw) * bh * 4);
  for (int y = 0; y < bh; y++) {
    std::memcpy(&out.rgba[static_cast<size_t>(y) * bw * 4], &px[(static_cast<size_t>(y0 + y) * w + x0) * 4],
                static_cast<size_t>(bw) * 4);
  }
  return true;
}

uint32_t le32(const unsigned char* p) {
  return static_cast<uint32_t>(p[0]) | static_cast<uint32_t>(p[1]) << 8 | static_cast<uint32_t>(p[2]) << 16 |
         static_cast<uint32_t>(p[3]) << 24;
}

// The game's sticker pictures are not loose files: they are its NWTexture bank (/NWTexture/<language>.bin, one per
// language), a run of small packed CGFX files of one texture each, listed by /NWTexture/<language>_info.bin: a
// count, a word, then 16 bytes an entry (its offset in the bank, a word of flags, its size, its name's offset). The
// battle stickers' textures are named "sl_<sticker>" ("sl_jump", "sl_iron_jump_kk"; the Things' "slr_<thing>"), the
// same picture the sticker album and the battle's sticker list show. Each entry is opened to read its texture's name
// (the table's own names are not read: a texture's name is what it is).
struct NwEntry {
  uint32_t off = 0, size = 0;
};

// entry e of bank's CGFX opened (nullptr: can't be)
CtrCgfx* openNw(const std::string& bank, const NwEntry& e) {
  if (e.size < 0x40 || e.size > (4u << 20)) {
    return nullptr;
  }
  void* raw = std::malloc(e.size);
  if (raw == nullptr) {
    return nullptr;
  }
  if (portSsReadAt(bank.c_str(), e.off, raw, e.size) != e.size) {
    std::free(raw);
    return nullptr;
  }
  size_t size = e.size;
  void* plain = ctrUnpackOwned(raw, &size, size_t(8) << 20); // (owns raw from here)
  if (plain == nullptr) {
    return nullptr;
  }
  char why[128];
  return ctrCgfxOpen(static_cast<uint8_t*>(plain), size, why, sizeof(why)); // (owns plain from here)
}

void startPeel() {
  sPeelBusy = true;
  sPeelState = 1;
  std::thread([] {
    std::vector<Sticker> got;
    // the bank: English's where there is one, else the first
    std::string info;
    const int files = portSsFileCount();
    for (int i = 0; i < files; i++) {
      char buf[512];
      if (!portSsFilePathCopy(i, buf, sizeof(buf))) {
        break; // (unlinked meanwhile: the Unlink button; the path copied under the link's lock, never its own)
      }
      const std::string path = buf;
      const std::string low = lower(path.c_str());
      if (low.rfind("/nwtexture/", 0) == 0 && endsWithNoCase(low.c_str(), "_info.bin") &&
          (info.empty() || low.find("_en_") != std::string::npos)) {
        info = path;
      }
    }
    std::vector<std::pair<std::string, NwEntry>> stickers; // (texture name, entry)
    const std::string bank = info.empty() ? std::string() : info.substr(0, info.size() - 9) + ".bin";
    const int infoIdx = info.empty() ? -1 : portSsFind(info.c_str());
    const int bankIdx = bank.empty() ? -1 : portSsFind(bank.c_str());
    if (infoIdx >= 0 && bankIdx >= 0) {
      const uint64_t infoSize = portSsFileSize(infoIdx), bankSize = portSsFileSize(bankIdx);
      std::vector<unsigned char> table(static_cast<size_t>(std::min<uint64_t>(infoSize, 1u << 20)));
      if (table.size() >= 8 && portSsReadAt(info.c_str(), 0, table.data(), table.size()) == table.size()) {
        const uint32_t n = std::min<uint32_t>(le32(table.data()), static_cast<uint32_t>((table.size() - 8) / 16));
        for (uint32_t i = 0; i < n && i < 4096; i++) {
          NwEntry e;
          e.off = le32(&table[8 + i * 16]);
          e.size = le32(&table[8 + i * 16 + 8]);
          if (static_cast<uint64_t>(e.off) + e.size > bankSize) {
            continue;
          }
          CtrCgfx* c = openNw(bank, e);
          if (c == nullptr) {
            continue;
          }
          const char* name = ctrCgfxTextureCount(c) > 0 ? ctrCgfxTextureName(c, 0) : nullptr;
          if (name != nullptr && std::strncmp(name, "sl_", 3) == 0) {
            stickers.emplace_back(name, e);
          }
          ctrCgfxClose(c);
        }
      }
    }
    // the best known first (Jump, Hammer, the flowers, the Mushroom, the shell, the POW Block), then a spread of the
    // rest; the shinier (_k) and flashier (_kk) copies only when the plain one isn't there
    std::vector<size_t> pick;
    static const char* const kLiked[] = {"sl_jump", "sl_hammer", "sl_fire_flower", "sl_ice_flower",
                                         "sl_kinoko", "sl_nokonoko_koura", "sl_pow_block", "sl_iron_jump"};
    for (const char* want : kLiked) {
      for (size_t i = 0; i < stickers.size() && pick.size() < static_cast<size_t>(kStickers); i++) {
        if (stickers[i].first == want) {
          pick.push_back(i);
          break;
        }
      }
    }
    const size_t stride = std::max<size_t>(1, stickers.size() / 8);
    for (size_t i = 0; i < stickers.size() && pick.size() < static_cast<size_t>(kStickers); i += stride) {
      const std::string& nm = stickers[i].first;
      const bool shiny = endsWithNoCase(nm.c_str(), "_k") || endsWithNoCase(nm.c_str(), "_kk");
      if (!shiny && std::find(pick.begin(), pick.end(), i) == pick.end()) {
        pick.push_back(i);
      }
    }
    for (size_t k : pick) {
      CtrCgfx* c = openNw(bank, stickers[k].second);
      if (c == nullptr) {
        continue;
      }
      int w = 0, h = 0;
      unsigned char* px = ctrCgfxTextureDecode(c, 0, &w, &h);
      Sticker s;
      if (cropSticker(px, w, h, s)) {
        std::printf("[launcher] Sticker Star sticker: %s (%s, %d x %d)\n", stickers[k].first.c_str(), bank.c_str(),
                    s.w, s.h);
        got.push_back(std::move(s));
      }
      std::free(px);
      ctrCgfxClose(c);
    }
    std::printf("[launcher] Sticker Star stickers: %zu shown of %zu battle stickers in %s\n", got.size(),
                stickers.size(), bank.empty() ? "(no NWTexture bank)" : bank.c_str());
    std::fflush(stdout);
    const bool ok = !got.empty();
    {
      std::lock_guard<std::mutex> lock(sPeelLock);
      sPeelMade = std::move(got);
    }
    sPeelState = ok ? 2 : 3;
    sPeelBusy = false;
  }).detach();
}

ImVec2 turn(ImVec2 c, float dx, float dy, float a) {
  const float ca = std::cos(a), sa = std::sin(a);
  return ImVec2(c.x + dx * ca - dy * sa, c.y + dx * sa + dy * ca);
}

// sticker i pressed on by k (0 not yet, 1 flat): the part from its left edge to k of it laid flat on the page, the
// rest still curled up off it (its white back showing), its shadow under the flat part
void drawSticker(ImDrawList* dl, int i, ImVec2 c, float a, float k, float alpha, bool still) {
  const ImVec2 sz = sPeelSize[static_cast<size_t>(i)];
  const float hw = sz.x * 0.5f, hh = sz.y * 0.5f;
  const ImU32 tint = IM_COL32(255, 255, 255, static_cast<int>(255.f * alpha));
  if (still || k >= 1.f) {
    const float sh = 3.f;
    dl->AddQuadFilled(turn(ImVec2(c.x + sh, c.y + sh), -hw, -hh, a), turn(ImVec2(c.x + sh, c.y + sh), hw, -hh, a),
                      turn(ImVec2(c.x + sh, c.y + sh), hw, hh, a), turn(ImVec2(c.x + sh, c.y + sh), -hw, hh, a),
                      IM_COL32(20, 10, 30, static_cast<int>(60.f * alpha)));
    dl->AddImageQuad(sPeelTex[static_cast<size_t>(i)], turn(c, -hw, -hh, a), turn(c, hw, -hh, a), turn(c, hw, hh, a),
                     turn(c, -hw, hh, a), ImVec2(0, 0), ImVec2(1, 0), ImVec2(1, 1), ImVec2(0, 1), tint);
    return;
  }
  if (k <= 0.f) {
    return;
  }
  const float edge = -hw + 2.f * hw * k; // where the flat part ends
  dl->AddQuadFilled(turn(c, -hw + 3.f, -hh + 3.f, a), turn(c, edge + 3.f, -hh + 3.f, a), turn(c, edge + 3.f, hh + 3.f, a),
                    turn(c, -hw + 3.f, hh + 3.f, a), IM_COL32(20, 10, 30, static_cast<int>(60.f * alpha * k)));
  dl->AddImageQuad(sPeelTex[static_cast<size_t>(i)], turn(c, -hw, -hh, a), turn(c, edge, -hh, a), turn(c, edge, hh, a),
                   turn(c, -hw, hh, a), ImVec2(0, 0), ImVec2(k, 0), ImVec2(k, 1), ImVec2(0, 1), tint);
  // the curl: the rest folded back over the flat part, foreshortened, lifted a little toward the viewer
  const float rest = 1.f - k;
  const float fold = 2.f * hw * rest * 0.45f;
  const float lift = -hh * 0.12f * rest;
  const ImVec2 f0 = turn(c, edge, -hh, a), f1 = turn(c, edge, hh, a);
  const ImVec2 b0 = turn(c, edge - fold, -hh + lift, a), b1 = turn(c, edge - fold, hh + lift, a);
  dl->AddImageQuad(sPeelTex[static_cast<size_t>(i)], f0, b0, b1, f1, ImVec2(k, 0),
                   ImVec2(std::fmin(1.f, k + rest), 0), ImVec2(std::fmin(1.f, k + rest), 1), ImVec2(k, 1),
                   IM_COL32(236, 232, 226, static_cast<int>(255.f * alpha))); // (its back: the paper, paler)
  dl->AddLine(f0, f1, IM_COL32(255, 255, 255, static_cast<int>(200.f * alpha)), 1.5f); // (the bend's light)
}

} // namespace

void launcherKerstiDraw(ImDrawList* dl, const ImVec2* faceMin, const ImVec2* faceMax, int faces, float h, float time,
                        bool castUp, float scale) {
  if (faces <= 0 || h <= 0.f || !castUp || !portSsOn() || !portLabOn("ss_kersti")) {
    return;
  }
  const char* source = portSsSource();
  if (sState == 0 || sSourceRead != source) {
    if (sBusy) {
      return; // (the last read ends first)
    }
    // (a link changed since: read again; her old textures stay made, as the Pixls' do)
    sHer = Kersti{};
    sTexIds.clear();
    sTaken = false;
    sStart = -1.f;
    startKersti();
    return;
  }
  if (sState != 2) {
    return; // (reading, or none: nothing shows)
  }
  if (!sTaken) {
    // her textures made in a frame of their own (the stage never waits on the dump)
    {
      std::lock_guard<std::mutex> lock(sLock);
      sHer = std::move(sMade);
      sMade = Kersti{};
    }
    for (KTex& t : sHer.tex) {
      sTexIds.push_back(launcherTexture(t.w, t.h, t.rgba.data()));
      t.rgba = std::vector<unsigned char>();
    }
    sTaken = true;
    std::printf("[launcher] Kersti on the stage: her model from the linked Sticker Star\n");
    std::fflush(stdout);
    return;
  }
  if (sHer.poses.empty()) {
    return;
  }
  const bool still = launcherStageStill();
  if (sStart < 0.f) {
    sStart = time;
  }
  const float t = still ? 0.f : time - sStart;
  const ImVec2 disp = ImGui::GetIO().DisplaySize;
  float right = faceMax[0].x, top = faceMin[0].y;
  for (int i = 0; i < faces; i++) {
    right = std::fmax(right, faceMax[i].x);
    top = std::fmin(top, faceMin[i].y);
  }
  const float bodyW = std::fmax(sHer.hi[0] - sHer.lo[0], 1e-3f), bodyH = std::fmax(sHer.hi[1] - sHer.lo[1], 1e-3f);
  const float size = h * 1.05f; // (her height: about a face's)
  const float s = size / std::fmax(bodyH, bodyW * 0.8f);
  const float halfW = bodyW * s * 0.5f, halfH = bodyH * s * 0.5f;
  // by the cast's right end, beside the last face's head; a narrow stage (a phone held upright): over it
  float x = right + 0.2f * h + halfW;
  float y = top + 0.1f * h;
  // (inside the stage: clear of the right curtain, launcher_stage.cpp's side, which the cast keeps clear of too)
  const float side = std::fmax(36.f * scale, disp.x * 0.075f);
  const float maxX = disp.x - side - halfW - 4.f * scale;
  if (x > maxX) {
    x = maxX;
    y = top - halfH - 0.05f * h;
  }
  y = std::fmax(y, launcherPixlsPageBottomY() + halfH + 0.04f * h); // (never under the page's cards)
  y = std::fmin(y, disp.y - halfH);
  float alpha = 1.f;
  size_t pose = 0;
  if (!still) {
    // after the Pixls set off: she floats in from the right, then hovers with a gentle bob
    constexpr float kWait = 0.5f, kEnter = 1.4f;
    const float u = t - kWait;
    if (u < 0.f) {
      return;
    }
    if (u < kEnter) {
      const float k = smooth(u / kEnter), from = disp.x + halfW * 2.f;
      x = from + (x - from) * k;
      y -= std::sin(k * 3.14159f) * 0.12f * h;
      alpha = std::clamp(u / 0.3f, 0.f, 1.f);
    }
    y += std::sin(t * 2.1f) * 0.05f * h;
    x += std::sin(t * 0.7f) * 0.03f * h;
    pose = static_cast<size_t>(t / std::fmax(sHer.step, 1e-3f)) % sHer.poses.size();
  }
  // her shadow far below on the stage's floor would be lost among the cast's: a soft glow behind her instead
  dl->AddCircleFilled(ImVec2(x, y), std::fmax(halfW, halfH) * 0.9f, IM_COL32(255, 244, 200, static_cast<int>(28.f * alpha)));
  drawPose(dl, sHer.poses[pose], ImVec2(x, y), s, alpha);
}

void launcherSsPeelFrame(float time, float scale) {
  const std::string now = portSsOn() ? portSsSource() : "";
  if (!sPeelSeenKnown) {
    sPeelSeenKnown = true;
    sPeelSeen = now;
    sPeelLaunch = !now.empty(); // (linked as the launcher opens: they are just there, no peel)
  } else if (now != sPeelSeen) {
    sPeelSeen = now;
    sPeelLaunch = false; // (linked, changed or unlinked here: they peel)
  }
  if (sPeelState == 2) {
    // their textures made in a frame of their own
    std::vector<Sticker> got;
    {
      std::lock_guard<std::mutex> lock(sPeelLock);
      got.swap(sPeelMade);
    }
    sPeelTex.clear();
    sPeelSize.clear();
    for (const Sticker& s : got) {
      sPeelTex.push_back(launcherTexture(s.w, s.h, s.rgba.data()));
      sPeelSize.push_back(ImVec2(static_cast<float>(s.w), static_cast<float>(s.h)));
    }
    sPeelTexFor = sPeelReadFor;
    sPeelState = 0;
    return;
  }
  if (sPeelState == 3) {
    sPeelState = 0;
    std::printf("[launcher] Sticker Star stickers: none found that read as stickers; none on the stage\n");
    std::fflush(stdout);
  }
  const bool up = sPeelAt >= 0.f;
  const int n = static_cast<int>(sPeelTex.size());
  if (up && sPeelOffAt < 0.f && (now.empty() || now != sPeelTexFor)) {
    sPeelOffAt = time; // (unlinked, or another game linked: these peel off)
  }
  if (up && sPeelOffAt >= 0.f && time - sPeelOffAt >= kPeelOff + kPeelGap * static_cast<float>(std::max(n - 1, 0))) {
    sPeelAt = sPeelOffAt = -1.f;
    std::printf("[launcher] Sticker Star stickers peeled off the stage\n");
    std::fflush(stdout);
    return;
  }
  if (!up && !now.empty()) {
    if (now == sPeelTexFor && n > 0) {
      sPeelAt = time; // (made for this link: they go up)
      sPeelInstant = sPeelLaunch;
      std::printf("[launcher] Sticker Star stickers on the stage: %d (%s)\n", n,
                  sPeelInstant ? "there from the start" : "pressed on");
      std::fflush(stdout);
    } else if (now != sPeelReadFor && !sPeelBusy) {
      sPeelReadFor = now;
      std::printf("[launcher] Sticker Star linked: its stickers read for the stage\n");
      std::fflush(stdout);
      startPeel();
    }
    return;
  }
  if (!up || n <= 0) {
    return;
  }
  // stuck on the proscenium's sides, over the curtains above their tie-backs: left, right, left, right, each a
  // little tilted; behind the launcher's pages, as the cast is
  const bool still = launcherStageStill();
  const ImVec2 disp = ImGui::GetIO().DisplaySize;
  ImDrawList* dl = ImGui::GetBackgroundDrawList();
  const float side = std::fmax(36.f * scale, disp.x * 0.075f); // (launcher_stage.cpp's curtains' width)
  const float big = std::fmin(std::fmin(side * 0.95f, disp.y * 0.12f), 96.f * scale);
  static const float kTilt[kStickers] = {-0.21f, 0.14f, 0.12f, -0.19f};
  static const float kY[kStickers] = {0.3f, 0.36f, 0.5f, 0.56f};
  for (int i = 0; i < n && i < kStickers; i++) {
    const ImVec2 sz = sPeelSize[static_cast<size_t>(i)];
    const float fit = big / std::fmax(std::fmax(sz.x, sz.y), 1.f);
    const ImVec2 shown(sz.x * fit, sz.y * fit);
    const bool left = i % 2 == 0;
    const ImVec2 c(left ? side * 0.5f : disp.x - side * 0.5f, disp.y * kY[i]);
    float k = 1.f, alpha = 1.f;
    if (sPeelOffAt >= 0.f) {
      k = 1.f - (time - sPeelOffAt - kPeelGap * static_cast<float>(n - 1 - i)) / kPeelOff;
      alpha = std::clamp(k * 2.f, 0.f, 1.f);
    } else if (sPeelInstant || still) {
      alpha = std::clamp((time - sPeelAt) / kFadeIn, 0.f, 1.f); // (no pop: a short fade)
    } else {
      k = (time - sPeelAt - kPeelGap * static_cast<float>(i)) / kPeelOn;
      alpha = std::clamp(k * 3.f, 0.f, 1.f);
    }
    k = std::clamp(k, 0.f, 1.f);
    if (alpha <= 0.f) {
      continue;
    }
    // (drawn at its shown size through the quad: sPeelSize holds that while it draws)
    const ImVec2 keep = sPeelSize[static_cast<size_t>(i)];
    sPeelSize[static_cast<size_t>(i)] = shown;
    drawSticker(dl, i, c, kTilt[i], still ? 1.f : smooth(k), alpha, still);
    sPeelSize[static_cast<size_t>(i)] = keep;
  }
}

#else // PORT_STICKER_STAR 0: stashed

void launcherKerstiDraw(ImDrawList*, const ImVec2*, const ImVec2*, int, float, float, bool, float) {}
void launcherSsPeelFrame(float, float) {}

#endif
