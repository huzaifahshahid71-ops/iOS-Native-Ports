#ifndef PORT_CTR_ROM_H
#define PORT_CTR_ROM_H

/* A 3DS game's files, read from what the player's own tools made of their own game (port/src/common/ctr_rom_pc.c;
 * Link your Sticker Star, port/include/port/sticker_star.h):
 *
 *  - a decrypted .3ds / .cci (NCSD: a game card image): its first partition's NCCH, that one's RomFS;
 *  - a decrypted .cia (CTR importable archive: a header, the certificate chain, the ticket, the TMD, then the
 *    contents): its first content's NCCH, that one's RomFS;
 *  - a lone decrypted NCCH (.cxi, .app);
 *  - a folder the player extracted the RomFS into (its root, or a folder above it holding "romfs").
 *
 * Nothing is ever decrypted: an NCCH whose RomFS doesn't read as plain IVFC data (its "NoCrypto" flag unset and its
 * level-3 header not there) is refused as encrypted, and no key is held, asked for or read. Files are read where they
 * are, on this device.
 *
 * Written from the formats' public descriptions (3dbrew: NCSD, NCCH, CIA, RomFS; the "BLZ" backward LZ of .code and
 * of many games' files; Nintendo's LZ10 / LZ11 / LZ13; MSBT, the LMS message format); Paper Cut's own code. Plain C,
 * no game state: tests build it alone (tests/port/ctr_rom_test.c). Paths inside are as the game names them, from the
 * RomFS root: "/sound/stream/x.bcstm" ("x" and "/x" are the same). Any thread, one handle per thread. */

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    CTR_ROM_OK,
    CTR_ROM_UNREADABLE, /* not there, or can't be read */
    CTR_ROM_ENCRYPTED,  /* an NCSD / CIA / NCCH whose game data is encrypted: never read */
    CTR_ROM_NOT_3DS,    /* not a 3DS game's file or RomFS folder */
    CTR_ROM_DAMAGED,    /* its tables don't hold together (cut short, a bad dump) */
};

enum { CTR_ROM_NCSD = 1, CTR_ROM_CIA, CTR_ROM_NCCH, CTR_ROM_FOLDER, CTR_ROM_LIST };

typedef struct CtrRom CtrRom;

/* How a file is opened for reading (a content:// document on Android, a security-scoped one on iOS): NULL is
 * fopen, UTF-8 paths on Windows. Set once, before opening. */
typedef FILE* (*CtrRomOpenFn)(const char* path);
void ctrRomSetOpener(CtrRomOpenFn open);

/* A file (.3ds, .cci, .cia, .cxi: known by its bytes, never by its name) or a RomFS folder. NULL with *err one of
 * the above. */
CtrRom* ctrRomOpen(const char* path, int* err);
/* A flat list made by the caller (Android's picked folder): each file's path under the folder ("romfs/a/b.bin" or
 * "a/b.bin") and the document to open */
CtrRom* ctrRomOpenList(const char* const* paths, const char* const* docs, int count);
void ctrRomClose(CtrRom* r);

int ctrRomKind(const CtrRom* r);
/* From the NCCH header (0 / "" for a folder): the title ID, the product code ("CTR-P-AG5E"), the version */
uint64_t ctrRomTitleId(const CtrRom* r);
const char* ctrRomProductCode(const CtrRom* r);
int ctrRomVersion(const CtrRom* r);

/* Its RomFS files: each one's path ("/a/x"), size, and the index ctrRomFind gives */
int ctrRomCount(const CtrRom* r);
const char* ctrRomPath(const CtrRom* r, int i);
uint64_t ctrRomSize(const CtrRom* r, int i);
/* A path's index (case-insensitive, "/" in front or not), -1 none */
int ctrRomFind(const CtrRom* r, const char* path);
/* n bytes at off of file i into buf: the bytes read (short at the end, 0 on an error) */
size_t ctrRomRead(CtrRom* r, int i, uint64_t off, void* buf, size_t n);
/* A whole file as stored, malloc'd (free it), *size its size; NULL if it isn't there, past max, or can't be read */
void* ctrRomLoad(CtrRom* r, const char* path, size_t max, size_t* size);

/* The English words for an error (for portTr) */
const char* ctrRomError(int err);

/* ---- Compression ----
 * BLZ: the backward LZ (a footer: the compressed part's size and the size it grows by; read from the end; the bytes
 * before the compressed part as they are). LZ10 (type 0x10), LZ11 (0x11) and LZ13 (0x13: a 0x11 stream after a
 * 4-byte header) of the SDK's CX. */
enum { CTR_PACK_NONE, CTR_PACK_BLZ, CTR_PACK_LZ10, CTR_PACK_LZ11, CTR_PACK_LZ13 };
/* Which packing data looks like (a CGFX, BCSTM ... file that is plain gives CTR_PACK_NONE) and the size it
 * unpacks to (*outSize; <= max, else CTR_PACK_NONE) */
int ctrPackOf(const void* data, size_t size, size_t max, size_t* outSize);
/* data unpacked into out (ctrPackOf's size): 1 done, 0 damaged */
int ctrUnpack(int pack, const void* data, size_t size, void* out, size_t outSize);
/* data (malloc'd, owned from here on) unpacked when packed: the plain bytes (data itself when it wasn't; freed
 * when it was) and *size; NULL if damaged or past max */
void* ctrUnpackOwned(void* data, size_t* size, size_t max);

/* ---- MSBT text ("MsgStdBn": LBL1 labels, TXT2 UTF-16 strings) ---- */
typedef struct CtrMsbt CtrMsbt;
/* A copy of data parsed; NULL if it isn't MSBT */
CtrMsbt* ctrMsbtOpen(const void* data, size_t size);
void ctrMsbtClose(CtrMsbt* m);
/* Its messages in label order (the file's TXT2 order): count, label of i, i of label (-1 none), and the text of i as
 * UTF-8 with its control codes (0x0E tags, 0x0F ends) left out; "" past the end. Kept until closed. */
int ctrMsbtCount(const CtrMsbt* m);
const char* ctrMsbtLabel(const CtrMsbt* m, int i);
int ctrMsbtFind(const CtrMsbt* m, const char* label);
const char* ctrMsbtText(const CtrMsbt* m, int i);

#ifdef __cplusplus
}
#endif

#endif
