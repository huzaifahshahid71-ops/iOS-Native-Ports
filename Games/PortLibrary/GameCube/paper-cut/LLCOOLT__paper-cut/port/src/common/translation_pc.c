/* Bring your own translation: the core (port/include/port/translations.h). The known translations (names
 * and checksums only), the description file, what a changed file means for online play, and the
 * translation in use this run. */
#include "port/translations.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* (the port's own state, outside the game's memory that save states keep: port_prefix.h) */
#ifndef PORT_HOST_DATA
#define PORT_HOST_DATA
#endif

/* Known translations: what their pages publish (the unmodified disc's CRC-32), and the credits their
 * authors ask ports to keep. The patched image's CRC-32 isn't published: 0, so the patch is told apart
 * by the message folder it translates (its textDir) on the disc its source CRC names, and a letter of its
 * language in that text ("ã" or "ç": no Spanish or English text has them; either, as a translation may have
 * moved one to another letter of the font). When an apply of the real patch shows its
 * CRC-32 ("[translation] patched image: ..."), it goes in targetCrc. */
static const PortKnownTranslation kKnown[] = {
    {"ptbr-sbraz-eu", "Português (BR)", "pt-br", "G8MP01", "es", 0xA624277Bu, 0, "Tradução: SBraz Gamer",
     "/msg/SP/", "\xE3\xE7"},
    {"ptbr-sbraz-us", "Português (BR)", "pt-br", "G8ME01", NULL, 0x5A682160u, 0,
     "Tradução: SBraz Gamer; adaptação americana: angel333119", "/msg/US/", "\xE3\xE7"},
};
#define KNOWN_COUNT (sizeof(kKnown) / sizeof(kKnown[0]))

int portTranslationTextMarked(const PortKnownTranslation* k, const uint8_t* text, size_t len) {
    size_t i;
    const char* m;
    if (k == NULL || k->textMark == NULL || k->textMark[0] == '\0') {
        return 1;
    }
    for (m = k->textMark; *m != '\0'; m++) {
        const unsigned char mark = (unsigned char)*m; /* (a Latin-1 letter: 0xC0..0xFF) */
        for (i = 0; i < len; i++) {
            /* the letter as the game's byte, or in UTF-8 (C3, mark - 0x40) */
            if (text[i] == mark || (i + 1 < len && text[i] == 0xC3 && text[i + 1] == (unsigned char)(mark - 0x40))) {
                return 1;
            }
        }
    }
    return 0;
}

const PortKnownTranslation* portTranslationKnown(uint32_t sourceCrc, uint32_t targetCrc, int changedText) {
    size_t i;
    for (i = 0; i < KNOWN_COUNT; i++) {
        const PortKnownTranslation* k = &kKnown[i];
        if (k->sourceCrc != sourceCrc) {
            continue;
        }
        if (k->targetCrc != 0 ? k->targetCrc == targetCrc : changedText) {
            return k;
        }
    }
    return NULL;
}

const PortKnownTranslation* portTranslationKnownForDisc(uint32_t sourceCrc, int n) {
    size_t i;
    for (i = 0; i < KNOWN_COUNT; i++) {
        if (kKnown[i].sourceCrc == sourceCrc && n-- == 0) {
            return &kKnown[i];
        }
    }
    return NULL;
}

static const char* const kSlots[] = {"en", "de", "fr", "es", "it"};

