/* Nintendo's own English fixes from the European release, on a US game (port/include/port/eu_text.h): the text read
 * from the player's own European disc image on this device, never kept anywhere. */
#include "port/eu_text.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "port/settings.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#if defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#include "port/ios_pc.h" /* portIosResolvePath: library.txt's paths are kept relative to the app's container */
#endif
#endif

/* The lines the PAL English fixed: the file on the disc (msg/US/, the European English), the tag, and the FNV-1a
 * hashes of the US release's text and of the European release's (never the text): a line is swapped only while the
 * game's text is still the stock US text, and only for the European release's exact line.
 * Left out: the button icons' offsets (dou_07 stg1_gon_majin4_13, muj_01 shop_05, tou_10 stg3_tou_65 and
 * stg3_tou_93_33, global msg_roll: Paper Cut draws its own button pictures in those places, keyboard keys among them,
 * which the PAL offsets weren't made for); gor_01 gor_01_cook_012 and 013 (<ITEM> for %s: the PAL script fills it,
 * the US script inserts a %s); end_00 b92 (the credits). */
static const struct {
    const char* file;
    const char* tag;
    unsigned us;
    unsigned eu;
} kTags[] = {
    {"msg/US/nok_01.txt", "stg1_nok_78_01", 0xD8ECD54Au, 0xCD387D97u}, /* Koopie Koo, after the game (US: her ch. 8 line) */
    {"msg/US/global.txt", "btl_hlp_champion", 0xA691A0DBu, 0x8B27163Du},        /* Goombella's Tattle of Rawk Hawk */
    {"msg/US/global.txt", "menu_enemy_142", 0xAD3F12A4u, 0xC844D794u},          /* (its Tattle Log page) */
    {"msg/US/global.txt", "btl_hlp_crimson_togemet", 0x2B613255u, 0x4639F968u}, /* the Red Spike Top's */
    {"msg/US/global.txt", "menu_enemy_191", 0x17EADF30u, 0xABB50ABDu},
    {"msg/US/global.txt", "msg_ice_candy", 0x11C527D6u, 0x627E6615u}, /* Ice Candy's number */
    {"msg/US/global.txt", "list_ice_candy", 0x1700867Fu, 0x30BC64BCu},
    {"msg/US/gor_00.txt", "salari_after_003", 0x0901C17Cu, 0x5C3D2043u}, /* a <k> for a stray </system> */
    {"msg/US/gor_01.txt", "irai_18_006", 0x9F80BA7Au, 0x28A61049u},
    {"msg/US/tou_07.txt", "stg3_tou_re_140_1", 0x7614A6E3u, 0x7153968Cu},
    {"msg/US/global.txt", "msg_mj_coin_up", 0xF5CF88AFu, 0x379FF104u},  /* its <system> window */
    {"msg/US/tik_11.txt", "powerdown_10", 0xF3F867F1u, 0xFA0B5B11u},    /* no empty page at the end */
    {"msg/US/eki_05.txt", "lecture_u_boots_05", 0xDF9CF2E7u, 0xA2EB4B57u}, /* line breaks */
    {"msg/US/global.txt", "msg_luigi_book1_txt1", 0x9605468Fu, 0x699DA28Du},
    {"msg/US/global.txt", "msg_luigi_book1_txt2", 0xF2CF4CA4u, 0x41164426u},
    {"msg/US/rsh_04.txt", "stg6_rsh_c_47_sel", 0x873D7349u, 0x19D56F18u}, /* B doesn't pick an answer */
};
#define TAG_COUNT (sizeof(kTags) / sizeof(kTags[0]))

static int* sOn;            /* the switch (eu_text_fixes) */
static int sLoaded;         /* read from a disc */
static time_t sTriedAt;     /* the last look for a disc (not again within a few seconds) */
static int sTried;
static unsigned sLogged;    /* (each tag's "[eu-text]" line once) */
static char* sText[TAG_COUNT];
static int sLinked = -1;    /* a European disc found (-1 not looked yet) */
static time_t sLinkedAt;

static FILE* openUtf8(const char* path) {
#ifdef _WIN32
    wchar_t w[1024];
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1024) <= 0) {
        return NULL;
    }
    return _wfopen(w, L"rb");
#else
    return fopen(path, "rb");
#endif
}

static unsigned be32(const unsigned char* b) {
    return ((unsigned)b[0] << 24) | ((unsigned)b[1] << 16) | ((unsigned)b[2] << 8) | b[3];
}

static unsigned fnv1a(const char* s) {
    unsigned h = 0x811C9DC5u;
    for (; *s != '\0'; s++) {
        h = (h ^ (unsigned char)*s) * 0x01000193u;
    }
    return h;
}

