// Super Paper Mario's Pixls on the launcher's stage (launcher_pixls.h). The game isn't running in the launcher, so
// each Pixl is its own model from the player's linked disc posed on the CPU (port/include/port/spm_stage.h) and drawn
// as textured triangles on the stage's draw list, behind the launcher's pages like the cast. As the cast follows
// the links (Paper Mario 64's partners all stand once its ROM is linked), so do the Pixls: all of them once Super
// Paper Mario is linked and its Pixls are on ("spm_pixl_party", the one Pixls switch), whatever a save holds. All
// twelve (Tiptron, Tippi's other look, left out) fly in together as the stage comes up, a swarm a little staggered,
// and settle each at its own place by the cast (Tippi by Mario), hovering there with a gentle drift. With less
// motion asked for (launcherStageStill) they are there already and hover still. The files are
// read off the main thread once the cast is up, one Pixl after another; each is opened on the main thread in a frame
// of its own, so the stage never waits on the disc.
#include "launcher_pixls.h"
#include "launcher_look.h"
#include "launcher_stage.h"

#include "port/labs.h"
#include "port/spm.h"
#include "port/spm_stage.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

namespace {

constexpr int kTippi = 1;
constexpr int kOthers = 11;       // Thoreau .. Piccolo (spm.h's 2..12); Tiptron, Tippi's other look, stays off
constexpr float kEnter = 2.2f;    // seconds flying in
constexpr float kStagger = 0.14f; // between one Pixl's start and the next's: a swarm, not a queue
constexpr int kTrisMax = 6000;

// what the reader thread has done for Pixl i (1..): 0 not yet, 1 read (sRaw[i] filled), 2 not there
std::atomic<int> sRead[PORT_SPM_PIXLS + 1];
PortSpmStageRaw sRaw[PORT_SPM_PIXLS + 1];
std::atomic<bool> sReaderDone{false};
bool sReaderStarted = false;
std::string sSourceRead; // the link the Pixls were read from

struct Pixl {
  PortSpmStageModel* model = nullptr;
  ImTextureID tex[PORT_SPM_STAGE_TEX_MAX]{};
  int idle = -1, fly = -1;
  float lo[3]{}, hi[3]{};
  bool opened = false;
  float animFrom = 0.f; // when its animation now began (seconds; a loop following another: as if it began that far into
                        // its loop as the other was into its own)
  float enterAt = -1.f; // when it set off for its place (the Pixls' clock; -1 not yet)
  int animNow = -1;
};
Pixl sPixl[PORT_SPM_PIXLS + 1];

bool sCastUpSeen = false;
float sStart = 0.f; // when the cast was all up: the Pixls' clock's 0

std::vector<PortSpmStageVtx> sVtx(kTrisMax * 3);
std::vector<int> sTex(kTrisMax);
std::vector<int> sOrder(kTrisMax);

void startReader() {
  sReaderStarted = true;
  sReaderDone = false;
  for (int i = 0; i <= PORT_SPM_PIXLS; i++) {
    sRead[i] = 0;
  }
  sSourceRead = portSpmSource();
  std::printf("[launcher] Pixls: reading their models from the linked Super Paper Mario\n");
  std::fflush(stdout);
  std::thread([] {
    // Tippi first (she's the one by Mario), then the others in their order
    for (int k = 0; k <= kOthers; k++) {
      const int which = k == 0 ? kTippi : k + 1;
      sRead[which] = portSpmStageRead(which, &sRaw[which]) ? 1 : 2;
    }
    sReaderDone = true;
  }).detach();
}

// Pixl which's model opened and its textures made (main thread: once it's read, one a frame)
bool open(int which) {
  Pixl& p = sPixl[which];
  if (p.opened) {
    return p.model != nullptr;
  }
  if (sRead[which] == 0) {
    return false;
  }
  p.opened = true;
  if (sRead[which] != 1) {
    return false;
  }
  PortSpmStageRaw& raw = sRaw[which];
  char name[32];
  std::snprintf(name, sizeof(name), "launcher pixl %d", which);
  p.model = portSpmStageOpen(&raw, name);
  if (p.model != nullptr) {
    for (int i = 0; i < raw.texCount && i < PORT_SPM_STAGE_TEX_MAX; i++) {
      if (raw.texRgba[i] != nullptr) {
        p.tex[i] = launcherTexture(raw.texW[i], raw.texH[i], raw.texRgba[i]);
      }
    }
    // its hover: Tippi's S_2 (her wings beating, as Super Paper Mario's guide plays it; her S_1 is a rest pose),
    // the others' S_1; flying, W_1
    p.idle = portSpmStageAnim(p.model, which == kTippi ? "S_2" : "S_1");
    if (p.idle < 0) {
      p.idle = portSpmStageAnim(p.model, "S_1");
    }
    p.fly = portSpmStageAnim(p.model, "W_1");
    if (p.fly < 0) {
      p.fly = p.idle;
    }
    portSpmStageBounds(p.model, p.lo, p.hi);
    if (p.idle < 0) {
      p.model = nullptr; // (nothing to play: left out)
    } else {
      // its size as drawn: the hover's first frame's triangles (the file's bounds hold every animation's reach)
      const float id[3][4] = {{1.f, 0.f, 0.f, 0.f}, {0.f, -1.f, 0.f, 0.f}, {0.f, 0.f, 1.f, 0.f}}; // (y down, as drawn: the culling's)
      const int n = portSpmStageTris(p.model, p.idle, 0.f, id, sVtx.data(), sTex.data(), kTrisMax);
      // (its visible size: a triangle counts by the part of its texture that isn't clear, mapped back onto it;
      // the Pixls are cut from quads with wide clear margins)
      float ob[PORT_SPM_STAGE_TEX_MAX][4];
      bool obOk[PORT_SPM_STAGE_TEX_MAX] = {};
      for (int i = 0; i < raw.texCount && i < PORT_SPM_STAGE_TEX_MAX; i++) {
        const unsigned char* px = raw.texRgba[i];
        int x0 = raw.texW[i], y0 = raw.texH[i], x1 = -1, y1 = -1;
        for (int y = 0; px != nullptr && y < raw.texH[i]; y++) {
          for (int x = 0; x < raw.texW[i]; x++) {
            if (px[(static_cast<size_t>(y) * raw.texW[i] + x) * 4 + 3] >= 128) {
              x0 = std::min(x0, x);
              y0 = std::min(y0, y);
              x1 = std::max(x1, x);
              y1 = std::max(y1, y);
            }
          }
        }
        if (x1 >= x0) {
          obOk[i] = true;
          ob[i][0] = static_cast<float>(x0) / raw.texW[i];
          ob[i][1] = static_cast<float>(y0) / raw.texH[i];
          ob[i][2] = static_cast<float>(x1 + 1) / raw.texW[i];
          ob[i][3] = static_cast<float>(y1 + 1) / raw.texH[i];
        }
      }
      float lo[2] = {1e9f, 1e9f}, hi[2] = {-1e9f, -1e9f};
      auto grow = [&](float x, float y) {
        lo[0] = std::fmin(lo[0], x);
        lo[1] = std::fmin(lo[1], y);
        hi[0] = std::fmax(hi[0], x);
        hi[1] = std::fmax(hi[1], y);
      };
      for (int t = 0; t < n; t++) {
        const PortSpmStageVtx* v = &sVtx[t * 3];
        const int k = sTex[t];
        if (k < 0 || k >= PORT_SPM_STAGE_TEX_MAX || p.tex[k] == ImTextureID{}) {
          for (int q = 0; q < 3; q++) {
            grow(v[q].x, -v[q].y);
          }
          continue;
        }
        if (!obOk[k]) {
          continue; // (all clear)
        }
        float u0 = 1e9f, v0 = 1e9f, u1 = -1e9f, v1 = -1e9f;
        for (int q = 0; q < 3; q++) {
          u0 = std::fmin(u0, v[q].u);
          v0 = std::fmin(v0, v[q].v);
          u1 = std::fmax(u1, v[q].u);
          v1 = std::fmax(v1, v[q].v);
        }
        const float du1 = v[1].u - v[0].u, dv1 = v[1].v - v[0].v, du2 = v[2].u - v[0].u, dv2 = v[2].v - v[0].v;
        const float det = du1 * dv2 - du2 * dv1;
        if (u0 < -0.01f || v0 < -0.01f || u1 > 1.01f || v1 > 1.01f || std::fabs(det) < 1e-8f) {
          for (int q = 0; q < 3; q++) {
            grow(v[q].x, -v[q].y);
          }
          continue;
        }
        const float ru0 = std::fmax(u0, ob[k][0]), rv0 = std::fmax(v0, ob[k][1]);
        const float ru1 = std::fmin(u1, ob[k][2]), rv1 = std::fmin(v1, ob[k][3]);
        if (ru0 >= ru1 || rv0 >= rv1) {
          continue;
        }
        // position = p0 + (u - u0, v - v0) through the triangle's own mapping
        const float i00 = dv2 / det, i01 = -du2 / det, i10 = -dv1 / det, i11 = du1 / det;
        const float ax = (v[1].x - v[0].x) * i00 + (v[2].x - v[0].x) * i10, bx = (v[1].x - v[0].x) * i01 + (v[2].x - v[0].x) * i11;
        const float ay = (v[1].y - v[0].y) * i00 + (v[2].y - v[0].y) * i10, by = (v[1].y - v[0].y) * i01 + (v[2].y - v[0].y) * i11;
        const float cu[4] = {ru0, ru1, ru0, ru1}, cv[4] = {rv0, rv0, rv1, rv1};
        for (int q = 0; q < 4; q++) {
          const float du = cu[q] - v[0].u, dv = cv[q] - v[0].v;
          grow(v[0].x + ax * du + bx * dv, -(v[0].y + ay * du + by * dv));
        }
      }
      if (lo[0] <= hi[0]) {
        p.lo[0] = lo[0];
        p.lo[1] = lo[1];
        p.hi[0] = hi[0];
        p.hi[1] = hi[1];
        p.lo[2] = p.hi[2] = 0.f;
        for (int i = 0; i < n * 3; i++) {
          p.lo[2] = std::fmin(p.lo[2], sVtx[i].z);
          p.hi[2] = std::fmax(p.hi[2], sVtx[i].z);
        }
      }
      std::printf("[launcher] Pixl %d: %d triangles, %.0f x %.0f x %.0f\n", which, n, p.hi[0] - p.lo[0],
                  p.hi[1] - p.lo[1], p.hi[2] - p.lo[2]);
    }
  }
  portSpmStageRawFree(&raw);
  std::printf("[launcher] Pixl %d on the stage: %s\n", which, p.model != nullptr ? "its model from the disc" : "left out");
  std::fflush(stdout);
  return p.model != nullptr;
}

float smooth(float t) {
  t = std::clamp(t, 0.f, 1.f);
  return t * t * (3.f - 2.f * t);
}

uint32_t mix(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}

// Pixl which drawn with its middle at c, height (its larger side) size, facing right or left, its animation anim at
// frame frame of it, faded by alpha
void drawPixl(ImDrawList* dl, int which, ImVec2 c, float size, bool right, int anim, float frame, float alpha) {
  Pixl& p = sPixl[which];
  const float w = p.hi[0] - p.lo[0], h = p.hi[1] - p.lo[1];
  const float extent = std::fmax(std::fmax(w, h), 1.f);
  const float s = size / extent;
  const float cx = (p.lo[0] + p.hi[0]) * 0.5f, cy = (p.lo[1] + p.hi[1]) * 0.5f, cz = (p.lo[2] + p.hi[2]) * 0.5f;
  // model units to the stage's pixels: x right (the model faces -x: mirrored to face right), y down, z to the viewer;
  // Tippi (a 3D butterfly, not paper: her body along x, her wings across it) turned to face the viewer and 40 degrees
  // more the way she faces, as in the field (spm_pixl_party_pc.c portSpmPixlPartyTurn), so her wings show
  float r[3][3] = {{right ? -1.f : 1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}};
  if (which == kTippi) {
    const float a = (right ? 140.f : 220.f) * 0.017453292f, ca = std::cos(a), sa = std::sin(a);
    const float ry[3][3] = {{ca, 0.f, sa}, {0.f, 1.f, 0.f}, {-sa, 0.f, ca}};
    const float pc = std::cos(30.f * 0.017453292f), ps = std::sin(30.f * 0.017453292f); // (and tipped 30 degrees to the viewer, as the field's camera looks down on her)
    const float rx[3][3] = {{1.f, 0.f, 0.f}, {0.f, pc, -ps}, {0.f, ps, pc}};
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        r[i][j] = rx[i][0] * ry[0][j] + rx[i][1] * ry[1][j] + rx[i][2] * ry[2][j];
      }
    }
  }
  float place[3][4];
  const float flipY[3] = {s, -s, s};
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      place[i][j] = flipY[i] * r[i][j];
    }
    place[i][3] = -(place[i][0] * cx + place[i][1] * cy + place[i][2] * cz);
  }
  place[0][3] += c.x;
  place[1][3] += c.y;
  const int n = portSpmStageTris(p.model, anim, frame, place, sVtx.data(), sTex.data(), kTrisMax);
  if (n <= 0) {
    return;
  }
  // back to front (the GameCube's depth test, here the painter's): by each triangle's middle, the file's order kept
  // among the paper's layers at one depth
  for (int i = 0; i < n; i++) {
    sOrder[i] = i;
  }
  std::stable_sort(sOrder.begin(), sOrder.begin() + n, [](int a, int b) {
    const float za = sVtx[a * 3].z + sVtx[a * 3 + 1].z + sVtx[a * 3 + 2].z;
    const float zb = sVtx[b * 3].z + sVtx[b * 3 + 1].z + sVtx[b * 3 + 2].z;
    return za < zb - 1e-3f;
  });
  const ImTextureID font = ImGui::GetIO().Fonts->TexID;
  const ImVec2 white = ImGui::GetFontTexUvWhitePixel();
  int i = 0;
  while (i < n) {
    const int texIdx = sTex[sOrder[i]];
    const ImTextureID id = texIdx >= 0 && texIdx < PORT_SPM_STAGE_TEX_MAX && p.tex[texIdx] ? p.tex[texIdx] : font;
    const bool textured = id != font;
    int j = i;
    while (j < n && sTex[sOrder[j]] == texIdx) {
      j++;
    }
    dl->PushTextureID(id);
    dl->PrimReserve((j - i) * 3, (j - i) * 3);
    for (int k = i; k < j; k++) {
      const PortSpmStageVtx* v = &sVtx[sOrder[k] * 3];
      for (int q = 0; q < 3; q++) {
        dl->PrimWriteIdx(static_cast<ImDrawIdx>(dl->_VtxCurrentIdx));
        const unsigned a = static_cast<unsigned>(v[q].rgba[3] * alpha + 0.5f);
        dl->PrimWriteVtx(ImVec2(v[q].x, v[q].y), textured ? ImVec2(v[q].u, v[q].v) : white,
                         IM_COL32(v[q].rgba[0], v[q].rgba[1], v[q].rgba[2], std::min(a, 255u)));
      }
    }
    dl->PopTextureID();
    i = j;
  }
}

