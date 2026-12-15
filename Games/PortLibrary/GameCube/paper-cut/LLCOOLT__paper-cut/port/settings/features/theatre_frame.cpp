// The theatre frame (Graphics tab, Paper and 3D page; port/include/port/theatre_frame.h): its row, and the frame
// in the window's bars beside the picture, drawn with Dear ImGui's background list (under every Paper Cut window
// and notice, never on the picture). The frame's own bars inside a wide picture are widescreen_aurora.c's.
#include "port/discover.h"
#include "port/overlay_place.h"
#include "port/settings.h"
#include "port/theatre_frame.h"
#include "../launcher_shot.h"

#include <aurora/imgui.h>
#include <imgui.h>

#include <cstdio>

namespace {

ImTextureID sTex[3];
int sTried;

bool textures() {
  if (!sTried) {
    sTried = 1;
    for (int k = 0; k < 3; k++) {
      int w = 0, h = 0;
      const unsigned char* rgba = portTheatreFramePicture(k, &w, &h);
      if (rgba == nullptr) {
        sTried = 2; // (not made: the bars stay black)
        return false;
      }
      sTex[k] = aurora_imgui_add_texture(static_cast<uint32_t>(w), static_cast<uint32_t>(h), rgba);
      launcherShotTexture(sTex[k], w, h, rgba); // (so the UI captures draw the curtain, not a white wash)
    }
  }
  return sTried == 1;
}

ImU32 imCol(unsigned rgba) {
  return IM_COL32((rgba >> 24) & 0xFF, (rgba >> 16) & 0xFF, (rgba >> 8) & 0xFF, rgba & 0xFF);
}

// a quad with a colour per corner, no picture (Dear ImGui's white texel)
void shadeQuad(ImDrawList* dl, const ImVec2 p[4], const ImU32 col[4]) {
  dl->PrimReserve(6, 4);
  const ImVec2 white = ImGui::GetFontTexUvWhitePixel();
  const ImDrawIdx base = static_cast<ImDrawIdx>(dl->_VtxCurrentIdx);
  dl->PrimWriteIdx(base);
  dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 1));
  dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 2));
  dl->PrimWriteIdx(base);
  dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 2));
  dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 3));
  for (int i = 0; i < 4; i++) {
    dl->PrimWriteVtx(p[i], white, col[i]);
  }
}

void quad(void* user, int tex, const float xy[8], const float uv[8], const unsigned col[4]) {
  ImDrawList* dl = static_cast<ImDrawList*>(user);
  const ImVec2 p[4] = {{xy[0], xy[1]}, {xy[2], xy[3]}, {xy[4], xy[5]}, {xy[6], xy[7]}};
  if (tex < 0) {
    // (the footlights' glow: a colour per corner, no picture)
    const ImU32 c[4] = {imCol(col[0]), imCol(col[1]), imCol(col[2]), imCol(col[3])};
    shadeQuad(dl, p, c);
    return;
  }
  // The picture as it is (white tint: the disc's red cloth and gold trim keep their colours), then its light and
  // shade over it per corner. Dear ImGui tints a picture with one colour only, so a corner's shading (the GX path
  // multiplies by it) is laid over as black at the alpha its brightness takes away; a corner's warmth comes from
  // the footlights' glow, drawn next.
  dl->AddImageQuad(sTex[tex], p[0], p[1], p[2], p[3], ImVec2(uv[0], uv[1]), ImVec2(uv[2], uv[3]),
                   ImVec2(uv[4], uv[5]), ImVec2(uv[6], uv[7]), IM_COL32(255, 255, 255, 255));
  ImU32 shade[4];
  bool any = false;
  for (int i = 0; i < 4; i++) {
    const unsigned r = (col[i] >> 24) & 0xFF, g = (col[i] >> 16) & 0xFF, b = (col[i] >> 8) & 0xFF;
    const unsigned lum = (r * 3 + g * 6 + b) / 10;
    const unsigned dark = 255 - (lum > 255 ? 255 : lum);
    shade[i] = IM_COL32(0, 0, 0, dark * (col[i] & 0xFF) / 255);
    any = any || dark > 0;
  }
  if (any && tex == 0) {
    shadeQuad(dl, p, shade); // (the curtain: solid all over)
  } else if (any) {
    // the swag and the trim have see-through parts (the swag's fringe, the trim's gaps): their shade through the
    // picture's own alpha (black times the picture, its alpha times the shade's), never a dark band over the
    // curtain under them
    const ImVec2 t[4] = {ImVec2(uv[0], uv[1]), ImVec2(uv[2], uv[3]), ImVec2(uv[4], uv[5]), ImVec2(uv[6], uv[7])};
    dl->PushTextureID(sTex[tex]);
    dl->PrimReserve(6, 4);
    const ImDrawIdx base = static_cast<ImDrawIdx>(dl->_VtxCurrentIdx);
    dl->PrimWriteIdx(base);
    dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 1));
    dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 2));
    dl->PrimWriteIdx(base);
    dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 2));
    dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 3));
    for (int i = 0; i < 4; i++) {
      dl->PrimWriteVtx(p[i], t[i], shade[i]);
    }
    dl->PopTextureID();
  }
}

void overlay(int pageOpen) {
  (void)pageOpen;
  if (ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  float pic[4];
  portViewEditorPicture(size.x, size.y, pic);
  static int sReady;
  if (pic[0] >= 2.f && (++sReady % 60) == 1) {
    portDiscoverReady("theatre_frame"); // (its notice once the picture has bars beside it)
  }
  if (!portTheatreFrameOn() || pic[0] < 2.f || pic[3] < 8.f || !textures()) {
    return; // (no bars beside the picture)
  }
  static bool sLogged;
  if (!sLogged) {
    sLogged = true;
    std::printf("[theatre] the frame in the window's bars: %.0f of %.0f wide each side\n", pic[0], size.x);
    std::fflush(stdout);
  }
  ImDrawList* dl = ImGui::GetBackgroundDrawList();
  const float unit = pic[3] / 480.f;
  dl->AddRectFilled(ImVec2(0, 0), ImVec2(pic[0], size.y), IM_COL32(0, 0, 0, 255));
  dl->AddRectFilled(ImVec2(pic[0] + pic[2], 0), size, IM_COL32(0, 0, 0, 255));
  portTheatreFrameSide(pic[0], 0.f, 0.f, size.y, unit, quad, dl);
  portTheatreFrameSide(pic[0] + pic[2], size.x, 0.f, size.y, unit, quad, dl);
  // the curtain's folds deeper away from the stage, over it
  const float w = pic[0];
  dl->AddRectFilledMultiColor(ImVec2(0, 0), ImVec2(w * 0.6f, size.y), IM_COL32(0, 0, 0, 90), IM_COL32(0, 0, 0, 0),
                              IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 90));
  dl->AddRectFilledMultiColor(ImVec2(size.x - w * 0.6f, 0), size, IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 90),
                              IM_COL32(0, 0, 0, 90), IM_COL32(0, 0, 0, 0));
}

const bool sAdded = [] {
  portSettingsDeclare("theatre_frame", 0, 0, 1);
  portSettingsAddToggle("Graphics", "Theatre frame",
                        "Where the picture has bars, beside a 4:3 picture or where a room's set ends, a paper "
                        "theatre's curtains and footlights stand in them instead of black. Made from your disc's "
                        "own stage curtain.",
                        0, "theatre_frame", "theatre frame curtains proscenium bars pillarbox black 4:3 stage footlights");
  portSettingsAddOverlay(overlay, nullptr);
  return true;
}();

} // namespace
