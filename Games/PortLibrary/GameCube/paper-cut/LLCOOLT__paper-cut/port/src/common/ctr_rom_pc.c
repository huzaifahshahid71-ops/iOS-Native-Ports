/* A 3DS game's files (port/include/port/ctr_rom.h): a decrypted NCSD (.3ds / .cci), CIA or NCCH, or a RomFS folder,
 * read where it is. Written from the formats' public descriptions (3dbrew); nothing here decrypts anything. */
#include "port/ctr_rom.h"

#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define strcasecmp _stricmp
#else
#include <dirent.h>
#include <strings.h>
#include <sys/stat.h>
#endif

#define MEDIA 0x200u
#define MAX_FILES 65536
#define MAX_PATH_LEN 512
#define MAX_TABLE (64u << 20) /* (a RomFS's directory and file tables past this aren't a game's) */

typedef struct Entry {
    char* path;     /* "/a/b" */
    uint64_t off;   /* in the image (a file kind) */
    uint64_t size;
    char* file;     /* a folder's: the file on disk (or a list's document) */
} Entry;

struct CtrRom {
    int kind;
    FILE* f;         /* the image (an image kind) */
    uint64_t fileSize;
    uint64_t titleId;
    char product[17];
    int version;
    Entry* e;
    int count, cap;
    int* sorted;     /* indices by path, case-folded (ctrRomFind) */
    FILE* openFile;  /* a folder's file open now */
    int openIndex;
};

static CtrRomOpenFn sOpener;

void ctrRomSetOpener(CtrRomOpenFn open) {
    sOpener = open;
}

static FILE* openRead(const char* path) {
    if (sOpener != NULL) {
        return sOpener(path);
    }
#ifdef _WIN32
    {
        wchar_t w[1024];
        if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1024) <= 0) {
            return NULL;
        }
        return _wfopen(w, L"rb");
    }
#else
    return fopen(path, "rb");
#endif
}

static int seekTo(FILE* f, uint64_t off) {
#ifdef _WIN32
    return _fseeki64(f, (long long)off, SEEK_SET) == 0;
#else
    return fseeko(f, (off_t)off, SEEK_SET) == 0;
#endif
}

static uint64_t sizeOf(FILE* f) {
#ifdef _WIN32
    if (_fseeki64(f, 0, SEEK_END) != 0) {
        return 0;
    }
    return (uint64_t)_ftelli64(f);
#else
    if (fseeko(f, 0, SEEK_END) != 0) {
        return 0;
    }
    return (uint64_t)ftello(f);
#endif
}

static int readAt(FILE* f, uint64_t off, void* buf, size_t n) {
    return seekTo(f, off) && fread(buf, 1, n, f) == n;
}

static uint32_t le32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static uint64_t le64(const uint8_t* p) {
    return (uint64_t)le32(p) | ((uint64_t)le32(p + 4) << 32);
}

static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

static uint64_t align64(uint64_t v) {
    return (v + 63) & ~(uint64_t)63;
}

const char* ctrRomError(int err) {
    switch (err) {
    case CTR_ROM_OK:
        return "Linked.";
    case CTR_ROM_ENCRYPTED:
        return "That file's game data is encrypted, so it can't be read. Use a decrypted copy of your game "
               "(made with your own 3DS), or the RomFS folder you extracted from it.";
    case CTR_ROM_NOT_3DS:
        return "That isn't a 3DS game's file or RomFS folder.";
    case CTR_ROM_DAMAGED:
        return "That 3DS file is cut short or damaged.";
    default:
        return "That can't be read.";
    }
}

/* ---- The list ---- */

static int addEntry(CtrRom* r, const char* path, uint64_t off, uint64_t size, const char* file) {
    Entry* e;
    if (r->count >= MAX_FILES) {
        return 0;
    }
    if (r->count == r->cap) {
        const int cap = r->cap > 0 ? r->cap * 2 : 1024;
        Entry* n = (Entry*)realloc(r->e, (size_t)cap * sizeof(Entry));
        if (n == NULL) {
            return 0;
        }
        r->e = n;
        r->cap = cap;
    }
    e = &r->e[r->count];
    memset(e, 0, sizeof(*e));
    e->path = (char*)malloc(strlen(path) + 1);
    if (e->path == NULL) {
        return 0;
    }
    strcpy(e->path, path);
    e->off = off;
    e->size = size;
    if (file != NULL) {
        e->file = (char*)malloc(strlen(file) + 1);
        if (e->file == NULL) {
            free(e->path);
            return 0;
        }
        strcpy(e->file, file);
    }
    r->count++;
    return 1;
}

