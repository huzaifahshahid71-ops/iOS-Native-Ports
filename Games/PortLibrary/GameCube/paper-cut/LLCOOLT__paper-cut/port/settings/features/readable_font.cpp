// Readable text (Accessibility; settings: readable_font): the letters in
// Atkinson Hyperlegible, a typeface made for low-vision readers by the Braille
// Institute (SIL Open Font License: port/assets/fonts/OFL-AtkinsonHyperlegible.txt,
// docs/THIRD_PARTY.md), embedded in the build. No game data: the font file is
// the typeface's own.
//
//   The game's text   The game's font is one glyph sheet (fontmgr.c). Each
//                     letter the typeface has is drawn into that letter's own
//                     cell, 4x finer, served to Aurora with the rest of the
//                     sheet (sharp_text.cpp, which also makes it a distance
//                     field when Sharp text is on), and its width entry (where
//                     it starts in the cell, how wide it is) set to the new
//                     letter's. So every text drawn with the game's font
//                     changes: the messages, the menus, the battle's, and
//                     Paper Cut's own pages in the Start menu. A letter the
//                     typeface lacks keeps the game's: per glyph, so Japanese
//                     keeps its kana and kanji (the Latin letters and digits
//                     change, half and full width), and the game's symbols and
//                     button marks stay as they are.
//   The launcher      Its text (and the settings page's) is in Atkinson
//                     Hyperlegible instead of Fredoka: its fonts are made as
//                     the program starts (launcher_style.cpp asks
//                     portReadableFontAtStart) and again at once when this
//                     changes (portUiFontsFrame).
//
// The letters are sized to the game's capital height (its H) and, where they
// would come out wider than the game's own, narrowed to the same average
// width, so a line still fits its box. A texture pack with its own font keeps
// the pack's letters and the game's widths. Draw-only: no game state.
//
// Remake mode (Remake menus and windows on; remake_ui.cpp portRemakeFontOn) draws the same way with the remake's
// own dialogue font instead (font/YoshiFont_EN.bfotf, the Japanese game's YoshiFont_JP: read from the player's own
// folder, never shipped), so the messages and menus are in the remake's lettering; per glyph as above, so a letter
// it lacks keeps the game's (with it, Japanese also gets the remake's kana, kanji and punctuation). Readable text,
// when on, wins over it.
#include "port/font_pc.h"
#include "port/labs.h"
#include "port/settings.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include <imstb_truetype.h>

extern "C" {
extern const unsigned char portFontReadable[];
extern const unsigned int portFontReadable_size;
extern const unsigned char portFontReadableBold[];
extern const unsigned int portFontReadableBold_size;
}

// remake_ui.cpp: the remake's lettering wanted (Remake menus and windows on); its dialogue font, decoded
bool portRemakeFontOn();
bool portRemakeDialogueFont(bool japanese, std::vector<uint8_t>& otf);

