/* The Switch remake's soundtrack from the player's own extracted files (port/include/port/remake_music.h,
 * docs/REMAKE_MUSIC.md). The folder they picked is listed (a few folders deep), each music file's first bytes
 * checked (Switch Opus, BFSTM, BWAV, and the BWAVs inside BARS archives), and each matched to the game's tracks:
 * by remake_tracks.txt, by the game's track names, or by the remake's track titles (remake_tracks.h, by area for
 * the battle themes). music_pc.c plays the match in place of the track as it does the player's own files. Nothing
 * is copied, written into the folder, decrypted or fetched: the files are read where they are, on this device,
 * and packed game files (NSP, XCI, NCA) are never opened. */
#include "port/remake_music.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */
#include "port/labs.h"
#include "port/remake_toggle.h"
#include "remake_sound_tables.h"
#include "port/remake_elf.h"
#include "port/remake_names.h"
#include "port/remake_text.h"
#include "port/remake_script_prep.h"
#include "port/link_wait.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "evt/evt_cmd.h"
#include "driver/seqdrv.h"

#include <dolphin/dvd.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/music.h"
#include "port/gameplus.h"
#include "port/menu_tap.h"
#include "port/music.h"
#include "port/ui_kit.h"
#include "port/nx_audio.h"
#include "port/nx_opus.h"
#include "port/nx_sound_archive.h"
#include "port/practice.h"
#include "port/remake_tracks.h"
#include "port/settings.h"
#include "port/place_music.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#else
#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
#endif
#ifndef _WIN32
#include <pthread.h> /* (the loop finder's thread) */
#endif
#ifdef __ANDROID__
#include <unistd.h>
#include "port/android_pc.h"
#endif
#if defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#include "port/ios_pc.h"
#define REMAKE_IOS 1
#endif
#endif

#define MAX_TRACKS 2048
#define MAX_LOOPS 1024
#define MAX_AREA_LINES 128
#define DEPTH 8               /* (a rip's own folder, then romfs/sound/stream/BGM/O/<set>/: a few levels down) */
#define HEAD_BYTES 4096       /* read of each file for the check */
#define MAX_BARS (64u << 20)  /* a BARS archive read whole for its list: bigger ones are left out */
#define ID_SEP '|'            /* "<archive>|<sound>": one sound of a BARS archive, as a path */

/* what a file is */
enum { KIND_NONE, KIND_OPUS, KIND_NX, KIND_BARS, KIND_TXTP, KIND_PACKED, KIND_PLAIN };
/* (KIND_PLAIN: a rip converted to WAV, OGG, FLAC or MP3, "BGM_X_opus.wav" or "BGM_X_opus.opus.wav": music_pc.c's
   own readers play it, at its own loop (a WAV's sampler loop, LOOPSTART tags), else the folder's) */
#define PATH_MAX_LEN 1200     /* a file's path, or an Android document URI (the picked tree's path is in it twice) */
#define ALIAS "remake:"       /* a path too long for the players' 512-byte slots: "remake:<file name>" stands for it */

typedef struct Track {
    char name[96];  /* the file's name without its extension, or the BARS sound's name */
    char key[96];   /* name as titles are compared (remake_tracks.h) */
    char path[PATH_MAX_LEN]; /* its file (or document URI); a BARS sound: "<archive>|<name>" */
    char leaf[160]; /* its file's own name with its extension (a BARS sound: "<archive>|<name>"): ALIAS's */
    int format;     /* KIND_OPUS, KIND_NX or KIND_PLAIN */
    unsigned long offset, size; /* a BARS sound's BWAV in its archive (else 0, 0: the whole file) */
    int bgm;        /* the game's track it plays for everywhere (remake_tracks.txt or its name), 0 none */
    int titleBgm;   /* the game's track its title is mapped to (remake_tracks.h; the jukebox's), 0 none */
    int playable;
    int byMap;      /* matched by remake_tracks.txt */
    const char* why; /* not playable: why (English, the log's) */
    unsigned loopStart, loopEnd; /* remake_tracks.txt's or a .txtp's; loopEnd 0 none */
} Track;

typedef struct Loop {
    char name[96]; /* the .txtp's file name without its extension (or the file it names) */
    unsigned start, end;
} Loop;

/* a remake_tracks.txt line for some areas only: "BGM_ZAKO_BATTLE1@hei,tik = <file>" */
typedef struct AreaLine {
    int bgm;
    char areas[64];
    int track;
} AreaLine;

static int* sOn;
static char sFolder[1024];     /* as picked: a path, or a content:// tree */
/* what remake_music_folder.txt holds (iOS: "bookmark:" and a security-scoped bookmark in base64: over a thousand
   characters for a short path, more for each folder deep and for a file provider's own data. The old 1900 could
   leave none made, only the bare path kept, and the folder unreadable from the next launch on) */
#define STORED_MAX 16384
static char sStored[STORED_MAX];
static int sFolderRead;
static int sLost;              /* a folder was picked, but its access is gone (iOS: its bookmark no longer resolves) */
/* a folder kept from before that isn't usable now, left out (nothing reads it; the link shows as not found):
   GONE not there, NOT_DIR a file where the folder was, UNLISTED a folder (or a phone's picked tree) that can't be
   listed (its access lost, moved or deleted) */
enum { FOLDER_OK, FOLDER_GONE, FOLDER_NOT_DIR, FOLDER_UNLISTED };
static int sMissing;
static char sMissingPath[1024]; /* (the folder as it was kept: shown as not found) */
static Track* sTracks;
static int sCount;
static Loop* sLoops;
static int sLoopCount;
static AreaLine sAreaLines[MAX_AREA_LINES];
static int sAreaCount;
static int sPacked;            /* NSP/XCI/NCA files seen (left unopened) */
static int sLeftSe;            /* the scan's: sound-effect streams (SE_ENV_STRM, SE_CS_STRM), left out */
static int sLeftOrig;          /* the original-sound set (BGM_O_, stream/BGM/O/), left out */
static int sLeftOther;         /* files of other kinds (or a format this build doesn't read), left out */
static int sLeftLong;          /* music files whose path (or document URI) is too long to keep, or too many */
static PortRemakeCheck sCheck;
static int sScanned;
static int sForced = -1; /* the jukebox's pick, for its carrier track */
static int sForcedBgm;
static int sBattleTrack = -1; /* the remake's file the last fight's music was (for its _Win), -1 none */

static void declare(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("remake_music", 0, 0, 2);
    }
}

/* ---- Files ---- */

static FILE* openUtf8(const char* path, const char* mode) {
#ifdef _WIN32
    wchar_t w[1024], m[8];
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1024) <= 0 || MultiByteToWideChar(CP_UTF8, 0, mode, -1, m, 8) <= 0) {
        return NULL;
    }
    return _wfopen(w, m);
#else
    return fopen(path, mode);
#endif
}

static FILE* openRead(const char* path) {
#ifdef __ANDROID__
    if (portRemakeIsTreePath(path)) { /* (the picked tree as a folder: below) */
        return portRemakeTreeOpen(path);
    }
    if (PORT_ANDROID_IS_CONTENT_URI(path)) {
        const int fd = portAndroidOpenFd(path);
        FILE* f = fd >= 0 ? fdopen(fd, "rb") : NULL;
        if (f == NULL && fd >= 0) {
            close(fd);
        }
        return f;
    }
#endif
    return openUtf8(path, "rb");
}

static void userFile(char* out, size_t size, const char* name) {
    snprintf(out, size, "%s/%s", portPracticeUserDir(), name);
}

/* "BGM_X.lopus" -> "BGM_X", and what kind of file the extension says (KIND_*) */
static int splitName(const char* file, char* base, size_t size) {
    static const struct {
        const char* ext;
        int kind;
    } kExt[] = {{".lopus", KIND_OPUS}, {".opus", KIND_OPUS}, {".bfstm", KIND_NX}, {".bcstm", KIND_NX}, {".bwav", KIND_NX},
                {".bars", KIND_BARS},  {".txtp", KIND_TXTP}, {".nsp", KIND_PACKED}, {".xci", KIND_PACKED},
                {".nca", KIND_PACKED}, {".nsz", KIND_PACKED}, {".xcz", KIND_PACKED}, {".wav", KIND_PLAIN},
                {".ogg", KIND_PLAIN},  {".flac", KIND_PLAIN}, {".mp3", KIND_PLAIN}};
    /* a converter's second extension, the original's kept in the name ("BGM_X_opus.opus.wav", "BGM_X.bfstm.ogg",
       vgmstream's "BGM_X_opus.lopus.txtp") */
    static const char* const kInner[] = {".lopus", ".opus", ".bfstm", ".bwav"};
    const char* dot = strrchr(file, '.');
    size_t len = dot != NULL ? (size_t)(dot - file) : strlen(file);
    int kind = KIND_NONE;
    size_t i;
    if (dot != NULL) {
        for (i = 0; i < sizeof(kExt) / sizeof(kExt[0]); i++) {
            if (strcasecmp(dot, kExt[i].ext) == 0) {
                kind = kExt[i].kind;
                break;
            }
        }
    }
    if (kind == KIND_PLAIN || kind == KIND_TXTP) {
        for (i = 0; i < sizeof(kInner) / sizeof(kInner[0]); i++) {
            const size_t n = strlen(kInner[i]);
            if (len > n && strncasecmp(file + len - n, kInner[i], n) == 0) {
                len -= n;
                break;
            }
        }
    }
    if (len == 0 || len >= size) {
        return KIND_NONE;
    }
    memcpy(base, file, len);
    base[len] = '\0';
    return kind;
}

/* a path's file name (with its extension) into out: after its last slash; an Android document URI's
   ("content://.../document/primary%3ASwitch%2Fromfs%2Fsound%2Fstream%2FBGM_X_opus.opus") after its encoded last
   slash, decoded. The remake's names (its sound archive's loops, stems, volumes) are looked up by it: the URI's
   own last slash is the one before its encoded path, so none of them were found on Android. */
static const char* leafName(const char* path, char* out, size_t size) {
    const char* slash = strrchr(path, '/');
    const char* back = strrchr(path, '\\');
    const char* p;
    size_t n = 0;
    if (size == 0) {
        return out;
    }
    if (back != NULL && (slash == NULL || back > slash)) {
        slash = back;
    }
    p = slash != NULL ? slash + 1 : path;
    if (strncmp(path, "content://", 10) == 0) {
        const char* q;
        for (q = p; *q != '\0'; q++) {
            if (q[0] == '%' && q[1] == '2' && (q[2] == 'F' || q[2] == 'f')) {
                p = q + 3;
            }
        }
        while (*p != '\0' && n + 1 < size) {
            if (p[0] == '%' && isxdigit((unsigned char)p[1]) && isxdigit((unsigned char)p[2])) {
                const char h[3] = {p[1], p[2], '\0'};
                out[n++] = (char)strtol(h, NULL, 16);
                p += 3;
            } else {
                out[n++] = *p++;
            }
        }
        out[n] = '\0';
        return out;
    }
    snprintf(out, size, "%s", p);
    return out;
}

/* ---- Loops: numbers in samples, or times (m:ss.s, s.s) at 48 kHz ---- */

static int readCount(const char** at, unsigned* out) {
    const char* p = *at;
    char* end;
    double v = 0.0;
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    if (*p < '0' || *p > '9') {
        return 0;
    }
    v = strtod(p, &end);
    if (*end == ':') {
        const double sec = strtod(end + 1, &end);
        *out = (unsigned)((v * 60.0 + sec) * 48000.0 + 0.5);
    } else if (memchr(p, '.', (size_t)(end - p)) != NULL) {
        *out = (unsigned)(v * 48000.0 + 0.5);
    } else {
        *out = (unsigned)strtoul(p, NULL, 10);
    }
    *at = end;
    return 1;
}

/* a .txtp (vgmstream's play list text, as rippers share loop points): its "#I start end" */
static void addTxtp(const char* path, const char* base) {
    char text[4096];
    FILE* f;
    size_t n;
    const char* at;
    Loop* l;
    if (sLoopCount >= MAX_LOOPS || (f = openRead(path)) == NULL) {
        return;
    }
    n = fread(text, 1, sizeof(text) - 1, f);
    fclose(f);
    text[n] = '\0';
    at = strstr(text, "#I");
    if (at == NULL) {
        at = strstr(text, "#i");
    }
    if (at == NULL) {
        return;
    }
    at += 2;
    l = &sLoops[sLoopCount];
    if (!readCount(&at, &l->start) || !readCount(&at, &l->end) || l->end <= l->start) {
        return;
    }
    {
        /* the file it plays, when it names one on its first line ("BGM_X_opus.lopus #I ..."): that name */
        char first[256];
        size_t len = strcspn(text, " \t\r\n#");
        if (len > 0 && len < sizeof(first)) {
            const char* slash;
            memcpy(first, text, len);
            first[len] = '\0';
            slash = strrchr(first, '/');
            if (splitName(slash != NULL ? slash + 1 : first, l->name, sizeof(l->name)) == KIND_NONE) {
                snprintf(l->name, sizeof(l->name), "%s", base);
            }
        } else {
            snprintf(l->name, sizeof(l->name), "%s", base);
        }
    }
    sLoopCount++;
}

/* ---- The folder ---- */

static Track* newTrack(const char* name, const char* path, int format) {
    Track* t;
    if (sCount >= MAX_TRACKS || strlen(path) >= sizeof(sTracks[0].path)) {
        sLeftLong++; /* (said by the scan's line, never dropped unsaid) */
        return NULL;
    }
    t = &sTracks[sCount++];
    memset(t, 0, sizeof(*t));
    snprintf(t->name, sizeof(t->name), "%s", name);
    snprintf(t->path, sizeof(t->path), "%s", path);
    leafName(path, t->leaf, sizeof(t->leaf));
    portRemakeTitleKey(t->name, t->key, sizeof(t->key));
    t->format = format;
    return t;
}

/* t's path as the players keep it (music_pc.c's slots and a save state's, 512 bytes): itself, or ALIAS and its
   file's name when it is longer (an Android document URI deep in a long-named folder) */
static void exportPath(const Track* t, char* out, size_t size) {
    if (strlen(t->path) < 500 && strlen(t->path) < size) {
        snprintf(out, size, "%s", t->path);
    } else {
        snprintf(out, size, "%s%s", ALIAS, t->leaf);
    }
}

/* a BFSTM or BWAV file's header (or a BARS sound's, from memory) */
static void checkNx(Track* t, const unsigned char* head, size_t have, size_t total) {
    NxAudioInfo info;
    char why[96];
    if (portNxAudioInspect(head, have, total, &info, why, sizeof(why)) && !info.prefetch) {
        t->playable = 1;
    } else {
        t->why = info.prefetch ? "only the first seconds of a stream kept in its own file"
                               : "not music Paper Cut can read";
    }
}

/* each sound of a BARS archive, one track each */
static void addBars(const char* name, const char* path) {
    FILE* f = openRead(path);
    unsigned char* data = NULL;
    long size;
    NxBarsEntry* list;
    int n, k;
    if (f == NULL) {
        return;
    }
    if (fseek(f, 0, SEEK_END) != 0 || (size = ftell(f)) < 0x10 || (unsigned long)size > MAX_BARS ||
        fseek(f, 0, SEEK_SET) != 0 || (data = malloc((size_t)size)) == NULL ||
        fread(data, 1, (size_t)size, f) != (size_t)size) {
        fclose(f);
        free(data);
        {
            Track* t = newTrack(name, path, KIND_NX);
            if (t != NULL) {
                t->why = "an archive too large or unreadable";
            }
        }
        return;
    }
    fclose(f);
    n = portNxBarsList(data, (size_t)size, NULL, 0);
    list = n > 0 ? calloc((size_t)n, sizeof(NxBarsEntry)) : NULL;
    if (n <= 0 || list == NULL) {
        Track* t = newTrack(name, path, KIND_NX);
        if (t != NULL) {
            t->why = n == 0 ? "an archive with no music in it" : "not an archive Paper Cut can read";
        }
        free(data);
        free(list);
        return;
    }
    portNxBarsList(data, (size_t)size, list, n);
    for (k = 0; k < n; k++) {
        char id[PATH_MAX_LEN + 64];
        Track* t;
        snprintf(id, sizeof(id), "%s%c%s", path, ID_SEP, list[k].name);
        t = newTrack(list[k].name, id, KIND_NX);
        if (t == NULL) {
            break;
        }
        t->offset = list[k].offset;
        t->size = list[k].size;
        checkNx(t, data + list[k].offset, list[k].size, list[k].size);
    }
    free(list);
    free(data);
}

/* a WAV, OGG, FLAC or MP3 file's first bytes (its extension's kind), and this build reads that format */
static int plainCheck(const char* name, FILE* f, const char** why) {
    unsigned char h[12];
    const char* dot = strrchr(name, '.');
    const int formats = portMusicFormats(); /* (OGG 1, MP3 2, FLAC 4; WAV always) */
    const size_t n = fread(h, 1, sizeof(h), f);
    if (dot == NULL) {
        return 0;
    }
    if (strcasecmp(dot, ".wav") == 0) {
        if (n == 12 && memcmp(h, "RIFF", 4) == 0 && memcmp(h + 8, "WAVE", 4) == 0) {
            return 1;
        }
    } else if (strcasecmp(dot, ".ogg") == 0) {
        if (!(formats & 1)) {
            *why = "an OGG file, which this build doesn't read";
            return 0;
        }
        if (n >= 4 && memcmp(h, "OggS", 4) == 0) {
            return 1;
        }
    } else if (strcasecmp(dot, ".mp3") == 0) {
        if (!(formats & 2)) {
            *why = "an MP3 file, which this build doesn't read";
            return 0;
        }
        if (n >= 3 && (memcmp(h, "ID3", 3) == 0 || (h[0] == 0xFF && (h[1] & 0xE0) == 0xE0))) {
            return 1;
        }
    } else if (strcasecmp(dot, ".flac") == 0) {
        if (!(formats & 4)) {
            *why = "a FLAC file, which this build doesn't read";
            return 0;
        }
        if (n >= 4 && memcmp(h, "fLaC", 4) == 0) {
            return 1;
        }
    }
    *why = "not a WAV, OGG, FLAC or MP3 file this reads";
    return 0;
}

/* the scan's files so far, and all of them when a listing gives the count first (the link's stage: link_wait.h) */
static int sWalked, sWalkTotal;

static void addFile(const char* name, const char* path) {
    char base[96];
    const int kind = splitName(name, base, sizeof(base));
    Track* t;
    portLinkProgress(++sWalked, sWalkTotal);
    switch (kind) {
    case KIND_TXTP:
        addTxtp(path, base);
        return;
    case KIND_PACKED:
        sPacked++; /* (never opened: Paper Cut reads only music already extracted) */
        return;
    case KIND_BARS:
        addBars(base, path);
        return;
    case KIND_OPUS:
    case KIND_PLAIN:
        /* (the remake's original-sound set, its remakes of the GameCube's own tracks for its sound-source mode: under
           stream/BGM/O/<set>/, named BGM_O_<set>_<name>; and its sound-effect streams: not its music) */
        if (strncasecmp(base, "BGM_O_", 6) == 0 || strstr(path, "/BGM/O/") != NULL ||
            strstr(path, "%2FBGM%2FO%2F") != NULL) {
            sLeftOrig++;
            return;
        }
        if (strncasecmp(base, "SE_", 3) == 0) {
            sLeftSe++;
            return;
        }
        break;
    case KIND_NX:
        break;
    default:
        sLeftOther++;
        return;
    }
    t = newTrack(base, path, kind);
    if (t != NULL) {
        FILE* f = openRead(path);
        if (f == NULL) {
            t->why = "it can't be opened";
            return;
        }
        if (kind == KIND_PLAIN) {
            t->playable = plainCheck(name, f, &t->why);
        } else if (kind == KIND_OPUS) {
            t->playable = portNxOpusCheck(f);
            if (!t->playable) {
                unsigned char h[4];
                t->why = fseek(f, 0, SEEK_SET) == 0 && fread(h, 1, 4, f) == 4 && memcmp(h, "OggS", 4) == 0
                             ? "an Ogg Opus file (a converter's), which this doesn't read: OGG Vorbis, FLAC, MP3 or WAV do"
                             : "not the remake's Opus format";
            }
        } else {
            unsigned char head[HEAD_BYTES];
            long total;
            size_t have;
            fseek(f, 0, SEEK_END);
            total = ftell(f);
            fseek(f, 0, SEEK_SET);
            have = fread(head, 1, sizeof(head), f);
            checkNx(t, head, have, total > 0 ? (size_t)total : have);
        }
        fclose(f);
    }
}

/* the folder's files, DEPTH folders deep; 0 if the folder itself can't be read */
static int walk(const char* dir, int depth) {
#ifdef _WIN32
    wchar_t w[1100];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    char pattern[1100];
    snprintf(pattern, sizeof(pattern), "%s/*", dir);
    if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 1100) <= 0) {
        return 0;
    }
    h = FindFirstFileW(w, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        char name[260], path[1400];
        if (fd.cFileName[0] == L'.' ||
            WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof(name), NULL, NULL) <= 0) {
            continue;
        }
        snprintf(path, sizeof(path), "%s/%s", dir, name);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (depth < DEPTH && !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                walk(path, depth + 1);
            }
        } else {
            addFile(name, path);
        }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return 1;
