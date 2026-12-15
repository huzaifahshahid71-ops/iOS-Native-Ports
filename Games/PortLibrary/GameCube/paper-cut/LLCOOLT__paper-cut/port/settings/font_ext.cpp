// Paper Cut's own letters the game's font lacks, in the game's windows (port/include/port/font_ext.h): the
// bundled Noto fonts (port/assets/fonts/*-pc.*, tools/port/subset_fonts.py; SIL OFL, docs/THIRD_PARTY.md)
// drawn into pages of cells shaped as the game's font's, so fontmgr.c draws a letter of theirs as it draws its
// own: the same quad, colour, outline and rainbow.
//
//   Slots     A letter gets a slot the first time a text needs it (portFontExtEncode), and keeps it for the
//             run: a text made with it stays right whatever is made later. Its code in the game's text names
//             the slot (font_ext.h). The US and EU releases have 31 x 148 slots, the JP one 18 x 188.
//   Size      From the game's font: its capital H's height and baseline (as Readable text sizes its letters,
//             readable_font.cpp), the same pixels to the em for every bundled font, a font made smaller where
//             its tallest letters wouldn't fit the rows the quad shows. Letters no wider on average than the
//             game's own lower case. A little bolder than Noto's Medium, as the game's letters are heavy.
//   Pages     I8, 1024x1024, the cells twice the game's texels (crisp when the game's text is drawn large).
//             A page that gets letters is made again as a new copy (a page the GPU may still be reading is
//             never written), the old one freed a few seconds later.
#include "port/font_ext.h"
#include "port/font_pc.h"

#include <dolphin/gx.h>
#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include <imstb_truetype.h>

extern "C" {
extern const unsigned char portFontNoto[];
extern const unsigned int portFontNoto_size;
extern const unsigned char portFontNotoKr[];
extern const unsigned int portFontNotoKr_size;
extern const unsigned char portFontNotoSc[];
extern const unsigned int portFontNotoSc_size;
}

