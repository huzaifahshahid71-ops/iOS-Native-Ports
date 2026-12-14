/* More soundtracks (port/include/port/more_music.h): another Paper Mario's music from the player's own extracted
 * files, in a folder of the music folder. Read on the device only; nothing of those games is in Paper Cut. */
#include "port/more_music.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "port/discover.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/gameplus.h"
#include "port/labs.h"
#include "port/music.h"
#include "port/settings.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#endif

enum { MAX_FILES = 512, MAX_PAIRS = 256 };
enum { K_OTHER, K_FIELD, K_BATTLE, K_JINGLE };

static const struct {
    const char* folder;
    const char* name;
} kGames[] = {
    {"color_splash", "Paper Mario: Color Splash"},
    {"origami_king", "Paper Mario: The Origami King"},
    {"sticker_star", "Paper Mario: Sticker Star"},
};
enum { GAME_COUNT = (int)(sizeof(kGames) / sizeof(kGames[0])) };

typedef struct {
    char path[512];
    char name[96];
    int battle; /* its name says a fight, or it is in the folder's battle folder */
} MoreFile;

typedef struct {
    int track;
    char file[96]; /* a file of the folder, by name (with or without its extension) */
} Pair;

static MoreFile* sFiles;
static int sFileCount;
static Pair sPairs[MAX_PAIRS];
static int sPairCount;
static int sGame = -1;         /* the game the lists above are of */
static char sFolder[600];
static time_t sReadAt;         /* when the folder was read */
static int sLog = -1;

static int logOn(void) {
    if (sLog < 0) {
        const char* e = getenv("TTYD_MORE_MUSIC");
        sLog = e != NULL && strcmp(e, "log") == 0;
    }
    return sLog;
}

static int picked(void) {
    static int* sKey;
    if (sKey == NULL) {
        /* declared here as well as by more_music.cpp: a build without the settings page (headless) has only the C
           side, and a Find before nostalgic_pc.c's first declare missed the folder (aoracle_switch_cs/_tok heard
           the disc's stream all through, and the scenes' first track) */
        sKey = portSettingsDeclare("more_music", 0, 0, portLabStashed("ss_link") ? 2 : 3);
    }
    if (*sKey < 1 || *sKey > GAME_COUNT || !portLabOn("more_music")) {
        return -1;
    }
    if (*sKey == 3 && portLabStashed("ss_link")) {
        return -1; /* (Sticker Star stashed, labs.h PORT_STICKER_STAR: its folder not played; more_music.cpp) */
    }
    return *sKey - 1;
}

static int prefix(const char* s, const char* p) {
    return strncmp(s, p, strlen(p)) == 0;
}

/* the game track's kind, as music_pc.c sorts them */
static int kindOf(const char* n) {
    if (prefix(n, "BGM_STG") || prefix(n, "BGM_M_STG")) {
        return K_FIELD;
    }
    if (prefix(n, "BGM_ZAKO_BATTLE") || prefix(n, "BGM_KOBOSS_BATTLE") || prefix(n, "BGM_CHUBOSS_BATTLE") ||
        prefix(n, "BGM_BOSS_")) {
        return K_BATTLE;
    }
    if (prefix(n, "BGM_FF_") || prefix(n, "BGM_BATTLE_")) {
        return K_JINGLE;
    }
    return K_OTHER;
}

static int sameN(const char* a, const char* b, size_t n) {
    size_t i;
    for (i = 0; i < n; i++) {
        if (a[i] == '\0' || b[i] == '\0' || tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
    }
    return 1;
}

static int same(const char* a, const char* b) {
    for (; *a != '\0' && *b != '\0'; a++, b++) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
    }
    return *a == *b;
}

static int contains(const char* s, const char* word) {
    const size_t n = strlen(word);
    for (; *s != '\0'; s++) {
        size_t i = 0;
        while (i < n && s[i] != '\0' && tolower((unsigned char)s[i]) == word[i]) {
            i++;
        }
        if (i == n) {
            return 1;
        }
    }
    return 0;
}

/* the extensions Paper Cut plays: the remake's containers (remake_music_pc.c reads them) and music_pc.c's own */
static int playable(const char* name) {
    static const char* const kExt[] = {".bfstm", ".bcstm", ".bwav", ".opus", ".lopus",
                                       ".ogg",   ".wav",   ".mp3",  ".flac"};
    const char* dot = strrchr(name, '.');
    size_t i;
    if (dot == NULL) {
        return 0;
    }
    for (i = 0; i < sizeof(kExt) / sizeof(kExt[0]); i++) {
        if (same(dot, kExt[i])) {
            return 1;
        }
    }
    return 0;
}

