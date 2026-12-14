// Font manager: loads the font file and draws text (strings, messages with tags, centred and rotated
// text, edges, colour effects) glyph by glyph.
#include "manager/fontmgr.h"
#include "version.h"
#include "manager/dvdmgr.h"
#include "driver/camdrv.h"
#include "driver/msgdrv.h"
#include "mario/mariost.h"
#include "memory.h"
#include "system.h"
#include "driver/windowdrv.h"
#include "libc_decls.h"
#ifdef TARGET_PC
#include "port/bedecode.h"
#include "port/font_pc.h"
#include "port/display.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/button_markup.h"
/* Paper Cut's own text names buttons as {A}, {STICK}...: as the game's icons
 * or words, by the controller in use (port/include/port/button_markup.h) */
#define PORT_BUTTONS(msg) ((msg) = (const void*)portFontNoteText(portButtonsGame((const char*)(msg))))
/* and drawn with the game's random numbers put back after (the font takes two a letter): what an
 * icon shows differs from player to player, so such a text must not move the numbers online; nor
 * may any other text of Paper Cut's (PORT_TEXT_DRAW, below) */
#define PORT_BUTTONS_DRAW(msg)                                                                                         \
    const char* const portRaw = (const char*)(msg);                                                                    \
    int portKeep;                                                                                                      \
    PORT_BUTTONS(msg);                                                                                                 \
    portKeep = (const char*)(msg) != portRaw || portTextIsOwn(portRaw);                                                \
    if (portKeep) {                                                                                                    \
        portTextBegin();                                                                                               \
    }
#define PORT_BUTTONS_DONE()                                                                                            \
    if (portKeep) {                                                                                                    \
        portTextEnd();                                                                                                 \
    }
#endif
/* Paper Cut's own text (port/include/port/port_text.h: a pc_* message, portTrGame's, a copy of
 * one) drawn with the game's random numbers put back after; the game's own takes them as ever */
#include "port/port_text.h"
#define PORT_TEXT_DRAW(msg)                                                                                            \
    const int portOwn = portTextIsOwn(portFontNoteText((const char*)(msg)));                                           \
    if (portOwn) {                                                                                                     \
        portTextBegin();                                                                                               \
    }
#define PORT_TEXT_DONE()                                                                                               \
    if (portOwn) {                                                                                                     \
        portTextEnd();                                                                                                 \
    }
/* PC port: Shift-JIS text is a byte stream; read a double-byte code big-endian. */
#define SJIS_CODE(p) portBE16(p)
#else
#define SJIS_CODE(p) (*(const u16*)(p))
#endif
#ifndef PORT_TEXT_DRAW
#define PORT_TEXT_DRAW(msg) ((void)0)
#define PORT_TEXT_DONE() ((void)0)
#endif
#ifndef PORT_BUTTONS
#define PORT_BUTTONS(msg) ((void)0)
#define PORT_BUTTONS_DRAW(msg) PORT_TEXT_DRAW(msg)
#define PORT_BUTTONS_DONE() PORT_TEXT_DONE()
#endif

typedef struct FontWidthEntry {
    u8 kerning; // 0x0
    u8 width;   // 0x1
} FontWidthEntry;

typedef struct FontWidthBlock {
    u32 magic;                // 0x0, "WID1"
    u32 size;                 // 0x4
    u16 firstcode;            // 0x8
    u16 lastcode;             // 0xA
    FontWidthEntry entries[]; // 0xC
} FontWidthBlock;

//.sdata
GXColor fontColTbl[3] = {
    {0x1E, 0x14, 0x14, 0xFF},
    {0xDC, 0xDC, 0xDC, 0xFF},
    {0xB4, 0x78, 0x14, 0xFF}
};
#if VERSION >= VERSION_US
s32 charspace[7] = {4, 2, 2, 2, 2, 2, 2};
const char* fontname[7] = {"papermarioset_JPN", "papermarioset_US", "papermarioset_EU", "papermarioset_EU",
    "papermarioset_EU", "papermarioset_EU", "papermarioset_US"};
#else
s32 charspace[2] = {4, 2};
const char* fontname[2] = {"papermarioset_JPN", "popjoyB22"};
#endif

// The demo draws message icons with display flag 4 (retail 0x10) and keeps the fonts under font/
#if VERSION <= VERSION_DEMO_JP
#define FONT_ICON_FLAGS 4
#define FONT_DIR "font"
#else
#define FONT_ICON_FLAGS 0x10
#define FONT_DIR "f"
#endif

//.sbss
Vec fontScale;
GXColor fontColor;
u8 fontAlpha;
BOOL fontEdge;
BinaryFontInfo* pfi; // pointer to font info
BinaryFontGlyph* blockGlyph;
GXTexObj fgTexObj;
BinaryFontHeader* pfh; // pointer to font header

#ifdef TARGET_PC
static BOOL fontNoGlyphQuiet; /* JUTFont_CodeToGlyph: a missing glyph not reported (the game's own set-up) */
static BOOL fontGlyphFound;   /* JUTFont_CodeToGlyph: its last code had a glyph of its own (portFontGlyphOf) */

/* Portuguese's ã õ Ã Õ (Paper Cut's menus in Português do Brasil, a player's text pack): the US and EU fonts have no
 * glyph for them, but have Spanish's ñ and Ñ. Each is made at run time from the loaded font's own letters, by
 * recipe: its base letter, then the tilde of ñ (Ñ for the capitals), the part of ñ's cell that n's lacks, moved as
 * the base letter's ink sits from n's (portTildeMake). Drawn as two quads of the sheet (portTildeDraw); nothing is
 * stored but where the parts are. A virtual glyph each (PORT_GLYPH_TILDE + k): measured as its base letter, drawn
 * as the two; the font without the recipe's letters gives the base letter alone. */
#define PORT_GLYPH_TILDE 0xFE00u
#define PORT_TILDE_COUNT 4
typedef struct PortTildeLetter {
    u8 code, base, src, srcBase; /* the letter, its base, the accent's letter and that one's base (Latin-1) */
    BOOL made;                   /* the recipe worked for the loaded font */
    u16 baseGlyph, srcGlyph;
    u8 x0, x1, y0, y1;           /* the tilde in srcGlyph's cell, in texels (x1, y1 just past it) */
    s8 dx, dy;                   /* where it goes in the base letter's cell */
} PortTildeLetter;
static PortTildeLetter portTilde[PORT_TILDE_COUNT] = {
    {0xE3, 'a', 0xF1, 'n'}, {0xF5, 'o', 0xF1, 'n'}, {0xC3, 'A', 0xD1, 'N'}, {0xD5, 'O', 0xD1, 'N'}};
static BOOL portTildeReady; /* JUTFont_CodeToGlyph gives them (off while they're made) */

static inline BOOL portTildeGlyph(u32 glyph) {
    return glyph >= PORT_GLYPH_TILDE && glyph < PORT_GLYPH_TILDE + PORT_TILDE_COUNT;
}
static void portTildeMake(void);
static void portTildeDraw(const PortTildeLetter* t, s16 x, s16 y);

/* Paper Cut's own letters the font lacks (port/include/port/font_ext.h: its menus in Russian, Korean, Chinese...):
 * a two-byte code in the text, a virtual glyph each (PORT_GLYPH_EXT + its slot), measured by its own width and
 * drawn from the bundled font's pages by the same quad as the font's own (portExtDraw) */
#define PORT_GLYPH_EXT 0xE000u
#define PORT_EXT_COUNT 0x1E00u /* (up to PORT_GLYPH_TILDE) */
/* a lone lead byte of theirs (a text cut after it: a window showing its letters one by one, a buffer's end): no
 * slot, so nothing drawn and no width, never the font's replacement */
#define PORT_GLYPH_EXT_NONE (PORT_GLYPH_EXT + PORT_EXT_COUNT - 1u)
static inline BOOL portExtGlyph(u32 glyph) {
    return glyph >= PORT_GLYPH_EXT && glyph < PORT_GLYPH_EXT + PORT_EXT_COUNT;
}
#ifdef TTYD_BACKEND_AURORA
#include "port/font_ext.h"
static void portExtDraw(u16 code, s16 x, s16 y);
#else
static inline int portFontExtSlot(u32 code) {
    (void)code;
    return -1;
}
static inline int portFontExtWidth(int slot) {
    (void)slot;
    return 0;
}
static inline int portFontExtLead(unsigned c) {
    (void)c;
    return 0;
}
/* (font_ext.h's walking rule, port/src/common/text_letters_pc.c: every backend has it) */
size_t portTextCharLen(const char* p);
#endif
/* PC port: a two-byte letter's lead byte with its trail after it, by the one rule every walker of the game's text
 * uses (font_ext.h portTextCharLen: a Shift-JIS letter on the JP release, one of Paper Cut's own letters on any);
 * a text cut short after a lead byte is read as one byte, never past its end */
#define FONT_LEAD(p) (portTextCharLen((const char*)(p)) == 2)
#else
#define FONT_LEAD(p) _ismbblead(*(const s8*)(p))
#endif

// local prototypes
void JUTFont_DrawStart(GXColor color);
static void _JUTFont_DrawPos(u16 code, s16 x, s16 y);
u16 JUTFont_CodeToGlyph(u32 code);
#if VERSION >= VERSION_US
void FontDrawStringVecPitch(Vec pos, f32 pitch, const s8* msg);
#endif

