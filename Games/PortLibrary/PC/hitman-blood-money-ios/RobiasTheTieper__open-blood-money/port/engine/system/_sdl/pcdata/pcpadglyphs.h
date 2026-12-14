#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCPADGLYPHS_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCPADGLYPHS_H

// The PS2 pad button glyphs for the PC fonts.
//
// ZGameData::GetIcon turns {cross}, {ZW_SELECT} and the other button tags
// into the private-use characters U+E004 (circle), U+E005 (square), U+E006
// (triangle), U+E007 (cross) and U+E009 (start). Every PS2 font has glyph
// records for them that name one icon texture, a page of the font
// ("..._Dm-Normal-1.ttf-14_1": 16 by 16 texels per button, drawn untinted
// because the records' bIcon is set). The PC fonts have neither the records
// nor the page (docs/development/pc-differences/gui-and-input.md), so a
// prompt draws as a space.
//
// In PC-data mode the texture converter adds an icon texture, drawn here from
// vector shapes in the PS2 icons' style, to every scene's textures, and
// ZTTFONT::GetCharInfo (zttfontoverridesdl.cpp) answers the five characters
// with records that have the PS2 fonts' metrics (16 by 16, 13 above the
// baseline, advance 18) and point at it. U+E008, the PS2's square bullet, is
// not added: GetIcon gives the PC font's U+2022 for {bullet_square} instead.

#include "openblood/engine_types.h"
#include <stddef.h>

struct SGlyph;

enum {
    // Unused in all 68 scene textures of the Steam release (ids go up to
    // 1,366), and below RENDER_MAX_TEXTURES.
    PCPADGLYPH_TEXTURE_ID = 2040
};

// Adds the icon texture to a converted texture buffer (PcConvertTextures).
bool PcPadGlyphsAddTexture(uint8 **ppBuffer, size_t *plSize);

// The icon glyph for uChar, or 0 when it is not one of the five or the port
// is not running from PC data.
const SGlyph *PcPadGlyph(uint32 uChar);

#endif
