#ifndef PORT_WII_DISC_H
#define PORT_WII_DISC_H

/* A Wii game's files, read from what the player's own tools already made of their own disc
 * (port/src/common/wii_disc_pc.c; Link your Super Paper Mario, port/include/port/spm.h):
 *
 *  - a folder Dolphin extracted ("Extract Entire Disc": DATA/files + DATA/sys; or one partition's files + sys;
 *    or the files folder itself);
 *  - an RVZ or WIA file (Dolphin's and wit's compressed images), which keep a Wii partition's data already
 *    decrypted (docs: Dolphin's docs/WiaAndRvz.md). Compression none and Zstandard (RVZ's default) are read,
 *    and WIA's purge; bzip2 and LZMA aren't (the message says to convert it to RVZ with Zstandard).
 *
 * Nothing is ever decrypted: a plain disc image (.iso, .wbfs, .ciso, .gcz, .nfs), whose partitions are
 * encrypted, is refused, and no key is held, asked for or read. Files are read where they are, on this device.
 *
 * Paths inside are as the game names them, from the partition's root: "/sound/stream/x.brstm" ("./x" and "x"
 * are the same). Plain C; any thread, one handle per thread. */

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    WII_DISC_OK,
    WII_DISC_UNREADABLE,  /* not there, or can't be read */
    WII_DISC_ENCRYPTED,   /* a plain disc image (.iso, .wbfs...): its partitions are encrypted; never read */
    WII_DISC_NOT_WII,     /* not a Wii game's files, image or folder */
    WII_DISC_COMPRESSION, /* an RVZ/WIA whose compression isn't read here (bzip2, LZMA) */
    WII_DISC_DAMAGED,     /* an RVZ/WIA whose tables don't hold together */
};

enum { WII_DISC_FOLDER = 1, WII_DISC_WIA, WII_DISC_RVZ, WII_DISC_LIST };

typedef struct WiiDisc WiiDisc;

/* How a file is opened for reading (a content:// document on Android, a security-scoped one on iOS): NULL is
 * fopen, UTF-8 paths on Windows. Set once, before opening. */
typedef FILE* (*WiiDiscOpenFn)(const char* path);
void wiiDiscSetOpener(WiiDiscOpenFn open);

/* A folder (as picked: the extraction's root, its DATA, the files folder...) or an RVZ/WIA file. NULL with
 * *err one of the above. A file's kind is known by its first bytes, not its name; a name or first bytes of a
 * plain image give WII_DISC_ENCRYPTED. */
WiiDisc* wiiDiscOpen(const char* path, int* err);
/* A flat list made by the caller (Android's picked folder: each file's name and the document to open, no
 * folders): paths are "/<name>", and wiiDiscFind also finds a path by its last part. */
WiiDisc* wiiDiscOpenList(const char* const* names, const char* const* docs, int count);
void wiiDiscClose(WiiDisc* d);

int wiiDiscKind(const WiiDisc* d);
/* The game's ID ("R8PE01": the game, region, maker), from the image's header or the folder's sys/boot.bin;
 * "" when the folder has none. Its version (the disc header's byte 7), -1 unknown. */
const char* wiiDiscGameId(const WiiDisc* d);
int wiiDiscVersion(const WiiDisc* d);

/* Its files: each one's path ("/a/x"), size, and the index wiiDiscFind gives */
int wiiDiscCount(const WiiDisc* d);
const char* wiiDiscPath(const WiiDisc* d, int i);
uint64_t wiiDiscSize(const WiiDisc* d, int i);
/* A path's index (case-insensitive, "./" or "/" in front or not), -1 none */
int wiiDiscFind(const WiiDisc* d, const char* path);
/* n bytes at off of file i into buf: the bytes read (short at the end, 0 on an error) */
size_t wiiDiscRead(WiiDisc* d, int i, uint64_t off, void* buf, size_t n);
/* A whole file, malloc'd (free it), *size its size; NULL if it isn't there, past max, or can't be read */
void* wiiDiscLoad(WiiDisc* d, const char* path, size_t max, size_t* size);

/* Nintendo's LZ77 (the SDK's CX: type 0x10, and 0x11): 1 if data starts with a header that says so and the
 * size it gives is <= max; *outSize that size */
int wiiLzIs(const void* data, size_t size, size_t max, size_t* outSize);
/* data decompressed into out (wiiLzIs's size): 1 done, 0 damaged */
int wiiLzDecompress(const void* data, size_t size, void* out, size_t outSize);

/* The English words for an error (for portTr) */
const char* wiiDiscError(int err);

#ifdef __cplusplus
}
#endif

#endif