/**
 * The glyph of a single-byte character.
 * JP sign-extends the byte, so codes 0x80-0xFF look up 0xFF80-0xFFFF;
 * US zero-extends it (the European fonts use those codes for accented letters).
 */
static inline u16 fontByteGlyph(s8 c) {
#if VERSION >= VERSION_US
    return JUTFont_CodeToGlyph((u8)c);
#else
    return JUTFont_CodeToGlyph(c);
#endif
}

/**
 * The width entry (kerning and advance width in pixels) of a glyph, from the font's WID1 block that covers it;
 * NULL if no block does (callers do not check).
 */
static inline FontWidthEntry* fontGetWidth(u16 code) {
    FontWidthBlock* block = (FontWidthBlock*)&pfh[1];
    u32 i;

#ifdef TARGET_PC
    if (pfh == NULL) { /* (before the logos load the font: every glyph is 0 wide; see JUTFont_CodeToGlyph) */
        static FontWidthEntry sNoFont;
        sNoFont.kerning = 0;
        sNoFont.width = 0;
        return &sNoFont;
    }
    if (portTildeGlyph(code)) {
        code = portTilde[code - PORT_GLYPH_TILDE].baseGlyph; /* (measured as its base letter) */
    }
    if (portExtGlyph(code)) { /* (a bundled font's letter: its own width; read at once by every caller) */
        static FontWidthEntry sExt;
        sExt.kerning = 0;
        sExt.width = (u8)portFontExtWidth((int)(code - PORT_GLYPH_EXT));
        return &sExt;
    }
#endif
    for (i = 0; i < pfh->blockcount; i++) {
        switch (block->magic) {
            case 'WID1':
                if (code >= block->firstcode && code <= block->lastcode) {
                    return &block->entries[code - block->firstcode];
                }
                break;
        }
        block = (FontWidthBlock*)((u8*)block + block->size);
    }
    return NULL;
}

/**
 * Draws one glyph at the current position matrix origin;
 * with FontDrawEdge on, first draws it four times in the outline colour (fontColTbl[0]) offset 2 px left, right,
 * down and up, then restores the colour.
 */
static inline void fontDrawCodeEdge(u16 code) {
    if (fontEdge) {
        GXColor save = fontColor;
        FontDrawColorIDX(0);
        _JUTFont_DrawPos(code, -2, 0);
        _JUTFont_DrawPos(code, 2, 0);
        _JUTFont_DrawPos(code, 0, -2);
        _JUTFont_DrawPos(code, 0, 2);
        FontDrawColor(save);
    }
    _JUTFont_DrawPos(code, 0, 0);
}

/**
 * Font manager start-up, called once from the boot code in mariost.c.
 * Empty: the font is loaded later by fontmgrTexSetup.
 */
void fontmgrInit(void) {
    ; // stubbed in retail
}

/**
 * Loads the font for the current language (US and PAL by gp->language, the US demo the US font,
 * JP and the JP demo the Japanese one). Called from the logo sequence; does nothing once a font is loaded.
 */
void fontmgrTexSetup(void) {
#if VERSION >= VERSION_US
    JUTFontSetup(gp->language);
#elif VERSION == VERSION_DEMO_US
    JUTFontSetup(1);
#else
    JUTFontSetup(0);
#endif
}

/** Starts a block of text drawing at full opacity; see FontDrawStart_alpha. */
void FontDrawStart(void) {
    FontDrawStart_alpha(0xFF);
}

/**
 * Starts a block of text drawing: resets the colour to the default dark text colour,
 * the scale to 1 and the outline off, remembers alpha (0-255) as the multiplier for every later colour,
 * and sets up GX for glyphs.
 */
void FontDrawStart_alpha(u8 alpha) {
    GXColor start;

    fontColor = start = fontColTbl[0];
    fontAlpha = alpha;
    start.a = (start.a * alpha) / 255;
    fontScale = (Vec){1.0f, 1.0f, 1.0f};
    fontEdge = FALSE;
    JUTFont_DrawStart(start);
}

/** Turns on the outline: following glyphs get a 2 px border in fontColTbl[0] drawn under them. */
void FontDrawEdge(void) {
    fontEdge = TRUE;
}

/** Turns the glyph outline back off. */
void FontDrawEdgeOff(void) {
    fontEdge = FALSE;
}

/**
 * Adds a second TEV stage that multiplies the text by the vertex colour,
 * which _JUTFont_DrawPos always sets to a hue cycling with x and time;
 * msgdrv uses it for rainbow-coloured message glyphs.
 */
void FontDrawRainbowColor(void) {
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
}

/** Drops back to the single TEV stage, ending FontDrawRainbowColor. */
void FontDrawRainbowColorOff(void) {
    GXSetNumTevStages(1);
}

/**
 * Adds a second TEV stage that multiplies the glyph alpha by a tiling noise texture (window texture 50);
 * msgdrv uses it for the <noise> message tag, which makes the text look grainy.
 */
void FontDrawNoise(void) {
    Mtx mtx;

    GXSetNumTexGens(2);
    GXSetNumTevStages(2);
    GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_1);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_TEXA, GX_CA_ZERO);
    GXLoadTexObj(&wakuTexObj[50], GX_TEXMAP2);
    PSMTXScale(mtx, 0.015625f, 0.015625f, 1.0f);
    GXLoadTexMtxImm(mtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
}

/** Ends FontDrawNoise: back to one texture coordinate and one TEV stage. */
void FontDrawNoiseOff(void) {
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
}

/** Sets the text colour from fontColTbl: 0 dark default (also the outline colour), 1 near white, 2 orange. */
void FontDrawColorIDX(s32 idx) {
    FontDrawColor(fontColTbl[idx]);
}

/** Sets the text colour; its alpha is scaled by the alpha given to FontDrawStart_alpha before it is loaded. */
void FontDrawColor(GXColor color) {
    fontColor = color;
    color.a = (color.a * fontAlpha) / 255;
    GXSetTevColor(GX_TEVREG0, color);
}

/** Reloads the current text colour into TEV register 0 (msgdrv calls it after other drawing changed the register). */
void FontDrawColor_(void) {
    FontDrawColor(fontColor);
}

/** The current text colour as last set, before the alpha scaling. */
GXColor FontGetDrawColor(void) {
    return fontColor;
}

/** Sets a uniform text scale for the following FontDrawCode/FontDrawString* calls (reset to 1 by FontDrawStart). */
void FontDrawScale(f32 scale) {
    fontScale.x = scale;
    fontScale.y = scale;
    fontScale.z = scale;
}

/** Sets a per-axis text scale; see FontDrawScale. */
void FontDrawScaleVec(Vec scale) {
    fontScale = scale;
}

/**
 * Draws one glyph (an index from JUTFont_CodeToGlyph) at x, y with the current scale and outline;
 * msgdrv draws message windows glyph by glyph through this.
 */
