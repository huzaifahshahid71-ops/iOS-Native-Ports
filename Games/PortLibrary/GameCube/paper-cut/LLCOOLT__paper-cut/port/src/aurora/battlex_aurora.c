/* Battle extras on Aurora (port/include/port/battlex.h): the port's items'
 * names and descriptions as game messages, the enemy variants' names and
 * Tattles, the Paper Cut merchant in Rogueport's plaza, and the frame hook
 * that keeps them up to date.
 *
 * The texts are in the menu language, and English online (every player's
 * game draws the same letters: the game's font takes random numbers per
 * letter). The badge maker's names stay on this computer: online they're
 * "Custom Badge 1" and so on. */
#include "port/badge_builder.h"
#include "port/battlex.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/large_text.h"
#include "port/mod_host.h"
#include "port/enemy_variant.h"
#include "port/pm64.h"
#include "port/postgame_extra.h"
#include "port/pm64_enemy.h"
#include "port/pm64_foes.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/stats.h"
#include "port/room_thumbs.h"
#include "port/scrapbook.h"
#include "port/seals.h"
#include "port/pit_return.h"
#include "port/side_jobs.h"
#include "port/tr.h"
#include "battle/battle_monosiri.h"
#include "data/item_data.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_pouch.h"
#include "evt/evt_window.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "evt/evt_story.h"
#include "driver/swdrv.h"
#include "driver/msgdrv.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portPuzzlesRegister(void);
void portBattlexHooks(void);

/* --- texts --- */

/* the menu language's, but English online, and English for Japanese on a
 * release whose font has no Japanese */
static const char* tr(const char* english, int online) {
    if (online || (portTrLanguage() == 5 && PORT_GAME_ID[3] != 'J')) {
        return english;
    }
    /* (a game message: the pick's name is put in once, by msgSearch as it is looked up; portTr's
     * would be swapped back there) */
    return portTrMessage(english); /* (the release's font form: the JP font's own kanji) */
}

/* A page's last line ends where the window's next-page star sits (its bottom right, the <k> wait's): that line
 * leaves the star its room, so no word runs under it (the bubble's other lines, and text with no pages, the
 * whole width). */
#define STAR_COLS 2
static int lineCols(int cols, int pageLines, int lines) {
    return pageLines > 0 && lines >= pageLines ? cols - STAR_COLS : cols;
}

/* A text (UTF-8, before portModsSetMessage makes it the game's) laid out as
 * the game's own messages are: the game's font never wraps, so lines of at
 * most cols columns (a Japanese letter is two; it breaks between letters),
 * and for speech (pageLines > 0) pages of that many lines, each ending in a
 * key wait (<k>, then <p> on a line of its own, as the game's texts have
 * it). The text's own <p> starts a page; its <k> before one, or at its end,
 * is kept; other tags are copied and take no room. One long line ran off
 * the bubble's edge, and a bare <p> without its <k> made no page. */
