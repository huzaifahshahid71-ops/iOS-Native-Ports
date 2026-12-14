/* The Paper Mario 64 partners in their own TTYD models (the setting "TTYD look"; port/include/port/pm64.h,
 * docs/ROM_LINK.md): the Thousand-Year Door's disc has a paper model of each of the eight (c_kurio Goombario ..
 * c_pokopi Lakilester), made for cameos, which stand and talk and little else. At startup each is made again from
 * the player's disc with every move a partner needs added by a recipe of ours (anim_recipe.h; the recipes:
 * tools/port/pm64_partner_motions.py) and served as a disc file (a/c_kurio_pc ..). With "TTYD look" on
 * (pm64_paper_look), the partner in a host's place is drawn as that model, a stand-in pose following the host's (as
 * a partner skin is, skin_pc.c), posed part by part as the sprite row playing (pm64_partner_pc.c picks it); off, or
 * a model that couldn't be made, the ROM's sprite as before (in the paper look while the setting is on). The stand-ins' table is in the
 * save-state section (CMakeLists.txt); each use checks the pose is still the model's. */
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/anim_check.h"
#include "port/anim_pc.h"
#include "port/anim_recipe.h"
#include "port/art_recipe.h"
#include "port/costume.h"
#include "port/labs.h"
#include "port/mods.h"
#include "port/pm64.h"
#include "port/pm64_media.h"
#include "port/png_read.h"
#include "port/replay.h"
#include "port/settings.h"

#include <dolphin/dvd.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/mapdrv.h"
#include "port/paper.h"
#include "port/paper_box.h"
#include "mario/mariost.h"

#define LOG(...) (printf(__VA_ARGS__), putchar('\n'), portLogFlushSoon())

#include "pm64_goombario_recipe.inc"
#include "pm64_kooper_recipe.inc"
#include "pm64_bombette_recipe.inc"
#include "pm64_parakarry_recipe.inc"
#include "pm64_watt_recipe.inc"
#include "pm64_sushie_recipe.inc"
#include "pm64_lakilester_recipe.inc"
#include "pm64_bow_recipe.inc"

#include "port/pm64_poses.h"
#include "port/platform.h"

/* by PM64 partner number (PM64_PARTNER_GOOMBARIO 1 .. PM64_PARTNER_BOW 8) */
static const struct {
    const char *base, *name;
    const PortRecipe* recipe;
} kModels[PM64_PARTNER_COUNT] = {
    {NULL, NULL, NULL},
    {"c_kurio", "c_kurio_pc", &kPm64GoombarioRecipe},
    {"c_kameki", "c_kameki_pc", &kPm64KooperRecipe},
    {"c_pinky", "c_pinky_pc", &kPm64BombetteRecipe},
    {"c_paretta", "c_paretta_pc", &kPm64ParakarryRecipe},
    {"c_akarin", "c_akarin_pc", &kPm64WattRecipe},
    {"c_opuku", "c_opuku_pc", &kPm64SushieRecipe},
    {"c_pokopi", "c_pokopi_pc", &kPm64LakilesterRecipe},
    {"c_resaresa", "c_resaresa_pc", &kPm64BowRecipe},
};
/* Community-made animations for these models (tools/port/pm64_community_anims.py;
 * port/assets/luigi/pm64_<name>_anims.json): their numbers only, each animation's records as the format stores them
 * (its loop, keyframes, node values, visibility, texture switches) and a change of the group tree by names, written
 * onto the model made from the disc in place of ours of the same name (commApply: byte for byte the tool's apply).
 * Their texture switches show new faces past the disc's images: the model's texture binds and the few card corners
 * moved to fit them are theirs too (commTables, the tool's apply_tables), and the images are made here on the player's
 * device (facesTpl): from the disc by port/assets/luigi/art/recipes/pm64_faces.recipe, with community-made lines laid
 * over some, or community-made drawings where the disc has no source (port/assets/luigi/art/pm64/community/). */
typedef struct {
    int loop;
    float start, end;
} CommLoop;
typedef struct {
    float t;
    int firstNode, nNode, firstVis, nVis, firstTex, nTex;
} CommKey;
typedef struct {
    int step, add, pad;
    float s, t;
} CommTex;
typedef struct {
    float t;
    int v;
} CommValue;
typedef struct {
    const char* name;
    int firstLoop, nLoop, firstKey, nKeys, firstValue, nValues;
    int visPad; /* (the two bytes after an odd count of visibility records, as theirs holds them; -1 zeros) */
    float bbox[6];
    int ptrs[8]; /* (an empty section's pointer as theirs holds it; -1 where it falls) */
} CommAnim;
typedef struct {
    const char* group;
    int hasBrother;
    const char* brother;
    int hasChild;
    const char* child;
} CommGroup;
typedef struct {
    int i;
    float x, y, z;
} CommPos;
typedef struct {
    const char* name;
    int hasShape;
    int texData;
    int vis;
    float pos[4][3];
    float uv[4][2];
    float node[24];
} CommPart;
typedef struct {
    int i;
    float v;
} CommNodeEdit;
typedef struct {
    int i;
    int v;
} CommVisEdit;
typedef struct {
    const CommAnim* anims;
    int nAnims;
    const CommGroup* groups;
    int nGroups;
    int images; /* (the model's images, the disc's and the new faces; 0: the disc's alone) */
    const int* texData; /* (each texture slot's first bind) */
    int nTexData;
    const int (*texBinds)[2]; /* (each bind's image, and the disc's bind it is named as) */
    int nTexBinds;
    const CommPos* pos; /* (card corners moved) */
    int nPos;
    const CommPart* parts;
    int nParts;
    const CommNodeEdit* nodeEdits;
    int nNodeEdits;
    const CommVisEdit* visEdits;
    int nVisEdits;
} CommModel;
#include "pm64_community_anims.inc"

/* what modelsMake made from the linked ROM and the disc, and the textures recoloured from them (kept outside the save states' sections, PORT_HOST_DATA: made from the linked game, not game state; the second screen's menu puts this file's statics back after each of its frames, and a save state or rewind would too, so a cache in them was made again and its last allocation lost) */
static unsigned char sMade[PM64_PARTNER_COUNT] PORT_HOST_DATA;
static unsigned char sPosed[PM64_PARTNER_COUNT] PORT_HOST_DATA; /* its poses baked on */
/* each partner's poses: made with the linked ROM in modelsMake (pm64_poses_pc.cpp), else none */
static const Pm64Poses kNoPoses = {NULL, NULL, 0, NULL, NULL, NULL, NULL};
static const Pm64Poses* sPoses[PM64_PARTNER_COUNT] PORT_HOST_DATA;
static const Pm64Poses* posesOf(int p) {
    return p > 0 && p < PM64_PARTNER_COUNT && sPoses[p] != NULL ? sPoses[p] : &kNoPoses;
}

/* Kooper's shell in the TTYD look (playtest2, 11-25: "a normal koopa shell turned blue"): while his sprite shows
 * his shell alone (its rasters 7-14: in it, still or spinning, field and battle alike), the game's own Koopa shell
 * is drawn in place of his card's back plane: Koops' model (c_pnk) in his shell pose (PNK_A_1, his Shell Toss
 * shell), served under a name of its own (the disc's bytes, only the name in its header changed: no remake look
 * or Koops skin takes it), its green made Kooper's blue as it draws (shellTex: a recipe on the disc's texels, PM64
 * Kooper's shell colour), SHELL_SCALE its size (PM64's shell is 0.6 of Kooper's height, the TTYD shell 0.55 of
 * Koops') and turned an eighth of a turn a raster as his sprite's spin (8-14). A stand-in of its own beside each
 * of his model's (sShell[s] with sStand[s]). */
#define SHELL_SOURCE "c_pnk"
#define SHELL_NAME "c_pnk_kooper_pc"
#define SHELL_ANIM "PNK_A_1"
#define SHELL_SCALE 1.1f
static unsigned char sShellMade PORT_HOST_DATA;

static uint8_t* readDisc(const char* path, uint32_t* size) {
    DVDFileInfo info;
    uint8_t* data;
    uint32_t len;
    if (!DVDOpen(path, &info)) {
        return NULL;
    }
    *size = info.length;
    len = (*size + 31) & ~31u;
    data = malloc(len);
    if (data != NULL && DVDReadPrio(&info, data, (s32)len, 0, 2) < 0) {
        free(data);
        data = NULL;
    }
    DVDClose(&info);
    return data;
}

/* another of the disc's models, for a recipe's from_model (anim_recipe.h: malloc'd, the maker frees it) */
static uint8_t* loadModel(const char* model, uint32_t* size) {
    char path[80];
    snprintf(path, sizeof(path), "a/%s", model);
    return readDisc(path, size);
}

/* --- the others' animations (CommModel) */

static const CommAnim* commAnim(int p, const char* name) {
    int i;
    if (p <= 0 || p >= PM64_PARTNER_COUNT || name == NULL) {
        return NULL;
    }
    for (i = 0; i < kCommModels[p - 1].nAnims; i++) {
        if (!strcmp(kCommModels[p - 1].anims[i].name, name)) {
            return &kCommModels[p - 1].anims[i];
        }
    }
    return NULL;
}

static uint32_t rd32(const uint8_t* q) {
    return (uint32_t)q[0] << 24 | (uint32_t)q[1] << 16 | (uint32_t)q[2] << 8 | q[3];
}

static void wr32(uint8_t* q, uint32_t v) {
    q[0] = (uint8_t)(v >> 24), q[1] = (uint8_t)(v >> 16), q[2] = (uint8_t)(v >> 8), q[3] = (uint8_t)v;
}

static void wrf(uint8_t* q, float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    wr32(q, u);
}

#define ALIGN4(n) (((n) + 3u) & ~3u)

/* an animation's AnimData (pm64_community_anims.py write_anim): its size, written to out when not NULL */
static uint32_t commWrite(const CommAnim* a, uint8_t* out) {
    const CommKey* keys = kCommKeys + a->firstKey;
    uint32_t offs[8], at = 0x5C, counts[8], i;
    int k, j, nt = 0, nv = 0, nn = 0, nTex = 0, nVis = 0, nNode = 0;
    for (k = 0; k < a->nKeys; k++) {
        nTex += keys[k].nTex;
        nVis += keys[k].nVis;
        nNode += keys[k].nNode;
    }
    offs[0] = at;
    at += 12u * (uint32_t)a->nLoop;
    offs[1] = at;
    at = ALIGN4(at + 0x2Cu * (uint32_t)a->nKeys);
    offs[2] = offs[3] = offs[4] = at;
    at = ALIGN4(at + 12u * (uint32_t)nTex);
    offs[5] = at;
    at = ALIGN4(at + 2u * (uint32_t)nVis + ((nVis & 1) && a->visPad >= 0 ? 2u : 0u));
    offs[6] = at;
    at = ALIGN4(at + 4u * (uint32_t)nNode);
    offs[7] = at;
    at += 8u * (uint32_t)a->nValues;
    if (out == NULL) {
        return at;
    }
    memset(out, 0, at);
    counts[0] = (uint32_t)a->nLoop, counts[1] = (uint32_t)a->nKeys, counts[2] = counts[3] = 0;
    counts[4] = (uint32_t)nTex, counts[5] = (uint32_t)nVis, counts[6] = (uint32_t)nNode;
    counts[7] = (uint32_t)a->nValues;
    wr32(out, at);
    for (i = 0; i < 8; i++) {
        wr32(out + 4 + 4 * i, counts[i]);
        wr32(out + 0x24 + 4 * i, a->ptrs[i] >= 0 ? (uint32_t)a->ptrs[i] : offs[i]);
    }
    for (i = 0; i < 6; i++) {
        wrf(out + 0x44 + 4 * i, a->bbox[i]);
    }
    for (j = 0; j < a->nLoop; j++) {
        const CommLoop* l = &kCommLoops[a->firstLoop + j];
        wr32(out + offs[0] + 12 * j, (uint32_t)l->loop);
        wrf(out + offs[0] + 12 * j + 4, l->start);
        wrf(out + offs[0] + 12 * j + 8, l->end);
    }
    for (k = 0; k < a->nKeys; k++) {
        uint8_t* r = out + offs[1] + 0x2C * k;
        wrf(r, keys[k].t);
        /* (no vertex morphs: their starts and counts 0) */
        wr32(r + 20, (uint32_t)nt), wr32(r + 24, (uint32_t)keys[k].nTex);
        wr32(r + 28, (uint32_t)nv), wr32(r + 32, (uint32_t)keys[k].nVis);
        wr32(r + 36, (uint32_t)nn), wr32(r + 40, (uint32_t)keys[k].nNode);
        for (j = 0; j < keys[k].nTex; j++, nt++) {
            const CommTex* t = &kCommTex[keys[k].firstTex + j];
            uint8_t* q = out + offs[4] + 12 * nt;
            q[0] = (uint8_t)t->step, q[1] = (uint8_t)t->add, q[2] = (uint8_t)(t->pad >> 8), q[3] = (uint8_t)t->pad;
            wrf(q + 4, t->s);
            wrf(q + 8, t->t);
        }
        for (j = 0; j < keys[k].nVis; j++, nv++) {
            out[offs[5] + 2 * nv] = (uint8_t)kCommVis[keys[k].firstVis + j][0];
            out[offs[5] + 2 * nv + 1] = (uint8_t)kCommVis[keys[k].firstVis + j][1];
        }
        for (j = 0; j < keys[k].nNode; j++, nn++) {
            for (i = 0; i < 4; i++) {
                out[offs[6] + 4 * nn + i] = (uint8_t)kCommNodes[keys[k].firstNode + j][i];
            }
        }
    }
    if ((nv & 1) && a->visPad >= 0) {
        out[offs[5] + 2 * nv] = (uint8_t)(a->visPad >> 8);
        out[offs[5] + 2 * nv + 1] = (uint8_t)a->visPad;
    }
    for (j = 0; j < a->nValues; j++) {
        wrf(out + offs[7] + 8 * j, kCommValues[a->firstValue + j].t);
        wr32(out + offs[7] + 8 * j + 4, (uint32_t)kCommValues[a->firstValue + j].v);
    }
    return at;
}

/* the made model with partner p's others' animations and group tree (pm64_community_anims.py apply, step for
 * step): its animations of those names replaced, new ones after, the rest as they were; 1, or 0 (*out as it was) */