void FontDrawCode(f32 x, f32 y, u16 code) {
    Mtx mtx;

    PSMTXScale(mtx, fontScale.x, fontScale.y, fontScale.z);
    PSMTXTransApply(mtx, mtx, x, y, 0.0f);
    PSMTXConcat(camGetCurPtr()->view, mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    fontDrawCodeEdge(code);
}

/**
 * Draws one glyph through the given model matrix (changed in place: the camera view is multiplied in);
 * msgdrv uses it for rotated or scaled message glyphs.
 */
void FontDrawCodeMtx(Mtx mtx, u16 code) {
    PSMTXConcat(camGetCurPtr()->view, mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    fontDrawCodeEdge(code);
}

#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
/* (as FontDrawMessage's, below) */
extern void iconGetWidthHight(u16* width, u16* height, u16 id);
extern void iconDispGxAlpha(Vec* position, s16 flags, u16 iconId, u8 alpha, f32 scale);

/* Paper Cut's button icons in a string FontDrawString draws (port/include/port/button_markup.h): the
 * <icon> tag at msg drawn as FontDrawMessage draws one, at x (moved past it) on the line at y, through
 * the scale; past it returned, or NULL when msg is not at one */
static const s8* portFontStringIcon(const s8* msg, f32* x, f32 y) {
    char tag[0x80];
    char value[0x80];
    char name[0x20];
    s32 id = 0, d1 = 0, d2 = 0, d3 = 0;
    f32 s = 1.0f;
    u16 w, h;
    Vec pos, keepScale;
    GXColor keepColor;
    BOOL keepEdge;
    const s8* end;

    if (strncmp((const char*)msg, "<icon ", 6) != 0) {
        return NULL;
    }
    end = (const s8*)msgGetCommand((char*)(msg + 1), tag, value);
    if (value[0] >= '0' && value[0] <= '9') {
        sscanf(value, "%d%f%d%d%d", &id, &s, &d1, &d2, &d3);
    } else {
        sscanf(value, "%31s%f%d%d%d", name, &s, &d1, &d2, &d3);
        id = msgIconStr2ID(name);
        if (id < 0) {
            id = 0;
        }
    }
    iconGetWidthHight(&w, &h, id);
    pos.x = *x + fontScale.x * (d1 + 0.5f * w * s);
    pos.y = y + fontScale.y * (d2 - h * s);
    pos.z = 0.0f;
    keepScale = fontScale;
    keepColor = fontColor;
    keepEdge = fontEdge;
    /* its size: with the text's scale told (portButtonsGameTextScale: the tag's numbers are then for an icon s
       big whatever that scale, as FontDrawMessage draws one), s, narrowed with a line narrowed to fit; else
       through the scale. (It was through the scale always: a told 0.6 drew a key's picture 0.6 as big again,
       too small to read.) */
    {
        const f32 told = portButtonsGameTextScaleNow();
        iconDispGxAlpha(&pos, FONT_ICON_FLAGS, id, fontAlpha, told > 0.0f ? s * fontScale.x / told : s * fontScale.x);
    }
    FontDrawStart_alpha(fontAlpha); /* the font's GX state again */
    fontScale = keepScale;
    fontEdge = keepEdge;
    FontDrawColor(keepColor);
    *x += fontScale.x * (w * s + d3);
    return end;
}
#define PORT_STRING_ICON(msg, x, y)                                                                                    \
    if (*(msg) == '<') {                                                                                               \
        const s8* past = portFontStringIcon((msg), &(x), (y));                                                         \
        if (past != NULL) {                                                                                            \
            (msg) = past;                                                                                              \
            continue;                                                                                                  \
        }                                                                                                              \
    }
#else
#define PORT_STRING_ICON(msg, x, y)
#endif

/**
 * JP and demo body of FontDrawString: draws a plain string (no tags, no line breaks) left to right from pos with
 * the current scale and outline, Shift-JIS pairs as one glyph.
 */
static inline void FontDrawStringVec(Vec pos, const s8* str) {
    CameraEntry* camera;
    Mtx trans, scale;
    u8 width;
    const s8* msg;
    u16 code;
    f32 x;

    msg = str;
    PORT_BUTTONS_DRAW(msg);
    camera = camGetCurPtr();
    x = pos.x;
    PSMTXScale(scale, fontScale.x, fontScale.y, fontScale.z);
    while (*msg) {
        PORT_STRING_ICON(msg, x, pos.y)
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
            code = fontByteGlyph(*msg++);
        }
        width = fontGetWidth(code)->width;
        PSMTXTransApply(scale, trans, x, pos.y, pos.z);
        PSMTXConcat(camera->view, trans, trans);
        GXLoadPosMtxImm(trans, 0);
        fontDrawCodeEdge(code);
        x += fontScale.x * (width + charspace[gp->language]);
    }
    PORT_BUTTONS_DONE();
}

/**
 * Draws a single-line string at x, y with proportional spacing;
 * message tags are drawn as text in JP and the demos and skipped in the US and PAL releases.
 */
void FontDrawString(f32 x, f32 y, const char* msg) {
#if VERSION >= VERSION_US
    // US: FontDrawString and FontDrawStringPitch are wrappers over FontDrawStringVecPitch
    FontDrawStringVecPitch((Vec){x, y, 0.0f}, -1.0f, (const s8*)msg);
#else
    FontDrawStringVec((Vec){x, y, 0.0f}, (const s8*)msg);
#endif
}

/**
 * JP and demo: FontDrawStringPitch's copy of FontDrawStringVecPitch.
 * It walks the string through a local copy (msg = str);
 * calling FontDrawStringVecPitch itself, or giving it the same copy, changes the registers.
 */
static inline void fontDrawStringVecPitch(Vec pos, f32 pitch, const s8* str) {
    CameraEntry* camera;
    Mtx trans, scale;
    u8 width;
    const s8* msg;
    u16 code;
    f32 x;

    msg = str;
    PORT_TEXT_DRAW(msg);
    camera = camGetCurPtr();
    x = pos.x;
    PSMTXScale(scale, fontScale.x, fontScale.y, fontScale.z);
    while (*msg) {
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
            code = fontByteGlyph(*msg++);
        }
        width = fontGetWidth(code)->width;
        PSMTXTransApply(scale, trans, pitch < 0.0f ? x : x + fontScale.x * ((pitch - width) * 0.5f), pos.y, pos.z);
        PSMTXConcat(camera->view, trans, trans);
        GXLoadPosMtxImm(trans, 0);
        fontDrawCodeEdge(code);
        if (pitch < 0.0f) {
            x += fontScale.x * (width + charspace[gp->language]);
        } else {
            x += pitch * fontScale.x;
        }
    }
    PORT_TEXT_DONE();
}

/**
 * Draws a single-line string at x, y with every glyph centred in a fixed cell pitch pixels wide (monospaced,
 * e.g. for numbers); a negative pitch means proportional spacing like FontDrawString.
 */
void FontDrawStringPitch(f32 x, f32 y, f32 pitch, const char* msg) {
#if VERSION >= VERSION_US
    FontDrawStringVecPitch((Vec){x, y, 0.0f}, pitch, (const s8*)msg);
#else
    fontDrawStringVecPitch((Vec){x, y, 0.0f}, pitch, (const s8*)msg);
#endif
}

#if VERSION >= VERSION_US
// FAKE: auto_inline off keeps the wrappers from inlining FontDrawStringVecPitch (the US wrappers call it)
#pragma auto_inline off
#endif
/**
 * Draws a single-line string from pos, fixed pitch or (pitch < 0) proportional;
 * the shared body of FontDrawString and FontDrawStringPitch in the US and PAL releases,
 * where it also skips <tag>s.
 */
void FontDrawStringVecPitch(Vec pos, f32 pitch, const s8* msg) {
    CameraEntry* camera;
    Mtx trans, scale;
#if VERSION >= VERSION_US
    char cmd[128];
    char arg[128];
#endif
    u8 width;
    u16 code;
    f32 x;
#if VERSION >= VERSION_US
    s8 c;
#endif

    PORT_BUTTONS_DRAW(msg);
    camera = camGetCurPtr();
    x = pos.x;
    PSMTXScale(scale, fontScale.x, fontScale.y, fontScale.z);
    while (*msg) {
#if VERSION >= VERSION_US
        code = 0xFFFF;
#endif
        PORT_STRING_ICON(msg, x, pos.y)
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
#if VERSION >= VERSION_US
            // US: skips <command> tags instead of drawing them
            switch (c = *msg) {
                case '<':
                    msg = (const s8*)msgGetCommand((char*)(msg + 1), cmd, arg);
                    break;
                default:
                    msg++;
                    code = JUTFont_CodeToGlyph((u8)c);
                    break;
            }
#else
            code = fontByteGlyph(*msg++);
#endif
        }
#if VERSION >= VERSION_US
        if (code == 0xFFFF) {
            continue;
        }
#endif
        width = fontGetWidth(code)->width;
        PSMTXTransApply(scale, trans, pitch < 0.0f ? x : x + fontScale.x * ((pitch - width) * 0.5f), pos.y, pos.z);
        PSMTXConcat(camera->view, trans, trans);
        GXLoadPosMtxImm(trans, 0);
        fontDrawCodeEdge(code);
        if (pitch < 0.0f) {
            x += fontScale.x * (width + charspace[gp->language]);
        } else {
            x += pitch * fontScale.x;
        }
    }
    PORT_BUTTONS_DONE();
}
#if VERSION >= VERSION_US
#pragma auto_inline reset
#endif
/** The left/right pair of a glyph's four outline copies, 2 px either side of an integer x, y. */
static inline void fontDrawPairXI(u16 code, s16 x, s16 y) {
    s16 iy = y;
    s16 ix = x;
    _JUTFont_DrawPos(code, ix - 2, (s16)iy);
    _JUTFont_DrawPos(code, ix + 2, (s16)iy);
}

/** The down/up pair of outline copies for an integer position; see fontDrawPairXI. */
static inline void fontDrawPairYI(u16 code, s16 x, s16 y) {
    s16 iy = y;
    s16 ix = x;
    _JUTFont_DrawPos(code, ix, iy - 2);
    _JUTFont_DrawPos(code, ix, iy + 2);
}

/** The left/right pair of outline copies for a float position (truncated to pixels). */
static inline void fontDrawPairX(u16 code, f32 x, f32 y) {
    s16 ix = x;
    s16 iy = y;
    _JUTFont_DrawPos(code, ix - 2, (s16)iy);
    _JUTFont_DrawPos(code, ix + 2, (s16)iy);
}

/** The down/up pair of outline copies for a float position (truncated to pixels). */
static inline void fontDrawPairY(u16 code, f32 x, f32 y) {
    s16 ix = x;
    s16 iy = y;
    _JUTFont_DrawPos(code, (s16)ix, iy - 2);
    _JUTFont_DrawPos(code, (s16)ix, iy + 2);
}

/** Draws one glyph at x, y in the already-loaded matrix, with the outline first when FontDrawEdge is on. */
static inline void fontDrawCodeEdgeXY(u16 code, f32 x, f32 y) {
    if (fontEdge) {
        GXColor save = fontColor;
        FontDrawColorIDX(0);
        fontDrawPairX(code, x, y);
        fontDrawPairY(code, x, y);
        FontDrawColor(save);
    }
    _JUTFont_DrawPos(code, x, y);
}

/**
 * Draws a multi-line string through a model matrix, line height 28; <tags> are skipped, not interpreted.
 * Used for the speech-bubble effects, battle menu text, telops and block messages.
 */
