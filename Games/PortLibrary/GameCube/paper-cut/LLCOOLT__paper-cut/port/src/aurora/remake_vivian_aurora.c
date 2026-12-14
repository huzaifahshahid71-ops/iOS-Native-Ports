/* Vivian's lines as in the remake (port/include/port/remake_vivian.h; GitHub #99).
 *
 * In the Japanese release Vivian is a trans woman, said there through jokes at her expense; the US and European
 * releases changed those lines, and the 2024 remake rewrote them again, respectfully. With the setting on and the
 * player's own remake linked, the lines the remake changed about her are read from its text (remake_text.h: the
 * file in memory, never kept) in the game's text language and set by tag through portModsSetMessage, as
 * Hooktail's frogs are (restorations_aurora.c), so Play as and the mods' texts work on them as on the disc's.
 * Without a linked remake, or if it lacks one of them, the disc's lines stay: Paper Cut writes none of its own.
 *
 * The remake's control tags become the game's: a wait (System 1.0, milliseconds), the key wait (1.5), a page
 * break (0.4), big shaking letters (3.7, a scale: above 1 opens, 1 closes) and a battle number (3.13, its first
 * parameter which: 0 HP, 1 Attack, 2 Defense); its X button's glyph (U+E0E2) the game's X icon; anything else
 * (colours, ruby, voices, its other glyphs) left out. Its line breaks, made for its wider windows, are laid out
 * again for the game's. */
#include "port/remake_vivian.h"
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#include "port/remake_music.h"
#include "port/remake_names.h"
#include "port/remake_text.h"
#include "port/settings.h"
#include "port/tr.h"
#include "driver/msgdrv.h"
#include "mario/mariost.h"
#include "version.h"

#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>

enum { kSpeech, kLog, kMenu };

typedef struct VivianText {
    const char* tag;
    const char* remakeFile; /* the remake's file with the same label */
    int kind;               /* kSpeech: a bubble (30 columns, 3 lines a page); kLog: the Tattle Log's page (the
                               disc's own two lines of numbers, then the text); kMenu: the party menu's description */
    const char* lead;       /* the GameCube message's window tag the remake's text has no need of */
    signed char stats[3];   /* the remake's numbers in the text (HP, Attack, Defense): the GameCube battle's */
} VivianText;

static const VivianText kTexts[] = {
    /* the Shadow Sirens' first meeting (Boggly Woods): the whole exchange, so it reads as one translation */
    {"stg2_win_e07_02_02", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_03", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_04", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_05_kur", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_05_nok", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_06", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_07", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_08", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_09", "win", kSpeech, "", {-1, -1, -1}},
    {"stg2_win_e07_02_10", "win", kSpeech, "", {-1, -1, -1}},
    /* Goombella's Tattle in that fight, the Tattle Log and the party menu */
    {"btl_hlp_vivian", "#h66a304d75ba4bbeb", kSpeech, "", {10, 1, 0}},
    {"menu_enemy_112", "#h66a304d75ba4bbeb", kLog, "", {10, 1, 0}},
    {"msg_menu_party_vivi", "global", kMenu, "", {-1, -1, -1}},
    /* Vivian in Twilight Town, and the epilogue's letter about her */
    {"stg4_usu_121", "usu", kSpeech, "", {-1, -1, -1}},
    {"ep_41", "epilogue", kSpeech, "<housou>", {-1, -1, -1}},
};
#define TEXT_COUNT ((int)(sizeof(kTexts) / sizeof(kTexts[0])))
#define TEXT_SIZE 1400

#define LOG_COLS 28  /* the Tattle Log's and the party menu's lines (the game's own run to 28-30) */
#define MENU_COLS 27 /* (the button's picture takes no room in the layout: two letters' worth) */

static int sSource; /* portRemakeVivianSource */
static int sLinked; /* portRemakeVivianLinked */
static Uint64 sLinkedAt;

/* --- the remake's lines ---------------------------------------------------------------------------------- */

typedef struct TagState {
    const VivianText* text;
    int dynamic; /* a <dynamic> open */
} TagState;

