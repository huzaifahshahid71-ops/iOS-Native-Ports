/* Sticker Star's models and textures through the game's own animation driver (port/include/port/sticker_star.h,
 * "Its models"): a CGFX file of the linked game read (port/src/common/ctr_cgfx_pc.c), made into the game's model
 * and texture files (port/src/common/ss_model_make_pc.c) and handed to the game as files of its own, "a/ss_<name>"
 * and "a/ss_<name>-" (portModsSetHostFile, as spm_models_pc.c's), which animPoseEntry then loads like any of the
 * disc's. Nothing is written anywhere: the files live in memory for this run.
 *
 * Tests: $TTYD_SS_MODEL_LOG=1 logs each model made (its groups, shapes, animations and sizes; each mesh's material). */
#include "port/sticker_star.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/anim_check.h"
#include "port/ctr_cgfx.h"
#include "port/ctr_rom.h"
#include "port/mods.h"
#include "port/ss_model_make.h"

#define CGFX_MAX (64u << 20)
#define INSTALLED_MAX 128

static char sInstalled[INSTALLED_MAX][64]; /* (the names handed to the game this run) */
static int sInstalledCount;

/* path's CGFX, read and parsed: NULL with why */
static CtrCgfx* openCgfx(const char* path, char* why, size_t whySize) {
    size_t n = 0;
    uint8_t* d;
    char tmp[128];
    if (why == NULL || whySize == 0) {
        why = tmp;
        whySize = sizeof(tmp);
    }
    if (!portSsLinked()) {
        snprintf(why, whySize, "no Sticker Star linked");
        return NULL;
    }
    d = (uint8_t*)portSsLoad(path, CGFX_MAX, &n);
    if (d == NULL) {
        snprintf(why, whySize, "%s isn't in the linked game", path != NULL ? path : "(none)");
        return NULL;
    }
    return ctrCgfxOpen(d, n, why, whySize); /* (owns d from here, frees it on failure) */
}

static int strictAll(const char* name, void* user) {
    (void)name;
    (void)user;
    return 1; /* (every animation here is ours: the strict checks too) */
}

static void defaultName(const char* path, char* out, size_t size) {
    const char* base = strrchr(path, '/');
    size_t n;
    base = base != NULL ? base + 1 : path;
    n = strcspn(base, ".");
    if (n > 47) {
        n = 47;
    }
    snprintf(out, size, "ss_%.*s", (int)n, base);
}

int portSsModelMake(const char* path, const PortSsModelOptions* opt, const char* name, uint8_t** model,
                    uint32_t* modelSize, uint8_t** texture, uint32_t* textureSize, char* why, size_t whySize) {
    char tmp[160], own[64];
    SsMakeOptions o;
    CtrCgfx* c;
    int ok;
    if (why == NULL || whySize == 0) {
        why = tmp;
        whySize = sizeof(tmp);
    }
    *model = *texture = NULL;
    c = openCgfx(path, why, whySize);
    if (c == NULL) {
        return 0;
    }
    o.scale = opt != NULL && opt->scale > 0.0f ? opt->scale : PORT_SS_MODEL_SCALE;
    o.frameRate = opt != NULL && opt->frameRate > 0.0f ? opt->frameRate : PORT_SS_FRAME_RATE;
    o.keyStep = PORT_SS_KEY_STEP;
    o.anims = opt != NULL ? opt->anims : NULL;
    o.noAnimTex = opt != NULL ? opt->noAnimTex : 0;
    o.hide = opt != NULL ? opt->hide : NULL;
    if (name == NULL || name[0] == '\0') {
        defaultName(path, own, sizeof(own));
        name = own;
    }
    ok = ssModelMake(c, &o, name, model, modelSize, texture, textureSize, why, whySize);
    ctrCgfxClose(c);
    if (ok && !portAnimCheckModel(*model, *modelSize, strictAll, NULL, why, whySize)) {
        free(*model);
        free(*texture);
        *model = *texture = NULL;
        return 0;
    }
    return ok;
}