void FontDrawStringMtx(Mtx mtx, const char* msg) {
    CameraEntry* camera;
    Mtx m;
    s8 tag[0x80];
    s8 value[0x80];
    u16 code;
    f32 x, y;

    PORT_TEXT_DRAW(msg);
    camera = camGetCurPtr();
    x = 0.0f;
    y = x;
    PSMTXConcat(camera->view, mtx, m);
    GXLoadPosMtxImm(m, 0);
    while (*(const s8*)msg) {
        code = 0xFFFF;
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
            switch (*(const s8*)msg) {
                case '\n':
                    msg++;
                    x = 0.0f;
                    y -= 28.0f;
                    break;
                case '<':
                    msg = msgGetCommand((char*)(msg + 1), (char*)tag, (char*)value);
                    // BUG: '/r' is a multi-character constant (0x2F72), so the closing ruby tag test is always false
                    if (tag[0] == 'R' || (tag[0] == '/' && tag[0] == (u32)'/r')) {
                        break;
                    }
                    if (*(const s8*)msg == '\n') {
                        msg++;
                    }
                    break;
                default:
                    code = fontByteGlyph(*msg++);
                    break;
            }
        }
        if (code != 0xFFFF) {
            fontDrawCodeEdgeXY(code, x, y);
            x += fontGetWidth(code)->width + charspace[gp->language];
        }
    }
    PORT_TEXT_DONE();
}

/** Draws one glyph at x on the baseline (y = 0), outline first when FontDrawEdge is on. Not called anywhere. */
static inline void fontDrawCodeEdgeX(u16 code, f32 x) {
    if (fontEdge) {
        GXColor save = fontColor;
        FontDrawColorIDX(0);
        _JUTFont_DrawPos(code, (s16)x - 2, 0);
        _JUTFont_DrawPos(code, (s16)x + 2, 0);
        _JUTFont_DrawPos(code, x, -2);
        _JUTFont_DrawPos(code, x, 2);
        FontDrawColor(save);
    }
    _JUTFont_DrawPos(code, x, 0);
}

/**
 * Draws one line of text centred on the matrix origin (half of FontGetMessageWidthLine to the left);
 * the battle menu uses it for names.
 */
void FontDrawStringCenterMtx(Mtx mtx, const s8* msg) {
    f32 x;
    u16 code;
    CameraEntry* camera;
    Mtx m;

    PORT_TEXT_DRAW(msg);
    camera = camGetCurPtr();
    x = -(f32)FontGetMessageWidthLine((const char*)msg, NULL) * 0.5f;
    PSMTXConcat(camera->view, mtx, m);
    GXLoadPosMtxImm(m, 0);
    while (*msg) {
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
            code = fontByteGlyph(*msg++);
        }
        fontDrawCodeEdgeXY(code, x, 0.0f);
        x += fontGetWidth(code)->width + charspace[gp->language];
    }
    PORT_TEXT_DONE();
}

/** A glyph's advance width in pixels from the WID1 block. */
inline u8 fontGetGlyphWidth(u16 code) {
    return fontGetWidth(code)->width;
}
#ifdef TARGET_PC
extern __typeof__(fontGetGlyphWidth) fontGetGlyphWidth; /* C99: emit an external definition of the inline above */
#endif

/**
 * Draws a single-line string with every glyph jittered 0-2 px at random each frame (shaking text);
 * npcdrv uses it for the first-strike bubble text.
 */
void FontDrawStringShake(f32 x, f32 y, const char* msg) {
    CameraEntry* camera;
    Mtx trans, scale;
    u8 width;
    u16 code;
    f32 sx, sy;

#if VERSION >= VERSION_US
    // FAKE: dead guard (folded after register allocation, emits no code). It only creates the -1.0f
    // .sdata2 literal at this point, which puts it before the 28.0f of FontDrawStringMtx like the target.
    {
        s32 gz = 0;
        if (gz != 0) {
            x = -1.0f;
        }
    }
#endif
    PORT_TEXT_DRAW(msg);
    camera = camGetCurPtr();
    PSMTXScale(scale, fontScale.x, fontScale.y, fontScale.z);
    while (*(const s8*)msg) {
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
            code = fontByteGlyph(*(const s8*)msg++);
        }
        sx = x + fontScale.x * (irand(10000) % 3);
        sy = y + fontScale.y * (irand(10000) % 3);
        width = fontGetGlyphWidth(code);
        PSMTXTransApply(scale, trans, sx, sy, 0.0f);
        PSMTXConcat(camera->view, trans, trans);
        GXLoadPosMtxImm(trans, 0);
        fontDrawCodeEdge(code);
        x += fontScale.x * (width + charspace[gp->language]);
    }
    PORT_TEXT_DONE();
}
// FAKE: the prototype this file was compiled with (u16 icon id; icondrv.h has s16/s32), so callers zero-extend the id
extern void iconGetWidthHight(u16* width, u16* height, u16 id);
extern void iconDispGxAlpha(Vec* position, s16 flags, u16 iconId, u8 alpha, f32 scale);

#ifdef TARGET_PC
/* PC port: an <icon> in FontDrawMessage(Mtx), then, in Paper Cut's own text (own: PORT_TEXT_OWN_NOW), the
 * font's GX state again with the text's own colour, scale and outline (the game's goes back to the dark
 * default with no outline: Paper Cut's light text on its dark windows lost every word after a button icon).
 * The game's own text exactly as the game draws it: the dark default after an icon. */
static void portFontIconKeep(Vec* pos, s32 id, f32 scale, int own) {
    const GXColor keepColor = fontColor;
    const Vec keepScale = fontScale;
    const BOOL keepEdge = fontEdge;
    iconDispGxAlpha(pos, FONT_ICON_FLAGS, id, fontAlpha, scale);
    FontDrawStart_alpha(fontAlpha);
    if (!own) {
        FontDrawColor(fontColor);
        return;
    }
    fontScale = keepScale;
    fontEdge = keepEdge;
    FontDrawColor(keepColor);
}
/* the text being drawn is Paper Cut's (PORT_BUTTONS_DRAW's: on Aurora a text whose {A} markup was turned
 * into icons counts too) */
#ifdef TTYD_BACKEND_AURORA
#define PORT_TEXT_OWN_NOW portKeep
#else
#define PORT_TEXT_OWN_NOW portOwn
#endif
#endif

/** Draws one glyph at integer x, y in the loaded matrix, outline first when FontDrawEdge is on. */
static inline void fontDrawCodeEdgeI(u16 code, s16 x, s16 y) {
    if (fontEdge) {
        GXColor save = fontColor;
        FontDrawColorIDX(0);
        fontDrawPairXI(code, x, y);
        fontDrawPairYI(code, x, y);
        FontDrawColor(save);
    }
    _JUTFont_DrawPos(code, x, y);
}

/**
 * Draws a message at screen position x, y (line height 28), handling the <red>, <col xxxxxxxx> and <icon> tags;
 * other tags are skipped. Used for help windows, battle messages and the list windows.
 */
void FontDrawMessage(s32 x, s32 y, const char* msg) {
    s32 cx;
    s32 cy;
    u16 code;
    s8 tag[0x80];
    s8 value[0x80];
    char name[0x20];
    Vec pos;
    GXColor color;
    s32 id;
    s32 d1, d2, d3;
    f32 scale;
    u16 w, h;

    PORT_BUTTONS_DRAW(msg);
    cx = x;
    cy = y;
    while (*(const s8*)msg) {
        code = 0xFFFF;
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
            switch (*(const s8*)msg) {
                case '\n':
                    cx = x;
                    cy -= 28;
                    msg++;
                    break;
                case '<':
                    msg = msgGetCommand((char*)(msg + 1), (char*)tag, (char*)value);
                    if (!strcmp((char*)tag, "red")) {
                        FontDrawColor((GXColor){0xE0, 0x00, 0x00, 0xFF});
                    } else if (!strcmp((char*)tag, "/red")) {
                        FontDrawColor(fontColTbl[0]);
                    } else if (!strcmp((char*)tag, "col")) {
#ifdef TARGET_PC
                        {
                            /* PC port: the tag is 0xRRGGBBAA, which only a big-endian u32 lays out as GXColor's
                             * bytes (little-endian: alpha first, red last), as msgdrv's <col> does */
                            u32 rgba = 0;
                            sscanf((char*)value, "%x", &rgba);
                            color = (GXColor){(u8)(rgba >> 24), (u8)(rgba >> 16), (u8)(rgba >> 8), (u8)rgba};
                        }
#else
                        sscanf((char*)value, "%x", &color);
#endif
                        FontDrawColor(color);
                    } else if (!strcmp((char*)tag, "/col")) {
                        FontDrawColor(fontColTbl[0]);
                    } else if (!strcmp((char*)tag, "icon")) {
                        camGetCurPtr();
                        if (value[0] >= '0' && value[0] <= '9') {
                            sscanf((char*)value, "%d%f%d%d%d", &id, &scale, &d1, &d2, &d3);
                        } else {
                            sscanf((char*)value, "%s%f%d%d%d", name, &scale, &d1, &d2, &d3);
                            id = msgIconStr2ID(name);
                            if (id < 0) {
                                id = 0;
                            }
                        }
                        iconGetWidthHight(&w, &h, id);
                        pos.x = d1 + (cx + 0.5f * w * scale);
                        pos.y = d2 + (cy - h * scale);
                        pos.z = 0.0f;
#ifdef TARGET_PC
                        portFontIconKeep(&pos, id, scale, PORT_TEXT_OWN_NOW);
#else
                        iconDispGxAlpha(&pos, FONT_ICON_FLAGS, id, fontAlpha, scale);
                        FontDrawStart_alpha(fontAlpha);
                        FontDrawColor(fontColor);
#endif
                        cx += w * scale + d3;
                    }
                    // BUG: '/r' is a multi-character constant (0x2F72), so the closing ruby tag test is always false
                    else if (tag[0] == 'R' || (tag[0] == '/' && tag[0] == (u32)'/r')) {
                        break;
                    }
                    if (*(const s8*)msg == '\n') {
                        msg++;
                    }
                    break;
                default:
                    code = fontByteGlyph(*msg++);
                    break;
            }
        }
        if (code != 0xFFFF) {
            fontDrawCodeEdgeI(code, cx, cy);
            cx += fontGetWidth(code)->width + charspace[gp->language];
        }
    }
    PORT_BUTTONS_DONE();
}