static void addFile(const char* dir, const char* name, int battleDir) {
    MoreFile* f;
    if (sFileCount >= MAX_FILES || !playable(name) || strlen(name) >= sizeof(f->name)) {
        return;
    }
    f = &sFiles[sFileCount++];
    snprintf(f->path, sizeof(f->path), "%s/%s", dir, name);
    snprintf(f->name, sizeof(f->name), "%s", name);
    f->battle = battleDir || contains(name, "battle") || contains(name, "boss") || contains(name, "btl") ||
                contains(name, "fight");
}

static void scanDir(const char* dir, int battleDir) {
#ifdef _WIN32
    wchar_t w[700];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    char pattern[700];
    snprintf(pattern, sizeof(pattern), "%s/*", dir);
    if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 700) <= 0) {
        return;
    }
    h = FindFirstFileW(w, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        char name[260];
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof(name), NULL, NULL) > 0) {
            addFile(dir, name, battleDir);
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
#else
    DIR* d = opendir(dir);
    struct dirent* e;
    if (d == NULL) {
        return;
    }
    while ((e = readdir(d)) != NULL) {
        if (e->d_name[0] != '.') {
            addFile(dir, e->d_name, battleDir);
        }
    }
    closedir(d);
#endif
}

static int trackNamed(const char* name) {
    int i;
    for (i = 1; i < portBgmCount(); i++) {
        const char* n = portBgmName(i);
        if (n[0] != '\0' && same(n, name)) {
            return i;
        }
    }
    return -1;
}

static char* trim(char* s) {
    char* e;
    while (*s == ' ' || *s == '\t') {
        s++;
    }
    e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) {
        *--e = '\0';
    }
    return s;
}

/* tracks.txt: written once with every place's and battle's track left blank, read each time the folder is */
static void writePairs(const char* file, int game) {
    static const char* const kHeads[] = {"Battle music", "Field music (rooms and areas)"};
    FILE* f = portFileWriteOpen(file, "w"); /* (to .tmp, renamed over it once whole) */
    int k, i;
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: %s's music in place of the game's (Settings > Audio > Soundtrack: Other soundtracks).\n"
               "# Put the music files you extracted from your own copy in this folder, then name one after a track\n"
               "# below (BGM_STG1_NOK1 = Town_01.bfstm). A track left blank gets one of this folder's files by kind:\n"
               "# one whose name says battle, boss, btl or fight (or in the battle folder here) for a battle, any\n"
               "# other for a place. Jingles and scenes keep the game's unless you name a file for them:\n"
               "# any name from the music folder's tracks.txt works here.\n"
               "# Files: .bfstm, .bcstm, .bwav, .opus and .lopus as the games keep them, or .ogg, .wav, .mp3, .flac.\n",
            kGames[game].name);
    for (k = 0; k < 2; k++) {
        fprintf(f, "\n# %s:\n", kHeads[k]);
        for (i = 1; i < portBgmCount(); i++) {
            const char* n = portBgmName(i);
            if (n[0] != '\0' && kindOf(n) == (k == 0 ? K_BATTLE : K_FIELD)) {
                fprintf(f, "%s =\n", n);
            }
        }
    }
    portFileWriteClose(f, file);
}

static void readPairs(const char* file) {
    char line[400];
    FILE* f = portFopen(file, "r");
    sPairCount = 0;
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL && sPairCount < MAX_PAIRS) {
        char* eq = strchr(line, '=');
        char *left, *right;
        int track;
        if (line[0] == '#' || eq == NULL) {
            continue;
        }
        *eq = '\0';
        left = trim(line);
        right = trim(eq + 1);
        if (*right == '\0' || (track = trackNamed(left)) < 0) {
            continue;
        }
        sPairs[sPairCount].track = track;
        snprintf(sPairs[sPairCount].file, sizeof(sPairs[sPairCount].file), "%s", right);
        sPairCount++;
    }
    fclose(f);
}

static void readFolder(int game) {
    char battle[700], pairs[700];
    if (sFiles == NULL && (sFiles = calloc(MAX_FILES, sizeof(MoreFile))) == NULL) {
        return;
    }
    sGame = game;
    sFileCount = 0;
    snprintf(sFolder, sizeof(sFolder), "%s/%s", portMusicFolder(), kGames[game].folder);
    portMkdir(sFolder);
    snprintf(pairs, sizeof(pairs), "%s/tracks.txt", sFolder);
    if (portPathKind(pairs) != 1) {
        writePairs(pairs, game);
    }
    scanDir(sFolder, 0);
    snprintf(battle, sizeof(battle), "%s/battle", sFolder);
    scanDir(battle, 1);
    readPairs(pairs);
    sReadAt = time(NULL);
    if (sFileCount > 0) {
        portDiscoverReady("more_music"); /* (the player's files are there) */
    }
    if (logOn()) {
        int i;
        printf("[more music] %s: %d files, %d tracks named in tracks.txt\n", kGames[game].name, sFileCount,
               sPairCount);
        for (i = 0; i < sFileCount; i++) {
            printf("[more music]   %s%s\n", sFiles[i].name, sFiles[i].battle ? " (battle)" : "");
        }
        fflush(stdout);
    }
}

