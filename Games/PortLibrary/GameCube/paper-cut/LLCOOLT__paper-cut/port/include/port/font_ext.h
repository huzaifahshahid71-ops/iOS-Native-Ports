#ifndef PORT_FONT_EXT_H
#define PORT_FONT_EXT_H
/* Paper Cut's own letters the game's font lacks (port/settings/font_ext.cpp): its menus in Russian, Polish,
 * Korean, Chinese and the rest, drawn in the game's windows (the Start menu's pages, the modes' boxes) with the
 * bundled Noto fonts, sized to the game's letters and drawn by the game's own font code, so their colour, outline,
 * rainbow and fade are the game's.
 *
 * Each such letter is a two-byte code in the game's text, as a Shift-JIS letter is on the JP release:
 *   US and EU releases  a lead byte 0x80 or 0x82-0x9F (their font has no letter there, so the game's own text
 *                       never has one) and a trail byte A-Z, a-z or 0xA0-0xFF; msgdrv.c's _ismbblead takes those
 *                       lead bytes as a pair's once a letter has been made;
 *   JP release          Shift-JIS's lead bytes past JIS X 0208 (0xEB-0xFC, which the game's text never uses)
 *                       and its usual trail bytes.
 * The code names a slot: a letter given out once, kept for the run (the texts made with it stay right), and
 * drawn from pages of its own (fontmgr.c's _JUTFont_DrawPos binds them; JUTFont_CodeToGlyph gives a slot's
 * glyph as PORT_GLYPH_EXT + slot; fontGetWidth its width). Paper Cut's text only: the game's story and
 * dialogue are never drawn with them. Draw-only: no game state, no random numbers of its own. */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Walking the game's text (port/src/common/text_letters_pc.c, every backend): what any code that steps, cuts,
 * wraps or measures part of a text uses, never a Shift-JIS test of its own (that one is JP-only, and cut these
 * letters in half on the US and EU releases). */
/* c starts a two-byte letter: a Shift-JIS one on the JP release, or one of the letters below */
int portTextLead(unsigned c);
/* the bytes of the letter at p: 2 for a whole two-byte one, else 1 (1 at the end too) */
size_t portTextCharLen(const char* p);
/* the letter at p is a Chinese, Japanese or Korean one (a line may break before it; two columns wide) */
int portTextCharWide(const char* p);
/* its columns: 2 for a wide one, else 1 (a Russian or Polish letter is one, as a Latin one) */
size_t portTextCharCols(const char* p);
/* the letter at p may not start a line (Japanese/Chinese kinsoku: ー, small kana, 、。・ and closing marks): a
 * wrapper breaking before it takes the letter before along to the next line */
int portTextNoLineStart(const char* p);
/* the character one of Paper Cut's own letters at p is (its Unicode code point), or 0 (not one) */
unsigned portTextExtCodepoint(const char* p);

/* c (a byte) starts one of these letters' codes (and one has been made: on the US and EU releases the game's
 * text is single bytes until then) */
int portFontExtLead(unsigned c);
/* the slot a two-byte code (lead << 8 | trail) names, or -1 (not one, or none made for it) */
int portFontExtSlot(uint32_t code);
/* the character a slot draws, or 0 */
unsigned portFontExtCodepoint(int slot);
/* a character's code in the game's text (two bytes into out, no terminator): its slot made when it has none;
 * 0 when the bundled fonts lack it or every slot is used */
int portFontExtEncode(unsigned codepoint, char out[2]);
/* a slot's advance, in the game's font's texels (as a WID1 entry's width; 0 before the game's font loads) */
int portFontExtWidth(int slot);

/* the part of a slot's page a glyph's quad shows, in the game's font's texels (as _JUTFont_DrawPos's cell) */
typedef struct PortFontExtQuad {
    int u0, v0;        /* the quad's top left in its page */
    int width, height; /* its width (the advance) and the rows it shows */
} PortFontExtQuad;
/* fontmgr.c, drawing a slot: its page loaded to GX_TEXMAP0 and GX_TEXMTX0 set for it (the caller puts the
 * game's sheet and matrix back); 0 when it can't be drawn (no font loaded yet) */
int portFontExtBind(int slot, PortFontExtQuad* out);
/* fontmgr.c: the game's font (re)loaded: the letters are made again at its size */
void portFontExtNewFont(void);

#ifdef __cplusplus
}
#endif
#endif