static int commApply(int p, uint8_t** out, uint32_t* outSize) {
    const CommModel* cm = &kCommModels[p - 1];
    const uint8_t* m = *out;
    uint32_t tabAt, na, nGroups, groupsAt, tableEnd, size, at, i;
    int g, j, n, extra = 0;
    uint8_t* o;
    uint32_t* oldAt; /* (kept AnimData written once: an old offset -> its new one) */
    uint32_t* newAt;
    if (cm->nAnims == 0 && cm->nGroups == 0) {
        return 0;
    }
    if (*outSize < 0x1B0) {
        return 0;
    }
    tabAt = rd32(m + 0x14C + 4 * 24);
    na = rd32(m + 0xE8 + 4 * 24);
    groupsAt = rd32(m + 0x14C + 4 * 23);
    nGroups = rd32(m + 0xE8 + 4 * 23);
    tableEnd = tabAt + 0x40 * na;
    if (tableEnd > *outSize) {
        return 0;
    }
    for (j = 0; j < cm->nAnims; j++) {
        for (i = 0; i < na && strncmp((const char*)m + tabAt + 0x40 * i, cm->anims[j].name, 0x3C) != 0; i++) {
        }
        extra += i == na;
    }
    n = (int)na + extra;
    /* the size: the model, the table, every AnimData (kept ones at most once each) */
    size = ALIGN4(tabAt + 0x40u * (uint32_t)n);
    for (i = 0; i < na; i++) {
        const char* name = (const char*)m + tabAt + 0x40 * i;
        const uint32_t off = rd32(m + tabAt + 0x40 * i + 0x3C);
        const CommAnim* a = commAnim(p, name);
        size = ALIGN4(size);
        if (a != NULL) {
            size += commWrite(a, NULL);
        } else if (off >= tableEnd && off + 4 <= *outSize) {
            size += rd32(m + off);
        }
    }
    for (j = 0; j < cm->nAnims; j++) {
        size = ALIGN4(size) + commWrite(&cm->anims[j], NULL);
    }
    size = (size + 31u) & ~31u;
    o = (uint8_t*)calloc(1, size);
    oldAt = (uint32_t*)calloc(na + 1, sizeof(uint32_t));
    newAt = (uint32_t*)calloc(na + 1, sizeof(uint32_t));
    if (o == NULL || oldAt == NULL || newAt == NULL) {
        free(o), free(oldAt), free(newAt);
        return 0;
    }
    memcpy(o, m, tabAt);
    /* the group tree, by names */
    for (g = 0; g < cm->nGroups; g++) {
        const CommGroup* e = &cm->groups[g];
        int gi = -1, bi = -1, ci = -1;
        for (i = 0; i < nGroups; i++) {
            const char* gn = (const char*)o + groupsAt + 0x58 * i;
            gi = !strncmp(gn, e->group, 64) ? (int)i : gi;
            bi = e->brother != NULL && !strncmp(gn, e->brother, 64) ? (int)i : bi;
            ci = e->child != NULL && !strncmp(gn, e->child, 64) ? (int)i : ci;
        }
        if (gi < 0 || (e->brother != NULL && bi < 0) || (e->child != NULL && ci < 0)) {
            LOG("[pm64] models: %s hasn't the groups its animations' tree names (%s)", kModels[p].name, e->group);
            free(o), free(oldAt), free(newAt);
            return 0;
        }
        if (e->hasBrother) {
            wr32(o + groupsAt + 0x58 * gi + 0x40, (uint32_t)bi);
        }
        if (e->hasChild) {
            wr32(o + groupsAt + 0x58 * gi + 0x44, (uint32_t)ci);
        }
    }
    at = ALIGN4(tabAt + 0x40u * (uint32_t)n);
    wr32(o, at);
    wr32(o + 0xE8 + 4 * 24, (uint32_t)n);
    for (j = 0; j < n; j++) {
        uint8_t* rec = o + tabAt + 0x40 * j;
        const CommAnim* a;
        uint32_t ptr;
        if ((uint32_t)j < na) {
            const uint32_t off = rd32(m + tabAt + 0x40 * j + 0x3C);
            memcpy(rec, m + tabAt + 0x40 * j, 0x3C);
            a = commAnim(p, (const char*)rec);
            if (a == NULL && off < tableEnd) {
                ptr = off; /* (an entry into the model's own tables: kept) */
            } else if (a == NULL) {
                uint32_t q;
                for (q = 0; q < (uint32_t)j && !(oldAt[q] == off && newAt[q] != 0); q++) {
                }
                if (q < (uint32_t)j) {
                    ptr = newAt[q];
                } else {
                    at = ALIGN4(at);
                    ptr = at;
                    memcpy(o + at, m + off, rd32(m + off));
                    at += rd32(m + off);
                    oldAt[j] = off;
                    newAt[j] = ptr;
                }
            } else {
                at = ALIGN4(at);
                ptr = at;
                at += commWrite(a, o + at);
            }
        } else {
            /* (theirs the model hasn't: after, in the file's order) */
            int c, seen = -1;
            for (c = 0; c < cm->nAnims; c++) {
                for (i = 0; i < na && strncmp((const char*)m + tabAt + 0x40 * i, cm->anims[c].name, 0x3C) != 0; i++) {
                }
                if (i == na && ++seen == j - (int)na) {
                    break;
                }
            }
            a = &cm->anims[c];
            snprintf((char*)rec, 0x3C, "%s", a->name);
            at = ALIGN4(at);
            ptr = at;
            at += commWrite(a, o + at);
        }
        wr32(rec + 0x3C, ptr);
    }
    free(oldAt);
    free(newAt);
    free(*out);
    *out = o;
    *outSize = (at + 31u) & ~31u; /* (within size: shared AnimData was counted there once a use) */
    LOG("[pm64] models: %s: %d community-made animations", kModels[p].name, cm->nAnims);
    return 1;
}

/* --- the new faces (CommModel's images past the disc's) */

/* the recipe and the community-made drawings and lines, built in (CMakeLists.txt: generated/pm64_faces_art.c) */
extern const struct {
    const char* path;
    const unsigned char* data;
    unsigned int size;
} portPm64FacesArt[];

static const unsigned char* facesAsset(const char* path, unsigned int* size) {
    int i;
    for (i = 0; portPm64FacesArt[i].path != NULL; i++) {
        if (!strcmp(portPm64FacesArt[i].path, path)) {
            *size = portPm64FacesArt[i].size;
            return portPm64FacesArt[i].data;
        }
    }
    return NULL;
}

static uint8_t* readArt(void* user, const char* path, uint32_t* size) {
    (void)user;
    return readDisc(path, size);
}

static uint32_t texBytes(uint32_t w, uint32_t h, uint32_t fmt) {
    uint32_t bw, bh, bpp;
    switch (fmt) {
        case 0:
        case 14: bw = 8, bh = 8, bpp = 4; break;
        case 1:
        case 2: bw = 8, bh = 4, bpp = 8; break;
        case 3:
        case 4:
        case 5: bw = 4, bh = 4, bpp = 16; break;
        case 6: bw = 4, bh = 4, bpp = 32; break;
        default: return 0;
    }
    return ((w + bw - 1) / bw) * ((h + bh - 1) / bh) * bw * bh * bpp / 8;
}

/* face i of partner p: a community-made drawing, or the recipe's image from the disc with any community-made lines
 * laid over (a line texel of alpha 255 is theirs; of alpha 1 to 254, the texel cleared); 1 and im set, or 0 */
static int faceMake(int p, int i, PortArtDisc* disc, const char* recipe, PortArtImage* im) {
    char path[96], err[200];
    const unsigned char* png;
    unsigned int size = 0;
    int w, h, k;
    uint8_t* px = NULL;
    im->px = NULL;
    snprintf(path, sizeof(path), "art/pm64/community/drawn/%s_%d.png", kModels[p].base, i);
    if ((png = facesAsset(path, &size)) != NULL) {
        return portPngRead(png, size, &im->w, &im->h, &im->px);
    }
    snprintf(path, sizeof(path), "art/pm64/%s/%d.png", kModels[p].base, i);
    if (recipe == NULL || disc == NULL || portArtMake(recipe, path, disc, im, err, sizeof(err)) != 1) {
        LOG("[pm64] faces: %s can't be made from this disc (%s); its slot keeps the disc's image", path,
            recipe == NULL || disc == NULL ? "no recipe" : err);
        im->px = NULL;
        return 0;
    }
    snprintf(path, sizeof(path), "art/pm64/community/lines/%s_%d.png", kModels[p].base, i);
    if ((png = facesAsset(path, &size)) == NULL) {
        return 1;
    }
    if (!portPngRead(png, size, &w, &h, &px) || w != im->w || h != im->h) {
        LOG("[pm64] faces: %s isn't a %dx%d PNG; its slot keeps the disc's image", path, im->w, im->h);
        free(px);
        free(im->px);
        im->px = NULL;
        return 0;
    }
    for (k = 0; k < w * h; k++) {
        const uint8_t a = px[4 * k + 3];
        if (a == 255) {
            memcpy(im->px + 4 * k, px + 4 * k, 4);
        } else if (a != 0) {
            memset(im->px + 4 * k, 0, 4);
        }
    }
    free(px);
    return 1;
}

/* partner p's textures: the disc's a/<base>- and its new faces after them (RGBA8, the disc's sampler settings),
 * made[i] 1 for each image the model can show (a face that couldn't be made holds a clear 4x4); NULL if the disc's
 * file is missing or odd */
static uint8_t* facesTpl(int p, uint32_t* outSize, unsigned char* made, uint32_t* nDisc) {
    const CommModel* cm = &kCommModels[p - 1];
    const uint32_t n = (uint32_t)cm->images;
    PortArtImage* ims;
    PortArtDisc* disc = NULL;
    char* recipe = NULL;
    const unsigned char* rt;
    unsigned int rtSize = 0;
    uint8_t *src, *o = NULL;
    uint32_t srcSize = 0, nd, i, size, at;
    char path[64];
    snprintf(path, sizeof(path), "a/%s-", kModels[p].base);
    if ((src = readDisc(path, &srcSize)) == NULL) {
        return NULL;
    }
    nd = srcSize >= 12 && rd32(src) == 0x0020AF30u ? rd32(src + 4) : 0;
    if (nd == 0 || nd > n || 12 + 8 * nd > srcSize) {
        free(src);
        return NULL;
    }
    for (i = 0; i < nd; i++) {
        const uint32_t th = rd32(src + 12 + 8 * i);
        if (rd32(src + 16 + 8 * i) != 0 || th + 0x24 > srcSize ||
            texBytes((uint32_t)(src[th + 2] << 8 | src[th + 3]), (uint32_t)(src[th] << 8 | src[th + 1]),
                     rd32(src + th + 4)) == 0 ||
            rd32(src + th + 8) + texBytes((uint32_t)(src[th + 2] << 8 | src[th + 3]),
                                          (uint32_t)(src[th] << 8 | src[th + 1]), rd32(src + th + 4)) > srcSize) {
            free(src);
            return NULL; /* (no palettes in these) */
        }
    }
    ims = (PortArtImage*)calloc(n, sizeof(PortArtImage));
    if ((rt = facesAsset("art/recipes/pm64_faces.recipe", &rtSize)) != NULL && (recipe = malloc(rtSize + 1)) != NULL) {
        memcpy(recipe, rt, rtSize);
        recipe[rtSize] = 0;
        disc = portArtDiscOpen(readArt, NULL, NULL);
    }
    size = (12 + 0x2C * n + 31u) & ~31u;
    for (i = 0; ims != NULL && i < n; i++) {
        uint32_t w, h, f;
        char lpath[96];
        unsigned int lsz = 0;
        const int hasLine = i < nd &&
            (snprintf(lpath, sizeof(lpath), "art/pm64/community/lines/%s_%u.png", kModels[p].base, i) > 0 &&
             facesAsset(lpath, &lsz) != NULL);
        if (i < nd && !hasLine) {
            const uint32_t th = rd32(src + 12 + 8 * i);
            w = (uint32_t)(src[th + 2] << 8 | src[th + 3]), h = (uint32_t)(src[th] << 8 | src[th + 1]);
            f = rd32(src + th + 4);
            made[i] = 1;
        } else {
            int j, used = (int)i < (int)nd;
            for (j = 0; !used && j < cm->nTexBinds; j++) {
                if (cm->texBinds[j][0] == (int)i) {
                    used = 1;
                }
            }
            made[i] = used ? (unsigned char)faceMake(p, (int)i, disc, recipe, &ims[i]) : 0;
            if (!made[i]) {
                ims[i].w = ims[i].h = 4;
                ims[i].px = (uint8_t*)calloc(4 * 4, 4);
            }
            w = (uint32_t)ims[i].w, h = (uint32_t)ims[i].h, f = 6;
            if (ims[i].px == NULL) {
                break;
            }
        }
        size = ((size + 31u) & ~31u) + texBytes(w, h, f);
    }
    free(recipe);
    portArtDiscClose(disc);
    if (ims != NULL && i == n) {
        o = (uint8_t*)calloc(1, (size + 31u) & ~31u);
    }
    if (o != NULL) {
        wr32(o, 0x0020AF30u);
        wr32(o + 4, n);
        wr32(o + 8, 12);
        at = (12 + 0x2C * n + 31u) & ~31u;
        for (i = 0; i < n; i++) {
            uint8_t* hdr = o + 12 + 8 * n + 0x24 * i;
            wr32(o + 12 + 8 * i, 12 + 8 * n + 0x24 * i);
            at = (at + 31u) & ~31u;
            if (ims[i].px == NULL) {
                const uint32_t th = rd32(src + 12 + 8 * i);
                const uint32_t len = texBytes((uint32_t)(src[th + 2] << 8 | src[th + 3]),
                                              (uint32_t)(src[th] << 8 | src[th + 1]), rd32(src + th + 4));
                memcpy(hdr, src + th, 0x24);
                memcpy(o + at, src + rd32(src + th + 8), len);
                wr32(hdr + 8, at);
                at += len;
            } else {
                /* RGBA8 (GX_TF_RGBA8): 4x4 blocks, each its 16 texels' alpha and red, then their green and blue */
                const PortArtImage* im = &ims[i];
                int bx, by, k;
                hdr[0] = (uint8_t)(im->h >> 8), hdr[1] = (uint8_t)im->h;
                hdr[2] = (uint8_t)(im->w >> 8), hdr[3] = (uint8_t)im->w;
                wr32(hdr + 4, 6);
                wr32(hdr + 8, at);
                wr32(hdr + 0x14, 1); /* (min and mag filter linear, clamped: as the disc's) */
                wr32(hdr + 0x18, 1);
                for (by = 0; by < im->h; by += 4) {
                    for (bx = 0; bx < im->w; bx += 4) {
                        for (k = 0; k < 16; k++) {
                            const int x = bx + k % 4, y = by + k / 4;
                            const uint8_t* t = x < im->w && y < im->h ? im->px + ((size_t)y * im->w + x) * 4 : NULL;
                            o[at + 2 * k] = t ? t[3] : 0;
                            o[at + 2 * k + 1] = t ? t[0] : 0;
                            o[at + 32 + 2 * k] = t ? t[1] : 0;
                            o[at + 33 + 2 * k] = t ? t[2] : 0;
                        }
                        at += 64;
                    }
                }
            }
        }
        *outSize = (at + 31u) & ~31u;
        *nDisc = nd;
    }
    for (i = 0; ims != NULL && i < n; i++) {
        free(ims[i].px);
    }
    free(ims);
    free(src);
    return o;
}