int portTranslationSlotIndex(const char* code) {
    int i;
    for (i = 0; code != NULL && i < 5; i++) {
        if (strcmp(code, kSlots[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char* portTranslationSlotCode(int slot) {
    return slot >= 0 && slot < 5 ? kSlots[slot] : NULL;
}

static int endsWithNoCase(const char* s, const char* end) {
    const size_t n = strlen(s), m = strlen(end);
    size_t i;
    if (n < m) {
        return 0;
    }
    for (i = 0; i < m; i++) {
        char a = s[n - m + i];
        if (a >= 'A' && a <= 'Z') {
            a = (char)(a + 32);
        }
        if (a != end[i]) {
            return 0;
        }
    }
    return 1;
}

int portTranslationIsText(const char* path) {
    return path != NULL && (strncmp(path, "/msg/", 5) == 0 || strncmp(path, "/MSG/", 5) == 0);
}

int portTranslationFileKind(const char* path) {
    if (portTranslationIsText(path) || endsWithNoCase(path, ".bfn") || endsWithNoCase(path, ".tpl")) {
        return PORT_TRANSLATION_COSMETIC;
    }
    return PORT_TRANSLATION_DATA;
}

/* --- the description file --- */

/* a value with no line break in it (they'd end the line) */
static void clean(char* out, size_t size, const char* in) {
    size_t i = 0;
    for (; in != NULL && *in != '\0' && i + 1 < size; in++) {
        out[i++] = *in == '\n' || *in == '\r' ? ' ' : *in;
    }
    if (size > 0) {
        out[i] = '\0';
    }
}

size_t portTranslationFormat(const PortTranslationInfo* t, char* out, size_t size) {
    char name[96], credits[256];
    int n;
    clean(name, sizeof(name), t->name);
    clean(credits, sizeof(credits), t->credits);
    n = snprintf(out, size,
                 "# A translation added in Paper Cut from the player's own patch (docs/TRANSLATIONS.md)\n"
                 "name=%s\nlang=%s\ngame=%s\nslot=%s\nsource_crc=%08X\ntarget_crc=%08X\ncredits=%s\nknown=%s\n"
                 "files=%d\nbytes=%llu\nsystem=%u\nkind=%s\nremoved=%d\n",
                 name, t->lang, t->gameId, t->slot, t->sourceCrc, t->targetCrc, credits, t->known, t->files,
                 (unsigned long long)t->bytes, t->system, t->kind == PORT_TRANSLATION_DATA ? "data" : "cosmetic",
                 t->removed);
    return n > 0 && (size_t)n < size ? (size_t)n : 0;
}

static void copyField(char* out, size_t size, const char* v, size_t len) {
    if (len >= size) {
        len = size - 1;
    }
    memcpy(out, v, len);
    out[len] = '\0';
}

int portTranslationParse(const char* text, size_t len, PortTranslationInfo* t) {
    size_t at = 0;
    int haveName = 0, haveGame = 0, haveSource = 0;
    char id[sizeof(t->id)];
    memcpy(id, t->id, sizeof(id)); /* (the folder's name: set by the caller, kept) */
    memset(t, 0, sizeof(*t));
    memcpy(t->id, id, sizeof(id));
    while (at < len) {
        size_t end = at, eq;
        char key[32], value[300];
        while (end < len && text[end] != '\n') {
            end++;
        }
        eq = at;
        while (eq < end && text[eq] != '=') {
            eq++;
        }
        if (text[at] != '#' && eq < end && eq - at < sizeof(key)) {
            size_t vlen = end - eq - 1;
            while (vlen > 0 && (text[eq + vlen] == '\r' || text[eq + vlen] == ' ')) {
                vlen--;
            }
            copyField(key, sizeof(key), text + at, eq - at);
            copyField(value, sizeof(value), text + eq + 1, vlen);
            if (strcmp(key, "name") == 0) {
                copyField(t->name, sizeof(t->name), value, strlen(value));
                haveName = value[0] != '\0';
            } else if (strcmp(key, "lang") == 0) {
                copyField(t->lang, sizeof(t->lang), value, strlen(value));
            } else if (strcmp(key, "game") == 0) {
                copyField(t->gameId, sizeof(t->gameId), value, strlen(value));
                haveGame = strlen(value) == 6;
            } else if (strcmp(key, "slot") == 0) {
                copyField(t->slot, sizeof(t->slot), value, strlen(value));
                if (t->slot[0] != '\0' && portTranslationSlotIndex(t->slot) < 0) {
                    t->slot[0] = '\0';
                }
            } else if (strcmp(key, "source_crc") == 0) {
                t->sourceCrc = (uint32_t)strtoul(value, NULL, 16);
                haveSource = value[0] != '\0';
            } else if (strcmp(key, "target_crc") == 0) {
                t->targetCrc = (uint32_t)strtoul(value, NULL, 16);
            } else if (strcmp(key, "credits") == 0) {
                copyField(t->credits, sizeof(t->credits), value, strlen(value));
            } else if (strcmp(key, "known") == 0) {
                copyField(t->known, sizeof(t->known), value, strlen(value));
            } else if (strcmp(key, "files") == 0) {
                t->files = atoi(value);
            } else if (strcmp(key, "bytes") == 0) {
                t->bytes = strtoull(value, NULL, 10);
            } else if (strcmp(key, "system") == 0) {
                t->system = (unsigned)strtoul(value, NULL, 10);
            } else if (strcmp(key, "kind") == 0) {
                t->kind = strcmp(value, "cosmetic") == 0 ? PORT_TRANSLATION_COSMETIC : PORT_TRANSLATION_DATA;
            } else if (strcmp(key, "removed") == 0) {
                t->removed = atoi(value);
            }
        }
        at = end + 1;
    }
    return haveName && haveGame && haveSource;
}

void portTranslationMakeId(const char* name, char* out, size_t size) {
    /* plain lower-case letters and digits, '-' for the rest; the accented Latin letters of UTF-8 as theirs */
    static const struct {
        const char* utf8;
        char ascii;
    } kFold[] = {{"á", 'a'}, {"à", 'a'}, {"â", 'a'}, {"ã", 'a'}, {"ä", 'a'}, {"é", 'e'}, {"ê", 'e'}, {"è", 'e'},
                 {"ë", 'e'}, {"í", 'i'}, {"ì", 'i'}, {"î", 'i'}, {"ï", 'i'}, {"ó", 'o'}, {"ô", 'o'}, {"õ", 'o'},
                 {"ò", 'o'}, {"ö", 'o'}, {"ú", 'u'}, {"ù", 'u'}, {"û", 'u'}, {"ü", 'u'}, {"ç", 'c'}, {"ñ", 'n'},
                 {"Á", 'a'}, {"À", 'a'}, {"Â", 'a'}, {"Ã", 'a'}, {"É", 'e'}, {"Ê", 'e'}, {"Í", 'i'}, {"Ó", 'o'},
                 {"Ô", 'o'}, {"Õ", 'o'}, {"Ú", 'u'}, {"Ç", 'c'}, {"Ñ", 'n'}};
    size_t n = 0, k;
    int dash = 0;
    if (size == 0) {
        return;
    }
    while (name != NULL && *name != '\0' && n + 1 < size && n < 40) {
        char c = 0;
        size_t step = 1;
        const unsigned char u = (unsigned char)*name;
        if ((u >= 'a' && u <= 'z') || (u >= '0' && u <= '9')) {
            c = (char)u;
        } else if (u >= 'A' && u <= 'Z') {
            c = (char)(u + 32);
        } else if (u >= 0x80) {
            for (k = 0; k < sizeof(kFold) / sizeof(kFold[0]); k++) {
                const size_t len = strlen(kFold[k].utf8);
                if (strncmp(name, kFold[k].utf8, len) == 0) {
                    c = kFold[k].ascii;
                    step = len;
                    break;
                }
            }
            if (c == 0) {
                while ((unsigned char)name[step] >= 0x80 && (unsigned char)name[step] < 0xC0) {
                    step++; /* (another letter: skipped whole) */
                }
            }
        }
        if (c != 0) {
            if (dash && n > 0) {
                out[n++] = '-';
            }
            if (n + 1 < size) {
                out[n++] = c;
            }
            dash = 0;
        } else {
            dash = 1;
        }
        name += step;
    }
    out[n] = '\0';
    if (n == 0) {
        snprintf(out, size, "translation");
    }
}

/* --- the translation in use --- */

static PortTranslationInfo sActive PORT_HOST_DATA;
static int sActiveOn PORT_HOST_DATA;

const PortTranslationInfo* portTranslationActive(void) {
    return sActiveOn ? &sActive : NULL;
}

void portTranslationSetActive(const PortTranslationInfo* info) {
    sActiveOn = info != NULL;
    if (info != NULL) {
        sActive = *info;
    }
}

int portTranslationSlot(void) {
    return sActiveOn ? portTranslationSlotIndex(sActive.slot) : -1;
}

const char* portTranslationMenuLanguage(void) {
    return sActiveOn && sActive.lang[0] != '\0' ? sActive.lang : NULL;
}

const char* portTranslationOnlineToken(void) {
    static char sToken[16] PORT_HOST_DATA;
    if (!sActiveOn || sActive.kind != PORT_TRANSLATION_DATA) {
        return "";
    }
    snprintf(sToken, sizeof(sToken), "tr-%08X", sActive.targetCrc);
    return sToken;
}

const char* portTranslationReplayToken(void) {
    static char sToken[16] PORT_HOST_DATA;
    if (!sActiveOn) {
        return "";
    }
    snprintf(sToken, sizeof(sToken), "tr-%08X", sActive.targetCrc);
    return sToken;
}