static int lowerc(int c) {
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static int pathCmp(const char* a, const char* b) {
    while (*a != '\0' && lowerc((unsigned char)*a) == lowerc((unsigned char)*b)) {
        a++;
        b++;
    }
    return lowerc((unsigned char)*a) - lowerc((unsigned char)*b);
}

static const CtrRom* sSortRom; /* (qsort has no user pointer: sorted under the caller's handle, one thread) */

static int sortCmp(const void* x, const void* y) {
    return pathCmp(sSortRom->e[*(const int*)x].path, sSortRom->e[*(const int*)y].path);
}

static int finishList(CtrRom* r) {
    int i;
    r->sorted = (int*)malloc((size_t)(r->count > 0 ? r->count : 1) * sizeof(int));
    if (r->sorted == NULL) {
        return 0;
    }
    for (i = 0; i < r->count; i++) {
        r->sorted[i] = i;
    }
    sSortRom = r;
    qsort(r->sorted, (size_t)r->count, sizeof(int), sortCmp);
    sSortRom = NULL;
    return 1;
}

/* ---- RomFS (IVFC, its level 3) ---- */

typedef struct RomFs {
    CtrRom* r;
    uint64_t l3;        /* the level 3's start in the image */
    uint8_t* dirs;
    uint32_t dirsSize;
    uint8_t* files;
    uint32_t filesSize;
    uint64_t data;      /* file data's start in the image */
    uint32_t dirsLeft;  /* directories still to visit: a table of n bytes holds n / 0x18 at most, so a loop of
                           siblings or children (a damaged or crafted dump) ends instead of walking for ever */
} RomFs;

/* name (UTF-16LE, n bytes) appended to out as UTF-8 at *len */
static int utf16Append(const uint8_t* s, uint32_t n, char* out, size_t* len) {
    uint32_t i;
    for (i = 0; i + 1 < n; i += 2) {
        uint32_t c = (uint32_t)s[i] | ((uint32_t)s[i + 1] << 8);
        if (c >= 0xD800 && c < 0xDC00 && i + 3 < n) {
            const uint32_t lo = (uint32_t)s[i + 2] | ((uint32_t)s[i + 3] << 8);
            if (lo >= 0xDC00 && lo < 0xE000) {
                c = 0x10000 + ((c - 0xD800) << 10) + (lo - 0xDC00);
                i += 2;
            }
        }
        if (*len + 5 >= MAX_PATH_LEN) {
            return 0;
        }
        if (c < 0x80) {
            out[(*len)++] = (char)c;
        } else if (c < 0x800) {
            out[(*len)++] = (char)(0xC0 | (c >> 6));
            out[(*len)++] = (char)(0x80 | (c & 0x3F));
        } else if (c < 0x10000) {
            out[(*len)++] = (char)(0xE0 | (c >> 12));
            out[(*len)++] = (char)(0x80 | ((c >> 6) & 0x3F));
            out[(*len)++] = (char)(0x80 | (c & 0x3F));
        } else {
            out[(*len)++] = (char)(0xF0 | (c >> 18));
            out[(*len)++] = (char)(0x80 | ((c >> 12) & 0x3F));
            out[(*len)++] = (char)(0x80 | ((c >> 6) & 0x3F));
            out[(*len)++] = (char)(0x80 | (c & 0x3F));
        }
    }
    out[*len] = '\0';
    return 1;
}

static int walkDir(RomFs* fs, uint32_t d, char* path, size_t len, int depth) {
    uint32_t f, c, steps;
    if (depth > 32 || (uint64_t)d + 0x18 > fs->dirsSize) { /* (sums in 64 bits: a junk offset wrapped past the check) */
        return 0;
    }
    if (fs->dirsLeft == 0) {
        return 0; /* more directories than the table can hold: one is visited twice */
    }
    fs->dirsLeft--;
    if (d != 0) { /* (the root's name is empty) */
        const uint32_t nameLen = le32(fs->dirs + d + 0x14);
        if ((uint64_t)d + 0x18 + nameLen > fs->dirsSize || !utf16Append(fs->dirs + d + 0x18, nameLen, path, &len) ||
            len + 2 >= MAX_PATH_LEN) {
            return 0;
        }
        path[len++] = '/';
        path[len] = '\0';
    }
    for (f = le32(fs->dirs + d + 0xC), steps = 0; f != 0xFFFFFFFFu && steps < MAX_FILES; steps++) {
        size_t l = len;
        uint32_t nameLen;
        if ((uint64_t)f + 0x20 > fs->filesSize) {
            return 0;
        }
        nameLen = le32(fs->files + f + 0x1C);
        if ((uint64_t)f + 0x20 + nameLen > fs->filesSize || !utf16Append(fs->files + f + 0x20, nameLen, path, &l)) {
            return 0;
        }
        {
            const uint64_t eOff = le64(fs->files + f + 0x8);
            const uint64_t eSize = le64(fs->files + f + 0x10);
            if (eOff > UINT64_MAX - fs->data || !addEntry(fs->r, path, fs->data + eOff, eSize, NULL)) {
                return 0;
            }
        }
        path[len] = '\0';
        f = le32(fs->files + f + 0x4);
    }
    for (c = le32(fs->dirs + d + 0x8), steps = 0; c != 0xFFFFFFFFu && steps < MAX_FILES; steps++) {
        if ((uint64_t)c + 0x18 > fs->dirsSize || !walkDir(fs, c, path, len, depth + 1)) {
            return 0;
        }
        path[len] = '\0';
        c = le32(fs->dirs + c + 0x4);
    }
    return 1;
}

/* the RomFS at off (size bytes) listed: CTR_ROM_OK, or why not (plain = 0: its NCCH says it is encrypted) */
static int readRomFs(CtrRom* r, uint64_t off, uint64_t size, int plain) {
    uint8_t ivfc[0x60], l3h[0x28];
    uint32_t masterHash, blockLog;
    uint64_t l3;
    RomFs fs;
    char path[MAX_PATH_LEN];
    int ok;
    if (size < 0x60 || off + size > r->fileSize) {
        return CTR_ROM_DAMAGED;
    }
    if (!readAt(r->f, off, ivfc, sizeof(ivfc))) {
        return CTR_ROM_UNREADABLE;
    }
    if (memcmp(ivfc, "IVFC", 4) != 0 || le32(ivfc + 4) != 0x10000) {
        return plain ? CTR_ROM_DAMAGED : CTR_ROM_ENCRYPTED;
    }
    masterHash = le32(ivfc + 0x8);
    blockLog = le32(ivfc + 0x4C);
    if (blockLog < 4 || blockLog > 24 || masterHash > 0x100000) {
        return CTR_ROM_DAMAGED;
    }
    l3 = off + ((0x60 + (uint64_t)masterHash + (1u << blockLog) - 1) & ~(uint64_t)((1u << blockLog) - 1));
    if (!readAt(r->f, l3, l3h, sizeof(l3h)) || le32(l3h) != 0x28) {
        return plain ? CTR_ROM_DAMAGED : CTR_ROM_ENCRYPTED;
    }
    memset(&fs, 0, sizeof(fs));
    fs.r = r;
    fs.l3 = l3;
    fs.dirsSize = le32(l3h + 0x10); /* (0x4/0x8 and 0x14/0x18: the hash tables, not needed) */
    fs.filesSize = le32(l3h + 0x20);
    fs.data = l3 + le32(l3h + 0x24);
    fs.dirsLeft = fs.dirsSize / 0x18;
    if (fs.dirsSize < 0x18 || fs.dirsSize > MAX_TABLE || fs.filesSize > MAX_TABLE ||
        l3 + le32(l3h + 0xC) + fs.dirsSize > r->fileSize || l3 + le32(l3h + 0x1C) + fs.filesSize > r->fileSize) {
        return CTR_ROM_DAMAGED;
    }
    fs.dirs = (uint8_t*)malloc(fs.dirsSize);
    fs.files = (uint8_t*)malloc(fs.filesSize > 0 ? fs.filesSize : 1);
    ok = fs.dirs != NULL && fs.files != NULL && readAt(r->f, l3 + le32(l3h + 0xC), fs.dirs, fs.dirsSize) &&
         (fs.filesSize == 0 || readAt(r->f, l3 + le32(l3h + 0x1C), fs.files, fs.filesSize));
    path[0] = '/';
    path[1] = '\0';
    ok = ok && walkDir(&fs, 0, path, 1, 0);
    free(fs.dirs);
    free(fs.files);
    if (!ok) {
        return CTR_ROM_DAMAGED;
    }
    {
        int i;
        for (i = 0; i < r->count; i++) {
            if (r->e[i].off > r->fileSize || r->e[i].size > r->fileSize - r->e[i].off) {
                return CTR_ROM_DAMAGED;
            }
        }
    }
    return CTR_ROM_OK;
}

/* the NCCH at off: its ids and its RomFS */
static int readNcch(CtrRom* r, uint64_t off) {
    uint8_t h[0x200];
    uint64_t romOff, romSize;
    int plain;
    if (off + sizeof(h) > r->fileSize || !readAt(r->f, off, h, sizeof(h))) {
        return CTR_ROM_DAMAGED;
    }
    if (memcmp(h + 0x100, "NCCH", 4) != 0) {
        return CTR_ROM_ENCRYPTED; /* (a CIA's encrypted content: its NCCH header doesn't read) */
    }
    r->titleId = le64(h + 0x118);
    memcpy(r->product, h + 0x150, 16);
    r->product[16] = '\0';
    r->version = (int)(h[0x112] | (h[0x113] << 8));
    romOff = (uint64_t)le32(h + 0x1B0) * MEDIA;
    romSize = (uint64_t)le32(h + 0x1B4) * MEDIA;
    if (romSize == 0) {
        return CTR_ROM_NOT_3DS; /* (no RomFS: an update's or a system title's) */
    }
    /* flags[7] bit 2: NoCrypto. Unset, the RomFS may still be plain (decrypting tools that leave the flag): its
       IVFC header says (readRomFs) */
    plain = (h[0x18F] & 0x4) != 0;
    return readRomFs(r, off + romOff, romSize, plain);
}

static int readImage(CtrRom* r) {
    uint8_t h[0x200];
    if (r->fileSize < 0x400 || !readAt(r->f, 0, h, sizeof(h))) {
        return CTR_ROM_NOT_3DS;
    }
    if (memcmp(h + 0x100, "NCSD", 4) == 0) {
        r->kind = CTR_ROM_NCSD;
        return readNcch(r, (uint64_t)le32(h + 0x120) * MEDIA);
    }
    if (memcmp(h + 0x100, "NCCH", 4) == 0) {
        r->kind = CTR_ROM_NCCH;
        return readNcch(r, 0);
    }
    /* a CIA: its header size (0x2020) and the sections after it, each 64-aligned */
    if (le32(h) == 0x2020 && (h[4] | (h[5] << 8)) == 0) {
        const uint64_t certs = align64(0x2020);
        const uint64_t ticket = align64(certs + le32(h + 0x8));
        const uint64_t tmd = align64(ticket + le32(h + 0xC));
        const uint64_t content = align64(tmd + le32(h + 0x10));
        const uint64_t contentSize = le64(h + 0x18);
        if (contentSize == 0 || content > r->fileSize || contentSize > r->fileSize - content) {
            return CTR_ROM_DAMAGED;
        }
        r->kind = CTR_ROM_CIA;
        /* the TMD's first content chunk (after its signature and header): type bit 0 encrypted */
        {
            uint8_t sig[4], chunk[0x30];
            uint32_t sigType, sigSize;
            if (!readAt(r->f, tmd, sig, 4)) {
                return CTR_ROM_UNREADABLE;
            }
            sigType = be32(sig);
            sigSize = sigType == 0x10003 || sigType == 0x10000 ? 0x200 + 0x3C
                      : sigType == 0x10004 || sigType == 0x10001 ? 0x100 + 0x3C
                      : sigType == 0x10005 || sigType == 0x10002 ? 0x3C + 0x40
                                                                  : 0;
            if (sigSize != 0 && readAt(r->f, tmd + 4 + sigSize + 0xC4 + 0x900, chunk, sizeof(chunk)) &&
                ((chunk[6] << 8 | chunk[7]) & 0x1) != 0) {
                /* (still: a tool may have decrypted the content and left the flag; its NCCH header says) */
                uint8_t magic[4];
                if (!readAt(r->f, content + 0x100, magic, 4) || memcmp(magic, "NCCH", 4) != 0) {
                    return CTR_ROM_ENCRYPTED;
                }
            }
        }
        return readNcch(r, content);
    }
    return CTR_ROM_NOT_3DS;
}

/* ---- A folder ---- */

static int isDir(const char* path) {
#ifdef _WIN32
    wchar_t w[1024];
    DWORD a;
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1024) <= 0) {
        return 0;
    }
    a = GetFileAttributesW(w);
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY) != 0;
#else
    struct stat st;
    return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