static void layoutInto(char* o, size_t size, const char* in, int cols, int pageLines) {
    size_t n = 0;
    int line = 0, lines = 1, wait = 0, prevCjk = 0;
    /* A Japanese text written with its words apart (the JP font's own forms: "Paper Cutの　せつめい") keeps them
       apart and breaks only between words, as the JP game's own messages do; one with none breaks between letters */
    const int spaced = strstr(in, "\xE3\x80\x80") != NULL;
    int sep = 0; /* the space before this word: 1 a space, 2 an ideographic one */
#define IDEO_SPACE(p) ((unsigned char)(p)[0] == 0xE3 && (unsigned char)(p)[1] == 0x80 && (unsigned char)(p)[2] == 0x80)
#define PUT(str) (n + strlen(str) + 1 < size ? (memcpy(o + n, str, strlen(str)), n += strlen(str)) : 0)
    /* a line or page break; right after a tag (a <wait 250>) one more: msgAnalize takes a line break right after a
       tag as the tag's own and skips it, so two lines ran into one, past the bubble's edge */
#define BREAK(str) ((n > 0 && o[n - 1] == '>' ? PUT("\n") : 0), PUT(str))
    while (*in != '\0') {
        const char* w = in;
        int width = 0;
        if (*in == ' ' || *in == '\n') {
            in++;
            sep = sep > 0 ? sep : 1;
            continue;
        }
        if (IDEO_SPACE(in)) {
            in += 3; /* an ideographic space: a word's end */
            sep = 2;
            continue;
        }
        if (spaced && *in != '<') {
            /* a word: up to a space, a line break or a tag; a Japanese letter two columns */
            while (*in != '\0' && *in != ' ' && *in != '\n' && *in != '<' && !IDEO_SPACE(in)) {
                if ((unsigned char)*in >= 0xE0) {
                    in++;
                    while ((unsigned char)*in >= 0x80 && (unsigned char)*in < 0xC0) {
                        in++;
                    }
                    width += 2;
                } else {
                    width += ((unsigned char)*in & 0xC0) != 0x80;
                    in++;
                }
            }
            if (width > lineCols(cols, pageLines, lines)) {
                /* a word longer than a line (a whole sentence between two ideographic spaces) ran off the
                   bubble's edge: its letters as an unspaced text's, broken between any two (its space kept) */
                const int gap = line > 0 ? sep : 0;
                if (gap > 0 && line + gap < lineCols(cols, pageLines, lines)) {
                    PUT(gap == 2 ? "\xE3\x80\x80" : " ");
                    line += gap;
                }
                sep = 0;
                in = w;
                width = 0;
            } else {
                const int gap = line > 0 ? sep : 0;
                if (line > 0 && line + gap + width > lineCols(cols, pageLines, lines)) {
                    if (pageLines > 0 && lines >= pageLines) {
                        BREAK("\n<k>\n<p>\n");
                        lines = 1;
                    } else {
                        BREAK("\n");
                        lines++;
                    }
                    line = 0;
                } else if (gap > 0) {
                    PUT(gap == 2 ? "\xE3\x80\x80" : " ");
                    line += gap;
                }
                if (n + (size_t)(in - w) + 1 < size) {
                    memcpy(o + n, w, (size_t)(in - w));
                    n += (size_t)(in - w);
                }
                line += width;
                sep = 0;
                continue;
            }
        }
        if (*in == '<') {
            const char* end = strchr(in, '>');
            const size_t len = end != NULL ? (size_t)(end - in) + 1 : strlen(in);
            if (len == 3 && in[1] == 'k') {
                wait = 1;
            } else if (len == 3 && in[1] == 'p') {
                BREAK("\n<k>\n<p>\n");
                wait = 0;
                line = 0;
                lines = 1;
            } else if (n + len + 1 < size) {
                memcpy(o + n, in, len);
                n += len;
            }
            in += len;
            continue;
        }
        if ((unsigned char)*in >= 0xE0) {
            /* a Japanese letter: a word of its own */
            int k;
            const int seq = (unsigned char)*in >= 0xF0 ? 4 : 3;
            for (k = 0; k < seq && *in != '\0'; k++) { /* (a sequence cut short at the end: not past the NUL) */
                in++;
            }
            while ((unsigned char)*in >= 0x80 && (unsigned char)*in < 0xC0) {
                in++;
            }
            width = 2;
        } else {
            int glued = 0;
            for (;;) {
                const char* start = in;
                int number = 1, digits = 0;
                while (*in != '\0' && *in != ' ' && *in != '\n' && *in != '<' && (unsigned char)*in < 0xE0) {
                    digits += *in >= '0' && *in <= '9';
                    number = number && ((*in >= '0' && *in <= '9') || *in == ',' || *in == '.' || *in == '/');
                    width += ((unsigned char)*in & 0xC0) != 0x80; /* (a letter, not its continuation) */
                    in++;
                }
                /* a number and the word after it on one line ("0 coins"): Jolene's "...send your savings home: 0"
                   ended a page and "coins." began the next (review r62_adfix16) */
                if (glued || in == start || !number || digits == 0 || in[0] != ' ' || (unsigned char)in[1] < 'A' ||
                    (unsigned char)in[1] >= 0xE0 || in[1] == '<') {
                    break;
                }
                glued = 1;
                in++;
                width++;
            }
        }
        {
            const int cjk = (unsigned char)*w >= 0xE0;
            const int gap = line > 0 && !cjk && !prevCjk;
            if (line > 0 && line + gap + width > lineCols(cols, pageLines, lines)) {
                if (pageLines > 0 && lines >= pageLines) {
                    BREAK("\n<k>\n<p>\n");
                    lines = 1;
                } else {
                    BREAK("\n");
                    lines++;
                }
                line = 0;
            } else if (gap) {
                PUT(" ");
                line++;
            }
            if (n + (size_t)(in - w) + 1 < size) {
                memcpy(o + n, w, (size_t)(in - w));
                n += (size_t)(in - w);
            }
            line += width;
            prevCjk = cjk;
        }
    }
    if (wait) {
        PUT("\n<k>");
    }
#undef BREAK
#undef PUT
#undef IDEO_SPACE
    o[n] = '\0';
}

/* --- pages at sentence ends --- */

/* A laid-out piece's size: its lines, its last line's columns, and whether it ran past one page */
typedef struct {
    int lines, lastCols, over;
} LaidSize;

static LaidSize laidSize(const char* in, size_t len, int cols, int pageLines) {
    static char piece[2048], laid[2560];
    LaidSize s = {1, 0, 0};
    const char* p;
    if (len >= sizeof(piece)) {
        len = sizeof(piece) - 1;
    }
    memcpy(piece, in, len);
    piece[len] = '\0';
    layoutInto(laid, sizeof(laid), piece, cols, pageLines);
    s.over = strstr(laid, "<p>") != NULL;
    for (p = laid; *p != '\0';) {
        if (*p == '\n') {
            s.lines++;
            s.lastCols = 0;
            while (*p == '\n') { /* (a tag's extra line break is no line) */
                p++;
            }
        } else if (*p == '<') {
            const char* end = strchr(p, '>');
            p = end != NULL ? end + 1 : p + strlen(p);
        } else {
            if ((unsigned char)*p >= 0xE0) {
                s.lastCols += 2;
            } else if (((unsigned char)*p & 0xC0) != 0x80) {
                s.lastCols++;
            }
            p++;
        }
    }
    return s;
}

/* p starts one of the list's three-byte UTF-8 letters */
static int isAny3(const char* p, const char* list) {
    for (; *list != '\0'; list += 3) {
        if (memcmp(p, list, 3) == 0) {
            return 1;
        }
    }
    return 0;
}

/* (UTF-8's 。 、 」 of the menus' Japanese, as bytes: patterns looked for in text that has them, which is drawn
 * whole in the bundled Noto font, never in the game's, which has none of them) font_chars: off */
