/* Badge loadout codes (port/include/port/loadout_codes.h): the code made from a loadout and read back into one,
 * and what of it Mario's bag hasn't. The page's rows: port/src/aurora/badge_loadouts_aurora.c; the setting, the
 * clipboard and the picture: port/settings/features/loadout_codes.cpp. */
#include "port/loadout_codes.h"
#include "port/badge_builder.h"
#include "port/battlex.h"
#include "port/gameplus.h"
#include "port/item_wheel.h"
#include "port/pm64.h"
#include "port/tr.h"
#include "mario/mario_pouch.h"
#include <stdio.h>
#include <string.h>

#define PREFIX "PCBDG"
#define VERSION_NOW 1
#define MAX_IDS 64 /* (a loadout's most: gameplus2_pc.c's LOADOUT_MAX) */
#define PAIR_BIT 0x8000

static const char kB64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

static int inRange(int id, int min, int count) {
    return id >= min && id < min + count;
}

/* a badge of the game's own (the builder fuses only those) */
static int gameBadge(int id) {
    return id >= BADGE_MIN && id < BADGE_MAX;
}

/* an id a code may carry: one whose meaning is the same in every game */
static int stableBadge(int id) {
    return gameBadge(id) || inRange(id, PORT_BADGE_SET_MIN, PORT_BADGE_SET_COUNT) ||
           inRange(id, PORT_PM64_BADGE_MIN, PORT_PM64_BADGE_COUNT) ||
           inRange(id, PORT_PM64_BADGE2_MIN, PORT_PM64_BADGE2_COUNT);
}

static unsigned fletcher16(const unsigned char* p, int n) {
    unsigned a = 0, b = 0;
    int i;
    for (i = 0; i < n; i++) {
        a = (a + p[i]) % 255u;
        b = (b + a) % 255u;
    }
    return (b << 8) | a;
}

int portLoadoutCodeMake(int set, char* out, int size, int* leftOut) {
    short ids[MAX_IDS];
    unsigned char bytes[1 + PORT_LOADOUT_NAME + MAX_IDS * 4 + 2];
    char name[PORT_LOADOUT_NAME];
    int n, i, len = 0, entries = 0, nameLen = 0;
    unsigned v = 0, sum;
    int bits = 0, o;
    *leftOut = 0;
    if (size > 0) {
        out[0] = '\0';
    }
    n = portLoadoutBadges(set, ids, MAX_IDS);
    if (n <= 0 || portLoadoutGet(set, name, sizeof(name)) < 0) {
        return 0;
    }
    /* the name, as Rename types it: plain letters only */
    bytes[len++] = 0;
    for (i = 0; name[i] != '\0' && nameLen < PORT_LOADOUT_NAME - 1; i++) {
        const unsigned char c = (unsigned char)name[i];
        if (c >= 0x20 && c < 0x7F) {
            bytes[len++] = c;
            nameLen++;
        }
    }
    bytes[0] = (unsigned char)nameLen;
    for (i = 0; i < n; i++) {
        const int id = ids[i];
        const int slot = portBadgeComboIs(id);
        int a = 0, b = 0;
        if (slot >= 0) {
            if (portBadgeComboPair(slot, &a, &b) && gameBadge(a) && gameBadge(b)) {
                bytes[len++] = (unsigned char)((PAIR_BIT | a) >> 8);
                bytes[len++] = (unsigned char)(a & 0xFF);
                bytes[len++] = (unsigned char)(b >> 8);
                bytes[len++] = (unsigned char)(b & 0xFF);
                entries++;
            } else {
                (*leftOut)++;
            }
        } else if (stableBadge(id)) {
            bytes[len++] = (unsigned char)(id >> 8);
            bytes[len++] = (unsigned char)(id & 0xFF);
            entries++;
        } else {
            (*leftOut)++; /* (the badge maker's: its effects are this player's own making) */
        }
    }
    if (entries == 0) {
        return 0;
    }
    sum = fletcher16(bytes, len);
    bytes[len++] = (unsigned char)(sum >> 8);
    bytes[len++] = (unsigned char)(sum & 0xFF);
    o = snprintf(out, (size_t)size, "%s%d:", PREFIX, VERSION_NOW);
    for (i = 0; i < len; i++) {
        v = (v << 8) | bytes[i];
        bits += 8;
        while (bits >= 6) {
            if (o < size - 1) {
                out[o++] = kB64[(v >> (bits - 6)) & 63];
            }
            bits -= 6;
        }
    }
    if (bits > 0 && o < size - 1) {
        out[o++] = kB64[(v << (6 - bits)) & 63];
    }
    out[o < size ? o : size - 1] = '\0';
    return o;
}

