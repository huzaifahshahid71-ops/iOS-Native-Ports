/* Super Paper Mario's models through the game's own animation driver (port/include/port/spm.h): SPM's /a/ AnimPose
 * files are TTYD's format, header and animation blocks alike (spm-decomp's spm-headers animdrv.h against our
 * include/driver/animdrv.h: the same 0x1B0 header, the same 0x5C AnimData). So one is read from the player's linked
 * disc, LZ77 undone if it was packed, checked (port/include/port/anim_check.h) and handed to the game as a file of
 * its own under a name of ours ("spm_<name>", and its texture "spm_<texture>-"), which animPoseEntry then loads
 * like any of the disc's. Nothing is written anywhere: the files live in memory for this run.
 *
 * Tests: $TTYD_SPM_MODEL=<a model's file name> (or "first": the first of /a/ that passes) puts that model beside
 * Mario in the field, playing its first animation ("[spm] model ...: drawn beside Mario"). */
#include "port/spm.h"
#include "port/pixl.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/animdrv.h"
#include "driver/dispdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "port/anim_check.h"
#include "port/costume.h"
#include "port/luigi.h"
#include "port/mods.h"
#include "port/tpl_pc.h" /* PORT_TPL_VERSION: a texture file is a texture palette */
#include "system.h"
#include <dolphin/dvd.h>
#include <dolphin/mtx.h>

#define MODEL_MAX (8u << 20)
#define INSTALLED_MAX 96 /* (13 Pixls and ~19 gate and effect models already filled 32: past it, each use read the
                            model from the disc and handed it over again) */

static char sInstalled[INSTALLED_MAX][64]; /* the SPM files handed to the game this run */
static int sInstalledCount;

/* Models given animations of ours (a pack, as Play as's models: luigi_model_pc.c portPlayAsPackMerge). Mr. L
 * (a/e_dark_luigi, the Super Paper Mario bosses' Mr. L): Play as Luigi's battle hammer swings on his own model, the
 * hammer in his front glove (tools/port/mrl_pack.py, port/assets/luigi/mrl_anims.bin) */
extern const unsigned char portMrlPack[];
extern const unsigned int portMrlPack_size;
static const struct {
    const char* model;
    const unsigned char* pack;
    const unsigned int* size;
} kPacks[] = {{"e_dark_luigi", portMrlPack, &portMrlPack_size}};
static unsigned char sPacked[sizeof(kPacks) / sizeof(kPacks[0])];
static uint32_t be32(const unsigned char* p);

int portSpmModelPacked(const char* spmName) {
    size_t k;
    for (k = 0; k < sizeof(kPacks) / sizeof(kPacks[0]); k++) {
        if (strcmp(kPacks[k].model, spmName) == 0) {
            return sPacked[k];
        }
    }
    return 0;
}

/* the model and its textures with its pack, if it has one (else as they are; why logged) */
static void packApply(const char* spmName, unsigned char** m, size_t* mSize, unsigned char** t, size_t* tSize) {
    size_t k;
    for (k = 0; k < sizeof(kPacks) / sizeof(kPacks[0]); k++) {
        unsigned char *pm, *pt;
        unsigned int pmSize, ptSize;
        char why[200];
        if (strcmp(kPacks[k].model, spmName) != 0) {
            continue;
        }
        if (!portPlayAsPackMerge(*m, (unsigned int)*mSize, *t, (unsigned int)*tSize, kPacks[k].pack, *kPacks[k].size,
                                 spmName, &pm, &pmSize, &pt, &ptSize, why, (int)sizeof(why))) {
            printf("[spm] a/%s: its animations of ours not added (%s)\n", spmName, why);
            return;
        }
        free(*m);
        free(*t);
        *m = pm, *mSize = pmSize, *t = pt, *tSize = ptSize;
        sPacked[k] = 1;
        printf("[spm] a/%s: its animations of ours added (%u animations now)\n", spmName, be32(pm + 0x148));
        return;
    }
}