#define JP_ENDS "\xE3\x80\x82\xEF\xBC\x81\xEF\xBC\x9F"     /* the JP full stop, ! and ? */
#define JP_CLOSERS "\xE3\x80\x8D\xE3\x80\x8F\xEF\xBC\x89" /* the JP closing quotes and bracket */
#define JP_COMMA "\xE3\x80\x81"
/* font_chars: on */

/* Whether a page may end after the letter ending at text[i] (tags may follow it up to next, the byte after the
 * candidate: a space or the next letter): 2 after a sentence's end (". ! ?", a ": " before a capital, the JP
 * full stop, ! and ?), 1 after a clause's (", ;" and the JP comma), 0 between two words; -1 nowhere. */
static int breakKind(const char* text, size_t i, size_t next, size_t len) {
    const unsigned char after = next < len ? (unsigned char)text[next] : 0;
    const size_t letterEnd = i;
    if (i == 0 || next >= len) {
        return -1;
    }
    /* back over closing quotes and brackets */
    while (i > 0 && (text[i - 1] == '"' || text[i - 1] == '\'' || text[i - 1] == ')')) {
        i--;
    }
    while (i >= 3 && isAny3(text + i - 3, JP_CLOSERS)) {
        i -= 3;
    }
    if (i >= 3 && isAny3(text + i - 3, JP_ENDS)) {
        return 2;
    }
    if (i >= 3 && memcmp(text + i - 3, JP_COMMA, 3) == 0) {
        return 1;
    }
    if (after != ' ' && after != '\n') {
        /* unspaced Japanese: between any two letters */
        return (unsigned char)text[letterEnd - 1] >= 0x80 && after >= 0xE0 ? 0 : -1;
    }
    if (i == 0) {
        return 0;
    }
    {
        size_t j = next, wordStart = i, k;
        unsigned char first;
        int digits = 0, number = 1;
        /* the next word's first letter */
        while (j < len && (text[j] == ' ' || text[j] == '\n')) {
            j++;
        }
        first = j < len ? (unsigned char)text[j] : 0;
        if (first == '"' || first == '\'' || first == '(') {
            first = j + 1 < len ? (unsigned char)text[j + 1] : 0;
        }
        while (wordStart > 0 && text[wordStart - 1] != ' ' && text[wordStart - 1] != '\n') {
            wordStart--;
        }
        switch (text[i - 1]) {
        case '!':
        case '?':
            return first >= 'a' && first <= 'z' ? 0 : 2;
        case '.': {
            /* not an initial ("Zess T."), a title ("Mr.") or a trail-off before a small letter ("Hmm... so") */
            static const char* const kTitles[] = {"Mr", "Mrs", "Ms", "Dr", "St", "Jr", "vs", "Prof", "Gen", "Lt"};
            const size_t word = i - 1 - wordStart;
            size_t t;
            if (first >= 'a' && first <= 'z') {
                return 0;
            }
            if (word == 1 && text[wordStart] >= 'A' && text[wordStart] <= 'Z') {
                return 0;
            }
            for (t = 0; t < sizeof(kTitles) / sizeof(kTitles[0]); t++) {
                if (strlen(kTitles[t]) == word && memcmp(text + wordStart, kTitles[t], word) == 0) {
                    return 0;
                }
            }
            return 2;
        }
        case ':':
            return first >= 'A' && first <= 'Z' ? 2 : 1;
        case ',':
        case ';':
            return 1;
        default:
            break;
        }
        /* a number and the word after it stay together ("0 coins"), as on a line */
        for (k = wordStart; k < letterEnd; k++) {
            digits += text[k] >= '0' && text[k] <= '9';
            number = number && ((text[k] >= '0' && text[k] <= '9') || text[k] == ',' || text[k] == '.' ||
                                text[k] == '/');
        }
        if (number && digits > 0 && first >= 'A' && first < 0x80) {
            return -1;
        }
    }
    return 0;
}

/* the byte after a page break's spaces */
static size_t skipSpaces(const char* text, size_t at, size_t len) {
    while (at < len && (text[at] == ' ' || text[at] == '\n')) {
        at++;
    }
    return at;
}

/* the candidates in text[0..len), outside tags: their offsets and kinds */
#define MAX_BREAKS 512
static int findBreaks(const char* text, size_t len, size_t* at, signed char* kind) {
    const int spaced = strstr(text, "\xE3\x80\x80") != NULL;
    int count = 0;
    size_t i = 0;
    while (i < len && count < MAX_BREAKS) {
        size_t j;
        int k;
        if (text[i] == '<') {
            const char* end = memchr(text + i, '>', len - i);
            i = end != NULL ? (size_t)(end - text) + 1 : len;
            continue;
        }
        i++;
        while (i < len && ((unsigned char)text[i] & 0xC0) == 0x80) {
            i++; /* (a letter's continuation bytes) */
        }
        /* a break after the tags that follow the letter ("Hi!<wait 250> Bye": the wait stays on its page) */
        j = i;
        while (j < len && text[j] == '<') {
            const char* end = memchr(text + j, '>', len - j);
            if (end == NULL) {
                break;
            }
            j = (size_t)(end - text) + 1;
        }
        if (j >= len || (j > i && text[j] != ' ' && text[j] != '\n')) {
            continue;
        }
        k = breakKind(text, i, j, len);
        if (k == 0 && spaced && j < len && (unsigned char)text[j] >= 0xE0 && memcmp(text + j, "\xE3\x80\x80", 3) != 0) {
            continue; /* (a Japanese text with its words apart: between words only, as its lines) */
        }
        if (k >= 0 && (count == 0 || at[count - 1] != j)) {
            at[count] = j;
            kind[count] = (signed char)k;
            count++;
        }
    }
    return count;
}

