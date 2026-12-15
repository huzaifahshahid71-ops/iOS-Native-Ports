/* The Switch remake's text (port/include/port/remake_text.h): MSBT files, their LBL1 labels, ATR1 attributes and
 * TXT2 UTF-16 texts to UTF-8. Written from the public format notes only; every read is bounds-checked and a bad
 * file only gives NULL or -1. */
#include "port/remake_text.h"
#include "port/remake_elf.h"
#include "port/remake_music.h"
#include "port/remake_names.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE (16u << 20) /* (the largest remake file is about 0.5 MB) */

struct PortRemakeMsbt {
    unsigned char* d;
    size_t size;
    size_t lblOff, lblSize; /* block bodies (after their 16-byte heads) */
    size_t atrOff, atrSize;
    size_t txtOff, txtSize;
    unsigned slots;    /* LBL1 hash slots */
    unsigned texts;    /* TXT2 entries */
    unsigned atrCount, atrEach;
};

/* ---- Bytes (little-endian: the remake's files all are; a big-endian file is refused) ---- */

static unsigned rd16(const unsigned char* p) {
    return (unsigned)(p[0] | (p[1] << 8));
}

static unsigned rd32(const unsigned char* p) {
    return (unsigned)p[0] | ((unsigned)p[1] << 8) | ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}

static int inside(size_t size, size_t at, size_t len) {
    return at <= size && len <= size - at;
}

/* ---- The file ---- */

PortRemakeMsbt* portRemakeMsbtParse(const void* data, size_t size) {
    const unsigned char* d = (const unsigned char*)data;
    PortRemakeMsbt* m;
    unsigned blocks, i;
    size_t at;
    if (d == NULL || size < 0x20 || memcmp(d, "MsgStdBn", 8) != 0 || d[8] != 0xFF || d[9] != 0xFE) {
        return NULL;
    }
    if (d[0xC] != 1) { /* UTF-16 only (0 UTF-8 and 2 UTF-32 exist in the format; the remake has neither) */
        return NULL;
    }
    m = (PortRemakeMsbt*)calloc(1, sizeof(*m));
    if (m == NULL || (m->d = (unsigned char*)malloc(size)) == NULL) {
        free(m);
        return NULL;
    }
    memcpy(m->d, d, size);
    m->size = size;
    blocks = rd16(d + 0xE);
    at = 0x20;
    for (i = 0; i < blocks && inside(size, at, 16); i++) {
        const unsigned char* b = d + at;
        size_t len = rd32(b + 4), body = at + 16;
        if (!inside(size, body, len)) {
            break;
        }
        if (memcmp(b, "LBL1", 4) == 0 && len >= 4) {
            m->lblOff = body;
            m->lblSize = len;
            m->slots = rd32(d + body);
            if ((size_t)m->slots > (len - 4) / 8) {
                m->slots = 0;
            }
        } else if (memcmp(b, "ATR1", 4) == 0 && len >= 8) {
            m->atrOff = body;
            m->atrSize = len;
            m->atrCount = rd32(d + body);
            m->atrEach = rd32(d + body + 4);
            if (m->atrEach == 0 || (size_t)m->atrCount > (len - 8) / m->atrEach) {
                m->atrCount = 0;
            }
        } else if (memcmp(b, "TXT2", 4) == 0 && len >= 4) {
            m->txtOff = body;
            m->txtSize = len;
            m->texts = rd32(d + body);
            if ((size_t)m->texts > (len - 4) / 4) {
                m->texts = 0;
            }
        }
        at = (body + len + 15) & ~(size_t)15;
    }
    if (m->txtOff == 0) {
        portRemakeMsbtFree(m);
        return NULL;
    }
    return m;
}

void portRemakeMsbtFree(PortRemakeMsbt* m) {
    if (m != NULL) {
        free(m->d);
        free(m);
    }
}