int portSsModelInstall(const char* path, const PortSsModelOptions* opt, char* as, size_t asSize, char* why,
                       size_t whySize) {
    char name[64], file[80], tmp[160];
    uint8_t *m = NULL, *t = NULL;
    uint32_t mSize = 0, tSize = 0;
    int i;
    if (why == NULL || whySize == 0) {
        why = tmp;
        whySize = sizeof(tmp);
    }
    if (path == NULL || path[0] == '\0') {
        snprintf(why, whySize, "no model named");
        return 0;
    }
    if (opt != NULL && opt->as != NULL && opt->as[0] != '\0') {
        snprintf(name, sizeof(name), "%.50s", opt->as);
    } else {
        defaultName(path, name, sizeof(name));
    }
    if (as != NULL && asSize > 0) {
        snprintf(as, asSize, "%s", name);
    }
    for (i = 0; i < sInstalledCount; i++) {
        if (strcmp(sInstalled[i], name) == 0) {
            return 1; /* (handed over already this run) */
        }
    }
    if (!portSsOn()) {
        snprintf(why, whySize, "no Sticker Star linked");
        return 0;
    }
    if (!portSsModelMake(path, opt, name, &m, &mSize, &t, &tSize, why, whySize)) {
        printf("[ss] model %s: not made: %s\n", path, why);
        fflush(stdout);
        return 0;
    }
    snprintf(file, sizeof(file), "/a/%s", name);
    portModsSetHostFile(file, m, mSize);
    snprintf(file, sizeof(file), "/a/%s-", name);
    portModsSetHostFile(file, t, tSize);
#ifdef TTYD_BACKEND_AURORA
    portModsHostFilesApply(); /* (the host files alone, as spm_models_pc.c does) */
#endif
    {
        /* (its meshes against the shapes made of them: every mesh drawn, those the file shows at rest shown) */
        CtrCgfx* c = openCgfx(path, NULL, 0);
        int meshes = 0, shown = 0, k;
        for (k = 0; c != NULL && k < ctrCgfxMeshCount(c); k++) {
            meshes++;
            shown += ctrCgfxMesh(c, k)->visible != 0;
        }
        ctrCgfxClose(c);
        printf("[ss] model %s: %u animations, %d meshes (%d shown at rest) in %u shapes, %u bytes, textures %u "
               "bytes: given to the game as a/%s\n",
               path, (unsigned)(m[0x148] << 24 | m[0x149] << 16 | m[0x14A] << 8 | m[0x14B]), meshes, shown,
               (unsigned)(m[0xE8] << 24 | m[0xE9] << 16 | m[0xEA] << 8 | m[0xEB]), (unsigned)mSize, (unsigned)tSize,
               name);
        fflush(stdout);
    }
    if (sInstalledCount < INSTALLED_MAX) {
        snprintf(sInstalled[sInstalledCount++], sizeof(sInstalled[0]), "%s", name);
    }
    free(m);
    free(t);
    return 1;
}

int portSsModelAnims(const char* path, PortSsAnimInfo* out, int max) {
    CtrCgfx* c = openCgfx(path, NULL, 0);
    int k, n = 0;
    if (c == NULL) {
        return -1;
    }
    for (k = 0; k < CTR_ANIM_KINDS; k++) {
        int a;
        for (a = 0; a < ctrCgfxAnimCount(c, k); a++) {
            const char* name = ctrCgfxAnimName(c, k, a);
            int i, at = -1;
            for (i = 0; i < n && i < max; i++) {
                if (strcmp(out[i].name, name) == 0) {
                    at = i;
                }
            }
            if (at < 0) {
                if (n < max) {
                    snprintf(out[n].name, sizeof(out[n].name), "%s", name);
                    out[n].frames = 0.0f;
                    out[n].loops = ctrCgfxAnimLoops(c, k, a);
                    out[n].kinds = 0;
                    at = n;
                }
                n++;
            }
            if (at >= 0) {
                const float f = ctrCgfxAnimFrames(c, k, a);
                out[at].frames = f > out[at].frames ? f : out[at].frames;
                out[at].kinds |= 1 << k;
            }
        }
    }
    ctrCgfxClose(c);
    return n;
}

