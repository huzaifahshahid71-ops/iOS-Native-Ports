/* Star Haven's own room (port/include/port/pm64_media.h, portPm64HavenRoomMake; its script:
 * pm64_haven_aurora.c). The room is ours: its map file (m/<HAVEN_FILES>/d) is written by
 * tools/port/gen_haven_room.py from geometry of our own and built in (haven_room_map.inc: vertices, colours, joint
 * and texture names, nothing from the disc); its textures are images the art recipe
 * port/assets/luigi/art/recipes/star_haven.recipe makes from the player's own disc ("Preparing graphics"), packed
 * here into the room's texture file (m/<HAVEN_FILES>/t) in the order the map file's texture table names them; its
 * camera road (m/<HAVEN_FILES>/c) is the disc's own straight one of tik_05, read from the player's disc. All three
 * are handed to the game as the host's disc files (portModsSetHostFile), so the game's own map driver draws, lights
 * and collides the room as any other. */
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "port/art_recipe.h"
#include "port/mods.h"
#include "port/pm64_media.h"
#include "port/png_read.h"

#include <dolphin/dvd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const unsigned char kMap[] = {
#include "haven_room_map.inc"
};

#define LOG(...) (printf("[pm64] haven room: " __VA_ARGS__), putchar('\n'), portLogFlushSoon())
#define MAX_TEX 16

