/* Places' music (port/include/port/place_music.h): the places, the picks and their file, the code. */
#include "port/place_music.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/labs.h"
#include "port/settings.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the game's places: each field track, by its area (their order: the story's) */
static const struct {
    const char* track;
    const char* area;
} kPlaces[] = {
    {"BGM_STG0_GOR1", "gor"},    {"BGM_STG0_CSN1", "gor"},    {"BGM_STG0_TIK1", "tik"},   {"BGM_STG0_TIK2", "tik"},
    {"BGM_STG1_HEI1", "hei"},    {"BGM_STG1_TORIDE1", "hei"}, {"BGM_STG1_NOK1", "nok"},   {"BGM_STG1_GON1", "gon"},
    {"BGM_STG2_WIN1", "win"},    {"BGM_STG2_MRI1", "mri"},    {"BGM_STG2_MRI2", "mri"},   {"BGM_STG3_TOU1", "tou"},
    {"BGM_STG3_TOU2", "tou"},    {"BGM_STG3_URN1", "tou"},    {"BGM_STG4_USU1", "usu"},   {"BGM_STG4_GRA1", "gra"},
    {"BGM_STG4_JIN1", "jin"},    {"BGM_STG5_MUJ1", "muj"},    {"BGM_STG5_DOU1", "dou"},   {"BGM_STG6_EKI1", "hom"},
    {"BGM_STG6_HOM1", "hom"},    {"BGM_STG6_RSH1", "rsh"},    {"BGM_STG6_RSH2", "rsh"},   {"BGM_STG6_RSH3", "rsh"},
    {"BGM_STG6_PIK1", "pik"},    {"BGM_STG6_PIK2", "pik"},    {"BGM_STG7_BOM1", "bom"},   {"BGM_STG7_MON1", "moo"},
    {"BGM_STG7_DUN1", "aji"},    {"BGM_STG7_DUN2", "aji"},    {"BGM_STG8_LST1", "las"},   {"BGM_STG8_LST2", "las"},
    {"BGM_STG8_LST3", "las"},    {"BGM_STG0_100DN1", "jon"},
};
#define PLACES ((int)(sizeof(kPlaces) / sizeof(kPlaces[0])))

static const char* const kGameKeys[PORT_PLACE_MUSIC_GAMES] = {"pm64", "spm", "remake"};

static char sPick[PORT_PLACE_MUSIC_GAMES][PLACES][64]; /* "" none; "=" the game's own; else the pick */
static int sRead;
static unsigned sSerial = 1;

int portPlaceMusicCount(void) {
    return PLACES;
}

const char* portPlaceMusicTrack(int i) {
    return i >= 0 && i < PLACES ? kPlaces[i].track : "";
}

const char* portPlaceMusicArea(int i) {
    return i >= 0 && i < PLACES ? kPlaces[i].area : "";
}

int portPlaceMusicNumber(int i) {
    int k, n = 0;
    if (i < 0 || i >= PLACES) {
        return 0;
    }
    for (k = 0; k <= i; k++) {
        n += strcmp(kPlaces[k].area, kPlaces[i].area) == 0 ? 1 : 0;
    }
    return n;
}

int portPlaceMusicInArea(int i) {
    int k, n = 0;
    if (i < 0 || i >= PLACES) {
        return 0;
    }
    for (k = 0; k < PLACES; k++) {
        n += strcmp(kPlaces[k].area, kPlaces[i].area) == 0 ? 1 : 0;
    }
    return n;
}

const char* portPlaceMusicGameKey(int game) {
    return game >= 0 && game < PORT_PLACE_MUSIC_GAMES ? kGameKeys[game] : "";
}

static int gameOf(const char* key) {
    int g;
    for (g = 0; g < PORT_PLACE_MUSIC_GAMES; g++) {
        if (strcmp(key, kGameKeys[g]) == 0) {
            return g;
        }
    }
    return -1;
}

/* a track's place: its own name, a muffled copy's (BGM_M_STG1_NOK1) or a code's (STG1_NOK1); -1 none */
static int placeOf(const char* track) {
    char plain[48];
    int i;
    if (track == NULL) {
        return -1;
    }
    if (strncmp(track, "BGM_M_", 6) == 0) {
        snprintf(plain, sizeof(plain), "BGM_%s", track + 6);
        track = plain;
    } else if (strncmp(track, "BGM_", 4) != 0) {
        snprintf(plain, sizeof(plain), "BGM_%s", track);
        track = plain;
    }
    for (i = 0; i < PLACES; i++) {
        if (strcmp(kPlaces[i].track, track) == 0) {
            return i;
        }
    }
    return -1;
}