int portSsModelBounds(const char* path, float bbox[6]) {
    return portSsModelPoseBounds(path, NULL, bbox);
}

int portSsModelPoseBounds(const char* path, const char* anim, float bbox[6]) {
    return portSsModelPoseBoundsAt(path, anim, 0.0f, bbox);
}

int portSsModelPoseBoundsAt(const char* path, const char* anim, float frame, float bbox[6]) {
    CtrCgfx* c = openCgfx(path, NULL, 0);
    float b[6] = {1e30f, 1e30f, 1e30f, -1e30f, -1e30f, -1e30f};
    const int sk = c != NULL && anim != NULL ? ctrCgfxAnimFind(c, CTR_ANIM_SKELETAL, anim) : -1;
    const int vi = c != NULL && anim != NULL ? ctrCgfxAnimFind(c, CTR_ANIM_VISIBILITY, anim) : -1;
    const int nb = c != NULL ? ctrCgfxBoneCount(c) : 0, nm = c != NULL ? ctrCgfxMeshCount(c) : 0;
    CtrSrt* local = NULL;
    float (*world)[3][4] = NULL;
    uint8_t* shown = NULL;
    int m, v, k;
    if (c == NULL) {
        return -1;
    }
    if (sk >= 0 || vi >= 0) {
        /* (posed: each vertex by its bone's matrix in the animation's first frame, the meshes it shows) */
        local = (CtrSrt*)calloc((size_t)nb + 1, sizeof(CtrSrt));
        world = (float (*)[3][4])calloc((size_t)nb + 1, sizeof(*world));
        shown = (uint8_t*)calloc((size_t)nm + 1, 1);
        if (local != NULL && world != NULL && shown != NULL) {
            ctrCgfxSampleSkeleton(c, sk, frame, local);
            ctrCgfxWorld(c, local, world);
            ctrCgfxSampleVisibility(c, vi, frame, shown);
        } else {
            free(local), free(world), free(shown);
            local = NULL, world = NULL, shown = NULL;
        }
    }
    for (m = 0; m < nm; m++) {
        const CtrMesh* x = ctrCgfxMesh(c, m);
        if (shown != NULL ? !shown[m] : !x->visible) {
            continue;
        }
        for (v = 0; v < x->vertexCount; v++) {
            const CtrVertex* q = &x->vertices[v];
            for (k = 0; k < 3; k++) {
                const float p = world != NULL && q->bone >= 0 && q->bone < nb
                                    ? world[q->bone][k][0] * q->local[0] + world[q->bone][k][1] * q->local[1] +
                                          world[q->bone][k][2] * q->local[2] + world[q->bone][k][3]
                                    : q->pos[k];
                b[k] = p < b[k] ? p : b[k];
                b[3 + k] = p > b[3 + k] ? p : b[3 + k];
            }
        }
    }
    free(local), free(world), free(shown);
    ctrCgfxClose(c);
    if (b[0] > b[3]) {
        return -1; /* (nothing shown at rest) */
    }
    memcpy(bbox, b, sizeof(b));
    return 1;
}

int portSsModelBones(const char* path, char* names, int max, int nameSize) {
    CtrCgfx* c = openCgfx(path, NULL, 0);
    int i, n;
    if (c == NULL) {
        return -1;
    }
    n = ctrCgfxBoneCount(c);
    for (i = 0; i < n && i < max && names != NULL; i++) {
        snprintf(names + (size_t)i * nameSize, (size_t)nameSize, "%s", ctrCgfxBone(c, i)->name);
    }
    ctrCgfxClose(c);
    return n;
}