static uint32_t be32(const uint8_t* p) {
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

static void put32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

/* the map file's texture table: its names, in the order the texture file must hold them; their count, or -1 */
static int textureNames(const char* names[MAX_TEX]) {
    const uint8_t* f = kMap;
    const uint32_t size = (uint32_t)sizeof(kMap);
    uint32_t dataSize, relCount, chunks, externs, at, strings, i;
    if (size < 0x20 || be32(f) != size) {
        return -1;
    }
    dataSize = be32(f + 4);
    relCount = be32(f + 8);
    chunks = be32(f + 0xC);
    externs = be32(f + 0x10);
    at = 0x20 + dataSize + 4 * relCount;
    strings = at + 8 * chunks + 8 * externs;
    if (strings > size) {
        return -1;
    }
    for (i = 0; i < chunks; i++) {
        const uint32_t off = be32(f + at + 8 * i), name = be32(f + at + 8 * i + 4);
        uint32_t n, k;
        if (strings + name >= size || strcmp((const char*)f + strings + name, "texture_table") != 0) {
            continue;
        }
        if (off + 4 > dataSize || (n = be32(f + 0x20 + off)) > MAX_TEX || off + 4 + 4 * n > dataSize) {
            return -1;
        }
        for (k = 0; k < n; k++) {
            const uint32_t s = be32(f + 0x20 + off + 4 + 4 * k); /* (data-relative, as relocated) */
            if (s >= dataSize) {
                return -1;
            }
            names[k] = (const char*)f + 0x20 + s;
        }
        return (int)n;
    }
    return -1;
}

/* GX RGBA8: 4x4 tiles, each its AR pairs then its GB pairs */
static void rgba8(const uint8_t* px, int w, int h, uint8_t* out) {
    int bx, by, i;
    for (by = 0; by < h; by += 4) {
        for (bx = 0; bx < w; bx += 4) {
            for (i = 0; i < 16; i++) {
                const int x = bx + i % 4, y = by + i / 4;
                const uint8_t* t = x < w && y < h ? px + ((size_t)y * w + x) * 4 : NULL;
                out[2 * i] = t ? t[3] : 0;
                out[2 * i + 1] = t ? t[0] : 0;
                out[32 + 2 * i] = t ? t[1] : 0;
                out[33 + 2 * i] = t ? t[2] : 0;
            }
            out += 64;
        }
    }
}

/* the room's texture file: each named recipe image as RGBA8 (linear filters, one level); NULL if one isn't made */
static uint8_t* textures(const char* const* names, int n, uint32_t* outSize) {
    int w[MAX_TEX], h[MAX_TEX], i;
    uint8_t* px[MAX_TEX];
    uint8_t* tpl = NULL;
    uint32_t size, at;
    memset(px, 0, sizeof(px));
    size = 0xC + 8 * (uint32_t)n + 0x24 * (uint32_t)n;
    size = (size + 31) & ~31u;
    for (i = 0; i < n; i++) {
        char path[96];
        unsigned int pngSize = 0;
        const void* png;
        snprintf(path, sizeof(path), "art/haven/%s.png", names[i]);
        if ((png = portArtAssetData(path, &pngSize)) == NULL || !portPngRead(png, pngSize, &w[i], &h[i], &px[i]) ||
            w[i] <= 0 || h[i] <= 0 || w[i] > 1024 || h[i] > 1024) {
            LOG("%s couldn't be made from this disc", path);
            goto out;
        }
        size += (uint32_t)(((w[i] + 3) & ~3) * ((h[i] + 3) & ~3) * 4);
        size = (size + 31) & ~31u;
    }
    if ((tpl = (uint8_t*)calloc(1, size)) == NULL) {
        goto out;
    }
    put32(tpl, 0x0020AF30u);
    put32(tpl + 4, (uint32_t)n);
    put32(tpl + 8, 0xC);
    at = (0xC + 8 * (uint32_t)n + 0x24 * (uint32_t)n + 31) & ~31u;
    for (i = 0; i < n; i++) {
        uint8_t* hdr = tpl + 0xC + 8 * n + 0x24 * i;
        put32(tpl + 0xC + 8 * i, (uint32_t)(hdr - tpl));
        put32(tpl + 0xC + 8 * i + 4, 0);
        hdr[0] = (uint8_t)(h[i] >> 8), hdr[1] = (uint8_t)h[i];
        hdr[2] = (uint8_t)(w[i] >> 8), hdr[3] = (uint8_t)w[i];
        put32(hdr + 4, 6); /* GX_TF_RGBA8 */
        put32(hdr + 8, at);
        put32(hdr + 0xC, 1); /* wrap S, T: repeat (the material's samplers say so too) */
        put32(hdr + 0x10, 1);
        put32(hdr + 0x14, 1); /* min, mag filter: linear */
        put32(hdr + 0x18, 1);
        rgba8(px[i], w[i], h[i], tpl + at);
        at += (uint32_t)(((w[i] + 3) & ~3) * ((h[i] + 3) & ~3) * 4);
        at = (at + 31) & ~31u;
    }
    *outSize = size;
out:
    for (i = 0; i < n; i++) {
        free(px[i]);
    }
    return tpl;
}

/* a disc file (malloc'd), or NULL */
static uint8_t* readDisc(const char* path, uint32_t* size) {
    DVDFileInfo info;
    uint8_t* data;
    uint32_t len;
    if (!DVDOpen(path, &info)) {
        return NULL;
    }
    *size = info.length;
    len = (*size + 31) & ~31u;
    data = (uint8_t*)malloc(len ? len : 32);
    if (data != NULL && DVDReadPrio(&info, data, (s32)len, 0, 2) < 0) {
        free(data);
        data = NULL;
    }
    DVDClose(&info);
    return data;
}

int portPm64HavenRoomMake(void) {
    static int sMade = -1;
    const char* names[MAX_TEX];
    uint8_t *tpl, *road;
    uint32_t tplSize = 0, roadSize = 0;
    int n;
    if (sMade >= 0) {
        return sMade;
    }
    sMade = 0;
    if (getenv("TTYD_HAVEN_TIK05") != NULL) { /* (tests: the room as it was, on tik_05's files) */
        LOG("off ($TTYD_HAVEN_TIK05)");
        return 0;
    }
    if ((n = textureNames(names)) <= 0) {
        LOG("the built-in map file is damaged");
        return 0;
    }
    if ((tpl = textures(names, n, &tplSize)) == NULL) {
        return 0;
    }
    if ((road = readDisc("m/tik_05/c", &roadSize)) == NULL) {
        LOG("the disc's camera road (m/tik_05/c) is missing");
        free(tpl);
        return 0;
    }
    portModsSetHostFile("/m/" PORT_PM64_HAVEN_FILES "/d", kMap, sizeof(kMap));
    portModsSetHostFile("/m/" PORT_PM64_HAVEN_FILES "/t", tpl, tplSize);
    portModsSetHostFile("/m/" PORT_PM64_HAVEN_FILES "/c", road, roadSize);
    free(tpl);
    free(road);
    LOG("made: its map (%u bytes), %d textures from the disc (%u bytes)", (unsigned)sizeof(kMap), n,
        (unsigned)tplSize);
    sMade = 1;
    return 1;
}