/* the break between two pages (one more line break after a tag: msgAnalize takes it as the tag's) */
static size_t putPageBreak(char* o, size_t n, size_t size) {
    const char* brk = n > 0 && o[n - 1] == '>' ? "\n\n<k>\n<p>\n" : "\n<k>\n<p>\n";
    if (n + strlen(brk) + 1 < size) {
        memcpy(o + n, brk, strlen(brk));
        n += strlen(brk);
    }
    return n;
}

static size_t putText(char* o, size_t n, size_t size, const char* text) {
    const size_t l = strlen(text);
    if (n + l + 1 < size) {
        memcpy(o + n, text, l);
        n += l;
    }
    o[n] = '\0';
    return n;
}

/* One text with no <p> or <k> of its own, as pages: each page ends where a sentence does (one that ends on
 * the page's line 2 or 3), else at a clause's or the last line's end; the rest of a sentence carried to the
 * next page is never a word or two (the page before gives it a line's end instead). The pages, laid out, to o. */
static void pagesInto(char* o, size_t size, const char* text, int cols, int pageLines) {
    static size_t at[MAX_BREAKS];
    static signed char kind[MAX_BREAKS];
    static char laid[2560], piece[2048];
    const size_t len = strlen(text);
    const int count = findBreaks(text, len, at, kind);
    const int minLines = pageLines >= 3 ? pageLines - 1 : 1;
    size_t pos = skipSpaces(text, 0, len), n = 0;
    o[0] = '\0';
    while (pos < len) {
        size_t end = len, plen;
        if (laidSize(text + pos, len - pos, cols, pageLines).over) {
            int best = -1, clause = -1, fit = -1, i;
            for (i = 0; i < count; i++) {
                LaidSize s;
                if (at[i] <= pos) {
                    continue;
                }
                s = laidSize(text + pos, at[i] - pos, cols, pageLines);
                if (s.over) {
                    break;
                }
                fit = i;
                if (kind[i] == 2 && s.lines >= minLines) {
                    best = i;
                } else if (kind[i] == 1 && s.lines >= minLines) {
                    clause = i;
                }
            }
            if (best < 0) {
                /* no sentence ends on the page: a clause's end, else the last word that fits; then the
                   sentence's rest on the next page at least ~12 columns, pulled down from this page */
                int b = clause >= 0 ? clause : fit;
                if (b >= 0) {
                    int sentEnd = b + 1;
                    while (sentEnd < count && kind[sentEnd] != 2) {
                        sentEnd++;
                    }
                    for (;;) {
                        const size_t from = skipSpaces(text, at[b], len);
                        const size_t to = sentEnd < count ? at[sentEnd] : len;
                        const LaidSize rest = laidSize(text + from, to - from, cols, pageLines);
                        if (rest.lines > 1 || rest.lastCols >= 12 || b == 0 || at[b - 1] <= pos ||
                            laidSize(text + pos, at[b - 1] - pos, cols, pageLines).lines < minLines) {
                            break;
                        }
                        b--;
                    }
                }
                best = b;
            }
            if (best >= 0) {
                end = at[best];
            }
            /* (else one word longer than a page: the plain layout pages it) */
        }
        plen = end - pos < sizeof(piece) ? end - pos : sizeof(piece) - 1;
        memcpy(piece, text + pos, plen);
        piece[plen] = '\0';
        layoutInto(laid, sizeof(laid), piece, cols, pageLines);
        if (n > 0) {
            n = putPageBreak(o, n, size);
        }
        n = putText(o, n, size, laid);
        pos = skipSpaces(text, end, len);
    }
}

/* the text laid out; speech (pageLines > 0) paged at sentence ends, each of the text's own <p> a page */
static const char* gameLayout(const char* in, int cols, int pageLines) {
    static char out[2][2048]; /* (a Japanese letter is three bytes) */
    static char chunk[2048], laid[2048];
    static int which;
    char* o = out[which ^= 1];
    const size_t size = sizeof(out[0]);
    size_t n = 0;
    int wait = 0;
    if (pageLines <= 0) {
        layoutInto(o, size, in, cols, pageLines);
        return o;
    }
    o[0] = '\0';
    for (;;) {
        /* one of the text's own pages, without its <k>s (one after the last <p>: a <k> at the end) */
        const char* p = strstr(in, "<p>");
        const size_t clen = p != NULL ? (size_t)(p - in) : strlen(in);
        size_t c = 0, i;
        wait = 0;
        for (i = 0; i < clen && c + 1 < sizeof(chunk); i++) {
            if (in[i] == '<' && i + 2 < clen && in[i + 1] == 'k' && in[i + 2] == '>') {
                wait = 1;
                i += 2;
                continue;
            }
            chunk[c++] = in[i];
        }
        chunk[c] = '\0';
        pagesInto(laid, sizeof(laid), chunk, cols, pageLines);
        if (n > 0) {
            n = putPageBreak(o, n, size);
        }
        n = putText(o, n, size, laid);
        if (p == NULL) {
            break;
        }
        in = p + 3;
    }
    if (wait) {
        n = putText(o, n, size, "\n<k>");
    }
    return o;
}