/* the made model with partner p's added parts, node/vis rest edits, community-made texture binds, slots' first
 * binds and moved corners (pm64_community_anims.py apply_tables, step for step). 1, or 0 (*out as it was) */
static int commTables(int p, uint8_t** out, uint32_t* outSize, const unsigned char* made, int tpl) {
    static const uint32_t kRecSize[24] = {
        0xA8, 8, 12, 4, 12, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 8, 0x18, 8, 0x40, 0x6C, 1, 4, 0x58};
    const CommModel* cm = &kCommModels[p - 1];
    const uint8_t* m = *out;
    uint32_t ptrs[25], oldCounts[25], newCounts[25], newPtrs[25];
    uint32_t nShapeParts = 0, oldEnd, newEnd, delta, tailSize, size, i, at;
    uint8_t* o;
    int j;
    if ((cm->images == 0 || cm->nTexBinds == 0) && cm->nParts == 0 && cm->nNodeEdits == 0 && cm->nVisEdits == 0) {
        return 0;
    }
    if (*outSize < 0x1B0) {
        return 0;
    }
    for (i = 0; i < 25; i++) {
        oldCounts[i] = rd32(m + 0xE8 + 4 * i);
        ptrs[i] = rd32(m + 0x14C + 4 * i);
        newCounts[i] = oldCounts[i];
    }
    if (ptrs[19] + 0x40 * oldCounts[19] > *outSize) {
        return 0;
    }
    for (j = 0; j < cm->nParts; j++) {
        if (cm->parts[j].hasShape) {
            nShapeParts++;
        }
    }
    if (cm->nTexData != (int)(oldCounts[18] + nShapeParts)) {
        LOG("[pm64] models: %s's texture slots aren't the ones the new faces fit", kModels[p].name);
        return 0;
    }
    for (j = 0; j < cm->nTexBinds; j++) {
        if (cm->texBinds[j][1] < 0 || (uint32_t)cm->texBinds[j][1] >= oldCounts[19] || cm->texBinds[j][0] < 0 ||
            cm->texBinds[j][0] >= cm->images) {
            return 0;
        }
    }
    for (j = 0; j < cm->nPos; j++) {
        if (cm->pos[j].i < 0 || (uint32_t)cm->pos[j].i >= oldCounts[2]) {
            return 0;
        }
    }
    if (nShapeParts > 0) {
        newCounts[0] += nShapeParts;
        newCounts[1] += nShapeParts;
        newCounts[2] += 4 * nShapeParts;
        newCounts[3] += 4 * nShapeParts;
        newCounts[4] += 1;
        newCounts[5] += 4 * nShapeParts;
        newCounts[6] += 1;
        newCounts[7] += 4 * nShapeParts;
        newCounts[8] += 4 * nShapeParts;
        newCounts[16] += 4 * nShapeParts;
        newCounts[17] += nShapeParts;
        newCounts[18] += nShapeParts;
        newCounts[20] += nShapeParts;
    }
    if (cm->nTexBinds > 0) {
        newCounts[19] = (uint32_t)cm->nTexBinds;
    }
    newCounts[21] += (uint32_t)cm->nParts;
    newCounts[22] += 24u * (uint32_t)cm->nParts;
    newCounts[23] += (uint32_t)cm->nParts;

    at = 0x1B0;
    for (i = 0; i < 24; i++) {
        at = (at + 3u) & ~3u;
        newPtrs[i] = at;
        at += newCounts[i] * kRecSize[i];
    }
    newEnd = (at + 3u) & ~3u;
    newPtrs[24] = newEnd;
    oldEnd = ptrs[24];
    delta = newEnd - oldEnd;
    tailSize = *outSize - oldEnd;
    size = newEnd + tailSize;
    o = (uint8_t*)calloc(1, (size + 31u) & ~31u);
    if (o == NULL) {
        return 0;
    }
    memcpy(o, m, 0x1B0);
    for (i = 0; i < 24; i++) {
        wr32(o + 0xE8 + 4 * i, newCounts[i]);
        wr32(o + 0x14C + 4 * i, newPtrs[i]);
        if (i != 19 && i != 23 && oldCounts[i] > 0) {
            memcpy(o + newPtrs[i], m + ptrs[i], oldCounts[i] * kRecSize[i]);
        }
    }
    wr32(o + 0x14C + 4 * 24, newEnd);
    /* groups: old[0..nOld-2], newParts, |locator1 */
    if (oldCounts[23] > 0) {
        if (oldCounts[23] > 1) {
            memcpy(o + newPtrs[23], m + ptrs[23], (oldCounts[23] - 1) * 0x58);
        }
        memcpy(o + newPtrs[23] + (oldCounts[23] - 1 + (uint32_t)cm->nParts) * 0x58,
               m + ptrs[23] + (oldCounts[23] - 1) * 0x58, 0x58);
    }
    /* append parts' quad geometry, vis, node, and group records */
    if (cm->nParts > 0) {
        uint32_t shIdx = oldCounts[0], dcIdx = oldCounts[1], p0 = oldCounts[2];
        uint32_t taIdx = oldCounts[17], tdIdx = oldCounts[18], drIdx = oldCounts[20];
        uint32_t nrmIdx = oldCounts[4], clrIdx = oldCounts[6];
        if (nShapeParts > 0) {
            wrf(o + newPtrs[4] + 12 * nrmIdx, 0.0f);
            wrf(o + newPtrs[4] + 12 * nrmIdx + 4, 0.0f);
            wrf(o + newPtrs[4] + 12 * nrmIdx + 8, 1.0f);
            memset(o + newPtrs[6] + 4 * clrIdx, 0xFF, 4);
        }
        for (j = 0; j < cm->nParts; j++) {
            const CommPart* pt = &cm->parts[j];
            const uint32_t gVis = oldCounts[23] + (uint32_t)j;
            const uint32_t gNode = gVis * 24u;
            int32_t gShape = -1;
            uint8_t* gr = o + newPtrs[23] + (oldCounts[23] - 1 + (uint32_t)j) * 0x58;
            if (pt->hasShape) {
                int k;
                uint8_t* sh = o + newPtrs[0] + 0xA8 * shIdx;
                uint8_t* dc = o + newPtrs[1] + 8 * dcIdx;
                uint8_t* ta = o + newPtrs[17] + 0x18 * taIdx;
                uint8_t* td = o + newPtrs[18] + 8 * tdIdx;
                uint8_t* dr = o + newPtrs[20] + 0x6C * drIdx;
                for (k = 0; k < 4; k++) {
                    const uint32_t vi = p0 + (uint32_t)k;
                    wrf(o + newPtrs[2] + 12 * vi, pt->pos[k][0]);
                    wrf(o + newPtrs[2] + 12 * vi + 4, pt->pos[k][1]);
                    wrf(o + newPtrs[2] + 12 * vi + 8, pt->pos[k][2]);
                    /* (indices relative to the shape's bases, as the engine adds them: written absolute, every added part
                       read past its arrays; a fan: corners 0,1,3,2, as theirs) */
                    const uint32_t kk = k < 2 ? (uint32_t)k : (uint32_t)(5 - k);
                    wr32(o + newPtrs[3] + 4 * vi, kk);
                    wr32(o + newPtrs[5] + 4 * vi, 0);
                    wr32(o + newPtrs[7] + 4 * vi, 0);
                    wr32(o + newPtrs[8] + 4 * vi, kk);
                    wrf(o + newPtrs[16] + 8 * vi, pt->uv[k][0]);
                    wrf(o + newPtrs[16] + 8 * vi + 4, pt->uv[k][1]);
                }
                wr32(dc, 0);
                wr32(dc + 4, 4);
                wrf(ta + 12, 1.0f);
                wrf(ta + 16, 1.0f);
                wr32(td, (uint32_t)pt->texData);
                wr32(dr, 1);
                wr32(dr + 4, 1);
                wr32(dr + 16, taIdx);
                for (k = 5; k <= 11; k++) wr32(dr + 4 * k, 0xFFFFFFFFu);
                wr32(dr + 48, 0x00FFFFFFu);
                wr32(dr + 52, 0xFFFFFFFFu);
                wr32(dr + 56, dcIdx);
                wr32(dr + 60, 1);
                for (k = 0; k < 4; k++) wr32(dr + 64 + 4 * k, p0);
                snprintf((char*)sh, 64, "Shape_%s", pt->name);
                wr32(sh + 64, p0);
                wr32(sh + 68, 4);
                wr32(sh + 72, nrmIdx);
                wr32(sh + 80, clrIdx);
                wr32(sh + 88, p0);
                wr32(sh + 92, 4);
                wr32(sh + 152, dcIdx);
                wr32(sh + 156, 1);
                wr32(sh + 164, 3);
                gShape = (int32_t)shIdx;
                shIdx++, dcIdx++, taIdx++, tdIdx++, drIdx++, p0 += 4;
            }
            o[newPtrs[21] + gVis] = (uint8_t)pt->vis;
            for (i = 0; i < 24; i++) {
                wrf(o + newPtrs[22] + 4 * (gNode + i), pt->node[i]);
            }
            snprintf((char*)gr, 64, "%s", pt->name);
            wr32(gr + 0x40, 0xFFFFFFFFu);
            wr32(gr + 0x44, 0xFFFFFFFFu);
            wr32(gr + 0x48, (uint32_t)gShape);
            wr32(gr + 0x4C, gVis);
            wr32(gr + 0x50, gNode);
        }
    }
    for (j = 0; j < cm->nNodeEdits; j++) {
        wrf(o + newPtrs[22] + 4 * cm->nodeEdits[j].i, cm->nodeEdits[j].v);
    }
    for (j = 0; j < cm->nVisEdits; j++) {
        o[newPtrs[21] + cm->visEdits[j].i] = (uint8_t)cm->visEdits[j].v;
    }
    /* texBinds */
    if (cm->nTexBinds > 0) {
        for (j = 0; j < cm->nTexBinds; j++) {
            const int like = cm->texBinds[j][1], img = cm->texBinds[j][0];
            uint8_t* rec = o + newPtrs[19] + 0x40 * j;
            memcpy(rec, m + ptrs[19] + 0x40 * like, 0x40);
            wr32(rec + 4, made[img] ? (uint32_t)img : rd32(m + ptrs[19] + 0x40 * like + 4));
        }
    } else if (oldCounts[19] > 0) {
        memcpy(o + newPtrs[19], m + ptrs[19], oldCounts[19] * 0x40);
    }
    for (j = 0; j < cm->nTexData; j++) {
        wr32(o + newPtrs[18] + 8 * j, (uint32_t)cm->texData[j]);
    }
    for (j = 0; j < cm->nPos; j++) {
        uint8_t* v = o + newPtrs[2] + 12 * cm->pos[j].i;
        wrf(v, cm->pos[j].x);
        wrf(v + 4, cm->pos[j].y);
        wrf(v + 8, cm->pos[j].z);
    }
    /* tail: anim table + anim blobs */
    memcpy(o + newEnd, m + oldEnd, tailSize);
    for (i = 0; i < oldCounts[24] && newEnd + 0x40 * (i + 1) <= size; i++) {
        uint32_t q = rd32(o + newEnd + 0x40 * i + 0x3C);
        if (q >= oldEnd) {
            wr32(o + newEnd + 0x40 * i + 0x3C, q + delta);
        }
    }
    wr32(o, size);
    if (tpl) {
        memset(o + 0x44, 0, 64);
        memcpy(o + 0x44, kModels[p].name, strlen(kModels[p].name));
    }
    free(*out);
    *out = o;
    *outSize = size;
    return 1;
}

static int recipeAnim(const char* name, void* user) {
    const int p = (int)(intptr_t)user;
    return commAnim(p, name) != NULL || portAnimRecipeHas(kModels[p].recipe, name) ||
           (posesOf(p)->recipe != NULL && portAnimRecipeHas(posesOf(p)->recipe, name));
}

/* the poses' recipe on the made model (a second pass of the maker on its own output) */
static int posesBake(int p, uint8_t** out, uint32_t* outSize) {
    uint8_t* posed = NULL;
    uint32_t posedSize = 0;
    char why[200];
    if (!portAnimRecipeMake(*out, *outSize, posesOf(p)->recipe, kModels[p].name, &posed, &posedSize, why,
                            sizeof(why))) {
        LOG("[pm64] poses: couldn't bake %s's poses (%s); its rows stay sprites", kModels[p].name, why);
        return 0;
    }
    if (!portAnimCheckModel(posed, posedSize, recipeAnim, (void*)(intptr_t)p, why, sizeof(why))) {
        LOG("[pm64] poses: %s with its poses fails its check (%s); its rows stay sprites", kModels[p].name, why);
        free(posed);
        return 0;
    }
    free(*out);
    *out = posed;
    *outSize = posedSize;
    sPosed[p] = 1;
    LOG("[pm64] poses: %s: %d rows posed", kModels[p].name, posesOf(p)->nRows);
    return 1;
}

/* made once a Paper Mario ROM is linked (at the start, or later from the Paper Mario 64 page: portPm64ModelsFrame);
 * with none, nothing of Paper Mario 64 is made or logged (modes_master_quest) */
static int sModelsWait PORT_HOST_DATA;