namespace {

constexpr int kFine = 2;     // page texels to the game's font's texel
constexpr int kPage = 1024;  // a page's side, in page texels
constexpr float kBold = 0.6f; // the neighbours' share in the bolder letter (0: Noto's own weight)

bool jp() { return std::strncmp(PORT_GAME_ID, "G8MJ", 4) == 0; }

// --- the codes (font_ext.h) ---

// US and EU: the lead bytes (0x81 left out: msgdrv.c reads 0x8140, 0x8145 and 0x8151 as the full-width space
// and dot) and the trail bytes: letters and Latin-1's upper half, never a mark a text's code reads (< > % { } \)
constexpr int kUsLeads = 31;
int usLead(int i) { return i == 0 ? 0x80 : 0x81 + i; }
int usLeadIndex(unsigned c) { return c == 0x80 ? 0 : (c >= 0x82 && c <= 0x9F ? static_cast<int>(c) - 0x81 : -1); }
constexpr int kUsTrails = 26 + 26 + 96;
int usTrail(int i) { return i < 26 ? 'A' + i : i < 52 ? 'a' + (i - 26) : 0xA0 + (i - 52); }
int usTrailIndex(unsigned c) {
  return c >= 'A' && c <= 'Z' ? static_cast<int>(c - 'A')
       : c >= 'a' && c <= 'z' ? 26 + static_cast<int>(c - 'a')
       : c >= 0xA0 && c <= 0xFF ? 52 + static_cast<int>(c - 0xA0) : -1;
}
// JP: Shift-JIS's lead bytes past JIS X 0208 and its trail bytes (0x40-0x7E, 0x80-0xFC)
constexpr int kJpLeads = 0xFC - 0xEB + 1;
constexpr int kJpTrails = 188;
int jpTrail(int i) { return i < 63 ? 0x40 + i : 0x80 + (i - 63); }
int jpTrailIndex(unsigned c) {
  return c >= 0x40 && c <= 0x7E ? static_cast<int>(c - 0x40) : c >= 0x80 && c <= 0xFC ? 63 + static_cast<int>(c - 0x80) : -1;
}

int slotCapacity() { return jp() ? kJpLeads * kJpTrails : kUsLeads * kUsTrails; }

// --- the bundled fonts ---

struct Face {
  const unsigned char* data;
  stbtt_fontinfo info{};
  bool ok = false;
  float scale = 0.f; // pixels (the game's texels) a font unit, for the loaded game font
};
Face sFaces[3] = {{portFontNoto}, {portFontNotoSc}, {portFontNotoKr}}; // Latin/Cyrillic/Greek, Chinese, Korean
bool sFacesTried;

void loadFaces() {
  if (sFacesTried) {
    return;
  }
  sFacesTried = true;
  for (Face& f : sFaces) {
    const int offset = stbtt_GetFontOffsetForIndex(f.data, 0);
    f.ok = offset >= 0 && stbtt_InitFont(&f.info, f.data, offset) != 0;
    if (!f.ok) {
      SDL_Log("font ext: a bundled font didn't load");
    }
  }
}

bool hangul(unsigned cp) { return (cp >= 0xAC00 && cp <= 0xD7A3) || (cp >= 0x1100 && cp <= 0x11FF) || (cp >= 0x3130 && cp <= 0x318F); }

// the font that draws cp (Hangul from the Korean one, the rest from the Latin, then the Chinese, then the Korean
// one), or -1
int faceOf(unsigned cp) {
  loadFaces();
  static const int kOrder[2][3] = {{0, 1, 2}, {2, 1, 0}};
  for (int k : kOrder[hangul(cp) ? 1 : 0]) {
    if (sFaces[k].ok && stbtt_FindGlyphIndex(&sFaces[k].info, static_cast<int>(cp)) != 0) {
      return k;
    }
  }
  return -1;
}

// --- slots and pages ---

struct Slot {
  unsigned cp = 0;
  int face = -1;
  int width = 0;       // advance (game texels)
  float pen = 0.f;     // the pen's x in the cell (game texels)
  bool drawn = false;  // in its page
};

struct Page {
  std::vector<uint8_t>* texels = nullptr; // GX I8, kPage x kPage
  GXTexObj* obj = nullptr;
};

struct Retired {
  std::vector<uint8_t>* texels;
  uint64_t at;
};

struct Layout {
  bool made = false, ok = false;
  int cellW = 0, cellH = 0; // a slot's cell (game texels): the game's height, square or wider
  int drawTop = 0, drawHeight = 0;
  int baseline = 0;
  int cols = 0, rows = 0;
};

std::mutex sMutex;
std::vector<Slot> sSlots;
std::unordered_map<unsigned, int> sByCp;
std::vector<Page> sPages;
std::vector<Retired> sRetired;
Layout sLayout;
bool sDirty; // slots not drawn yet
std::atomic<int> sCount{0}; // slots made (read without the lock: _ismbblead)

int perPage() { return sLayout.cols * sLayout.rows; }

// the game's sheet's coverage at (x, y), 0-1 (GX I4)
float sheetAt(const PortFontLayout& l, int x, int y) {
  if (x < 0 || y < 0 || x >= l.sheetWidth || y >= l.sheetHeight) {
    return 0.f;
  }
  const auto* data = static_cast<const uint8_t*>(l.sheet);
  const int block = (y / 8) * (l.sheetWidth / 8) + x / 8;
  const int in = (y % 8) * 8 + x % 8;
  const uint8_t b = data[block * 32 + in / 2];
  return ((in & 1) ? (b & 0xF) : (b >> 4)) / 15.f;
}

void slotWidth(Slot& s) {
  const Face& f = sFaces[s.face];
  int advance = 0, lsb = 0, x0 = 0, y0 = 0, x1 = 0, y1 = 0;
  stbtt_GetCodepointHMetrics(&f.info, static_cast<int>(s.cp), &advance, &lsb);
  stbtt_GetCodepointBox(&f.info, static_cast<int>(s.cp), &x0, &y0, &x1, &y1);
  const float shift = std::max(0.f, -x0 * f.scale); // (ink left of the pen: nothing is drawn left of the quad)
  const float right = std::max(advance * f.scale, x1 * f.scale) + shift;
  s.pen = shift;
  s.width = std::clamp(static_cast<int>(std::lround(right)), 1, std::min(sLayout.cellW, 255));
}

// the sizes, for the game's font loaded now (sMutex held)
void makeLayout() {
  sLayout = Layout{};
  sLayout.made = true;
  PortFontLayout l{};
  loadFaces();
  if (!sFaces[0].ok || !portFontLayout(&l) || l.cellHeight <= 4 || l.cellWidth <= 2 || l.sheetWidth % 8 != 0) {
    return;
  }
  sLayout.cellH = l.cellHeight;
  sLayout.cellW = std::max(l.cellWidth, l.cellHeight);
  sLayout.drawTop = std::clamp(l.drawTop, 0, l.cellHeight);
  sLayout.drawHeight = std::clamp(l.drawHeight, 1, l.cellHeight - sLayout.drawTop);
  const int clipBottom = sLayout.drawTop + sLayout.drawHeight;
  // the game's capital height and baseline, from its H (the JP font's full-width one)
  int capTop = -1, capBottom = -1;
  const int h = portFontGlyphOf(jp() ? 0x8267u : 'H');
  if (h >= l.firstGlyph && h <= l.lastGlyph && l.perRow > 0 && l.rows > 0) {
    const int i = h - l.firstGlyph;
    const int cx = (i % l.perRow) * l.cellWidth, cy = ((i / l.perRow) % l.rows) * l.cellHeight;
    for (int y = sLayout.drawTop; y < clipBottom; y++) {
      for (int x = 0; x < l.cellWidth; x++) {
        if (sheetAt(l, cx + x, cy + y) >= 0.5f) {
          capTop = capTop < 0 ? y : capTop;
          capBottom = y;
          break;
        }
      }
    }
  }
  float cap;
  if (capTop >= 0 && capBottom > capTop) {
    sLayout.baseline = capBottom + 1;
    cap = static_cast<float>(capBottom + 1 - capTop);
  } else {
    sLayout.baseline = std::min(sLayout.drawTop + l.ascent, clipBottom);
    cap = l.ascent * 0.7f;
  }
  int bx0, by0, bx1, by1;
  if (!stbtt_GetCodepointBox(&sFaces[0].info, 'H', &bx0, &by0, &bx1, &by1) || by1 <= 0 || cap <= 1.f) {
    return;
  }
  float scale = cap / static_cast<float>(by1);
  // no wider on average than the game's own lower case, so a line still fits its box
  {
    float game = 0.f, ours = 0.f;
    for (int c = 'a'; c <= 'z'; c++) {
      const int g = portFontGlyphOf(static_cast<uint32_t>(jp() ? 0x8281 + (c - 'a') : c));
      const uint8_t* w = portFontGlyphWidth(g);
      if (w == nullptr) {
        continue;
      }
      int advance, lsb;
      stbtt_GetCodepointHMetrics(&sFaces[0].info, c, &advance, &lsb);
      game += w[1];
      ours += advance * scale;
    }
    if (ours > 0.f && ours > game * 1.04f) {
      scale *= game * 1.04f / ours;
    }
  }
  // the same pixels to the em for each font (their letters sized alike), less where its tallest wouldn't fit
  const float em = scale / stbtt_ScaleForMappingEmToPixels(&sFaces[0].info, 1.f); // (its units to the em)
  static const char* const kTall[3] = {"\xC3\x85\xC3\x89\xD0\x99gjy\xD0\x94\xD1\x84", // ÅÉЙgjyДф
                                       "\xE5\x9B\xBD\xE9\xBE\x8D\xE7\x88\xB1",           // 国龍爱
                                       "\xED\x95\x9C\xEB\xB7\x81\xEA\xB8\x80"};          // 한뷁글
  for (int k = 0; k < 3; k++) {
    Face& f = sFaces[k];
    if (!f.ok) {
      continue;
    }
    f.scale = stbtt_ScaleForMappingEmToPixels(&f.info, em);
    int top = 0, bottom = 0; // font units above and below the baseline
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(kTall[k]); *p != '\0';) {
      unsigned cp = *p;
      int len = cp >= 0xE0 ? 3 : cp >= 0xC0 ? 2 : 1;
      cp &= len == 3 ? 0x0F : len == 2 ? 0x1F : 0x7F;
      for (int j = 1; j < len; j++) {
        cp = (cp << 6) | (p[j] & 0x3F);
      }
      p += len;
      int x0, y0, x1, y1;
      if (stbtt_GetCodepointBox(&f.info, static_cast<int>(cp), &x0, &y0, &x1, &y1)) {
        top = std::max(top, y1);
        bottom = std::min(bottom, y0);
      }
    }
    const float roomUp = static_cast<float>(sLayout.baseline - sLayout.drawTop);
    const float roomDown = static_cast<float>(clipBottom - sLayout.baseline);
    if (top > 0 && top * f.scale > roomUp) {
      f.scale = roomUp / top;
    }
    if (bottom < 0 && -bottom * f.scale > roomDown) {
      f.scale = std::min(f.scale, roomDown / -bottom);
    }
  }
  sLayout.cols = kPage / (sLayout.cellW * kFine);
  sLayout.rows = kPage / (sLayout.cellH * kFine);
  if (sLayout.cols <= 0 || sLayout.rows <= 0) {
    return;
  }
  sLayout.ok = true;
  for (Slot& s : sSlots) {
    slotWidth(s);
    s.drawn = false;
  }
  sDirty = !sSlots.empty();
  SDL_Log("font ext: cells %dx%d, baseline %d, %.1f texels to the em, %d to a page", sLayout.cellW, sLayout.cellH,
          sLayout.baseline, em, perPage());
}