/* code's bytes (the part after the prefix, spaces and line breaks skipped): how many, -1 a letter that isn't one */
static int unbase64(const char* in, unsigned char* out, int max) {
    unsigned v = 0;
    int bits = 0, n = 0;
    for (; *in != '\0'; in++) {
        const char* at;
        if (*in == ' ' || *in == '\n' || *in == '\r' || *in == '\t') {
            continue;
        }
        at = strchr(kB64, *in);
        if (at == NULL) {
            return -1;
        }
        v = (v << 6) | (unsigned)(at - kB64);
        bits += 6;
        if (bits >= 8) {
            if (n >= max) {
                return -1;
            }
            out[n++] = (unsigned char)((v >> (bits - 8)) & 0xFF);
            bits -= 8;
        }
    }
    return n;
}

/* this save's fused badge of a and b (either way round), 0 none */
static int fusedOf(int a, int b) {
    int s;
    for (s = 0; s < PORT_BADGE_COMBO_COUNT; s++) {
        int x = 0, y = 0;
        if (portBadgeComboPair(s, &x, &y) && ((x == a && y == b) || (x == b && y == a))) {
            return PORT_BADGE_COMBO_MIN + s;
        }
    }
    return 0;
}

static void addMissing(PortLoadoutMissing* missing, int max, int* kinds, int a, int b) {
    int i;
    for (i = 0; i < *kinds; i++) {
        if (missing[i].a == a && missing[i].b == b) {
            missing[i].count++;
            return;
        }
    }
    if (*kinds < max) {
        missing[*kinds].a = (short)a;
        missing[*kinds].b = (short)b;
        missing[*kinds].count = 1;
        (*kinds)++;
    }
}