#endif
}

/* folder (on disk) listed under prefix ("/" its root) */
static int walkFolder(CtrRom* r, const char* folder, const char* prefix, int depth) {
    if (depth > 24 || r->count >= MAX_FILES) {
        return depth <= 24;
    }
#ifdef _WIN32
    {
        wchar_t w[1100];
        char pattern[1100];
        WIN32_FIND_DATAW fd;
        HANDLE h;
        snprintf(pattern, sizeof(pattern), "%s\\*", folder);
        if (MultiByteToWideChar(CP_UTF8, 0, pattern, -1, w, 1100) <= 0) {
            return 0;
        }
        h = FindFirstFileW(w, &fd);
        if (h == INVALID_HANDLE_VALUE) {
            return 1;
        }
        do {
            char name[600], disk[1700], inside[1300];
            if (WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof(name), NULL, NULL) <= 0 ||
                strcmp(name, ".") == 0 || strcmp(name, "..") == 0 ||
                (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0) {
                continue; /* (never through a link: a loop, or a big folder elsewhere) */
            }
            snprintf(disk, sizeof(disk), "%s\\%s", folder, name);
            snprintf(inside, sizeof(inside), "%s%s", prefix, name);
            if (strlen(inside) + 2 >= MAX_PATH_LEN) {
                continue;
            }
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                strcat(inside, "/");
                if (!walkFolder(r, disk, inside, depth + 1)) {
                    FindClose(h);
                    return 0;
                }
            } else if (!addEntry(r, inside, 0, ((uint64_t)fd.nFileSizeHigh << 32) | fd.nFileSizeLow, disk)) {
                break;
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
#else
    {
        DIR* dir = opendir(folder);
        struct dirent* de;
        if (dir == NULL) {
            return 1;
        }
        while ((de = readdir(dir)) != NULL) {
            char disk[1700], inside[1300];
            struct stat st;
            if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0) {
                continue;
            }
            snprintf(disk, sizeof(disk), "%s/%s", folder, de->d_name);
            snprintf(inside, sizeof(inside), "%s%s", prefix, de->d_name);
            if (strlen(inside) + 2 >= MAX_PATH_LEN || lstat(disk, &st) != 0 || S_ISLNK(st.st_mode)) {
                continue;
            }
            if (S_ISDIR(st.st_mode)) {
                strcat(inside, "/");
                if (!walkFolder(r, disk, inside, depth + 1)) {
                    closedir(dir);
                    return 0;
                }
            } else if (S_ISREG(st.st_mode) && !addEntry(r, inside, 0, (uint64_t)st.st_size, disk)) {
                break;
            }
        }
        closedir(dir);
    }
#endif
    return 1;
}

static void freeRom(CtrRom* r) {
    int i;
    if (r == NULL) {
        return;
    }
    for (i = 0; i < r->count; i++) {
        free(r->e[i].path);
        free(r->e[i].file);
    }
    free(r->e);
    free(r->sorted);
    if (r->f != NULL) {
        fclose(r->f);
    }
    if (r->openFile != NULL) {
        fclose(r->openFile);
    }
    free(r);
}

void ctrRomClose(CtrRom* r) {
    freeRom(r);
}

CtrRom* ctrRomOpen(const char* path, int* err) {
    CtrRom* r;
    int e;
    if (err == NULL) {
        err = &e;
    }
    *err = CTR_ROM_UNREADABLE;
    if (path == NULL || path[0] == '\0') {
        return NULL;
    }
    r = (CtrRom*)calloc(1, sizeof(CtrRom));
    if (r == NULL) {
        return NULL;
    }
    r->openIndex = -1;
    if (isDir(path)) {
        char root[1100];
        snprintf(root, sizeof(root), "%s", path);
        {
            size_t n = strlen(root);
            while (n > 1 && (root[n - 1] == '/' || root[n - 1] == '\\')) {
                root[--n] = '\0';
            }
        }
        {
            char sub[1200];
            snprintf(sub, sizeof(sub), "%s/romfs", root); /* (a folder above the RomFS: its "romfs") */
            if (isDir(sub)) {
                snprintf(root, sizeof(root), "%s", sub);
            }
        }
        r->kind = CTR_ROM_FOLDER;
        if (!walkFolder(r, root, "/", 0) || !finishList(r)) {
            freeRom(r);
            return NULL;
        }
        if (r->count == 0) {
            *err = CTR_ROM_NOT_3DS;
            freeRom(r);
            return NULL;
        }
        *err = CTR_ROM_OK;
        return r;
    }
    r->f = openRead(path);
    if (r->f == NULL) {
        freeRom(r);
        return NULL;
    }
    r->fileSize = sizeOf(r->f);
    e = readImage(r);
    if (e != CTR_ROM_OK || !finishList(r)) {
        *err = e != CTR_ROM_OK ? e : CTR_ROM_UNREADABLE;
        freeRom(r);
        return NULL;
    }
    *err = CTR_ROM_OK;
    return r;
}

CtrRom* ctrRomOpenList(const char* const* paths, const char* const* docs, int count) {
    CtrRom* r = (CtrRom*)calloc(1, sizeof(CtrRom));
    int i, strip = 0;
    if (r == NULL) {
        return NULL;
    }
    r->kind = CTR_ROM_LIST;
    r->openIndex = -1;
    /* (a picked folder above the RomFS: its "romfs/" left out of every path) */
    for (i = 0; i < count; i++) {
        if (paths[i] != NULL && strncmp(paths[i], "romfs/", 6) == 0) {
            strip = 1;
            break;
        }
    }
    for (i = 0; i < count; i++) {
        char p[MAX_PATH_LEN];
        const char* rel = paths[i];
        if (rel == NULL || docs[i] == NULL) {
            continue;
        }
        if (strip) {
            if (strncmp(rel, "romfs/", 6) != 0) {
                continue;
            }
            rel += 6;
        }
        while (*rel == '/') {
            rel++;
        }
        snprintf(p, sizeof(p), "/%s", rel);
        if (!addEntry(r, p, 0, 0, docs[i])) {
            break;
        }
    }
    if (!finishList(r) || r->count == 0) {
        freeRom(r);
        return NULL;
    }
    return r;
}

int ctrRomKind(const CtrRom* r) {
    return r != NULL ? r->kind : 0;
}

uint64_t ctrRomTitleId(const CtrRom* r) {
    return r != NULL ? r->titleId : 0;
}

const char* ctrRomProductCode(const CtrRom* r) {
    return r != NULL ? r->product : "";
}

int ctrRomVersion(const CtrRom* r) {
    return r != NULL ? r->version : -1;
}

int ctrRomCount(const CtrRom* r) {
    return r != NULL ? r->count : 0;
}

const char* ctrRomPath(const CtrRom* r, int i) {
    return r != NULL && i >= 0 && i < r->count ? r->e[i].path : "";
}

uint64_t ctrRomSize(const CtrRom* r, int i) {
    return r != NULL && i >= 0 && i < r->count ? r->e[i].size : 0;
}

int ctrRomFind(const CtrRom* r, const char* path) {
    char want[MAX_PATH_LEN];
    int lo = 0, hi;
    if (r == NULL || path == NULL) {
        return -1;
    }
    while (path[0] == '.' && path[1] == '/') {
        path += 2;
    }
    while (*path == '/') {
        path++;
    }
    snprintf(want, sizeof(want), "/%s", path);
    for (char* p = want; *p != '\0'; p++) {
        if (*p == '\\') {
            *p = '/';
        }
    }
    hi = r->count - 1;
    while (lo <= hi) {
        const int mid = (lo + hi) / 2;
        const int c = pathCmp(r->e[r->sorted[mid]].path, want);
        if (c == 0) {
            return r->sorted[mid];
        }
        if (c < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

size_t ctrRomRead(CtrRom* r, int i, uint64_t off, void* buf, size_t n) {
    Entry* e;
    if (r == NULL || i < 0 || i >= r->count || buf == NULL) {
        return 0;
    }
    e = &r->e[i];
    if (r->kind == CTR_ROM_FOLDER || r->kind == CTR_ROM_LIST) {
        size_t got;
        if (r->openIndex != i) {
            if (r->openFile != NULL) {
                fclose(r->openFile);
            }
            r->openFile = openRead(e->file);
            r->openIndex = r->openFile != NULL ? i : -1;
            if (r->openFile == NULL) {
                return 0;
            }
            if (e->size == 0) {
                e->size = sizeOf(r->openFile); /* (a list's files: their sizes as they're opened) */
            }
        }
        if (!seekTo(r->openFile, off)) {
            return 0;
        }
        got = fread(buf, 1, n, r->openFile);
        return got;
    }
    if (off >= e->size) {
        return 0;
    }
    if (n > e->size - off) {
        n = (size_t)(e->size - off);
    }
    if (!seekTo(r->f, e->off + off)) {
        return 0;
    }
    return fread(buf, 1, n, r->f);
}

void* ctrRomLoad(CtrRom* r, const char* path, size_t max, size_t* size) {
    const int i = ctrRomFind(r, path);
    uint8_t* data;
    size_t n;
    if (i < 0) {
        return NULL;
    }
    if (r->e[i].size == 0 && (r->kind == CTR_ROM_FOLDER || r->kind == CTR_ROM_LIST)) {
        uint8_t probe;
        ctrRomRead(r, i, 0, &probe, 0); /* (opens it: its size) */
    }
    if (r->e[i].size > max) {
        return NULL;
    }
    n = (size_t)r->e[i].size;
    data = (uint8_t*)malloc(n > 0 ? n : 1);
    if (data == NULL) {
        return NULL;
    }
    if (n > 0 && ctrRomRead(r, i, 0, data, n) != n) {
        free(data);
        return NULL;
    }
    if (size != NULL) {
        *size = n;
    }
    return data;
}

/* ---- Compression ---- */

/* BLZ's footer: the compressed part's size (low 24 bits) and the footer's own (top 8) at end - 8, the size it grows
   by at end - 4 */
static int blzSizes(const uint8_t* d, size_t size, size_t* top, size_t* bottom, size_t* outSize) {
    uint32_t tb, inc;
    if (size < 8) {
        return 0;
    }
    tb = le32(d + size - 8);
    inc = le32(d + size - 4);
    *top = tb & 0xFFFFFF;
    *bottom = tb >> 24;
    if (*bottom < 8 || *bottom > 11 || *top < *bottom || *top > size || inc == 0 || inc > (512u << 20)) {
        return 0;
    }
    *outSize = size + inc;
    return 1;
}

static int blzDecompress(const uint8_t* d, size_t size, uint8_t* out, size_t outSize) {
    size_t top, bottom, want, src, dst, stop;
    if (!blzSizes(d, size, &top, &bottom, &want) || want != outSize) {
        return 0;
    }
    memcpy(out, d, size);
    src = size - bottom;
    dst = outSize;
    stop = size - top;
    while (src > stop) {
        uint8_t flags = d[--src];
        int k;
        for (k = 0; k < 8 && src > stop; k++, flags = (uint8_t)(flags << 1)) {
            if (flags & 0x80) {
                uint32_t v, len, disp;
                if (src < stop + 2) {
                    return 0;
                }
                src -= 2;
                v = (uint32_t)d[src] | ((uint32_t)d[src + 1] << 8);
                len = (v >> 12) + 3;
                disp = (v & 0xFFF) + 3;
                if (len > dst - stop || dst + disp > outSize) {
                    return 0;
                }
                while (len-- > 0) {
                    dst--;
                    out[dst] = out[dst + disp];
                }
            } else {
                if (dst <= stop) {
                    return 0;
                }
                out[--dst] = d[--src];
            }
        }
    }
    return dst == stop;
}

/* LZ10/LZ11 from in (its stream after the 4-byte header) */
static int lzDecompress(const uint8_t* d, size_t size, size_t at, int type, uint8_t* out, size_t outSize) {
    size_t dst = 0;
    while (dst < outSize) {
        uint8_t flags;
        int k;
        if (at >= size) {
            return 0;
        }
        flags = d[at++];
        for (k = 0; k < 8 && dst < outSize; k++, flags = (uint8_t)(flags << 1)) {
            if (!(flags & 0x80)) {
                if (at >= size) {
                    return 0;
                }
                out[dst++] = d[at++];
                continue;
            }
            {
                size_t len, disp;
                if (type == 0x10) {
                    if (at + 2 > size) {
                        return 0;
                    }
                    len = (size_t)(d[at] >> 4) + 3;
                    disp = ((size_t)(d[at] & 0xF) << 8 | d[at + 1]) + 1;
                    at += 2;
                } else {
                    const int ind = at < size ? (d[at] >> 4) : -1;
                    if (ind < 0) {
                        return 0;
                    }
                    if (ind == 0) {
                        if (at + 3 > size) {
                            return 0;
                        }
                        len = ((size_t)(d[at] & 0xF) << 4 | (d[at + 1] >> 4)) + 0x11;
                        disp = ((size_t)(d[at + 1] & 0xF) << 8 | d[at + 2]) + 1;
                        at += 3;
                    } else if (ind == 1) {
                        if (at + 4 > size) {
                            return 0;
                        }
                        len = ((size_t)(d[at] & 0xF) << 12 | (size_t)d[at + 1] << 4 | (d[at + 2] >> 4)) + 0x111;
                        disp = ((size_t)(d[at + 2] & 0xF) << 8 | d[at + 3]) + 1;
                        at += 4;
                    } else {
                        if (at + 2 > size) {
                            return 0;
                        }
                        len = (size_t)ind + 1;
                        disp = ((size_t)(d[at] & 0xF) << 8 | d[at + 1]) + 1;
                        at += 2;
                    }
                }
                if (disp > dst || len > outSize - dst) {
                    return 0;
                }
                while (len-- > 0) {
                    out[dst] = out[dst - disp];
                    dst++;
                }
            }
        }
    }
    return 1;
}

/* plain files this must never take for packed (their magic first) */
static int knownPlain(const uint8_t* d, size_t size) {
    static const char* const kMagic[] = {"CSTM", "CWAV", "CSAR", "CWAR", "MsgS", "darc", "CFNT", "CLIM", "KSMR",
                                         "KDMR", "IVFC", "SARC"};
    size_t i;
    if (size < 4) {
        return 0;
    }
    for (i = 0; i < sizeof(kMagic) / sizeof(kMagic[0]); i++) {
        if (memcmp(d, kMagic[i], 4) == 0) {
            return 1;
        }
    }
    /* a CGFX whose header's size field is its own size: plain (a BLZ one keeps its first bytes, the size grows) */
    return size >= 16 && memcmp(d, "CGFX", 4) == 0 && le32(d + 12) == size;
}

int ctrPackOf(const void* data, size_t size, size_t max, size_t* outSize) {
    const uint8_t* d = (const uint8_t*)data;
    size_t top, bottom, n;
    if (d == NULL || size < 8 || knownPlain(d, size)) {
        return CTR_PACK_NONE;
    }
    if (d[0] == 0x13 && size > 8 && d[4] == 0x11) {
        n = (size_t)d[1] | ((size_t)d[2] << 8) | ((size_t)d[3] << 16);
        if (n > 0 && n <= max) {
            *outSize = n;
            return CTR_PACK_LZ13;
        }
    }
    if (d[0] == 0x10 || d[0] == 0x11) {
        n = (size_t)d[1] | ((size_t)d[2] << 8) | ((size_t)d[3] << 16);
        if (n == 0 && size >= 8) {
            n = le32(d + 4); /* (a size past 16 MB: the next word) */
        }
        /* (a plain file that starts 0x10 or 0x11 is possible: a size that is too small or absurd says not) */
        if (n >= size && n <= max && n <= size * 64) {
            *outSize = n;
            return d[0] == 0x10 ? CTR_PACK_LZ10 : CTR_PACK_LZ11;
        }
    }
    if (blzSizes(d, size, &top, &bottom, &n) && n <= max) {
        *outSize = n;
        return CTR_PACK_BLZ;
    }
    return CTR_PACK_NONE;
}

int ctrUnpack(int pack, const void* data, size_t size, void* out, size_t outSize) {
    const uint8_t* d = (const uint8_t*)data;
    switch (pack) {
    case CTR_PACK_BLZ:
        return blzDecompress(d, size, (uint8_t*)out, outSize);
    case CTR_PACK_LZ10:
    case CTR_PACK_LZ11: {
        const size_t at = (d[1] | d[2] | d[3]) == 0 ? 8 : 4;
        return lzDecompress(d, size, at, d[0], (uint8_t*)out, outSize);
    }
    case CTR_PACK_LZ13:
        return lzDecompress(d, size, 8, 0x11, (uint8_t*)out, outSize);
    default:
        return 0;
    }
}

void* ctrUnpackOwned(void* data, size_t* size, size_t max) {
    size_t n = 0;
    int pack;
    uint8_t* out;
    if (data == NULL || size == NULL) {
        free(data);
        return NULL;
    }
    pack = ctrPackOf(data, *size, max, &n);
    if (pack == CTR_PACK_NONE) {
        if (*size > max) {
            free(data);
            return NULL;
        }
        return data;
    }
    out = (uint8_t*)malloc(n);
    if (out == NULL || !ctrUnpack(pack, data, *size, out, n)) {
        free(out);
        free(data);
        return NULL;
    }
    free(data);
    *size = n;
    return out;
}

/* ---- MSBT ---- */

struct CtrMsbt {
    int count;
    char** labels; /* by message index */
    char** texts;
};

void ctrMsbtClose(CtrMsbt* m) {
    int i;
    if (m == NULL) {
        return;
    }
    for (i = 0; i < m->count; i++) {
        free(m->labels[i]);
        free(m->texts[i]);
    }
    free(m->labels);
    free(m->texts);
    free(m);
}

/* UTF-16 (le or be) text from p up to its 0 (or end), control codes left out, as UTF-8 */
static char* msbtString(const uint8_t* p, const uint8_t* end, int be) {
    size_t cap = 64, n = 0;
    char* out = (char*)malloc(cap);
    if (out == NULL) {
        return NULL;
    }
    while (p + 1 < end) {
        uint32_t c = be ? ((uint32_t)p[0] << 8 | p[1]) : ((uint32_t)p[0] | (uint32_t)p[1] << 8);
        p += 2;
        if (c == 0) {
            break;
        }
        if (c == 0x0E) {
            /* a tag: group, type, its parameters' size, the parameters */
            uint32_t len;
            if (p + 6 > end) {
                break;
            }
            len = be ? ((uint32_t)p[4] << 8 | p[5]) : ((uint32_t)p[4] | (uint32_t)p[5] << 8);
            p += 6;
            if (len > (size_t)(end - p)) {
                break;
            }
            p += len;
            continue;
        }
        if (c == 0x0F) {
            /* a tag's end: group, type */
            if (end - p < 4) {
                break;
            }
            p += 4;
            continue;
        }
        if (c >= 0xD800 && c < 0xDC00 && p + 1 < end) {
            const uint32_t lo = be ? ((uint32_t)p[0] << 8 | p[1]) : ((uint32_t)p[0] | (uint32_t)p[1] << 8);
            if (lo >= 0xDC00 && lo < 0xE000) {
                c = 0x10000 + ((c - 0xD800) << 10) + (lo - 0xDC00);
                p += 2;
            }
        }
        if (c < 0x20 && c != '\n') {
            continue;
        }
        if (n + 5 >= cap) {
            char* g = (char*)realloc(out, cap * 2);
            if (g == NULL) {
                break;
            }
            out = g;
            cap *= 2;
        }
        if (c < 0x80) {
            out[n++] = (char)c;
        } else if (c < 0x800) {
            out[n++] = (char)(0xC0 | (c >> 6));
            out[n++] = (char)(0x80 | (c & 0x3F));
        } else if (c < 0x10000) {
            out[n++] = (char)(0xE0 | (c >> 12));
            out[n++] = (char)(0x80 | ((c >> 6) & 0x3F));
            out[n++] = (char)(0x80 | (c & 0x3F));
        } else {
            out[n++] = (char)(0xF0 | (c >> 18));
            out[n++] = (char)(0x80 | ((c >> 12) & 0x3F));
            out[n++] = (char)(0x80 | ((c >> 6) & 0x3F));
            out[n++] = (char)(0x80 | (c & 0x3F));
        }
    }
    out[n] = '\0';
    return out;
}

CtrMsbt* ctrMsbtOpen(const void* data, size_t size) {
    const uint8_t* d = (const uint8_t*)data;
    const uint8_t *lbl = NULL, *txt = NULL;
    uint32_t lblSize = 0, txtSize = 0, sections, s;
    size_t at = 0x20;
    int be;
    CtrMsbt* m;
    if (d == NULL || size < 0x20 || memcmp(d, "MsgStdBn", 8) != 0) {
        return NULL;
    }
    be = d[8] == 0xFE && d[9] == 0xFF;
    sections = be ? (uint32_t)(d[0xE] << 8 | d[0xF]) : (uint32_t)(d[0xE] | d[0xF] << 8);
#define RD32(p) (be ? be32(p) : le32(p))
    for (s = 0; s < sections && at + 16 <= size; s++) {
        const uint32_t n = RD32(d + at + 4);
        if (n > size - at - 16) {
            return NULL;
        }
        if (memcmp(d + at, "LBL1", 4) == 0) {
            lbl = d + at + 16;
            lblSize = n;
        } else if (memcmp(d + at, "TXT2", 4) == 0) {
            txt = d + at + 16;
            txtSize = n;
        }
        at += 16 + (((size_t)n + 15) & ~(size_t)15);
    }
    if (txt == NULL || txtSize < 4) {
        return NULL;
    }
    m = (CtrMsbt*)calloc(1, sizeof(CtrMsbt));
    if (m == NULL) {
        return NULL;
    }
    m->count = (int)RD32(txt);
    if (m->count < 0 || (size_t)m->count > (txtSize - 4) / 4) {
        free(m);
        return NULL;
    }
    m->labels = (char**)calloc((size_t)(m->count > 0 ? m->count : 1), sizeof(char*));
    m->texts = (char**)calloc((size_t)(m->count > 0 ? m->count : 1), sizeof(char*));
    if (m->labels == NULL || m->texts == NULL) {
        ctrMsbtClose(m);
        return NULL;
    }
    for (s = 0; s < (uint32_t)m->count; s++) {
        const uint32_t o = RD32(txt + 4 + 4 * s);
        m->texts[s] = o < txtSize ? msbtString(txt + o, txt + txtSize, be) : NULL;
    }
    /* LBL1: a hash table of slots (count, offset), each slot's labels: length byte, name, message index */
    if (lbl != NULL && lblSize >= 4) {
        const uint32_t slots = RD32(lbl);
        uint32_t k;
        for (k = 0; k < slots && 4 + 8 * (size_t)k + 8 <= lblSize; k++) {
            uint32_t c = RD32(lbl + 4 + 8 * k), o = RD32(lbl + 8 + 8 * k), j;
            for (j = 0; j < c && o < lblSize; j++) {
                const uint32_t len = lbl[o];
                uint32_t idx;
                if (o + 1 + len + 4 > lblSize) {
                    break;
                }
                idx = RD32(lbl + o + 1 + len);
                if (idx < (uint32_t)m->count && m->labels[idx] == NULL) {
                    m->labels[idx] = (char*)malloc(len + 1);
                    if (m->labels[idx] != NULL) {
                        memcpy(m->labels[idx], lbl + o + 1, len);
                        m->labels[idx][len] = '\0';
                    }
                }
                o += 1 + len + 4;
            }
        }
    }
#undef RD32
    for (s = 0; s < (uint32_t)m->count; s++) {
        if (m->labels[s] == NULL) {
            m->labels[s] = (char*)calloc(1, 1);
        }
        if (m->texts[s] == NULL) {
            m->texts[s] = (char*)calloc(1, 1);
        }
    }
    return m;
}

int ctrMsbtCount(const CtrMsbt* m) {
    return m != NULL ? m->count : 0;
}

const char* ctrMsbtLabel(const CtrMsbt* m, int i) {
    return m != NULL && i >= 0 && i < m->count && m->labels[i] != NULL ? m->labels[i] : "";
}

int ctrMsbtFind(const CtrMsbt* m, const char* label) {
    int i;
    if (m == NULL || label == NULL) {
        return -1;
    }
    for (i = 0; i < m->count; i++) {
        if (m->labels[i] != NULL && strcmp(m->labels[i], label) == 0) {
            return i;
        }
    }
    return -1;
}

const char* ctrMsbtText(const CtrMsbt* m, int i) {
    return m != NULL && i >= 0 && i < m->count && m->texts[i] != NULL ? m->texts[i] : "";
}