bool layoutReady() {
  if (!sLayout.made) {
    makeLayout();
  }
  return sLayout.ok;
}

// I8's tiles: 8x4 texels, 32 bytes, row by row
inline size_t i8At(int x, int y) {
  return (static_cast<size_t>(y / 4) * (kPage / 8) + static_cast<size_t>(x / 8)) * 32 + static_cast<size_t>(y % 4) * 8 +
         static_cast<size_t>(x % 8);
}

void retireOld() {
  const uint64_t now = SDL_GetTicks();
  for (size_t i = 0; i < sRetired.size();) {
    if (now - sRetired[i].at > 3000) {
      delete sRetired[i].texels;
      sRetired.erase(sRetired.begin() + static_cast<ptrdiff_t>(i));
    } else {
      i++;
    }
  }
}

// the slots not drawn yet, into new copies of their pages (sMutex held, the game's thread)
void drawSlots() {
  if (!sDirty || !layoutReady()) {
    return;
  }
  sDirty = false;
  const int per = perPage();
  const int need = (static_cast<int>(sSlots.size()) + per - 1) / per;
  while (static_cast<int>(sPages.size()) < need) {
    sPages.push_back(Page{});
  }
  std::vector<bool> touched(sPages.size(), false);
  std::vector<std::vector<uint8_t>*> fresh(sPages.size(), nullptr);
  const int cw = sLayout.cellW * kFine, ch = sLayout.cellH * kFine;
  std::vector<float> cell(static_cast<size_t>(cw) * ch);
  std::vector<unsigned char> bitmap;
  for (size_t i = 0; i < sSlots.size(); i++) {
    Slot& s = sSlots[i];
    if (s.drawn) {
      continue;
    }
    s.drawn = true;
    const size_t page = i / static_cast<size_t>(per);
    if (fresh[page] == nullptr) {
      fresh[page] = sPages[page].texels != nullptr ? new std::vector<uint8_t>(*sPages[page].texels)
                                                   : new std::vector<uint8_t>(static_cast<size_t>(kPage) * kPage, 0);
      touched[page] = true;
    }
    std::vector<uint8_t>& px = *fresh[page];
    const int in = static_cast<int>(i % static_cast<size_t>(per));
    const int ox = (in % sLayout.cols) * cw, oy = (in / sLayout.cols) * ch;
    std::fill(cell.begin(), cell.end(), 0.f);
    const Face& f = sFaces[s.face];
    const float sc = f.scale * kFine;
    int ix0, iy0, ix1, iy1;
    stbtt_GetCodepointBitmapBox(&f.info, static_cast<int>(s.cp), sc, sc, &ix0, &iy0, &ix1, &iy1);
    const int bw = ix1 - ix0, bh = iy1 - iy0;
    if (bw > 0 && bh > 0) {
      bitmap.assign(static_cast<size_t>(bw) * bh, 0);
      stbtt_MakeCodepointBitmap(&f.info, bitmap.data(), bw, bh, bw, sc, sc, static_cast<int>(s.cp));
      const int penX = static_cast<int>(std::lround(s.pen * kFine));
      const int baseY = sLayout.baseline * kFine;
      // only inside what the quad shows: its width from the cell's left, the rows the draw keeps
      const int right = std::min(s.width * kFine, cw);
      const int top = sLayout.drawTop * kFine, bottom = (sLayout.drawTop + sLayout.drawHeight) * kFine;
      for (int y = 0; y < bh; y++) {
        const int Y = baseY + iy0 + y;
        if (Y < top || Y >= bottom) {
          continue;
        }
        for (int x = 0; x < bw; x++) {
          const int X = penX + ix0 + x;
          if (X >= 0 && X < right) {
            cell[static_cast<size_t>(Y) * cw + X] = bitmap[static_cast<size_t>(y) * bw + x] / 255.f;
          }
        }
      }
    }
    for (int y = 0; y < ch; y++) {
      for (int x = 0; x < cw; x++) {
        const auto at = [&](int xx, int yy) {
          return xx < 0 || yy < 0 || xx >= cw || yy >= ch ? 0.f : cell[static_cast<size_t>(yy) * cw + xx];
        };
        const float c = std::max({at(x, y), kBold * std::max({at(x - 1, y), at(x + 1, y), at(x, y - 1), at(x, y + 1)})});
        px[i8At(ox + x, oy + y)] = static_cast<uint8_t>(std::lround(std::clamp(c, 0.f, 1.f) * 255.f));
      }
    }
  }
  for (size_t k = 0; k < sPages.size(); k++) {
    if (!touched[k]) {
      continue;
    }
    if (sPages[k].texels != nullptr) {
      sRetired.push_back(Retired{sPages[k].texels, SDL_GetTicks()}); // (draws already queued may still read it)
    }
    sPages[k].texels = fresh[k];
    // a new texture object each time: a cached texture is never taken for the new bytes
    sPages[k].obj = new GXTexObj;
    GXInitTexObj(sPages[k].obj, sPages[k].texels->data(), kPage, kPage, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(sPages[k].obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
  }
}

} // namespace

extern "C" int portFontExtLead(unsigned c) {
  c &= 0xFF;
  if (jp()) {
    return c >= 0xEB && c <= 0xFC;
  }
  return sCount.load(std::memory_order_acquire) > 0 && usLeadIndex(c) >= 0;
}

extern "C" int portFontExtSlot(uint32_t code) {
  const unsigned lead = (code >> 8) & 0xFF, trail = code & 0xFF;
  int slot;
  if (jp()) {
    const int t = jpTrailIndex(trail);
    if (lead < 0xEB || lead > 0xFC || t < 0) {
      return -1;
    }
    slot = static_cast<int>(lead - 0xEB) * kJpTrails + t;
  } else {
    const int l = usLeadIndex(lead), t = usTrailIndex(trail);
    if (l < 0 || t < 0) {
      return -1;
    }
    slot = l * kUsTrails + t;
  }
  return slot < sCount.load(std::memory_order_acquire) ? slot : -1;
}

extern "C" unsigned portFontExtCodepoint(int slot) {
  std::lock_guard<std::mutex> lock(sMutex);
  return slot >= 0 && slot < static_cast<int>(sSlots.size()) ? sSlots[static_cast<size_t>(slot)].cp : 0;
}

extern "C" int portFontExtEncode(unsigned cp, char out[2]) {
  if (cp < 0x20 || cp > 0xFFFF) {
    return 0;
  }
  int slot;
  {
    std::lock_guard<std::mutex> lock(sMutex);
    auto it = sByCp.find(cp);
    if (it != sByCp.end()) {
      slot = it->second;
    } else {
      const int face = faceOf(cp);
      if (face < 0 || static_cast<int>(sSlots.size()) >= slotCapacity()) {
        return 0;
      }
      Slot s;
      s.cp = cp;
      s.face = face;
      if (sLayout.ok) {
        slotWidth(s);
      }
      slot = static_cast<int>(sSlots.size());
      sSlots.push_back(s);
      sByCp.emplace(cp, slot);
      sDirty = true;
      sCount.store(static_cast<int>(sSlots.size()), std::memory_order_release);
    }
  }
  if (jp()) {
    out[0] = static_cast<char>(0xEB + slot / kJpTrails);
    out[1] = static_cast<char>(jpTrail(slot % kJpTrails));
  } else {
    out[0] = static_cast<char>(usLead(slot / kUsTrails));
    out[1] = static_cast<char>(usTrail(slot % kUsTrails));
  }
  return 1;
}

extern "C" int portFontExtWidth(int slot) {
  std::lock_guard<std::mutex> lock(sMutex);
  if (slot < 0 || slot >= static_cast<int>(sSlots.size()) || !layoutReady()) {
    return 0;
  }
  return sSlots[static_cast<size_t>(slot)].width;
}

extern "C" int portFontExtBind(int slot, PortFontExtQuad* out) {
  std::lock_guard<std::mutex> lock(sMutex);
  if (slot < 0 || slot >= static_cast<int>(sSlots.size()) || out == nullptr || !layoutReady()) {
    return 0;
  }
  retireOld();
  drawSlots();
  const int per = perPage();
  const Page& page = sPages[static_cast<size_t>(slot / per)];
  if (page.obj == nullptr) {
    return 0;
  }
  GXLoadTexObj(page.obj, GX_TEXMAP0);
  // texture coordinates in the game's font's texels (as its own), to the page's
  f32 m[3][4] = {{static_cast<f32>(kFine) / kPage, 0.f, 0.f, 0.f}, {0.f, static_cast<f32>(kFine) / kPage, 0.f, 0.f},
                 {0.f, 0.f, 1.f, 0.f}};
  GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
  const int in = slot % per;
  out->u0 = (in % sLayout.cols) * sLayout.cellW;
  out->v0 = (in / sLayout.cols) * sLayout.cellH + sLayout.drawTop;
  out->width = sSlots[static_cast<size_t>(slot)].width;
  out->height = sLayout.drawHeight;
  return 1;
}

extern "C" void portFontExtNewFont(void) {
  std::lock_guard<std::mutex> lock(sMutex);
  sLayout = Layout{}; // (made again at the next letter: the slots' widths and cells at the new font's size)
  for (Slot& s : sSlots) {
    s.drawn = false;
  }
  sDirty = !sSlots.empty();
}