#else
    DIR* d = opendir(dir);
    struct dirent* e;
    if (d == NULL) {
        return 0;
    }
    while ((e = readdir(d)) != NULL) {
        char path[1400];
        struct stat st;
        if (e->d_name[0] == '.') {
            continue;
        }
        snprintf(path, sizeof(path), "%s/%s", dir, e->d_name);
        if (lstat(path, &st) != 0) {
            continue;
        }
        if (S_ISDIR(st.st_mode)) {
            if (depth < DEPTH) {
                walk(path, depth + 1);
            }
        } else if (S_ISREG(st.st_mode)) {
            addFile(e->d_name, path);
        }
    }
    closedir(d);
    return 1;
#endif
}

#ifdef __ANDROID__
/* A picked tree's listing ("name\tdocument URI\tpath under the tree" a line: port/android_pc.h), kept: listing a
   whole romfs through the content resolver takes seconds, and every file the remake's readers look for
   (portRemakeFolderFile) asked for it again. Listed again by a rescan or another folder. Any thread. */
static pthread_mutex_t sTreeLock = PTHREAD_MUTEX_INITIALIZER;
static char* sTreeList;
static char sTreeFor[1024];
static int sTreeFresh; /* listed since the last scan (the folder's check at start, Add a game's look): the scan takes it */

/* the same listing as a folder (portRemakeTreeStat and the rest, below): each file's path under the tree, sorted
   by its lower-case path; made from the listing once, dropped with it */
typedef struct {
    char* key; /* the path in lower case (the remake's readers and the tree may differ in case) */
    char* rel; /* the path as listed */
    char* uri; /* its document URI */
} TreeFile;
static TreeFile* sIdx;
static size_t sIdxN;
static int sIdxMade;

static void idxFree(void) {
    size_t i;
    for (i = 0; i < sIdxN; i++) {
        free(sIdx[i].key);
    }
    free(sIdx);
    sIdx = NULL;
    sIdxN = 0;
    sIdxMade = 0;
}

static void treeForget(void) {
    pthread_mutex_lock(&sTreeLock);
    free(sTreeList);
    sTreeList = NULL;
    sTreeFor[0] = '\0';
    idxFree();
    pthread_mutex_unlock(&sTreeLock);
}

/* a copy of tree's listing (free it), or NULL when it can't be listed */
static char* treeCopy(const char* tree) {
    char* copy = NULL;
    pthread_mutex_lock(&sTreeLock);
    if (sTreeList == NULL || strcmp(sTreeFor, tree) != 0) {
        free(sTreeList);
        idxFree();
        sTreeList = portAndroidListTree(tree);
        snprintf(sTreeFor, sizeof(sTreeFor), "%s", tree);
        sTreeFresh = sTreeList != NULL;
    }
    if (sTreeList != NULL) {
        copy = strdup(sTreeList);
    }
    pthread_mutex_unlock(&sTreeLock);
    return copy;
}

/* one line of a listing split in place: its name, document URI and path under the tree (the name when the line
   has no third column) */
static int treeLine(char* line, const char** name, const char** uri, const char** rel) {
    char* tab = strchr(line, '\t');
    char* tab2;
    if (tab == NULL) {
        return 0;
    }
    *tab = '\0';
    tab2 = strchr(tab + 1, '\t');
    if (tab2 != NULL) {
        *tab2 = '\0';
    }
    *name = line;
    *uri = tab + 1;
    *rel = tab2 != NULL ? tab2 + 1 : line;
    return 1;
}

static int walkTree(const char* tree) {
    char* list;
    char* line;
    int fresh;
    pthread_mutex_lock(&sTreeLock);
    fresh = sTreeFresh && sTreeList != NULL && strcmp(sTreeFor, tree) == 0;
    sTreeFresh = 0;
    pthread_mutex_unlock(&sTreeLock);
    if (!fresh) {
        treeForget(); /* (a rescan: files added since are listed; one listed just before, at start or by Add a
                         game, is taken as it is: a romfs listed twice took twice as long) */
    }
    list = treeCopy(tree);
    sTreeFresh = 0;
    if (list == NULL) {
        return 0;
    }
    for (line = list, sWalkTotal = 0; *line != '\0'; line++) {
        sWalkTotal += *line == '\n';
    }
    for (line = list; *line != '\0';) {
        char* nl = strchr(line, '\n');
        const char *name, *uri, *rel;
        if (nl != NULL) {
            *nl = '\0';
        }
        if (treeLine(line, &name, &uri, &rel)) {
            addFile(name, uri);
        }
        if (nl == NULL) {
            break;
        }
        line = nl + 1;
    }
    free(list);
    return 1;
}
#endif

/* FOLDER_* for a folder kept from before: there, a folder, and listed */
static int folderState(const char* folder) {
#ifdef __ANDROID__
    if (PORT_ANDROID_IS_CONTENT_URI(folder)) {
        /* (a picked tree: its listing, kept for the readers after; NULL when the tree is gone or its grant lost) */
        char* list = treeCopy(folder);
        if (list == NULL) {
            return FOLDER_UNLISTED;
        }
        free(list);
        return FOLDER_OK;
    }
#endif
    switch (portPathKind(folder)) {
    case 0:
        return FOLDER_GONE;
    case 1:
        return FOLDER_NOT_DIR;
    default:
        break;
    }
#ifdef _WIN32
    {
        wchar_t w[1100];
        WIN32_FIND_DATAW fd;
        HANDLE h;
        char pattern[1100];
        snprintf(pattern, sizeof(pattern), "%s/*", folder);
        if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 1100) <= 0) {
            return FOLDER_UNLISTED;
        }
        h = FindFirstFileW(w, &fd);
        if (h == INVALID_HANDLE_VALUE) {
            return FOLDER_UNLISTED;
        }
        FindClose(h);
    }
#else
    {
        DIR* d = opendir(folder);
        if (d == NULL) {
            return FOLDER_UNLISTED;
        }
        closedir(d);
    }
#endif
    return FOLDER_OK;
}

static void readFolder(void) {
    char file[1100];
    FILE* f;
    if (sFolderRead) {
        return;
    }
    sFolderRead = 1;
    sLost = 0;
    sMissing = FOLDER_OK;
    sMissingPath[0] = '\0';
    sFolder[0] = sStored[0] = '\0';
    userFile(file, sizeof(file), "remake_music_folder.txt");
    f = openUtf8(file, "rb");
    if (f != NULL) {
        const size_t n = fread(sStored, 1, sizeof(sStored) - 1, f);
        fclose(f);
        sStored[n] = '\0';
        sStored[strcspn(sStored, "\r\n")] = '\0';
    }
    if (getenv("TTYD_REMAKE_MUSIC_DIR") != NULL && getenv("TTYD_REMAKE_MUSIC_DIR")[0] != '\0') {
        /* tests (a review clip of the tester's own remake music, testpass.py's {remakedir}): this folder, as if
           picked, for this run only (nothing stored) */
        snprintf(sStored, sizeof(sStored), "%s", getenv("TTYD_REMAKE_MUSIC_DIR"));
    }
#ifdef REMAKE_IOS
    if (strncmp(sStored, "bookmark:", 9) == 0) {
        const int got = portIosFolderResolve(sStored + 9, sFolder, sizeof(sFolder));
        if (!got) {
            sFolder[0] = '\0';
            sLost = 1; /* (the check says so: "That folder can't be read. Pick it again.") */
            printf("[remake] the music folder's access was lost: pick it again\n");
        } else if (got == 2) {
            /* iOS says the bookmark is stale (the folder moved, or the app was updated): made again now, while
               its access is on, so the next launch still finds it */
            static char mark[STORED_MAX];
            if (portIosFolderBookmark(sFolder, mark, sizeof(mark) - 10)) {
                snprintf(sStored, sizeof(sStored), "bookmark:%s", mark);
                portFileWriteAll(file, sStored, strlen(sStored));
                printf("[remake] the music folder's bookmark was made again\n");
            }
        }
        portLogFlushSoon();
        return;
    }
#endif
    snprintf(sFolder, sizeof(sFolder), "%s", sStored);
#ifdef REMAKE_IOS
    {
        /* a bare path kept (no bookmark made) to a folder in the app's own container (Files: On My iPhone, Paper
           Cut): iOS may move the container on an update, /var/mobile/Containers/Data/Application/<id>/..., so the
           same place under this launch's container */
        struct stat st;
        const char* at = strstr(sFolder, "/Data/Application/");
        const char* docs = portIosDocumentsDir();
        const char* mine = docs != NULL ? strstr(docs, "/Data/Application/") : NULL;
        if (at != NULL && mine != NULL && stat(sFolder, &st) != 0) {
            const char* rest = strchr(at + 18, '/');      /* (after the container's id) */
            const char* home = strchr(mine + 18, '/');
            if (rest != NULL && home != NULL) {
                char moved[1024];
                snprintf(moved, sizeof(moved), "%.*s%s", (int)(home - docs), docs, rest);
                if (stat(moved, &st) == 0 && S_ISDIR(st.st_mode)) {
                    printf("[remake] the music folder moved with the app's container: %s\n", moved);
                    snprintf(sFolder, sizeof(sFolder), "%s", moved);
                }
            }
        }
    }
#endif
    if (sFolder[0] != '\0') {
        /* the folder kept from before, as it is now (a Discord report, 0.6.0 on Android: a folder linked, its files
           moved away afterwards, and every start closed): one that can't be used is left out, never read, and the
           link says it isn't found, with Pick again and Unlink */
        sMissing = folderState(sFolder);
        if (sMissing != FOLDER_OK) {
            static const char* const kWhy[] = {"", "isn't there", "is a file, not a folder", "can't be listed"};
            snprintf(sMissingPath, sizeof(sMissingPath), "%s", sFolder);
            printf("[remake] the linked folder %s: %s; left out, shown as not found\n", kWhy[sMissing], sFolder);
            portLogFlushSoon();
            sFolder[0] = '\0';
            return;
        }
    }
    if (sFolder[0] == '\0') {
        /* none picked: <user>/remake_music when it is there (a folder of the player's own making) */
        char dflt[1100];
        userFile(dflt, sizeof(dflt), "remake_music");
#ifdef _WIN32
        {
            wchar_t w[1100];
            const DWORD a = MultiByteToWideChar(CP_UTF8, 0, dflt, -1, w, 1100) > 0 ? GetFileAttributesW(w)
                                                                                 : INVALID_FILE_ATTRIBUTES;
            if (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY)) {
                snprintf(sFolder, sizeof(sFolder), "%s", dflt);
            }
        }
#else
        {
            struct stat st;
            if (stat(dflt, &st) == 0 && S_ISDIR(st.st_mode)) {
                snprintf(sFolder, sizeof(sFolder), "%s", dflt);
            }
        }
#endif
    }
}

/* (a path without /private in front, and its part after the app container's id: NULL when it has none) */
static const char* afterContainer(const char* p) {
    const char* at = strstr(p, "/Data/Application/");
    return at != NULL ? strchr(at + 18, '/') : NULL;
}

int portRemakeSameFolder(const char* before, const char* now) {
    const char* a;
    const char* b;
    if (before == NULL || now == NULL || now[0] == '\0') {
        return 0;
    }
    if (strcmp(before, now) == 0) {
        return 1;
    }
    a = strncmp(before, "/private/", 9) == 0 ? before + 8 : before;
    b = strncmp(now, "/private/", 9) == 0 ? now + 8 : now;
    if (strcmp(a, b) == 0) {
        return 1;
    }
    {
        const char* ra = afterContainer(a);
        const char* rb = afterContainer(b);
        const char* ca = strstr(a, "/Data/Application/");
        const char* cb = strstr(b, "/Data/Application/");
        return ra != NULL && rb != NULL && ca - a == cb - b && strncmp(a, b, (size_t)(ca - a)) == 0 &&
               strcmp(ra, rb) == 0;
    }
}

const char* portRemakeFolderNotFound(void) {
    readFolder();
    return sMissing != FOLDER_OK ? sMissingPath : "";
}

const char* portRemakeMusicFolder(void) {
    readFolder();
    return sFolder;
}

/* ---- Matching to the game's tracks ---- */

static int bgmNamed(const char* name) {
    int i;
    for (i = 1; i < portBgmCount(); i++) {
        const char* n = portBgmName(i);
        if (n[0] != '\0' && strcasecmp(n, name) == 0) {
            return i;
        }
    }
    return 0;
}

/* a name as both games' could be compared: upper case, without "BGM_" in front or "_OPUS" behind, "BTL" as
   "BATTLE" */
static void normalize(const char* in, char* out, size_t size) {
    char tmp[96];
    size_t n = 0, i;
    const char* p = in;
    if (strncasecmp(p, "BGM_", 4) == 0) {
        p += 4;
    }
    for (; *p != '\0' && n + 1 < sizeof(tmp); p++) {
        tmp[n++] = (char)(*p >= 'a' && *p <= 'z' ? *p - 32 : *p == '-' ? '_' : *p);
    }
    tmp[n] = '\0';
    if (n > 5 && strcmp(tmp + n - 5, "_OPUS") == 0) {
        tmp[n - 5] = '\0';
    }
    out[0] = '\0';
    for (i = 0; tmp[i] != '\0';) {
        const size_t used = strlen(out);
        if (strncmp(tmp + i, "BTL", 3) == 0 && (tmp[i + 3] == '_' || tmp[i + 3] == '\0') &&
            (i == 0 || tmp[i - 1] == '_')) {
            snprintf(out + used, size - used, "BATTLE");
            i += 3;
        } else {
            if (used + 1 < size) {
                out[used] = tmp[i];
                out[used + 1] = '\0';
            }
            i++;
        }
    }
}

static int matchByName(const char* file) {
    char want[96], have[96];
    int i;
    normalize(file, want, sizeof(want));
    for (i = 1; i < portBgmCount(); i++) {
        const char* n = portBgmName(i);
        if (n[0] == '\0') {
            continue;
        }
        normalize(n, have, sizeof(have));
        if (strcmp(want, have) == 0) {
            return i;
        }
    }
    return 0;
}