/* A plain GameCube image whose disc ID is the European release's */
static FILE* openEuDisc(const char* path) {
    unsigned char id[6];
    FILE* f;
    if (path == NULL || path[0] == '\0' || strstr(path, "://") != NULL) {
        return NULL; /* (an Android content:// URI: no file to open here) */
    }
    f = openUtf8(path);
    if (f == NULL) {
        return NULL;
    }
    if (fread(id, 1, 6, f) != 6 || memcmp(id, "G8MP01", 6) != 0) {
        fclose(f);
        return NULL;
    }
    return f;
}

/* The disc's file by its path in its file system: its offset and size (0 not found) */
static int findFile(const unsigned char* fst, unsigned size, const char* want, unsigned* offset, unsigned* length) {
    unsigned n, names, i, end;
    const char* part = want;
    if (size < 12) {
        return 0;
    }
    n = be32(fst + 8);
    if (n == 0 || n > size / 12) {
        return 0;
    }
    names = n * 12;
    /* each directory's entries up to its end: walk them, matching the path a part at a time */
    i = 1;
    end = n;
    while (i < end) {
        const unsigned char* e = fst + i * 12;
        const unsigned nameAt = names + (be32(e) & 0xFFFFFF);
        const char* slash = strchr(part, '/');
        const size_t len = slash != NULL ? (size_t)(slash - part) : strlen(part);
        const char* name;
        if (nameAt >= size || memchr(fst + nameAt, 0, size - nameAt) == NULL) {
            return 0;
        }
        name = (const char*)fst + nameAt;
        if (strlen(name) == len && strncmp(name, part, len) == 0) {
            if (e[0] != 0) { /* a directory: into it */
                if (slash == NULL) {
                    return 0;
                }
                end = be32(e + 8);
                part = slash + 1;
                i++;
                continue;
            }
            if (slash != NULL) {
                return 0;
            }
            *offset = be32(e + 4);
            *length = be32(e + 8);
            return 1;
        }
        i = e[0] != 0 ? be32(e + 8) : i + 1; /* (past a directory that isn't the one) */
    }
    return 0;
}

/* The disc's whole file (NULL not there); *length its size */
static char* readFile(FILE* f, const unsigned char* fst, unsigned fstSize, const char* path, unsigned* length) {
    unsigned offset, size;
    char* data;
    if (!findFile(fst, fstSize, path, &offset, &size) || size == 0 || size > (16u << 20)) {
        return NULL;
    }
    data = (char*)malloc(size + 1);
    if (data == NULL) {
        return NULL;
    }
    if (fseek(f, (long)offset, SEEK_SET) != 0 || fread(data, 1, size, f) != size) {
        free(data);
        return NULL;
    }
    data[size] = '\0';
    *length = size;
    return data;
}

/* tag's text in a message file (tag, text, tag, text, ... each ending in a 0 byte) */
static const char* findText(const char* data, unsigned length, const char* tag) {
    unsigned at = 0;
    while (at < length) {
        const char* t = data + at;
        const size_t tl = strlen(t);
        const char* text;
        if (at + tl + 1 >= length) {
            return NULL;
        }
        text = t + tl + 1;
        if (tl > 0 && strcmp(t, tag) == 0) {
            return text;
        }
        at += (unsigned)(tl + 1 + strlen(text) + 1);
    }
    return NULL;
}

/* the fixed lines from the disc (each file read once), only the European release's own: how many */
static int load(FILE* f) {
    unsigned char head[0x430];
    unsigned char* fst;
    unsigned fstAt, fstSize, i, j, found = 0;
    if (fseek(f, 0, SEEK_SET) != 0 || fread(head, 1, sizeof(head), f) != sizeof(head)) {
        return 0;
    }
    fstAt = be32(head + 0x424);
    fstSize = be32(head + 0x428);
    if (fstSize == 0 || fstSize > (8u << 20)) {
        return 0;
    }
    fst = (unsigned char*)malloc(fstSize);
    if (fst == NULL || fseek(f, (long)fstAt, SEEK_SET) != 0 || fread(fst, 1, fstSize, f) != fstSize) {
        free(fst);
        return 0;
    }
    for (i = 0; i < TAG_COUNT; i++) {
        unsigned length = 0;
        char* data;
        for (j = 0; j < i && strcmp(kTags[j].file, kTags[i].file) != 0; j++) {
        }
        if (j < i) {
            continue; /* (that file was read for an earlier tag) */
        }
        data = readFile(f, fst, fstSize, kTags[i].file, &length);
        if (data == NULL) {
            continue;
        }
        for (j = i; j < TAG_COUNT; j++) {
            const char* text;
            if (strcmp(kTags[j].file, kTags[i].file) != 0 || sText[j] != NULL) {
                continue;
            }
            text = findText(data, length, kTags[j].tag);
            if (text != NULL && fnv1a(text) == kTags[j].eu) {
                sText[j] = (char*)malloc(strlen(text) + 1);
                if (sText[j] != NULL) {
                    strcpy(sText[j], text);
                    found++;
                }
            }
        }
        free(data);
    }
    free(fst);
    return (int)found;
}