// A box's overlap with another (areas, pixels)
float overlap(ImVec2 a0, ImVec2 a1, ImVec2 b0, ImVec2 b1) {
  const float w = std::fmin(a1.x, b1.x) - std::fmax(a0.x, b0.x), h = std::fmin(a1.y, b1.y) - std::fmax(a0.y, b0.y);
  return w > 0.f && h > 0.f ? w * h : 0.f;
}

// The places of all twelve at once (Tippi, then the others in their order): each by a face of the cast (Tippi by
// Mario's; the others spread along the cast, both rows and Paper Mario 64's partners too), at whichever of the
// places round that face and its neighbours (over the head, the upper corners, a little higher, the sides) covers
// the least of every face and of the Pixls placed before it, the nearer its face the better, and above the cast's
// band only at a cost (up there the pages cover it). Tried at the full size first, then smaller, until no Pixl
// covers more than a fifth of itself in faces or a tenth in other Pixls (an upright phone's crowded rows); kept
// until the cast moves.
constexpr int kAll = kOthers + 1;
struct Layout {
  ImVec2 at[kAll];
  float size = 0.f; // the others' (Tippi's 1.3 times it)
  int faces = -1;
  ImVec2 key0, key1, display;
  float page = -1.f;
};
Layout sLayout;
float sPageBottom = 0.f; // (launcherPixlsPageBottom: 0 not told)