/* (port/include/port/postgame_extra.h: the post-game's speech, laid out alike) */
const char* portGameLayout(const char* in, int cols, int pageLines) {
    return gameLayout(in, cols, pageLines);
}

#define DESC_COLS 30   /* an item's description: as the game's (the shops' help, the menus) */
#define SPEECH_COLS 30 /* a speech bubble's line */
#define SPEECH_LINES 3

/* a badge folder's badge's Start menu description (its own tag, battlex_pc.c): the shop's, and with the Lab
 * badge_stall where it came from */
static void setMenuText(int id, const char* desc, int online, int stall) {
    char text[512];
    const int custom = id >= PORT_BADGE_CUSTOM_MIN;
    if (stall) {
        snprintf(text, sizeof(text), "%s %s", desc,
                 tr(custom ? "Your design, folded by the badge folder." : "From the badge folder in Rogueport's plaza.",
                    online));
        desc = text;
    }
    portModsSetMessage(itemDataTable[id].menu_description, gameLayout(desc, DESC_COLS, 0));
}

/* the stall's speech and rows (Lab badge_stall) */
static void setStallTexts(int online) {
    char rows[400], buy[96], fold[128];
    /* (each one copied first: tr's answer may be a buffer the next call reuses) */
    snprintf(buy, sizeof(buy), "%s", tr("Buy badges", online));
    snprintf(fold, sizeof(fold), "%s", tr("Fold two badges into one", online));
    snprintf(rows, sizeof(rows), "<select 0 2 300 999>\n%s\n%s\n%s", buy, fold, tr("Not now", online));
    portModsSetMessage("pc_merchant_rows", rows);
}

static void setItemTexts(int online) {
    int id;
    char buf[96];
    const int stall = portBadgeStallLab();
    for (id = PORT_ITEM_MIN; id < PORT_ITEM_END; id++) {
        const char* name = portItemName(id);
        const char* desc = portItemDescription(id);
        if (id >= PORT_BADGE_CUSTOM_MIN && id < PORT_BADGE_CUSTOM_MIN + PORT_BADGE_CUSTOM_COUNT) {
            const int slot = id - PORT_BADGE_CUSTOM_MIN;
            if (online || name[0] == 0) {
                snprintf(buf, sizeof(buf), tr("Custom Badge %d", online), slot + 1);
                name = buf;
            }
            desc = tr("A badge made with the badge maker: the effects of the badges it was made from.", online);
            portModsSetMessage(itemDataTable[id].name, name);
            portModsSetMessage(itemDataTable[id].description, gameLayout(desc, DESC_COLS, 0));
            setMenuText(id, desc, online, stall);
            continue;
        }
        if (name[0] == 0) {
            continue;
        }
        portModsSetMessage(itemDataTable[id].name, tr(name, online));
        portModsSetMessage(itemDataTable[id].description, gameLayout(tr(desc, online), DESC_COLS, 0));
        if (id >= PORT_BADGE_SET_MIN && id < PORT_BADGE_SET_MIN + PORT_BADGE_SET_COUNT) {
            setMenuText(id, tr(desc, online), online, stall);
        }
    }
#define SPEECH(tag, english) portModsSetMessage(tag, gameLayout(tr(english, online), SPEECH_COLS, SPEECH_LINES))
    SPEECH("pc_merchant_00", "Hey there! I'm a travelling badge folder.<p>Every badge I sell is folded from two or "
                             "three you know, so one does the work of all of them.<p>Take a look!<k>");
    SPEECH("pc_merchant_01", "Come back any time!<k>");
    SPEECH("pc_merchant_02", "Not enough coins, I'm afraid.<k>");
    SPEECH("pc_merchant_03", "You can't carry any more badges!<k>");
    SPEECH("pc_merchant_04", "Thanks! Fold it with care.<p>Anything else?<k>");
    SPEECH("pc_merchant_05", "Sorry, I'm all sold out for now.<k>");
    /* the stall (Lab badge_stall): his own folds, your designs, and two of yours folded into one */
    SPEECH("pc_merchant_10", "Hey there! I'm the badge folder.<p>I sell my own folds and the badges you design, and "
                             "I can fold two of your badges into one.<p>What'll it be?<o>");
    SPEECH("pc_merchant_11", "Pick two from your badges and I'll fold them!<k>");
#undef SPEECH
    setStallTexts(online);
}

/* text is UTF-8 (else the JP release's Shift-JIS: a Japanese Paper Mario 64 ROM's) */
static int utf8Text(const char* text) {
    const unsigned char* p = (const unsigned char*)text;
    while (*p != 0) {
        int more = *p < 0x80 ? 0 : (*p & 0xE0) == 0xC0 ? 1 : (*p & 0xF0) == 0xE0 ? 2 : (*p & 0xF8) == 0xF0 ? 3 : -1;
        if (more < 0 || (more > 0 && *p < 0xC2)) {
            return 0;
        }
        for (p++; more > 0; more--, p++) {
            if ((*p & 0xC0) != 0x80) {
                return 0;
            }
        }
    }
    return 1;
}