/* through the shared remake reader, so an unsupported remake release (rtRemakeVersion) reads nothing here either */
static unsigned char* readAll(const char* rel, size_t* size) {
    unsigned char* buf;
    *size = 0;
    buf = (unsigned char*)rtRemakeReadFile(rel, size);
    if (buf != NULL && (*size == 0 || *size > MAX_FILE)) {
        free(buf);
        buf = NULL;
        *size = 0;
    }
    return buf;
}

static int plainName(const char* s, size_t max) {
    size_t i;
    if (s == NULL || s[0] == 0) {
        return 0;
    }
    for (i = 0; s[i]; i++) {
        if (i >= max || s[i] == '/' || s[i] == '\\' || s[i] == '.') {
            return 0;
        }
    }
    return 1;
}

PortRemakeMsbt* portRemakeMsbtLoad(int lang, const char* file) {
    const char* folder = portRemakeTextLangFolder(lang);
    char rel[160];
    unsigned char* raw;
    size_t size;
    PortRemakeMsbt* m;
    if (folder == NULL || !plainName(file, 64)) {
        return NULL;
    }
    snprintf(rel, sizeof(rel), "msg/%s/%s.msbt", folder, file);
    raw = readAll(rel, &size);
    if (raw == NULL) {
        return NULL;
    }
    m = portRemakeMsbtParse(raw, size);
    free(raw);
    return m;
}

/* ---- Labels ---- */

int portRemakeMsbtCount(const PortRemakeMsbt* m) {
    return m != NULL ? (int)m->texts : 0;
}

/* Walks slot s's labels: calls back with each (name, length, text index); stops when it returns nonzero */
typedef int (*LabelFn)(void* user, const unsigned char* name, unsigned len, unsigned index);

static int walkSlot(const PortRemakeMsbt* m, unsigned s, LabelFn fn, void* user) {
    const unsigned char* lbl = m->d + m->lblOff;
    unsigned count = rd32(lbl + 4 + s * 8), k;
    size_t p = rd32(lbl + 8 + s * 8);
    for (k = 0; k < count; k++) {
        unsigned len;
        if (!inside(m->lblSize, p, 1)) {
            return 0;
        }
        len = lbl[p];
        if (!inside(m->lblSize, p + 1, (size_t)len + 4)) {
            return 0;
        }
        if (fn(user, lbl + p + 1, len, rd32(lbl + p + 1 + len))) {
            return 1;
        }
        p += 1 + len + 4;
    }
    return 0;
}

typedef struct FindCtx {
    const char* name;
    size_t len;
    int found;
    unsigned want;
    char* out;
    size_t outSize;
} FindCtx;

static int matchName(void* user, const unsigned char* name, unsigned len, unsigned index) {
    FindCtx* c = (FindCtx*)user;
    if (len == c->len && memcmp(name, c->name, len) == 0) {
        c->found = (int)index;
        return 1;
    }
    return 0;
}

static int matchIndex(void* user, const unsigned char* name, unsigned len, unsigned index) {
    FindCtx* c = (FindCtx*)user;
    if (index == c->want) {
        size_t n = len < c->outSize - 1 ? len : c->outSize - 1;
        memcpy(c->out, name, n);
        c->out[n] = 0;
        c->found = 1;
        return 1;
    }
    return 0;
}

int portRemakeMsbtFind(const PortRemakeMsbt* m, const char* label) {
    FindCtx c;
    unsigned h = 0;
    size_t i;
    if (m == NULL || label == NULL || m->slots == 0) {
        return -1;
    }
    memset(&c, 0, sizeof(c));
    c.name = label;
    c.len = strlen(label);
    c.found = -1;
    if (c.len > 255) {
        return -1;
    }
    for (i = 0; i < c.len; i++) {
        h = h * 0x492u + (unsigned char)label[i];
    }
    walkSlot(m, h % m->slots, matchName, &c);
    return c.found >= 0 && (unsigned)c.found < m->texts ? c.found : -1;
}