static void filePath(char* out, size_t size) {
    snprintf(out, size, "%s/place_music.txt", portSettingsUserPath());
}

static void trim(char* s) {
    size_t n = strlen(s);
    char* p = s;
    while (n > 0 && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n')) {
        s[--n] = '\0';
    }
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    if (p != s) {
        memmove(s, p, strlen(p) + 1);
    }
}

static void readSaved(void) {
    char path[1024], line[256];
    FILE* f;
    int n = 0;
    sRead = 1;
    filePath(path, sizeof(path));
    if ((f = portFopen(path, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char game[16], track[48];
        char* eq;
        int g, p;
        if (strchr(line, '\n') == NULL && !feof(f)) {
            /* a line longer than the buffer: skip it whole, its tail is not a line of its own */
            int c;
            while ((c = fgetc(f)) != EOF && c != '\n') {
            }
            continue;
        }
        if (line[0] == '#' || (eq = strchr(line, '=')) == NULL) {
            continue;
        }
        *eq = '\0';
        if (sscanf(line, "%15s %47s", game, track) != 2 || (g = gameOf(game)) < 0 || (p = placeOf(track)) < 0) {
            continue;
        }
        trim(eq + 1);
        snprintf(sPick[g][p], sizeof(sPick[g][p]), "%s", eq + 1);
        n += sPick[g][p][0] != '\0';
    }
    fclose(f);
    printf("[places] %d picks read\n", n);
    fflush(stdout);
}

int portPlaceMusicFromCode(const char* code, int* game);

/* the picks kept, then (tests) $TTYD_PLACE_MUSIC_CODE's code read over them, as Paste a code does */
static void readFile(void) {
    const char* test = getenv("TTYD_PLACE_MUSIC_CODE");
    readSaved();
    if (test != NULL && test[0] != '\0') {
        (void)portPlaceMusicFromCode(test, NULL);
    }
}

static void writeFile(void) {
    char path[1024];
    FILE* f;
    int g, p;
    filePath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return;
    }
    fprintf(f, "# Places' music (Settings, Audio, Soundtrack): <soundtrack> <place's track> = <pick>\n"
               "# the pick: a Paper Mario 64 song's number, a remake or Super Paper Mario track's name, or = the "
               "game's own\n");
    for (g = 0; g < PORT_PLACE_MUSIC_GAMES; g++) {
        for (p = 0; p < PLACES; p++) {
            if (sPick[g][p][0] != '\0') {
                fprintf(f, "%s %s = %s\n", kGameKeys[g], kPlaces[p].track, sPick[g][p]);
            }
        }
    }
    portFileWriteClose(f, path);
}

static int switchOn(void) {
    const int* on = portSettingsDeclare("place_music", 1, 0, 1);
    return on == NULL || *on != 0;
}

const char* portPlaceMusicPicked(int game, const char* track) {
    int p;
    if (!sRead) {
        readFile();
    }
    if (game < 0 || game >= PORT_PLACE_MUSIC_GAMES || !switchOn() || (p = placeOf(track)) < 0 ||
        sPick[game][p][0] == '\0') {
        return NULL;
    }
    return strcmp(sPick[game][p], "=") == 0 ? "" : sPick[game][p];
}

int portPlaceMusicPick(int game, const char* track) {
    const char* pick = portPlaceMusicPicked(game, track);
    char* end;
    long v;
    if (pick == NULL) {
        return PORT_PLACE_MUSIC_NONE;
    }
    if (pick[0] == '\0') {
        return PORT_PLACE_MUSIC_GAME;
    }
    v = strtol(pick, &end, 0);
    return end != pick && v >= 0 && v < 0x100 ? (int)v : PORT_PLACE_MUSIC_NONE;
}

void portPlaceMusicSet(int game, const char* track, const char* pick) {
    int p;
    if (!sRead) {
        readFile();
    }
    if (game < 0 || game >= PORT_PLACE_MUSIC_GAMES || (p = placeOf(track)) < 0) {
        return;
    }
    snprintf(sPick[game][p], sizeof(sPick[game][p]), "%s", pick == NULL ? "" : pick[0] == '\0' ? "=" : pick);
    sSerial++;
    writeFile();
    printf("[places] %s %s: %s\n", kGameKeys[game], kPlaces[p].track,
           pick == NULL ? "the soundtrack's own" : pick[0] == '\0' ? "the game's own" : pick);
    fflush(stdout);
}

void portPlaceMusicClear(int game) {
    if (!sRead) {
        readFile();
    }
    if (game < 0 || game >= PORT_PLACE_MUSIC_GAMES) {
        return;
    }
    memset(sPick[game], 0, sizeof(sPick[game]));
    sSerial++;
    writeFile();
    printf("[places] %s: every place back to the soundtrack's own\n", kGameKeys[game]);
    fflush(stdout);
}

int portPlaceMusicPicks(int game) {
    int p, n = 0;
    if (!sRead) {
        readFile();
    }
    for (p = 0; game >= 0 && game < PORT_PLACE_MUSIC_GAMES && p < PLACES; p++) {
        n += sPick[game][p][0] != '\0';
    }
    return n;
}

unsigned portPlaceMusicSerial(void) {
    return sSerial;
}

int portPlaceMusicActive(void) {
    const int* remake = portSettingsDeclare("remake_music", 0, 0, 2);
    const int* spm = portSettingsDeclare("spm_music", 0, 0, 1);
    const int* pm64 = portSettingsDeclare("pm64_music", 0, 0, 2);
    if (remake != NULL && *remake != 0 && portLabOn("remake_music")) {
        return PORT_PLACE_MUSIC_REMAKE;
    }
    if (spm != NULL && *spm != 0 && portLabOn("spm_link")) {
        return PORT_PLACE_MUSIC_SPM;
    }
    if (pm64 != NULL && *pm64 != 0) {
        return PORT_PLACE_MUSIC_PM64;
    }
    return -1;
}

int portPlaceMusicCode(int game, char* out, int size) {
    int p, n, first = 1;
    if (!sRead) {
        readFile();
    }
    if (game < 0 || game >= PORT_PLACE_MUSIC_GAMES || size < 32) {
        return 0;
    }
    n = snprintf(out, (size_t)size, "PCPLACES1 %s ", kGameKeys[game]);
    for (p = 0; p < PLACES && n < size; p++) {
        if (sPick[game][p][0] != '\0') {
            n += snprintf(out + n, (size_t)(size - n), "%s%s=%s", first ? "" : "|", kPlaces[p].track + 4,
                          sPick[game][p]);
            first = 0;
        }
    }
    if (n >= size) {
        out[0] = '\0';
        return 0;
    }
    return n;
}

int portPlaceMusicFromCode(const char* code, int* game) {
    char buf[4096], key[16];
    char fresh[PLACES][64];
    char* at;
    char* item;
    int g, n = 0, skip = 0;
    if (code == NULL) {
        return -1;
    }
    while (*code == ' ' || *code == '\t' || *code == '\r' || *code == '\n') {
        code++;
    }
    if (strncmp(code, "PCPLACES1 ", 10) != 0 || sscanf(code + 10, "%15s", key) != 1 || (g = gameOf(key)) < 0) {
        return -1;
    }
    snprintf(buf, sizeof(buf), "%s", code + 10 + strlen(key));
    trim(buf);
    if (!sRead) {
        readFile();
    }
    memset(fresh, 0, sizeof(fresh));
    for (item = buf; item != NULL && *item != '\0'; item = at) {
        char* eq;
        int p;
        at = strchr(item, '|');
        if (at != NULL) {
            *at++ = '\0';
        }
        if ((eq = strchr(item, '=')) == NULL) {
            skip++;
            continue;
        }
        *eq = '\0';
        trim(item);
        trim(eq + 1);
        if ((p = placeOf(item)) < 0 || eq[1] == '\0') {
            skip++;
            continue;
        }
        snprintf(fresh[p], sizeof(fresh[p]), "%s", eq + 1);
        n++;
    }
    if (n == 0) {
        /* a header but nothing usable: keep the player's picks as they are */
        printf("[places] code read: %s, nothing usable (%d left out); picks kept\n", kGameKeys[g], skip);
        fflush(stdout);
        if (game != NULL) {
            *game = g;
        }
        return 0;
    }
    memcpy(sPick[g], fresh, sizeof(sPick[g]));
    sSerial++;
    writeFile();
    printf("[places] code read: %s, %d picks (%d left out)\n", kGameKeys[g], n, skip);
    fflush(stdout);
    if (game != NULL) {
        *game = g;
    }
    return n;
}