/* A Tattle as the battle's message. Plain text (no message tags: Paper Mario 64's own from the player's ROM, a shared
 * code's) was set as it was, its lines its own box's and never a page: every line in one box, the fourth on running
 * off the bottom of the bubble (a player's report, on every PM64 enemy). Laid out as the game's Tattles are: a blank
 * line (PM64's next page) a page of its own, lines of the bubble's 30 columns, pages of three, a key wait at the end.
 * The JP release's Shift-JIS keeps its own lines (the layout reads UTF-8), its blank lines pages; the page guard
 * (msgdrv.c portMsgPageGuard) splits a page of more than three. A Tattle with tags is laid out already. */
static const char* tattleLayout(const char* tattle) {
    static char buf[1600];
    size_t o = 0;
    const char* p;
    const int utf8 = tattle != NULL && utf8Text(tattle);
    if (tattle == NULL || tattle[0] == 0) {
        return tattle;
    }
    if (strchr(tattle, '<') != NULL) {
        /* (a Tattle written with its pages but no lines, "That's %s, from Paper Mario.<p>Max HP is %d.<k>": its
           bare <p> made no page; laid out. One with its lines is the game's already) */
        return strchr(tattle, '\n') == NULL && utf8 ? gameLayout(tattle, SPEECH_COLS, SPEECH_LINES) : tattle;
    }
    for (p = tattle; *p != 0 && o + 16 < sizeof(buf); p++) {
        if (p[0] == '\n' && p[1] == '\n') {
            while (p[1] == '\n') {
                p++;
            }
            if (p[1] != 0) {
                const char* page = utf8 ? "<p>" : "\n<k>\n<p>\n";
                memcpy(buf + o, page, strlen(page));
                o += strlen(page);
            }
        } else {
            buf[o++] = *p;
        }
    }
    while (o > 0 && (buf[o - 1] == '\n' || buf[o - 1] == ' ')) {
        o--;
    }
    memcpy(buf + o, "<k>", 4);
    return utf8 ? gameLayout(buf, SPEECH_COLS, SPEECH_LINES) : buf;
}

/* tests ($TTYD_MSG_PAGES_CHECK=1): every Paper Mario 64 enemy's and boss's Tattle from the player's ROM, as the
 * battle shows it, measured with the game's font: "[msg pages] check: ..." a line each that doesn't fit, and one
 * for all (once a launch, the first time a variant's texts are set: the ROM is read by then) */
static void tattlesCheck(void) {
    static int sDone;
    static const char kTag[] = "pc_msg_pages_check";
    char text[1024];
    int i, n = 0, bad = 0, cut = 0;
    if (sDone || getenv("TTYD_MSG_PAGES_CHECK") == NULL || portPm64Linked() == PM64_NONE) {
        return;
    }
    sDone = 1;
    for (i = 0; i < portPm64EnemyCount() + portPm64BossEntryCount(); i++) {
        const int boss = i >= portPm64EnemyCount();
        const char* shown;
        int over;
        if (boss) {
            portPm64BossEntryTattle(i - portPm64EnemyCount(), text, (int)sizeof(text));
        } else {
            PortEnemyVariant v;
            if (!portPm64EnemyVariant(i, &v)) {
                continue;
            }
            snprintf(text, sizeof(text), "%s", v.tattle);
            cut += strlen(v.tattle) + 1 >= sizeof(v.tattle); /* (the variant's room: a Tattle cut short) */
        }
        if (text[0] == 0) {
            continue;
        }
        portModsSetMessage(kTag, tattleLayout(text));
        shown = msgSearch(kTag);
        over = portMsgPagesOverflow(shown);
        n++;
        if (over != 0) {
            bad++;
            printf("[msg pages] check: %s %s's Tattle %s\n", boss ? "PM64 boss" : "PM64 enemy",
                   boss ? portPm64BossEntryEnglish(i - portPm64EnemyCount()) : portPm64EnemyInfo(i)->english,
                   over > 0 ? "overflows the window" : "can't be measured");
        }
    }
    portModsSetMessage(kTag, NULL);
    printf("[msg pages] check: %d PM64 Tattles, %d overflow, %d cut short by the variant's room\n", n, bad, cut);
    fflush(stdout);
}

void portBattlexVariantTexts(int kind, const char* name, const char* tattle) {
    TattleEntry* t = battleGetUnitMonosiriPtr(kind);
    tattlesCheck();
    if (t == NULL) {
        return;
    }
    /* (none: the kind's own again. A kind of Paper Cut's own keeps its name and Tattle in the post-game's lists
       (Prince Mush's "pc_un_mush", the Pit's Whacka): those are set again, never left cleared, or the bout read
       "missing 'pc_un_mush'" as his tinted variant spawned with no name of its own, b2_prince_mush) */
    if (t->enemyTag != NULL) {
        if (name != NULL && name[0] != 0) {
            portModsSetMessage(t->enemyTag, name);
        } else if (!portPgRestoreText(t->enemyTag)) {
            portModsSetMessage(t->enemyTag, NULL);
        }
    }
    if (t->tattleBtlTag != NULL) {
        if (tattle != NULL && tattle[0] != 0) {
            portModsSetMessage(t->tattleBtlTag, tattleLayout(tattle));
        } else if (!portPgRestoreText(t->tattleBtlTag)) {
            portModsSetMessage(t->tattleBtlTag, NULL);
        }
    }
}

/* --- the merchant: a Toad by the plaza's fountain, while there's stock --- */

USER_FUNC(evt_pc_merchant_stock) {
    int stock[64];
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portMerchantStock(stock, 64));
    return EVT_RETURN_DONE;
}

#define MERCHANT "pc_merchant"

