// Remake file select slots: the file select's four save files drawn on the remake's own slot cards (ui/demo
// SaveSlot: SaveSlot_Base.1-4, blue, red, green and yellow, each with its name tab and its seven Crystal Star
// sockets), read from the player's own extracted remake folder at run time (nothing of it shipped) when Remake menus
// and windows is on. src/sequence/seq_load.c draws them and lays the slot's words and stars out as the remake's
// slot layout places them (SaveSlot.bfres's panes: the title at 0,160, Level at 80, Play Time at 20, the stars at
// -288..288 step 96 on -72).
#include "remake_tex.h"

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include <dolphin/gx.h>
#include <dolphin/mtx.h>

#include "port/remake_elf.h"    // rtRemakeVersion: another remake release loads nothing
#include "port/remake_icons.h"  // portRemakeUiChosen, portRemakeUiGeneration
#include "port/remake_music.h"  // portRemakeMusicFolder: where the player's remake folder is
#include "port/remake_toggle.h" // portRemakeLookHeld

namespace {

namespace fs = std::filesystem;

constexpr const char* kFile = "ui/demo/SaveSlot.bfres.zst";
// the card in its 1100 x 600 picture (centred on the slot's middle): its solid box, rows rounded to whole 4 x 4
// tiles (left 120, top 102, 860 x 396)
constexpr int kLeft = 120, kTop = 102, kW = 860, kH = 396, kPicW = 1100, kPicH = 600;

struct Card {
  std::vector<uint8_t> texels; // GX RGBA8 tiles
  GXTexObj obj;
};
Card sCards[4];
int sState;           // 0 not looked for yet, 1 ready, -1 none (the game's slots)
int sGeneration = -1; // the set's registration it was looked for in

// the folder the player extracted (as remake_3d.cpp finds it: $TTYD_REMAKE_ROOT, or above the music folder)
std::string rootDir() {
  if (rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    return {};
  }
  for (const std::string& t : rtex::rootTries()) { // (a folder picked on Android too: remake_tex.h)
    const fs::path p(t);
    if (rtex::isFile((p / kFile).string())) {
      return p.string();
    }
  }
  return {};
}

void toRgba8(const hd::Image& img, std::vector<uint8_t>& out) {
  out.assign(size_t(kW) * kH * 4, 0);
  for (int py = 0; py < kH; py++) {
    for (int px = 0; px < kW; px++) {
      const int sx = kLeft + px, sy = kTop + py;
      if (sx >= img.w || sy >= img.h) {
        continue;
      }
      const uint8_t* p = img.at(sx, sy);
      uint8_t* tile = out.data() + (size_t(py / 4) * size_t(kW / 4) + size_t(px / 4)) * 64;
      const int at = ((py & 3) * 4 + (px & 3)) * 2;
      tile[at] = p[3];
      tile[at + 1] = p[0];
      tile[32 + at] = p[1];
      tile[32 + at + 1] = p[2];
    }
  }
}

bool load() {
  const std::string root = rootDir();
  std::vector<uint8_t> bytes;
  if (root.empty() || !rtex::readFile((fs::path(root) / kFile).string(), bytes)) {
    return false;
  }
  int found = 0;
  for (size_t o : rtex::findBntx(bytes.data(), bytes.size())) {
    rtex::Bntx b;
    std::string err;
    if (!rtex::parseBntx(bytes.data() + o, bytes.size() - o, b, err)) {
      continue;
    }
    for (const rtex::Texture& t : b.textures) {
      for (int k = 0; k < 4; k++) {
        if (t.name != "SaveSlot_Base." + std::to_string(k + 1) || !sCards[k].texels.empty()) {
          continue;
        }
        hd::Image img;
        if (t.w == kPicW && t.h == kPicH && rtex::decodeTexture(b, t, img, err)) {
          toRgba8(img, sCards[k].texels);
          GXInitTexObj(&sCards[k].obj, sCards[k].texels.data(), kW, kH, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
          GXInitTexObjLOD(&sCards[k].obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
          found++;
        }
      }
    }
  }
  return found == 4;
}

} // namespace

/* seq_load.c (the file select), each draw: 1 when the remake's slot cards are drawn in place of the game's (Remake
 * menus and windows on, the cards read from the remake folder), so the slot's words and stars go where the remake's
 * layout puts them */
extern "C" int portRemakeSlotsOn(void) {
  if (!portRemakeUiChosen() || portRemakeLookHeld()) {
    return 0;
  }
  if (sGeneration != portRemakeUiGeneration()) {
    sGeneration = portRemakeUiGeneration();
    if (sState == 1) {
      GXInvalidateTexAll();
    }
    sState = 0;
  }
  if (sState == 0) {
    for (Card& c : sCards) {
      c.texels.clear();
    }
    sState = load() ? 1 : -1;
  }
  return sState == 1 ? 1 : 0;
}

/* save file `slot` (0-3)'s card centred at (cx, cy) on the 2D camera (view), k game units a remake pixel, in rgba
 * (the game's slot colour: white chosen, grey not) */
extern "C" void portRemakeSlotDraw(int slot, float cx, float cy, float k, const unsigned char* rgba,
                                   float (*view)[4]) {
  if (sState != 1 || slot < 0 || slot > 3) {
    return;
  }
  // the card's box about the picture's middle (remake units, y up)
  const float x0 = cx + (float(kLeft) - kPicW * 0.5f) * k, x1 = x0 + float(kW) * k;
  const float y0 = cy + (kPicH * 0.5f - float(kTop)) * k, y1 = y0 - float(kH) * k;
  GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
  GXSetZCompLoc(GX_TRUE);
  GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
  GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
  GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, GXColor{0xFF, 0xFF, 0xFF, 0xFF});
  GXSetCullMode(GX_CULL_NONE);
  GXSetNumChans(0);
  GXSetNumTexGens(1);
  GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
  GXLoadTexObj(&sCards[slot].obj, GX_TEXMAP0);
  GXSetNumTevStages(1);
  GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
  GXSetTevKColor(GX_KCOLOR0, GXColor{rgba[0], rgba[1], rgba[2], rgba[3]});
  GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
  GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
  GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
  GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
  GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  GXLoadPosMtxImm(view, GX_PNMTX0);
  GXSetCurrentMtx(GX_PNMTX0);
  GXBegin(GX_QUADS, GX_VTXFMT0, 4);
  GXPosition3f32(x0, y0, 0.0f);
  GXTexCoord2f32(0.0f, 0.0f);
  GXPosition3f32(x1, y0, 0.0f);
  GXTexCoord2f32(1.0f, 0.0f);
  GXPosition3f32(x1, y1, 0.0f);
  GXTexCoord2f32(1.0f, 1.0f);
  GXPosition3f32(x0, y1, 0.0f);
  GXTexCoord2f32(0.0f, 1.0f);
  GXEnd();
}