static int remakeTag(void* user, int close, int group, int type, const unsigned char* params, int size, char* out,
                     size_t outSize) {
    TagState* st = (TagState*)user;
    if (close) {
        return 0;
    }
    if (group == 1 && type == 0 && size >= 4) {
        const unsigned ms = params[0] | params[1] << 8 | params[2] << 16 | (unsigned)params[3] << 24;
        return snprintf(out, outSize, "<wait %u>", ms);
    }
    if (group == 1 && type == 5) {
        return snprintf(out, outSize, "<k>");
    }
    if (group == 0 && type == 4) {
        return snprintf(out, outSize, "<p>");
    }
    if (group == 3 && type == 7 && size >= 4) {
        float scale;
        memcpy(&scale, params, 4); /* (little-endian, as the file) */
        if (scale > 1.01f && !st->dynamic) {
            st->dynamic = 1;
            return snprintf(out, outSize, "<dynamic 3>");
        }
        if (scale <= 1.01f && st->dynamic) {
            st->dynamic = 0;
            return snprintf(out, outSize, "</dynamic>");
        }
        return 0;
    }
    if (group == 3 && type == 13 && size >= 1 && params[0] < 3 && st->text->stats[params[0]] >= 0) {
        return snprintf(out, outSize, "%d", st->text->stats[params[0]]);
    }
    return 0;
}

/* the remake's text made the game's: its line breaks as spaces (none in Chinese or Japanese), runs of spaces as
 * one, its X button's glyph (U+E0E2, EE 83 A2) as the game's X icon, its other private glyphs (U+E000..U+F8FF)
 * left out */
static void tidy(const char* in, char* out, size_t size, int cjk, int speech) {
    /* (the X as the game writes it where it is drawn: a bubble's (msgdrv.c) "0.5 -20 35 -10", the menus' and the
       Tattle Log's (fontmgr.c) "0.45 0 3 2"; the menus' in a bubble drew a line low, over the next line's words) */
    const char* icon = speech ? "<icon PAD_X_ON 0.5 -20 35 -10>" : "<icon PAD_X_ON 0.45 0 3 2>";
    const size_t iconLen = strlen(icon);
    size_t n = 0;
    const unsigned char* p;
    for (p = (const unsigned char*)in; *p != '\0' && n + iconLen + 1 < size;) {
        if (p[0] == 0xEE && p[1] == 0x83 && p[2] == 0xA2) {
            memcpy(out + n, icon, iconLen);
            n += iconLen;
            p += 3;
            continue;
        }
        if ((p[0] == 0xEE || (p[0] == 0xEF && p[1] < 0xA4)) && p[1] >= 0x80 && p[2] >= 0x80) {
            p += 3;
            continue;
        }
        if (*p == '\n') {
            p++;
            if (!cjk && n > 0 && out[n - 1] != ' ') {
                out[n++] = ' ';
            }
            continue;
        }
        if (*p == ' ' && n > 0 && out[n - 1] == ' ') {
            p++;
            continue;
        }
        out[n++] = (char)*p++;
    }
    while (n > 0 && out[n - 1] == ' ') {
        n--;
    }
    out[n] = '\0';
}

/* every text from the remake in language lang into out[i] (UTF-8, the game's tags); 0 if one is missing */
static int remakeTexts(int lang, char out[][TEXT_SIZE]) {
    static char raw[TEXT_SIZE];
    int i;
    if (portRemakeTextLangFolder(lang) == NULL) {
        return 0;
    }
    for (i = 0; i < TEXT_COUNT; i++) {
        PortRemakeMsbt* m = portRemakeMsbtLoad(lang, rtNameOf(kTexts[i].remakeFile));
        TagState st = {&kTexts[i], 0};
        const int index = m != NULL ? portRemakeMsbtFind(m, kTexts[i].tag) : -1;
        const int n = index >= 0 ? portRemakeMsbtTextEx(m, index, PORT_REMAKE_TAGS_DROP, remakeTag, &st, raw,
                                                        sizeof(raw) - 16)
                                 : -1;
        portRemakeMsbtFree(m);
        if (n <= 0 || n >= (int)sizeof(raw) - 16) {
            printf("[vivian] the remake has no usable %s in %s: the disc's lines\n", kTexts[i].tag,
                   portRemakeTextLangFolder(lang));
            fflush(stdout);
            return 0;
        }
        if (st.dynamic) {
            strcat(raw, "</dynamic>");
        }
        snprintf(out[i], TEXT_SIZE, "%s", kTexts[i].lead);
        tidy(raw, out[i] + strlen(out[i]), TEXT_SIZE - strlen(out[i]),
             lang == PORT_REMAKE_LANG_JA || lang == PORT_REMAKE_LANG_ZH_CN || lang == PORT_REMAKE_LANG_ZH_TW,
             kTexts[i].kind == kSpeech);
    }
    return 1;
}