namespace {

#include "sjis_kanji.inc"

int* sOn;

stbtt_fontinfo sInfo;
int sInfoState;  // 0 not tried, 1 ready, -1 the font didn't load
int sInfoSource; // the typeface in sInfo: 1 Atkinson Hyperlegible (readable text), 2 the remake's (remake mode)
// the remake's dialogue font, decoded once (0 not tried, 1 ready, -1 not there)
std::vector<uint8_t> sRemakeOtf;
int sRemakeState;

// a letter of ours in the sheet: its glyph, the character it is, and where it goes
struct Place {
  int glyph;
  int codepoint;
  int cellX, cellY;   // the cell's top left, in sheet texels
  uint8_t kern;       // where the quad starts in the cell
  uint8_t width;      // its width (drawn and advanced)
  float pen;          // the pen's x from the cell's left (texels)
  uint8_t savedKern;  // the game's own entry
  uint8_t savedWidth;
};

struct Plan {
  bool made = false;
  int source = 0; // the typeface it is for (sInfoSource)
  std::vector<Place> places;
  float scale = 0.f;   // the typeface's units to sheet texels
  int baseline = 0;    // from a cell's top, texels
  int clipTop = 0;     // the rows of a cell the quad shows
  int clipBottom = 0;
  int cellW = 0, cellH = 0;
};
Plan sPlan;
bool sApplied; // our widths in the font now

bool japanese() { return std::strncmp(PORT_GAME_ID, "G8MJ", 4) == 0; }

bool fontReady(int source) {
  if (sInfoSource != source) {
    sInfoSource = source;
    sInfoState = 0;
  }
  if (sInfoState == 0) {
    const unsigned char* data = portFontReadableBold;
    if (source == 2) {
      if (sRemakeState == 0) {
        sRemakeState = portRemakeDialogueFont(japanese(), sRemakeOtf) ? 1 : -1;
      }
      data = sRemakeState > 0 ? sRemakeOtf.data() : nullptr;
    }
    const int offset = data != nullptr ? stbtt_GetFontOffsetForIndex(data, 0) : -1;
    sInfoState = offset >= 0 && stbtt_InitFont(&sInfo, data, offset) ? 1 : -1;
    if (sInfoState < 0) {
      SDL_Log("%s: the typeface didn't load", source == 2 ? "remake lettering" : "readable text");
    }
  }
  return sInfoState > 0;
}

// the characters drawn in the typeface: the game's code, the character (Unicode)
std::vector<std::pair<uint32_t, int>> characters(int source) {
  std::vector<std::pair<uint32_t, int>> out;
  // ASCII's letters, digits and punctuation; not the few the game's fonts might use for marks of their own
  // (` ^ | \ { } ~ _ < > @: never in the game's sentences)
  for (uint32_t c = 0x21; c <= 0x7E; c++) {
    if (std::strchr("`^|\\{}~_<>@", static_cast<int>(c)) == nullptr) {
      out.emplace_back(c, static_cast<int>(c));
    }
  }
  if (japanese()) {
    // Shift-JIS's full-width digits and Latin letters
    for (int i = 0; i < 10; i++) {
      out.emplace_back(0x824Fu + i, '0' + i);
    }
    for (int i = 0; i < 26; i++) {
      out.emplace_back(0x8260u + i, 'A' + i);
      out.emplace_back(0x8281u + i, 'a' + i);
    }
    if (source == 2) {
      // the remake's kana (Shift-JIS hiragana 829F-82F1 = U+3041-3093; katakana 8340-8396 = U+30A1-30F6, 837F
      // unused), its kanji (sjis_kanji.inc: JIS X 0208's 6355, made by tools/port/gen_sjis_table.py) and the
      // sentences' punctuation
      static const std::pair<uint32_t, int> kMarks[] = {
          {0x8141, 0x3001}, {0x8142, 0x3002}, {0x8145, 0x30FB}, {0x8148, 0xFF1F}, {0x8149, 0xFF01},
          {0x815B, 0x30FC}, {0x8160, 0xFF5E}, {0x8163, 0x2026}, {0x8169, 0xFF08}, {0x816A, 0xFF09},
          {0x8175, 0x300C}, {0x8176, 0x300D}, {0x8177, 0x300E}, {0x8178, 0x300F}};
      for (const auto& m : kMarks) {
        out.push_back(m);
      }
      for (size_t l = 0; l < sizeof(kSjisKanjiLeads); l++) {
        for (int t = 0; t < 188; t++) {
          if (const int cp = kSjisKanji[l][t]) {
            const uint32_t trail = static_cast<uint32_t>(t < 0x3F ? 0x40 + t : 0x80 + (t - 0x3F));
            out.emplace_back((static_cast<uint32_t>(kSjisKanjiLeads[l]) << 8) | trail, cp);
          }
        }
      }
      for (uint32_t c = 0x829F; c <= 0x82F1; c++) {
        out.emplace_back(c, static_cast<int>(0x3041 + (c - 0x829F)));
      }
      for (uint32_t c = 0x8340; c <= 0x8396; c++) {
        if (c != 0x837F) {
          out.emplace_back(c, static_cast<int>(0x30A1 + (c - 0x8340) - (c > 0x837F ? 1 : 0)));
        }
      }
    }
  } else {
    // Latin-1's letters (the European languages' accents) and Spanish's inverted marks; 0x80-0xA0 left
    // alone (Windows-1252's and the fonts' own there)
    out.emplace_back(0xA1u, 0xA1);
    out.emplace_back(0xBFu, 0xBF);
    for (uint32_t c = 0xC0; c <= 0xFF; c++) {
      if (c != 0xD7 && c != 0xF7) {
        out.emplace_back(c, static_cast<int>(c));
      }
    }
  }
  return out;
}

// the sheet's coverage at texel (x, y), 0-1 (GX I4: 8x8 texel blocks, two texels a byte, high nibble first)
float coverage(const PortFontLayout& l, int x, int y) {
  if (x < 0 || y < 0 || x >= l.sheetWidth || y >= l.sheetHeight) {
    return 0.f;
  }
  const auto* data = static_cast<const uint8_t*>(l.sheet);
  const int block = (y / 8) * (l.sheetWidth / 8) + x / 8;
  const int in = (y % 8) * 8 + x % 8;
  const uint8_t b = data[block * 32 + in / 2];
  return ((in & 1) ? (b & 0xF) : (b >> 4)) / 15.f;
}

void cellOf(const PortFontLayout& l, int glyph, int* x, int* y) {
  const int i = glyph - l.firstGlyph;
  *x = (i % l.perRow) * l.cellWidth;
  *y = ((i / l.perRow) % l.rows) * l.cellHeight;
}

// where the plan's letters go, for the loaded font
void makePlan(int source) {
  sPlan = Plan{};
  sPlan.made = true;
  sPlan.source = source;
  PortFontLayout l{};
  if (!fontReady(source) || !portFontLayout(&l) || l.perRow <= 0 || l.rows <= 0 || l.cellWidth <= 2 ||
      l.sheetWidth % 8 != 0) {
    return;
  }
  sPlan.cellW = l.cellWidth;
  sPlan.cellH = l.cellHeight;
  sPlan.clipTop = std::clamp(l.drawTop, 0, l.cellHeight);
  sPlan.clipBottom = std::clamp(l.drawTop + l.drawHeight, sPlan.clipTop, l.cellHeight);
  // the game's capital height and baseline, from its H (else from the font's ascent)
  int capTop = -1, capBottom = -1;
  const int hGlyph = portFontGlyphOf(japanese() ? 0x8267u : 'H');
  if (hGlyph >= l.firstGlyph && hGlyph <= l.lastGlyph) {
    int cx, cy;
    cellOf(l, hGlyph, &cx, &cy);
    for (int y = sPlan.clipTop; y < sPlan.clipBottom; y++) {
      for (int x = 0; x < l.cellWidth; x++) {
        if (coverage(l, cx + x, cy + y) >= 0.5f) {
          capTop = capTop < 0 ? y : capTop;
          capBottom = y;
          break;
        }
      }
    }
  }
  float capHeight;
  if (capTop >= 0 && capBottom > capTop) {
    sPlan.baseline = capBottom + 1;
    capHeight = static_cast<float>(capBottom + 1 - capTop);
  } else {
    sPlan.baseline = std::min(sPlan.clipTop + l.ascent, sPlan.clipBottom);
    capHeight = l.ascent * 0.7f;
  }
  int x0, y0, x1, y1;
  if (!stbtt_GetCodepointBox(&sInfo, 'H', &x0, &y0, &x1, &y1) || y1 <= 0 || capHeight <= 1.f) {
    return;
  }
  float scale = capHeight / static_cast<float>(y1);
  // no wider on average than the game's own lower case, so a line still fits its box
  {
    float game = 0.f, ours = 0.f;
    int n = 0;
    for (int c = 'a'; c <= 'z'; c++) {
      const int g = portFontGlyphOf(static_cast<uint32_t>(japanese() ? 0x8281 + (c - 'a') : c));
      const uint8_t* w = portFontGlyphWidth(g);
      if (w == nullptr) {
        continue;
      }
      int advance, lsb;
      stbtt_GetCodepointHMetrics(&sInfo, c, &advance, &lsb);
      game += w[1];
      ours += advance * scale;
      n++;
    }
    if (n > 0 && ours > game * 1.04f) {
      scale *= game * 1.04f / ours;
    }
  }
  sPlan.scale = scale;
  std::vector<bool> taken(static_cast<size_t>(l.lastGlyph - l.firstGlyph + 1), false);
  for (const auto& [code, cp] : characters(source)) {
    const int glyph = portFontGlyphOf(code);
    uint8_t* entry = portFontGlyphWidth(glyph);
    if (glyph < l.firstGlyph || glyph > l.lastGlyph || entry == nullptr || stbtt_FindGlyphIndex(&sInfo, cp) == 0) {
      continue; // (the game's letter stays: per glyph)
    }
    if (taken[static_cast<size_t>(glyph - l.firstGlyph)]) {
      continue; // (two codes, one glyph: the first's)
    }
    taken[static_cast<size_t>(glyph - l.firstGlyph)] = true;
    Place p{};
    p.glyph = glyph;
    p.codepoint = cp;
    cellOf(l, glyph, &p.cellX, &p.cellY);
    int advance, lsb;
    stbtt_GetCodepointHMetrics(&sInfo, cp, &advance, &lsb);
    int bx0 = 0, by0 = 0, bx1 = 0, by1 = 0;
    stbtt_GetCodepointBox(&sInfo, cp, &bx0, &by0, &bx1, &by1);
    // ink left of the pen moves the letter right (the quad starts at the pen: nothing is drawn left of it)
    const float shift = std::max(0.f, -bx0 * scale);
    const float right = std::max(advance * scale, bx1 * scale) + shift;
    p.kern = 1; // (a texel of the cell's own margin)
    const int room = l.cellWidth - p.kern;
    p.width = static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(right)), 1, std::min(room, 255)));
    p.pen = p.kern + shift;
    p.savedKern = entry[0];
    p.savedWidth = entry[1];
    sPlan.places.push_back(p);
  }
  SDL_Log("%s: %d letters, %.2f texels to the typeface's capital (the game's %.0f), baseline %d",
          source == 2 ? "remake lettering" : "readable text", static_cast<int>(sPlan.places.size()), y1 * scale, capHeight, sPlan.baseline);
}

} // namespace

