/* Host unit test for knowing a Paper Mario 64 ROM and save from their bytes (port/include/port/pm64_rom_id.h),
 * with no ROM: made-up headers for every release (US, Japan, Europe; the iQue's image has none) in each byte
 * order (.z64, .v64, .n64), SHA-1 on the standard's own test strings, the four releases' known hashes, and
 * made-up saves (the save block's magic only) in each of the emulators' byte orders. Nothing of a real ROM or
 * save is in it. */
#include "port/pm64.h"
#include "port/pm64_rom_id.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int sFailures, sChecks;
#define CHECK(c)                                                                  \
    do {                                                                          \
        sChecks++;                                                                \
        if (!(c)) {                                                               \
            sFailures++;                                                          \
            fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #c); \
        }                                                                         \
    } while (0)

#define ROM_SIZE 0x2000

/* a made-up big-endian ROM: the N64 boot word, a name, the game code NMQ + region, then a pattern */
static void makeRom(uint8_t* rom, const char* name, const char* code) {
    size_t i;
    for (i = 0; i < ROM_SIZE; i++) {
        rom[i] = (uint8_t)(i * 7 + 3);
    }
    rom[0] = 0x80;
    rom[1] = 0x37;
    rom[2] = 0x12;
    rom[3] = 0x40;
    memset(rom + 0x20, ' ', 20);
    memcpy(rom + 0x20, name, strlen(name));
    memcpy(rom + 0x3B, code, 4);
}

/* big-endian to another order: 1 swaps 16-bit halves (.v64), 3 reverses 32-bit words (.n64) */
static void reorder(uint8_t* dst, const uint8_t* src, size_t size, int swap) {
    size_t i;
    for (i = 0; i < size; i++) {
        dst[i ^ (size_t)swap] = src[i];
    }
}

static void testSha1(void) {
    char hex[41];
    static const char kLong[] = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    portPm64Sha1Hex("", 0, hex);
    CHECK(strcmp(hex, "da39a3ee5e6b4b0d3255bfef95601890afd80709") == 0);
    portPm64Sha1Hex("abc", 3, hex);
    CHECK(strcmp(hex, "a9993e364706816aba3e25717850c26c9cd0d89d") == 0);
    portPm64Sha1Hex(kLong, strlen(kLong), hex);
    CHECK(strcmp(hex, "84983e441c3bd26ebaae4aa1f95129e5e54670f1") == 0);
    {
        /* a million a's: many blocks */
        char* m = (char*)malloc(1000000);
        CHECK(m != NULL);
        if (m != NULL) {
            memset(m, 'a', 1000000);
            portPm64Sha1Hex(m, 1000000, hex);
            CHECK(strcmp(hex, "34aa973cd4c4daa4f61eeb2bdbad27316534016f") == 0);
            free(m);
        }
    }
}

static void testKnownHashes(void) {
    static const int kVersions[] = {PM64_US, PM64_JP, PM64_PAL, PM64_IQUE};
    size_t i;
    for (i = 0; i < sizeof(kVersions) / sizeof(kVersions[0]); i++) {
        const char* h = portPm64Sha1Of(kVersions[i]);
        CHECK(strlen(h) == 40);
        CHECK(portPm64VersionBySha1(h) == kVersions[i]);
    }
    /* the US one as the decomp's ver/us/checksum.sha1 has it */
    CHECK(portPm64VersionBySha1("3837f44cda784b466c9a2d99df70d77c322b97a0") == PM64_US);
    CHECK(portPm64VersionBySha1("3837F44CDA784B466C9A2D99DF70D77C322B97A0") == PM64_NONE); /* (lower case only) */
    CHECK(portPm64VersionBySha1("0000000000000000000000000000000000000000") == PM64_NONE);
    CHECK(portPm64VersionBySha1("") == PM64_NONE);
    CHECK(portPm64VersionBySha1(NULL) == PM64_NONE);
    CHECK(strcmp(portPm64Sha1Of(PM64_NONE), "") == 0);
}

/* one release's made-up ROM in every byte order: the order known, put back to the same bytes, the header's
 * claim read, the same SHA-1 whatever order it came in */
static void testRegion(const char* name, const char* code, int expect) {
    uint8_t* be = (uint8_t*)malloc(ROM_SIZE);
    uint8_t* other = (uint8_t*)malloc(ROM_SIZE);
    char hexBe[41], hex[41];
    int swap;
    if (be == NULL || other == NULL) {
        CHECK(0);
        free(be);
        free(other);
        return;
    }
    makeRom(be, name, code);
    CHECK(portPm64RomOrder(be) == PM64_ORDER_Z64);
    CHECK(portPm64RomHeaderVersion(be, ROM_SIZE) == expect);
    portPm64Sha1Hex(be, ROM_SIZE, hexBe);
    for (swap = 0; swap <= 3; swap += 1) {
        if (swap == 2) {
            continue;
        }
        reorder(other, be, ROM_SIZE, swap);
        CHECK(portPm64RomOrder(other) == (swap == 0 ? PM64_ORDER_Z64 : swap == 1 ? PM64_ORDER_V64 : PM64_ORDER_N64));
        CHECK(portPm64RomToBigEndian(other, ROM_SIZE) == 1);
        CHECK(memcmp(other, be, ROM_SIZE) == 0);
        CHECK(portPm64RomHeaderVersion(other, ROM_SIZE) == expect);
        portPm64Sha1Hex(other, ROM_SIZE, hex);
        CHECK(strcmp(hex, hexBe) == 0);
        /* a made-up image is never one of the four known */
        CHECK(portPm64VersionBySha1(hex) == PM64_NONE);
    }
    free(be);
    free(other);
}

