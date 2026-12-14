/* Knowing a Paper Mario 64 ROM and save from their bytes (port/include/port/pm64_rom_id.h). Plain C on
 * buffers only: tests/port/pm64_rom_id_test.c builds it alone. */
#include "port/pm64_rom_id.h"
#include "port/pm64.h"
#include <string.h>

static uint32_t be32(const uint8_t* p) {
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

/* --- byte order */

int portPm64RomOrder(const uint8_t* b) {
    if (b[0] == 0x80 && b[1] == 0x37 && b[2] == 0x12 && b[3] == 0x40) {
        return PM64_ORDER_Z64;
    }
    if (b[0] == 0x37 && b[1] == 0x80 && b[2] == 0x40 && b[3] == 0x12) {
        return PM64_ORDER_V64;
    }
    if (b[0] == 0x40 && b[1] == 0x12 && b[2] == 0x37 && b[3] == 0x80) {
        return PM64_ORDER_N64;
    }
    return PM64_ORDER_NONE;
}

int portPm64RomToBigEndian(uint8_t* rom, size_t size) {
    size_t i;
    if (rom == NULL || size < 0x1000 || (size & 3) != 0) {
        return 0;
    }
    switch (portPm64RomOrder(rom)) {
    case PM64_ORDER_Z64:
        return 1;
    case PM64_ORDER_V64:
        for (i = 0; i < size; i += 2) {
            const uint8_t t = rom[i];
            rom[i] = rom[i + 1];
            rom[i + 1] = t;
        }
        return 1;
    case PM64_ORDER_N64:
        for (i = 0; i < size; i += 4) {
            uint8_t t = rom[i];
            rom[i] = rom[i + 3];
            rom[i + 3] = t;
            t = rom[i + 1];
            rom[i + 1] = rom[i + 2];
            rom[i + 2] = t;
        }
        return 1;
    default:
        /* the iQue's image has no N64 boot word: known by its hash alone */
        return 2;
    }
}

/* --- the header: the cartridge's game code at 0x3B, "NMQ" and the region (E the Americas, J Japan, P Europe;
 * the European release is one image for its four languages) */

int portPm64RomHeaderVersion(const uint8_t* rom, size_t size) {
    if (rom == NULL || size < 0x40 || portPm64RomOrder(rom) != PM64_ORDER_Z64) {
        return PM64_NONE;
    }
    if (rom[0x3B] != 'N' || rom[0x3C] != 'M' || rom[0x3D] != 'Q') {
        return PM64_NONE;
    }
    switch (rom[0x3E]) {
    case 'E':
        return PM64_US;
    case 'J':
        return PM64_JP;
    case 'P':
        return PM64_PAL;
    default:
        return PM64_NONE;
    }
}

/* --- SHA-1 (FIPS 180-1) */

typedef struct {
    uint32_t h[5];
    uint8_t buf[64];
    size_t n;
} Sha1;

static uint32_t rol(uint32_t v, int s) {
    return v << s | v >> (32 - s);
}

static void sha1Block(Sha1* c, const uint8_t* p) {
    uint32_t w[80], a, b, d, e, f, k, t, cc;
    int i;
    for (i = 0; i < 16; i++) {
        w[i] = be32(p + i * 4);
    }
    for (; i < 80; i++) {
        w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    }
    a = c->h[0];
    b = c->h[1];
    cc = c->h[2];
    d = c->h[3];
    e = c->h[4];
    for (i = 0; i < 80; i++) {
        if (i < 20) {
            f = (b & cc) | (~b & d);
            k = 0x5A827999;
        } else if (i < 40) {
            f = b ^ cc ^ d;
            k = 0x6ED9EBA1;
        } else if (i < 60) {
            f = (b & cc) | (b & d) | (cc & d);
            k = 0x8F1BBCDC;
        } else {
            f = b ^ cc ^ d;
            k = 0xCA62C1D6;
        }
        t = rol(a, 5) + f + e + k + w[i];
        e = d;
        d = cc;
        cc = rol(b, 30);
        b = a;
        a = t;
    }
    c->h[0] += a;
    c->h[1] += b;
    c->h[2] += cc;
    c->h[3] += d;
    c->h[4] += e;
}

void portPm64Sha1(const void* data, size_t size, uint8_t out[20]) {
    const uint8_t* in = (const uint8_t*)data;
    Sha1 c = {{0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0}, {0}, 0};
    size_t i;
    const uint64_t bits = (uint64_t)size * 8;
    for (i = 0; i + 64 <= size; i += 64) {
        sha1Block(&c, in + i);
    }
    if (size > i) {
        memcpy(c.buf, in + i, size - i);
    }
    c.n = size - i;
    c.buf[c.n++] = 0x80;
    if (c.n > 56) {
        memset(c.buf + c.n, 0, 64 - c.n);
        sha1Block(&c, c.buf);
        c.n = 0;
    }
    memset(c.buf + c.n, 0, 56 - c.n);
    for (i = 0; i < 8; i++) {
        c.buf[56 + i] = (uint8_t)(bits >> (56 - 8 * i));
    }
    sha1Block(&c, c.buf);
    for (i = 0; i < 5; i++) {
        out[i * 4] = (uint8_t)(c.h[i] >> 24);
        out[i * 4 + 1] = (uint8_t)(c.h[i] >> 16);
        out[i * 4 + 2] = (uint8_t)(c.h[i] >> 8);
        out[i * 4 + 3] = (uint8_t)c.h[i];
    }
}

void portPm64Sha1Hex(const void* data, size_t size, char out[41]) {
    static const char kHex[] = "0123456789abcdef";
    uint8_t d[20];
    int i;
    portPm64Sha1(data, size, d);
    for (i = 0; i < 20; i++) {
        out[i * 2] = kHex[d[i] >> 4];
        out[i * 2 + 1] = kHex[d[i] & 15];
    }
    out[40] = '\0';
}

/* the four releases' unmodified images (the decomp's ver/<v>/checksum.sha1) */
static const struct {
    int version;
    const char* sha1;
} kKnown[] = {
    {PM64_US, "3837f44cda784b466c9a2d99df70d77c322b97a0"},
    {PM64_JP, "b9cca3ff260b9ff427d981626b82f96de73586d3"},
    {PM64_PAL, "2111d39265a317414d359e35a7d971c4dfa5f9e1"},
    {PM64_IQUE, "5c724685085eba796537573dd6f84aaddedc8582"},
};

int portPm64VersionBySha1(const char* hex) {
    size_t i;
    for (i = 0; hex != NULL && i < sizeof(kKnown) / sizeof(kKnown[0]); i++) {
        if (strcmp(hex, kKnown[i].sha1) == 0) {
            return kKnown[i].version;
        }
    }
    return PM64_NONE;
}

const char* portPm64Sha1Of(int version) {
    size_t i;
    for (i = 0; i < sizeof(kKnown) / sizeof(kKnown[0]); i++) {
        if (kKnown[i].version == version) {
            return kKnown[i].sha1;
        }
    }
    return "";
}

/* --- a Paper Mario save: the magic read through each byte order's map (byte p of the save as the game
 * wrote it is data[p ^ swap]: 0 as it is, 1 16-bit swapped, 3 32-bit swapped); nothing copied */

int portPm64SaveScan(const uint8_t* data, size_t size) {
    static const char kMagic[] = PM64_SAVE_MAGIC;
    const size_t len = sizeof(kMagic) - 1;
    static const size_t kSwap[3] = {0, 1, 3};
    int best = 0, o;
    if (data == NULL || size < 4 + len) {
        return 0;
    }
    for (o = 0; o < 3; o++) {
        const size_t s = kSwap[o];
        int n = 0;
        size_t p, k;
        /* (whole words only, so the swapped reads stay inside data) */
        for (p = 0; p + len <= (size & ~(size_t)3); p += 4) {
            for (k = 0; k < len && data[(p + k) ^ s] == (uint8_t)kMagic[k]; k++) {
            }
            n += k == len;
        }
        best = n > best ? n : best;
    }
    return best;
}