int portRemakeMsbtLabelOf(const PortRemakeMsbt* m, int index, char* out, size_t outSize) {
    FindCtx c;
    unsigned s;
    if (m == NULL || index < 0 || out == NULL || outSize == 0) {
        return 0;
    }
    memset(&c, 0, sizeof(c));
    c.want = (unsigned)index;
    c.out = out;
    c.outSize = outSize;
    out[0] = 0;
    for (s = 0; s < m->slots && !c.found; s++) {
        walkSlot(m, s, matchIndex, &c);
    }
    return c.found;
}

const unsigned char* portRemakeMsbtAttr(const PortRemakeMsbt* m, int index, size_t* size) {
    if (m == NULL || index < 0 || (unsigned)index >= m->atrCount) {
        return NULL;
    }
    if (size != NULL) {
        *size = m->atrEach;
    }
    return m->d + m->atrOff + 8 + (size_t)index * m->atrEach;
}

/* ---- Text ---- */

typedef struct Out {
    char* p;
    size_t size, len; /* len counts every byte, also past size */
} Out;

static void put(Out* o, const char* s, size_t n) {
    size_t i;
    for (i = 0; i < n; i++, o->len++) {
        if (o->len + 1 < o->size) {
            o->p[o->len] = s[i];
        }
    }
}

static void putCode(Out* o, unsigned c) {
    char b[4];
    if (c < 0x80) {
        b[0] = (char)c;
        put(o, b, 1);
    } else if (c < 0x800) {
        b[0] = (char)(0xC0 | (c >> 6));
        b[1] = (char)(0x80 | (c & 0x3F));
        put(o, b, 2);
    } else if (c < 0x10000) {
        b[0] = (char)(0xE0 | (c >> 12));
        b[1] = (char)(0x80 | ((c >> 6) & 0x3F));
        b[2] = (char)(0x80 | (c & 0x3F));
        put(o, b, 3);
    } else {
        b[0] = (char)(0xF0 | (c >> 18));
        b[1] = (char)(0x80 | ((c >> 12) & 0x3F));
        b[2] = (char)(0x80 | ((c >> 6) & 0x3F));
        b[3] = (char)(0x80 | (c & 0x3F));
        put(o, b, 4);
    }
}

static void tagOut(Out* o, int mode, PortRemakeTagFn fn, void* user, int close, int group, int type,
                   const unsigned char* params, int size) {
    char buf[256];
    int n = -1, i;
    if (fn != NULL) {
        n = fn(user, close, group, type, params, size, buf, sizeof(buf));
        if (n > (int)sizeof(buf)) {
            n = (int)sizeof(buf);
        }
    }
    if (n >= 0) {
        put(o, buf, (size_t)n);
        return;
    }
    if (mode == PORT_REMAKE_TAGS_RAW) {
        n = snprintf(buf, sizeof(buf), close ? "</%d.%d" : "<%d.%d", group, type);
        put(o, buf, (size_t)n);
        if (!close) {
            put(o, ":", 1);
            for (i = 0; i < size; i++) {
                n = snprintf(buf, sizeof(buf), "%02x", params[i]);
                put(o, buf, (size_t)n);
            }
        }
        put(o, ">", 1);
    } else if (!close && group == 0 && type == 4) {
        put(o, "\n", 1); /* a page break */
    }
}