static void testRegions(void) {
    testRegion("PAPER MARIO", "NMQE", PM64_US);
    testRegion("MARIO STORY", "NMQJ", PM64_JP);
    testRegion("PAPER MARIO", "NMQP", PM64_PAL);
    /* another game, or a region Paper Mario never had */
    testRegion("SUPER MARIO 64", "NSME", PM64_NONE);
    testRegion("PAPER MARIO", "NMQD", PM64_NONE);
    testRegion("PAPER MARIO", "XMQE", PM64_NONE);
}

/* the iQue's image: no N64 boot word, left as it is (known by its hash alone); not a ROM: too small or not
 * whole words */
static void testIqueAndJunk(void) {
    uint8_t* rom = (uint8_t*)malloc(ROM_SIZE);
    uint8_t* copy = (uint8_t*)malloc(ROM_SIZE);
    size_t i;
    if (rom == NULL || copy == NULL) {
        CHECK(0);
        free(rom);
        free(copy);
        return;
    }
    for (i = 0; i < ROM_SIZE; i++) {
        rom[i] = (uint8_t)(i * 13 + 1);
    }
    rom[0] = 0x3C; /* (an instruction, not the boot word) */
    rom[1] = 0x08;
    rom[2] = 0xA4;
    rom[3] = 0x60;
    memcpy(copy, rom, ROM_SIZE);
    CHECK(portPm64RomOrder(rom) == PM64_ORDER_NONE);
    CHECK(portPm64RomToBigEndian(rom, ROM_SIZE) == 2);
    CHECK(memcmp(rom, copy, ROM_SIZE) == 0);
    CHECK(portPm64RomHeaderVersion(rom, ROM_SIZE) == PM64_NONE);
    /* too small, not whole words, nothing */
    makeRom(rom, "PAPER MARIO", "NMQE");
    CHECK(portPm64RomToBigEndian(rom, 0x800) == 0);
    CHECK(portPm64RomToBigEndian(rom, ROM_SIZE - 2) == 0);
    CHECK(portPm64RomToBigEndian(NULL, ROM_SIZE) == 0);
    CHECK(portPm64RomHeaderVersion(rom, 0x3F) == PM64_NONE);
    CHECK(portPm64RomHeaderVersion(NULL, ROM_SIZE) == PM64_NONE);
    /* a .v64 header is read only once put in order */
    reorder(copy, rom, ROM_SIZE, 1);
    CHECK(portPm64RomHeaderVersion(copy, ROM_SIZE) == PM64_NONE);
    free(rom);
    free(copy);
}

/* made-up saves: 128 KB of FlashRAM with the save block's magic at the game's places, as each emulator keeps it */
#define FLASH_SIZE 0x20000
#define SRM_SIZE 0x48800 /* RetroArch's mupen64plus: EEPROM, four Controller Paks, SRAM, then the FlashRAM */
#define SRM_FLASH 0x28800

static void putMagic(uint8_t* flash, size_t at) {
    memcpy(flash + at, PM64_SAVE_MAGIC, strlen(PM64_SAVE_MAGIC));
}

static void testSaves(void) {
    uint8_t* flash = (uint8_t*)calloc(1, FLASH_SIZE);
    uint8_t* other = (uint8_t*)calloc(1, SRM_SIZE);
    int swap;
    if (flash == NULL || other == NULL) {
        CHECK(0);
        free(flash);
        free(other);
        return;
    }
    CHECK(portPm64SaveScan(flash, FLASH_SIZE) == 0);
    /* the globals and two of the game's saves */
    putMagic(flash, 0x0000);
    putMagic(flash, 0x2000);
    putMagic(flash, 0x6000);
    CHECK(portPm64SaveScan(flash, FLASH_SIZE) == 3);
    for (swap = 1; swap <= 3; swap += 2) {
        reorder(other, flash, FLASH_SIZE, swap);
        CHECK(portPm64SaveScan(other, FLASH_SIZE) == 3);
    }
    /* inside a RetroArch .srm */
    memset(other, 0xFF, SRM_SIZE);
    memcpy(other + SRM_FLASH, flash, FLASH_SIZE);
    CHECK(portPm64SaveScan(other, SRM_SIZE) == 3);
    /* not a save: another game's, an empty file, a cut-off magic, short or NULL */
    memset(flash, 0, FLASH_SIZE);
    memcpy(flash + 0x100, "Mario Story 00", 14);
    CHECK(portPm64SaveScan(flash, FLASH_SIZE) == 0);
    memcpy(flash + 0x200, "MARIO STORY 006", 15);
    CHECK(portPm64SaveScan(flash, FLASH_SIZE) == 0);
    putMagic(flash, FLASH_SIZE - 16);
    CHECK(portPm64SaveScan(flash, FLASH_SIZE) == 1);
    CHECK(portPm64SaveScan(flash, FLASH_SIZE - 4) == 0); /* (cut off before its end) */
    CHECK(portPm64SaveScan(flash, 8) == 0);
    CHECK(portPm64SaveScan(NULL, FLASH_SIZE) == 0);
    free(flash);
    free(other);
}

int main(void) {
    testSha1();
    testKnownHashes();
    testRegions();
    testIqueAndJunk();
    testSaves();
    printf("pm64_rom_id_test: %d checks, %d failures\n", sChecks, sFailures);
    return sFailures != 0;
}