bool portReadableFontOn() {
  if (sOn == nullptr) {
    sOn = portSettingsDeclare("readable_font", 0, 0, 1);
  }
  return *sOn != 0 && portLabOn("readable_text");
}

void portReadableFontNewSheet() {
  sPlan = Plan{};
  sApplied = false; // (the old font's widths went with it)
}

// the letters' widths in the font (on) or the game's own back
static void setWidths(bool on) {
  for (const Place& p : sPlan.places) {
    if (uint8_t* entry = portFontGlyphWidth(p.glyph)) {
      entry[0] = on ? p.kern : p.savedKern;
      entry[1] = on ? p.width : p.savedWidth;
    }
  }
  sApplied = on;
}

bool portReadableFontApply(bool on) {
  // the typeface: readable text's when it is on, else the remake's (sharp_text.cpp asks with either on)
  const int source = !on ? 0 : portReadableFontOn() ? 1 : 2;
  if (source != 0 && sPlan.made && sPlan.source != source) {
    if (sApplied) {
      setWidths(false); // (the other typeface's widths out first: the plan is made again over the game's)
    }
    sPlan = Plan{};
  }
  if (source != 0 && !sPlan.made) {
    makePlan(source);
  }
  on = source != 0 && !sPlan.places.empty();
  if (on == sApplied) {
    return on;
  }
  setWidths(on);
  SDL_Log("%s: %s", sPlan.source == 2 ? "remake lettering" : "readable text", on ? "on" : "off (the game's letters)");
  return on;
}