int portSsTextureNames(const char* path, char* names, int max, int nameSize) {
    CtrCgfx* c = openCgfx(path, NULL, 0);
    int i, n;
    if (c == NULL) {
        return -1;
    }
    n = ctrCgfxTextureCount(c);
    for (i = 0; i < n && i < max && names != NULL; i++) {
        snprintf(names + (size_t)i * nameSize, (size_t)nameSize, "%s", ctrCgfxTextureName(c, i));
    }
    ctrCgfxClose(c);
    return n > 0 ? n : -1;
}

static uint32_t rd32(const uint8_t* p) {
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

unsigned char* portSsNamedTextureDecode(const char* name, int* w, int* h) {
    char path[300], info[300], best[300] = "", why[160];
    const int files = portSsFileCount();
    uint8_t *d = NULL, *t = NULL, *one = NULL;
    size_t dn = 0, tn = 0, len;
    uint32_t count, k;
    unsigned char* px = NULL;
    int i;
    if (name == NULL || !portSsLinked()) {
        return NULL;
    }
    for (i = 0; i < files; i++) {
        (void)portSsFilePathCopy(i, path, sizeof(path));
        len = strlen(path);
        if (strncmp(path, "/NWTexture/", 11) != 0 || len < 16 || strcmp(path + len - 4, ".bin") != 0 ||
            strcmp(path + len - 9, "_info.bin") == 0) {
            continue;
        }
        if (best[0] == '\0' || strstr(path, "_en.bin") != NULL) {
            snprintf(best, sizeof(best), "%s", path); /* (English's, else the first) */
        }
    }
    if (best[0] == '\0') {
        return NULL;
    }
    snprintf(info, sizeof(info), "%.*s_info.bin", (int)(strlen(best) - 4), best);
    t = (uint8_t*)portSsLoad(info, 4u << 20, &tn);
    d = (uint8_t*)portSsLoad(best, CGFX_MAX, &dn);
    if (t == NULL || d == NULL || tn < 4) {
        goto done;
    }
    count = rd32(t);
    if (count == 0 || count > 100000 || 4 + (size_t)count * 16 > tn) {
        goto done;
    }
    for (k = 0; k < count; k++) {
        const uint8_t* e = t + 4 + (size_t)k * 16;
        const size_t at = 4 + (size_t)count * 16 + rd32(e);
        const size_t off = rd32(e + 4), stored = rd32(e + 12);
        CtrCgfx* c;
        if (at >= tn || strnlen((const char*)t + at, tn - at) >= tn - at || strcmp((const char*)t + at, name) != 0) {
            continue;
        }
        if (stored == 0 || off > dn || stored > dn - off || (one = (uint8_t*)malloc(stored)) == NULL) {
            break;
        }
        memcpy(one, d + off, stored);
        len = stored;
        one = (uint8_t*)ctrUnpackOwned(one, &len, CGFX_MAX); /* (frees it on failure) */
        c = one != NULL ? ctrCgfxOpen(one, len, why, sizeof(why)) : NULL; /* (owns it from here) */
        one = NULL;
        if (c != NULL) {
            px = ctrCgfxTextureCount(c) > 0 ? ctrCgfxTextureDecode(c, 0, w, h) : NULL;
            ctrCgfxClose(c);
        }
        break;
    }
done:
    free(t);
    free(d);
    return px;
}

unsigned char* portSsTextureDecode(const char* path, const char* name, int* w, int* h) {
    CtrCgfx* c = openCgfx(path, NULL, 0);
    unsigned char* px = NULL;
    int i;
    if (c == NULL) {
        return NULL;
    }
    i = name != NULL ? ctrCgfxTextureFind(c, name) : 0;
    if (i >= 0 && i < ctrCgfxTextureCount(c)) {
        px = ctrCgfxTextureDecode(c, i, w, h);
    }
    ctrCgfxClose(c);
    return px;
}