int pixlOrder(int k) { return k == 0 ? kTippi : k + 1; }

void solve(const ImVec2* faceMin, const ImVec2* faceMax, int faces, float h, float base) {
  const ImVec2 display = ImGui::GetIO().DisplaySize;
  if (sLayout.faces == faces && sLayout.key0.x == faceMin[0].x && sLayout.key0.y == faceMin[0].y &&
      sLayout.key1.x == faceMax[faces - 1].x && sLayout.key1.y == faceMax[faces - 1].y &&
      sLayout.display.x == display.x && sLayout.display.y == display.y && sLayout.page == sPageBottom) {
    return;
  }
  sLayout.page = sPageBottom;
  sLayout.faces = faces;
  sLayout.key0 = faceMin[0];
  sLayout.key1 = faceMax[faces - 1];
  sLayout.display = display;
  float top = faceMin[0].y;
  for (int i = 0; i < faces; i++) {
    top = std::fmin(top, faceMin[i].y);
  }
  // (the highest a Pixl's box goes for free: a little over the cast, never under the page's cards)
  const float band = top - 0.55f * h;
  const float pageTop = sPageBottom + 0.06f * h; // (and never under the page's cards, its drift included)
  static const float kSizes[] = {1.f, 0.85f, 0.72f, 0.6f};
  float bestBad = 1e30f;
  for (float k : kSizes) {
    ImVec2 at[kAll];
    float half[kAll][2];
    float bad = 0.f, worstFace = 0.f, worstPixl = 0.f;
    for (int n = 0; n < kAll; n++) {
      const float sz = base * k * (n == 0 ? 1.3f : 1.f);
      const float hw = 0.42f * sz, hh = 0.36f * sz; // (its visible middle: the wings' tips may cross a face's edge)
      const int f = n == 0 || faces < 2 ? 0 : 1 + static_cast<int>((n - 0.5f) * (faces - 1) / kOthers);
      ImVec2 cand[40];
      int nc = 0;
      for (int g = f - 1; g <= f + 1; g++) {
        if (g < 0 || g >= faces || (n == 0 && g != 0)) {
          continue;
        }
        const ImVec2 a = faceMin[g], b = faceMax[g];
        const float cx = (a.x + b.x) * 0.5f, w = b.x - a.x;
        const ImVec2 c[] = {ImVec2(a.x - hw * 0.7f, a.y + 0.1f * h),  ImVec2(b.x + hw * 0.7f, a.y + 0.1f * h),
                            ImVec2(a.x - hw * 0.5f, a.y - 0.25f * h), ImVec2(b.x + hw * 0.5f, a.y - 0.25f * h),
                            ImVec2(cx, a.y - hh * 0.9f),              ImVec2(cx - 0.35f * w, a.y - hh * 0.9f),
                            ImVec2(cx + 0.35f * w, a.y - hh * 0.9f),  ImVec2(cx, a.y - hh * 1.8f),
                            ImVec2(a.x - hw, a.y + 0.45f * h),        ImVec2(b.x + hw, a.y + 0.45f * h),
                            ImVec2(cx - 0.3f * w, a.y - hh * 1.8f),   ImVec2(cx + 0.3f * w, a.y - hh * 1.8f)};
        for (const ImVec2& q : c) {
          if (nc < 40) {
            cand[nc++] = q;
          }
        }
      }
      const float fx = (faceMin[f].x + faceMax[f].x) * 0.5f, fy = faceMin[f].y;
      float best = 1e30f, bestFace = 0.f, bestPixl = 0.f;
      ImVec2 pick = cand[0];
      for (int q = 0; q < nc; q++) {
        ImVec2 c = cand[q];
        c.x = std::clamp(c.x, hw, display.x - hw);
        c.y = std::fmax(c.y, pageTop + hh);
        c.y = std::fmin(c.y, display.y - hh);
        const ImVec2 p0(c.x - hw, c.y - hh), p1(c.x + hw, c.y + hh);
        float faceCover = 0.f, pixlCover = 0.f;
        for (int i = 0; i < faces; i++) {
          // (a face's picture has a clear margin: its middle counts)
          const float mx = (faceMax[i].x - faceMin[i].x) * 0.08f, my = (faceMax[i].y - faceMin[i].y) * 0.08f;
          faceCover += overlap(p0, p1, ImVec2(faceMin[i].x + mx, faceMin[i].y + my),
                               ImVec2(faceMax[i].x - mx, faceMax[i].y - my));
        }
        for (int o = 0; o < n; o++) {
          pixlCover += overlap(p0, p1, ImVec2(at[o].x - half[o][0], at[o].y - half[o][1]),
                               ImVec2(at[o].x + half[o][0], at[o].y + half[o][1]));
        }
        const float high = std::fmax(band - p0.y, 0.f) * 2.f * hw; // (above the band: as if covered)
        const float dx = c.x - fx, dy = c.y - fy;
        float score = faceCover + 2.f * pixlCover + high + 0.02f * h * std::sqrt(dx * dx + dy * dy);
        if (n == 0 && c.x > faceMin[0].x) {
          score += 0.15f * h * h; // (Tippi: Mario's outer side liked best)
        }
        if (score < best) {
          best = score;
          pick = c;
          bestFace = faceCover + high;
          bestPixl = pixlCover;
        }
      }
      at[n] = pick;
      half[n][0] = hw;
      half[n][1] = hh;
      const float box = 4.f * hw * hh;
      worstFace = std::fmax(worstFace, bestFace / box);
      worstPixl = std::fmax(worstPixl, bestPixl / box);
      bad += bestFace / box + 2.f * bestPixl / box;
    }
    const bool fits = worstFace <= 0.2f && worstPixl <= 0.1f;
    if (fits || bad < bestBad) {
      bestBad = bad;
      std::copy(at, at + kAll, sLayout.at);
      sLayout.size = base * k;
    }
    if (fits) {
      break;
    }
  }
  std::printf("[launcher] Pixls placed: %d faces, %.0fx%.0f, size %.0f px (%.0f%% of full), below the page at %.0f\n",
              faces, display.x, display.y, sLayout.size, 100.f * sLayout.size / base, sPageBottom);
  std::fflush(stdout);
}

} // namespace