int portLoadoutCodeLoad(int set, const char* code, int* loaded, PortLoadoutMissing* missing, int maxMissing,
                        int* missingKinds, int* missingTotal) {
    unsigned char bytes[PORT_LOADOUT_CODE_MAX];
    short ids[MAX_IDS];
    unsigned char taken[MAX_BADGES];
    char name[PORT_LOADOUT_NAME];
    const PouchData* pouch = pouchGetPtr();
    const char* p = code;
    int n, i, at, nameLen, count = 0, version = 0, digits = 0;
    *loaded = 0;
    *missingKinds = 0;
    *missingTotal = 0;
    while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') {
        p++;
    }
    /* PCBDG<version>: (any case for the letters: a phone's keyboard may have capitalised it) */
    for (i = 0; PREFIX[i] != '\0'; i++) {
        const char c = p[i] >= 'a' && p[i] <= 'z' ? (char)(p[i] - 32) : p[i];
        if (c != PREFIX[i]) {
            return PORT_LCODE_BAD;
        }
    }
    p += i;
    while (*p >= '0' && *p <= '9' && digits < 4) {
        version = version * 10 + (*p++ - '0');
        digits++;
    }
    if (digits == 0 || *p != ':') {
        return PORT_LCODE_BAD;
    }
    if (version > VERSION_NOW) {
        return PORT_LCODE_NEWER;
    }
    if (version != VERSION_NOW) {
        return PORT_LCODE_BAD;
    }
    n = unbase64(p + 1, bytes, (int)sizeof(bytes));
    if (n < 1 + 2 + 2) {
        return PORT_LCODE_BAD;
    }
    if (fletcher16(bytes, n - 2) != (((unsigned)bytes[n - 2] << 8) | bytes[n - 1])) {
        return PORT_LCODE_BAD;
    }
    n -= 2;
    nameLen = bytes[0];
    if (nameLen >= PORT_LOADOUT_NAME || 1 + nameLen > n || ((n - 1 - nameLen) & 1) != 0) {
        return PORT_LCODE_BAD;
    }
    for (i = 0; i < nameLen; i++) {
        if (bytes[1 + i] < 0x20 || bytes[1 + i] >= 0x7F) {
            return PORT_LCODE_BAD;
        }
        name[i] = (char)bytes[1 + i];
    }
    name[nameLen] = '\0';
    if (portLoadoutGet(set, NULL, 0) < 0 || pouch == NULL) {
        return PORT_LCODE_NO_GAME;
    }
    /* the badges, every one checked before anything is put in place */
    memset(taken, 0, sizeof(taken));
    for (at = 1 + nameLen; at < n;) {
        const int w = (bytes[at] << 8) | bytes[at + 1];
        int id, a = 0, b = 0;
        at += 2;
        if (count >= MAX_IDS) {
            return PORT_LCODE_BAD;
        }
        if (w & PAIR_BIT) {
            if (at + 2 > n) {
                return PORT_LCODE_BAD;
            }
            a = w & ~PAIR_BIT;
            b = (bytes[at] << 8) | bytes[at + 1];
            at += 2;
            if (!gameBadge(a) || !gameBadge(b) || a == b) {
                return PORT_LCODE_BAD;
            }
            id = fusedOf(a, b);
        } else {
            if (!stableBadge(w)) {
                return PORT_LCODE_BAD;
            }
            id = w;
        }
        if (id != 0) {
            int k;
            ids[count++] = (short)id;
            for (k = 0; k < MAX_BADGES; k++) { /* (each copy in the bag counted once) */
                if (pouch->badges[k] == id && !taken[k]) {
                    taken[k] = 1;
                    break;
                }
            }
            if (k < MAX_BADGES) {
                continue;
            }
            a = id;
            b = 0;
            if (portBadgeComboIs(id) >= 0) {
                portBadgeComboPair(portBadgeComboIs(id), &a, &b);
            }
        }
        addMissing(missing, maxMissing, missingKinds, a, b);
        (*missingTotal)++;
    }
    if (count == 0 && *missingTotal == 0) {
        return PORT_LCODE_BAD;
    }
    *loaded = portLoadoutPut(set, name, ids, count);
    printf("[loadout code] loadout %d loaded: %d badges, %d not in the bag\n", set + 1, *loaded, *missingTotal);
    fflush(stdout);
    return PORT_LCODE_OK;
}

static void badgeName(int id, char* out, int size) {
    const char* t;
    if ((inRange(id, PORT_PM64_BADGE_MIN, PORT_PM64_BADGE_COUNT) ||
         inRange(id, PORT_PM64_BADGE2_MIN, PORT_PM64_BADGE2_COUNT)) &&
        portPm64Linked() == PM64_NONE) {
        snprintf(out, (size_t)size, "%s", portTrGame("A Paper Mario 64 badge (link your game)"));
        return;
    }
    t = portItemNameText(id);
    snprintf(out, (size_t)size, "%s", t != NULL && t[0] != '\0' ? t : "?");
}

void portLoadoutMissingLine(const PortLoadoutMissing* m, char* out, int size) {
    char a[64], b[64], line[160];
    badgeName(m->a, a, sizeof(a));
    if (m->b != 0) {
        badgeName(m->b, b, sizeof(b));
        snprintf(line, sizeof(line), "%s + %s", a, b);
    } else {
        snprintf(line, sizeof(line), "%s", a);
    }
    if (m->count > 1) {
        snprintf(out, (size_t)size, "%s x%d", line, m->count);
    } else {
        snprintf(out, (size_t)size, "%s", line);
    }
}