static void modelsMake(void) {
    int p, made = 0;
    portAnimRecipeSetLoader(loadModel); /* (a recipe's or a pose's "from_model": Sushie from c_puku) */
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        uint32_t size = 0, outSize = 0, tplSize = 0, nDisc = 0;
        uint8_t* disc;
        uint8_t* out = NULL;
        uint8_t* tpl = NULL;
        char path[64], why[200];
        sMade[p] = 0;
        snprintf(path, sizeof(path), "a/%s", kModels[p].base);
        if ((disc = readDisc(path, &size)) == NULL) {
            LOG("[pm64] models: the disc's %s is missing; that partner stays the ROM's sprite", kModels[p].base);
            continue;
        }
        sPosed[p] = 0;
        sPoses[p] = portPm64PosesMake(p);
        if (!portAnimRecipeMake(disc, size, kModels[p].recipe, kModels[p].name, &out, &outSize, why, sizeof(why))) {
            LOG("[pm64] models: couldn't make %s (%s)", kModels[p].name, why);
        } else if (posesOf(p)->recipe != NULL && posesOf(p)->nRows > 0) {
            posesBake(p, &out, &outSize); /* (if it can't: the model without them, its rows the sprite's) */
        }
        if (out != NULL && kCommModels[p - 1].images > 0 && kCommModels[p - 1].images <= 256) {
            /* (the new faces their animations switch to; with none made, those binds show the disc's images) */
            unsigned char made[256];
            memset(made, 0, sizeof(made));
            tpl = facesTpl(p, &tplSize, made, &nDisc);
            if (!commTables(p, &out, &outSize, made, tpl != NULL)) {
                free(tpl);
                tpl = NULL;
            }
        }
        if (out != NULL) {
            commApply(p, &out, &outSize); /* (community-made animations in place of ours of their names) */
        }
        if (out != NULL && getenv("TTYD_PM64_MODELS_DUMP") != NULL) {
            /* (the made model, for pm64_community_anims.py check --out / exact to compare) */
            char dump[1024];
            snprintf(dump, sizeof(dump), "%s/%s", getenv("TTYD_PM64_MODELS_DUMP"), kModels[p].name);
            portFileWriteAll(dump, out, outSize);
            if (tpl != NULL) {
                snprintf(dump, sizeof(dump), "%s/%s-", getenv("TTYD_PM64_MODELS_DUMP"), kModels[p].name);
                portFileWriteAll(dump, tpl, tplSize);
            }
        }
        if (out != NULL && !portAnimCheckModel(out, outSize, recipeAnim, (void*)(intptr_t)p, why, sizeof(why))) {
            LOG("[pm64] models: %s fails its check (%s)", kModels[p].name, why);
        } else if (out != NULL) {
            snprintf(path, sizeof(path), "/a/%s", kModels[p].name);
            portModsSetHostFile(path, out, outSize);
            if (tpl != NULL) {
                snprintf(path, sizeof(path), "/a/%s-", kModels[p].name);
                portModsSetHostFile(path, tpl, tplSize);
                LOG("[pm64] models: %s: %d new faces after the disc's %u images", kModels[p].name,
                    kCommModels[p - 1].images - (int)nDisc, nDisc);
            }
            sMade[p] = 1;
            made++;
        }
        free(tpl);
        free(out);
        free(disc);
    }
    sShellMade = 0;
    if (sMade[PM64_PARTNER_KOOPER]) {
        uint32_t size = 0;
        uint8_t* shell = readDisc("a/" SHELL_SOURCE, &size);
        if (shell != NULL && size > 0x44) {
            memset(shell + 4, 0, 64); /* (AnimationPoseData's fileName) */
            memcpy(shell + 4, SHELL_NAME, sizeof(SHELL_NAME));
            portModsSetHostFile("/a/" SHELL_NAME, shell, size);
            sShellMade = 1;
        } else {
            LOG("[pm64] models: the disc's %s is missing; Kooper's shell stays his card's", SHELL_SOURCE);
        }
        free(shell);
    }
    LOG("[pm64] models: %d of %d partners' TTYD models made from the disc", made, PM64_PARTNER_COUNT - 1);
}

void portPm64ModelsInit(void) {
    if (!portPm64Linked()) {
        sModelsWait = 1;
        return;
    }
    modelsMake();
}

/* The setting "TTYD look" (pm64_media.cpp, pm64_paper_look): on, the partners drawn as these models (their sprites,
 * in the paper look, only where a model or a row's pose is missing); off, the Paper Mario 64 sprites.
 * $TTYD_PM64_POSES (tests) overrides it: 1 the models, 0 the sprites. */
static int modelsLook(void) {
    static int sEnv PORT_HOST_DATA = -2; /* (host: not put back with the game) */
    static int* sSet PORT_HOST_DATA;
    if (sEnv == -2) {
        const char* e = getenv("TTYD_PM64_POSES");
        sEnv = e != NULL && e[0] != 0 ? atoi(e) > 0 : -1;
    }
    if (sEnv >= 0) {
        return sEnv;
    }
    if (sSet == NULL) {
        sSet = portSettingsDeclare("pm64_paper_look", 0, 0, 1);
    }
    return sSet != NULL && *sSet != 0;
}

/* In replays, none: the stand-in is a pose in the game's pool (as a skin's, skin_pc.c) */
const char* portPm64PartnerModelMade(int p) {
    if (p <= 0 || p >= PM64_PARTNER_COUNT || !sMade[p] || portReplayActive()) {
        return NULL;
    }
    return kModels[p].name;
}

const char* portPm64PartnerModel(int p) {
    return modelsLook() ? portPm64PartnerModelMade(p) : NULL;
}

/* --- the stand-ins */

/* (the Party tab's Paper Mario 64 page holds all eight at once, beside Mario's partner and co-op companions in the
   field: at 8 the last one asked for, Bow, never got hers and stayed the ROM's sprite) */
#define STANDS 16
static struct {
    int source1; /* the host's pose + 1 (0: none) */
    int pose1;   /* the model's + 1 */
    int sparkPose1; /* Watt's A_2 sparks copy + 1 (0: none) */
    int p;
    char anim[16];
    unsigned stepped;
    unsigned sparkStepped;
} sStand[STANDS];
/* Kooper's shell's stand-in beside stand-in s (SHELL_NAME): its pose + 1 (0 none), asked for by a draw (loaded at
 * the next frame's start), its last step */
static struct {
    int pose1;
    int want;
    unsigned stepped;
    const AnimationPose* ptr; /* (its pose: shellTex's draws know it by this) */
} sShell[STANDS];

/* this frame's sprite-pixel parts of each stand-in: planes (portPm64ShapeTex: the model's draw asks) and quads
 * (quadsDraw, after the model), and its tint */
#define PARTS_MAX 12
static struct {
    int n, nq;
    struct {
        int shape;
        GXTexObj tex;
        Mtx mtx;
    } part[PARTS_MAX];
    struct {
        GXTexObj tex;
        float s0, t0, s1, t1;
        float x[4], y[4], z;
        int joint;  /* -1: on the model's matrix; else that group's world matrix times rest */
        Mtx rest;
        int mode;   /* (followMode) */
        float cx, cy; /* its middle, model space */
    } quad[PARTS_MAX];
    int tint; /* 0xRRGGBB, -1 none */
    const AnimationPose* pose;
    const Pm64PoseRow* row;     /* this frame's row (its recolour rules) */
    int recolor;                /* it has rules */
    uint8_t from[16][4], to[16][4]; /* (ACT_PALETTE's two palettes this frame, the row's first such rule's) */
    unsigned key;               /* (their hash: the recoloured textures' cache) */
    unsigned ticks;             /* the row's RULE_TICKS rules in force this frame (bit k: rule k) */
} sLook[STANDS];

/* the recoloured textures, made on first use and kept (the model's texture, the palettes): GX RGBA8 tiles. Many rows
 * make the same texels (Watt's ring warps: one drawing in a dozen rows), so an entry whose texels match an earlier
 * one's shares its texture (sum: their hash): the entries are cheap, the textures only as many as differ */
#define RECOLORED_MAX 1024
static struct {
    const void* src;
    int fmt, w, h, shape;
    const Pm64PoseRow* row;
    unsigned key;
    uint8_t* tex;
    unsigned sum;
} sRecolored[RECOLORED_MAX] PORT_HOST_DATA;
static int sRecoloredN PORT_HOST_DATA;

static int lumaOf(const uint8_t* c) {
    return (int)(0.299f * c[0] + 0.587f * c[1] + 0.114f * c[2] + 0.5f);
}

static int ruleMatches(const Pm64PoseRule* r, const uint8_t* c, float x, float y) {
    if ((r->when & RULE_RECT) && (x < r->box[0] || y < r->box[1] || x >= r->box[0] + r->box[2] ||
                                  y >= r->box[1] + r->box[3])) {
        return 0;
    }
    if (r->when & (RULE_IN_ELLIPSE | RULE_OUT_ELLIPSE)) {
        const float dx = (x - r->ell[0]) / (r->ell[2] > 0.0f ? r->ell[2] : 1.0f);
        const float dy = (y - r->ell[1]) / (r->ell[3] > 0.0f ? r->ell[3] : 1.0f);
        const int in = dx * dx + dy * dy <= 1.0f;
        if (((r->when & RULE_IN_ELLIPSE) && !in) || ((r->when & RULE_OUT_ELLIPSE) && in)) {
            return 0;
        }
    }
    if (r->when & RULE_LUMA) {
        const int l = lumaOf(c);
        if (l < r->lumaMin || l > r->lumaMax) {
            return 0;
        }
    }
    if (r->when & RULE_NEAR) {
        int k, hit = 0;
        for (k = 0; k < r->nNear && !hit; k++) {
            const int dr = c[0] - r->nearC[k][0], dg = c[1] - r->nearC[k][1], db = c[2] - r->nearC[k][2];
            hit = dr * dr + dg * dg + db * db <= (int)r->tol * r->tol;
        }
        if (!hit) {
            return 0;
        }
    }
    return 1;
}

/* a warp rule on a decoded RGBA texture (ACT_WARP; pm64_poses.py _warp_texels, the same arithmetic) */
static void warpTexels(const Pm64PoseRule* r, uint8_t* rgba, int w, int h) {
    const int n = r->nWarp;
    const float* kn = r->warp;
    uint8_t* src;
    int x, y;
    if (n < 2 || kn == NULL || (src = (uint8_t*)malloc((size_t)w * h * 4)) == NULL) {
        return;
    }
    memcpy(src, rgba, (size_t)w * h * 4);
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const double dx = x + 0.5 - r->box[0], dy = y + 0.5 - r->box[1];
            const double rr = sqrt(dx * dx + dy * dy);
            double th = fmod(atan2(dy, dx) * (180.0 / 3.14159265358979323846), 360.0);
            double span, off, t, d, sa, k, rc, rs, sh;
            int i = n - 1, j, q, sx, sy;
            uint8_t* c = rgba + ((size_t)y * w + x) * 4;
            if (th < 0.0) {
                th += 360.0;
            }
            for (q = 0; q < n; q++) {
                if (kn[q * 5] <= th) {
                    i = q;
                }
            }
            j = (i + 1) % n;
            span = fmod(kn[j * 5] - kn[i * 5] + 720.0, 360.0);
            off = fmod(th - kn[i * 5] + 720.0, 360.0);
            t = span > 1e-6 ? off / span : 0.0;
            d = fmod(kn[j * 5 + 1] - kn[i * 5 + 1] + 540.0, 360.0) - 180.0;
            sa = (kn[i * 5 + 1] + t * d) * (3.14159265358979323846 / 180.0);
            k = kn[i * 5 + 2] + t * (kn[j * 5 + 2] - kn[i * 5 + 2]);
            rc = kn[i * 5 + 3] + t * (kn[j * 5 + 3] - kn[i * 5 + 3]);
            sh = kn[i * 5 + 4] + t * (kn[j * 5 + 4] - kn[i * 5 + 4]);
            rs = rr <= rc ? rr : rc + sh + (rr - rc) * k;
            sx = (int)floor(r->box[0] + rs * cos(sa));
            sy = (int)floor(r->box[1] + rs * sin(sa));
            if (sx >= 0 && sx < w && sy >= 0 && sy < h) {
                memcpy(c, src + ((size_t)sy * w + sx) * 4, 4);
            } else {
                c[0] = c[1] = c[2] = c[3] = 0;
            }
        }
    }
    free(src);
}