void launcherPixlsPageBottom(float y) { sPageBottom = y; }

float launcherPixlsPageBottomY() { return sPageBottom; }

void launcherPixlsDraw(ImDrawList* dl, const ImVec2* faceMin, const ImVec2* faceMax, int faces, float h, float time,
                       bool castUp, float scale) {
  (void)scale;
  if (faces <= 0 || h <= 0.f || !castUp || !portLabOn("spm_pixl_party")) {
    return;
  }
  if (!sCastUpSeen) {
    sCastUpSeen = true;
    sStart = time;
  }
  if (!sReaderStarted) {
    // (the link looked at here, on the main thread, once: as the cast's portPm64Linked; the disc's files are read on
    // the reader's)
    const Uint64 t0 = SDL_GetTicksNS();
    const bool linked = portSpmLinked() != 0;
    std::printf("[launcher] Pixls: Super Paper Mario %s (%.1f ms)\n", linked ? "linked" : "not linked",
                double(SDL_GetTicksNS() - t0) / 1e6);
    std::fflush(stdout);
    if (!linked) {
      sReaderStarted = true; // (looked again once a link is made: below)
      sReaderDone = true;
      sSourceRead.clear();
      return;
    }
    startReader();
  }
  if (sReaderDone) {
    // a link made, changed or undone since (Your games): none without it, read again for another
    if (!portSpmLinked()) {
      return;
    }
    if (sSourceRead != portSpmSource()) {
      for (int i = 0; i <= PORT_SPM_PIXLS; i++) {
        sPixl[i] = Pixl{};
      }
      startReader();
      return;
    }
  }
  // one Pixl opened a frame, in the reader's order
  for (int k = 0; k <= kOthers; k++) {
    const int which = k == 0 ? kTippi : k + 1;
    if (!sPixl[which].opened && sRead[which] != 0) {
      open(which);
      break;
    }
  }

  const bool still = launcherStageStill();
  const float t = still ? 0.f : time - sStart;
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  const float midX = size.x * 0.5f;
  const float pixlSize = h * 0.95f; // (its wings or arms across: about a face)
  // the frame of its animation: its hover and flight slowed as in the game (portSpmStageAnimRate), and the hover going
  // on from the point of its own loop the flight was at in its (Tippi's both hold four beats: no beat begun again)
  auto animAt = [&](int which, int anim) {
    Pixl& p = sPixl[which];
    float len = 0.f;
    const float rate = portSpmStageAnimRate(p.model, anim, &len);
    if (p.animNow != anim) {
      float wasLen = 0.f;
      const float wasRate = p.animNow >= 0 ? portSpmStageAnimRate(p.model, p.animNow, &wasLen) : 1.f;
      const float was = (t - p.animFrom) * 60.f * wasRate;
      const float at = p.animNow >= 0 && wasLen > 0.f && len > 0.f ? std::fmod(was, wasLen) / wasLen : 0.f;
      p.animNow = anim;
      p.animFrom = t - at * len / (60.f * rate);
    }
    return still ? 15.f : (t - p.animFrom) * 60.f * rate; // (still: a moment in, Tippi's wings open)
  };

  // all twelve: each sets off for its place once it is opened (a little after the one before: a swarm), flies in
  // from the nearer side and hovers there with a gentle drift, facing the stage's middle; with less motion, already
  // in place
  solve(faceMin, faceMax, faces, h, pixlSize);
  int order[kAll];
  for (int n = 0; n < kAll; n++) {
    order[n] = n;
  }
  // (the higher first: a lower one in front where they meet)
  std::stable_sort(order, order + kAll, [](int a, int b) { return sLayout.at[a].y < sLayout.at[b].y; });
  for (int o = 0; o < kAll; o++) {
    const int n = order[o];
    const int which = pixlOrder(n);
    Pixl& p = sPixl[which];
    if (p.model == nullptr) {
      continue;
    }
    if (p.enterAt < 0.f) {
      float prev = -kStagger;
      for (int m = 0; m < kAll; m++) {
        prev = std::fmax(prev, sPixl[pixlOrder(m)].enterAt);
      }
      p.enterAt = std::fmax(t, prev + kStagger);
    }
    const ImVec2 at = sLayout.at[n];
    const float sz = sLayout.size * (n == 0 ? 1.3f : 1.f);
    const bool leftHalf = at.x < midX;
    float x = at.x, y = at.y;
    bool right = leftHalf;
    int anim = p.idle;
    float alpha = 1.f;
    if (!still) {
      const float u = t - p.enterAt;
      if (u < 0.f) {
        continue;
      }
      const float travel =
          kEnter * (0.85f + 0.3f * static_cast<float>(mix(static_cast<uint32_t>(n + 1) * 2654435761u) % 100u) / 100.f);
      if (u < travel) {
        const float k = smooth(u / travel);
        const float from = leftHalf ? -sz : size.x + sz;
        x = from + (at.x - from) * k;
        // (a low swoop: higher, the pages would hide it)
        y = at.y - std::sin(k * 3.14159f) * (0.08f + 0.03f * static_cast<float>(n % 4)) * h + std::sin(u * 7.f + n) * 0.03f * h;
        anim = p.fly;
        alpha = std::clamp(u / 0.3f, 0.f, 1.f);
      } else {
        const float v = u - travel, ph = static_cast<float>(n) * 1.7f;
        x += std::sin(v * 0.6f + ph) * 0.06f * h;
        y += std::sin(v * 1.3f + ph * 1.3f) * 0.04f * h;
        right = leftHalf == (std::cos(v * 0.33f + ph) > -0.9f); // (now and then a look the other way)
      }
    }
    y = std::fmax(y, sPageBottom + 0.36f * sz); // (in flight too: never tucked under the page's cards)
    drawPixl(dl, which, ImVec2(x, y), sz, right, anim, animAt(which, anim), alpha);
  }
}