int portRemakeMsbtTextEx(const PortRemakeMsbt* m, int index, int mode, PortRemakeTagFn fn, void* user, char* out,
                         size_t outSize) {
    const unsigned char* t;
    size_t from, to, p;
    Out o;
    if (m == NULL || index < 0 || (unsigned)index >= m->texts) {
        return -1;
    }
    t = m->d + m->txtOff;
    from = rd32(t + 4 + (size_t)index * 4);
    to = (unsigned)index + 1 < m->texts ? rd32(t + 8 + (size_t)index * 4) : m->txtSize;
    if (from > to || to > m->txtSize) {
        return -1;
    }
    o.p = out;
    o.size = out != NULL ? outSize : 0;
    o.len = 0;
    for (p = from; p + 2 <= to;) {
        unsigned c = rd16(t + p);
        p += 2;
        if (c == 0) {
            break;
        }
        if (c == 0x0E) { /* a tag: group, type, parameter bytes, parameters */
            unsigned g, ty, sz;
            if (p + 6 > to) {
                break;
            }
            g = rd16(t + p);
            ty = rd16(t + p + 2);
            sz = rd16(t + p + 4);
            p += 6;
            if (sz > to - p) {
                break;
            }
            tagOut(&o, mode, fn, user, 0, (int)g, (int)ty, t + p, (int)sz);
            p += sz;
        } else if (c == 0x0F) { /* a span's end: group, type */
            if (p + 4 > to) {
                break;
            }
            tagOut(&o, mode, fn, user, 1, (int)rd16(t + p), (int)rd16(t + p + 2), NULL, 0);
            p += 4;
        } else if (c >= 0xD800 && c < 0xDC00 && p + 2 <= to && rd16(t + p) >= 0xDC00 && rd16(t + p) < 0xE000) {
            putCode(&o, 0x10000 + ((c - 0xD800) << 10) + (rd16(t + p) - 0xDC00));
            p += 2;
        } else if (c >= 0xD800 && c < 0xE000) {
            putCode(&o, 0xFFFD); /* a lone surrogate */
        } else {
            putCode(&o, c);
        }
    }
    if (o.size > 0) {
        o.p[o.len < o.size ? o.len : o.size - 1] = 0;
    }
    return (int)o.len;
}

int portRemakeMsbtText(const PortRemakeMsbt* m, int index, int mode, char* out, size_t outSize) {
    return portRemakeMsbtTextEx(m, index, mode, NULL, NULL, out, outSize);
}

/* ---- Languages and the cache ---- */

static const char* const kFiles[] = {
    "aaa", "aji", "#heff8756d3c5c3dac", "bom", "dmo", "dou", "eki", "epilogue", "#h3f2332cbb5e8622a", "gallery", "global",
    "glossary", "gon", "gor", "#h78997d8fda2367a0", "gra", "hei", "hint", "#h66a304d75ba4bbeb", "#h6a98cd45541f6910", "#h3152921630d62197", "hom",
    "item", "jin", "jon", "kpa", "las", "luigi", "mail", "moo", "mri", "muj", "nok", "peach", "pik", "rsh", "shop",
    "staffcredit", "#ha7312bc4d7e78811", "tik", "#h6ca0eda574506dbc", "tou", "ui", "usu", "win", "yuu"};
#define FILE_COUNT ((int)(sizeof(kFiles) / sizeof(kFiles[0])))

const char* const* portRemakeTextFiles(int* count) {
    if (count != NULL) {
        *count = FILE_COUNT;
    }
    return kFiles;
}

/* each language's folders, the first found wins (some are keys: port/remake_names.h) */
static const char* const kFolders[PORT_REMAKE_LANG_COUNT][2] = {
    {"#h2b0a03e9748b7872", NULL},
    {"#h8530e5db004c5d3d", "EU_English"},
    {"EU_German", NULL},
#if defined(VERSION_G8ME01) && !defined(VERSION_G8MP01) /* (PAL builds define both) */
    {"US_French", "EU_French"},
    {"US_Spanish", "EU_Spanish"},
#else
    {"EU_French", "US_French"},
    {"EU_Spanish", "US_Spanish"},
#endif
    {"EU_Italian", NULL},
    {"#h8530e5db004c5d3d", "EU_English"},
    {"EU_Dutch", NULL},
    {"KRko", NULL},
    {"CNzh", NULL},
    {"TWzh", NULL},
};

static signed char sFolderPick[PORT_REMAKE_LANG_COUNT]; /* 0 not looked, 1/2 that folder, -1 none */
static PortRemakeMsbt* sCache[PORT_REMAKE_LANG_COUNT][FILE_COUNT];
static signed char sTried[PORT_REMAKE_LANG_COUNT][FILE_COUNT]; /* 1 tried and failed */
static int sLastFile = -1;

static int sPickedUnnamed; /* a folder picked past one whose name wasn't known yet (the names still being made) */