/* the model's texture t of shape `shape` with this frame's row's rules, made on first use and kept: GX RGBA8 */
static const void* recolored(int s, int p, const PortBoxTex* t, int shape) {
    const Pm64PoseRow* row = sLook[s].row;
    const Pm64PoseRule* rules = posesOf(p)->rules + (row != NULL ? row->firstRule : 0);
    uint8_t* rgba;
    uint8_t* out;
    uint8_t base[3] = {0, 0, 0};
    int i, k, tx, ty, x, y, any = 0;
    const int tw = (t->width + 3) / 4, th = (t->height + 3) / 4;
    if (row == NULL) {
        return NULL;
    }
    for (k = 0; k < row->nRules; k++) {
        any |= (rules[k].shape < 0 || rules[k].shape == shape) &&
               (!(rules[k].when & RULE_TICKS) || (k < 32 && ((sLook[s].ticks >> k) & 1u)));
    }
    if (!any) {
        return NULL;
    }
    for (i = 0; i < sRecoloredN; i++) {
        if (sRecolored[i].src == t->data && sRecolored[i].fmt == t->format && sRecolored[i].w == t->width &&
            sRecolored[i].h == t->height && sRecolored[i].key == sLook[s].key && sRecolored[i].row == row &&
            sRecolored[i].shape == shape) {
            return sRecolored[i].tex;
        }
    }
    if (sRecoloredN >= RECOLORED_MAX || t->tlut != NULL) {
        return NULL;
    }
    rgba = (uint8_t*)malloc((size_t)t->width * t->height * 4);
    out = (uint8_t*)calloc((size_t)tw * th, 64);
    if (rgba == NULL || out == NULL || !portPm64DecodeTexture(t->data, t->format, t->width, t->height, rgba)) {
        free(rgba);
        free(out);
        return NULL;
    }
    {
        /* (the texture's most common opaque colour, by 5 bits a channel: ACT_BASE) */
        static unsigned short count[32768];
        int best = -1;
        memset(count, 0, sizeof(count));
        for (i = 0; i < t->width * t->height; i++) {
            const uint8_t* c = rgba + (size_t)i * 4;
            if (c[3] >= 128) {
                const int q = (c[0] >> 3) << 10 | (c[1] >> 3) << 5 | (c[2] >> 3);
                if (count[q] < 65535) {
                    count[q]++;
                }
                if (best < 0 || count[q] > count[best]) {
                    best = q;
                }
            }
        }
        if (best >= 0) {
            base[0] = (uint8_t)(((best >> 10) & 31) * 255 / 31);
            base[1] = (uint8_t)(((best >> 5) & 31) * 255 / 31);
            base[2] = (uint8_t)((best & 31) * 255 / 31);
        }
    }
    for (k = 0; k < row->nRules; k++) {
        const Pm64PoseRule* r = &rules[k];
        if (r->act == ACT_WARP && (r->shape < 0 || r->shape == shape) &&
            (!(r->when & RULE_TICKS) || (k < 32 && ((sLook[s].ticks >> k) & 1u)))) {
            warpTexels(r, rgba, t->width, t->height);
        }
    }
    for (i = 0; i < t->width * t->height; i++) {
        uint8_t* c = rgba + (size_t)i * 4;
        const float fx = (float)(i % t->width) + 0.5f, fy = (float)(i / t->width) + 0.5f;
        if (c[3] == 0) {
            continue;
        }
        int pass;
        for (pass = 0; pass < 2; pass++)
        for (k = 0; k < row->nRules; k++) {
            const Pm64PoseRule* r = &rules[k];
            if (c[3] == 0) {
                break; /* (cleared by the first pass) */
            }
            if (r->act == ACT_WARP || (int)r->pre != (pass == 0) || (r->shape >= 0 && r->shape != shape) ||
                ((r->when & RULE_TICKS) && (k >= 32 || !((sLook[s].ticks >> k) & 1u))) || !ruleMatches(r, c, fx, fy)) {
                continue;
            }
            switch (r->act) {
            case ACT_RGB:
                c[0] = r->rgb[0];
                c[1] = r->rgb[1];
                c[2] = r->rgb[2];
                break;
            case ACT_CLEAR:
                c[0] = c[1] = c[2] = c[3] = 0;
                break;
            case ACT_TIMES:
                c[0] = (uint8_t)(c[0] * r->rgb[0] / 255);
                c[1] = (uint8_t)(c[1] * r->rgb[1] / 255);
                c[2] = (uint8_t)(c[2] * r->rgb[2] / 255);
                break;
            case ACT_BASE:
                c[0] = base[0];
                c[1] = base[1];
                c[2] = base[2];
                break;
            case ACT_GRAY: {
                const int l = lumaOf(c);
                int g = r->nGray > 0 ? r->gray[0][1] : l, q;
                for (q = 0; q < r->nGray; q++) {
                    if (l <= r->gray[q][0]) {
                        g = q == 0 ? r->gray[0][1]
                                   : r->gray[q - 1][1] + (r->gray[q][1] - r->gray[q - 1][1]) * (l - r->gray[q - 1][0]) /
                                                             (r->gray[q][0] - r->gray[q - 1][0] ? r->gray[q][0] - r->gray[q - 1][0] : 1);
                        break;
                    }
                    g = r->gray[q][1];
                }
                c[0] = c[1] = c[2] = (uint8_t)(g < 0 ? 0 : g > 255 ? 255 : g);
                break;
            }
            case ACT_PALETTE: {
                int q, best = -1, bestD = 1 << 30;
                for (q = 0; q < 16; q++) {
                    const int dr = c[0] - sLook[s].from[q][0], dg = c[1] - sLook[s].from[q][1],
                              db = c[2] - sLook[s].from[q][2];
                    const int d = dr * dr + dg * dg + db * db;
                    if (sLook[s].from[q][3] != 0 && d < bestD) {
                        bestD = d;
                        best = q;
                    }
                }
                if (best >= 0) {
                    c[0] = sLook[s].to[best][0];
                    c[1] = sLook[s].to[best][1];
                    c[2] = sLook[s].to[best][2];
                }
                break;
            }
            }
            break; /* (the first rule it matches, in each pass: texture_edits', then the row's) */
        }
    }
    /* GX RGBA8: each 4x4 tile is 32 bytes of alpha-red pairs, then 32 of green-blue */
    for (ty = 0; ty < th; ty++) {
        for (tx = 0; tx < tw; tx++) {
            uint8_t* tile = out + ((size_t)ty * tw + tx) * 64;
            for (y = 0; y < 4; y++) {
                for (x = 0; x < 4; x++) {
                    const int px = tx * 4 + x, py = ty * 4 + y, q = y * 4 + x;
                    if (px < t->width && py < t->height) {
                        const uint8_t* c = rgba + ((size_t)py * t->width + px) * 4;
                        tile[q * 2] = c[3];
                        tile[q * 2 + 1] = c[0];
                        tile[32 + q * 2] = c[1];
                        tile[32 + q * 2 + 1] = c[2];
                    }
                }
            }
        }
    }
    free(rgba);
    {
        const size_t bytes = (size_t)tw * th * 64;
        unsigned sum = 2166136261u;
        size_t b;
        for (b = 0; b < bytes; b++) {
            sum = (sum ^ out[b]) * 16777619u;
        }
        for (i = 0; i < sRecoloredN; i++) {
            if (sRecolored[i].sum == sum && sRecolored[i].w == t->width && sRecolored[i].h == t->height &&
                memcmp(sRecolored[i].tex, out, bytes) == 0) {
                free(out);
                out = sRecolored[i].tex;
                break;
            }
        }
        sRecolored[sRecoloredN].sum = sum;
    }
    sRecolored[sRecoloredN].src = t->data;
    sRecolored[sRecoloredN].fmt = t->format;
    sRecolored[sRecoloredN].w = t->width;
    sRecolored[sRecoloredN].h = t->height;
    sRecolored[sRecoloredN].row = row;
    sRecolored[sRecoloredN].shape = shape;
    sRecolored[sRecoloredN].key = sLook[s].key;
    sRecolored[sRecoloredN].tex = out;
    sRecoloredN++;
    return out;
}

static int standValid(int s) {
    AnimationPose* d;
    AnimationPose* src;
    if (sStand[s].pose1 == 0 || sStand[s].source1 == 0 || sStand[s].p <= 0 || sStand[s].p >= PM64_PARTNER_COUNT) {
        return 0;
    }
    d = animPoseGetAnimPosePtr(sStand[s].pose1 - 1);
    src = animPoseGetAnimPosePtr(sStand[s].source1 - 1);
    return (d->flags & ANIM_POSE_FLAG_USED) && d->typeFlags == 0 && d->type == src->type &&
           !strcmp(animPoseGetAnimBaseDataPtr(sStand[s].pose1 - 1)->fileName, kModels[sStand[s].p].name);
}

/* stand-in s's shell pose still the shell's (shellOurs), and of its host's type (shellValid) */
static int shellOurs(int s) {
    AnimationPose* d;
    if (sShell[s].pose1 == 0) {
        return 0;
    }
    d = animPoseGetAnimPosePtr(sShell[s].pose1 - 1);
    return (d->flags & ANIM_POSE_FLAG_USED) && d->typeFlags == 0 &&
           !strcmp(animPoseGetAnimBaseDataPtr(sShell[s].pose1 - 1)->fileName, SHELL_NAME);
}

static int shellValid(int s) {
    return sStand[s].source1 != 0 && shellOurs(s) &&
           animPoseGetAnimPosePtr(sShell[s].pose1 - 1)->type ==
               animPoseGetAnimPosePtr(sStand[s].source1 - 1)->type;
}

static void shellFree(int s) {
    if (shellOurs(s)) {
        animPoseRelease(sShell[s].pose1 - 1);
    }
    sShell[s].pose1 = 0;
    sShell[s].want = 0;
    sShell[s].stepped = 0;
    sShell[s].ptr = NULL;
}

/* Watt's sparks copy of stand-in s (sparkPose1) still ours: marked when made (its pad, SPARK_MAGIC + s) and still
 * Watt's model. A room change frees the pool's poses and another may take the slot: only the mark tells them apart,
 * so neither standFree nor the draw touches someone else's pose. */
#define SPARK_MAGIC 0x5753504Bu /* (WSPK) */
static int sparkOurs(int s) {
    const AnimationPose* d;
    unsigned magic;
    if (sStand[s].sparkPose1 <= 0 || !portAnimGamePool()) {
        return 0;
    }
    d = animPoseGetAnimPosePtr(sStand[s].sparkPose1 - 1);
    if (d == NULL || !(d->flags & ANIM_POSE_FLAG_USED) || d->typeFlags != 0) {
        return 0;
    }
    memcpy(&magic, d->pad_16C, sizeof(magic));
    return magic == SPARK_MAGIC + (unsigned)s &&
           !strcmp(animPoseGetAnimBaseDataPtr(sStand[s].sparkPose1 - 1)->fileName, kModels[PM64_PARTNER_WATT].name);
}

static void standFree(int s) {
    shellFree(s);
    if (standValid(s)) {
        animPoseRelease(sStand[s].pose1 - 1);
    }
    if (sparkOurs(s)) {
        memset(animPoseGetAnimPosePtr(sStand[s].sparkPose1 - 1)->pad_16C, 0,
               sizeof(animPoseGetAnimPosePtr(sStand[s].sparkPose1 - 1)->pad_16C));
        animPoseRelease(sStand[s].sparkPose1 - 1);
    }
    sStand[s].pose1 = 0;
    sStand[s].sparkPose1 = 0;
    sStand[s].source1 = 0;
    sStand[s].anim[0] = '\0';
    sLook[s].n = 0;
    sLook[s].nq = 0;
    sLook[s].tint = -1;
    sLook[s].pose = NULL;
}

#define WANTS 4
static struct {
    int source1, p;
} sWant[WANTS];
static int sWants;

/* each frame, before any draw: the stand-ins asked for while drawing loaded (never while drawing) */
void portPm64ModelsFrame(void) {
    int w, s;
    if (sModelsWait && portPm64Linked()) {
        sModelsWait = 0;
        modelsMake();
    }
    if (!portAnimGamePool()) {
        sWants = 0;
        return; /* (the stand-ins are the game's pool's: none made in the second screen's menu's) */
    }
    for (w = 0; w < sWants; w++) {
        const int poseId = sWant[w].source1 - 1;
        const int p = sWant[w].p;
        AnimationPose* src;
        int pose;
        if (poseId < 0 || portPm64PartnerModel(p) == NULL) {
            continue;
        }
        src = animPoseGetAnimPosePtr(poseId);
        if (!(src->flags & ANIM_POSE_FLAG_USED) || src->typeFlags != 0) {
            continue;
        }
        for (s = 0; s < STANDS && sStand[s].source1 != poseId + 1; s++) {
        }
        if (s < STANDS) {
            continue; /* (asked twice) */
        }
        /* a free slot, or one whose host's pose is gone */
        for (s = 0; s < STANDS; s++) {
            const int old = sStand[s].source1 - 1;
            if (old < 0 || !(animPoseGetAnimPosePtr(old)->flags & ANIM_POSE_FLAG_USED) || !standValid(s)) {
                standFree(s);
                break;
            }
        }
        if (s == STANDS || !portCosmeticPoolRoom()) {
            continue;
        }
        pose = animPoseEntry(kModels[p].name, src->type);
        if (pose < 0) {
            continue;
        }
        if (portPm64PosesOn()) {
            animPoseWorldMatrixEvalOn(pose); /* (the sprite parts that follow a joint read its matrix) */
        }
        sStand[s].source1 = poseId + 1;
        sStand[s].pose1 = pose + 1;
        sStand[s].sparkPose1 = 0;
        if (p == PM64_PARTNER_WATT && commAnim(PM64_PARTNER_WATT, "A_2") != NULL) {
            const int sp = animPoseEntry(kModels[p].name, src->type);
            if (sp >= 0) {
                const unsigned magic = SPARK_MAGIC + (unsigned)s;
                memcpy(animPoseGetAnimPosePtr(sp)->pad_16C, &magic, sizeof(magic)); /* (sparkOurs) */
                sStand[s].sparkPose1 = sp + 1;
                sStand[s].sparkStepped = 0;
            }
        }
        sStand[s].p = p;
        sStand[s].anim[0] = '\0';
        sStand[s].stepped = 0;
    }
    sWants = 0;
    /* Kooper's shells asked for (shellDraw) */
    for (s = 0; s < STANDS; s++) {
        int pose;
        if (!sShell[s].want) {
            continue;
        }
        sShell[s].want = 0;
        if (!sShellMade || !standValid(s) || shellValid(s) || !portCosmeticPoolRoom()) {
            continue;
        }
        shellFree(s);
        pose = animPoseEntry(SHELL_NAME, animPoseGetAnimPosePtr(sStand[s].source1 - 1)->type);
        if (pose >= 0) {
            sShell[s].pose1 = pose + 1;
            sShell[s].ptr = animPoseGetAnimPosePtr(pose);
        }
    }
}

static const Pm64PoseRow* poseRowByAnim(int p, const char* anim) {
    int i;
    if (p <= 0 || p >= PM64_PARTNER_COUNT || !sPosed[p] || anim == NULL) {
        return NULL;
    }
    for (i = 0; i < posesOf(p)->nRows; i++) {
        if (!strcmp(posesOf(p)->rows[i].anim, anim)) {
            return &posesOf(p)->rows[i];
        }
    }
    return NULL;
}

/* the key of a step track (keys n from k0, by f) in force at frame: the last at or before it; before the first, a
 * loop's last (it wraps), else none (-1). key(i) gives key i's frame. */
#define STEP_AT(out, n, fOf, frame, loop)                                                                          \
    do {                                                                                                           \
        int i_;                                                                                                    \
        (out) = -1;                                                                                                \
        for (i_ = 0; i_ < (n); i_++) {                                                                             \
            if ((float)(fOf(i_)) <= (frame)) {                                                                     \
                (out) = i_;                                                                                        \
            }                                                                                                      \
        }                                                                                                          \
        if ((out) < 0 && (loop) && (n) > 0) {                                                                      \
            (out) = (n) - 1;                                                                                       \
        }                                                                                                          \
    } while (0)

/* the row's extras and parts at this frame, after the animation's own (animPoseMain): texture frames and groups on
 * the pose's buffers, the tint and the sprite-pixel parts kept for this frame's draws */
