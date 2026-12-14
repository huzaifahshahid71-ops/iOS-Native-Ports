/* Large text (port/include/port/large_text.h): the game's text rewrapped for bigger letters, for the
 * message windows (src/driver/msgdrv.c) and the Start menu's help box (src/window/win_root.c). Text in,
 * text out: no game state. */
#include "port/large_text.h"
#include "port/labs.h"
#include "port/settings.h"
#include "port/statesync.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

float portLargeTextScale(void) {
    static const float kScale[] = {1.0f, 1.25f, 1.5f, 1.75f, 2.0f};
    static int* sValue; /* (asked for often a frame: the Settings tab's rows) */
    if (sValue == NULL) {
        sValue = portSettingsDeclare("large_text", 0, 0, 4); /* (its row: port/settings/features/large_text.cpp) */
    }
    return *sValue > 0 && *sValue <= 4 && portLabOn("large_text") ? kScale[*sValue] : 1.0f;
}

float portLargeTextMessages(void) {
    return portStateSyncOn() ? 1.0f : portLargeTextScale();
}

/* the tags that place, size or lay out text themselves: such a message is left as it is */
int portLargeTextMsgFits(const char* text) {
    static const char* const kNo[] = {"pos",   "wpos",   "select", "scaleX", "center", "r",     "small",
                                      "plate", "kanban", "diary",  "housou", "clear",  "anim",  "paper"};
    const char* p = text;
    while (p != NULL && (p = strchr(p, '<')) != NULL) {
        const char* end = strchr(p, '>');
        size_t n = 0, i;
        if (end == NULL) {
            return 0;
        }
        p++;
        while (p + n < end && p[n] != ' ') {
            n++;
        }
        for (i = 0; i < sizeof(kNo) / sizeof(kNo[0]); i++) {
            if (strlen(kNo[i]) == n && strncmp(p, kNo[i], n) == 0) {
                return 0;
            }
        }
        p = end + 1;
    }
    return 1;
}

/* a Shift-JIS letter no line starts with: closing punctuation, the long vowel mark, small kana */
static int noLineStart(unsigned code) {
    static const unsigned short kNo[] = {
        0x8141, 0x8142, 0x8143, 0x8144, 0x8145, 0x8146, 0x8147, 0x8148, 0x8149, 0x815B, 0x8163, 0x816A, 0x816C,
        0x816E, 0x8170, 0x8172, 0x8174, 0x8176, 0x8178, 0x817A, 0x829F, 0x82A1, 0x82A3, 0x82A5, 0x82A7, 0x82C1,
        0x82E1, 0x82E3, 0x82E5, 0x82EC, 0x8340, 0x8342, 0x8344, 0x8346, 0x8348, 0x8362, 0x8383, 0x8385, 0x8387,
        0x838E, 0x8395, 0x8396};
    size_t i;
    for (i = 0; i < sizeof(kNo) / sizeof(kNo[0]); i++) {
        if (kNo[i] == code) {
            return 1;
        }
    }
    return 0;
}

typedef struct Out {
    char* buf;
    int size;
    int n;
    int bad;
} Out;

static void put(Out* o, const char* s, int len) {
    if (o->bad || o->n + len + 1 > o->size) {
        o->bad = 1;
        return;
    }
    memcpy(o->buf + o->n, s, (size_t)len);
    o->n += len;
    o->buf[o->n] = '\0';
}

/* replace del bytes at at with s (an insertion when del is 0) */
static void splice(Out* o, int at, int del, const char* s) {
    const int len = (int)strlen(s);
    if (o->bad || o->n - del + len + 1 > o->size) {
        o->bad = 1;
        return;
    }
    memmove(o->buf + at + len, o->buf + at + del, (size_t)(o->n - at - del + 1));
    memcpy(o->buf + at, s, (size_t)len);
    o->n += len - del;
}

/* a new line (or page) at at: a line break right after a tag is the tag's own (the game skips it), so
   there it takes two */
static const char* breakText(const Out* o, int at, int page) {
    const int afterTag = at > 0 && o->buf[at - 1] == '>';
    if (page) {
        return afterTag ? "\n\n<k>\n<p>\n" : "\n<k>\n<p>\n";
    }
    return afterTag ? "\n\n" : "\n";
}

/* from p (past a line break): text shows on this page before its end (a <p>) or the text's */
static int textFollows(const char* p) {
    while (*p != '\0') {
        if (*p == '<') {
            const char* end = strchr(p, '>');
            if (end == NULL) {
                return 1;
            }
            if (end - p == 2 && p[1] == 'p') {
                return 0;
            }
            p = end + 1;
        } else if (*p == '\n') {
            p++;
        } else {
            return 1;
        }
    }
    return 0;
}

