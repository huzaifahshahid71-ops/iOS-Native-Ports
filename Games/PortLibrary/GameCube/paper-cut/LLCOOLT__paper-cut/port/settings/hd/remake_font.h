// Remake fonts (docs/REMAKE_ICONS.md, "Menus and windows"): a reader for the remake's bitmap fonts (FFNT,
// font/*.bffnt), written from public descriptions of Nintendo's font format only, so Paper Cut can write the game's
// own words (Nice, Danger!, the status bar's digits) in the remake's lettering. Used on the player's device at
// Prepare, from the folder they extracted from their own copy; nothing from a font is shipped or kept but the
// pictures made from it (remake_ui.cpp).
//
// The file: a header, then sections: FINF (the font's sizes, its default glyph and where the others are), TGLP
// (the glyph sheets: cells cellW x cellH in rows, 1 px apart, perRow to a row; on the Switch the sheets are one BNTX
// texture array, a layer per sheet, its image upside down), CWDH (per glyph: left bearing, ink width, advance; a
// chain of ranges), CMAP (character to glyph: a chain of ranges, direct, by table or by a list of pairs) and KRNG
// (kerning: per first character a list of second characters and an amount in pixels).
#pragma once

#include "hd_core.h"

#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace rtex {

struct FontGlyph {
  int8_t left = 0;     // where the ink starts, from the pen
  uint8_t width = 0;   // the ink's width in the cell
  uint8_t advance = 0; // how far the pen moves
};

struct Font {
  int cellW = 0, cellH = 0, baseline = 0, lineFeed = 0, ascent = 0;
  int perRow = 0, rows = 0, sheets = 0;
  int defaultGlyph = 0;
  FontGlyph defaultWidth;
  // two channels per texel, both 0-255: ink (the face, inside the outline; 255 for a font without one) and cover
  // (the whole letter, outline included)
  bool outlined = false;
  std::unordered_map<uint32_t, int> glyphOf;   // character -> glyph
  std::unordered_map<int, FontGlyph> widths;   // glyph -> widths
  std::map<std::pair<uint32_t, uint32_t>, int> kerning;
  // the sheets, decoded when first needed: per sheet, (ink, cover) pairs, sheetW x sheetH, top row first
  int sheetW = 0, sheetH = 0;
  std::vector<std::vector<uint8_t>> decoded;
  // the file (kept: the sheets are decoded from it)
  std::vector<uint8_t> bytes;
  size_t bntxAt = 0;      // the sheets' BNTX in the file
  size_t sheetStride = 0; // bytes from one layer to the next
};

// a font from a .bffnt file's bytes (unpacked); false, with why, if it isn't one this reader knows
bool parseFont(std::vector<uint8_t> bytes, Font& out, std::string& err);
// whether the font has a glyph for the character (not its default)
bool fontHas(const Font& f, uint32_t ch);

// A line of text drawn in the font, one cellH high (the font's own size), as two planes: ink and cover (0-1),
// the pen starting at 0 and kerning applied. False if any character is missing.
struct FontLine {
  int w = 0, h = 0;
  std::vector<float> ink, cover;
};
bool drawLine(Font& f, const std::u32string& text, FontLine& out);
// UTF-8 to code points
std::u32string utf32(const char* s);

// Colours a drawn line into a picture: the face from fill (a picture: sampled across the line's width and down its
// height, a ramp), the outline in edge (a picture sampled the same way), and the letters' thickness (the remake's
// words are solid, extruded: their side seen below them) thick pixels down, in edge darkened. Fill or edge empty:
// fillRgb / edgeRgb instead.
hd::Image colourLine(const FontLine& line, const hd::Image& fill, const uint8_t fillRgb[3], const hd::Image& edge,
                     const uint8_t edgeRgb[3], int thick);

} // namespace rtex