/* --- setting them ---------------------------------------------------------------------------------------- */

/* the disc's Tattle Log entry's first two lines (its numbers, in the disc's own words) as UTF-8 into out; 0 if
 * the message isn't there yet (the global file is read at start) */
static int logHeader(char* out, size_t size) {
    char utf8[TEXT_SIZE];
    char* cut;
    int lines = 0;
    if (!portMsgHas("menu_enemy_112")) {
        return 0;
    }
    portTextFromGame(msgSearch("menu_enemy_112"), utf8, sizeof(utf8));
    for (cut = utf8; *cut != '\0'; cut++) {
        if (*cut == '\n' && ++lines == 2) {
            break;
        }
    }
    *cut = '\0';
    snprintf(out, size, "%s\n", utf8);
    return 1;
}

#define SPEECH_COLS 28 /* a bubble's line (30), less the next-page star's room on any line that may end a page */
#define SPEECH_LINES 3

/* A speech's remake text in the game's bubbles: each of the remake's own pages (its "<k><p>") wrapped for the
 * bubble's width; one that no longer fits a bubble's three lines is split into as few pages as it needs, its
 * lines shared out evenly (four lines two and two, five three and two), so no page holds a lone last word (the
 * remake's lines, wider than the GameCube's, left "you?!" alone on a page). Each page ends in the game's key wait
 * ("<k>" and "<p>" each on a line of its own, as the game's texts and portGameLayout's: "...\n<k>\n<p>\n...";
 * a bare "<k>" at a line's end ran the next page on, "hee!Those"). */
static const char* speechPages(const char* text) {
    static char out[TEXT_SIZE * 2];
    char seg[TEXT_SIZE];
    size_t n = 0;
    const char* p = text;
    out[0] = '\0';
    while (*p != '\0') {
        const char* brk = strstr(p, "<p>");
        const size_t len = brk != NULL ? (size_t)(brk - p) : strlen(p);
        char lines[16][TEXT_SIZE / 4];
        char laid[TEXT_SIZE * 2];
        char* line;
        int count = 0, pages, base, extra, i, k;
        snprintf(seg, sizeof(seg), "%.*s", (int)(len < sizeof(seg) ? len : sizeof(seg) - 1), p);
        p = brk != NULL ? brk + 3 : p + len;
        /* (the page's own key wait: put back below, after its last line) */
        for (i = (int)strlen(seg); i >= 3 && strcmp(seg + i - 3, "<k>") == 0; i = (int)strlen(seg)) {
            seg[i - 3] = '\0';
        }
        if (seg[0] == '\0') {
            continue;
        }
        snprintf(laid, sizeof(laid), "%s", portGameLayout(seg, SPEECH_COLS, 0));
        for (line = strtok(laid, "\n"); line != NULL && count < 16; line = strtok(NULL, "\n")) {
            snprintf(lines[count++], sizeof(lines[0]), "%s", line);
        }
        if (count == 0) {
            continue;
        }
        pages = (count + SPEECH_LINES - 1) / SPEECH_LINES;
        base = count / pages;
        extra = count % pages;
        for (i = 0, k = 0; i < pages; i++) {
            const int take = base + (i < extra ? 1 : 0);
            int j;
            if (n > 0) {
                n += (size_t)snprintf(out + n, sizeof(out) - n, "\n<p>\n");
            }
            for (j = 0; j < take && k < count && n < sizeof(out); j++, k++) {
                n += (size_t)snprintf(out + n, sizeof(out) - n, j > 0 ? "\n%s" : "%s", lines[k]);
            }
            if (n < sizeof(out)) {
                n += (size_t)snprintf(out + n, sizeof(out) - n, "\n<k>"); /* (a line of its own, as the game's) */
            }
        }
        if (n >= sizeof(out)) {
            break;
        }
    }
    return out;
}