/**
 * FontDrawMessage through a model matrix (glyphs and icons transformed by mtx);
 * handles <red> and <icon> but not <col>. Used by the shop, the select windows and the pause menu.
 */
void FontDrawMessageMtx(Mtx mtx, const char* msg) {
    CameraEntry* camera;
    u16 code;
    s32 cx;
    s32 cy;
    f32 x;
    s8 tag[0x80];
    s8 value[0x80];
    Mtx m2;
    Mtx m;
    char name[0x20];
    Vec pos;
    s32 id;
    s32 d1, d2, d3;
    f32 scale;
    u16 w, h;

    PORT_BUTTONS_DRAW(msg);
    camera = camGetCurPtr();
    cx = 0;
    cy = 0;
    x = 0.0f;
    while (*(const s8*)msg) {
        code = 0xFFFF;
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
            switch (*(const s8*)msg) {
                case '\n':
                    cx = x;
                    cy -= 28;
                    msg++;
                    break;
                case '<':
                    msg = msgGetCommand((char*)(msg + 1), (char*)tag, (char*)value);
                    if (!strcmp((char*)tag, "red")) {
                        FontDrawColor((GXColor){0xE0, 0x00, 0x00, 0xFF});
                    } else if (!strcmp((char*)tag, "/red")) {
                        FontDrawColor(fontColTbl[0]);
                    } else if (!strcmp((char*)tag, "icon")) {
                        camGetCurPtr();
                        if (value[0] >= '0' && value[0] <= '9') {
                            sscanf((char*)value, "%d%f%d%d%d", &id, &scale, &d1, &d2, &d3);
                        } else {
                            sscanf((char*)value, "%s%f%d%d%d", name, &scale, &d1, &d2, &d3);
                            id = msgIconStr2ID(name);
                            if (id < 0) {
                                id = 0;
                            }
                        }
                        iconGetWidthHight(&w, &h, id);
                        pos.x = d1 + (cx + 0.5f * w * scale);
                        pos.y = d2 + (cy - h * scale);
                        pos.z = 0.0f;
                        PSMTXMultVec(mtx, &pos, &pos);
                        scale = scale; // FAKE: the self-assignment gives scale the target register; see FAKES.md
#ifdef TARGET_PC
                        portFontIconKeep(&pos, id, scale, PORT_TEXT_OWN_NOW);
#else
                        iconDispGxAlpha(&pos, FONT_ICON_FLAGS, id, fontAlpha, scale);
                        FontDrawStart_alpha(fontAlpha);
                        FontDrawColor(fontColor);
#endif
                        cx += w * scale + d3;
                    }
                    // BUG: '/r' is a multi-character constant (0x2F72), so the closing ruby tag test is always false
                    else if (tag[0] == 'R' || (tag[0] == '/' && tag[0] == (u32)'/r')) {
                        break;
                    }
                    if (*(const s8*)msg == '\n') {
                        msg++;
                    }
                    break;
                default:
                    code = fontByteGlyph(*msg++);
                    break;
            }
        }
        if (code != 0xFFFF) {
            PSMTXTrans(m, cx, cy, 0.0f);
            PSMTXConcat(camera->view, mtx, m2);
            PSMTXConcat(m2, m, m2);
            GXLoadPosMtxImm(m2, 0);
            fontDrawCodeEdge(code);
            cx += fontGetWidth(code)->width + charspace[gp->language];
        }
    }
    PORT_BUTTONS_DONE();
}

/** The glyph index of a single-byte (hankaku, half-width) character; msgdrv's entry point to the font map. */
u16 hankakuSearch(s32 c) {
    return fontByteGlyph(c);
}

/** The glyph index of a two-byte Shift-JIS (kanji or full-width) character code. */
u16 kanjiSearch(u32 code) {
    return JUTFont_CodeToGlyph(code);
}

/** A glyph's advance width in pixels (code is a glyph index, not a character code). */
u16 kanjiGetWidth(u16 code) {
    return fontGetWidth(code)->width;
}

/**
 * The width in pixels of the widest line of a message as FontDrawMessage would lay it out (glyphs,
 * spacing and <icon> widths; other tags take no room), unscaled.
 * If lines is given it receives the number of line breaks (lines minus one).
 */
u16 FontGetMessageWidthLine(const char* msg, u16* lines) {
    u16 code;
    u16 maxWidth = 0;
    u16 width = 0;
    s32 lineCount = 0;
    s8 tag[0x80];
    s8 value[0x80];
    char name[0x20];
    s32 id;
    s32 d1, d2, d3;
    f32 scale;
    u16 w, h;

#ifdef TARGET_PC
    /* no text measures as none, where the GameCube read address 0 (a port page's row with its text gone: the
       second screen's Settings measuring music.cpp's Soundtrack list, gone from the stack) */
    if (msg == NULL) {
        if (lines != NULL) {
            *lines = 0;
        }
        return 0;
    }
#endif
    PORT_BUTTONS(msg);
    while (*(const s8*)msg) {
        code = 0xFFFF;
        if (FONT_LEAD(msg)) {
            code = JUTFont_CodeToGlyph(SJIS_CODE(msg));
            msg += 2;
        } else {
            switch (*(const s8*)msg) {
                case '\n':
                    if (maxWidth < width) {
                        maxWidth = width;
                    }
                    width = 0;
                    lineCount++;
                    msg++;
                    break;
                case '<':
                    msg = msgGetCommand((char*)(msg + 1), (char*)tag, (char*)value);
                    if (!strcmp((char*)tag, "icon")) {
                        camGetCurPtr();
                        if (value[0] >= '0' && value[0] <= '9') {
                            sscanf((char*)value, "%d%f%d%d%d", &id, &scale, &d1, &d2, &d3);
                        } else {
                            sscanf((char*)value, "%s%f%d%d%d", name, &scale, &d1, &d2, &d3);
                            id = msgIconStr2ID(name);
                            if (id < 0) {
                                id = 0;
                            }
                        }
                        iconGetWidthHight(&w, &h, id);
                        width += w * scale + d3;
                    }
                    // BUG: '/r' is a multi-character constant (0x2F72), so the closing ruby tag test is always false
                    else if (tag[0] == 'R' || (tag[0] == '/' && tag[0] == (u32)'/r')) {
                        break;
                    }
                    if (*(const s8*)msg == '\n') {
                        msg++;
                    }
                    break;
                default:
                    code = fontByteGlyph(*msg++);
                    break;
            }
        }
        if (code != 0xFFFF) {
            width += fontGetWidth(code)->width + charspace[gp->language];
        }
    }
    if (maxWidth < width) {
        maxWidth = width;
    }
    if (maxWidth) {
        if (code && code) { // FAKE: an empty test that keeps code live here; without it registers are allocated differently (code is unset for an empty string; the test does nothing)
        }
        maxWidth -= charspace[gp->language];
    }
    if (lines) {
        *lines = lineCount;
    }
    return maxWidth;
}

/** The width in pixels of the widest line of a message; see FontGetMessageWidthLine. */
u16 FontGetMessageWidth(const char* message) {
    return FontGetMessageWidthLine(message, NULL);
}

/**
 * Converts a colour packed as HSV (r = hue, 0-255 for a full circle; g = saturation; b = value; a kept) to RGB.
 * Used for the rainbow glyph vertex colours and by Art Attack (sac_scissor).
 */
GXColor HSV2RGB(GXColor hsv) {
    f32 h, s, v, f, p, q, r, g, b;
    s32 i;
    GXColor out;

    s = hsv.g / 255.0f;
    v = hsv.b / 255.0f;
    h = (360.0f * hsv.r) / 256.0f / 60.0f;
    i = floor(h);
    f = h - i;
    if (!(i & 1)) {
        f = 1.0f - f;
    }
    p = v * (1.0f - s);
    q = v * (1.0f - s * f);
    switch (i) {
        case 0:
            r = v;
            g = q;
            b = p;
            break;
        case 1:
            r = q;
            g = v;
            b = p;
            break;
        case 2:
            r = p;
            g = v;
            b = q;
            break;
        case 3:
            r = p;
            g = q;
            b = v;
            break;
        case 4:
            r = q;
            g = p;
            b = v;
            break;
        case 5:
            r = v;
            g = p;
            b = q;
            break;
    }
    out.a = hsv.a;
    out.r = 255.0f * r;
    out.g = 255.0f * g;
    out.b = 255.0f * b;
    return out;
}