const char* portRemakeTextLangFolder(int lang) {
    int k;
    if (lang < 0 || lang >= PORT_REMAKE_LANG_COUNT) {
        return NULL;
    }
    if (sPickedUnnamed && rtNamesReady()) {
        /* the names made since (a first launch with the remake linked): the folders looked for again, so
           English is the folder its key names, not EU_English for the rest of the session */
        sPickedUnnamed = 0;
        portRemakeTextReset();
    }
    if (sFolderPick[lang] == 0) {
        int unknown = 0;
        sFolderPick[lang] = -1;
        for (k = 0; k < 2 && kFolders[lang][k] != NULL; k++) {
            char rel[128], path[1024];
            const char* name = rtNameOf(kFolders[lang][k]);
            unknown |= rtNameHasKey(name);
            snprintf(rel, sizeof(rel), "msg/%s/global.msbt", name);
            if (portRemakeFolderFile(rel, path, sizeof(path))) {
                sFolderPick[lang] = (signed char)(k + 1);
                sPickedUnnamed |= unknown && !rtNamesReady();
                break;
            }
        }
        if (sFolderPick[lang] < 0 && unknown) {
            sFolderPick[lang] = 0; /* (a folder name not known yet: looked for again) */
        }
    }
    return sFolderPick[lang] > 0 ? rtNameOf(kFolders[lang][sFolderPick[lang] - 1]) : NULL;
}

void portRemakeTextReset(void) {
    int l, f;
    for (l = 0; l < PORT_REMAKE_LANG_COUNT; l++) {
        for (f = 0; f < FILE_COUNT; f++) {
            portRemakeMsbtFree(sCache[l][f]);
            sCache[l][f] = NULL;
            sTried[l][f] = 0;
        }
        sFolderPick[l] = 0;
    }
    sLastFile = -1;
}

static const PortRemakeMsbt* cached(int lang, int f) {
    if (sCache[lang][f] == NULL && !sTried[lang][f]) {
        const char* name = rtNameOf(kFiles[f]);
        sCache[lang][f] = portRemakeMsbtLoad(lang, name);
        sTried[lang][f] = sCache[lang][f] == NULL && !rtNameHasKey(name); /* (a name not known yet: tried again) */
    }
    return sCache[lang][f];
}

int portRemakeTextGetEx(int lang, const char* file, const char* label, int mode, PortRemakeTagFn fn, void* user,
                        char* out, size_t outSize) {
    int f, i;
    if (lang < 0 || lang >= PORT_REMAKE_LANG_COUNT || label == NULL || portRemakeTextLangFolder(lang) == NULL) {
        return -1;
    }
    if (file != NULL) {
        for (f = 0; f < FILE_COUNT; f++) {
            if (strcmp(kFiles[f], file) == 0 || rtNameEq(kFiles[f], file)) { /* (the table's key or the name) */
                i = portRemakeMsbtFind(cached(lang, f), label);
                return i >= 0 ? portRemakeMsbtTextEx(sCache[lang][f], i, mode, fn, user, out, outSize) : -1;
            }
        }
        return -1; /* not one of the remake's files */
    }
    if (sLastFile >= 0) { /* labels near each other are mostly in one file */
        i = portRemakeMsbtFind(cached(lang, sLastFile), label);
        if (i >= 0) {
            return portRemakeMsbtTextEx(sCache[lang][sLastFile], i, mode, fn, user, out, outSize);
        }
    }
    for (f = 0; f < FILE_COUNT; f++) {
        i = portRemakeMsbtFind(cached(lang, f), label);
        if (i >= 0) {
            sLastFile = f;
            return portRemakeMsbtTextEx(sCache[lang][f], i, mode, fn, user, out, outSize);
        }
    }
    return -1;
}

int portRemakeTextGet(int lang, const char* file, const char* label, int mode, char* out, size_t outSize) {
    return portRemakeTextGetEx(lang, file, label, mode, NULL, NULL, out, outSize);
}