static void setText(const VivianText* t, const char* text, const char* header) {
    char page[TEXT_SIZE + 256];
    if (t->kind == kSpeech) {
        portModsSetMessage(t->tag, speechPages(text));
    } else if (t->kind == kLog) {
        snprintf(page, sizeof(page), "%s", header);
        strncat(page, portGameLayout(text, LOG_COLS, 0), sizeof(page) - 1 - strlen(page));
        portModsSetMessage(t->tag, page);
    } else {
        portModsSetMessage(t->tag, portGameLayout(text, MENU_COLS, 0));
    }
}

int portRemakeVivianLinked(void) {
    const Uint64 now = SDL_GetTicks();
    if (sLinkedAt == 0 || now - sLinkedAt > 1000) {
        /* (the folder's own messages; the reader keeps what it found, so a folder linked since is looked for anew) */
        char path[1024];
        const int was = sLinked;
        sLinked = portRemakeFolderFile(rtNameOf("msg/#h8530e5db004c5d3d/global.msbt"), path, sizeof(path)) ||
                  portRemakeFolderFile("msg/EU_English/global.msbt", path, sizeof(path)) ||
                  portRemakeFolderFile(rtNameOf("msg/#h2b0a03e9748b7872/global.msbt"), path, sizeof(path));
        if (sLinked && !was && sLinkedAt != 0) {
            portRemakeTextReset();
        }
        sLinkedAt = now;
    }
    return sLinked;
}

int portRemakeVivianSource(void) {
    return sSource;
}

static void clearAll(void) {
    int i;
    for (i = 0; i < TEXT_COUNT; i++) {
        portModsSetMessage(kTexts[i].tag, NULL);
    }
}

void portRemakeVivianFrame(void) {
    static int sKey = -1;
    static char sRemake[TEXT_COUNT][TEXT_SIZE];
    int* v = portSettingsDeclare(PORT_REMAKE_VIVIAN_KEY, 0, 0, 1);
#if VERSION <= VERSION_JP
    const int lang = PORT_REMAKE_LANG_JA;
#else
    const int lang = gp != NULL ? (int)gp->language : PORT_REMAKE_LANG_EN; /* (the game's numbers are the reader's) */
#endif
    const int on = v != NULL && *v != 0;
    const int linked = on && portRemakeVivianLinked();
    /* (the names made since: the language's folder looked for again, remake_text_pc.c, and the texts with it) */
    const int key = on ? 1 + linked * 2 + rtNamesReady() * 4 + lang * 8 : 0;
    char header[256];
    int i;
    if (key == sKey) {
        return;
    }
    if (!on || !linked) {
        sKey = key;
        clearAll();
        sSource = on ? 2 : 0;
        return;
    }
    if (!rtNamesReady()) {
        /* (a first launch with the remake linked: its names still being made, the language's folder not known
           yet. The disc's lines meanwhile, nothing concluded; the key changes once they are ready) */
        sKey = key;
        clearAll();
        sSource = 0;
        return;
    }
    clearAll(); /* (the disc's own first: the Tattle Log's numbers are read from it) */
    if (!logHeader(header, sizeof(header))) {
        return; /* (tried again next frame) */
    }
    sKey = key;
    if (!remakeTexts(lang, sRemake)) {
        sSource = 3;
        return;
    }
    for (i = 0; i < TEXT_COUNT; i++) {
        setText(&kTexts[i], sRemake[i], header);
    }
    sSource = 1;
    { /* (the message folder by its key: rows match keys) */
        char k[20];
        const char* folder = portRemakeTextLangFolder(lang);
        printf("[vivian] %d texts from the remake (%s)\n", TEXT_COUNT,
               folder == NULL || rtNameHasKey(folder) ? (folder != NULL ? folder : "?") : rtNameKey(folder, k));
    }
    fflush(stdout);
}