static uint32_t be32(const unsigned char* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

/* a model file's first animation's name (the anim table at 0x1AC, its count at 0x148), "" none */
static void firstAnim(const unsigned char* m, size_t size, char* out, size_t outSize) {
    const uint32_t count = be32(m + 0x148), at = be32(m + 0x1AC);
    out[0] = '\0';
    if (count > 0 && at + 0x40 <= size) {
        snprintf(out, outSize, "%.59s", (const char*)m + at);
    }
}

/* Gear Super Paper Mario shows and hides from its own code, never from an animation: in its models it's visible
 * by default, so drawn as it is every hero would wear Chapter 4's space helmet and the sprout on top of it. The
 * group table (0x1A8, 0x58 each: name, brother, child, shape, visibility index) and the default visibility
 * (0x1A0, a byte each) are offsets in the file as it's stored. */
#define GEAR_DEPTH 16
static const char* const kGear[] = {"Sp_boushi|all", "Kinome|all"};
/* And the other way: a part Super Paper Mario's code shows that the file hides by default. Boomer's body colour
 * (FRY_bakudan's body_col_01..03, all hidden in the file: drawn as stored he is a ring with wings, his fuse and his
 * eyes, no bomb): the first, his blue */
static const char* const kShown[] = {"body_col_01"};

/* group g and everything under it (its child, the child's brothers, theirs ...) hidden */
static int hideSubtree(unsigned char* m, size_t size, uint32_t groups, uint32_t vis, int32_t count, int32_t g,
                       int depth) {
    const unsigned char* e;
    int32_t c, v;
    int n = 0, steps;
    if (g < 0 || g >= count || depth > GEAR_DEPTH) {
        return 0;
    }
    e = m + groups + (size_t)g * 0x58;
    v = (int32_t)be32(e + 0x4C);
    if (v >= 0 && vis + (uint32_t)v < size) {
        m[vis + (uint32_t)v] = 0;
        n++;
    }
    /* its children: the child, then that one's brothers (bounded: a bad chain can't loop forever) */
    for (c = (int32_t)be32(e + 0x44), steps = 0; c >= 0 && c < count && steps < count; steps++) {
        n += hideSubtree(m, size, groups, vis, count, c, depth + 1);
        c = (int32_t)be32(m + groups + (size_t)c * 0x58 + 0x40);
    }
    return n;
}

/* A model's helper groups Super Paper Mario's code uses and never draws. Bonechill (a/e_shinigami): GUN, its g_center,
 * g_exit and five barrels, a golden block-like marker his ice shots are aimed and launched from (every animation keeps
 * it on: his own game never shows it). Drawn, it stood beside him as a yellow box in every still (bossfx sweep,
 * 2026-12-01; it was taken for his lower body and its black barrel sides whitened to show its gold): its groups lose
 * their shapes */
static const struct {
    const char* model;
    const char* group;
} kHelper[] = {{"e_shinigami", "GUN"}};

/* group g and everything under it drawn by no shape (its visibility alone isn't enough: an animation's visibility
 * steps add to it, and D_9B's first one takes 1 off, which from 0 would show it) */
static int unshapeSubtree(unsigned char* m, uint32_t groups, int32_t count, int32_t g, int depth) {
    unsigned char* e;
    int32_t c;
    int n = 0, steps;
    if (g < 0 || g >= count || depth > GEAR_DEPTH) {
        return 0;
    }
    e = m + groups + (size_t)g * 0x58;
    if ((int32_t)be32(e + 0x48) >= 0) {
        memset(e + 0x48, 0xFF, 4);
        n++;
    }
    for (c = (int32_t)be32(e + 0x44), steps = 0; c >= 0 && c < count && steps < count; steps++) {
        n += unshapeSubtree(m, groups, count, c, depth + 1);
        c = (int32_t)be32(m + groups + (size_t)c * 0x58 + 0x40);
    }
    return n;
}

int portSpmModelHideGear(unsigned char* m, size_t size) {
    uint32_t groups, vis;
    int32_t count, g;
    size_t k;
    int n = 0;
    if (m == NULL || size < 0x1B0) {
        return 0;
    }
    count = (int32_t)be32(m + 0x144);
    vis = be32(m + 0x1A0);
    groups = be32(m + 0x1A8);
    if (count <= 0 || groups >= size || (size - groups) / 0x58 < (size_t)count || vis >= size) {
        return 0;
    }
    {
        /* Texture binds with a type (0x8 of each 0x40-byte bind): in TTYD a slot its code fills (animdrv's
         * ChangeTexture), drawn without a texture until then; in Super Paper Mario its own code's (Bonechill,
         * a/e_shinigami: 92 of his 113, numbered from 90, the textures it swaps as his scales fall). Nothing here
         * fills them, so each draws the texture it names: kept, he was black but for his teeth and his eyes */
        const uint32_t binds = be32(m + 0x198), nBinds = be32(m + 0x134);
        uint32_t i;
        int typed = 0;
        for (i = 0; i < nBinds && (uint64_t)binds + (uint64_t)(i + 1) * 0x40 <= size; i++) {
            unsigned char* type = m + binds + (size_t)i * 0x40 + 0x8;
            if (be32(type) != 0) {
                memset(type, 0, 4);
                typed++;
            }
        }
        if (typed > 0) {
            printf("[spm] %.63s: %d texture binds with a type drawn as plain textures\n", (const char*)m + 0x4, typed);
        }
        n += typed;
    }
    for (g = 0; g < count; g++) {
        const char* name = (const char*)m + groups + (size_t)g * 0x58;
        for (k = 0; k < sizeof(kHelper) / sizeof(kHelper[0]); k++) {
            if (strncmp((const char*)m + 0x4, kHelper[k].model, 64) == 0 && strncmp(name, kHelper[k].group, 64) == 0) {
                const int c = unshapeSubtree(m, groups, count, g, 0);
                printf("[spm] %s: its helper %s hidden (%d shapes)\n", kHelper[k].model, kHelper[k].group, c);
                n += c;
            }
        }
        for (k = 0; k < sizeof(kGear) / sizeof(kGear[0]); k++) {
            if (strncmp(name, kGear[k], 64) == 0) {
                n += hideSubtree(m, size, groups, vis, count, g, 0);
            }
        }
        for (k = 0; k < sizeof(kShown) / sizeof(kShown[0]); k++) {
            const int32_t v = (int32_t)be32(m + groups + (size_t)g * 0x58 + 0x4C);
            if (strncmp(name, kShown[k], 64) == 0 && v >= 0 && vis + (uint32_t)v < size) {
                m[vis + (uint32_t)v] = 1;
                n++;
            }
        }
    }
    return n;
}

int portSpmModelAnims(const char* spmName, char* names, int max, int nameSize, float bbox[6]) {
    char path[128];
    unsigned char* m;
    size_t mSize = 0;
    uint32_t count, at, i;
    int n = 0;
    snprintf(path, sizeof(path), "a/%s", spmName);
    if (!portSpmLinked() || names == NULL || max <= 0 || nameSize <= 1 ||
        (m = (unsigned char*)portSpmLoad(path, MODEL_MAX, &mSize)) == NULL) {
        return -1;
    }
    if (mSize < 0x1B0) {
        free(m);
        return -1;
    }
    count = be32(m + 0x148);
    at = be32(m + 0x1AC);
    for (i = 0; i < count && n < max && at + (i + 1) * 0x40 <= mSize; i++) {
        snprintf(names + (size_t)n * nameSize, (size_t)nameSize, "%.*s", nameSize - 1 < 59 ? nameSize - 1 : 59,
                 (const char*)m + at + i * 0x40);
        n++;
    }
    if (bbox != NULL) {
        for (i = 0; i < 6; i++) {
            const uint32_t w = be32(m + 0xD0 + i * 4);
            memcpy(&bbox[i], &w, sizeof(float));
        }
    }
    free(m);
    return n;
}

/* A texture palette holding the developers' 32x32 test picture: a black "front" or "back" kanji on cream
 * (CMPR), known by its image's FNV-1a 64. Super Paper Mario's paper-door rigs (a/OFF_doorL, OFF_doorR, OFF_door2,
 * OFF_door_bg and their _v) carry it: its rooms dress them with their own door picture at run time, and on their own
 * they show the test picture (TTYD's unused a/nakayama_test- is the same file, filemgr.c refuses it). Placed as
 * Dottie's tiny door, one floated over Rogueport's drain on an iPhone. 1: the palette has it */
static int tplImageIsTest(const unsigned char* t, size_t size, uint32_t i) {
    static const uint64_t kTest[] = {0x6B01BE335146FD2Eull /* back */, 0x1AADCB9DB9561A3Eull /* front */};
    const uint32_t table = size >= 12 ? be32(t + 8) : 0;
    uint32_t head, data, k;
    uint64_t h = 0xCBF29CE484222325ull;
    if (size < 12 || (size_t)table + (size_t)(i + 1) * 8 > size) {
        return 0;
    }
    head = be32(t + table + i * 8);
    if ((size_t)head + 12 > size || be32(t + head) != (32u << 16 | 32u) || be32(t + head + 4) != 14 /* CMPR */) {
        return 0;
    }
    data = be32(t + head + 8);
    if ((size_t)data + 512 > size) {
        return 0;
    }
    for (k = 0; k < 512; k++) {
        h = (h ^ t[data + k]) * 0x100000001B3ull;
    }
    for (k = 0; k < sizeof(kTest) / sizeof(kTest[0]); k++) {
        if (h == kTest[k]) {
            return 1;
        }
    }
    return 0;
}

static int tplHasTestPicture(const unsigned char* t, size_t size) {
    const uint32_t count = size >= 12 ? be32(t + 4) : 0;
    uint32_t i;
    for (i = 0; i < count && i < 4096; i++) {
        if (tplImageIsTest(t, size, i)) {
            return 1;
        }
    }
    return 0;
}

static unsigned char* readDisc(const char* path, size_t* size) {
    DVDFileInfo info;
    unsigned char* data;
    uint32_t len;
    if (DVDConvertPathToEntrynum(path) == -1 || !DVDOpen(path, &info)) {
        return NULL;
    }
    *size = info.length;
    len = (info.length + 31) & ~31u;
    data = (unsigned char*)malloc(len);
    if (data != NULL && DVDReadPrio(&info, data, (s32)len, 0, 2) < 0) {
        free(data);
        data = NULL;
    }
    DVDClose(&info);
    return data;
}

/* bytes of a GX image's top level (formats without a palette), 0 not one of those */
static size_t gxImageBytes(uint32_t fmt, uint32_t w, uint32_t h) {
    uint32_t bw, bh, bytes = 32;
    switch (fmt) {
        case 0:  /* I4 */
        case 14: /* CMPR */
            bw = 8, bh = 8;
            break;
        case 1: /* I8 */
        case 2: /* IA4 */
            bw = 8, bh = 4;
            break;
        case 3: /* IA8 */
        case 4: /* RGB565 */
        case 5: /* RGB5A3 */
            bw = 4, bh = 4;
            break;
        case 6: /* RGBA8 */
            bw = 4, bh = 4, bytes = 64;
            break;
        default:
            return 0;
    }
    return (size_t)((w + bw - 1) / bw) * ((h + bh - 1) / bh) * bytes;
}

/* A bare rig dressed the way Super Paper Mario's rooms dress them: every test-picture image of its texture palette
 * replaced, at run time, by a door picture from one of TTYD's own rooms (m/<map>/t, the image the map's
 * texture_table names <tex>). Nothing of either disc is kept or written: the recipe is the two names. The new
 * palette in *t (the old one freed); 0 and why if the picture isn't there or isn't a plain image */
static int tplDress(unsigned char** t, size_t* tSize, const char* map, const char* tex, char* why, size_t whySize) {
    char path[64];
    unsigned char *d, *mt, *out;
    size_t dSize = 0, mtSize = 0, imgBytes, at;
    uint32_t dataSize, relCount, chunkCount, externCount, chunks, strings, texTable = 0, n, i, index = 0xFFFFFFFFu;
    uint32_t head, w, h, fmt, src, count, replaced = 0;
    snprintf(path, sizeof(path), "m/%s/d", map);
    d = readDisc(path, &dSize);
    if (d == NULL || dSize < 0x20) {
        snprintf(why, whySize, "no %s for its door picture", path);
        free(d);
        return 0;
    }
    dataSize = be32(d + 4), relCount = be32(d + 8), chunkCount = be32(d + 12), externCount = be32(d + 16);
    chunks = 0x20 + dataSize + relCount * 4;
    strings = chunks + chunkCount * 8 + externCount * 8;
    for (i = 0; i < chunkCount && (size_t)chunks + (i + 1) * 8 <= dSize && chunkCount < 64; i++) {
        const uint32_t name = strings + be32(d + chunks + i * 8 + 4);
        if (name < dSize && strncmp((const char*)d + name, "texture_table", dSize - name) == 0) {
            texTable = 0x20 + be32(d + chunks + i * 8);
        }
    }
    n = texTable != 0 && (size_t)texTable + 4 <= dSize ? be32(d + texTable) : 0;
    for (i = 0; i < n && i < 1024 && (size_t)texTable + 8 + i * 4 <= dSize; i++) {
        const uint32_t name = 0x20 + be32(d + texTable + 4 + i * 4);
        if (name < dSize && strncmp((const char*)d + name, tex, dSize - name) == 0 &&
            memchr(d + name, 0, dSize - name) != NULL && strlen((const char*)d + name) == strlen(tex)) {
            index = i;
            break;
        }
    }
    free(d);
    if (index == 0xFFFFFFFFu) {
        snprintf(why, whySize, "%s has no texture %s for its door picture", path, tex);
        return 0;
    }
    snprintf(path, sizeof(path), "m/%s/t", map);
    mt = readDisc(path, &mtSize);
    if (mt == NULL || mtSize < 12 || be32(mt) != PORT_TPL_VERSION || index >= be32(mt + 4) ||
        (size_t)be32(mt + 8) + (index + 1) * 8 > mtSize) {
        snprintf(why, whySize, "%s has no image %u for its door picture", path, (unsigned)index);
        free(mt);
        return 0;
    }
    head = be32(mt + be32(mt + 8) + index * 8);
    if ((size_t)head + 12 > mtSize) {
        snprintf(why, whySize, "%s image %u is cut short", path, (unsigned)index);
        free(mt);
        return 0;
    }
    h = be32(mt + head) >> 16, w = be32(mt + head) & 0xFFFF, fmt = be32(mt + head + 4), src = be32(mt + head + 8);
    imgBytes = gxImageBytes(fmt, w, h);
    if (imgBytes == 0 || (size_t)src + imgBytes > mtSize) {
        snprintf(why, whySize, "%s image %s (format %u) isn't a plain image", path, tex, (unsigned)fmt);
        free(mt);
        return 0;
    }
    at = (*tSize + 31) & ~(size_t)31;
    out = (unsigned char*)calloc(1, at + imgBytes);
    if (out == NULL) {
        free(mt);
        snprintf(why, whySize, "out of memory");
        return 0;
    }
    memcpy(out, *t, *tSize);
    memcpy(out + at, mt + src, imgBytes);
    free(mt);
    count = be32(out + 4);
    for (i = 0; i < count && i < 4096; i++) {
        unsigned char* hd;
        if (!tplImageIsTest(*t, *tSize, i)) {
            continue;
        }
        hd = out + be32(out + 8) + i * 8;
        hd = out + be32(hd);
        hd[0] = (unsigned char)(h >> 8), hd[1] = (unsigned char)h, hd[2] = (unsigned char)(w >> 8), hd[3] = (unsigned char)w;
        hd[4] = 0, hd[5] = 0, hd[6] = 0, hd[7] = (unsigned char)fmt;
        hd[8] = (unsigned char)(at >> 24), hd[9] = (unsigned char)(at >> 16), hd[10] = (unsigned char)(at >> 8),
        hd[11] = (unsigned char)at;
        replaced++;
    }
    free(*t);
    *t = out;
    *tSize = at + imgBytes;
    if (replaced == 0) {
        snprintf(why, whySize, "no test picture to dress");
        return 0;
    }
    return 1;
}

int portSpmModelInstall(const char* spmName, char* as, size_t asSize, char* why, size_t whySize) {
    char path[128], tex[80], ourTex[80], anim[64], base[64], dressMap[16], dressTex[40];
    const char* at = strchr(spmName, '@');
    unsigned char* m;
    unsigned char* t = NULL;
    size_t mSize = 0, tSize = 0;
    int i;
    /* "<model>@<map>/<texture>": the model dressed with that TTYD room's picture (tplDress) */
    dressMap[0] = dressTex[0] = '\0';
    if (at != NULL) {
        const char* slash = strchr(at, '/');
        if (slash == NULL || at - spmName >= (int)sizeof(base) || slash - at - 1 >= (int)sizeof(dressMap) ||
            strlen(slash + 1) >= sizeof(dressTex)) {
            snprintf(why, whySize, "%s: not <model>@<map>/<texture>", spmName);
            return 0;
        }
        snprintf(base, sizeof(base), "%.*s", (int)(at - spmName), spmName);
        snprintf(dressMap, sizeof(dressMap), "%.*s", (int)(slash - at - 1), at + 1);
        snprintf(dressTex, sizeof(dressTex), "%s", slash + 1);
        snprintf(as, asSize, "spm_%s_%s", base, dressTex);
    } else {
        snprintf(base, sizeof(base), "%s", spmName);
        snprintf(as, asSize, "spm_%s", spmName);
    }
    for (i = 0; i < sInstalledCount; i++) {
        if (strcmp(sInstalled[i], spmName) == 0) {
            return 1; /* (handed over already this run) */
        }
    }
    if (!portSpmLinked()) {
        snprintf(why, whySize, "not linked");
        return 0;
    }
    snprintf(path, sizeof(path), "a/%s", base);
    m = (unsigned char*)portSpmLoad(path, MODEL_MAX, &mSize);
    if (m == NULL) {
        snprintf(why, whySize, "no %s", path);
        return 0;
    }
    /* (the first word isn't a fixed header size: TTYD's own models have other values there, so the check below,
       every table inside the file, is what says it's one) */
    if (mSize < 0x1B0) {
        snprintf(why, whySize, "%s is too short for an AnimPose file (%u bytes)", path, (unsigned)mSize);
        free(m);
        return 0;
    }
    if (!portAnimCheckModel(m, (uint32_t)mSize, NULL, NULL, why, whySize)) {
        free(m);
        return 0;
    }
    /* its texture: "a/<texture>-" as TTYD names them (else the name alone) */
    snprintf(tex, sizeof(tex), "%.63s", (const char*)m + 0x44);
    snprintf(path, sizeof(path), "a/%s-", tex);
    t = (unsigned char*)portSpmLoad(path, MODEL_MAX, &tSize);
    if (t == NULL) {
        snprintf(path, sizeof(path), "a/%s", tex);
        t = (unsigned char*)portSpmLoad(path, MODEL_MAX, &tSize);
    }
    if (be32(m + 0x130) == 0 && (t == NULL || tSize < 12 || be32(t) != PORT_TPL_VERSION)) {
        /* a model with no textures at all (texDataCount 0, its colours its vertices'): Dimentio's box
           a/MOBJ_dmen_block_b and Mimi's rubees a/e_3D_manera_ruby name themselves as their texture and the disc has
           no texture file for them. An empty texture palette (no images) for it: the thrown things are the disc's
           own models again, not a stand-in effect */
        static const unsigned char kEmptyTpl[12] = {0x00, 0x20, 0xAF, 0x30, 0, 0, 0, 0, 0, 0, 0, 0x0C};
        free(t);
        t = (unsigned char*)malloc(sizeof(kEmptyTpl));
        if (t != NULL) {
            memcpy(t, kEmptyTpl, sizeof(kEmptyTpl));
            tSize = sizeof(kEmptyTpl);
        }
    }
    if (t == NULL) {
        snprintf(why, whySize, "its texture %s isn't there", tex);
        free(m);
        return 0;
    }
    if (tSize < 12 || be32(t) != PORT_TPL_VERSION) {
        /* (not a texture palette: Dimentio's box, a/MOBJ_dmen_block_b, names a texture file that starts 0x00007268,
           and the game's decoder stopped the game with an OSPanic as his fight set him up, spmb_fight_dimentio) */
        snprintf(why, whySize, "its texture %s isn't a texture palette (it starts 0x%08X)", tex,
                 tSize >= 4 ? (unsigned)be32(t) : 0u);
        free(m);
        free(t);
        return 0;
    }
    if (dressTex[0] != '\0' && !tplDress(&t, &tSize, dressMap, dressTex, why, whySize)) {
        free(m);
        free(t);
        return 0;
    }
    if (tplHasTestPicture(t, tSize)) {
        snprintf(why, whySize, "its texture %s is the developers' test picture (a bare rig the game dresses at run time)",
                 tex);
        free(m);
        free(t);
        return 0;
    }
    packApply(base, &m, &mSize, &t, &tSize);
    /* ours: the model's own name (0x4) made the name it's served as, as every TTYD file's is: animPoseEntry finds
       a loaded file by that name, and a pose's file name is how we know it's ours (else every frame loads it
       anew and fills the pool), and the texture's name in the model made spm_<texture> (both fields 64 bytes) */
    portSpmModelHideGear(m, mSize);
    memset(m + 0x4, 0, 64);
    memcpy(m + 0x4, as, strlen(as) < 63 ? strlen(as) : 63);
    if (dressTex[0] != '\0') {
        snprintf(ourTex, sizeof(ourTex), "spm_%.24s_%.32s", tex, dressTex);
    } else {
        snprintf(ourTex, sizeof(ourTex), "spm_%.58s", tex);
    }
    memset(m + 0x44, 0, 64);
    memcpy(m + 0x44, ourTex, strlen(ourTex));
    snprintf(path, sizeof(path), "/a/%s", as);
    portModsSetHostFile(path, m, mSize);
    snprintf(path, sizeof(path), "/a/%s-", ourTex);
    portModsSetHostFile(path, t, tSize);
#ifdef TTYD_BACKEND_AURORA
    /* (Aurora's overlay takes the host files again: those alone. A whole portModsReload here rescanned the mods and
       texture packs and flushed every texture, once per model: seven in a room's first frames with the Pixl party,
       one more for each new gate model; a phone took most of a minute) */
    portModsHostFilesApply();
#endif
    firstAnim(m, mSize, anim, sizeof(anim));
    printf("[spm] model a/%s: %u animations (first %s), texture %s (%u bytes): given to the game as a/%s\n", spmName,
           be32(m + 0x148), anim[0] != '\0' ? anim : "none", tex, (unsigned)tSize, as);
    fflush(stdout);
    if (sInstalledCount < INSTALLED_MAX) {
        snprintf(sInstalled[sInstalledCount++], sizeof(sInstalled[0]), "%s", spmName);
    }
    free(m);
    free(t);
    return 1;
}

/* ---- The test model beside Mario ---- */

static struct {
    int tried;
    int ok;
    char as[80];
    char anim[64];
    int pose; /* + 1, 0 none */
    unsigned shown;
} sTest;

static int poseOurs(void) {
    AnimationPose* p;
    if (sTest.pose == 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(sTest.pose - 1);
    return p != NULL && (p->flags & ANIM_POSE_FLAG_USED) &&
           strcmp(animPoseGetAnimBaseDataPtr(sTest.pose - 1)->fileName, sTest.as) == 0;
}

static void testDisp(CameraId camId, void* param) {
    MarioWork* mario = marioGetPtr();
    Mtx m, t;
    int xlu;
    (void)camId;
    (void)param;
    if (!poseOurs() || mario == NULL) {
        return;
    }
    PSMTXScale(m, 1.0f, 1.0f, 1.0f);
    PSMTXTrans(t, mario->position.x + 40.0f, mario->position.y, mario->position.z + 10.0f);
    PSMTXConcat(t, m, m);
    for (xlu = 1; xlu <= 3; xlu++) { /* (as the game draws a field model, npcdrv.c: three passes, scale 2) */
        animPoseDrawMtx(sTest.pose - 1, m, xlu, 0.0f, 2.0f);
    }
}

/* the test's model: named, or the first of /a/ that installs */
static void testInstall(const char* want) {
    char why[200];
    int i, n;
    sTest.tried = 1;
    if (strcmp(want, "first") != 0) {
        sTest.ok = portSpmModelInstall(want, sTest.as, sizeof(sTest.as), why, sizeof(why));
        if (!sTest.ok) {
            printf("[spm] model a/%s: not given to the game: %s\n", want, why);
        }
    } else {
        n = portSpmFileCount();
        for (i = 0; i < n && !sTest.ok; i++) {
            const char* p = portSpmFilePath(i);
            if (strncmp(p, "/a/", 3) == 0 && strchr(p + 3, '/') == NULL && p[strlen(p) - 1] != '-') {
                sTest.ok = portSpmModelInstall(p + 3, sTest.as, sizeof(sTest.as), why, sizeof(why));
            }
        }
        if (!sTest.ok) {
            printf("[spm] model: none of /a/ could be given to the game\n");
        }
    }
    fflush(stdout);
}

void portSpmModelsFrame(void) {
    static const char* sWant;
    MarioWork* mario;
    Vec v;
    portSpmPixlsFrame();     /* (the Pixl following Mario, a Lab: spm_pixls_pc.c) */
    pixlFrame();              /* (Pixls v2: port/include/port/pixl.h) */
    portSpmPixlPartyFrame(); /* (the Pixl in a partner's place in battle, a Lab: spm_pixl_party_pc.c) */
    if (sWant == NULL) {
        sWant = getenv("TTYD_SPM_MODEL");
        if (sWant == NULL) {
            sWant = "";
        }
    }
    /* (not before a map is up, as the Pixl follower: the first map's loading would leave it at the title's origin) */
    if (sWant[0] == '\0' || gp == NULL || gp->inBattle || gp->currentMapName[0] == '\0' ||
        (mario = marioGetPtr()) == NULL || !portSpmLinked()) {
        return;
    }
    if (!sTest.tried) {
        testInstall(sWant);
    }
    if (!sTest.ok) {
        return;
    }
    if (!poseOurs()) {
        int id;
        if (!portCosmeticPoolRoom()) {
            return;
        }
        id = animPoseEntry(sTest.as, 2);
        if (id < 0) {
            return;
        }
        sTest.pose = id + 1;
        {
            AnimationPoseData* d = animPoseGetAnimBaseDataPtr(id);
            sTest.anim[0] = '\0';
            if (d != NULL && d->animCount > 0) {
                snprintf(sTest.anim, sizeof(sTest.anim), "%s", d->anims[0].name);
                animPoseSetAnim(id, sTest.anim, 1);
            }
            printf("[spm] model %s: drawn beside Mario in %s (anim %s, %d animations)\n", sTest.as,
                   gp->currentMapName, sTest.anim[0] != '\0' ? sTest.anim : "none", d != NULL ? (int)d->animCount : 0);
            fflush(stdout);
        }
    }
    if (sTest.shown != gp->retraceCount) {
        animPoseMain(sTest.pose - 1);
        sTest.shown = gp->retraceCount;
    }
    v = mario->position;
    v.x += 40.0f;
    dispEntry(CAMERA_3D, dispCalcZ(&v), 1, testDisp, NULL);
}