int portReadableFontSource() {
  return sApplied ? sPlan.source : 0;
}

bool portTypefaceWanted() {
  return portReadableFontOn() || portRemakeFontOn();
}

void portReadableFontPaint(std::vector<float>& fine, int W, int H, int scale) {
  if (!sApplied || sPlan.places.empty()) {
    return;
  }
  const float s = sPlan.scale * scale;
  std::vector<unsigned char> bitmap;
  for (const Place& p : sPlan.places) {
    // the cell cleared, then the letter: its pen at the baseline
    const int cx = p.cellX * scale, cy = p.cellY * scale;
    const int cw = sPlan.cellW * scale, ch = sPlan.cellH * scale;
    for (int y = std::max(cy, 0); y < std::min(cy + ch, H); y++) {
      std::fill(fine.begin() + static_cast<size_t>(y) * W + std::max(cx, 0),
                fine.begin() + static_cast<size_t>(y) * W + std::min(cx + cw, W), 0.f);
    }
    int ix0, iy0, ix1, iy1;
    stbtt_GetCodepointBitmapBox(&sInfo, p.codepoint, s, s, &ix0, &iy0, &ix1, &iy1);
    const int bw = ix1 - ix0, bh = iy1 - iy0;
    if (bw <= 0 || bh <= 0) {
      continue;
    }
    bitmap.assign(static_cast<size_t>(bw) * bh, 0);
    stbtt_MakeCodepointBitmap(&sInfo, bitmap.data(), bw, bh, bw, s, s, p.codepoint);
    const int penX = cx + static_cast<int>(std::lround(p.pen * scale));
    const int baseY = cy + sPlan.baseline * scale;
    // only inside what the quad shows: from the kern, its width; the rows the draw keeps
    const int left = cx + p.kern * scale, right = std::min(cx + (p.kern + p.width) * scale, cx + cw);
    const int top = cy + sPlan.clipTop * scale, bottom = cy + sPlan.clipBottom * scale;
    for (int y = 0; y < bh; y++) {
      const int Y = baseY + iy0 + y;
      if (Y < top || Y >= bottom || Y < 0 || Y >= H) {
        continue;
      }
      for (int x = 0; x < bw; x++) {
        const int X = penX + ix0 + x;
        if (X < left || X >= right || X < 0 || X >= W) {
          continue;
        }
        fine[static_cast<size_t>(Y) * W + X] = bitmap[static_cast<size_t>(y) * bw + x] / 255.f;
      }
    }
  }
}

// the launcher's fonts are made once, as the program starts (launcher_style.cpp), before settings.txt is
// read: its line looked at there
extern "C" int portReadableFontAtStart(const char* userPath) {
  if (userPath == nullptr || !portLabOnAtStart("readable_text", userPath)) {
    return 0;
  }
  return portSettingsPeek(userPath, "readable_font", 0) != 0;
}

extern "C" const unsigned char* portReadableFontData(int bold, unsigned int* size) {
  *size = bold ? portFontReadableBold_size : portFontReadable_size;
  return bold ? portFontReadableBold : portFontReadable;
}

namespace {
const bool sAdded = [] {
  portReadableFontOn(); // (declared at start, for the launcher's page)
  portSettingsAddToggle("Accessibility", "Readable text",
                        "Shows the game's messages and menus in Atkinson Hyperlegible, a typeface "
                        "made to be easy to read. Japanese "
                        "keeps its own letters.",
                        0, "readable_font",
                        "dyslexia dyslexic font typeface letters readable legible hyperlegible low vision text");
  return true;
}();
} // namespace
