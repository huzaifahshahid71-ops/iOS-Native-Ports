#ifndef PORT_PATCH_APPLY_H
#define PORT_PATCH_APPLY_H

/* Patches the player supplies for their own disc image (translations: port/include/port/translations.h,
 * docs/TRANSLATIONS.md), applied on their device (port/src/common/patch_apply_pc.c). Nothing here ships,
 * downloads or bundles a patch or any game data: the player's patch file and disc are read, a new image is
 * written beside them, and the disc file itself is never written.
 *
 * Formats: VCDIFF (RFC 3284, with the common delta tool's extensions: its per-window Adler-32 and its LZMA
 * secondary compression, read by a decoder of our own), BPS, IPS and PPF (1.0, 2.0, 3.0). Everything is read
 * through callbacks at an offset, so an image the size of a disc streams through a few megabytes. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_PATCH_UNKNOWN = 0,
    PORT_PATCH_VCDIFF,
    PORT_PATCH_BPS,
    PORT_PATCH_IPS,
    PORT_PATCH_PPF,
};

/* A file read at an offset: read returns the bytes read (fewer only at its end) or -1. size: its length. */
typedef struct PortPatchReader {
    void* user;
    int64_t (*read)(void* user, uint64_t offset, void* out, size_t len);
    uint64_t size;
} PortPatchReader;

/* The new image: write at an offset (1 ok, 0 failed), and read back what was written (copies from the
 * target: VCDIFF's target windows, BPS's TargetCopy). */
typedef struct PortPatchWriter {
    void* user;
    int (*write)(void* user, uint64_t offset, const void* data, size_t len);
    int64_t (*read)(void* user, uint64_t offset, void* out, size_t len);
} PortPatchWriter;

/* What a patch says about itself before it's applied. */
typedef struct PortPatchInfo {
    int format;            /* PORT_PATCH_* */
    int64_t sourceSize;    /* the disc it's for (BPS, PPF 2.0), else -1 */
    int64_t targetSize;    /* the image it makes (BPS), else -1 */
    uint32_t sourceCrc;    /* BPS: the source's CRC-32 */
    uint32_t targetCrc;    /* BPS: the result's CRC-32 */
    int hasCrcs;           /* BPS: the two above are known */
    int windowChecksums;   /* VCDIFF: every window carries an Adler-32 of what it makes */
    int secondary;         /* VCDIFF: 0 none, 1 DJW, 2 LZMA, 16 FGK (only none and LZMA are read) */
    int blockCheck;        /* PPF 2.0/3.0: 1024 bytes of the source to compare */
    char name[96];         /* VCDIFF's application header (the file names it was made from), PPF's description */
} PortPatchInfo;

/* The format by the file's first bytes (at least 8 of them), PORT_PATCH_UNKNOWN if none. */
int portPatchDetect(const uint8_t* head, size_t len);
/* The patch's header read into info; 0 with the reason in why if it isn't one that can be applied. */
int portPatchProbe(const PortPatchReader* patch, PortPatchInfo* info, char* why, size_t whySize);

/* progress(user, done, total): the patch's bytes read so far of its size; nonzero stops (cancelled). */
typedef int (*PortPatchProgress)(void* user, uint64_t done, uint64_t total);

enum { PORT_PATCH_FAILED = 0, PORT_PATCH_OK = 1, PORT_PATCH_CANCELLED = -1 };
/* Applies patch to source into target; *targetSize gets the result's length. PORT_PATCH_OK, or FAILED with
 * the reason in why (a wrong source disc, a damaged patch, a write that failed), or CANCELLED. */
int portPatchApply(const PortPatchReader* patch, const PortPatchReader* source, const PortPatchWriter* target,
                   uint64_t* targetSize, PortPatchProgress progress, void* user, char* why, size_t whySize);

/* Raw LZMA data in, exactly outLen bytes out (the mod manager's .7z archives, port/settings/features/mods_archive.cpp):
 * lzma2 0, 7z's LZMA (method 03 01 01: props its 5 bytes, lc + lp at most 4, as 7-Zip writes them), or 1, LZMA2
 * (method 21: props its 1 byte, the dictionary's size). 1 ok, 0 damaged or out of memory. */
int portLzmaDecodeRaw(int lzma2, const uint8_t* props, size_t propsLen, const uint8_t* in, size_t inLen, uint8_t* out,
                      size_t outLen);

/* CRC-32 (the zlib one): crc 0 to start, then the running value. */
uint32_t portPatchCrc32(uint32_t crc, const void* data, size_t len);
/* The CRC-32 of a whole file; progress as above (done of its size). Returns 0 if cancelled or unreadable
 * (*ok then 0). */
uint32_t portPatchCrc32File(const PortPatchReader* file, PortPatchProgress progress, void* user, int* ok);

/* --- GameCube disc images: what a patched image changes, file by file --- */

/* The parts of a disc image outside its file system that a patched image changed (portDiscDiff's *system). */
enum {
    PORT_DISC_HEADER = 1 << 0,    /* the disc header (boot.bin), its ID and title included */
    PORT_DISC_BI2 = 1 << 1,       /* bi2.bin */
    PORT_DISC_APPLOADER = 1 << 2, /* the apploader */
    PORT_DISC_DOL = 1 << 3,       /* main.dol: the game's code, which Paper Cut doesn't run */
    PORT_DISC_ID = 1 << 4,        /* the disc ID itself (a translation that renamed its game) */
};

/* Called once for every file of target that differs from source's file of the same path (or that source
 * hasn't): path ("/msg/US/global.txt"), and where it is in target. Nonzero stops (an error, or cancelled). */
typedef int (*PortDiscFileFn)(void* user, const char* path, uint64_t offset, uint32_t size);

/* Compares two GameCube disc images' file systems: onFile for each file target changed or added, removed
 * paths counted into *removed (they stay as the disc has them), the other parts changed into *system
 * (PORT_DISC_*). progress: target's bytes compared so far. PORT_PATCH_OK, FAILED (why: not a GameCube
 * image, a read that failed) or CANCELLED. */
int portDiscDiff(const PortPatchReader* source, const PortPatchReader* target, PortDiscFileFn onFile, void* user,
                 unsigned* system, int* removed, PortPatchProgress progress, void* progressUser, char* why,
                 size_t whySize);

/* Every file in a GameCube image's file system: onFile(path, where, size) as above (the mod manager's disc-file
 * mods: what the player's disc has). PORT_PATCH_OK, FAILED (why) or CANCELLED (onFile returned nonzero). */
int portDiscListFiles(const PortPatchReader* image, PortDiscFileFn onFile, void* user, char* why, size_t whySize);

/* The 6-character ID at the start of a GameCube image (out: 7 bytes, NUL-terminated); 0 if unreadable. */
int portDiscReadId(const PortPatchReader* image, char out[7]);

#ifdef __cplusplus
}
#endif

#endif
