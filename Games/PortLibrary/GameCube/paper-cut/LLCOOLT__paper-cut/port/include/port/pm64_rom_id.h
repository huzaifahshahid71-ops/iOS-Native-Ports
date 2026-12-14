#ifndef PORT_PM64_ROM_ID_H
#define PORT_PM64_ROM_ID_H

/* Knowing a Paper Mario 64 ROM and a Paper Mario 64 save from their bytes alone
 * (port/src/common/pm64_rom_id.c): no files, no settings, nothing else of the
 * game's, so tests/port/pm64_rom_id_test.c checks every region with made-up
 * headers (the owner of a ROM has one region; the others are checked here).
 *
 * A ROM links only by its SHA-1 (the four releases' unmodified images, as the
 * PM64 decomp's ver/<v>/checksum.sha1); its N64 header (game code NMQE, NMQJ,
 * NMQP) only says what it claims to be, for a clearer refusal of a changed one.
 * The iQue's image has no N64 header: known by its hash alone. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* An N64 ROM's byte order from its first 4 bytes */
enum {
    PM64_ORDER_NONE = 0, /* no N64 boot word (the iQue's image, or not a ROM) */
    PM64_ORDER_Z64 = 1,  /* big-endian, 80 37 12 40 */
    PM64_ORDER_V64 = 2,  /* 16-bit swapped, 37 80 40 12 */
    PM64_ORDER_N64 = 3,  /* 32-bit little-endian words, 40 12 37 80 */
};
int portPm64RomOrder(const uint8_t* first4);

/* Any byte order to big-endian (.z64) in place: 1 done (it had an N64 boot word), 2 left as it is (no boot
 * word: perhaps the iQue's image, known by its hash alone), 0 not a ROM at all (under 4 KB, or not a whole
 * number of 32-bit words). */
int portPm64RomToBigEndian(uint8_t* rom, size_t size);

/* The release a big-endian ROM's N64 header claims (game code "NMQ" + E, J or P at 0x3B): PM64_US, PM64_JP,
 * PM64_PAL; PM64_NONE for another game, no header, or under 0x40 bytes. */
int portPm64RomHeaderVersion(const uint8_t* rom, size_t size);

/* SHA-1 (FIPS 180-1) of data, and as 40 lower-case hex digits and a NUL */
void portPm64Sha1(const void* data, size_t size, uint8_t out[20]);
void portPm64Sha1Hex(const void* data, size_t size, char out[41]);
/* The release whose unmodified ROM has this SHA-1 (hex, lower case), PM64_NONE none; and a release's */
int portPm64VersionBySha1(const char* hex);
const char* portPm64Sha1Of(int version);

/* --- a Paper Mario 64 save (the PM64 bonus: port/include/port/pm64_save.h) */

/* Paper Mario 64's save block starts "Mario Story 006" (the decomp's fio.c: the game's saves and its
 * globals, every release). Emulators keep its 128 KB FlashRAM as it is (.fla) or swapped in 16- or 32-bit
 * words, some inside a bigger file of every save kind (RetroArch's .srm). How many such blocks data holds,
 * in the byte order with the most (0: no Paper Mario save). Only read. */
#define PM64_SAVE_MAGIC "Mario Story 006"
int portPm64SaveScan(const uint8_t* data, size_t size);

#ifdef __cplusplus
}
#endif

#endif
