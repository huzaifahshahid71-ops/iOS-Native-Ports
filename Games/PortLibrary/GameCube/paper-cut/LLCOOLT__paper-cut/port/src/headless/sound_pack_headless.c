/* Sound packs in the headless build (port/include/port/sound_pack.h): Aurora's come from the mods (port/mods/mods.cpp,
 * PORT_MODS, which headless has not); here the user folder's mods/<folder>/sounds/*.wav are read the same way, so the
 * sound pack test rows run headless too. Folders only (no .zip or .ttydmod; sounds/ itself, not its subfolders), in name order, the first one winning as
 * mods.txt's order does when it names none; a folder named in mods.txt with "-" in front of its mod id is left out. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dirent.h>
#endif
#include "port/file_pc.h"
#include "port/settings.h"
#include "port/sound_pack.h"

#define SOUNDS_MAX 512

typedef struct Sound {
    char key[64];    /* the sound's name, upper case */
    char path[600];  /* its file */
} Sound;

static Sound sSounds[SOUNDS_MAX];
static int sCount;

static void upper(char* dst, const char* src, size_t n) {
    size_t i;
    for (i = 0; i + 1 < n && src[i] != '\0'; i++) {
        dst[i] = (char)(src[i] >= 'a' && src[i] <= 'z' ? src[i] - 32 : src[i]);
    }
    dst[i] = '\0';
}

/* the names in dir (dirs: its folders, else its files) into out, sorted; how many */
static int listDir(const char* dir, int dirs, char out[][260], int max) {
    int n = 0, i, j;
#ifdef _WIN32
    wchar_t w[600];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    char pattern[600];
    snprintf(pattern, sizeof(pattern), "%s/*", dir);
    if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 600) <= 0) {
        return 0;
    }
    h = FindFirstFileW(w, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        const int isDir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        if (n < max && isDir == dirs && fd.cFileName[0] != L'.' &&
            WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, out[n], 260, NULL, NULL) > 0) {
            n++;
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
#else
    DIR* d = opendir(dir);
    struct dirent* e;
    if (d == NULL) {
        return 0;
    }
    while ((e = readdir(d)) != NULL && n < max) {
        char p[900];
        if (e->d_name[0] == '.') {
            continue;
        }
        snprintf(p, sizeof(p), "%s/%s", dir, e->d_name);
        if ((portPathKind(p) == 2) == dirs) {
            snprintf(out[n++], 260, "%s", e->d_name);
        }
    }
    closedir(d);
#endif
    for (i = 1; i < n; i++) { /* (a few: insertion sort) */
        char t[260];
        memcpy(t, out[i], sizeof(t));
        for (j = i; j > 0 && strcmp(out[j - 1], t) > 0; j--) {
            memcpy(out[j], out[j - 1], sizeof(t));
        }
        memcpy(out[j], t, sizeof(t));
    }
    return n;
}

static char* readAll(const char* path, size_t* size) {
    FILE* f = portFopen(path, "rb");
    long n;
    char* data;
    if (f == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = n > 0 ? (char*)malloc((size_t)n + 1) : NULL;
    if (data != NULL && fread(data, 1, (size_t)n, f) != (size_t)n) {
        free(data);
        data = NULL;
    }
    fclose(f);
    if (data != NULL) {
        data[n] = '\0';
        *size = (size_t)n;
    }
    return data;
}

/* the folder's mod is turned off in mods.txt ("-id" with id its mod.json's) */
static int turnedOff(const char* list, const char* folder) {
    char path[900], id[200];
    size_t size = 0;
    char* json;
    const char* p;
    int off = 0;
    if (list == NULL) {
        return 0;
    }
    snprintf(path, sizeof(path), "%s/mod.json", folder);
    json = readAll(path, &size);
    p = json != NULL ? strstr(json, "\"id\"") : NULL;
    p = p != NULL ? strchr(p + 4, '"') : NULL;
    if (p != NULL) {
        const char* end = strchr(p + 1, '"');
        if (end != NULL && (size_t)(end - p - 1) < sizeof(id) - 1) {
            const char* l = list;
            memcpy(id, p + 1, (size_t)(end - p - 1));
            id[end - p - 1] = '\0';
            while ((l = strstr(l, id)) != NULL) {
                const char c = l[strlen(id)];
                if (l > list && l[-1] == '-' && (l - 1 == list || l[-2] == '\n') &&
                    (c == '\0' || c == '\r' || c == '\n' || c == ' ')) {
                    off = 1;
                }
                l++;
            }
        }
    }
    free(json);
    return off;
}

static int has(const char* name) {
    char key[64];
    int i;
    upper(key, name, sizeof(key));
    for (i = 0; i < sCount; i++) {
        if (strcmp(sSounds[i].key, key) == 0) {
            return 1;
        }
    }
    return 0;
}

static unsigned char* readSound(const char* name, size_t* size) {
    char key[64];
    int i;
    upper(key, name, sizeof(key));
    for (i = 0; i < sCount; i++) {
        if (strcmp(sSounds[i].key, key) == 0) {
            return (unsigned char*)readAll(sSounds[i].path, size);
        }
    }
    return NULL;
}

static PortSoundPackSource sSource = {has, readSound, 0};

void portHeadlessSoundPacksInit(void) {
    static char mods[64][260], files[SOUNDS_MAX][260];
    char dir[600], folder[900], sounds[1200], path[1600];
    size_t size = 0;
    char* list;
    int nm, m;
    snprintf(dir, sizeof(dir), "%s/mods", portSettingsUserPath());
    snprintf(path, sizeof(path), "%s/mods.txt", dir);
    list = readAll(path, &size);
    nm = listDir(dir, 1, mods, 64);
    sCount = 0;
    for (m = 0; m < nm; m++) {
        int nf, f;
        snprintf(folder, sizeof(folder), "%s/%s", dir, mods[m]);
        if (turnedOff(list, folder)) {
            continue;
        }
        snprintf(sounds, sizeof(sounds), "%s/sounds", folder);
        nf = listDir(sounds, 0, files, SOUNDS_MAX);
        for (f = 0; f < nf && sCount < SOUNDS_MAX; f++) {
            char key[64];
            const size_t len = strlen(files[f]);
            if (len < 5 || len - 4 >= sizeof(key)) {
                continue;
            }
            upper(key, files[f], sizeof(key));
            if (strcmp(key + len - 4, ".WAV") != 0) {
                continue;
            }
            key[len - 4] = '\0';
            if (has(key)) {
                continue; /* (the first mod's kept) */
            }
            snprintf(sSounds[sCount].key, sizeof(sSounds[sCount].key), "%s", key);
            snprintf(sSounds[sCount].path, sizeof(sSounds[sCount].path), "%s/%s", sounds, files[f]);
            sCount++;
        }
    }
    free(list);
    sSource.generation++;
    portSoundPackSetSource(&sSource);
    if (sCount > 0) {
        printf("[mods] sound packs: %d sounds replaced\n", sCount);
        fflush(stdout);
    }
}