/* the folder as it is now: read again when the pick changed, or a few seconds on (files added since) */
static int current(void) {
    const int game = picked();
    if (game < 0) {
        return -1;
    }
    if (game != sGame || time(NULL) - sReadAt >= 5) {
        readFolder(game);
    }
    return sFiles != NULL ? game : -1;
}

static const MoreFile* fileNamed(const char* want) {
    int i;
    for (i = 0; i < sFileCount; i++) {
        const char* dot = strrchr(sFiles[i].name, '.');
        if (same(sFiles[i].name, want)) {
            return &sFiles[i];
        }
        if (dot != NULL && strlen(want) == (size_t)(dot - sFiles[i].name) &&
            sameN(sFiles[i].name, want, strlen(want))) {
            return &sFiles[i];
        }
    }
    return NULL;
}

/* a blank track's file: one of the kind's, the same for the same track (by its name's hash) */
static const MoreFile* fileByKind(const char* track, int battle) {
    unsigned h = 2166136261u;
    int count = 0, i, pick;
    for (i = 0; i < sFileCount; i++) {
        count += sFiles[i].battle == battle;
    }
    if (count == 0) {
        return NULL;
    }
    for (; *track != '\0'; track++) {
        h = (h ^ (unsigned char)*track) * 16777619u;
    }
    pick = (int)(h % (unsigned)count);
    for (i = 0; i < sFileCount; i++) {
        if (sFiles[i].battle == battle && pick-- == 0) {
            return &sFiles[i];
        }
    }
    return NULL;
}

int portMoreMusicFor(int id, const char* map, char* path, size_t pathSize, char* name, size_t nameSize) {
    const MoreFile* f = NULL;
    const char* track;
    int i, kind, game;
    (void)map;
    if (id <= 0 || id >= portBgmCount() || (game = current()) < 0 || sFileCount == 0) {
        return 0;
    }
    track = portBgmName(id);
    for (i = 0; i < sPairCount && f == NULL; i++) {
        if (sPairs[i].track == id) {
            f = fileNamed(sPairs[i].file);
            if (f == NULL && logOn()) {
                printf("[more music] %s: tracks.txt names %s, not in the folder\n", track, sPairs[i].file);
                fflush(stdout);
            }
        }
    }
    kind = kindOf(track);
    if (f == NULL && (kind == K_FIELD || kind == K_BATTLE)) {
        /* a track named BGM_M_STG... is the place's music walking between rooms: the place's own pick */
        f = fileByKind(prefix(track, "BGM_M_") ? track + 6 : track + 4, kind == K_BATTLE);
    }
    if (f == NULL) {
        return 0;
    }
    snprintf(path, pathSize, "%s", f->path);
    snprintf(name, nameSize, "%s: %s", kGames[game].name, f->name);
    return 1;
}

const char* portMoreMusicGame(void) {
    const int game = picked();
    return game >= 0 ? kGames[game].name : NULL;
}

const char* portMoreMusicFolder(void) {
    return current() >= 0 ? sFolder : NULL;
}

/* a folder holds a playable file (Windows: FindFirstFile; else readdir) */
static int anyIn(const char* dir) {
    int found = 0;
#ifdef _WIN32
    wchar_t w[700];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    char pattern[700];
    snprintf(pattern, sizeof(pattern), "%s/*", dir);
    if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 700) <= 0 ||
        (h = FindFirstFileW(w, &fd)) == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        char name[260];
        found = !(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof(name), NULL, NULL) > 0 &&
                playable(name);
    } while (!found && FindNextFileW(h, &fd));
    FindClose(h);
#else
    DIR* d = opendir(dir);
    struct dirent* e;
    if (d == NULL) {
        return 0;
    }
    while (!found && (e = readdir(d)) != NULL) {
        found = e->d_name[0] != '.' && playable(e->d_name);
    }
    closedir(d);
#endif
    return found;
}

int portMoreMusicAnyFiles(void) {
    static time_t sAt;
    static int sAny;
    int g;
    if (sAny || (sAt != 0 && time(NULL) - sAt < 60)) {
        return sAny;
    }
    sAt = time(NULL);
    for (g = 0; g < GAME_COUNT && !sAny; g++) {
        char dir[700];
        if (g == 2 && portLabStashed("ss_link")) {
            continue; /* (Sticker Star's folder: stashed, picked) */
        }
        snprintf(dir, sizeof(dir), "%s/%s", portMusicFolder(), kGames[g].folder);
        sAny = anyIn(dir);
    }
    return sAny;
}

int portMoreMusicRescan(void) {
    const int game = picked();
    if (game < 0) {
        return 0;
    }
    readFolder(game);
    return sFileCount;
}