int portLargeTextWrap(const char* text, char* out, int size, float room, float scale, int pageLines,
                      int startLines, const PortTextMeasure* m) {
    Out o = {out, size, 0, 0};
    const char* p = text != NULL ? text : "";
    float w = 0.0f, tagScale = 1.0f, brkW = 0.0f;
    int brk = -1, brkDel = 0; /* the line's last place to break: out's offset, the bytes a break drops there */
    int lines = 0, onPage = startLines;
    int wrapped = 0; /* the text's current line was broken here (it runs on into its next one) */
    char tag[96];
    if (size <= 0) {
        return -1;
    }
    out[0] = '\0';
    if (pageLines > 0) {
        snprintf(tag, sizeof(tag), "<scale %.3f>", scale);
        put(&o, tag, (int)strlen(tag));
    }
    while (*p != '\0' && !o.bad) {
        const unsigned char c = (unsigned char)*p;
        if (c == '<') {
            const char* end = strchr(p, '>');
            size_t n;
            if (end == NULL) {
                put(&o, p, (int)strlen(p));
                break;
            }
            n = (size_t)(end - p + 1);
            if (n < sizeof(tag)) {
                memcpy(tag, p, n);
                tag[n] = '\0';
            } else {
                tag[0] = '\0';
            }
            if (pageLines > 0 && strncmp(tag, "<scale ", 7) == 0) {
                float x = 1.0f;
                sscanf(tag + 7, "%f", &x);
                tagScale = x;
                snprintf(tag, sizeof(tag), "<scale %.3f>", x * scale);
                put(&o, tag, (int)strlen(tag));
            } else if (pageLines > 0 && strcmp(tag, "</scale>") == 0) {
                tagScale = 1.0f;
                snprintf(tag, sizeof(tag), "</scale><scale %.3f>", scale);
                put(&o, tag, (int)strlen(tag));
            } else {
                if (strcmp(tag, "<p>") == 0) {
                    onPage = 0;
                    wrapped = 0;
                } else if (strncmp(tag, "<icon ", 6) == 0) {
                    const float iw = (m->icon != NULL ? m->icon(tag + 6) : 32.0f) * scale;
                    if (w > 0.0f && w + iw > room && brk >= 0) {
                        const int page = pageLines > 0 && onPage + 1 >= pageLines;
                        splice(&o, brk, brkDel, breakText(&o, brk, page));
                        onPage = page ? 0 : onPage + 1;
                        lines++;
                        w -= brkW;
                        brk = -1;
                        wrapped = 1;
                    }
                    w += iw;
                }
                put(&o, p, (int)n);
            }
            p = end + 1;
            if (*p == '\n') { /* (the tag's own: no line) */
                put(&o, "\n", 1);
                p++;
            }
            continue;
        }
        if (c == '\n' && wrapped && p[1] != '\0' && p[1] != '\n' && p[1] != '<' && p[1] != ' ') {
            /* a line of the text's that had to be broken runs on into its next one, as a paragraph would
             * ("Fancy meeting / you" + "out here..." left "you" alone on a line): a space between them
             * (Japanese: nothing, its lines break between any two letters anyway) */
            p++;
            if (!m->lead((unsigned char)*p)) {
                const float sw = m->width(" ") * scale * tagScale;
                put(&o, " ", 1);
                w += sw;
                brk = o.n - 1;
                brkDel = 1;
                brkW = w;
            }
            continue;
        }
        if (c == '\n') {
            const int page = pageLines > 0 && onPage + 1 >= pageLines && textFollows(p + 1);
            put(&o, page ? "\n<k>\n<p>\n" : "\n", page ? 9 : 1);
            onPage = page ? 0 : onPage + 1;
            lines++;
            w = 0.0f;
            brk = -1;
            wrapped = 0;
            p++;
            continue;
        }
        {
            const int len = m->lead(c) && p[1] != '\0' ? 2 : 1;
            const unsigned code = len == 2 ? (((unsigned)c << 8) | (unsigned char)p[1]) : c;
            const int space = code == ' ' || code == 0x8140;
            const float lw = m->width(p) * scale * tagScale;
            if (len == 2 && !space && !noLineStart(code) && w > 0.0f) {
                brk = o.n; /* (Japanese: a line may end before any letter but these) */
                brkDel = 0;
                brkW = w;
            }
            if (!space && w > 0.0f && w + lw > room) {
                int at = brk, del = brkDel;
                float cut = brkW;
                if (at < 0) { /* a word longer than the line: broken inside it */
                    at = o.n;
                    del = 0;
                    cut = w;
                }
                {
                    const int page = pageLines > 0 && onPage + 1 >= pageLines;
                    splice(&o, at, del, breakText(&o, at, page));
                    onPage = page ? 0 : onPage + 1;
                }
                lines++;
                w -= cut;
                brk = -1;
                wrapped = 1;
            }
            put(&o, p, len);
            w += lw;
            if (space && !(code == ' ' && p[1] != '\0' && strchr(":;!?", p[1]) != NULL)) {
                /* (French's space before : ; ! ? never breaks: the mark stays with its word) */
                brk = o.n - len; /* (the space goes where the line breaks) */
                brkDel = len;
                brkW = w;
            }
            p += len;
        }
    }
    if (o.bad) {
        out[0] = '\0';
        return -1;
    }
    return pageLines > 0 ? onPage : lines + 1;
}
