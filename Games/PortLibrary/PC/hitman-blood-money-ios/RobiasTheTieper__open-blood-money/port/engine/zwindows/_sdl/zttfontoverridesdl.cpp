// The font's port behaviour: the PC fonts get the PS2's pad button glyphs
// (pcpadglyphs.h).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "engine/zwindows/zttfont.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/pcdata/pcpadglyphs.h"

int SimpleUInt32Compare(const void *elem1, const void *elem2);

// Port copy of ZTTFONT::GetCharInfo (src/engine/zwindows/zttfont.cpp, 0x00211cc4).
const SGlyph *ZTTFONT::GetCharInfo(uint32 uChar) const
{
    const SGlyph *pGlyph = static_cast<const SGlyph *>(bsearch(&uChar, m_pGlyphData, m_pFontData->lNumChars, sizeof(SGlyph), SimpleUInt32Compare));
    if (!pGlyph) {
        // Port: a pad button glyph the PC font lacks comes from the port's
        // icon texture.
        pGlyph = PcPadGlyph(uChar);
        if (pGlyph)
            return pGlyph;
        uChar = ' ';
        pGlyph = static_cast<const SGlyph *>(bsearch(&uChar, m_pGlyphData, m_pFontData->lNumChars, sizeof(SGlyph), SimpleUInt32Compare));
        if (!pGlyph) {
            pGlyph = m_pGlyphData;
        }
    }
    return pGlyph;
}
