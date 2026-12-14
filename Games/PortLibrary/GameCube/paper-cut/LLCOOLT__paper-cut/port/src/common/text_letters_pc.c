/* The game's text, letter by letter: where a two-byte letter starts and how wide it is
 * (port/include/port/font_ext.h). One rule for every walker of the game's text, so none cuts a letter in half:
 * a Shift-JIS letter on the JP release, or one of Paper Cut's own letters (font_ext.cpp) on any release. A
 * walker that knew only the JP rule cut Korean, Chinese and Russian help in half (review: "no glyph for
 * 0x8600" from a line measured up to a lone first byte). */
#include <string.h>

#include "port/font_ext.h"

static int jpRelease(void) {
    return strncmp(PORT_GAME_ID, "G8MJ", 4) == 0;
}

int portTextLead(unsigned c) {
    c &= 0xFF;
    if (jpRelease() && ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC))) {
        return 1;
    }
#ifdef TTYD_BACKEND_AURORA
    return portFontExtLead(c);
#else
    return 0; /* (headless draws nothing: no letters of Paper Cut's own are made) */
#endif
}

size_t portTextCharLen(const char* p) {
    if (p == NULL || p[0] == '\0') {
        return 1;
    }
    return portTextLead((unsigned char)p[0]) && p[1] != '\0' ? 2 : 1;
}

/* Chinese, Japanese and Korean letters: as wide as two of the game's columns */
static int wideCodepoint(unsigned cp) {
    return (cp >= 0x1100 && cp <= 0x115F) || (cp >= 0x2E80 && cp <= 0xA4CF) || (cp >= 0xAC00 && cp <= 0xD7A3) ||
           (cp >= 0xF900 && cp <= 0xFAFF) || (cp >= 0xFE30 && cp <= 0xFE4F) || (cp >= 0xFF00 && cp <= 0xFF60) ||
           (cp >= 0xFFE0 && cp <= 0xFFE6);
}

int portTextCharWide(const char* p) {
    unsigned code;
    if (portTextCharLen(p) != 2) {
        return 0;
    }
    code = (unsigned)(unsigned char)p[0] << 8 | (unsigned char)p[1];
#ifdef TTYD_BACKEND_AURORA
    {
        const int slot = portFontExtSlot(code);
        if (slot >= 0) {
            return wideCodepoint(portFontExtCodepoint(slot));
        }
    }
#endif
    (void)code;
    return jpRelease(); /* (a Shift-JIS letter) */
}

unsigned portTextExtCodepoint(const char* p) {
#ifdef TTYD_BACKEND_AURORA
    if (portTextCharLen(p) == 2) {
        const int slot = portFontExtSlot((unsigned)(unsigned char)p[0] << 8 | (unsigned char)p[1]);
        return slot >= 0 ? portFontExtCodepoint(slot) : 0;
    }
#endif
    (void)p;
    return 0;
}

size_t portTextCharCols(const char* p) {
    return portTextCharWide(p) ? 2 : 1;
}

/* Japanese (and Chinese) line breaking, kinsoku: a line never starts with the long-vowel mark, a small kana or a
 * closing mark (J2 r60_eja: 175% text began a help line with the "ー" of "スタートメニュー") */
static int noStartCodepoint(unsigned cp) {
    static const unsigned kSmall[] = {0x3041, 0x3043, 0x3045, 0x3047, 0x3049, 0x3063, 0x3083, 0x3085, 0x3087,
                                      0x308E, 0x30A1, 0x30A3, 0x30A5, 0x30A7, 0x30A9, 0x30C3, 0x30E3, 0x30E5,
                                      0x30E7, 0x30EE, 0x30F5, 0x30F6};
    size_t i;
    if (cp == 0x30FC || cp == 0x30FB || cp == 0x3001 || cp == 0x3002 || cp == 0x300D || cp == 0x300F ||
        cp == 0x3009 || cp == 0x300B || cp == 0x3011 || cp == 0x309D || cp == 0x309E || cp == 0x30FD ||
        cp == 0x30FE || cp == 0x3005) {
        return 1; /* ー ・ 、 。 」 』 〉 》 】 ゝゞヽヾ 々 */
    }
    if (cp == 0xFF09 || cp == 0xFF0C || cp == 0xFF0E || cp == 0xFF1A || cp == 0xFF1B || cp == 0xFF01 ||
        cp == 0xFF1F || cp == 0xFF3D || cp == 0xFF5D || cp == 0xFF5E) {
        return 1; /* ） ， ． ： ； ！ ？ ］ ｝ ～ (full width) */
    }
    for (i = 0; i < sizeof(kSmall) / sizeof(kSmall[0]); i++) {
        if (kSmall[i] == cp) {
            return 1;
        }
    }
    return 0;
}

int portTextNoLineStart(const char* p) {
    unsigned code;
    if (p == NULL || portTextCharLen(p) != 2) {
        return 0;
    }
    code = (unsigned)(unsigned char)p[0] << 8 | (unsigned char)p[1];
#ifdef TTYD_BACKEND_AURORA
    {
        const int slot = portFontExtSlot(code);
        if (slot >= 0) {
            return noStartCodepoint(portFontExtCodepoint(slot));
        }
    }
#endif
    if (!jpRelease()) {
        return 0;
    }
    /* Shift-JIS: ー ・ 、 。 ： ； ？ ！ ） ］ ｝ 」 』 】 ゝゞヽヾ 々 ～, then the small kana */
    switch (code) {
    case 0x815B: case 0x8145: case 0x8141: case 0x8142: case 0x8146: case 0x8147: case 0x8148: case 0x8149:
    case 0x816A: case 0x816E: case 0x8170: case 0x8176: case 0x8178: case 0x817A: case 0x8154: case 0x8155:
    case 0x8152: case 0x8153: case 0x8158: case 0x8160: case 0x8143: case 0x8144: case 0x8163: case 0x816C:
    case 0x8172: case 0x8174: /* (large_text_pc.c's noLineStart's too: … 〕 〉 》) */
    case 0x829F: case 0x82A1: case 0x82A3: case 0x82A5: case 0x82A7: case 0x82C1: case 0x82E1: case 0x82E3:
    case 0x82E5: case 0x82EC:
    case 0x8340: case 0x8342: case 0x8344: case 0x8346: case 0x8348: case 0x8362: case 0x8383: case 0x8385:
    case 0x8387: case 0x838E: case 0x8395: case 0x8396:
        return 1;
    default:
        return 0;
    }
}