static void lookStep(int s, int p, int pose, const char* anim, float frame, const Pm64Anim* sprite) {
    /* (a community-made animation plays as theirs: none of our row's rules over it) */
    const Pm64PoseRow* r = frame >= 0.0f && commAnim(p, anim) == NULL ? poseRowByAnim(p, anim) : NULL;
    AnimationPose* dst = animPoseGetAnimPosePtr(pose);
    AnimationPoseData* dd = animPoseGetAnimBaseDataPtr(pose);
    int i, j, k;
    sLook[s].n = 0;
    sLook[s].nq = 0;
    sLook[s].tint = -1;
    sLook[s].pose = dst;
    sLook[s].recolor = 0;
    sLook[s].row = r;
    sLook[s].key = 0;
    if (r == NULL) {
        return;
    }
    sLook[s].recolor = r->nRules > 0;
    sLook[s].ticks = 0;
    for (i = 0; i < r->nRules && i < 32; i++) {
        const Pm64PoseRule* q = &posesOf(p)->rules[r->firstRule + i];
        if ((q->when & RULE_TICKS) && frame >= (float)q->f0 && frame < (float)q->f1) {
            sLook[s].ticks |= 1u << i;
        }
    }
    for (i = 0; i < r->nRules; i++) {
        const Pm64PoseRule* q = &posesOf(p)->rules[r->firstRule + i];
        int raster, fromPal, toPal, n;
        if (q->act != ACT_PALETTE) {
            continue;
        }
        /* (the first palette rule's palettes, this frame: burnt while the sprite draws burnt) */
        if (sprite == NULL || sprite->sprite == NULL || q->comp < 0 || q->comp >= sprite->count ||
            (raster = sprite->part[q->comp].raster) < 0) {
            break;
        }
        fromPal = q->palFrom >= 0 ? q->palFrom : portPm64SpriteRasterPalette(sprite->sprite, raster);
        toPal = q->palTo >= 0 ? q->palTo
                : sprite->part[q->comp].palette >= 0 ? sprite->part[q->comp].palette
                                                    : portPm64SpriteRasterPalette(sprite->sprite, raster);
        if (fromPal < 0 || toPal < 0 || !portPm64SpritePaletteRGBA(sprite->sprite, fromPal, sLook[s].from) ||
            !portPm64SpritePaletteRGBA(sprite->sprite, toPal, sLook[s].to)) {
            break;
        }
        if (fromPal == toPal) {
            memcpy(sLook[s].to, sLook[s].from, sizeof(sLook[s].to));
        }
        sLook[s].key = 2166136261u;
        for (n = 0; n < 16 * 4; n++) {
            sLook[s].key = (sLook[s].key ^ sLook[s].from[n / 4][n % 4]) * 16777619u;
            sLook[s].key = (sLook[s].key ^ sLook[s].to[n / 4][n % 4]) * 16777619u;
        }
        break;
    }
    if (sLook[s].ticks != 0) {
        /* (the recoloured textures kept apart by which ranged rules made them) */
        sLook[s].key = (sLook[s].key ^ sLook[s].ticks) * 16777619u + sLook[s].ticks * 2654435761u + 1u;
    }
    if (r->tint[3] != 0) {
        sLook[s].tint = (r->tint[0] << 16) | (r->tint[1] << 8) | r->tint[2];
    }
    /* the extras: each (kind, target) a step track, its keys in f order in the table */
    for (i = 0; i < r->nExtras; i = j) {
        const Pm64PoseExtra* e = &posesOf(p)->extras[r->firstExtra + i];
        const Pm64PoseExtra* at;
        for (j = i + 1; j < r->nExtras && e[j - i].kind == e->kind && e[j - i].target == e->target; j++) {
        }
#define EXTRA_F(q) (e[q].f)
        STEP_AT(k, j - i, EXTRA_F, frame, r->loop);
#undef EXTRA_F
        if (k < 0) {
            continue;
        }
        at = &e[k];
        switch (at->kind) {
        case POSE_TEX:
            if (at->target >= 0 && (u32)at->target < dd->bufferTexAnimNum && dst->texAnimEntries != NULL) {
                dst->texAnimEntries[at->target].texBindIdx =
                    (u8)(dd->texAnimEntries[at->target].texBindIdx + at->value);
            }
            break;
        case POSE_SHOW:
        case POSE_HIDE:
            if (at->target >= 0 && (u32)at->target < dd->bufferVisibilityNum && dst->groupVisibility != NULL) {
                dst->groupVisibility[at->target] = (s8)(at->value != 0 ? 1 : 0);
            }
            break;
        case POSE_TINT:
            sLook[s].tint = at->value;
            break;
        }
    }
    /* the sprite parts: each track's key in force */
    for (i = 0; i < r->nParts; i = j) {
        const Pm64PosePart* q = &posesOf(p)->parts[r->firstPart + i];
        const Pm64PosePart* at;
        const void* data;
        int raster, palette, w, h, tw, th, smooth;
        float rx, ry, rw, rh;
        for (j = i + 1; j < r->nParts && q[j - i].track == q->track; j++) {
        }
#define PART_F(n) (q[n].f)
        STEP_AT(k, j - i, PART_F, frame, r->loop);
#undef PART_F
        if (k < 0 || (q[k].flags & PART_OFF) || sprite == NULL || sprite->sprite == NULL) {
            continue;
        }
        at = &q[k];
        if (at->shape < 0 && j - i > 1) {
            /* a quad between two keys of the same drawing (the same raster, rect and palette): eased from one place,
               size and turn to the next, as the model's joints are, so a feature glides with its part instead of
               popping (a new drawing, a blink, swaps at its key) */
            const int k2 = k + 1 < j - i ? k + 1 : r->loop ? 0 : -1;
            const Pm64PosePart* nx = k2 >= 0 ? &q[k2] : NULL;
            if (nx != NULL && nx != at && nx->raster == at->raster && nx->component == at->component &&
                nx->palette == at->palette && nx->flags == at->flags && nx->joint == at->joint &&
                !memcmp(nx->rect, at->rect, sizeof(at->rect))) {
                static Pm64PosePart sMid;
                const float f0 = (float)at->f, f1 = (float)nx->f + (k2 <= k ? (float)r->frames : 0.0f);
                float u = f1 > f0 ? ((frame < f0 ? frame + (float)r->frames : frame) - f0) / (f1 - f0) : 0.0f;
                u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
                u = u * u * (3.0f - 2.0f * u);
                sMid = *at;
                sMid.at[0] += (nx->at[0] - at->at[0]) * u;
                sMid.at[1] += (nx->at[1] - at->at[1]) * u;
                sMid.px[0] += (nx->px[0] - at->px[0]) * u;
                sMid.px[1] += (nx->px[1] - at->px[1]) * u;
                sMid.z += (nx->z - at->z) * u;
                sMid.rz += (nx->rz - at->rz) * u;
                at = &sMid;
            }
        }
        if (at->shape >= 0 ? sLook[s].n >= PARTS_MAX : sLook[s].nq >= PARTS_MAX) {
            continue;
        }
        raster = at->raster;
        palette = at->palette == -2 ? -1 : at->palette;
        if (raster < 0) {
            if (at->component < 0 || at->component >= sprite->count) {
                continue;
            }
            raster = sprite->part[at->component].raster;
            if (at->palette == -2) {
                palette = sprite->part[at->component].palette;
            }
        }
        smooth = (at->flags & PART_SMOOTH) && at->shape < 0;
        if (raster < 0 || !portPm64SpriteRaster(sprite->sprite, raster, &w, &h, NULL) || w <= 0 || h <= 0 ||
            (data = smooth ? portPm64RasterTextureSmooth(sprite->sprite, raster, palette, at->mask, at->edge,
                                                         at->notNear, at->rect, at->whole, at->tone, &tw, &th)
                           : portPm64RasterTextureCut(sprite->sprite, raster, palette, at->mask, at->edge,
                                                      at->notNear, &tw, &th)) == NULL ||
            tw <= 0 || th <= 0) {
            continue;
        }
        rx = (float)at->rect[0];
        ry = (float)at->rect[1];
        rw = at->rect[2] > 0 ? (float)at->rect[2] : (float)w;
        rh = at->rect[3] > 0 ? (float)at->rect[3] : (float)h;
        if (at->shape >= 0) {
            /* the plane's (u, v) over its texture area onto the rect: s = a u + b, t = c v + d (in the raster's
               texture, its pixels from its top left) */
            const float du = at->uv[2] - at->uv[0], dv = at->uv[3] - at->uv[1];
            float a, b, c, d;
            if (du == 0.0f || dv == 0.0f) {
                continue;
            }
            a = rw / (du * (float)tw);
            b = rx / (float)tw - a * at->uv[0];
            if (at->flags & PART_FLIP) {
                b = rx / (float)tw + a * at->uv[2];
                a = -a;
            }
            c = rh / (dv * (float)th);
            d = ry / (float)th - c * at->uv[1];
            k = sLook[s].n++;
            sLook[s].part[k].shape = at->shape;
            GXInitTexObj(&sLook[s].part[k].tex, (void*)data, (u16)tw, (u16)th, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
                         GX_FALSE);
            GXInitTexObjLOD(&sLook[s].part[k].tex, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE,
                            GX_ANISO_1);
            PSMTXIdentity(sLook[s].part[k].mtx);
            sLook[s].part[k].mtx[0][0] = a;
            sLook[s].part[k].mtx[0][3] = b;
            sLook[s].part[k].mtx[1][1] = c;
            sLook[s].part[k].mtx[1][3] = d;
        } else {
            /* a quad of its own: the rect's corners in the model's space (top left at, px a pixel), turned about
               its middle (smooth: its texture has a clear pixel round the rect, so the quad is a pixel bigger on
               each side about the same middle, and filtered) */
            const float cx = at->at[0] + 0.5f * rw * at->px[0], cy = at->at[1] - 0.5f * rh * at->px[1];
            const float w0 = (smooth ? rw + 2.0f : rw) * at->px[0], h0 = (smooth ? rh + 2.0f : rh) * at->px[1];
            const float c = cosf(0.017453292f * at->rz), sn = sinf(0.017453292f * at->rz);
            const float ox[4] = {-0.5f * w0, 0.5f * w0, 0.5f * w0, -0.5f * w0};
            const float oy[4] = {0.5f * h0, 0.5f * h0, -0.5f * h0, -0.5f * h0};
            int n;
            if (smooth) {
                /* (the texels: the whole padded rect from the texture's top left) */
                rx = ry = 0.0f;
                rw = (rw + 2.0f) * PM64_SMOOTH_UP;
                rh = (rh + 2.0f) * PM64_SMOOTH_UP;
            }
            k = sLook[s].nq++;
            GXInitTexObj(&sLook[s].quad[k].tex, (void*)data, (u16)tw, (u16)th, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
                         GX_FALSE);
            GXInitTexObjLOD(&sLook[s].quad[k].tex, smooth ? GX_LINEAR : GX_NEAR, smooth ? GX_LINEAR : GX_NEAR, 0.0f,
                            0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            sLook[s].quad[k].s0 = rx / (float)tw;
            sLook[s].quad[k].s1 = (rx + rw) / (float)tw;
            if (at->flags & PART_FLIP) {
                sLook[s].quad[k].s0 = (rx + rw) / (float)tw;
                sLook[s].quad[k].s1 = rx / (float)tw;
            }
            sLook[s].quad[k].t0 = ry / (float)th;
            sLook[s].quad[k].t1 = (ry + rh) / (float)th;
            for (n = 0; n < 4; n++) {
                sLook[s].quad[k].x[n] = cx + c * ox[n] - sn * oy[n];
                sLook[s].quad[k].y[n] = cy + sn * ox[n] + c * oy[n];
            }
            sLook[s].quad[k].z = at->z;
            sLook[s].quad[k].joint = at->joint;
            sLook[s].quad[k].mode = at->followMode;
            sLook[s].quad[k].cx = cx;
            sLook[s].quad[k].cy = cy;
            for (n = 0; n < 3; n++) {
                sLook[s].quad[k].rest[n][0] = at->rest[n][0];
                sLook[s].quad[k].rest[n][1] = at->rest[n][1];
                sLook[s].quad[k].rest[n][2] = at->rest[n][2];
                sLook[s].quad[k].rest[n][3] = at->rest[n][3];
            }
        }
    }
}

/* the stand-in's sprite quads (lookStep), on m: the model's own matrix (its place, turn and size), lit as the
 * model is and in its material's colour (a tint, the host's fire blackening, a fade); alpha-tested pixels */
/* groups: the model's joints' matrices for this draw (portAnimPoseGroupMatrices under m), else (NULL) the pose's
 * world matrices as its last draw left them */
static void quadsDraw(int s, Mtx m, const AnimationPose* pose, Mtx* groups, int nGroups) {
    CameraEntry* cam = camGetCurPtr();
    Mtx mv, nrm;
    Vec at = {0.0f, 0.0f, 0.0f};
    GXColor tint = {0xFF, 0xFF, 0xFF, 0xFF};
    int k, n;
    if (cam == NULL || sLook[s].nq <= 0) {
        return;
    }
    if (pose->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR) {
        tint = pose->materialColor;
    }
    if (pose->materialColor2.r != 0xFF) {
        tint.a = (u8)(tint.a * pose->materialColor2.r / 255);
    }
    PSMTXMultVec(m, &at, &at);
    mapSetMaterialLight(pose->materialLightFlag | ANIM_MATERIAL_LIGHT_NO_VTX_COLOR, at);
    PSMTXConcat(cam->view, m, mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    PSMTXInvXpose(mv, nrm);
    GXLoadNrmMtxImm(nrm, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumIndStages(0);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKColor(GX_KCOLOR0, tint);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetAlphaCompare(GX_GREATER, 8, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, tint.a == 0xFF ? GX_TRUE : GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetCullMode(GX_CULL_NONE);
    for (k = 0; k < sLook[s].nq; k++) {
        const float su[4] = {sLook[s].quad[k].s0, sLook[s].quad[k].s1, sLook[s].quad[k].s1, sLook[s].quad[k].s0};
        const float sv[4] = {sLook[s].quad[k].t0, sLook[s].quad[k].t0, sLook[s].quad[k].t1, sLook[s].quad[k].t1};
        const int j = sLook[s].quad[k].joint;
        if (j >= 0 && ((groups != NULL && j < nGroups) ||
                       (groups == NULL && (pose->flags & ANIM_POSE_FLAG_WORLD_MATRICES) && pose->worldMatrices != NULL &&
                        j < pose->numWorldMatrices))) {
            /* (following a joint: its world matrix this draw, from the row's rest: it turns and squashes along) */
            Mtx w;
            PSMTXConcat(groups != NULL ? groups[j] : (*pose->worldMatrices)[j], sLook[s].quad[k].rest, w);
            if (sLook[s].quad[k].mode != 0) {
                /* (its place only, or with its size: the model's own axes, moved where the joint takes the quad's
                   middle, scaled about it as the joint's axes are against the model's) */
                Vec c0 = {sLook[s].quad[k].cx, sLook[s].quad[k].cy, sLook[s].quad[k].z}, cw, cm;
                Mtx f, t;
                PSMTXMultVec(w, &c0, &cw);
                PSMTXMultVec(m, &c0, &cm);
                PSMTXCopy(m, f);
                if (sLook[s].quad[k].mode == 2) {
                    int ax;
                    float sc[3];
                    for (ax = 0; ax < 3; ax++) {
                        const float lw = sqrtf(w[0][ax] * w[0][ax] + w[1][ax] * w[1][ax] + w[2][ax] * w[2][ax]);
                        const float lm = sqrtf(m[0][ax] * m[0][ax] + m[1][ax] * m[1][ax] + m[2][ax] * m[2][ax]);
                        sc[ax] = lm > 0.0f ? lw / lm : 1.0f;
                    }
                    PSMTXTrans(t, c0.x, c0.y, c0.z);
                    PSMTXConcat(f, t, f);
                    PSMTXScale(t, sc[0], sc[1], sc[2]);
                    PSMTXConcat(f, t, f);
                    PSMTXTrans(t, -c0.x, -c0.y, -c0.z);
                    PSMTXConcat(f, t, f);
                }
                f[0][3] += cw.x - cm.x;
                f[1][3] += cw.y - cm.y;
                f[2][3] += cw.z - cm.z;
                PSMTXCopy(f, w);
            }
            PSMTXConcat(cam->view, w, mv);
        } else {
            PSMTXConcat(cam->view, m, mv);
        }
        GXLoadPosMtxImm(mv, GX_PNMTX0);
        PSMTXInvXpose(mv, nrm);
        GXLoadNrmMtxImm(nrm, GX_PNMTX0);
        GXLoadTexObj(&sLook[s].quad[k].tex, GX_TEXMAP0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (n = 0; n < 4; n++) {
            GXPosition3f32(sLook[s].quad[k].x[n], sLook[s].quad[k].y[n], sLook[s].quad[k].z);
            GXNormal3f32(0.0f, 0.0f, 1.0f);
            GXTexCoord2f32(su[n], sv[n]);
        }
        GXEnd();
    }
}

/* animdrv.c's shape draw (TARGET_PC), after the shape's own textures are loaded: shape shapeId of pose drawn in the
 * PM64 sprite's pixels this frame? Then its texture map 0 and texture coordinate 0 are that (1). Only a shape with
 * one texture (map 0, coordinate 0). */
/* Kooper's shell's blue: his sprite's own shell colour (palette 0, index 9 of the linked ROM's sprite, as shellDraw
 * reads it), else PM64's value; and the shell's textures recoloured with it (shellTex) */
static uint8_t sShellBlue[3] = {57, 98, 205};
#define SHELL_TEX_MAX 32
static struct {
    const void* src;
    int fmt, w, h;
    uint8_t blue[3];
    uint8_t* tex; /* NULL: no green in it (drawn as it is) */
} sShellTex[SHELL_TEX_MAX] PORT_HOST_DATA;
static int sShellTexN PORT_HOST_DATA;

/* the shell's texture t, its green Kooper's blue: a texel greener than its red and blue (the TTYD shell's green, up
 * to (0, 170, 24), and its near-black green edge) becomes the blue times its green over 170, so its shading stays
 * and its edge a near-black blue; the white rim, the belly and the plates' dark lines stay the disc's. Made on first
 * use and kept: GX RGBA8; NULL for a texture with no green */
static const void* shellTex(const PortBoxTex* t) {
    uint8_t* rgba;
    uint8_t* out;
    int i, x, y, tx, ty, green = 0;
    const int tw = (t->width + 3) / 4, th = (t->height + 3) / 4;
    for (i = 0; i < sShellTexN; i++) {
        if (sShellTex[i].src == t->data && sShellTex[i].fmt == t->format && sShellTex[i].w == t->width &&
            sShellTex[i].h == t->height && !memcmp(sShellTex[i].blue, sShellBlue, 3)) {
            return sShellTex[i].tex;
        }
    }
    if (sShellTexN >= SHELL_TEX_MAX || t->tlut != NULL) {
        return NULL;
    }
    rgba = (uint8_t*)malloc((size_t)t->width * t->height * 4);
    out = (uint8_t*)calloc((size_t)tw * th, 64);
    if (rgba == NULL || out == NULL || !portPm64DecodeTexture(t->data, t->format, t->width, t->height, rgba)) {
        free(rgba);
        free(out);
        return NULL;
    }
    for (i = 0; i < t->width * t->height; i++) {
        uint8_t* c = rgba + (size_t)i * 4;
        if (c[3] != 0 && c[1] > c[0] + 16 && c[1] > c[2] + 4) {
            const float k = (float)c[1] / 170.0f;
            int q;
            for (q = 0; q < 3; q++) {
                const float v = sShellBlue[q] * k + 0.5f;
                c[q] = (uint8_t)(v > 255.0f ? 255.0f : v);
            }
            green++;
        }
    }
    if (green == 0) {
        free(out);
        out = NULL;
    } else {
        /* GX RGBA8: each 4x4 tile is 32 bytes of alpha-red pairs, then 32 of green-blue */
        for (ty = 0; ty < th; ty++) {
            for (tx = 0; tx < tw; tx++) {
                uint8_t* tile = out + ((size_t)ty * tw + tx) * 64;
                for (y = 0; y < 4; y++) {
                    for (x = 0; x < 4; x++) {
                        const int px = tx * 4 + x, py = ty * 4 + y, q = y * 4 + x;
                        if (px < t->width && py < t->height) {
                            const uint8_t* c = rgba + ((size_t)py * t->width + px) * 4;
                            tile[q * 2] = c[3];
                            tile[q * 2 + 1] = c[0];
                            tile[32 + q * 2] = c[1];
                            tile[32 + q * 2 + 1] = c[2];
                        }
                    }
                }
            }
        }
    }
    free(rgba);
    sShellTex[sShellTexN].src = t->data;
    sShellTex[sShellTexN].fmt = t->format;
    sShellTex[sShellTexN].w = t->width;
    sShellTex[sShellTexN].h = t->height;
    memcpy(sShellTex[sShellTexN].blue, sShellBlue, 3);
    sShellTex[sShellTexN].tex = out;
    sShellTexN++;
    return out;
}

int portPm64ShapeTex(const void* pose, int shapeId, int texCount, const void* boxTex) {
    const PortBoxTex* t = (const PortBoxTex*)boxTex;
    int s, k;
    if (pose == NULL || texCount != 1) {
        return 0;
    }
    for (s = 0; s < STANDS; s++) {
        const void* data;
        if (sShell[s].pose1 != 0 && sShell[s].ptr == (const AnimationPose*)pose) {
            /* Kooper's shell: its green his blue */
            if (t != NULL && t->hasTex && (data = shellTex(t)) != NULL) {
                GXTexObj obj;
                GXInitTexObj(&obj, (void*)data, (u16)t->width, (u16)t->height, GX_TF_RGBA8, (GXTexWrapMode)t->wrapS,
                             (GXTexWrapMode)t->wrapT, GX_FALSE);
                GXInitTexObjLOD(&obj, t->linear ? GX_LINEAR : GX_NEAR, t->linear ? GX_LINEAR : GX_NEAR, 0.0f, 0.0f,
                                0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
                GXLoadTexObj(&obj, GX_TEXMAP0);
                return 1;
            }
            return 0;
        }
    }
    for (s = 0; s < STANDS; s++) {
        if ((sLook[s].n > 0 || sLook[s].recolor) && sLook[s].pose == (const AnimationPose*)pose &&
            sStand[s].pose1 != 0) {
            const void* data;
            for (k = 0; k < sLook[s].n; k++) {
                if (sLook[s].part[k].shape == shapeId) {
                    GXLoadTexObj(&sLook[s].part[k].tex, GX_TEXMAP0);
                    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
                    GXLoadTexMtxImm(sLook[s].part[k].mtx, GX_TEXMTX0, GX_MTX2x4);
                    return 1;
                }
            }
            /* the body recoloured as the sprite's palette changes (burnt): its own texture, its own mapping */
            if (sLook[s].recolor && t != NULL && t->hasTex && (data = recolored(s, sStand[s].p, t, shapeId)) != NULL) {
                GXTexObj obj;
                GXInitTexObj(&obj, (void*)data, (u16)t->width, (u16)t->height, GX_TF_RGBA8, (GXTexWrapMode)t->wrapS,
                             (GXTexWrapMode)t->wrapT, GX_FALSE);
                GXInitTexObjLOD(&obj, t->linear ? GX_LINEAR : GX_NEAR, t->linear ? GX_LINEAR : GX_NEAR, 0.0f, 0.0f,
                                0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
                GXLoadTexObj(&obj, GX_TEXMAP0);
                return 1;
            }
        }
    }
    return 0;
}

/* the stand-in drawn; a paper-shadow draw leaves its joints' world matrices as the model's own draw made them: the
 * sprite quads that follow a joint (quadsDraw) read them, and the shadow's are flattened onto the floor (in battle
 * the shadow draws between the model's stages: the faces were drawn squashed at the feet, the models faceless) */
static void drawKeepJoints(int pose, AnimationPose* dst, Mtx mtx, int xluMode, float rotY, float scale) {
    static Mtx sKeep[64];
    const int n = dst->numWorldMatrices;
    const int keep = portPaperShadowPass() && (dst->flags & ANIM_POSE_FLAG_WORLD_MATRICES) &&
                     dst->worldMatrices != NULL && *dst->worldMatrices != NULL && n > 0 && n <= 64;
    if (keep) {
        memcpy(sKeep, *dst->worldMatrices, (size_t)n * sizeof(Mtx));
    }
    animPoseDrawMtx(pose, mtx, xluMode, rotY, scale);
    if (keep) {
        memcpy(*dst->worldMatrices, sKeep, (size_t)n * sizeof(Mtx));
    }
}

/* Kooper's sprite showing his shell alone: its spin's phase (0-7, rasters 7-14), else -1 */
static int shellPhase(int p, const Pm64Anim* sprite) {
    int i;
    if (p != PM64_PARTNER_KOOPER || sprite == NULL || !sShellMade) {
        return -1;
    }
    for (i = 0; i < sprite->count && i < PM64_MAX_PARTS; i++) {
        const int r = sprite->part[i].raster;
        if (r >= 0) {
            return r >= 7 && r <= 14 ? r - 7 : -1;
        }
    }
    return -1;
}

/* stand-in s's Kooper drawn as his blue Koopa shell (see SHELL_NAME), unturned as the posed model is (its front
 * -x), turned phase eighths round its middle; 0 while it isn't loaded yet (asked for: the card this frame) */
static int shellDraw(int s, AnimationPose* src, const Pm64Anim* sprite, int phase, float (*mtx)[4], int xluMode,
                     float scale, float alpha) {
    AnimationPose* dst;
    AnimationPoseData* dd;
    int pose;
    unsigned t;
    if (!shellValid(s)) {
        if (sShell[s].pose1 != 0) {
            shellFree(s);
        }
        sShell[s].want = 1; /* (loaded at the next frame's start: portPm64ModelsFrame) */
        return 0;
    }
    pose = sShell[s].pose1 - 1;
    dst = animPoseGetAnimPosePtr(pose);
    dd = animPoseGetAnimBaseDataPtr(pose);
    if (portCosmeticFindAnim(dd, SHELL_ANIM) == NULL) {
        return 0; /* (a disc without the shell pose: his card's shell) */
    }
    sShell[s].ptr = dst;
    if (sprite->sprite != NULL) {
        uint8_t pal[16][4];
        if (portPm64SpritePaletteRGBA(sprite->sprite, 0, pal) && pal[9][3] != 0) {
            memcpy(sShellBlue, pal[9], 3); /* (PM64 Kooper's shell blue, his own sprite's) */
        }
    }
    t = gp != NULL ? gp->retraceCount + 1 : 1;
    if (portInterpInBetween()) {
        animPoseMain(pose);
    } else if (sShell[s].stepped != t) {
        if (sShell[s].stepped == 0) {
            animPoseSetAnim(pose, SHELL_ANIM, TRUE);
        }
        sShell[s].stepped = t;
        animPoseMain(pose);
    }
    dst->materialFlag = src->materialFlag;
    dst->materialLightFlag = src->materialLightFlag;
    dst->materialColor = src->materialColor;
    dst->materialColor2 = src->materialColor2;
    if (alpha < 1.0f) {
        if (!(dst->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR)) {
            dst->materialColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
        }
        dst->materialFlag |= ANIM_MATERIAL_FLAG_EVT_COLOR;
        dst->materialColor.a = (u8)((float)dst->materialColor.a * (alpha < 0.0f ? 0.0f : alpha));
    }
    dst->gxCallback = src->gxCallback;
    dst->disableDraw = src->disableDraw;
    dst->flags &= ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN);
    dst->peraRotY = 0.0f;
    dst->rotationY = 0.0f;
    dst->peraTargetRotY = 0.0f;
    dst->scaleZFlip = 1.0f;
    animPoseDrawMtx(pose, mtx, xluMode, 45.0f * (float)phase, scale * SHELL_SCALE);
    if (xluMode == 1 && !portPaperShadowPass()) {
        static int sTold PORT_HOST_DATA; /* (a log's: not put back with the game) */
        const char* log = getenv("TTYD_PM64_LOG");
        if (!sTold && log != NULL && atoi(log) > 0) {
            sTold = 1;
            LOG("[pm64] TTYD look: Kooper's shell drawn as a TTYD Koopa shell, blue (%d, %d, %d)", sShellBlue[0],
                sShellBlue[1], sShellBlue[2]);
        }
    }
    return 1;
}

/* frame >= 0: the model's clock set to it (whole sprite frames); else period as portPm64ModelDraw's */
static int modelDraw(int poseId, int p, const char* anim, float (*mtx)[4], int xluMode, float rotY, float scale,
                     float period, float frame, float alpha, int flags, const Pm64Anim* sprite) {
    AnimationPose* src;
    AnimationPose* dst;
    AnimationPoseData* dd;
    unsigned t;
    int s, pose, phase;
    if (poseId < 0 || portPm64PartnerModel(p) == NULL || !portAnimGamePool()) {
        return 0; /* (the second screen's menu: the sprite; the stand-ins are the game's pool's) */
    }
    src = animPoseGetAnimPosePtr(poseId);
    for (s = 0; s < STANDS && sStand[s].source1 != poseId + 1; s++) {
    }
    if (s < STANDS && (!standValid(s) || sStand[s].p != p)) {
        standFree(s);
        s = STANDS;
    }
    if (s == STANDS) {
        /* loaded at the next frame's start (portPm64ModelsFrame); this frame the sprite */
        for (s = 0; s < sWants && sWant[s].source1 != poseId + 1; s++) {
        }
        if (s == sWants && sWants < WANTS) {
            sWant[sWants].source1 = poseId + 1;
            sWant[sWants].p = p;
            sWants++;
        }
        return 0;
    }
    pose = sStand[s].pose1 - 1;
    if ((flags & PM64_MODEL_FIXED) && commAnim(p, anim) == NULL && (phase = shellPhase(p, sprite)) >= 0 &&
        shellDraw(s, src, sprite, phase, mtx, xluMode, scale, alpha)) {
        return 1; /* (Kooper in his shell: the TTYD Koopa shell in Kooper's blue) */
    }
    dst = animPoseGetAnimPosePtr(pose);
    dd = animPoseGetAnimBaseDataPtr(pose);
    /* the animation, once a frame (a name the model hasn't got: its stand) */
    t = gp != NULL ? gp->retraceCount + 1 : 1;
    /* (an in-between frame at a high refresh rate: posed at that moment and put back after, never latched; the
       next real frame, same retrace, steps it: latched there, a 120 Hz screen froze it, Tippi) */
    if (portInterpInBetween()) {
        const OSTime saved = dst->localTime;
        const OSTime now = animTimeGetTime(dst->type);
        if (now < saved) {
            dst->localTime = now; /* (prevent unsigned underflow on loop wraps during 120fps interpolation) */
        }
        animPoseMain(pose);
        dst->localTime = saved;
    } else if (sStand[s].stepped != t) {
        sStand[s].stepped = t;
        if (anim == NULL || portCosmeticFindAnim(dd, anim) == NULL) {
            anim = "S_1";
        }
        if (strcmp(sStand[s].anim, anim) != 0) {
            animPoseSetAnim(pose, anim, TRUE);
            snprintf(sStand[s].anim, sizeof(sStand[s].anim), "%s", anim);
        }
        /* one loop of the model's in one of the PM64 sprite's (period frames: its own timing), at the host's rate;
           or (the poses) the sprite row's own frame: its clock set so the model shows that frame (a millisecond
           over it: the clock is whole milliseconds, and a frame's step key must be reached, not missed) */
        dst->localTimeRate = src->localTimeRate;
        if (frame >= 0.0f) {
            const float rate = period > 0.0f ? period : 1.0f;
            const OSTime ms = (OSTime)ceilf((frame / rate) * (1000.0f / 60.0f)) + (frame > 0.0f ? 1 : 0);
            dst->localTimeRate = rate;
            dst->localTime = animTimeGetTime(dst->type) - ms;
        } else if (period > 0.0f && dst->animId >= 0 && dst->animId < dd->animCount && dd->anims[dst->animId].data != NULL &&
            dd->anims[dst->animId].data->loopInfoCount > 0) {
            const float len = dd->anims[dst->animId].data->loopInfo[2];
            if (len > 0.0f) {
                dst->localTimeRate = src->localTimeRate * len / period;
            }
        }
        animPoseMain(pose);
        lookStep(s, p, pose, anim, frame, sprite);
    }
    /* the host's material for this draw, and its paper turn (stepped by this draw, then given back: the game
       waits on the host's, animPoseGetPeraEnd) */
    dst->materialFlag = src->materialFlag;
    dst->materialLightFlag = src->materialLightFlag;
    dst->materialColor = src->materialColor;
    dst->materialColor2 = src->materialColor2;
    if (alpha < 1.0f) {
        /* see-through (Bow's Outta Sight): the material's own colour, its alpha lowered */
        if (!(dst->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR)) {
            dst->materialColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
        }
        dst->materialFlag |= ANIM_MATERIAL_FLAG_EVT_COLOR;
        dst->materialColor.a = (u8)((float)dst->materialColor.a * (alpha < 0.0f ? 0.0f : alpha));
    }
    if (sLook[s].recolor && !(flags & PM64_MODEL_HOST_COLOR) && (dst->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR) &&
        dst->materialColor.a == 0xFF) {
        dst->materialFlag &= ~ANIM_MATERIAL_FLAG_EVT_COLOR; /* (recoloured as PM64 draws it: no host blackening) */
    }
    if (sLook[s].tint >= 0) {
        /* (the row's tint: PM64's dark burnt drawing, Bow's mint body; times a host's own colour where it has one: its
           fire blackening, the Party tab's dimming, a fade) */
        GXColor c = (dst->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR) ? dst->materialColor
                                                                       : (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
        c.r = (u8)(c.r * ((sLook[s].tint >> 16) & 0xFF) / 255);
        c.g = (u8)(c.g * ((sLook[s].tint >> 8) & 0xFF) / 255);
        c.b = (u8)(c.b * (sLook[s].tint & 0xFF) / 255);
        dst->materialColor = c;
        dst->materialFlag |= ANIM_MATERIAL_FLAG_EVT_COLOR;
    }
    dst->gxCallback = src->gxCallback;
    dst->disableDraw = src->disableDraw;
    if (flags & PM64_MODEL_FIXED) {
        /* (unturned: facing -x, as the PM64 sprites are drawn; the host's paper turn left alone) */
        dst->flags &= ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN);
        dst->peraRotY = 0.0f;
        dst->rotationY = 0.0f;
        dst->peraTargetRotY = 0.0f;
        dst->scaleZFlip = 1.0f;
        drawKeepJoints(pose, dst, mtx, xluMode, 0.0f, scale);
        if (portPm64LookStage(poseId, xluMode) && !portPaperShadowPass()) { /* (a menu's stage 2 too) */
            /* (the joints' matrices for this very draw, made here: the pose's world matrices are those of whichever
               of its passes evaluated them last, a frame behind when the opaque pass comes after: Watt's features
               trailed her round Mario in Turbo Charge) */
            static Mtx sGroups[64];
            Mtx q, t;
            int ng;
            PSMTXScale(t, scale, scale, scale);
            PSMTXConcat(mtx, t, q);
            ng = sLook[s].nq > 0 ? portAnimPoseGroupMatrices(pose, q, sGroups, 64) : 0;
            quadsDraw(s, q, dst, ng > 0 ? sGroups : NULL, ng);
        }
        return 1;
    }
    dst->flags = (dst->flags & ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN)) |
                 (src->flags & (ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN));
    dst->peraRotY = src->peraRotY;
    dst->rotationY = src->rotationY;
    dst->peraTargetRotY = src->peraTargetRotY;
    dst->scaleZFlip = src->scaleZFlip;
    drawKeepJoints(pose, dst, mtx, xluMode, rotY, scale);
    if (portPm64LookStage(poseId, xluMode) && !portPaperShadowPass() && sLook[s].nq > 0) {
        /* (the model's own turn: its paper turn's angle, or rotY unturned by paper; mirrored as it is) */
        Mtx q, t;
        PSMTXRotRad(t, 'y', 0.017453292f * ((dst->flags & ANIM_POSE_FLAG_PERA) ? dst->rotationY : rotY));
        PSMTXConcat(mtx, t, q);
        if (dst->scaleZFlip < 0.0f) {
            PSMTXScale(t, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(q, t, q);
        }
        PSMTXScale(t, scale, scale, scale);
        PSMTXConcat(q, t, q);
        quadsDraw(s, q, dst, NULL, 0);
    }
    src->rotationY = dst->rotationY;
    src->peraRotY = dst->peraRotY;
    src->peraTargetRotY = dst->peraTargetRotY;
    src->scaleZFlip = dst->scaleZFlip;
    return 1;
}

int portPm64ModelDraw(int poseId, int p, const char* anim, float (*mtx)[4], int xluMode, float rotY, float scale,
                      float period, float alpha) {
    return modelDraw(poseId, p, anim, mtx, xluMode, rotY, scale, period, -1.0f, alpha, 0, NULL);
}

int portPm64ModelDrawAt(int poseId, int p, const char* anim, float (*mtx)[4], int xluMode, float rotY, float scale,
                        float period, float frame, float alpha, int flags, const Pm64Anim* sprite) {
    return modelDraw(poseId, p, anim, mtx, xluMode, rotY, scale, period, frame, alpha, flags, sprite);
}

/* --- the per-part poses */

int portPm64PosesOn(void) {
    return modelsLook();
}

int portPm64ModelHasAnim(int p, const char* anim) {
    return commAnim(p, anim) != NULL;
}

int portPm64CommAnimInfo(int p, const char* anim, int* frames, int* loop) {
    const CommAnim* a = commAnim(p, anim);
    if (a == NULL || a->nLoop <= 0 || kCommLoops[a->firstLoop].end < 1.0f) {
        return 0;
    }
    if (frames != NULL) {
        *frames = (int)(kCommLoops[a->firstLoop].end + 0.5f);
    }
    if (loop != NULL) {
        *loop = kCommLoops[a->firstLoop].loop != 0;
    }
    return 1;
}

void portPm64ModelDrawWattSparks(int poseId, float (*mtx)[4], int xluMode, float scale, float alpha) {
    int s, sp;
    AnimationPose* src;
    AnimationPose* dst;
    unsigned t;
    if (poseId < 0 || !portAnimGamePool()) {
        return;
    }
    for (s = 0; s < STANDS && sStand[s].source1 != poseId + 1; s++) {
    }
    if (s == STANDS || sStand[s].p != PM64_PARTNER_WATT || !sparkOurs(s)) {
        return; /* (none, or its pose freed with the room and maybe another's now) */
    }
    sp = sStand[s].sparkPose1 - 1;
    src = animPoseGetAnimPosePtr(poseId);
    dst = animPoseGetAnimPosePtr(sp);
    if (src == NULL || dst == NULL || !(dst->flags & ANIM_POSE_FLAG_USED)) {
        return;
    }
    t = (gp != NULL ? gp->retraceCount : 0) + 1u;
    if (portInterpInBetween()) {
        animPoseMain(sp);
    } else if (sStand[s].sparkStepped != t) {
        if (sStand[s].sparkStepped == 0) {
            animPoseSetAnim(sp, "A_2", 1);
            LOG("[pm64] TTYD look: Watt's sparks (A_2) drawn as a second model on their own clock");
        }
        sStand[s].sparkStepped = t;
        animPoseMain(sp);
    }
    dst->materialFlag = src->materialFlag;
    dst->materialColor = src->materialColor;
    if (alpha < 1.0f) {
        if (!(dst->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR)) {
            dst->materialColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
        }
        dst->materialFlag |= ANIM_MATERIAL_FLAG_EVT_COLOR;
        dst->materialColor.a = (u8)((float)dst->materialColor.a * (alpha < 0.0f ? 0.0f : alpha));
    }
    dst->gxCallback = src->gxCallback;
    dst->disableDraw = src->disableDraw;
    dst->flags &= ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN);
    dst->peraRotY = 0.0f;
    dst->rotationY = 0.0f;
    dst->peraTargetRotY = 0.0f;
    dst->scaleZFlip = 1.0f;
    drawKeepJoints(sp, dst, mtx, xluMode, 0.0f, scale);
}

static const Pm64PoseRow* poseRow(int p, int battle, int row) {
    int i;
    if (p <= 0 || p >= PM64_PARTNER_COUNT || !sPosed[p]) {
        return NULL;
    }
    for (i = 0; i < posesOf(p)->nRows; i++) {
        const Pm64PoseRow* r = &posesOf(p)->rows[i];
        if (r->battle == (battle ? 1 : 0) && r->row == row) {
            return r;
        }
    }
    return NULL;
}

int portPm64PoseRowAt(int p, int i, int* battle, int* row) {
    if (p <= 0 || p >= PM64_PARTNER_COUNT || !sPosed[p] || i < 0 || i >= posesOf(p)->nRows) {
        return 0;
    }
    *battle = posesOf(p)->rows[i].battle;
    *row = posesOf(p)->rows[i].row;
    return 1;
}

const char* portPm64PoseAnim(int p, int battle, int row, int* frames, int* loop, int* sprite) {
    const Pm64PoseRow* r = poseRow(p, battle, row);
    if (r == NULL) {
        return NULL;
    }
    if (frames != NULL) {
        *frames = r->frames;
    }
    if (loop != NULL) {
        *loop = r->loop;
    }
    {
        /* (a row others animated: its clock on their animation's own length and loop, so every frame of it plays) */
        const CommAnim* a = commAnim(p, r->anim);
        if (a != NULL && a->nLoop > 0 && kCommLoops[a->firstLoop].end >= 1.0f) {
            if (frames != NULL) {
                *frames = (int)(kCommLoops[a->firstLoop].end + 0.5f);
            }
            if (loop != NULL) {
                *loop = kCommLoops[a->firstLoop].loop != 0;
            }
        }
    }
    if (sprite != NULL) {
        *sprite = r->sprite;
    }
    return r->anim;
}

int portPm64PoseFollows(int p, int battle, int row, int component) {
    const Pm64PoseRow* r = poseRow(p, battle, row);
    int i;
    for (i = 0; r != NULL && i < r->nParts; i++) {
        const Pm64PosePart* q = &posesOf(p)->parts[r->firstPart + i];
        if (q->raster < 0 && q->component == component && !(q->flags & PART_OFF)) {
            return 1;
        }
    }
    return 0;
}

void portPm64PoseEvents(int p, int battle, int row, float from, float to) {
    const Pm64PoseRow* r = poseRow(p, battle, row);
    const char* log = getenv("TTYD_PM64_LOG");
    int i;
    if (r == NULL || log == NULL || atoi(log) <= 0) {
        return;
    }
    for (i = 0; i < r->nEvents; i++) {
        const Pm64PoseEvent* e = &posesOf(p)->events[r->firstEvent + i];
        if ((float)e->f > from && (float)e->f <= to) {
            LOG("[pm64] pose event: %s %s at frame %d: %s", kModels[p].name, r->anim, e->f, e->what);
        }
    }
}

void portPm64ModelRelease(int poseId) {
    int s;
    for (s = 0; s < STANDS && portAnimGamePool(); s++) {
        if (poseId >= 0 && sStand[s].source1 == poseId + 1) {
            standFree(s);
        }
    }
}