/**
 * Loads font file fontname[font] (.bfn) from the disc into the default heap, finds its INF1 and GLY1 blocks,
 * sets up the glyph sheet texture and forces the widths of the space (7) and full-width space (9).
 * Does nothing once a font is loaded.
 * The US and PAL releases size the buffer for the largest of the seven font files.
 */
void JUTFontSetup(u16 font) {
#if VERSION >= VERSION_US
    DVDEntry* dvd;
    u32 size;
#else
    u32 size;
    DVDEntry* dvd;
#endif
    BinaryFontBlock* ptr;
    char path[128];
    u32 i;
#if VERSION >= VERSION_US
    s32 maxsize;
    s32 j;
    DVDEntry* other;
    s32 len;
#endif

#if VERSION >= VERSION_US
    if (!pfh) {
        sprintf(path, "%s/f/%s.bfn", getMarioStDvdRoot(), fontname[font]);
        dvd = DVDMgrOpen(path, 2, 0);
        size = DVDMgrGetLength(dvd);
        maxsize = size;
        for (j = 0; j < 7; j++) {
            sprintf(path, "%s/font/%s.bfn", getMarioStDvdRoot(), fontname[j]);
            other = DVDMgrOpen(path, 2, 0);
            if (other) {
                len = DVDMgrGetLength(other);
                if (maxsize < len) {
                    maxsize = len;
                }
                DVDMgrClose(other);
            }
        }
        pfh = __memAlloc(HEAP_DEFAULT, OSRoundUp32B(maxsize));
        DVDMgrRead(dvd, pfh, OSRoundUp32B(size), 0);
        DVDMgrClose(dvd);
#ifdef TARGET_PC
        portFontSwap(pfh, size); /* headers to native; the glyph sheet stays big-endian */
#endif
#else
    if (!pfh) {
        sprintf(path, "%s/" FONT_DIR "/%s.bfn", getMarioStDvdRoot(), fontname[font]);
        dvd = DVDMgrOpen(path, 2, 0);
        size = DVDMgrGetLength(dvd);
        pfh = __memAlloc(HEAP_DEFAULT, size = OSRoundUp32B(size));
        DVDMgrRead(dvd, pfh, size, 0);
        DVDMgrClose(dvd);
#ifdef TARGET_PC
        portFontSwap(pfh, size); /* headers to native; the glyph sheet stays big-endian */
#endif
#endif
        ptr = (BinaryFontBlock*)(pfh + 1);
        for (i = 0; i < pfh->blockcount; i++) {
            switch (ptr->magic) {
                case 'INF1':
                    pfi = (BinaryFontInfo*)ptr;
                    break;
                case 'GLY1':
                    blockGlyph = (BinaryFontGlyph*)ptr;
                    break;
                case 'MAP1':
                case 'WID1':
                default:
                    break;
            }
            ptr = (BinaryFontBlock*)((u8*)ptr + ptr->size);
        }
        GXInitTexObj(&fgTexObj, &blockGlyph[1], blockGlyph->sheetwidth, blockGlyph->sheetheight,
                     GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&fgTexObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
        /* PC port: sharp text redraws this sheet larger (port/display.h) */
        portFontSheet(&blockGlyph[1], blockGlyph->sheetwidth, blockGlyph->sheetheight, GX_TF_I4);
        portFontExtNewFont(); /* (Paper Cut's own letters made again at this font's size: font_ext.h) */
#endif
#ifdef TARGET_PC
        fontNoGlyphQuiet = TRUE; /* (the US and EU fonts have no full-width space: the game asks all the same) */
#endif
        fontGetWidth(JUTFont_CodeToGlyph(' '))->width = 7;
        fontGetWidth(JUTFont_CodeToGlyph(0x8140))->width = 9;
#ifdef TARGET_PC
        portTildeMake(); /* (quiet too: it asks for letters the font may lack) */
        fontNoGlyphQuiet = FALSE;
#endif
    }
}

/** Frees the loaded font so JUTFontSetup can load another (JP and the demos only; nothing in this tree calls it). */
#if VERSION <= VERSION_JP
void JUTFont_Free(void) {
    if (pfh) {
        __memFree(HEAP_DEFAULT, pfh);
        pfh = NULL;
    }
}
#endif

/**
 * Maps a character code (one byte, or a Shift-JIS pair read as u16) to a glyph index through the font's MAP1
 * blocks (linear, Shift-JIS formula, table or binary-searched pairs);
 * unmapped codes give the font's replacement glyph.
 */
u16 JUTFont_CodeToGlyph(u32 code) {
    BinaryFontMap* map;
    u32 blockcount;
    u16 glyph, basecode;
    u8 sjis[2];
    u32 lead, index;
    s32 max, min;
    u32 i;
#ifdef TARGET_PC
    BOOL found = FALSE;
#define PORT_GLYPH_FOUND() (found = TRUE)
#else
#define PORT_GLYPH_FOUND() ((void)0)
#endif

#ifdef TARGET_PC
    /* PC port: the port's own windows (online's join and wait windows) can come up before the logos load the
       font; no font, no glyph (fontGetWidth and _JUTFont_DrawPos then measure and draw nothing) */
    if (pfh == NULL || pfi == NULL) {
        return 0;
    }
    { /* Paper Cut's own letters the font lacks (font_ext.h): a code that names one of them */
        const int ext = portFontExtSlot(code);
        if (ext >= 0 && (u32)ext < PORT_EXT_COUNT) {
            fontGlyphFound = TRUE;
            return (u16)(PORT_GLYPH_EXT + (u32)ext);
        }
        /* one of their lead bytes alone (FONT_LEAD: its text cut after it): nothing (the JP release's single bytes
           come sign-extended, fontByteGlyph) */
        if (((u16)code < 0x100 || (u16)code >= 0xFF80) && portFontExtLead((u8)code)) {
            fontGlyphFound = TRUE;
            return (u16)PORT_GLYPH_EXT_NONE;
        }
    }
#endif
    map = (BinaryFontMap*)&pfh[1];
    glyph = pfi->replace;
    blockcount = pfh->blockcount;
    for (i = 0; i < blockcount; i++) {
        if (map->magic == 'MAP1') { // search for a correct mapping
            basecode = map->firstchar;
            if (((u16)code) >= basecode && ((u16)code) <= map->lastchar) {
                switch (map->mapping) {
                    case LINEAR_CHARACTER_MAP:
                        glyph = (u16)(code - basecode);
                        PORT_GLYPH_FOUND();
                        break;

                    case SJIS_CHARACTER_MAP:
#ifdef TARGET_PC
                        sjis[0] = (u8)(code >> 8);
                        sjis[1] = (u8)code;
#else
                        *(u16*)sjis = (u16)code;
#endif
                        lead = sjis[0];
                        index = sjis[1];
                        if (sjis[1] >= 0x80) {
                            index -= 65;
                        } else {
                            index -= 64;
                        }

                        if (!map->count) {
                            glyph = (u16)((((lead - 136) * 188) + index) + 702);
                        } else {
                            glyph = (u16)(((lead - 136) * 188) + index - 94 + map->table[0]);
                        }
                        PORT_GLYPH_FOUND();
                        break;

                    case TABLE_CHARACTER_MAP:
                        glyph = map->table[(u16)code - basecode];
                        PORT_GLYPH_FOUND();
                        break;

                    case MAP_CHARACTER_MAP:
                        max = map->count;
                        min = 0;

                        while (max >= min) {
                            s32 mid = (min + max) / 2;
                            if ((u16)code == map->table[mid * 2]) {
                                glyph = map->table[2 * mid + 1];
                                PORT_GLYPH_FOUND();
                                break;
                            }
                            if ((u16)code < map->table[2 * mid]) {
                                max = mid - 1;
                            } else {
                                min = mid + 1;
                            }
                        }
                        break;
                }
                break;
            }
        }
        map = (BinaryFontMap*)((u8*)map + map->size);
    }
#undef PORT_GLYPH_FOUND
#ifdef TARGET_PC
    if (!found && (u16)code == 0xA0) {
        /* the no-break space (Paper Cut's French: "Salut !", tools/port/gen_lang.py fr_spacing): the font has none;
           its space, measured and drawn as one, where a wrap that breaks at ' ' never breaks */
        glyph = JUTFont_CodeToGlyph(' ');
        fontGlyphFound = TRUE;
        return glyph;
    }
    if (!found && portTildeReady) {
        for (i = 0; i < PORT_TILDE_COUNT; i++) {
            if ((u16)code == portTilde[i].code && portTilde[i].baseGlyph != 0xFFFF) {
                /* ã õ Ã Õ by recipe (above), or the plain letter where the font can't make it */
                glyph = portTilde[i].made ? (u16)(PORT_GLYPH_TILDE + i) : portTilde[i].baseGlyph;
                fontGlyphFound = TRUE;
                return glyph;
            }
        }
    }
    fontGlyphFound = found && (blockGlyph == NULL || glyph <= blockGlyph->lastcode);
    /* a letter the font lacks shows as its replacement (or past the sheet): said once, so a crawl finds it */
    if (!fontNoGlyphQuiet && (!found || (blockGlyph != NULL && glyph > blockGlyph->lastcode))) {
        portFontNoGlyph(code, glyph);
    }
#endif
    return glyph;
}

/**
 * Sets up GX for textured glyph quads: alpha blending, no depth test or fog,
 * direct s16 positions with colour and two texture coordinates, the glyph sheet texture and its texel scale,
 * colour in TEV register 0.
 */
void JUTFont_DrawStart(GXColor color) {
    CameraEntry* camera;
    Mtx mtx;

    camera = camGetCurPtr();
    __GXSetIndirectMask(0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, (GXLogicOp)7);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, (GXTevColorArg)0xC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXLoadTexObj(&fgTexObj, GX_TEXMAP0);
#if VERSION >= VERSION_US
    if ((u32)gp->language == 0) {
        PSMTXScale(mtx, 0.001953125f, 0.0009765625f, 1.0f);
    } else {
        PSMTXScale(mtx, 0.001953125f, 0.00390625f, 1.0f);
    }
#else
    PSMTXScale(mtx, 0.001953125f, 0.0009765625f, 1.0f);
#endif
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXLoadPosMtxImm(camera->view, 0);
    GXSetCurrentMtx(0);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
}

// FAKE: fontHue/fontHueX/fontPos are invented inline helpers. Their params become @ temps created at the vertex 3/4
// call sites (hr1 = vertex 3 hue, hr0 = vertex 4 hue, x1s = vertex 3 x), which is the register numbering the target needs.
static inline void fontHue(GXColor* hsv, s32 hr) {
    hsv->r = hr;
}

/** Sets the vertex hue from its x and the frame hue (see fontHue). */
static inline void fontHueX(GXColor* hsv, const s16 x, u8 hue) {
    fontHue(hsv, x + hue);
}

/** Emits a vertex position and sets the hue for that vertex's colour. */
static inline void fontPos(const s16 x, s16 y, GXColor* hsv, u8 hue) {
    GXPosition3s16(x, y, 0);
    fontHueX(hsv, x, hue);
}

/**
 * Emits one glyph as a quad at x, y in the current matrix:
 * texture coordinates of its cell in the glyph sheet,
 * a rainbow vertex colour whose hue moves with x and the frame count,
 * and random noise texture coordinates (used only when FontDrawRainbowColor or FontDrawNoise add their stage).
 * The US and PAL fonts trim 2 px off the cell.
 */
static void _JUTFont_DrawPos(u16 code, s16 x, s16 y) {
    s32 row;
    u8 hue;
    s16 x1;
    u8 n0;
    s16 y0;
    u8 n1;
    s32 x0;
    s16 y1;
    u16 v0;
    GXColor hsv;
    s32 col;
    BinaryFontGlyph* glyph;
    f32 cellh, cellw, tu, w, h, tw;
    FontWidthEntry* entry;
    GXColor c;
    u16 u0, u1, v1;
    u8 t0, t1;
    f32 tv;
    f32 scale;
    u8 kern;
#ifdef TARGET_PC
    if (blockGlyph == NULL) { /* (no font loaded yet: nothing to draw; see JUTFont_CodeToGlyph) */
        return;
    }
    if (portTildeGlyph(code)) { /* ã õ Ã Õ: the base letter, then its tilde */
        portTildeDraw(&portTilde[code - PORT_GLYPH_TILDE], x, y);
        return;
    }
    if (portExtGlyph(code)) { /* a bundled font's letter (font_ext.h) */
#ifdef TTYD_BACKEND_AURORA
        portExtDraw(code, x, y);
#endif
        return;
    }
#endif
    entry = fontGetWidth(code);
    kern = entry->kerning;
    glyph = blockGlyph;
    row = (code - glyph->firstcode) / glyph->sheetrows;
    col = (code - glyph->firstcode) % glyph->sheetrows;
    row = row % glyph->sheetcolumns;
    cellh = glyph->cellheight;
    cellw = glyph->cellwidth;
    tu = col * cellw + kern;
    tw = entry->width;
    scale = 1.0f;
    w = entry->width * scale;
#if VERSION >= VERSION_US
    h = (cellh - 2.0f) * scale;
#else
    h = cellh * scale;
#endif

    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    n0 = irand(64);
    n1 = irand(64);
    x0 = x;
#if VERSION >= VERSION_US
    y0 = y - 2;
#else
    y0 = y - 1;
#endif
    x1 = x0 + w;
    hue = x0 - (u8)gp->retraceCount * 2;
    hsv = (GXColor){0x00, 0xAA, 0xFF, 0xFF};
    tv = row * cellh;
#if VERSION >= VERSION_US
    v0 = 2.0f + tv;
#else
    v0 = 1.0f + tv;
#endif
    GXPosition3s16(x, y0, 0);
    fontHue(&hsv, x0 + hue);
    c = HSV2RGB(hsv);
    u0 = tu;
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(u0, v0);
    GXTexCoord2u8(n0, n1);

#ifdef TTYD_BACKEND_AURORA /* no write-gather pipe: Aurora takes vertex data by call */
    GXPosition3s16(x1, y0, 0);
#else
    // FAKE: vertex 2 x written as u16 (same 16 bits) so its first extsh is the vertex 3 fontPos param, not a store temp
    GXWGFifo.u16 = x1;
    GXWGFifo.s16 = y0;
    GXWGFifo.s16 = 0;
#endif
    fontHueX(&hsv, x1, hue);
    c = HSV2RGB(hsv);
    u1 = tu + tw;
    GXColor4u8(c.r, c.g, c.b, c.a);
    t0 = n0 + w;
    GXTexCoord2u16(u1, v0);
    GXTexCoord2u8(t0, n1);

    y1 = (s32)(y0 - h);
    fontPos(x1, y1, &hsv, hue);
    c = HSV2RGB(hsv);
    GXColor4u8(c.r, c.g, c.b, c.a);
#if VERSION >= VERSION_US
    v1 = v0 + (cellh - 2.0f);
#else
    v1 = v0 + cellh;
#endif
    t1 = n1 + h;
    GXTexCoord2u16(u1, v1);
    GXTexCoord2u8(t0, t1);

    GXPosition3s16(x0, y1, 0);
    fontHue(&hsv, x0 + hue);
    c = HSV2RGB(hsv);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(u0, v1);
    GXTexCoord2u8(n0, t1);
}

#pragma opt_common_subs reset

#ifdef TARGET_PC
/* ã õ Ã Õ by recipe (portTilde, above) */

/* a texel of a glyph's cell (GX I4, as on the disc: 8x8 tiles, the high nibble first); 0 outside it */
static int portTildeTexel(u16 glyph, int x, int y) {
    const BinaryFontGlyph* g = blockGlyph;
    const u8* sheet = (const u8*)&g[1];
    const s32 index = glyph - g->firstcode;
    const int sx = (index % g->sheetrows) * g->cellwidth + x;
    const int sy = ((index / g->sheetrows) % g->sheetcolumns) * g->cellheight + y;
    u32 at;
    if (index < 0 || x < 0 || y < 0 || x >= g->cellwidth || y >= g->cellheight || sx >= g->sheetwidth ||
        sy >= g->sheetheight) {
        return 0;
    }
    at = ((u32)(sy / 8) * (u32)(g->sheetwidth / 8) + (u32)(sx / 8)) * 32 + (u32)((sy % 8) * 8 + sx % 8) / 2;
    return sx % 2 == 0 ? sheet[at] >> 4 : sheet[at] & 0xF;
}

typedef struct PortTildeBox {
    int x0, x1, y0, y1; /* x1, y1 just past */
} PortTildeBox;

/* the box of a cell's texels at least `least` (and, with `less` not 0xFFFF, more than that glyph's same texel) */
static BOOL portTildeBox(u16 glyph, u16 less, int least, PortTildeBox* box) {
    const BinaryFontGlyph* g = blockGlyph;
    int x, y;
    box->x0 = g->cellwidth;
    box->y0 = g->cellheight;
    box->x1 = box->y1 = 0;
    for (y = 0; y < g->cellheight; y++) {
        for (x = 0; x < g->cellwidth; x++) {
            const int v = portTildeTexel(glyph, x, y);
            if (v >= least && (less == 0xFFFF || v > portTildeTexel(less, x, y))) {
                box->x0 = x < box->x0 ? x : box->x0;
                box->x1 = x + 1 > box->x1 ? x + 1 : box->x1;
                box->y0 = y < box->y0 ? y : box->y0;
                box->y1 = y + 1 > box->y1 ? y + 1 : box->y1;
            }
        }
    }
    return box->x1 > box->x0 && box->y1 > box->y0;
}

/* JUTFontSetup, the font loaded: each letter's recipe, from this font's ñ and n (Ñ and N) */
static void portTildeMake(void) {
#if VERSION >= VERSION_US
    const int drawTop = 2; /* (the rows of a cell _JUTFont_DrawPos's quad starts below) */
#else
    const int drawTop = 1;
#endif
    u32 k;
    portTildeReady = FALSE; /* (portFontGlyphOf below: the font's own glyphs only) */
    for (k = 0; k < PORT_TILDE_COUNT; k++) {
        PortTildeLetter* t = &portTilde[k];
        PortTildeBox tilde, base, srcBase;
        int own, b, s, n, x, dy;
        BOOL clear;
        t->made = FALSE;
        t->baseGlyph = 0xFFFF;
        own = portFontGlyphOf(t->code);
        b = portFontGlyphOf(t->base);
        if (blockGlyph == NULL || own >= 0 || b < 0) {
            continue; /* (the font has the letter itself, or not even the base) */
        }
        t->baseGlyph = (u16)b;
        s = portFontGlyphOf(t->src);
        n = portFontGlyphOf(t->srcBase);
        if (blockGlyph->format != GX_TF_I4 || s < 0 || n < 0) {
            continue; /* the plain letter */
        }
        /* the tilde: what ñ has over n (faint texels left out), its rows down to where n's ink starts in its columns */
        if (!portTildeBox((u16)s, (u16)n, 2, &tilde)) {
            continue;
        }
        for (clear = FALSE; !clear && tilde.y1 > tilde.y0;) {
            clear = TRUE;
            for (x = tilde.x0; x < tilde.x1; x++) {
                clear = clear && portTildeTexel((u16)n, x, tilde.y1 - 1) == 0;
            }
            tilde.y1 -= clear ? 0 : 1;
        }
        /* moved as the base letter's solid ink sits from n's, and never above the rows the quad shows */
        if (tilde.y1 <= tilde.y0 || !portTildeBox((u16)b, 0xFFFF, 8, &base) ||
            !portTildeBox((u16)n, 0xFFFF, 8, &srcBase)) {
            continue;
        }
        dy = base.y0 - srcBase.y0;
        if (tilde.y0 + dy < drawTop) {
            dy = drawTop - tilde.y0;
        }
        if (tilde.y1 + dy > blockGlyph->cellheight) {
            continue;
        }
        t->srcGlyph = (u16)s;
        t->x0 = (u8)tilde.x0;
        t->x1 = (u8)tilde.x1;
        t->y0 = (u8)tilde.y0;
        t->y1 = (u8)tilde.y1;
        t->dx = (s8)((base.x0 + base.x1 - srcBase.x0 - srcBase.x1) / 2);
        t->dy = (s8)dy;
        t->made = TRUE;
    }
    portTildeReady = TRUE;
}

/* the base letter as ever, then the tilde: a quad of ñ's cell, mapped as _JUTFont_DrawPos maps a cell (its row r
 * at y - r, its column c at x + c - the kerning) into the base letter's quad, and only inside it. Its colour as
 * the letter's; no random numbers (the letter took its two, as any letter does) */
static void portTildeDraw(const PortTildeLetter* t, s16 x, s16 y) {
    const BinaryFontGlyph* g = blockGlyph;
    const FontWidthEntry* entry;
    const s32 index = t->srcGlyph - g->firstcode;
    GXColor hsv = {0x00, 0xAA, 0xFF, 0xFF};
    GXColor c;
    int left = t->x0 + t->dx, right = t->x1 + t->dx;
    s16 xa, xb, ya, yb;
    u16 ua, ub, va, vb;
    u8 hue;
    _JUTFont_DrawPos(t->baseGlyph, x, y);
    entry = fontGetWidth(t->baseGlyph);
    if (entry == NULL) {
        return;
    }
    left = left < entry->kerning ? entry->kerning : left;
    right = right > entry->kerning + entry->width ? entry->kerning + entry->width : right;
    if (left >= right) {
        return;
    }
    xa = (s16)(x + left - entry->kerning);
    xb = (s16)(x + right - entry->kerning);
    ya = (s16)(y - (t->y0 + t->dy));
    yb = (s16)(y - (t->y1 + t->dy));
    ua = (u16)((index % g->sheetrows) * g->cellwidth + left - t->dx);
    ub = (u16)((index % g->sheetrows) * g->cellwidth + right - t->dx);
    va = (u16)(((index / g->sheetrows) % g->sheetcolumns) * g->cellheight + t->y0);
    vb = (u16)(((index / g->sheetrows) % g->sheetcolumns) * g->cellheight + t->y1);
    hue = (u8)(x - (u8)gp->retraceCount * 2);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(xa, ya, 0);
    hsv.r = (u8)(xa + hue);
    c = HSV2RGB(hsv);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(ua, va);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(xb, ya, 0);
    hsv.r = (u8)(xb + hue);
    c = HSV2RGB(hsv);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(ub, va);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(xb, yb, 0);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(ub, vb);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(xa, yb, 0);
    hsv.r = (u8)(xa + hue);
    c = HSV2RGB(hsv);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(ua, vb);
    GXTexCoord2u8(0, 0);
}

#ifdef TTYD_BACKEND_AURORA
/* a bundled font's letter (font_ext.h): the same quad as _JUTFont_DrawPos's (its rows, the rainbow's colours, the
 * noise coordinates and their two random numbers) from the letter's page, then the font's sheet and texture matrix
 * as JUTFont_DrawStart left them */
static void portExtDraw(u16 code, s16 x, s16 y) {
    PortFontExtQuad q;
    GXColor hsv = {0x00, 0xAA, 0xFF, 0xFF};
    GXColor c;
    Mtx mtx;
    s16 x1, y0, y1;
    u16 u0, u1, v0, v1;
    u8 n0, n1, hue;
    if (!portFontExtBind((int)(code - PORT_GLYPH_EXT), &q)) {
        return;
    }
    n0 = irand(64);
    n1 = irand(64);
#if VERSION >= VERSION_US
    y0 = (s16)(y - 2);
#else
    y0 = (s16)(y - 1);
#endif
    x1 = (s16)(x + q.width);
    y1 = (s16)(y0 - q.height);
    u0 = (u16)q.u0;
    u1 = (u16)(q.u0 + q.width);
    v0 = (u16)q.v0;
    v1 = (u16)(q.v0 + q.height);
    hue = (u8)(x - (u8)gp->retraceCount * 2);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(x, y0, 0);
    hsv.r = (u8)(x + hue);
    c = HSV2RGB(hsv);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(u0, v0);
    GXTexCoord2u8(n0, n1);
    GXPosition3s16(x1, y0, 0);
    hsv.r = (u8)(x1 + hue);
    c = HSV2RGB(hsv);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(u1, v0);
    GXTexCoord2u8((u8)(n0 + q.width), n1);
    GXPosition3s16(x1, y1, 0);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(u1, v1);
    GXTexCoord2u8((u8)(n0 + q.width), (u8)(n1 + q.height));
    GXPosition3s16(x, y1, 0);
    hsv.r = (u8)(x + hue);
    c = HSV2RGB(hsv);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXTexCoord2u16(u0, v1);
    GXTexCoord2u8(n0, (u8)(n1 + q.height));
    /* the font's own sheet and texel scale again (JUTFont_DrawStart's) */
    GXLoadTexObj(&fgTexObj, GX_TEXMAP0);
#if VERSION >= VERSION_US
    if ((u32)gp->language == 0) {
        PSMTXScale(mtx, 0.001953125f, 0.0009765625f, 1.0f);
    } else {
        PSMTXScale(mtx, 0.001953125f, 0.00390625f, 1.0f);
    }
#else
    PSMTXScale(mtx, 0.001953125f, 0.0009765625f, 1.0f);
#endif
    GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX2x4);
}
#endif


/* Readable text (port/include/port/font_pc.h): the loaded font's sheet and glyph table, read by
 * port/settings/features/readable_font.cpp to draw its own letters into the same cells */
int portFontLayout(PortFontLayout* out) {
    if (pfh == NULL || pfi == NULL || blockGlyph == NULL || out == NULL) {
        return 0;
    }
    out->sheet = &blockGlyph[1];
    out->sheetWidth = blockGlyph->sheetwidth;
    out->sheetHeight = blockGlyph->sheetheight;
    out->firstGlyph = blockGlyph->firstcode;
    out->lastGlyph = blockGlyph->lastcode;
    out->cellWidth = blockGlyph->cellwidth;
    out->cellHeight = blockGlyph->cellheight;
    out->perRow = blockGlyph->sheetrows; /* (_JUTFont_DrawPos's: glyphs a row) */
    out->rows = blockGlyph->sheetcolumns;
    out->ascent = pfi->ascent;
    out->descent = pfi->descent;
#if VERSION >= VERSION_US
    out->drawTop = 2; /* the rows of each cell the glyph's quad starts below, and its height (_JUTFont_DrawPos) */
    out->drawHeight = blockGlyph->cellheight - 2;
#else
    out->drawTop = 1;
    out->drawHeight = blockGlyph->cellheight;
#endif
    return 1;
}

int portFontGlyphOf(u32 code) {
    BOOL quiet = fontNoGlyphQuiet;
    u16 glyph;
    if (pfh == NULL || pfi == NULL) {
        return -1;
    }
    fontNoGlyphQuiet = TRUE;
    glyph = JUTFont_CodeToGlyph(code);
    fontNoGlyphQuiet = quiet;
    return fontGlyphFound ? (int)glyph : -1;
}

u8* portFontGlyphWidth(int glyph) {
    FontWidthBlock* block;
    u32 i;
    if (pfh == NULL || glyph < 0) {
        return NULL;
    }
    block = (FontWidthBlock*)&pfh[1];
    for (i = 0; i < pfh->blockcount; i++) {
        if (block->magic == 'WID1' && glyph >= block->firstcode && glyph <= block->lastcode) {
            return &block->entries[glyph - block->firstcode].kerning;
        }
        block = (FontWidthBlock*)((u8*)block + block->size);
    }
    return NULL;
}
#endif