/* out: 1 the stall offers folding too (Lab badge_stall, combining open) */
USER_FUNC(evt_pc_merchant_folds) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portBadgeStallOn());
    return EVT_RETURN_DONE;
}

/* "Fold two badges into one": the Start menu's Badges tab with the builder, once the talk is over */
USER_FUNC(evt_pc_merchant_fold) {
    (void)event;
    (void)isFirstCall;
    portBadgeStallRequest();
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(merchant_talk)
    CALL(evt_pc_merchant_folds, LW(9))
    IF_INT_EQUAL(LW(9), 1)
        CALL(evt_msg_print, 0, STRING("pc_merchant_10"), 0, STRING(MERCHANT))
        CALL(evt_msg_select, 0, STRING("pc_merchant_rows"))
        CALL(evt_msg_continue)
        IF_INT_EQUAL(LW(0), 1)
            CALL(evt_msg_print, 0, STRING("pc_merchant_11"), 0, STRING(MERCHANT))
            CALL(evt_pc_merchant_fold)
            RETURN
        END_IF
        IF_INT_EQUAL(LW(0), 2)
            CALL(evt_msg_print, 0, STRING("pc_merchant_01"), 0, STRING(MERCHANT))
            RETURN
        END_IF
    ELSE
        CALL(evt_msg_print, 0, STRING("pc_merchant_00"), 0, STRING(MERCHANT))
    END_IF
    CALL(evt_win_coin_on, 0, LW(8))
    LABEL(0)
    CALL(evt_pc_merchant_stock, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_win_coin_off, LW(8))
        CALL(evt_msg_print, 0, STRING("pc_merchant_05"), 0, STRING(MERCHANT))
        RETURN
    END_IF
    CALL(evt_win_other_select, PORT_SELECT_MERCHANT)
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_win_coin_off, LW(8))
        CALL(evt_msg_print, 0, STRING("pc_merchant_01"), 0, STRING(MERCHANT))
        RETURN
    END_IF
    CALL(evt_pouch_get_coin, LW(0))
    IF_INT_LESS(LW(0), LW(3))
        CALL(evt_msg_print, 0, STRING("pc_merchant_02"), 0, STRING(MERCHANT))
        GOTO(0)
    END_IF
    CALL(evt_pouch_add_item, LW(1), LW(0))
    IF_INT_EQUAL(LW(0), -1)
        CALL(evt_win_coin_off, LW(8))
        CALL(evt_msg_print, 0, STRING("pc_merchant_03"), 0, STRING(MERCHANT))
        RETURN
    END_IF
    MULTIPLY(LW(3), -1)
    CALL(evt_pouch_add_coin, LW(3))
    CALL(evt_win_coin_wait, LW(8))
    CALL(evt_msg_print, 0, STRING("pc_merchant_04"), 0, STRING(MERCHANT))
    GOTO(0)
    RETURN
EVT_END()

static NpcSetupInfo sMerchantSetup[] = {
    {
        MERCHANT,                                                                // name
        NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_MOVE_ANIM | NPC_FLAG_TALK_ANIM, // flags
        0,                                                                       // reactionFlags
        NULL,                                                                    // initEvent
        NULL,                                                                    // regularEvent
        merchant_talk,                                                           // talkEvent
    },
    {NULL},
};

/* Rogueport's plaza (gor_01): a Toad ("キノピオ" in the game's Shift-JIS) */
static EVT_BEGIN(merchant_spawn)
    CALL(evt_npc_entry, STRING(MERCHANT), STRING("c_kinopio"))
    CALL(evt_npc_set_tribe, STRING(MERCHANT), STRING("\x83\x4C\x83\x6D\x83\x73\x83\x49"))
    /* (the plaza's west half before the curb, beside the stalls but not in them: at -235 0 160 he stood inside the
       first stall's seller, ロテン１ at -239 0 150, placement rows place_gor_01) */
    CALL(evt_npc_set_position, STRING(MERCHANT), -330, 0, 180)
    CALL(evt_npc_set_ry, STRING(MERCHANT), 90)
    CALL(evt_npc_setup, PTR(sMerchantSetup))
    CALL(evt_npc_set_anim, STRING(MERCHANT), STRING("S_1"))
    RETURN
EVT_END()

static int sMerchantAsked;
static char sMerchantMap[16];

static void merchantFrame(void) {
    int stock[64];
    if (seqGetSeq() != SEQ_GAME || gp->inBattle || strcmp(gp->currentMapName, "gor_01") != 0) {
        sMerchantMap[0] = 0;
        sMerchantAsked = 0;
        return;
    }
    /* once the prologue's done (the plaza's scenes are over), and while there's stock */
    if (sMerchantAsked) {
        /* the badge set turned off in the room (nothing left to sell): gone at once, and back if it's on again */
        NpcEntry* npc = npcNameToPtr_NoAssert(MERCHANT);
        if (npc != NULL && marioChkCtrl() && portMerchantStock(stock, 64) == 0 && !portBadgeStallOn()) {
            npcDeleteGroup(npc);
            sMerchantAsked = 0;
            printf("[battlex] badge merchant in gor_01: none left to sell, gone\n");
        }
        return;
    }
    /* (with the Lab badge_stall he's there for the folding too, nothing to sell or not) */
    if (swByteGet(0) < STORY_STG1_00_PETAL_MEADOWS || (portMerchantStock(stock, 64) == 0 && !portBadgeStallOn())) {
        return;
    }
    if (npcNameToPtr_NoAssert(MERCHANT) == NULL) {
        evtEntry(merchant_spawn, 10, 0);
        printf("[battlex] badge merchant in gor_01: %d badges\n", portMerchantStock(stock, 64));
    }
    sMerchantAsked = 1;
}