static int trackIndexNamed(const char* name) {
    int i;
    for (i = 0; i < sCount; i++) {
        if (strcasecmp(sTracks[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* the playable track named as map entry e says (the remake's file name, or its title: remake_tracks.h), or NULL */
static const Track* trackForEntry(const PortRemakeTrack* e) {
    int i;
    if (e == NULL) {
        return NULL;
    }
    for (i = 0; i < sCount; i++) {
        if (sTracks[i].playable && portRemakeNameIs(e, sTracks[i].name)) {
            return &sTracks[i];
        }
    }
    return NULL;
}

/* remake_tracks.txt: "BGM_STG1_NOK1 = <file name> [loop start] [loop end]" ("#" comments); "BGM_X@hei,tik = ..."
   for those areas only */
static int readMap(void) {
    char file[1100], line[512];
    FILE* f;
    userFile(file, sizeof(file), "remake_tracks.txt");
    f = openUtf8(file, "r");
    if (f == NULL) {
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char gc[64], name[128], areas[64] = "";
        const char* at;
        char* eq;
        char* amp;
        int bgm, k;
        Track* t;
        line[strcspn(line, "#\r\n")] = '\0';
        eq = strchr(line, '=');
        if (eq == NULL || sscanf(line, " %63[^= \t]", gc) != 1 || sscanf(eq + 1, " %127s", name) != 1) {
            continue;
        }
        amp = strchr(gc, '@');
        if (amp != NULL) {
            *amp = '\0';
            snprintf(areas, sizeof(areas), "%s", amp + 1);
        }
        bgm = bgmNamed(gc);
        {
            char base[128];
            if (splitName(name, base, sizeof(base)) == KIND_NONE || base[0] == '\0') {
                snprintf(base, sizeof(base), "%s", name);
            }
            k = trackIndexNamed(base);
        }
        if (bgm <= 0 || k < 0) {
            continue;
        }
        t = &sTracks[k];
        t->byMap = 1;
        if (areas[0] != '\0') {
            if (sAreaCount < MAX_AREA_LINES) {
                AreaLine* a = &sAreaLines[sAreaCount++];
                a->bgm = bgm;
                a->track = k;
                snprintf(a->areas, sizeof(a->areas), "%s", areas);
            }
        } else {
            t->bgm = bgm;
        }
        at = strstr(eq + 1, name) + strlen(name);
        if (readCount(&at, &t->loopStart) && readCount(&at, &t->loopEnd) && t->loopEnd > t->loopStart) {
            /* (both) */
        } else {
            t->loopStart = t->loopEnd = 0;
        }
    }
    fclose(f);
    return 1;
}

/* remake_tracks.txt written the first time music is found: every track with what matched it, to change */
static void writeMap(void) {
    char file[1100];
    FILE* f;
    int i, k;
    userFile(file, sizeof(file), "remake_tracks.txt");
    f = portFileWriteOpen(file, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: which of the remake's music files plays for each of the game's tracks\n"
               "# (Settings > Audio > Soundtrack: The remake's; docs/REMAKE_MUSIC.md).\n"
               "# A line: BGM_STG1_NOK1 = <the file's name> [loop start] [loop end]\n"
               "# Only in some areas (a room name's first three letters) or rooms (its whole name):\n"
               "# BGM_ZAKO_BATTLE1@hei,tik,las_09 = <file>\n"
               "# (loop points in samples at 48 kHz, or as m:ss.s; without them the file's own loop, else\n"
               "# a .txtp of the same name beside it, else the whole file). Lines starting # are left out:\n"
               "# remove the # to use one. Files named as the remake names them (its sound/stream files) or\n"
               "# after its track titles (as the remake's files give them) play where Paper Cut's own map puts them\n"
               "# without a line here. Delete this file to have it written again.\n\n");
    for (i = 1; i < portBgmCount(); i++) {
        const char* n = portBgmName(i);
        const char* found = NULL;
        if (n[0] == '\0') {
            continue;
        }
        for (k = 0; k < sCount; k++) {
            if (sTracks[k].bgm == i && sTracks[k].playable) {
                found = sTracks[k].name;
                break;
            }
        }
        if (found != NULL) {
            fprintf(f, "%s = %s\n", n, found);
        } else {
            fprintf(f, "# %s = \n", n);
        }
    }
    fprintf(f, "\n# Matched by Paper Cut's map (a line above wins over these):\n");
    for (k = 0; k < portRemakeTrackCount(); k++) {
        const PortRemakeTrack* r = portRemakeTrackAt(k);
        const Track* t = r->bgm != NULL ? trackForEntry(r) : NULL;
        if (t != NULL) {
            fprintf(f, "#   %s%s%s = %s\n", r->bgm, r->areas != NULL ? "@" : "", r->areas != NULL ? r->areas : "",
                    t->name);
        }
    }
    fprintf(f, "\n# The remake's files no track has yet:\n");
    for (k = 0; k < sCount; k++) {
        if (sTracks[k].bgm == 0 && sTracks[k].titleBgm == 0 && sTracks[k].playable) {
            fprintf(f, "#   %s\n", sTracks[k].name);
        }
    }
    portFileWriteClose(f, file);
}

static void applyLoops(void) {
    int i, k;
    for (i = 0; i < sLoopCount; i++) {
        for (k = 0; k < sCount; k++) {
            if (sTracks[k].loopEnd == 0 && strcasecmp(sTracks[k].name, sLoops[i].name) == 0) {
                sTracks[k].loopStart = sLoops[i].start;
                sTracks[k].loopEnd = sLoops[i].end;
            }
        }
    }
}

/* a BARS sound kept whole in its own file too: the file's plays, the archive's is left out */
static void dropDuplicates(void) {
    int i, k;
    for (i = 0; i < sCount; i++) {
        if (sTracks[i].offset == 0 || !sTracks[i].playable) {
            continue;
        }
        for (k = 0; k < sCount; k++) {
            if (k != i && sTracks[k].offset == 0 && sTracks[k].playable &&
                strcasecmp(sTracks[k].name, sTracks[i].name) == 0) {
                sTracks[i].playable = 0;
                sTracks[i].why = "also in its own file, which plays";
                break;
            }
        }
    }
}

static const Track* trackFor(int id) {
    int k;
    for (k = 0; k < sCount; k++) {
        if (sTracks[k].bgm == id && sTracks[k].playable) {
            return &sTracks[k];
        }
    }
    return NULL;
}

/* ---- The game's tracks that are one stream (port/include/port/gameplus.h portBgmStream) ---- */

/* 1 if game track i's stream is on the disc. A few of the table's names have no stream on any release's disc: they
   play nothing (the game names most of them nowhere, either), so they are no music the remake's could stand for and
   aren't counted. If no stream at all can be found (no disc read yet), every track with a stream counts. */
static signed char sOnDisc[0x200];
static int sOnDiscRead;

static void readOnDisc(void) {
    int i, any = 0;
    const int n = portBgmCount() < (int)sizeof(sOnDisc) ? portBgmCount() : (int)sizeof(sOnDisc);
    if (sOnDiscRead) {
        return;
    }
    sOnDiscRead = 1;
    for (i = 0; i < n; i++) {
        const char* s = portBgmStream(i);
        char path[160];
        DVDFileInfo info;
        sOnDisc[i] = 0;
        if (s[0] == '\0') {
            continue;
        }
        snprintf(path, sizeof(path), "/%s.stm", s);
        if (DVDConvertPathToEntrynum(path) != -1 && DVDOpen(path, &info)) {
            DVDClose(&info);
            sOnDisc[i] = 1;
            any = 1;
        }
    }
    for (i = 0; !any && i < n; i++) {
        sOnDisc[i] = portBgmStream(i)[0] != '\0';
    }
    if (!any) {
        sOnDiscRead = 0; /* (asked again on the next scan: the disc may be read by then) */
    }
}

static int bgmIsMusic(int i) {
    readOnDisc();
    return i > 0 && i < (int)sizeof(sOnDisc) && sOnDisc[i] && portBgmName(i)[0] != '\0';
}

static const Track* pick(int id, const char* map);

/* game track id has no remake track of its own: another name of the game's for the same stream that has one (a
   place's BGM_M_ copy plays the place's, a jingle two moments share...), the plain names first; NULL none */
static const Track* pickTwin(int id, const char* map) {
    const char* s = portBgmStream(id);
    int pass, k;
    if (s[0] == '\0') {
        return NULL;
    }
    for (pass = 0; pass < 2; pass++) {
        for (k = 1; k < portBgmCount(); k++) {
            const Track* t;
            if (k == id || (strncmp(portBgmName(k), "BGM_M_", 6) == 0) != pass || strcmp(portBgmStream(k), s) != 0) {
                continue;
            }
            if ((t = pick(k, map)) != NULL) {
                return t;
            }
        }
    }
    return NULL;
}

/* 1 if game track i has a remake track of its own somewhere (any area) */
static int bgmHasOwn(int i) {
    const char* n = portBgmName(i);
    int k;
    if (trackFor(i) != NULL) {
        return 1;
    }
    for (k = 0; k < sAreaCount; k++) {
        if (sAreaLines[k].bgm == i && sTracks[sAreaLines[k].track].playable) {
            return 1;
        }
    }
    for (k = 0; k < portRemakeTrackCount(); k++) {
        const PortRemakeTrack* r = portRemakeTrackAt(k);
        if (r->bgm != NULL && strcmp(r->bgm, n) == 0 && trackForEntry(r) != NULL) {
            return 1;
        }
    }
    return 0;
}

/* 1 if game track i plays a remake track somewhere: its own, or its stream's other name's (pickTwin) */
static int bgmHasAny(int i) {
    const char* s = portBgmStream(i);
    int k;
    if (bgmHasOwn(i)) {
        return 1;
    }
    for (k = 1; s[0] != '\0' && k < portBgmCount(); k++) {
        if (k != i && strcmp(portBgmStream(k), s) == 0 && bgmHasOwn(k)) {
            return 1;
        }
    }
    return 0;
}

/* the track map's titles (port/remake_tracks.h's source), from the player's own remake files: the Sound Gallery's
 * table (the UI data file: s_UIGallerySoundData, 0x38 a record: +8 the title's label in gallery.msbt, +0x20 "SG_" and
 * the track's file name) and the label's English text. Read on the first ask after each (re)scan */
static RtElf* sGallery;
static const RtSym* sGallerySym;
static int sGalleryTried;

static const char* galleryTitle(const char* file) {
    static char out[256];
    uint64_t n, i;
    if (file == NULL || file[0] == '\0') {
        return NULL;
    }
    if (!sGalleryTried) {
        sGalleryTried = 1;
        sGallery = rtElfLoad("data/data_ui.elf.zst");
        sGallerySym = sGallery != NULL ? rtElfSymSuffix(sGallery, "20s_UIGallerySoundDataE") : NULL;
        if (sGallerySym != NULL && !rtElfCheckTable("data/data_ui.elf.zst", sGallerySym, 0x38, -1)) {
            sGallerySym = NULL;
        }
    }
    if (sGallerySym == NULL) {
        return NULL;
    }
    n = sGallerySym->size / 0x38;
    for (i = 0; i < n; i++) {
        const char* snd = rtElfStr(sGallery, sGallerySym, i * 0x38 + 0x20);
        const char* label = rtElfStr(sGallery, sGallerySym, i * 0x38 + 8);
        if (snd == NULL || label == NULL || strncmp(snd, "SG_", 3) != 0 || !rtNameEq(file, snd + 3)) {
            continue;
        }
        if (portRemakeTextGet(PORT_REMAKE_LANG_EN, "gallery", label, PORT_REMAKE_TAGS_DROP, out, sizeof(out)) > 0) {
            return out;
        }
    }
    return NULL;
}

static void galleryForget(void) {
    if (sGallery != NULL) {
        rtElfFree(sGallery);
    }
    sGallery = NULL;
    sGallerySym = NULL;
    sGalleryTried = 0;
    portRemakeTrackSetNameOf(rtNameOf);          /* (the map's keys: port/remake_names.h) */
    portRemakeTrackSetTitleSource(galleryTitle); /* (the titles are read again, from this folder) */
}

static const char* shownName(const char* name, char out[20]); /* (below: a file's name as the logs give it) */

/* 1 if t is a part the remake plays with another file of the folder ("BGM_X_Intro_opus", _Think, _Win: with BGM_X) */
static int partOfAnother(const Track* t) {
    static const char* const kTails[] = {"_Intro_Mario", "_Intro_Enemy", "_Intro_NotJP", "_Intro_JP",
                                         "_Intro",       "_Think",       "_Win",       "_SG"};
    /* (_SG: the title's looping half, "BGM_SYS_..._Intro_JP_SG" after its intro) */
    char b[96], want[96], have[96];
    size_t n, k;
    int i;
    snprintf(b, sizeof(b), "%s", t->name);
    n = strlen(b);
    if (n > 5 && strcasecmp(b + n - 5, "_opus") == 0) {
        b[n -= 5] = '\0';
    }
    for (k = 0; k < sizeof(kTails) / sizeof(kTails[0]); k++) {
        const size_t tl = strlen(kTails[k]);
        if (n <= tl || strcasecmp(b + n - tl, kTails[k]) != 0) {
            continue;
        }
        b[n - tl] = '\0';
        portRemakeFileKey(b, want, sizeof(want));
        for (i = 0; i < sCount; i++) {
            if (&sTracks[i] != t && sTracks[i].playable) {
                portRemakeFileKey(sTracks[i].name, have, sizeof(have));
                if (strcmp(have, want) == 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return 0;
}

/* the scan's one line: what every file found came to, and why the rest play nothing */
static void scanSummary(void) {
    int plays = 0, parts = 0, own = 0, unnamed = 0, bad = 0, i, k;
    for (i = 0; i < sCount; i++) {
        const Track* t = &sTracks[i];
        int used = t->playable && (t->bgm > 0 || t->titleBgm > 0);
        for (k = 0; !used && k < sAreaCount; k++) {
            used = sAreaLines[k].track == i && t->playable;
        }
        if (!t->playable) {
            bad++;
        } else if (used) {
            plays++;
        } else if (partOfAnother(t)) {
            parts++;
        } else if (portRemakeTrackTitled(t->name) != NULL) {
            own++; /* (a row with no track of the game's: the remake's own, for the jukebox) */
        } else {
            unnamed++;
        }
    }
    printf("[remake] scan: %d music files: %d play for the game's tracks, %d are parts played with them (intro, "
           "battle menu layer, win), %d are the remake's own with no place in this game (the jukebox has them), %d "
           "have names nothing matches (remake_tracks.txt can place them), %d can't be read (the list below says "
           "why); left out: %d sound effects, %d of the original-sound set (BGM_O_: the GameCube's music, which the "
           "game plays already), %d other files, %d packed game files, %d paths too long; %d .txtp loops\n",
           sCount, plays, parts, own, unnamed, bad, sLeftSe, sLeftOrig, sLeftOther, sPacked, sLeftLong, sLoopCount);
}

int portRemakeMusicRescan(void) {
    int readable = 0, i, haveMap;
    declare();
    readFolder();
    galleryForget();
    sScanned = 1;
    sWalked = sWalkTotal = 0;
    sCount = sLoopCount = sAreaCount = sPacked = 0;
    sLeftSe = sLeftOrig = sLeftOther = sLeftLong = 0;
    sForced = -1;
    sBattleTrack = -1;
    memset(&sCheck, 0, sizeof(sCheck));
    if (sTracks == NULL) {
        sTracks = calloc(MAX_TRACKS, sizeof(Track));
        sLoops = calloc(MAX_LOOPS, sizeof(Loop));
        if (sTracks == NULL || sLoops == NULL) {
            free(sTracks);
            free(sLoops);
            sTracks = NULL;
            sLoops = NULL;
            sCheck.state = PORT_REMAKE_UNREADABLE;
            return sCheck.state;
        }
    }
    if (sFolder[0] == '\0' && sMissing != FOLDER_OK) {
        sFolderRead = 0; /* (looked at again: a drive plugged in since, a folder put back) */
        readFolder();
    }
    if (sFolder[0] == '\0') {
        sCheck.state = sLost || sMissing != FOLDER_OK ? PORT_REMAKE_UNREADABLE : PORT_REMAKE_NO_FOLDER;
        if (sMissing != FOLDER_OK) {
            printf("[remake] folder: %s can't be read\n", sMissingPath);
            portLogFlushSoon();
        }
        return sCheck.state;
    }
    if (!rtRemakeSoundReadable()) {
        /* (another release's files: none of them read; the game's music plays) */
        sCheck.state = PORT_REMAKE_UNSUPPORTED;
        printf("[remake] folder: %s\n", rtRemakeVersionMessage());
        portLogFlushSoon();
        return sCheck.state;
    }
#ifdef __ANDROID__
    readable = PORT_ANDROID_IS_CONTENT_URI(sFolder) ? walkTree(sFolder) : walk(sFolder, 1);
#else
    readable = walk(sFolder, 1);
#endif
    if (!readable) {
        sCheck.state = PORT_REMAKE_UNREADABLE;
        printf("[remake] folder: %s can't be read\n", sFolder);
        portLogFlushSoon();
        return sCheck.state;
    }
    dropDuplicates();
    haveMap = readMap();
    for (i = 0; i < sCount; i++) {
        Track* t = &sTracks[i];
        sCheck.files++;
        sCheck.playable += t->playable;
        if (t->playable && t->bgm == 0 && !t->byMap) {
            t->bgm = matchByName(t->name);
        }
        if (t->playable) {
            const PortRemakeTrack* r = portRemakeTrackTitled(t->name);
            t->titleBgm = r != NULL && r->bgm != NULL ? bgmNamed(r->bgm) : 0;
        }
    }
    applyLoops();
    sOnDiscRead = 0; /* (the disc's streams looked up again with each scan) */
    for (i = 1; i < portBgmCount(); i++) {
        if (bgmIsMusic(i)) {
            sCheck.matched += bgmHasAny(i);
            sCheck.tracks++;
        }
    }
    sCheck.packed = sPacked;
    sCheck.state = sCheck.files == 0      ? (sPacked > 0 ? PORT_REMAKE_PACKED : PORT_REMAKE_NO_MUSIC)
                   : sCheck.playable == 0 ? PORT_REMAKE_NOT_MUSIC
                   : sCheck.matched == 0  ? PORT_REMAKE_NO_MATCH
                                          : PORT_REMAKE_OK;
    if (!haveMap && sCheck.playable > 0) {
        writeMap();
    }
    printf("[remake] folder: %d music files, %d playable, %d of the game's tracks matched, %d .txtp loops%s\n",
           sCheck.files, sCheck.playable, sCheck.matched, sLoopCount,
           sPacked > 0 ? ", packed game files left unopened" : "");
    printf("[remake] tracks matched: %d / %d (the game's tracks, not the folder's files)\n", sCheck.matched,
           sCheck.tracks);
    scanSummary();
    for (i = 1; i < portBgmCount(); i++) {
        /* the game's tracks with none of the remake's to play (the game's own plays), and those not counted */
        if (portBgmName(i)[0] == '\0') {
            continue;
        }
        if (!bgmIsMusic(i)) {
            printf("[remake]   not counted, no stream on the disc: %s\n", portBgmName(i));
        } else if (!bgmHasAny(i)) {
            printf("[remake]   no remake music for: %s (%s)\n", portBgmName(i), portBgmStream(i));
        }
    }
    for (i = 0; i < sCount; i++) {
        const Track* t = &sTracks[i];
        const char* what = !t->playable    ? (t->why != NULL ? t->why : "not music Paper Cut can read")
                           : t->bgm > 0    ? portBgmName(t->bgm)
                           : t->titleBgm > 0 ? "by the map"
                                             : "no track";
        char shown[20];
        printf("[remake]   %s: %s%s\n", shownName(t->name, shown), what, t->byMap ? " (remake_tracks.txt)" : "");
    }
    portLogFlushSoon();
    if (sCount > 0 && !rtNamesReady() && !rtNamesLoad(portPracticeUserDir())) {
        /* (the names the sound tables are read by, built from the remake's files on their own thread from now: on a
           fresh user folder the first track asked for them, and Rogueport's town opened 15 s and more before they
           were there) */
        rtNamesBuildAsync(portPracticeUserDir());
    }
    return sCheck.state;
}

void portRemakeMusicCheck(PortRemakeCheck* out) {
    if (!sScanned) {
        portRemakeMusicRescan();
    }
    *out = sCheck;
}

/* ---- Other files of the same folder (remake icons: port/settings/features/remake_icons.cpp) ---- */

FILE* portRemakeOpenRead(const char* path) {
    return path != NULL && path[0] != '\0' ? openRead(path) : NULL;
}

/* dir's entry named as the len letters at name, in any case: its real name in out; 0 if none */
static int entryNoCase(const char* dir, const char* name, size_t len, char* out, size_t size) {
    int found = 0;
#ifdef _WIN32
    wchar_t w[1100];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    char pattern[1100];
    snprintf(pattern, sizeof(pattern), "%s/*", dir);
    if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 1100) <= 0) {
        return 0;
    }
    h = FindFirstFileW(w, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        char n[260];
        if (WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, n, sizeof(n), NULL, NULL) > 0 && strlen(n) == len &&
            strncasecmp(n, name, len) == 0) {
            snprintf(out, size, "%s", n);
            found = 1;
        }
    } while (!found && FindNextFileW(h, &fd));
    FindClose(h);
#else
    DIR* d = opendir(dir);
    struct dirent* e;
    if (d == NULL) {
        return 0;
    }
    while (!found && (e = readdir(d)) != NULL) {
        if (strlen(e->d_name) == len && strncasecmp(e->d_name, name, len) == 0) {
            snprintf(out, size, "%s", e->d_name);
            found = 1;
        }
    }
    closedir(d);
#endif
    return found;
}

/* base/rel with each part of rel found in any case (a tree extracted with its names' case changed, read where case
   counts: Linux, a case-sensitive folder); 1 with the path in out */
static int pathNoCase(const char* base, const char* rel, char* out, size_t size) {
    char at[1200], real[260];
    const char* p = rel;
    snprintf(at, sizeof(at), "%s", base);
    while (*p != '\0') {
        const size_t len = strcspn(p, "/");
        if (len > 0) {
            const size_t used = strlen(at);
            if (!entryNoCase(at, p, len, real, sizeof(real)) || used + 1 + strlen(real) >= sizeof(at)) {
                return 0;
            }
            snprintf(at + used, sizeof(at) - used, "/%s", real);
        }
        p += len;
        if (*p == '/') {
            p++;
        }
    }
    snprintf(out, size, "%s", at);
    return 1;
}

static int folderFileIn(const char* rel, char* out, size_t size, int anyCase);
static int folderFileOnce(const char* rel, char* out, size_t size);

int portRemakeFolderFile(const char* rel, char* out, size_t size) {
    /* the RomFS's sound folder itself picked (the setup's advice for a phone whose stream folder alone has no
       loops): "sound/data/..." is "data/..." in it. On Android nothing above the picked folder can be read, so the
       sound tables, the release check and the names were never found there: no stems, piece volumes or ducking (a
       tester's "some instruments are missing"). A sound folder copied on its own to a computer is the same. */
    if (folderFileOnce(rel, out, size)) {
        return 1;
    }
    return rel != NULL && strncmp(rel, "sound/", 6) == 0 && rel[6] != '\0' && folderFileOnce(rel + 6, out, size);
}

static int folderFileOnce(const char* rel, char* out, size_t size) {
    const char* name;
    readFolder();
    if (sFolder[0] == '\0' || rel == NULL || rel[0] == '\0') {
        return 0;
    }
#ifdef __ANDROID__
    if (PORT_ANDROID_IS_CONTENT_URI(sFolder)) {
        /* a picked tree: its listing, by the file's path under it (rel itself, the picked folder being the RomFS
           root, or ".../rel", a folder above it picked: romfs/rel), the shortest such; by its name alone only when
           the listing has no paths. (By the name alone, one language's hint.msbt was whichever language's
           hint.msbt was listed first: the release check read another size and turned the whole remake off.) */
        char* list = treeCopy(sFolder);
        char* line;
        size_t relLen = strlen(rel), best = (size_t)-1;
        int found = 0;
        name = strrchr(rel, '/');
        name = name != NULL ? name + 1 : rel;
        if (list == NULL) {
            return 0;
        }
        for (line = list; *line != '\0';) {
            char* nl = strchr(line, '\n');
            const char *file, *uri, *path;
            if (nl != NULL) {
                *nl = '\0';
            }
            if (treeLine(line, &file, &uri, &path)) {
                const size_t len = strlen(path);
                int hit;
                if (path == file) {
                    hit = strcasecmp(file, name) == 0; /* (no paths listed) */
                } else {
                    hit = len >= relLen && strcasecmp(path + len - relLen, rel) == 0 &&
                          (len == relLen || path[len - relLen - 1] == '/');
                }
                if (hit && len < best) {
                    snprintf(out, size, "%s", uri);
                    best = len;
                    found = 1;
                }
            }
            if (nl == NULL) {
                break;
            }
            line = nl + 1;
        }
        free(list);
        return found;
    }
#else
    (void)name;
#endif
    /* the folder itself (the RomFS root), its romfs folder, or a folder up to three above it (a subfolder such as
       sound picked for the music); then all that again with the names in any case (pathNoCase) */
    return folderFileIn(rel, out, size, 0) || folderFileIn(rel, out, size, 1);
}

static int folderFileIn(const char* rel, char* out, size_t size, int anyCase) {
    char base[1024];
    int up;
    snprintf(base, sizeof(base), "%s", sFolder);
    for (up = 0; up <= 3; up++) {
        static const char* const kInner[] = {"", "romfs/"};
        size_t k;
        char* cut;
        for (k = 0; k < sizeof(kInner) / sizeof(kInner[0]); k++) {
            FILE* f;
            if (!anyCase) {
                snprintf(out, size, "%s/%s%s", base, kInner[k], rel);
            } else {
                char inner[1100];
                snprintf(inner, sizeof(inner), "%s%s", kInner[k], rel);
                if (!pathNoCase(base, inner, out, size)) {
                    continue;
                }
            }
            f = openRead(out);
            if (f != NULL) {
                fclose(f);
                return 1;
            }
        }
        cut = strrchr(base, '/');
        {
            char* back = strrchr(base, '\\');
            if (back != NULL && (cut == NULL || back > cut)) {
                cut = back;
            }
        }
        if (cut == NULL || cut == base) {
            break;
        }
        *cut = '\0';
    }
    out[0] = '\0';
    return 0;
}

/* ---- The picked tree as a folder (port/include/port/remake_music.h, PORT_REMAKE_TREE_ROOT) ----
   On Android a folder picked with the system's picker is a content:// tree with no path; the remake's 3D readers
   (port/settings/hd: models, rooms, effects, lamps; remake_elf_pc.c's tables) look their files up by path. Under
   PORT_REMAKE_TREE_ROOT they're answered from the tree's listing (kept, above) and read through a file descriptor
   the content resolver gives (portAndroidOpenFd): nothing is copied. */

/* path's part under PORT_REMAKE_TREE_ROOT ("" the root itself), NULL when path isn't under it */
static const char* treeRelOf(const char* path) {
    const size_t n = sizeof(PORT_REMAKE_TREE_ROOT) - 1;
    if (path == NULL || strncmp(path, PORT_REMAKE_TREE_ROOT, n) != 0 || (path[n] != '\0' && path[n] != '/')) {
        return NULL;
    }
    path += n;
    while (*path == '/') {
        path++;
    }
    return path;
}

int portRemakeIsTreePath(const char* path) {
#ifdef __ANDROID__
    return treeRelOf(path) != NULL;
#else
    (void)path;
    return 0;
#endif
}

#ifdef __ANDROID__
static int idxCmp(const void* a, const void* b) {
    return strcmp(((const TreeFile*)a)->key, ((const TreeFile*)b)->key);
}

/* rel in lower case, its "./" and doubled '/' dropped, into out (1) */
static int idxKey(const char* rel, char* out, size_t size) {
    size_t n = 0;
    while (*rel != '\0') {
        if (rel[0] == '/' && (n == 0 || out[n - 1] == '/')) {
            rel++;
            continue;
        }
        if (rel[0] == '.' && (rel[1] == '/' || rel[1] == '\0') && (n == 0 || out[n - 1] == '/')) {
            rel += rel[1] == '/' ? 2 : 1;
            continue;
        }
        if (n + 1 >= size) {
            return 0;
        }
        out[n++] = (char)tolower((unsigned char)*rel++);
    }
    while (n > 0 && out[n - 1] == '/') {
        n--;
    }
    out[n] = '\0';
    return 1;
}

/* the index of the linked tree (sTreeLock held, readFolder done before it was taken: a first readFolder checks a kept
   tree through treeCopy, which takes the lock itself): 0 when the folder isn't a tree or can't be listed */
static int idxReady(void) {
    char* line;
    size_t cap = 0;
    if (!PORT_ANDROID_IS_CONTENT_URI(sFolder)) {
        return 0;
    }
    if (sTreeList == NULL || strcmp(sTreeFor, sFolder) != 0) {
        free(sTreeList);
        idxFree();
        sTreeList = portAndroidListTree(sFolder);
        snprintf(sTreeFor, sizeof(sTreeFor), "%s", sFolder);
    }
    if (sIdxMade) {
        return sIdxN > 0;
    }
    sIdxMade = 1;
    if (sTreeList == NULL) {
        return 0;
    }
    for (line = sTreeList; *line != '\0';) {
        const char* nl = strchr(line, '\n');
        const size_t len = nl != NULL ? (size_t)(nl - line) : strlen(line);
        const char* t1 = memchr(line, '\t', len);
        const char* t2 = t1 != NULL ? memchr(t1 + 1, '\t', len - (size_t)(t1 + 1 - line)) : NULL;
        if (t1 != NULL && t2 != NULL) { /* name \t uri \t rel */
            const size_t uriLen = (size_t)(t2 - t1 - 1), relLen = len - (size_t)(t2 + 1 - line);
            char rel[1024];
            if (relLen > 0 && relLen < sizeof(rel)) {
                char key[1024];
                size_t k;
                memcpy(rel, t2 + 1, relLen);
                rel[relLen] = '\0';
                for (k = 0; k <= relLen; k++) { /* (the listing's paths are plain: "a/b/c", as long as their key) */
                    key[k] = (char)tolower((unsigned char)rel[k]);
                }
                {
                    /* one block a file: key, rel, uri */
                    const size_t keyLen = relLen;
                    char* block = (char*)malloc(keyLen + 1 + relLen + 1 + uriLen + 1);
                    if (block == NULL) {
                        break;
                    }
                    if (sIdxN == cap) {
                        TreeFile* more;
                        cap = cap != 0 ? cap * 2 : 4096;
                        more = (TreeFile*)realloc(sIdx, cap * sizeof(TreeFile));
                        if (more == NULL) {
                            free(block);
                            break;
                        }
                        sIdx = more;
                    }
                    memcpy(block, key, keyLen + 1);
                    memcpy(block + keyLen + 1, rel, relLen + 1);
                    memcpy(block + keyLen + 1 + relLen + 1, t1 + 1, uriLen);
                    block[keyLen + 1 + relLen + 1 + uriLen] = '\0';
                    sIdx[sIdxN].key = block;
                    sIdx[sIdxN].rel = block + keyLen + 1;
                    sIdx[sIdxN].uri = block + keyLen + 1 + relLen + 1;
                    sIdxN++;
                }
            }
        }
        if (nl == NULL) {
            break;
        }
        line = (char*)nl + 1;
    }
    if (sIdxN > 0) {
        qsort(sIdx, sIdxN, sizeof(TreeFile), idxCmp);
    }
    printf("[remake] the picked folder as a folder: %zu files\n", sIdxN);
    portLogFlushSoon();
    return sIdxN > 0;
}

/* the first file whose key is >= key */
static size_t idxLower(const char* key) {
    size_t lo = 0, hi = sIdxN;
    while (lo < hi) {
        const size_t mid = lo + (hi - lo) / 2;
        if (strcmp(sIdx[mid].key, key) < 0) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

/* 0 none, 1 a file (its URI copied to uri when given), 2 a folder; sTreeLock held, the index ready */
static int idxStat(const char* rel, char* uri, size_t uriSize) {
    char key[1024];
    size_t at, n;
    if (!idxKey(rel, key, sizeof(key))) {
        return 0;
    }
    if (key[0] == '\0') {
        return 2;
    }
    at = idxLower(key);
    if (at < sIdxN && strcmp(sIdx[at].key, key) == 0) {
        if (uri != NULL) {
            snprintf(uri, uriSize, "%s", sIdx[at].uri);
        }
        return 1;
    }
    n = strlen(key);
    if (n + 1 >= sizeof(key)) {
        return 0;
    }
    key[n] = '/';
    key[n + 1] = '\0';
    at = idxLower(key);
    return at < sIdxN && strncmp(sIdx[at].key, key, n + 1) == 0 ? 2 : 0;
}
#endif

int portRemakeTreeStat(const char* path) {
#ifdef __ANDROID__
    const char* rel = treeRelOf(path);
    int st = 0;
    if (rel == NULL) {
        return 0;
    }
    readFolder();
    pthread_mutex_lock(&sTreeLock);
    if (idxReady()) {
        st = idxStat(rel, NULL, 0);
    }
    pthread_mutex_unlock(&sTreeLock);
    return st;
#else
    (void)path;
    return 0;
#endif
}

FILE* portRemakeTreeOpen(const char* path) {
#ifdef __ANDROID__
    const char* rel = treeRelOf(path);
    char uri[2048];
    int st = 0, fd;
    FILE* f;
    if (rel == NULL) {
        return NULL;
    }
    readFolder();
    pthread_mutex_lock(&sTreeLock);
    if (idxReady()) {
        st = idxStat(rel, uri, sizeof(uri));
    }
    pthread_mutex_unlock(&sTreeLock);
    if (st != 1) {
        return NULL;
    }
    fd = portAndroidOpenFd(uri);
    f = fd >= 0 ? fdopen(fd, "rb") : NULL;
    if (f == NULL && fd >= 0) {
        close(fd);
    }
    return f;
#else
    (void)path;
    return NULL;
#endif
}

int portRemakeTreeRomfs(char* out, size_t size, size_t* files) {
#ifdef __ANDROID__
    static const char* const kMarks[] = {"character/pera/", "map/field/"};
    size_t at, best = (size_t)-1, bestAt = 0, count = 0;
    if (files != NULL) {
        *files = 0;
    }
    if (out == NULL || size == 0) {
        return 0;
    }
    out[0] = '\0';
    readFolder();
    pthread_mutex_lock(&sTreeLock);
    if (idxReady()) {
        count = sIdxN;
        for (at = 0; at < sIdxN; at++) {
            size_t k;
            for (k = 0; k < sizeof(kMarks) / sizeof(kMarks[0]); k++) {
                const char* hit = strstr(sIdx[at].key, kMarks[k]);
                /* (at the start, or after a whole folder's name: "xmap/field/" is no RomFS) */
                while (hit != NULL && hit != sIdx[at].key && hit[-1] != '/') {
                    hit = strstr(hit + 1, kMarks[k]);
                }
                if (hit != NULL && (size_t)(hit - sIdx[at].key) < best) {
                    best = (size_t)(hit - sIdx[at].key);
                    bestAt = at;
                }
            }
        }
        if (best != (size_t)-1) {
            /* (the listed case kept: the key and rel have the same length; the prefix's own '/' dropped) */
            const int n = best > 0 ? (int)best - 1 : 0;
            snprintf(out, size, "%s%s%.*s", PORT_REMAKE_TREE_ROOT, n > 0 ? "/" : "", n, sIdx[bestAt].rel);
        }
    }
    pthread_mutex_unlock(&sTreeLock);
    if (files != NULL) {
        *files = count;
    }
    return out[0] != '\0';
#else
    if (files != NULL) {
        *files = 0;
    }
    if (out != NULL && size > 0) {
        out[0] = '\0';
    }
    return 0;
#endif
}

char* portRemakeTreeList(const char* dir) {
#ifdef __ANDROID__
    const char* rel = treeRelOf(dir);
    char key[1024];
    char* out = NULL;
    size_t used = 0, cap = 0, n, at;
    const char* lastDir = NULL;
    size_t lastDirLen = 0;
    if (rel == NULL || !idxKey(rel, key, sizeof(key))) {
        return NULL;
    }
    n = strlen(key);
    if (n > 0) {
        if (n + 1 >= sizeof(key)) {
            return NULL;
        }
        key[n++] = '/';
        key[n] = '\0';
    }
    readFolder();
    pthread_mutex_lock(&sTreeLock);
    if (!idxReady()) {
        pthread_mutex_unlock(&sTreeLock);
        return NULL;
    }
    for (at = idxLower(key); at < sIdxN && strncmp(sIdx[at].key, key, n) == 0; at++) {
        const char* rest = sIdx[at].rel + n; /* (the key and rel have the same length: rel's own case kept) */
        const char* slash = strchr(rest, '/');
        const size_t len = slash != NULL ? (size_t)(slash - rest) : strlen(rest);
        const int folder = slash != NULL;
        if (len == 0 || (folder && lastDir != NULL && lastDirLen == len && strncasecmp(lastDir, rest, len) == 0)) {
            continue; /* (a folder's files sort together: said once) */
        }
        if (used + len + 4 > cap) {
            char* more;
            cap = (used + len + 4) * 2 + 4096;
            more = (char*)realloc(out, cap);
            if (more == NULL) {
                break;
            }
            out = more;
        }
        memcpy(out + used, rest, len);
        used += len;
        out[used++] = '\t';
        out[used++] = folder ? '1' : '0';
        out[used++] = '\n';
        out[used] = '\0';
        if (folder) {
            lastDir = rest;
            lastDirLen = len;
        }
    }
    pthread_mutex_unlock(&sTreeLock);
    if (out == NULL) {
        out = (char*)calloc(1, 1); /* (a folder with nothing in it, or none: "" either way) */
    }
    return out;
#else
    (void)dir;
    return NULL;
#endif
}

/* portRemakeFolderEach: a plain folder's files, each by its path under the RomFS root (rel0: its first byte) */
static int eachIn(char* path, size_t rel0, int depth, void (*fn)(const char*, void*), void* user) {
    int n = 0;
    const size_t len = strlen(path);
#ifdef _WIN32
    wchar_t w[1100];
    WIN32_FIND_DATAW fd;
    HANDLE h;
    snprintf(path + len, 1200 - len, "/*");
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1100) <= 0) {
        path[len] = '\0';
        return 0;
    }
    path[len] = '\0';
    h = FindFirstFileW(w, &fd);
    if (h == INVALID_HANDLE_VALUE) {
        return 0;
    }
    do {
        char name[260];
        if (fd.cFileName[0] == L'.' ||
            WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof(name), NULL, NULL) <= 0) {
            continue;
        }
        snprintf(path + len, 1200 - len, "/%s", name);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (depth < DEPTH && !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                n += eachIn(path, rel0, depth + 1, fn, user);
            }
        } else {
            fn(path + rel0, user);
            n++;
        }
        path[len] = '\0';
    } while (FindNextFileW(h, &fd));
    FindClose(h);
#else
    DIR* d = opendir(path);
    struct dirent* e;
    if (d == NULL) {
        return 0;
    }
    while ((e = readdir(d)) != NULL) {
        struct stat st;
        if (e->d_name[0] == '.') {
            continue;
        }
        snprintf(path + len, 1200 - len, "/%s", e->d_name);
        if (lstat(path, &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                if (depth < DEPTH) {
                    n += eachIn(path, rel0, depth + 1, fn, user);
                }
            } else if (S_ISREG(st.st_mode)) {
                fn(path + rel0, user);
                n++;
            }
        }
        path[len] = '\0';
    }
    closedir(d);
#endif
    return n;
}

int portRemakeFolderEach(const char* root, void (*fn)(const char* rel, void* user), void* user) {
    static const char kKnown[] = "data/data_ui.elf.zst"; /* (a file every remake copy has: where the root is) */
    char path[1200];
    if (fn == NULL) {
        return 0;
    }
    if (root == NULL || root[0] == '\0') {
        size_t len;
        readFolder();
        if (sFolder[0] == '\0') {
            return 0;
        }
#ifdef __ANDROID__
        if (PORT_ANDROID_IS_CONTENT_URI(sFolder)) { /* the tree's listing: the known file's path says the root */
            char* list = treeCopy(sFolder);
            char* line;
            char prefix[1024] = "";
            int found = 0, n = 0, pass;
            if (list == NULL) {
                return 0;
            }
            for (pass = 0; pass < 2; pass++) {
                char* copy = pass == 0 ? strdup(list) : list;
                for (line = copy; line != NULL && *line != '\0';) {
                    char* nl = strchr(line, '\n');
                    const char *file, *uri, *rel;
                    if (nl != NULL) {
                        *nl = '\0';
                    }
                    if (treeLine(line, &file, &uri, &rel) && rel != file) {
                        const size_t l = strlen(rel), k = sizeof(kKnown) - 1;
                        if (pass == 0 && l >= k && strcmp(rel + l - k, kKnown) == 0 &&
                            (l == k || rel[l - k - 1] == '/') && (!found || l - k < strlen(prefix))) {
                            snprintf(prefix, sizeof(prefix), "%.*s", (int)(l - k), rel);
                            found = 1;
                        } else if (pass == 1 && found && strncmp(rel, prefix, strlen(prefix)) == 0) {
                            fn(rel + strlen(prefix), user);
                            n++;
                        }
                    }
                    line = nl != NULL ? nl + 1 : NULL;
                }
                if (pass == 0) {
                    free(copy);
                }
                if (!found) {
                    break;
                }
            }
            free(list);
            return n;
        }
#endif
        if (!portRemakeFolderFile(kKnown, path, sizeof(path))) {
            return 0;
        }
        len = strlen(path);
        if (len <= sizeof(kKnown)) {
            return 0;
        }
        path[len - (sizeof(kKnown) - 1) - 1] = '\0'; /* (and its '/') */
    } else if (portRemakeIsTreePath(root)) {
#ifdef __ANDROID__
        /* the picked tree as a folder (remake_3d.cpp's root on Android): every file listed under root */
        const char* rel = treeRelOf(root);
        char key[1024];
        size_t n, at;
        int count = 0;
        char** rels = NULL;
        size_t cap = 0;
        if (!idxKey(rel, key, sizeof(key))) {
            return 0;
        }
        n = strlen(key);
        if (n > 0 && n + 1 < sizeof(key)) {
            key[n++] = '/';
            key[n] = '\0';
        }
        readFolder();
        pthread_mutex_lock(&sTreeLock); /* (copied out first: fn may look files up itself) */
        if (idxReady()) {
            for (at = idxLower(key); at < sIdxN && strncmp(sIdx[at].key, key, n) == 0; at++) {
                if ((size_t)count == cap) {
                    char** more;
                    cap = cap != 0 ? cap * 2 : 1024;
                    more = (char**)realloc(rels, cap * sizeof(char*));
                    if (more == NULL) {
                        break;
                    }
                    rels = more;
                }
                if ((rels[count] = strdup(sIdx[at].rel + n)) == NULL) {
                    break;
                }
                count++;
            }
        }
        pthread_mutex_unlock(&sTreeLock);
        for (at = 0; at < (size_t)count; at++) {
            fn(rels[at], user);
            free(rels[at]);
        }
        free(rels);
        return count;
#else
        return 0;
#endif
    } else {
        snprintf(path, sizeof(path), "%s", root);
    }
    return eachIn(path, strlen(path) + 1, 0, fn, user);
}

void portRemakeMusicSetFolder(const char* path) {
    char file[1100];
    readFolder();
    snprintf(sFolder, sizeof(sFolder), "%s", path != NULL ? path : "");
    snprintf(sStored, sizeof(sStored), "%s", sFolder);
    sLost = 0;
    sMissing = FOLDER_OK;
    sMissingPath[0] = '\0';
#ifdef REMAKE_IOS
    if (sFolder[0] != '\0') {
        static char mark[STORED_MAX];
        if (portIosFolderBookmark(sFolder, mark, sizeof(mark) - 10)) {
            snprintf(sStored, sizeof(sStored), "bookmark:%s", mark);
        } else {
            printf("[remake] no bookmark for the folder: it reads now, but must be picked again after a restart\n");
        }
    }
#endif
    userFile(file, sizeof(file), "remake_music_folder.txt");
    portFileWriteAll(file, sStored, strlen(sStored));
    printf("[remake] folder picked: %s\n", sFolder[0] != '\0' ? sFolder : "(none)");
    portLogFlushSoon();
    if (sFolder[0] == '\0') {
        sFolderRead = 0; /* (the default folder, if there is one) */
        readFolder();
    }
    portRemakeMusicRescan();
    /* the room scripts' reader lets go of the old folder's rows and reads again on the next ask (one picked after
     * boot: the new folder's) */
    portRemakeScriptRestart();
}

/* Behind the link's stage (port/include/port/link_wait.h): a folder picked, the folder looked at again (listed
   anew), at the next frame; done(NULL, ok) after, on the frame's thread */
static char sLaterFolder[1024];
static void setFolderWork(void* user) {
    (void)user;
    portRemakeMusicSetFolder(sLaterFolder);
}
static void lookAgainWork(void* user) {
    (void)user;
#ifdef __ANDROID__
    treeForget(); /* (listed anew: files added since) */
#endif
    portRemakeMusicRescan();
}

void portRemakeMusicSetFolderLater(const char* path, void (*done)(void* user, int ok)) {
    snprintf(sLaterFolder, sizeof(sLaterFolder), "%s", path != NULL ? path : "");
    portLinkLater("Linking the remake's files", setFolderWork, done, NULL, 0);
}

void portRemakeMusicLookAgainLater(void (*done)(void* user, int ok)) {
    portLinkLater("Reading the remake's files", lookAgainWork, done, NULL, 0);
}

int portRemakeFolderPrime(void) {
    readFolder();
#ifdef __ANDROID__
    if (PORT_ANDROID_IS_CONTENT_URI(sFolder)) {
        char* list = treeCopy(sFolder); /* (listed by the check above, or now: kept for the readers) */
        free(list);
        (void)portRemakeMusicOn(); /* (the remake's music on: its files looked at now, as the first track would) */
        return 1;
    }
#endif
    return 0;
}

void portRemakeTreeAdopt(const char* tree, char* list) {
#ifdef __ANDROID__
    if (tree == NULL || list == NULL) {
        free(list);
        return;
    }
    pthread_mutex_lock(&sTreeLock);
    free(sTreeList);
    idxFree();
    sTreeList = list;
    snprintf(sTreeFor, sizeof(sTreeFor), "%s", tree);
    sTreeFresh = 1;
    pthread_mutex_unlock(&sTreeLock);
#else
    (void)tree;
    free(list);
#endif
}

/* Soundtrack "The remake's and the game's, by area" (remake_music 2): the remake's in these areas (and their
   battles), the game's elsewhere: about half each, the same every time */
static int areaTakesRemake(const char* map) {
    static const char* const kRemake[] = {"hei", "nok", "gon", "tou", "muj", "dou", "bom", "moo", "aji", "jon"};
    size_t i;
    if (map == NULL || map[0] == '\0') {
        return 0;
    }
    for (i = 0; i < sizeof(kRemake) / sizeof(kRemake[0]); i++) {
        if (strncmp(map, kRemake[i], 3) == 0) {
            return 1;
        }
    }
    return 0;
}

int portRemakeMusicOn(void) {
    declare();
    if (!*sOn || !portLabOn("remake_music")) {
        return 0;
    }
    if (!sScanned) {
        portRemakeMusicRescan();
    }
    return sCheck.playable > 0;
}

/* ---- Why it isn't playing, said in the game ----
   The Soundtrack set to the remake's with nothing of it to play (no folder, its access lost, no music in it,
   another release's files) played the game's own music without a word: the player only heard that it wasn't the
   remake's. The first track after that says why, at the top of the screen, once for each reason a run. The words
   are the Remake music page's own (music.cpp remakeStatus: the same keys, the same translations). */
#define WHY_FRAMES 300
static int sWhyFrames;
static int sWhyState = -1;
static int sWhyTold[8]; /* (by PORT_REMAKE_* state: told this run) */

static const char* whyText(int state) {
    switch (state) {
    case PORT_REMAKE_NO_FOLDER:
        return "No folder picked.";
    case PORT_REMAKE_UNREADABLE:
        return "That folder can't be read. Pick it again.";
    case PORT_REMAKE_NO_MUSIC:
        if (rtRemakeUpdateOnly()) {
            return "That folder has only the remake's update. Extract the full game with the update merged in, and pick that folder.";
        }
        return "No remake music in that folder. Pick the folder with the extracted music.";
    case PORT_REMAKE_PACKED:
        return "That folder has packed game files, which Paper Cut never opens. Pick the folder with the music "
               "already extracted from your copy.";
    case PORT_REMAKE_NOT_MUSIC:
        return "The files in that folder aren't music Paper Cut can read. Pick the folder with the extracted music.";
    case PORT_REMAKE_UNSUPPORTED:
        return rtRemakeVersionMessage();
    default:
        return NULL;
    }
}

/* the remake's soundtrack chosen, a track starting, and none of the remake's music to play: why, posted */
static void tellWhy(void) {
    const int state = sCheck.state;
    const char* why = whyText(state);
    if (why == NULL || state < 0 || state >= (int)(sizeof(sWhyTold) / sizeof(sWhyTold[0])) || sWhyTold[state]) {
        return;
    }
    sWhyTold[state] = 1;
    sWhyState = state;
    sWhyFrames = WHY_FRAMES;
    printf("[remake] soundtrack: the remake's chosen, none of it to play (%s): the game's own music plays; "
           "said on screen\n", why);
    portLogFlushSoon();
}

void portRemakeMusicFrame(void) {
    const char* why;
    if (sWhyFrames <= 0 || portMenuOpen()) {
        return; /* (not over a menu: it waits until the menu is closed) */
    }
    sWhyFrames--;
    why = whyText(sWhyState);
    if (why == NULL) {
        sWhyFrames = 0;
        return;
    }
    portUiPostNotice("remake_music_why", PORT_UI_AT_TOP, PORT_UI_ENGLISH | PORT_UI_SOUND,
                     "The remake's music isn't playing, so the game's own plays.");
    portUiPostNotice("remake_music_why2", PORT_UI_AT_TOP, PORT_UI_ENGLISH, why);
}

/* ---- The jukebox ---- */

int portRemakeMusicTrackCount(void) {
    if (!sScanned) {
        portRemakeMusicRescan();
    }
    return sCount;
}

const char* portRemakeMusicTrackName(int i) {
    if (i >= 0 && i < sCount) {
        const PortRemakeTrack* r = portRemakeTrackTitled(sTracks[i].name);
        return r != NULL && r->title != NULL ? r->title : sTracks[i].name; /* (a title as the remake writes it) */
    }
    return "";
}

const char* portRemakeMusicTrackKey(int i) {
    return i >= 0 && i < sCount && sTracks[i].playable ? sTracks[i].name : "";
}

int portRemakeMusicTrackBgm(int i) {
    return i >= 0 && i < sCount ? (sTracks[i].bgm > 0 ? sTracks[i].bgm : sTracks[i].titleBgm) : 0;
}

void portRemakeMusicJukeboxPlay(int i) {
    int carrier, k;
    if (i < 0 || i >= sCount || !sTracks[i].playable) {
        return;
    }
    carrier = portRemakeMusicTrackBgm(i);
    for (k = 1; carrier <= 0 && k < portBgmCount(); k++) {
        if (strncmp(portBgmName(k), "BGM_STG", 7) == 0) {
            carrier = k; /* (a file with no track of its own: on a field track's stream, which loops) */
        }
    }
    if (carrier <= 0) {
        return;
    }
    sForced = i;
    sForcedBgm = carrier;
    printf("[remake] jukebox: %s\n", sTracks[i].name);
    portJukeboxPlay(carrier);
}

/* ---- Playing (music_pc.c) ---- */

/* the playable track named as t's file with "_<part>" after it ("BGM_X_opus" and "Win": BGM_X_Win_opus; any
   case), or NULL. A file named by its key (the key of its whole name) finds its part's file by the key the map's
   row gives the part's name (exact case) */
static const Track* partOf(const Track* t, const char* part) {
    char want[160], have[96];
    size_t n;
    int k;
    if (t == NULL || part == NULL) {
        return NULL;
    }
    if (strlen(t->name) == 18 && rtNameHasKey(t->name)) {
        char tail[64];
        int r;
        snprintf(tail, sizeof(tail), "_%s_opus", part);
        for (r = 0; r < portRemakeTrackCount(); r++) {
            const PortRemakeTrack* e = portRemakeTrackAt(r);
            char key[20];
            if (e->file == NULL || !portRemakeNameIs(e, t->name)) {
                continue;
            }
            portRemakeFileKeyTail(e->file, tail, key);
            for (k = 0; k < sCount; k++) {
                if (sTracks[k].playable && &sTracks[k] != t && strcmp(sTracks[k].name, key) == 0) {
                    return &sTracks[k];
                }
            }
        }
        return NULL;
    }
    portRemakeFileKey(t->name, want, sizeof(want));
    n = strlen(want);
    portRemakeTitleKey(part, want + n, sizeof(want) - n);
    for (k = 0; k < sCount; k++) {
        if (!sTracks[k].playable || &sTracks[k] == t) {
            continue;
        }
        portRemakeFileKey(sTracks[k].name, have, sizeof(have));
        if (strcmp(have, want) == 0) {
            return &sTracks[k];
        }
    }
    return NULL;
}

/* the game's battle music (a fight's own, which ends in BGM_BATTLE_WIN1/2) */
static int isBattleMusic(const char* n) {
    return strncmp(n, "BGM_ZAKO_BATTLE", 15) == 0 || strncmp(n, "BGM_BOSS_", 9) == 0 ||
           strncmp(n, "BGM_CHUBOSS_", 12) == 0 || strncmp(n, "BGM_KOBOSS_", 11) == 0;
}

/* the player's own word for game track id in room map (remake_tracks.txt), or NULL */
static const Track* playerPick(int id, const char* map) {
    int k;
    for (k = 0; k < sAreaCount; k++) {
        if (sAreaLines[k].bgm == id && sTracks[sAreaLines[k].track].playable &&
            portRemakeAreaHas(sAreaLines[k].areas, map)) {
            return &sTracks[sAreaLines[k].track];
        }
    }
    for (k = 0; k < sCount; k++) {
        if (sTracks[k].bgm == id && sTracks[k].byMap && sTracks[k].playable) {
            return &sTracks[k];
        }
    }
    return NULL;
}

/* the remake's track for game track id in room map, in the order the player's word, then the area's, wins */
static const Track* pick(int id, const char* map) {
    const char* name = portBgmName(id);
    const Track* t;
    if ((t = playerPick(id, map)) != NULL) {
        return t;
    }
    if ((t = trackForEntry(portRemakeEntryFor(name, map, 1))) != NULL) {
        return t;
    }
    if ((t = trackFor(id)) != NULL) {
        return t;
    }
    return trackForEntry(portRemakeEntryFor(name, map, 0));
}

/* a file's name as the logs and the playing track's name give it: a remake file the map names, as the key of its
   whole name (rows match the keys: port/remake_names.h); any other file (the player's own, a key already) as it is */
static const char* shownName(const char* name, char out[20]) {
    char k[20], have[20];
    int r;
    if (name == NULL || rtNameHasKey(name)) {
        return name;
    }
    rtNameKey(name, k);
    for (r = 0; r < portRemakeTrackCount(); r++) {
        const PortRemakeTrack* e = portRemakeTrackAt(r);
        if (e->file == NULL) {
            continue;
        }
        portRemakeFileKeyTail(e->file, "_opus", have);
        if (strcmp(have, k) == 0 || strcmp(e->file, k) == 0) {
            memcpy(out, k, sizeof(k));
            return out;
        }
    }
    return name;
}

int portRemakeMusicFor(int id, const char* map, char* path, size_t pathSize, char* name, size_t nameSize) {
    const Track* t = NULL;
    const int forced = sForced;
    char key[20];
    const char* bgm;
    int battle, win, jukebox = 0;
    if (!portRemakeMusicOn() || id <= 0 || id >= portBgmCount()) {
        if (*sOn != 0 && portLabOn("remake_music") && id > 0 && id < portBgmCount() && !portRemakeLookHeld()) {
            tellWhy(); /* (chosen, but nothing of it to play: said once, not silently the game's own) */
        }
        return 0;
    }
    sForced = -1;
    bgm = portBgmName(id);
    battle = isBattleMusic(bgm);
    win = strcmp(bgm, "BGM_BATTLE_WIN1") == 0 || strcmp(bgm, "BGM_BATTLE_WIN2") == 0;
    if (battle || strncmp(bgm, "BGM_STG", 7) == 0 || strncmp(bgm, "BGM_EVT_", 8) == 0 ||
        strncmp(bgm, "BGM_M_", 6) == 0) {
        sBattleTrack = -1; /* (a fight's music, or the field's: what a win after it follows is new) */
    }
    if (forced >= 0 && forced < sCount && id == sForcedBgm) {
        t = &sTracks[forced];
        jukebox = 1;
    }
    if (t == NULL && portRemakeLookHeld()) {
        /* the live remake toggle's GameCube look (port/remake_toggle.h): the game's own from this track on; a
           jukebox pick above still plays */
        printf("[remake look] music: the game's %s\n", portBgmName(id));
        portLogFlushSoon();
        return 0;
    }
    if (t == NULL) {
        /* a place's own pick (port/place_music.h: Audio > Soundtrack, Places' music): a file by its name, or the
           game's own; it wins over "in about half the areas" too */
        const char* want = portPlaceMusicPicked(PORT_PLACE_MUSIC_REMAKE, bgm);
        int k;
        if (want != NULL && want[0] == '\0') {
            printf("[places] %s: the game's own\n", bgm);
            portLogFlushSoon();
            return 0;
        }
        for (k = 0; want != NULL && k < sCount && t == NULL; k++) {
            if (sTracks[k].playable && strcmp(sTracks[k].name, want) == 0) {
                t = &sTracks[k];
                printf("[places] %s: its pick\n", bgm);
                portLogFlushSoon();
            }
        }
    }
    if (t == NULL && *sOn == 2 && !areaTakesRemake(map)) {
        return 0; /* (by area: the game's own here) */
    }
    if (t == NULL && win && sBattleTrack >= 0 && sBattleTrack < sCount && playerPick(id, map) == NULL) {
        /* the fight's own win jingle, as the remake's battle table gives each fight's music one: the boss's
           after a boss (the area's battle theme's after a usual fight is the area's line's too) */
        t = partOf(&sTracks[sBattleTrack], "Win");
    }
    if (t == NULL) {
        t = pick(id, map);
    }
    if (battle && t != NULL && !jukebox) {
        sBattleTrack = (int)(t - sTracks);
    }
    if (t == NULL) {
        /* the same stream under another of the game's names (a place's BGM_M_ copy: the place's track whose stream
           it is; not by its name, which for a few points at another place's) */
        t = pickTwin(id, map);
    }
    if (t == NULL) {
        return 0;
    }
    exportPath(t, path, pathSize);
    snprintf(name, nameSize, "Remake: %s", shownName(t->name, key));
    return 1;
}

static const Track* trackAt(const char* path) {
    int i;
    if (strncmp(path, ALIAS, sizeof(ALIAS) - 1) == 0) {
        /* (a path too long for the players' slots, by its file's name: the first such file plays) */
        for (i = 0; i < sCount; i++) {
            if (sTracks[i].playable && strcmp(sTracks[i].leaf, path + sizeof(ALIAS) - 1) == 0) {
                return &sTracks[i];
            }
        }
        return NULL;
    }
    for (i = 0; i < sCount; i++) {
        if (strcmp(sTracks[i].path, path) == 0) {
            return &sTracks[i];
        }
    }
    return NULL;
}

/* path, or the track's file when path stands for one (ALIAS) */
static const char* realPath(const char* path) {
    const Track* t = path != NULL && strncmp(path, ALIAS, sizeof(ALIAS) - 1) == 0 ? trackAt(path) : NULL;
    return t != NULL ? t->path : path;
}

int portRemakeMusicPart(const char* path, const char* part, char* out, size_t size) {
    const Track* p;
    if (path == NULL || path[0] == '\0' || !sScanned) {
        return 0;
    }
    p = partOf(trackAt(path), part);
    if (p == NULL || size == 0) {
        return 0;
    }
    exportPath(p, out, size);
    return 1;
}

int portRemakeMusicThinkTimes(int partner, float* delayMs, float* fadeMs) {
    float d, f;
    if (!rvDataLoad()) {
        return 0;
    }
    d = rsDefine(rtNameOf(partner ? "#h9c39c3aa899afbce" : "#he1700617f139338a"), -1.f);
    f = rsDefine(rtNameOf("#h8073edfb4c468fd3"), -1.f);
    if (d < 0.f || f < 0.f) {
        return 0;
    }
    *delayMs = d;
    *fadeMs = f;
    return 1;
}

int portRemakeMusicIsFile(const char* path) {
    char base[96], leaf[160];
    const char* sep;
    int kind;
    if (path == NULL || path[0] == '\0') {
        return 0;
    }
    if (!sScanned && strncmp(path, "content://", 10) == 0) {
        portRemakeMusicRescan(); /* (a save state's file, before anything looked at the folder) */
    }
    {
        const Track* t = trackAt(path);
        if (t != NULL) {
            return t->format != KIND_PLAIN; /* (a WAV, OGG, FLAC or MP3: portRemakeMusicPlainFile's) */
        }
    }
    if (strncmp(path, ALIAS, sizeof(ALIAS) - 1) == 0) {
        return 1; /* (one of the folder's files, not there now: it says so as it fails to open) */
    }
    sep = strrchr(path, ID_SEP);
    if (sep != NULL) {
        /* "<archive>.bars|<sound>" */
        char file[PATH_MAX_LEN];
        const size_t len = (size_t)(sep - path);
        if (len >= sizeof(file)) {
            return 0;
        }
        memcpy(file, path, len);
        file[len] = '\0';
        return splitName(leafName(file, leaf, sizeof(leaf)), base, sizeof(base)) == KIND_BARS;
    }
    kind = splitName(leafName(path, leaf, sizeof(leaf)), base, sizeof(base));
    return kind == KIND_OPUS || kind == KIND_NX;
}

static void archiveLoop(const char* path, PortRemakeStreamInfo* info);
static int noSarTest(void);
static void foundLoopKnown(const char* file, unsigned length, PortRemakeStreamInfo* info);

int portRemakeMusicPlainFile(const char* path, char* real, size_t size, PortRemakeStreamInfo* info) {
    const Track* t;
    if (path == NULL || path[0] == '\0' || real == NULL || size == 0 || info == NULL) {
        return 0;
    }
    if (!sScanned && (strncmp(path, "content://", 10) == 0 || strncmp(path, ALIAS, sizeof(ALIAS) - 1) == 0)) {
        portRemakeMusicRescan(); /* (a save state's file, before anything looked at the folder) */
    }
    t = trackAt(path);
    if (t == NULL || t->format != KIND_PLAIN) {
        return 0;
    }
    snprintf(real, size, "%s", t->path);
    memset(info, 0, sizeof(*info));
    info->rate = 48000;
    info->loopStart = t->loopStart;
    info->loopEnd = t->loopEnd;
    if (info->loopEnd == 0) {
        info->length = 0xFFFFFFFFu; /* (not known here: the reader keeps the loop only within the file) */
        archiveLoop(t->path, info);
        info->length = 0;
    }
    return 1;
}

/* ---- The stream: Switch Opus, or a BFSTM / BWAV (a BARS sound's too) ---- */

/* The remake's sound archive (sound/sound.bfsar beside the music, port/include/port/nx_sound_archive.h), for its
   streams' loops: the remake's Opus files carry none of their own. Opened once per folder (game thread). */
static NxSar* sSar;
static char sSarFolder[1024];
static int sSarTried;

static FILE* sarOpen(const char* rel, void* user) {
    char path[1200];
    (void)user;
    if (portRemakeFolderFile(rel, path, sizeof(path))) {
        return openRead(path);
    }
    /* the sound folder itself picked, or its files copied beside the music (on Android nothing above the folder
       picked can be read): "sound/sound.bfsar" as "sound.bfsar" in it */
    if (strncmp(rel, "sound/", 6) == 0 && rel[6] != '\0' && portRemakeFolderFile(rel + 6, path, sizeof(path))) {
        return openRead(path);
    }
    return NULL;
}

static NxSar* soundArchive(void) {
    char why[160];
    readFolder();
    if (sSarTried && strcmp(sFolder, sSarFolder) == 0) {
        return sSar;
    }
    portNxSarClose(sSar);
    sSar = NULL;
    sSarTried = 1;
    snprintf(sSarFolder, sizeof(sSarFolder), "%s", sFolder);
    if (sFolder[0] != '\0') {
        sSar = noSarTest() ? NULL : portNxSarOpen(sarOpen, NULL, why, sizeof(why));
        if (noSarTest()) {
            snprintf(why, sizeof(why), "left out ($TTYD_REMAKE_NO_SAR)");
        }
        printf("[remake] music loops: %s%s%s\n", sSar != NULL ? "the sound archive's" : "none from a sound archive: ",
               sSar != NULL ? "" : why,
               sSar != NULL ? ""
                            : " (the remake's Opus files keep their loops there: pick the sound folder or one above "
                              "it, or put sound.bfsar beside the music; files with loops of their own still loop)");
        portLogFlushSoon();
    }
    return sSar;
}

/* the archive's loop for the file at path ("<dir>/X_opus.opus", "<dir>/X_opus_f.opus": its stream sound X) into
   info: set when it loops, info->once when it plays once */
static void archiveLoop(const char* path, PortRemakeStreamInfo* info) {
    static const char* const kTail[] = {"_opus_f", "_opus"};
    char base[96], leaf[160];
    NxSar* sar;
    unsigned start = 0, end = 0;
    size_t n, k;
    int index, r, kind;
    if (strchr(path, ID_SEP) != NULL) {
        return;
    }
    kind = splitName(leafName(path, leaf, sizeof(leaf)), base, sizeof(base));
    if ((kind != KIND_OPUS && kind != KIND_PLAIN) || (sar = soundArchive()) == NULL) {
        return;
    }
    n = strlen(base);
    for (k = 0; k < sizeof(kTail) / sizeof(kTail[0]); k++) {
        const size_t t = strlen(kTail[k]);
        if (n > t && strcasecmp(base + n - t, kTail[k]) == 0) {
            base[n - t] = '\0';
            break;
        }
    }
    index = portNxSarFind(sar, base);
    if (index < 0) {
        /* a rip whose names' case was changed ("bgm_fld_x_opus.opus"): the archive's name in any case */
        const int count = portNxSarCount(sar);
        int i;
        for (i = 0; i < count && index < 0; i++) {
            const char* n = portNxSarName(sar, i);
            if (n != NULL && strcasecmp(n, base) == 0) {
                index = i;
            }
        }
    }
    r = index >= 0 ? portNxSarStreamLoop(sar, index, &start, &end) : -1;
    if (r == 0) {
        info->once = 1;
    } else if (r == 1 && start < info->length) {
        info->loopStart = start;
        info->loopEnd = end < info->length ? end : info->length;
    }
}

/* ---- Loops from the music's own sound (a folder without the sound archive) ----
   The remake's Opus files carry no loop; the sound archive (sound/sound.bfsar) has them. A phone's stream folder
   picked alone (iOS and Android read only the folder picked) has no archive, so every track played through its
   encoder's tail and started again from its intro: heard as the music looping over itself. Each looping file's
   tail past its loop end is a copy of the music just after its loop start (the remake's files are cut that way:
   2.8 s or more of it), so the loop is found from the sound itself: the file decoded whole on a thread of its own,
   its last second (up to a quarter second from the end) found again earlier in the file (a cross-correlation at
   3 kHz, then to the sample at 48 kHz), and the loop put there: the same length as the archive's, its seam where
   the two copies agree. Asked by music_pc.c for a file playing with no loop (portRemakeMusicLoopFromSound), set
   before it reaches its end; kept in the user folder (FOUND_FILE, made on this device), so the next start has it
   at once. When none is found (a file not cut that way), it is said on screen once: put sound.bfsar beside the
   music. $TTYD_REMAKE_NO_SAR=1 (tests) leaves the archive out, as such a folder does. */
#define FOUND_FILE "remake_loops_found.txt"
#define FOUND_MAX 512
#define FOUND_DEC 16                /* (the coarse search at 48 kHz / 16: 3 kHz) */
#define FOUND_TAIL_FRAMES 48000u    /* (the end compared: 1 s ...) */
#define FOUND_TAIL_GAP 12000u       /* (... ending a quarter second before the file does) */
#define FOUND_MIN_LOOP (2u * 48000u) /* (a loop of at least 2 s) */
#define FOUND_MATCH 0.9             /* (the two copies' correlation for a loop: the remake's own tails are 0.95-0.999) */
#define FOUND_MAX_FRAMES (48000u * 60u * 12u)

typedef struct FoundLoop {
    char name[96];    /* the file's leaf name */
    unsigned length;  /* its frames */
    int state;        /* 1 found, -1 none, 0 being looked for */
    unsigned start, end;
    float match;
} FoundLoop;
static FoundLoop sFound[FOUND_MAX];
static int sFoundCount, sFoundRead;
static char sFoundLock;
#define FOUND_LOCK() while (__atomic_test_and_set(&sFoundLock, __ATOMIC_ACQUIRE))
#define FOUND_UNLOCK() __atomic_clear(&sFoundLock, __ATOMIC_RELEASE)
static int sFoundBusy;      /* the finder's thread runs */
static int sFoundJob = -1;  /* (its sFound entry) */
static FILE* sFoundFile;    /* (its file, opened on the game thread) */
static int sFoundNote;      /* 1: none found for a looping file and no archive: said on screen (once a run) */
static int sFoundNoteFrames;
static int sStemsNote; /* 1: the sound tables can't be made here (no sound data): stems missing, said on screen */
static int sStemsNoteFrames;

static int noSarTest(void) {
    const char* e = getenv("TTYD_REMAKE_NO_SAR");
    return e != NULL && e[0] == '1';
}

static void foundPath(char* out, size_t size) {
    userFile(out, size, FOUND_FILE);
}

/* the user folder's loops found before (game thread, once) */
static void foundRead(void) {
    char path[1200], line[256];
    FILE* f;
    sFoundRead = 1;
    foundPath(path, sizeof(path));
    f = openUtf8(path, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL && sFoundCount < FOUND_MAX) {
        FoundLoop l;
        memset(&l, 0, sizeof(l));
        if (line[0] == '#' || sscanf(line, "%95s %u %u %u %f", l.name, &l.length, &l.start, &l.end, &l.match) < 4) {
            continue;
        }
        l.state = l.end > l.start ? 1 : -1;
        sFound[sFoundCount++] = l;
    }
    fclose(f);
}

static void foundWrite(void) {
    char path[1200];
    FILE* f;
    int i;
    foundPath(path, sizeof(path));
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# The remake music's loops found from its own sound (no sound archive in the folder): file, frames, "
               "loop start, loop end (0 0: none), match\n");
    FOUND_LOCK();
    for (i = 0; i < sFoundCount; i++) {
        if (sFound[i].state != 0) {
            fprintf(f, "%s %u %u %u %.4f\n", sFound[i].name, sFound[i].length, sFound[i].state > 0 ? sFound[i].start : 0,
                    sFound[i].state > 0 ? sFound[i].end : 0, sFound[i].match);
        }
    }
    FOUND_UNLOCK();
    portFileWriteClose(f, path);
}

/* (under FOUND_LOCK) the entry for name and length, -1 none */
static int foundAt(const char* name, unsigned length) {
    int i;
    for (i = 0; i < sFoundCount; i++) {
        if (sFound[i].length == length && strcmp(sFound[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* an in-place radix-2 FFT of n (a power of two) complex values; inverse: the conjugate transform (unscaled) */
static void fftf(float* re, float* im, unsigned n, int inverse) {
    unsigned i, j, len;
    for (i = 1, j = 0; i < n; i++) {
        unsigned bit = n >> 1;
        for (; j & bit; bit >>= 1) {
            j ^= bit;
        }
        j ^= bit;
        if (i < j) {
            float t = re[i];
            re[i] = re[j];
            re[j] = t;
            t = im[i];
            im[i] = im[j];
            im[j] = t;
        }
    }
    for (len = 2; len <= n; len <<= 1) {
        const double ang = 2.0 * 3.14159265358979323846 / (double)len * (inverse ? 1.0 : -1.0);
        const float wr = (float)cos(ang), wi = (float)sin(ang);
        for (i = 0; i < n; i += len) {
            float cr = 1.f, ci = 0.f;
            for (j = 0; j < len / 2; j++) {
                const unsigned a = i + j, b = i + j + len / 2;
                const float xr = re[b] * cr - im[b] * ci, xi = re[b] * ci + im[b] * cr;
                const float nr = cr * wr - ci * wi;
                re[b] = re[a] - xr;
                im[b] = im[a] - xi;
                re[a] += xr;
                im[a] += xi;
                ci = cr * wi + ci * wr;
                cr = nr;
            }
        }
    }
}

/* the normalised correlation of mono's frames at a and b, count of them */
static double corrAt(const short* mono, unsigned a, unsigned b, unsigned count) {
    double xy = 0.0, xx = 0.0, yy = 0.0;
    unsigned k;
    for (k = 0; k < count; k++) {
        const double x = mono[a + k], y = mono[b + k];
        xy += x * y;
        xx += x * x;
        yy += y * y;
    }
    return xx > 0.0 && yy > 0.0 ? xy / sqrt(xx * yy) : 0.0;
}

/* the loop of the decoded mono sound (frames of it): 1 found (start, end), with the match */
static int findTailLoop(const short* mono, unsigned frames, unsigned* start, unsigned* end, float* match) {
    const unsigned tail = frames > FOUND_TAIL_FRAMES + FOUND_TAIL_GAP ? frames - FOUND_TAIL_FRAMES - FOUND_TAIL_GAP : 0;
    const unsigned tailDec = tail / FOUND_DEC, winDec = FOUND_TAIL_FRAMES / FOUND_DEC;
    unsigned m, n = 1, k, best = 0, d0, d, bestD = 0;
    float *re, *im, *wre, *wim;
    double* sq;
    double bestC = -1.0, ew = 0.0, c;
    *match = 0.f;
    if (tail < FOUND_MIN_LOOP + 48000u) {
        return 0;
    }
    m = tailDec + winDec;
    while (n < m) {
        n <<= 1;
    }
    re = calloc(n, sizeof(float));
    im = calloc(n, sizeof(float));
    wre = calloc(n, sizeof(float));
    wim = calloc(n, sizeof(float));
    sq = calloc((size_t)m + 1, sizeof(double));
    if (re == NULL || im == NULL || wre == NULL || wim == NULL || sq == NULL) {
        free(re);
        free(im);
        free(wre);
        free(wim);
        free(sq);
        return 0;
    }
    /* the sound at 3 kHz (each 16 frames' mean), and its last second alone */
    for (k = 0; k < m; k++) {
        int s = 0, j;
        for (j = 0; j < FOUND_DEC; j++) {
            s += mono[k * FOUND_DEC + j];
        }
        re[k] = (float)s / FOUND_DEC;
        sq[k + 1] = sq[k] + (double)re[k] * re[k];
    }
    for (k = 0; k < winDec; k++) {
        wre[k] = re[tailDec + k];
        ew += (double)wre[k] * wre[k];
    }
    fftf(re, im, n, 0);
    fftf(wre, wim, n, 0);
    for (k = 0; k < n; k++) { /* X times the window's conjugate: the correlation at each place */
        const float r = re[k] * wre[k] + im[k] * wim[k], i = im[k] * wre[k] - re[k] * wim[k];
        re[k] = r;
        im[k] = i;
    }
    fftf(re, im, n, 1);
    for (k = 0; k + FOUND_MIN_LOOP / FOUND_DEC <= tailDec; k++) {
        const double e = sq[k + winDec] - sq[k];
        if (e <= 1.0 || ew <= 1.0) {
            continue;
        }
        c = (double)re[k] / (double)n / sqrt(e * ew);
        if (c > bestC) {
            bestC = c;
            best = k;
        }
    }
    free(re);
    free(im);
    free(wre);
    free(wim);
    free(sq);
    if (bestC < FOUND_MATCH * 0.8) {
        *match = (float)(bestC > 0.0 ? bestC : 0.0);
        return 0;
    }
    /* to the sample: the loop's length near the coarse one */
    d0 = (tailDec - best) * FOUND_DEC;
    bestC = -1.0;
    for (d = d0 > 48 ? d0 - 48 : 1; d <= d0 + 48; d++) {
        if (d > tail) {
            break;
        }
        c = corrAt(mono, tail, tail - d, FOUND_TAIL_FRAMES);
        if (c > bestC) {
            bestC = c;
            bestD = d;
        }
    }
    *match = (float)(bestC > 0.0 ? bestC : 0.0);
    if (bestC < FOUND_MATCH || bestD < FOUND_MIN_LOOP) {
        return 0;
    }
    *start = tail - bestD;
    *end = tail;
    return 1;
}

static void foundRun(void) {
    NxOpusInfo oi;
    char why[128];
    NxOpus* o = portNxOpusOpen(sFoundFile, &oi, why, sizeof(why)); /* (the file closed by it) */
    short* mono = NULL;
    unsigned frames = 0, start = 0, end = 0;
    float match = 0.f;
    int ok = 0;
    sFoundFile = NULL;
    if (o != NULL && oi.length > 0 && oi.length <= FOUND_MAX_FRAMES && (mono = malloc((size_t)oi.length * 2)) != NULL) {
        short buf[4096 * 2];
        for (;;) {
            const int got = portNxOpusRead(o, buf, 4096);
            int i;
            if (got <= 0) {
                break;
            }
            for (i = 0; i < got && frames < oi.length; i++) {
                mono[frames++] = (short)(((int)buf[i * 2] + (int)buf[i * 2 + 1]) / 2);
            }
        }
        ok = findTailLoop(mono, frames, &start, &end, &match);
    }
    if (o != NULL) {
        portNxOpusClose(o);
    }
    free(mono);
    FOUND_LOCK();
    if (sFoundJob >= 0 && sFoundJob < sFoundCount) {
        sFound[sFoundJob].state = ok ? 1 : -1;
        sFound[sFoundJob].start = start;
        sFound[sFoundJob].end = end;
        sFound[sFoundJob].match = match;
    }
    FOUND_UNLOCK();
}

#ifdef _WIN32
static DWORD WINAPI foundMain(LPVOID arg) {
    (void)arg;
    foundRun();
    __atomic_store_n(&sFoundBusy, 0, __ATOMIC_RELEASE);
    return 0;
}
#else
static void* foundMain(void* arg) {
    (void)arg;
    foundRun();
    __atomic_store_n(&sFoundBusy, 0, __ATOMIC_RELEASE);
    return NULL;
}
#endif

/* the finder started on entry job's file (game thread, sFoundBusy 0): 1 started */
static int foundStart(int job, const char* file) {
    FILE* f = openRead(file);
    if (f == NULL) {
        return 0;
    }
    sFoundFile = f;
    sFoundJob = job;
    __atomic_store_n(&sFoundBusy, 1, __ATOMIC_RELEASE);
#ifdef _WIN32
    {
        HANDLE h = CreateThread(NULL, 0, foundMain, NULL, 0, NULL);
        if (h != NULL) {
            CloseHandle(h);
            return 1;
        }
    }
#else
    {
        pthread_t t;
        if (pthread_create(&t, NULL, foundMain, NULL) == 0) {
            pthread_detach(t);
            return 1;
        }
    }
#endif
    fclose(f);
    sFoundFile = NULL;
    __atomic_store_n(&sFoundBusy, 0, __ATOMIC_RELEASE);
    return 0;
}

/* (game thread) the loop found before for the remake Opus file at file (frames long) into info; nothing else */
static void foundLoopKnown(const char* file, unsigned length, PortRemakeStreamInfo* info) {
    char leaf[160];
    int i;
    if (!sFoundRead) {
        foundRead();
    }
    leafName(file, leaf, sizeof(leaf));
    FOUND_LOCK();
    i = foundAt(leaf, length);
    if (i >= 0 && sFound[i].state > 0 && sFound[i].end <= length) {
        info->loopStart = sFound[i].start;
        info->loopEnd = sFound[i].end;
    }
    FOUND_UNLOCK();
}

int portRemakeMusicLoopFromSound(const char* path, unsigned length, unsigned* start, unsigned* end) {
    const Track* t;
    char leaf[160];
    int i, state, job = -1, said = 0;
    if (length == 0 || path == NULL || path[0] == '\0' || !portRemakeMusicIsFile(path)) {
        return -1;
    }
    t = trackAt(path);
    if (t == NULL || t->format != KIND_OPUS || t->offset != 0 || (!noSarTest() && soundArchive() != NULL)) {
        return -1; /* (not the remake's Opus music, or the archive has its loops: none of it is guessed) */
    }
    if (!sFoundRead) {
        foundRead();
    }
    leafName(t->path, leaf, sizeof(leaf));
    FOUND_LOCK();
    i = foundAt(leaf, length);
    if (i < 0 && sFoundCount < FOUND_MAX) {
        i = sFoundCount++;
        memset(&sFound[i], 0, sizeof(sFound[i]));
        snprintf(sFound[i].name, sizeof(sFound[i].name), "%s", leaf);
        sFound[i].length = length;
        job = i;
    }
    state = i >= 0 ? sFound[i].state : -1;
    if (state > 0) {
        *start = sFound[i].start;
        *end = sFound[i].end;
    }
    FOUND_UNLOCK();
    if (state == 0 && job < 0 && i >= 0 && !__atomic_load_n(&sFoundBusy, __ATOMIC_ACQUIRE) && sFoundJob != i) {
        job = i; /* (asked while the finder was on another file: its turn now) */
    }
    if (job >= 0) {
        if (__atomic_load_n(&sFoundBusy, __ATOMIC_ACQUIRE)) {
            return 0; /* (the finder on another file: asked again) */
        }
        if (!foundStart(job, t->path)) {
            FOUND_LOCK();
            sFound[job].state = -1;
            FOUND_UNLOCK();
            return -1;
        }
        printf("[remake] music loops: %s has none here (no sound archive): looking for its loop in its own sound\n",
               leaf);
        portLogFlushSoon();
        return 0;
    }
    if (state != 0 && i == sFoundJob && !__atomic_load_n(&sFoundBusy, __ATOMIC_ACQUIRE)) {
        /* (the finder's answer, new: logged, kept in the user folder) */
        sFoundJob = -1;
        if (state > 0) {
            printf("[remake] music loops: %s: found from its own sound, %u to %u (a loop of %u frames, match %.3f)\n",
                   leaf, *start, *end, *end - *start, sFound[i].match);
        } else {
            printf("[remake] music loops: %s: none found from its own sound (match %.3f); said on screen\n", leaf,
                   sFound[i].match);
            said = 1;
        }
        portLogFlushSoon();
        foundWrite();
    } else if (state < 0) {
        said = 1;
    }
    if (said && !sFoundNote) {
        sFoundNote = 1;
        sFoundNoteFrames = 600; /* 10 s */
    }
    return state > 0 ? 1 : state < 0 ? -1 : 0;
}

void portRemakeMusicLoopNoteFrame(void) {
    if (portMenuOpen() || (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE)) {
        return;
    }
    if (sStemsNoteFrames > 0 && sFoundNoteFrames <= 0) {
        sStemsNoteFrames--;
        portUiPostNotice("remake_stems_none", PORT_UI_AT_TOP, PORT_UI_ENGLISH | PORT_UI_SOUND,
                         "Some of the remake's music plays in layers, and this folder has only the music.");
        portUiPostNotice("remake_stems_none2", PORT_UI_AT_TOP, PORT_UI_ENGLISH,
                         "Pick the remake's sound folder (or one above it) to hear every part.");
    }
    if (sFoundNoteFrames <= 0) {
        return;
    }
    sFoundNoteFrames--;
    portUiPostNotice("remake_loops_none", PORT_UI_AT_TOP, PORT_UI_ENGLISH | PORT_UI_SOUND,
                     "The remake's music has no loop points here, so it starts over from the top.");
    portUiPostNotice("remake_loops_none2", PORT_UI_AT_TOP, PORT_UI_ENGLISH,
                     "Put the remake's sound.bfsar (in its sound folder) beside the music.");
}

/* The remake's music in stem groups: some of its music is several Opus files started together, in step (its sound
   data's stem groups). A piece's stems, one per group of instruments: Rogueport's lead line alone, silent for bars
   at a time, plays with the stem that carries the band; a fanfare over its music's start. Each row
   (remake_sound_tables_pc.c, read from the player's files): a file, a member that plays with it, and that member's
   volume over the file's. A member that plays once (its sound archive says so) is laid over the start and then
   stops; the rest loop with the file. A battle's intro is laid over its music's start the same way
   (portRemakeMusicStreamOverlay): the music begins with 1.7 s of silence under the intro's last notes. */
#define STEMS_MAX 6
/* (the stems, the pieces' own volumes and the ducking come from remake_sound_tables_pc.c, read from the player's
   files: rsStem, rsFileVolume, rsDuckMusic, rsDuckKindsFor) */

/* the remake's name for the Switch Opus music file at path ("<dir>/BGM_X_opus.opus" -> "BGM_X") into base; 0: not
   one */
static int musicName(const char* path, char* base, size_t size) {
    char leaf[160];
    size_t n;
    static const char kTail[] = "_opus";
    if (splitName(leafName(path, leaf, sizeof(leaf)), base, size) != KIND_OPUS) {
        return 0;
    }
    n = strlen(base);
    if (n > sizeof(kTail) - 1 && strcasecmp(base + n - (sizeof(kTail) - 1), kTail) == 0) {
        base[n - (sizeof(kTail) - 1)] = '\0';
    }
    return 1;
}

/* the remake's volume for the music file at path, 1 when it has none */
static float fileVolume(const char* path) {
    char base[96];
    size_t i;
    if (!musicName(path, base, sizeof(base))) {
        return 1.f;
    }
    return rvDataLoad() ? rsFileVolume(base) : 1.f;
}


static volatile unsigned sDuckNow; /* (the kinds the remake's sounds fire now; set by the game thread) */

unsigned portRemakeDuckKindsFor(const char* sound) {
    size_t i;
    if (sound == NULL) {
        return 0;
    }
    return rvDataLoad() ? rsDuckKindsFor(sound) : 0;
}

void portRemakeMusicDuck(unsigned kinds) {
    if (kinds != sDuckNow && portMusicLogOn()) { /* (tools/port/audio_oracle.py's ducking check) */
        printf("[music log] duck kinds 0x%x (were 0x%x)\n", kinds, sDuckNow);
        portLogFlushSoon();
    }
    sDuckNow = kinds;
}

/* ---- Rogueport's town stems ----
   The town's five stems (A, B, C, D and the harbour's) start together and each one's volume follows where Mario is,
   over a fade. The street: A and B. Podley's (the inn's doors): C alone. The shops: D alone; out to the street A and
   B again, out of Westside Goods' back door to the back alley B alone. gor_00 after Fair Winds: the harbour stem
   alone. Door changes fade over TOWN_FADE_MS, a room's entry takes its state at once. C, D and the harbour stem play
   at their stem groups' volume, A and B at theirs. The back alley (A out, B on, over TOWN_FADE_MS; off: A and B on):
   in gor_01 and gor_02 it follows the game's own camera roads, front and back (gor_01 C_mae / C_oku, gor_02
   C_ground_ma / C_ground_ok: mae front, oku back: kTownCurves). gor_03: rolling out of the Toads' house into the
   alley (the game's door_data_04_roll) turns it on, rolling into the Koopas' house (door_data_03_roll) off. The
   lottery board's dips (A and B to a volume, C and D out) and the bar quest's (stem C to 0.5 and back) come from the
   room scripts (portEvtRemakeTown). Not here yet: gor_03's alley camera (which of the game's curves is the alley
   needs a look in the game). The stems' file names are keys (port/remake_names.h). */
enum { TOWN_A, TOWN_B, TOWN_C, TOWN_D, TOWN_HARBOR, TOWN_STEMS };
#define TOWN_FADE_MS 1650.f
#define KEEP -1.f
static const char* const kTownFile[TOWN_STEMS] = {"#he03a73a4ee66f031", "#he03a70a4ee66eb18", "#he03a71a4ee66eccb",
                                                  "#he03a76a4ee66f54a", "#h92eed9279d0e9362"};
static const float kTownField[TOWN_STEMS] = {1.f, 1.f, 0.f, 0.f, 0.f};
/* (the remake's sound tables' volumes for the town, A's own and B's over A's: it plays at them until they are read) */
static const float kTownLateVolA = 0.833f, kTownLateVolB = 1.2f;
static const float kTownHarbor[TOWN_STEMS] = {0.f, 0.f, 0.f, 0.f, 1.f};
/* the game's house doors (their map objects) and the stems' states in and out: gor_01's item shop (house 02
   downstairs) and badge shop (upstairs), Podley's (house 03, both floors), gor_03's Westside Goods (the street and
   the back alley) */
static const struct {
    const char* map;
    const char* door;
    float in[TOWN_STEMS], out[TOWN_STEMS];
} kTownDoors[] = {
    {"gor_01", "S_ie_02_f1_doa", {0.f, 0.f, KEEP, 1.f, KEEP}, {1.f, 1.f, KEEP, 0.f, KEEP}},
    {"gor_01", "S_ie_02_f2_doaD", {0.f, 0.f, KEEP, 1.f, KEEP}, {1.f, 1.f, KEEP, 0.f, KEEP}},
    {"gor_01", "S_ie_03_f1_doa", {0.f, 0.f, 1.f, KEEP, KEEP}, {1.f, 1.f, 0.f, KEEP, KEEP}},
    {"gor_01", "S_ie_03_f21_doa", {0.f, 0.f, 1.f, KEEP, KEEP}, {1.f, 1.f, 0.f, KEEP, KEEP}},
    {"gor_03", "S_i01_doa_m", {0.f, 0.f, KEEP, 1.f, KEEP}, {1.f, 1.f, KEEP, 0.f, KEEP}},
    {"gor_03", "S_i01_doa_o", {0.f, 0.f, KEEP, 1.f, KEEP}, {0.f, 1.f, KEEP, 0.f, KEEP}},
    /* (the roll doors, by their hit: they share their houses' map objects) out of the Toads' house into the alley:
       the back alley on; in from it to the Koopas': off) */
    {"gor_03", "A_ie_04_rol", {KEEP, KEEP, KEEP, KEEP, KEEP}, {0.f, 1.f, KEEP, KEEP, KEEP}},
    {"gor_03", "A_ie_03_rol", {1.f, 1.f, KEEP, KEEP, KEEP}, {KEEP, KEEP, KEEP, KEEP, KEEP}},
};
/* the back alley by the camera's road curve (1 on, 0 off; the others keep it) */
static const struct {
    const char* map;
    const char* curve;
    int ura;
} kTownCurves[] = {
    {"gor_01", "C_oku", 1},       {"gor_01", "C_mae", 0},       {"gor_01", "C_mae_02", 0},
    {"gor_02", "C_ground_ok", 1}, {"gor_02", "C_ground_ma", 0}, {"gor_02", "C_ground_mi", 0},
};
static const float kTownUraOn[TOWN_STEMS] = {0.f, 1.f, KEEP, KEEP, KEEP};
static const float kTownUraOff[TOWN_STEMS] = {1.f, 1.f, KEEP, KEEP, KEEP};
static volatile float sTownWant[TOWN_STEMS] = {1.f, 1.f, 0.f, 0.f, 0.f};
static volatile float sTownFadeMs;
static volatile unsigned sTownSerial = 1; /* (bumped after each change; a stream catches up when it differs) */
static char sTownDoor[32], sTownHit[32];

static void townSet(const float* v, float fadeMs) {
    int i;
    for (i = 0; i < TOWN_STEMS; i++) {
        if (v[i] >= 0.f) {
            sTownWant[i] = v[i];
        }
    }
    sTownFadeMs = fadeMs;
    __atomic_add_fetch(&sTownSerial, 1u, __ATOMIC_RELEASE);
    if (portMusicLogOn()) {
        printf("[remake] town stems: A %.2f, B %.2f, C %.2f, D %.2f, harbour %.2f over %.0f ms\n",
               (double)sTownWant[TOWN_A], (double)sTownWant[TOWN_B], (double)sTownWant[TOWN_C],
               (double)sTownWant[TOWN_D], (double)sTownWant[TOWN_HARBOR], (double)fadeMs);
        portLogFlushSoon();
    }
}

void portRemakeMusicDoor(const char* mapobj, const char* hit) {
    snprintf(sTownDoor, sizeof(sTownDoor), "%s", mapobj != NULL ? mapobj : "");
    snprintf(sTownHit, sizeof(sTownHit), "%s", hit != NULL ? hit : "");
}

static int sTownHarborNow; /* (the room plays the harbour stem alone) */

void portRemakeMusicTownFrame(const char* room, int in, int fairWinds, const char* curve) {
    static char map[16], road[32];
    static int inside, ura;
    const char* now = room != NULL ? room : "";
    const char* bar;
    size_t i;
    /* (the curve's own name: the file's are "|MarioSt_CameraRoad|C_oku") */
    curve = curve != NULL ? curve : "";
    bar = strrchr(curve, '|');
    curve = bar != NULL ? bar + 1 : curve;
    if (strncmp(now, map, sizeof(map)) != 0) {
        snprintf(map, sizeof(map), "%s", now);
        snprintf(road, sizeof(road), "%s", curve);
        inside = in;
        ura = 0;
        sTownHarborNow = strcmp(map, "gor_00") == 0 && fairWinds;
        townSet(sTownHarborNow ? kTownHarbor : kTownField, 0.f);
        return;
    }
    if (strncmp(curve, road, sizeof(road)) != 0) {
        static int log = -1;
        if (log < 0) {
            log = getenv("TTYD_MUSIC_LOG") != NULL && getenv("TTYD_MUSIC_LOG")[0] != '\0';
        }
        snprintf(road, sizeof(road), "%s", curve);
        if (log && strncmp(map, "gor_", 4) == 0) { /* (tests: which of the room's camera roads the camera is on) */
            printf("[remake] town: %s camera road %s%s\n", map, curve, in ? " (inside)" : "");
            portLogFlushSoon();
        }
        for (i = 0; !in && i < sizeof(kTownCurves) / sizeof(kTownCurves[0]); i++) {
            if (strcmp(map, kTownCurves[i].map) == 0 && strcmp(curve, kTownCurves[i].curve) == 0) {
                if (kTownCurves[i].ura != ura) { /* (PlayerControlMaeOku_Core: only a change) */
                    ura = kTownCurves[i].ura;
                    townSet(ura ? kTownUraOn : kTownUraOff, TOWN_FADE_MS);
                    if (log) {
                        printf("[remake] town: back alley %s (%s)\n", ura ? "on" : "off", curve);
                        portLogFlushSoon();
                    }
                }
                break;
            }
        }
    }
    if (in == inside) {
        return;
    }
    inside = in;
    for (i = 0; i < sizeof(kTownDoors) / sizeof(kTownDoors[0]); i++) {
        if (strcmp(map, kTownDoors[i].map) == 0 &&
            (strcmp(sTownDoor, kTownDoors[i].door) == 0 || strcmp(sTownHit, kTownDoors[i].door) == 0)) {
            const float* v = in ? kTownDoors[i].in : kTownDoors[i].out;
            townSet(v, TOWN_FADE_MS);
            if (v[TOWN_A] >= 0.f || v[TOWN_B] >= 0.f) {
                ura = v[TOWN_A] == 0.f && v[TOWN_B] > 0.f; /* (the street or the alley, as the doors leave it) */
            }
            return;
        }
    }
}

/* CALL(portEvtRemakeTown, PORT_TOWN_*, FLOAT(volume), fade ms) from the town's room scripts:
   PORT_TOWN_FIELD_VOLUME sets A and B, or the harbour stem at gor_00 after Fair Winds, to the volume, the others
   out; PORT_TOWN_STEM_C sets stem C's volume over the fade */
int portEvtRemakeTown(EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int kind = evtGetValue(event, args[0]);
    const float vol = evtGetFloat(event, args[1]);
    const float fade = (float)evtGetValue(event, args[2]);
    float v[TOWN_STEMS];
    int k;
    (void)isFirstCall;
    for (k = 0; k < TOWN_STEMS; k++) {
        v[k] = KEEP;
    }
    if (kind == PORT_TOWN_FIELD_VOLUME) {
        for (k = 0; k < TOWN_STEMS; k++) {
            v[k] = 0.f;
        }
        if (sTownHarborNow) {
            v[TOWN_HARBOR] = vol;
        } else {
            v[TOWN_A] = v[TOWN_B] = vol;
        }
    } else if (kind == PORT_TOWN_STEM_C) {
        v[TOWN_C] = vol;
    }
    townSet(v, fade);
    return EVT_RETURN_DONE;
}

typedef struct Stream {
    NxOpus* opus;
    NxAudio* nx;
    NxOpus* stem[STEMS_MAX]; /* (the others, mixed in at the same frame) */
    float stemVol[STEMS_MAX]; /* (each one's gain in the mix: its own volume) */
    unsigned char stemOnce[STEMS_MAX]; /* (laid over the start: stops at its end, or at a seek back) */
    char stemName[STEMS_MAX][64]; /* (each one's file name, for the audit: TTYD_REMAKE_MUSIC_AUDIT) */
    int stems;
    unsigned pos; /* the file's frame */
    int rate;
    short* stemBuf;
    int* stemAcc;
    int stemBufFrames;
    float ownVol; /* (the file's own volume) */
    float ownVolFrom;
    int ownVolFade, ownVolFadeLen;
    int duck;     /* (the remake's duck kind for this file, -1 none: rsDuckMusic) */
    float duckVol, duckFadeMs, duckBackMs; /* (its volume, fade and the way back's fade) */
    float duckGain; /* (where its duck is now: 1 none) */
    int town;     /* (Rogueport's town music: the file is its stem A and the stems its other four) */
    signed char townOf[STEMS_MAX]; /* (each stem's TOWN_*, -1 none) */
    float townGain[TOWN_STEMS], townFrom[TOWN_STEMS], townTo[TOWN_STEMS];
    unsigned townPos, townLen, townSerial; /* (the fade's frame and length; sTownSerial it follows) */
    int stemSkip[STEMS_MAX]; /* (frames of the next block before a stem taken late comes in) */
    int stemFade[STEMS_MAX], stemFadeLen[STEMS_MAX]; /* (smooth 150 ms ramp on late-stem entry) */
    float stemVolFrom[STEMS_MAX]; /* (a stem opened before the tables, at the table's volume once they are: */
    int stemVolFade[STEMS_MAX], stemVolFadeLen[STEMS_MAX]; /*  eased from here over the same 150 ms) */
    /* Opened before the remake's sound tables were read (a fresh user folder: their names are built on a thread
       from the remake's files, 15 s and more), the file had no table stems, volume or duck: Rogueport's town opened
       on its A stem's 2.6 s of silence (its B stem carries the start) and played on without B until the next track.
       They come late: the game thread opens and seeks them once the tables are there (lateStems), a little ahead of
       where the file plays, and offers them; the mixer takes them at that frame (stemsTake), no file opened or
       sought on the audio thread. */
    int late;               /* (game thread) 1 waiting for the tables, 2 offered, 0 none */
    unsigned lateAge, lateTries;
    char lateFile[PATH_MAX_LEN];
    NxOpusInfo lateOwn;
    int offer;              /* (atomic) 0 none, 1 offered, 2 taken by the mixer, 3 refused: its frame had passed */
    unsigned offerAt;       /* the file's frame the offered stems are at */
    int offerN;
    int offerSetN; /* (stems already playing whose table volume differs: stem offerSetAt[i] to offerSetVol[i]) */
    int offerSetAt[STEMS_MAX];
    float offerSetVol[STEMS_MAX];
    NxOpus* offerStem[STEMS_MAX];
    float offerVol[STEMS_MAX];
    unsigned char offerOnce[STEMS_MAX];
    signed char offerTown[STEMS_MAX];
    float offerOwnVol;
    int offerDuck;
    float offerDuckVol, offerDuckFadeMs, offerDuckBackMs;
} Stream;

/* the town's stem gains now (at the fade's frame pos), into g */
static void townAt(const Stream* s, unsigned pos, float* g) {
    int k;
    for (k = 0; k < TOWN_STEMS; k++) {
        g[k] = pos >= s->townLen ? s->townTo[k]
                                 : s->townFrom[k] + (s->townTo[k] - s->townFrom[k]) * (float)pos / (float)s->townLen;
    }
}

/* (mixer) a change of sTownWant: from where the gains are, toward it over its fade */
static void townFollow(Stream* s) {
    const unsigned serial = __atomic_load_n(&sTownSerial, __ATOMIC_ACQUIRE);
    int k;
    if (!s->town || serial == s->townSerial) {
        return;
    }
    s->townSerial = serial;
    townAt(s, s->townPos, s->townGain);
    for (k = 0; k < TOWN_STEMS; k++) {
        s->townFrom[k] = s->townGain[k];
        s->townTo[k] = sTownWant[k];
    }
    s->townPos = 0;
    s->townLen = (unsigned)(sTownFadeMs * (float)(s->rate > 0 ? s->rate : 48000) / 1000.f);
}

/* the file's duck (rsDuckMusic), if its sounds fire it: its gain eased toward the rule's volume over the rule's fade,
   and back to 1 over the way back's */
static void duckApply(Stream* s, short* out, int frames) {
    int i;
    float target, step;
    if (s->duck < 0 || frames <= 0) {
        return;
    }
    if (sDuckNow & (1u << s->duck)) {
        target = s->duckVol;
        step = s->duckFadeMs;
    } else {
        target = 1.f;
        step = s->duckBackMs;
    }
    if (s->duckGain == 1.f && target == 1.f) {
        return;
    }
    /* (per frame: the whole distance, 1 - volume, over the fade) */
    step = step > 0.f ? (1.f - s->duckVol) * 1000.f / (step * (float)(s->rate > 0 ? s->rate : 48000))
                      : 1.f;
    for (i = 0; i < frames; i++) {
        if (s->duckGain < target) {
            s->duckGain = s->duckGain + step > target ? target : s->duckGain + step;
        } else if (s->duckGain > target) {
            s->duckGain = s->duckGain - step < target ? target : s->duckGain - step;
        }
        out[i * 2] = (short)((float)out[i * 2] * s->duckGain);
        out[i * 2 + 1] = (short)((float)out[i * 2 + 1] * s->duckGain);
    }
}

/* the remake's duck for the music file at path into s (s->duck its kind, -1 none) */
static void duckFor(Stream* s, const char* path) {
    char base[96];
    int kind;
    s->duck = -1;
    if (musicName(path, base, sizeof(base)) && rvDataLoad() &&
        rsDuckMusic(base, &kind, &s->duckVol, &s->duckFadeMs, &s->duckBackMs) && kind >= 0 && kind < 32) {
        s->duck = kind;
        if (portMusicLogOn()) {
            printf("[music log] %s ducks: kind %d, to %.3f over %.0f ms, back over %.0f ms\n", base, kind,
                   (double)s->duckVol, (double)s->duckFadeMs, (double)s->duckBackMs);
            portLogFlushSoon();
        }
    }
}

static int sStemsOffering; /* (lateOffer is opening a stream's late stems: logged as taken, not as opened) */

/* member's file opened beside file (its folder's <member>_opus.opus) into s at gain vol;
   once: laid over the start (else the remake's sound archive says whether it plays once). 1: added */
static int stemAdd(Stream* s, const char* path, int once, float vol, const NxOpusInfo* own) {
    char why[160];
    NxOpusInfo oi;
    NxOpus* o;
    if (s->stems >= STEMS_MAX) {
        return 0;
    }
    path = realPath(path);
    o = portNxOpusOpen(openRead(path), &oi, why, sizeof(why));
    if (o == NULL) {
        return 0;
    }
    if (oi.rate != own->rate) {
        portNxOpusClose(o);
        return 0;
    }
    if (!once && !oi.hasLoop) {
        PortRemakeStreamInfo mi;
        memset(&mi, 0, sizeof(mi));
        mi.length = oi.length;
        archiveLoop(path, &mi);
        once = mi.once;
    }
    s->stemVol[s->stems] = vol;
    s->stemOnce[s->stems] = (unsigned char)(once != 0);
    s->townOf[s->stems] = -1;
    {
        char leaf[160];
        snprintf(s->stemName[s->stems], sizeof(s->stemName[0]), "%s", leafName(path, leaf, sizeof(leaf)));
    }
    s->stem[s->stems++] = o;
    if (portMusicLogOn() && !sStemsOffering) {
        /* (tests: the audio oracle's reference for the music is the file and these, each fit at its own gain; a
           stream opened before the tables were read logs the stems it opens now too (the town's own, the harbour's
           among them: unlogged, the harbour read as music no reference explained), not those offered later) */
        printf("[music log]   its stem: %s\n", path);
        portLogFlushSoon();
    }
    return 1;
}

/* name[0..n)'s TOWN_*, -1 not one of the town's stems */
static int townIndex(const char* name, size_t n) {
    char one[96];
    int k;
    snprintf(one, sizeof(one), "%.*s", (int)(n < sizeof(one) ? n : sizeof(one) - 1), name);
    for (k = 0; k < TOWN_STEMS; k++) {
        const char* f = rtNameOf(kTownFile[k]);
        if (rtNameHasKey(f) ? rtNameEq(kTownFile[k], one) : strlen(f) == n && strncasecmp(name, f, n) == 0) {
            return k;
        }
    }
    return -1;
}

/* name[0..n) as the log gives a remake file's name: its key (port/remake_names.h; rows match the keys) */
static const char* stemKey(const char* name, size_t n, char out[20]) {
    char one[96];
    snprintf(one, sizeof(one), "%.*s", (int)(n < sizeof(one) ? n : sizeof(one) - 1), name);
    if (strlen(one) == 18 && rtNameHasKey(one)) {
        memcpy(out, one, 19);
        return out;
    }
    return rtNameKey(one, out);
}

/* member's file beside file (dir: the length of its folder's part): the folder's Opus file named "<member>_opus"
   (any folder of it, any case: an Android document URI's sibling can't be spelled from its own), else
   "<folder>/<member>_opus.opus"; 1 with its path in out */
static int stemPath(const char* file, size_t dir, const char* member, char* out, size_t size) {
    char want[128];
    int i;
    if (rtNameHasKey(member)) {
        /* (a town stem's key, its name not known yet (a fresh user folder: the names are still being made): the
           folder's Opus file whose name, less its "_opus", the key stands for) */
        for (i = 0; i < sCount; i++) {
            const size_t len = strlen(sTracks[i].name);
            if (sTracks[i].playable && sTracks[i].format == KIND_OPUS && sTracks[i].offset == 0 && len > 5 &&
                len - 5 < sizeof(want) && strcasecmp(sTracks[i].name + len - 5, "_opus") == 0) {
                snprintf(want, sizeof(want), "%.*s", (int)(len - 5), sTracks[i].name);
                if (rtNameEq(member, want)) {
                    return snprintf(out, size, "%s", sTracks[i].path) < (int)size;
                }
            }
        }
        return 0;
    }
    snprintf(want, sizeof(want), "%s_opus", member);
    for (i = 0; i < sCount; i++) {
        if (sTracks[i].playable && sTracks[i].format == KIND_OPUS && sTracks[i].offset == 0 &&
            strcasecmp(sTracks[i].name, want) == 0) {
            return snprintf(out, size, "%s", sTracks[i].path) < (int)size;
        }
    }
    if (strncmp(file, "content://", 10) == 0 || dir >= size) {
        return 0;
    }
    return snprintf(out, size, "%.*s%s_opus.opus", (int)dir, file, member) < (int)size;
}

static void lateAdd(Stream* s);

/* the stems of file (the remake's table's, and Rogueport's town's own four) opened into s. lateOnly: the table's
   alone, for a stream opened before the tables were read (lateStems) */
static void stemsOpenAs(Stream* s, const char* file, const NxOpusInfo* own, int lateOnly, int needTown) {
    char base[96], path[PATH_MAX_LEN], names[200], leaf[160];
    const char* slash = strrchr(file, '/');
    const char* back = strrchr(file, '\\');
    const char* name;
    size_t n, dir;
    int k, tables;
    static const char kTail[] = "_opus";
    s->ownVol = fileVolume(file);
    if (back != NULL && (slash == NULL || back > slash)) {
        slash = back;
    }
    name = slash != NULL ? slash + 1 : file;
    dir = (size_t)(name - file);
    if (splitName(leafName(file, leaf, sizeof(leaf)), base, sizeof(base)) != KIND_OPUS) {
        return;
    }
    n = strlen(base);
    if (n <= sizeof(kTail) - 1 || strcasecmp(base + n - (sizeof(kTail) - 1), kTail) != 0) {
        return;
    }
    n -= sizeof(kTail) - 1; /* base[0..n): the name without its "_opus" */
    names[0] = '\0';
    tables = rvDataLoad(); /* (asked once: they can come in on their own thread at any moment) */
    if (!tables && rvDataFailed() && !sStemsNote) {
        /* (no sound data in the folder: a stream folder alone. The pieces the remake plays in stems play their
           first part only; said once a run, in the log and on screen) */
        sStemsNote = 1;
        sStemsNoteFrames = 600; /* 10 s */
        printf("[remake] music stems: none (the remake's sound data, sound/data, isn't in the folder: pick the sound "
               "folder or one above it); said on screen\n");
        portLogFlushSoon();
    }
    if (!s->late && !tables) {
        /* (the tables aren't read yet: its table stems, volume and duck come when they are) */
        s->late = 1;
        snprintf(s->lateFile, sizeof(s->lateFile), "%s", file);
        s->lateOwn = *own;
        lateAdd(s);
    }
    for (k = 0; tables && k < rsStemCount(); k++) {
        const char* member;
        float volume;
        const char* stemFile = rsStem(k, &member, &volume);
        if (stemFile == NULL || strlen(stemFile) != n || strncasecmp(base, stemFile, n) != 0 ||
            !stemPath(file, dir, member, path, sizeof(path))) {
            continue;
        }
        if (stemAdd(s, path, 0, volume * s->ownVol, own)) {
            char key[20];
            snprintf(names + strlen(names), sizeof(names) - strlen(names), "%s%s%s", names[0] ? ", " : "",
                     stemKey(member, strlen(member), key), s->stemOnce[s->stems - 1] ? " (over its start)" : "");
            s->townOf[s->stems - 1] = (signed char)townIndex(member, strlen(member));
        }
    }
    if (townIndex(base, n) == TOWN_A && needTown) {
        int k, haveB = 0;
        s->town = 1;
        for (k = 0; k < s->stems; k++) {
            haveB |= s->townOf[k] == TOWN_B;
        }
        if (!haveB && !lateOnly) {
            /* (the tables aren't read yet, or were read without the music's (the cache 0.6.0 wrote before the
               remake's names were made, read back by 0.7.0: a tester heard the lead line alone, "instruments
               missing", A being silent for bars at a time): the street's B stem, which carries the town's start under
               A's 2.6 s of silence, plays from the open at the volumes the tables give, so the street never goes
               quiet. Tables read later correct it when they say otherwise) */
            if (!tables || rsStemCount() == 0) {
                s->ownVol = kTownLateVolA;
            }
            if (stemPath(file, dir, rtNameOf(kTownFile[TOWN_B]), path, sizeof(path)) &&
                stemAdd(s, path, 0, kTownLateVolB * s->ownVol, own)) {
                s->townOf[s->stems - 1] = (signed char)TOWN_B;
                snprintf(names + strlen(names), sizeof(names) - strlen(names), "%s%s", names[0] ? ", " : "",
                         kTownFile[TOWN_B]);
            }
        }
        for (k = TOWN_C; k < TOWN_STEMS; k++) { /* (the stems that start with the street's two) */
            if (stemPath(file, dir, rtNameOf(kTownFile[k]), path, sizeof(path)) && stemAdd(s, path, 0, 1.f, own)) {
                s->townOf[s->stems - 1] = (signed char)k;
                snprintf(names + strlen(names), sizeof(names) - strlen(names), "%s%s", names[0] ? ", " : "",
                         kTownFile[k]); /* (its key) */
            }
        }
        /* (its state now, at once: a room's entry has no fade) */
        s->townSerial = __atomic_load_n(&sTownSerial, __ATOMIC_ACQUIRE);
        for (k = 0; k < TOWN_STEMS; k++) {
            s->townGain[k] = s->townFrom[k] = s->townTo[k] = sTownWant[k];
        }
        s->townPos = s->townLen = 0;
    }
    if (s->stems > 0) {
        char key[20];
        printf("[remake] music: %s (volume %.3f) with %s%s\n", stemKey(base, n, key), s->ownVol, names,
               lateOnly ? " (late: the tables were read after it opened)" : "");
        portLogFlushSoon();
    }
}

static void stemsOpen(Stream* s, const char* file, const NxOpusInfo* own) {
    stemsOpenAs(s, file, own, 0, 1);
}

/* ---- Stems that come late (the game thread offers, the mixer takes) ---- */

#define LATE_MAX 8
static Stream* sLate[LATE_MAX]; /* the streams waiting for the tables or with stems offered (under sLateLock: a
                                   stream can be closed on the audio thread, an intro's at its end) */
static int sLateCount;
static char sLateLock;
#define LATE_LOCK() while (__atomic_test_and_set(&sLateLock, __ATOMIC_ACQUIRE)) {}
#define LATE_UNLOCK() __atomic_clear(&sLateLock, __ATOMIC_RELEASE)

static void lateAdd(Stream* s) {
    int i;
    LATE_LOCK();
    for (i = 0; i < LATE_MAX; i++) {
        if (sLate[i] == NULL) {
            sLate[i] = s;
            __atomic_add_fetch(&sLateCount, 1, __ATOMIC_ACQ_REL);
            LATE_UNLOCK();
            return;
        }
    }
    LATE_UNLOCK();
    s->late = 0; /* (no room: as before, the next track has them) */
}

/* (under sLateLock) */
static void lateDrop(Stream* s) {
    int i;
    for (i = 0; i < LATE_MAX; i++) {
        if (sLate[i] == s) {
            sLate[i] = NULL;
            __atomic_sub_fetch(&sLateCount, 1, __ATOMIC_ACQ_REL);
        }
    }
    s->late = 0;
}

/* (game thread) the offered stems taken back (withdrawn or refused): closed */
static void offerClose(Stream* s) {
    int i;
    for (i = 0; i < s->offerN; i++) {
        if (s->offerStem[i] != NULL) {
            portNxOpusClose(s->offerStem[i]);
            s->offerStem[i] = NULL;
        }
    }
    s->offerN = 0;
    s->offerSetN = 0;
}

/* (game thread) a late stream's table stems opened and sought to a frame a little ahead of where it plays */
static void lateOffer(Stream* s) {
    Stream* t = calloc(1, sizeof(Stream));
    const unsigned pos = __atomic_load_n(&s->pos, __ATOMIC_ACQUIRE);
    const unsigned lead = (unsigned)(s->rate > 0 ? s->rate : 48000) * (1u + s->lateTries) / 4u; /* (0.25 s, more each try) */
    int i, n = 0;
    if (t == NULL) {
        lateDrop(s);
        return;
    }
    t->late = 1;
    t->duck = -1;
    {
        int hasTown = 0;
        for (i = 0; i < s->stems; i++) {
            if (s->townOf[i] >= TOWN_C) {
                hasTown = 1;
                break;
            }
        }
        sStemsOffering = 1;
        stemsOpenAs(t, s->lateFile, &s->lateOwn, 1, !hasTown);
        sStemsOffering = 0;
    }
    duckFor(t, s->lateFile);
    s->offerAt = pos + lead;
    s->offerSetN = 0;
    for (i = 0; i < t->stems; i++) {
        int dup = 0, j;
        if (t->stem[i] == NULL) {
            continue;
        }
        if (t->townOf[i] >= 0) {
            for (j = 0; j < s->stems; j++) {
                if (s->townOf[j] == t->townOf[i]) {
                    /* (playing since the open (the street's B before the tables): kept, never opened twice; at the
                       table's volume if it differs) */
                    dup = 1;
                    if (fabsf(s->stemVol[j] - t->stemVol[i]) > 0.0005f && s->offerSetN < STEMS_MAX) {
                        s->offerSetAt[s->offerSetN] = j;
                        s->offerSetVol[s->offerSetN++] = t->stemVol[i];
                    }
                    break;
                }
            }
        }
        if (dup || !portNxOpusSeek(t->stem[i], s->offerAt)) {
            portNxOpusClose(t->stem[i]); /* (already open or laid over the start, already over: as a seek past it) */
            continue;
        }
        s->offerStem[n] = t->stem[i];
        s->offerVol[n] = t->stemVol[i];
        s->offerOnce[n] = t->stemOnce[i];
        s->offerTown[n] = t->townOf[i];
        n++;
    }
    s->offerN = n;
    s->offerOwnVol = t->ownVol;
    s->offerDuck = t->duck;
    s->offerDuckVol = t->duckVol;
    s->offerDuckFadeMs = t->duckFadeMs;
    s->offerDuckBackMs = t->duckBackMs;
    free(t->stemBuf);
    free(t->stemAcc);
    free(t);
    if (n == 0 && s->offerSetN == 0 && fabsf(s->offerOwnVol - s->ownVol) <= 0.0005f && s->offerDuck < 0) {
        lateDrop(s); /* (nothing it lacked) */
        return;
    }
    s->lateAge = 0;
    s->late = 2;
    __atomic_store_n(&s->offer, 1, __ATOMIC_RELEASE);
}

void portRemakeMusicLateStems(void) {
    int i, ready;
    if (__atomic_load_n(&sLateCount, __ATOMIC_ACQUIRE) == 0) {
        return;
    }
    ready = rvDataLoad(); /* (outside the lock: the tables are read here the first time) */
    LATE_LOCK();
    for (i = 0; i < LATE_MAX; i++) {
        Stream* s = sLate[i];
        int st, one = 1;
        if (s == NULL) {
            continue;
        }
        st = __atomic_load_n(&s->offer, __ATOMIC_ACQUIRE);
        if (s->late == 2) {
            if (st == 4) {
                continue; /* (mixer is mid-copy in stemsTake) */
            }
            if (st == 2) {
                if (portMusicLogOn()) {
                    printf("[music log] its late stems: %d taken at its frame %u (the tables were read after it "
                           "opened)\n", s->offerN, s->offerAt);
                    portLogFlushSoon();
                }
                s->offerN = 0;
                __atomic_store_n(&s->offer, 0, __ATOMIC_RELEASE);
                lateDrop(s);
            } else if (st == 3 || ++s->lateAge > 120) {
                /* (its frame passed before the mixer saw them, or not reached in 2 s: a loop went back past it.
                   Taken back, and offered again further ahead) */
                if (st == 3 || __atomic_compare_exchange_n(&s->offer, &one, 0, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
                    __atomic_store_n(&s->offer, 0, __ATOMIC_RELEASE);
                    offerClose(s);
                    s->late = ++s->lateTries < 6 ? 1 : 0;
                    if (!s->late) {
                        lateDrop(s);
                    }
                }
            }
            continue;
        }
        if (s->late == 1 && ready) {
            lateOffer(s);
        }
    }
    LATE_UNLOCK();
}

/* (mixer) offered stems taken when this block reaches their frame: each comes in at its frame within the block */
static void stemsTake(Stream* s, int frames) {
    int one = 1, i;
    if (s->offerAt < s->pos) {
        __atomic_compare_exchange_n(&s->offer, &one, 3, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE);
        return;
    }
    if (s->offerAt >= s->pos + (unsigned)frames ||
        !__atomic_compare_exchange_n(&s->offer, &one, 4, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        return;
    }
    const int ramp = (s->rate > 0 ? s->rate : 48000) * 150 / 1000;
    for (i = 0; i < s->offerN; i++) {
        if (s->stems >= STEMS_MAX) {
            portNxOpusClose(s->offerStem[i]);
            s->offerStem[i] = NULL;
            continue;
        }
        s->stem[s->stems] = s->offerStem[i];
        s->stemVol[s->stems] = s->offerVol[i]; /* (the table's volume times the file's own, as at an open) */
        s->stemOnce[s->stems] = s->offerOnce[i];
        s->townOf[s->stems] = s->offerTown[i];
        s->stemSkip[s->stems] = (int)(s->offerAt - s->pos);
        s->stemFadeLen[s->stems] = ramp;
        s->stemFade[s->stems] = ramp;
        s->stems++;
        s->offerStem[i] = NULL;
    }
    for (i = 0; i < s->offerSetN; i++) {
        const int j = s->offerSetAt[i];
        if (j >= 0 && j < s->stems) {
            s->stemVolFrom[j] = s->stemVol[j];
            s->stemVol[j] = s->offerSetVol[i];
            s->stemVolFadeLen[j] = ramp;
            s->stemVolFade[j] = ramp;
        }
    }
    s->offerSetN = 0;
    if (s->offerOwnVol != s->ownVol) {
        s->ownVolFrom = s->ownVol;
        s->ownVol = s->offerOwnVol;
        s->ownVolFadeLen = ramp;
        s->ownVolFade = ramp;
    }
    if (s->offerDuck >= 0) {
        s->duckVol = s->offerDuckVol;
        s->duckFadeMs = s->offerDuckFadeMs;
        s->duckBackMs = s->offerDuckBackMs;
        s->duck = s->offerDuck;
    }
    __atomic_store_n(&s->offer, 2, __ATOMIC_RELEASE);
}

int portRemakeMusicStreamOverlay(void* stream, const char* path) {
    Stream* s = (Stream*)stream;
    NxOpusInfo own;
    if (s == NULL || s->opus == NULL || s->pos != 0) {
        return 0;
    }
    memset(&own, 0, sizeof(own));
    own.rate = s->rate;
    path = realPath(path);
    return stemAdd(s, path, 1, fileVolume(path), &own);
}

/* The remake mixes in floating point with headroom; summed stems or a loud piece (a boss theme at 1.46) can pass
   a 16-bit sample's range, so the top 3 dB bends smoothly to full scale instead of clipping. */
static short softLimit(float v) {
    const float knee = 23197.f; /* (-3 dBFS) */
    const float room = 32767.f - knee;
    float a = v < 0.f ? -v : v;
    if (a > knee) {
        a = knee + room * tanhf((a - knee) / room);
    }
    return (short)(v < 0.f ? -a : a);
}

/* the members' frames mixed with out's (the file's own), each at its volume */
static void stemsMix(Stream* s, short* out, int frames) {
    int j, i;
    if (frames <= 0 || (s->stems == 0 && s->ownVol == 1.f && s->ownVolFade == 0)) {
        return;
    }
    if (s->stemBufFrames < frames) {
        short* b = realloc(s->stemBuf, sizeof(short) * 2u * (size_t)frames);
        int* acc = realloc(s->stemAcc, sizeof(int) * 2u * (size_t)frames);
        if (b != NULL) {
            s->stemBuf = b;
        }
        if (acc != NULL) {
            s->stemAcc = acc;
        }
        if (b == NULL || acc == NULL) {
            return;
        }
        s->stemBufFrames = frames;
    }
    /* (the town's: each stem's gain from where its fade is at this block's start to its end; the others 1) */
    float g0[TOWN_STEMS], g1[TOWN_STEMS];
    if (s->town) {
        townFollow(s);
        townAt(s, s->townPos, g0);
        s->townPos = s->townPos + (unsigned)frames < s->townLen ? s->townPos + (unsigned)frames : s->townLen;
        townAt(s, s->townPos, g1);
    }
    {
        const float a = s->town ? g0[TOWN_A] : 1.f, d = (s->town ? g1[TOWN_A] : 1.f) - a;
        for (i = 0; i < frames; i++) {
            float ov = s->ownVol;
            if (s->ownVolFade > 0) {
                const float t = 1.f - (float)s->ownVolFade / (float)s->ownVolFadeLen;
                ov = s->ownVolFrom + (s->ownVol - s->ownVolFrom) * t;
                s->ownVolFade--;
            }
            const float g = ov * (a + d * (float)i / (float)frames);
            s->stemAcc[i * 2] = (int)((float)out[i * 2] * g);
            s->stemAcc[i * 2 + 1] = (int)((float)out[i * 2 + 1] * g);
        }
    }
    for (j = 0; j < s->stems; j++) {
        int got;
        float a = 1.f, d = 0.f;
        if (s->stem[j] == NULL) {
            continue;
        }
        if (s->town && s->townOf[j] >= 0) {
            a = g0[s->townOf[j]];
            d = g1[s->townOf[j]] - a;
        }
        {
            const int sk = s->stemSkip[j]; /* (taken late: from its frame in this block) */
            if (sk >= frames) {
                s->stemSkip[j] -= frames;
                continue;
            }
            s->stemSkip[j] = 0;
            got = portNxOpusRead(s->stem[j], s->stemBuf, frames - sk); /* (a silent stem too: it keeps its place) */
            for (i = 0; i < got; i++) {
                float fg = s->stemVol[j];
                if (s->stemVolFade[j] > 0) { /* (the tables' volume for a stem opened before them, eased in) */
                    fg = s->stemVolFrom[j] +
                         (fg - s->stemVolFrom[j]) * (1.f - (float)s->stemVolFade[j] / (float)s->stemVolFadeLen[j]);
                    s->stemVolFade[j]--;
                }
                fg *= a + d * (float)(sk + i) / (float)frames;
                if (s->stemFade[j] > 0) {
                    fg *= 1.f - (float)s->stemFade[j] / (float)s->stemFadeLen[j];
                    s->stemFade[j]--;
                }
                s->stemAcc[(sk + i) * 2] += (int)((float)s->stemBuf[i * 2] * fg);
                s->stemAcc[(sk + i) * 2 + 1] += (int)((float)s->stemBuf[i * 2 + 1] * fg);
            }
            got += sk;
        }
        if (got < frames && s->stemOnce[j]) {
            portNxOpusClose(s->stem[j]); /* (laid over the start: done) */
            s->stem[j] = NULL;
        }
    }
    for (i = 0; i < frames * 2; i++) {
        out[i] = softLimit((float)s->stemAcc[i]);
    }
}

void* portRemakeMusicStreamOpen(const char* path, PortRemakeStreamInfo* info, char* why, size_t whySize) {
    const Track* t;
    Stream* s;
    char file[PATH_MAX_LEN];
    unsigned long offset = 0, size = 0;
    int format;
    memset(info, 0, sizeof(*info));
    if (!sScanned) {
        portRemakeMusicRescan(); /* (a save state's track, before anything looked at the folder) */
    }
    t = trackAt(path);
    snprintf(file, sizeof(file), "%s", t != NULL ? t->path : path);
    if (t == NULL && strncmp(path, ALIAS, sizeof(ALIAS) - 1) == 0) {
        snprintf(why, whySize, "%s", "it isn't in the folder now");
        return NULL;
    }
    if (t != NULL && t->format == KIND_PLAIN) {
        snprintf(why, whySize, "%s", "a WAV, OGG, FLAC or MP3 file (music_pc.c reads those)");
        return NULL;
    }
    if (t != NULL) {
        format = t->format;
        offset = t->offset;
        size = t->size;
        info->loopStart = t->loopStart;
        info->loopEnd = t->loopEnd;
        if (t->offset != 0) {
            char* sep = strrchr(file, ID_SEP);
            if (sep != NULL) {
                *sep = '\0';
            }
        }
    } else {
        char base[96], leaf[160];
        format = splitName(leafName(path, leaf, sizeof(leaf)), base, sizeof(base));
        if (strrchr(path, ID_SEP) != NULL) {
            snprintf(why, whySize, "%s", "its archive's sound isn't in the folder now");
            return NULL;
        }
    }
    s = calloc(1, sizeof(Stream));
    if (s == NULL) {
        snprintf(why, whySize, "%s", "out of memory");
        return NULL;
    }
    s->duck = -1;
    s->duckGain = 1.f;
    if (format == KIND_OPUS) {
        NxOpusInfo oi;
        s->opus = portNxOpusOpen(openRead(file), &oi, why, whySize);
        if (s->opus != NULL) {
            info->rate = oi.rate;
            info->length = oi.length;
            s->rate = oi.rate;
            if (oi.hasLoop) {
                info->loopStart = oi.loopStart;
                info->loopEnd = oi.loopEnd;
            } else if (info->loopEnd == 0) {
                /* (none of its own, the player's or a .txtp's: the remake's sound archive's, as the remake plays it) */
                archiveLoop(file, info);
                if (info->loopEnd == 0 && !info->once && (noSarTest() || soundArchive() == NULL)) {
                    foundLoopKnown(file, info->length, info); /* (no archive: the loop found from its sound before) */
                }
            }
            stemsOpen(s, file, &oi);
            duckFor(s, file);
            s->duckGain = 1.f;
        }
    } else {
        NxAudioInfo ni;
        s->nx = portNxAudioOpen(openRead(file), offset, size, &ni, why, whySize);
        if (s->nx != NULL) {
            info->rate = ni.rate;
            info->length = ni.length;
            if (ni.hasLoop) {
                info->loopStart = ni.loopStart;
                info->loopEnd = ni.loopEnd;
            }
        }
    }
    if (s->opus == NULL && s->nx == NULL) {
        free(s);
        return NULL;
    }
    /* (no loop of its own: remake_tracks.txt's or a .txtp's, set above, stays) */
    return s;
}

int portRemakeMusicStreamRead(void* stream, short* out, int frames) {
    Stream* s = (Stream*)stream;
    int n;
    if (s->opus == NULL) {
        return portNxAudioRead(s->nx, out, frames);
    }
    if (__atomic_load_n(&s->offer, __ATOMIC_ACQUIRE) == 1) {
        stemsTake(s, frames);
    }
    n = portNxOpusRead(s->opus, out, frames);
    stemsMix(s, out, n);
    duckApply(s, out, n);
    if (n > 0) {
        __atomic_store_n(&s->pos, s->pos + (unsigned)n, __ATOMIC_RELEASE);
    }
    return n;
}

int portRemakeMusicStreamSeek(void* stream, unsigned frame) {
    Stream* s = (Stream*)stream;
    int j;
    if (s->opus == NULL) {
        return portNxAudioSeek(s->nx, frame);
    }
    for (j = 0; j < s->stems; j++) {
        if (s->stem[j] == NULL) {
            continue;
        }
        if (s->stemOnce[j] && frame < s->pos) {
            /* (laid over the start: a loop back, never heard again; a Think layer's swap goes forward) */
            portNxOpusClose(s->stem[j]);
            s->stem[j] = NULL;
            continue;
        }
        s->stemSkip[j] = 0;
        if (!portNxOpusSeek(s->stem[j], frame) && s->stemOnce[j]) {
            /* past its end: done, as if it had played there. Left where it was, it started over (a first strike's
               battle intro heard again when the Think layer first came in, after the intro had ended) */
            if (portMusicLogOn()) {
                printf("[music log] a part laid over the music's start is over at its frame %u (a seek past it)\n",
                       frame);
                portLogFlushSoon();
            }
            portNxOpusClose(s->stem[j]);
            s->stem[j] = NULL;
        }
    }
    s->pos = frame;
    return portNxOpusSeek(s->opus, frame);
}

void portRemakeMusicStreamClose(void* stream) {
    Stream* s = (Stream*)stream;
    if (s == NULL) {
        return;
    }
    LATE_LOCK();
    if (s->late) {
        int one = 1;
        /* (offered stems the mixer never took are closed here) */
        if (__atomic_compare_exchange_n(&s->offer, &one, 0, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE) ||
            __atomic_load_n(&s->offer, __ATOMIC_ACQUIRE) == 3) {
            offerClose(s);
        }
        lateDrop(s);
    }
    LATE_UNLOCK();
    if (s->opus != NULL) {
        portNxOpusClose(s->opus);
    }
    if (s->nx != NULL) {
        portNxAudioClose(s->nx);
    }
    while (s->stems > 0) {
        if (s->stem[--s->stems] != NULL) {
            portNxOpusClose(s->stem[s->stems]);
        }
    }
    free(s->stemBuf);
    free(s->stemAcc);
    free(s);
}

/* ---- The audit (tools/port/remake_music_audit.py, the remake_music_audit row) ----
   TTYD_REMAKE_MUSIC_AUDIT=<file>: once the folder is scanned and the sound tables are read (or can't be), every remake
   music file of the folder (the remake's own BGM_ Opus files, not its original-sound set) is opened as a track plays
   it, and what would be mixed is written, a line each: its name, its loop (start, end, 0 none), once, its own volume
   and every file mixed with it (name:gain, "+once" laid over the start). Nothing plays. The tool compares it with the
   remake's own data (its Sound Gallery groups and sound.bfsar's loops), read on its own. */
void portRemakeMusicAuditFrame(void) {
    static int done, waited;
    const char* out = getenv("TTYD_REMAKE_MUSIC_AUDIT");
    FILE* f;
    int i, k, files = 0, withStems = 0, failed = 0;
    if (done || out == NULL || out[0] == '\0') {
        return;
    }
    if (!sScanned) {
        portRemakeMusicRescan();
    }
    if (!rvDataLoad() && !rvDataFailed() && ++waited < 60 * 300) {
        return; /* (the names, then the tables, on their own threads) */
    }
    done = 1;
    if ((f = fopen(out, "w")) == NULL) {
        printf("[remake audit] can't write %s\n", out);
        portLogFlushSoon();
        return;
    }
    fprintf(f, "# remake music audit: tables %s, %d stem rows, release %d\n",
            rvDataLoad() ? "read" : "none", rvDataLoad() ? rsStemCount() : 0, rtRemakeRelease());
    for (i = 0; i < sCount; i++) {
        const Track* t = &sTracks[i];
        PortRemakeStreamInfo info;
        char why[160];
        Stream* s;
        if (!t->playable || t->format != KIND_OPUS || t->offset != 0 || strncasecmp(t->name, "BGM_", 4) != 0 ||
            strncasecmp(t->name, "BGM_O_", 6) == 0) {
            continue;
        }
        files++;
        s = (Stream*)portRemakeMusicStreamOpen(t->path, &info, why, sizeof(why));
        if (s == NULL) {
            fprintf(f, "%s\tFAIL\t%s\n", t->name, why);
            failed++;
            continue;
        }
        fprintf(f, "%s\t%u\t%u\t%d\t%.3f\t", t->name, info.loopStart, info.loopEnd, info.once, (double)s->ownVol);
        for (k = 0; k < s->stems; k++) {
            fprintf(f, "%s%s:%.3f%s", k > 0 ? "," : "", s->stemName[k], (double)s->stemVol[k],
                    s->stemOnce[k] ? "+once" : "");
        }
        fprintf(f, "\n");
        withStems += s->stems > 0;
        portRemakeMusicStreamClose(s);
    }
    fclose(f);
    printf("[remake audit] %d music files written (%d with stems, %d can't be opened): %s\n", files, withStems, failed,
           out);
    portLogFlushSoon();
}