/* The player's European disc, opened (NULL none): $TTYD_EU_DISC, else the launcher's library */
static FILE* findDisc(const char** why) {
    const char* env = getenv("TTYD_EU_DISC");
    const char* user;
    char path[1024];
    FILE* list;
    FILE* f = NULL;
    if (env != NULL) {
        *why = "TTYD_EU_DISC";
        return openEuDisc(env);
    }
    *why = "library";
    user = portSettingsUserPath();
    if (user == NULL) {
        return NULL;
    }
    snprintf(path, sizeof(path), "%s/library.txt", user);
    list = openUtf8(path);
    if (list == NULL) {
        return NULL;
    }
    while (f == NULL && fgets(path, sizeof(path), list) != NULL) {
        size_t n = strlen(path);
        while (n > 0 && (path[n - 1] == '\n' || path[n - 1] == '\r' || path[n - 1] == ' ')) {
            path[--n] = '\0';
        }
#if defined(__APPLE__) && TARGET_OS_IPHONE
        {
            char resolved[1024];
            portIosResolvePath(path, resolved, sizeof(resolved));
            f = openEuDisc(resolved);
        }
#else
        f = openEuDisc(path);
#endif
    }
    fclose(list);
    return f;
}

int portEuTextLinked(void) {
    const time_t now = time(NULL);
    if (sLoaded) {
        return 1;
    }
    if (sLinked < 0 || now - sLinkedAt >= 2) { /* (the settings page asks each frame: a look every few seconds) */
        const char* why = "";
        FILE* f = findDisc(&why);
        sLinked = f != NULL;
        sLinkedAt = now;
        if (f != NULL) {
            fclose(f);
        }
    }
    return sLinked;
}

static int on(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare(PORT_EU_TEXT_KEY, 1, 0, 1);
    }
    return *sOn != 0;
}

/* the disc's lines read, once one is there (looked for again every few seconds until then: a disc added to the
 * library while the game runs) */
static void tryLoad(void) {
    const char* why = "";
    const time_t now = time(NULL);
    FILE* f;
    if (sLoaded || (sTried && now - sTriedAt < 5)) {
        return;
    }
    f = findDisc(&why);
    sTriedAt = now;
    if (f == NULL) {
        if (!sTried) {
            printf("[eu-text] no European disc linked (%s): the US text as it shipped\n", why);
            fflush(stdout);
        }
    } else {
        const int found = load(f);
        fclose(f);
        sLoaded = 1;
        printf("[eu-text] European disc linked (%s): %d of %d fixed lines read\n", why, found, (int)TAG_COUNT);
        fflush(stdout);
    }
    sTried = 1;
}

static int tagIndex(const char* tag) {
    size_t i;
    for (i = 0; i < TAG_COUNT; i++) {
        if (strcmp(tag, kTags[i].tag) == 0) {
            return (int)i;
        }
    }
    return -1;
}

const char* portEuTextMsg(const char* tag, const char* text) {
    int i;
    if (tag == NULL || text == NULL) {
        return text;
    }
    i = tagIndex(tag);
    if (i < 0) {
        return text;
    }
    if (!on()) {
        if (!(sLogged & (1u << i))) {
            sLogged |= 1u << i;
            printf("[eu-text] %s: switched off, the US text\n", tag);
            fflush(stdout);
        }
        return text;
    }
    tryLoad();
    if (sText[i] == NULL || fnv1a(text) != kTags[i].us) {
        return text; /* (no European line, or not the stock US text: a translation's, a pack's) */
    }
    if (!(sLogged & (1u << i))) {
        const char* a = text;
        const char* b = sText[i];
        sLogged |= 1u << i;
        printf("[eu-text] %s: the European text", tag);
        if (strlen(a) == strlen(b)) { /* (the characters it changes, US then European, for the log) */
            for (; *a != '\0'; a++, b++) {
                if (*a != *b) {
                    printf(" %c>%c", *a, *b);
                }
            }
        }
        printf("\n");
        fflush(stdout);
    }
    return sText[i];
}

int portEvtEuText(struct EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    if (on()) {
        tryLoad();
    }
    evtSetValue(event, event->args[0], on() && sText[0] != NULL ? 1 : 0);
    return EVT_RETURN_DONE;
}