/* --- the frame --- */

static void frameHook(void) {
    static int sLang = -1, sOnline = -1, sStall = -1;
    static unsigned sChanges = ~0u;
    const int lang = portTrLanguage();
    const int stall = portBadgeStallLab();
    /* (replays too: the playback's machine has its own language and badges.txt) */
    const int online = portReplayActive();
    const unsigned changes = portBattlexRefresh();
    if (lang != sLang || online != sOnline || changes != sChanges || stall != sStall) {
        sStall = stall;
        sLang = lang;
        sOnline = online;
        sChanges = changes;
        setItemTexts(online);
    }
    merchantFrame();
    if (!gp->inBattle) {
        portBattleGradesSave();
    }
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portBattlexInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portItemsInit();
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portPuzzlesRegister();
    portBattlexHooks();
    portRecapInit(); /* the battle recap and the lifetime stats (port/include/port/stats.h) */
    portScrapbookInit(); /* the Scrapbook and the Adventure in numbers (port/include/port/scrapbook.h) */
    portSealsInit(); /* challenge seals (port/include/port/seals.h) */
    portPitReturnInit(); /* back to your Pit floor (port/include/port/pit_return.h) */
    portSideJobsInit(); /* side jobs in the world (port/include/port/side_jobs.h) */
    portRoomThumbsInit(); /* the rooms' small pictures for fast travel's map (port/include/port/room_thumbs.h) */
    portBadgeBuilderInit(); /* the badge builder's combined badges (port/include/port/badge_builder.h) */
}

/* --- the Enemy maker's variants in every battle --- */

#include "port/enemy_variant.h"
#include "port/pm64_enemy.h"
#include "port/pm64_foes.h"
#include "battle/battle.h"
#include "driver/msgdrv.h"

static PortEnemyVariant sUser[PORT_VARIANT_ARMED_MAX];
static int sUserCount;
static int sUserLock; /* __atomic */

void portBattlexSetUserVariants(const PortEnemyVariant* list, int count) {
    count = count < 0 ? 0 : count > PORT_VARIANT_ARMED_MAX ? PORT_VARIANT_ARMED_MAX : count;
    while (__atomic_test_and_set(&sUserLock, __ATOMIC_ACQUIRE)) {
    }
    if (count > 0) {
        memcpy(sUser, list, sizeof(PortEnemyVariant) * (size_t)count);
    }
    sUserCount = count;
    __atomic_clear(&sUserLock, __ATOMIC_RELEASE);
}

/* Btl_UnitSetup, before: the units are made from the armed variants */
static int unitSetupPre(BOOL* result, BattleWork** wp) {
    const PortEnemyVariant* armed;
    int* on = portSettingsDeclare("enemy_variants", 0, 0, 1);
    (void)result;
    (void)wp;
    /* (not in replays: the list is this player's enemies.txt) */
    if (on == NULL || *on == 0 || portReplayActive() || portEnemyVariantArmed(&armed) > 0) {
        return 0;
    }
    while (__atomic_test_and_set(&sUserLock, __ATOMIC_ACQUIRE)) {
    }
    if (sUserCount > 0) {
        /* a Paper Mario 64 enemy's numbers follow where it's met (port/include/port/pm64_enemy.h): a mode's depth,
           else the story's chapter; the player's own changes on top */
        PortEnemyVariant list[PORT_VARIANT_ARMED_MAX];
        int depth = -1, i;
        if (portPm64ModeNow(&depth) == PM64_MODE_NONE && gp != NULL) {
            depth = portPm64FoesChapter(gp->currentMapName);
        }
        memcpy(list, sUser, sizeof(PortEnemyVariant) * (size_t)sUserCount);
        for (i = 0; i < sUserCount; i++) {
            portPm64EnemyDepthAdjust(&list[i], depth);
        }
        portEnemyVariantArm(list, sUserCount);
        printf("[battlex] my enemies: %d armed (depth %d)\n", sUserCount, depth);
    }
    __atomic_clear(&sUserLock, __ATOMIC_RELEASE);
    return 0;
}

const char* portBattlexEnemyName(int kind, char* out, int size) {
    const TattleEntry* t = kind > 0 && kind < UNIT_MAX ? battleGetUnitMonosiriPtr(kind) : NULL;
    const char* text;
    int n = 0;
    out[0] = 0;
    if (t == NULL || t->enemyTag == NULL || gp == NULL || (text = msgSearch(t->enemyTag)) == NULL ||
        PORT_GAME_ID[3] == 'J') {
        return out;
    }
    for (; *text != '\0' && n < size - 3; text++) {
        const unsigned char c = (unsigned char)*text;
        if (c == '<') { /* a control tag */
            while (*text != '\0' && *text != '>') {
                text++;
            }
            if (*text == '\0') {
                break;
            }
            continue;
        }
        if (c < 0x80) {
            out[n++] = (char)c;
        } else { /* Latin-1 to UTF-8 */
            out[n++] = (char)(0xC0 | (c >> 6));
            out[n++] = (char)(0x80 | (c & 0x3F));
        }
    }
    out[n] = 0;
    return out;
}

void portBattlexHooks(void) {
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
}
