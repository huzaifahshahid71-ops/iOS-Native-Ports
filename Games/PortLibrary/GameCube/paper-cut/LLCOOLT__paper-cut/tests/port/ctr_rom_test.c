/* ctr_rom_test: the Sticker Star link's readers (port/include/port/ctr_rom.h, ctr_cgfx.h, ss_model_make.h) on the
 * tester's own decrypted dump ($PAPERCUT_SS_DISC: a .3ds/.cci/.cia or a RomFS folder; skipped, passing, without
 * one). Nothing from the game is in this file: only names the game's files have, and what the readers must make of
 * them. Without a dump, the compression and the encrypted refusal are checked on bytes made up here. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/anim_check.h"
#include "port/ctr_cgfx.h"
#include "port/ctr_rom.h"
#include "port/nx_audio.h"
#include "port/ss_model_make.h"

static int sFails;

#define CHECK(cond, ...)                                                                                              \
    do {                                                                                                              \
        if (!(cond)) {                                                                                                \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);                                                               \
            printf(__VA_ARGS__);                                                                                      \
            printf("\n");                                                                                             \
            sFails++;                                                                                                 \
        }                                                                                                             \
    } while (0)

static int strictAll(const char* n, void* u) {
    (void)n;
    (void)u;
    return 1;
}

/* LZ11 of a made-up run: a literal block, then a back reference */
static void testPacking(void) {
    /* "ABCDABCDABCD": 4 literals, then a reference 8 long, 4 back */
    static const unsigned char kLz11[] = {0x11, 12, 0, 0, 0x08, 'A', 'B', 'C', 'D', 0x70, 0x03};
    size_t out = 0;
    unsigned char buf[16];
    CHECK(ctrPackOf(kLz11, sizeof(kLz11), 64, &out) == CTR_PACK_LZ11 && out == 12, "LZ11 not seen (%zu)", out);
    CHECK(ctrUnpack(CTR_PACK_LZ11, kLz11, sizeof(kLz11), buf, 12) && memcmp(buf, "ABCDABCDABCD", 12) == 0,
          "LZ11 not unpacked");
}

/* an NCSD whose partition's NCCH says nothing of NoCrypto and has no plain RomFS: refused as encrypted */
static void testEncrypted(void) {
    const char* path = "ctr_rom_test_enc.3ds";
    unsigned char* d = (unsigned char*)calloc(1, 0x8000);
    FILE* f;
    int err = -1;
    CtrRom* r;
    memcpy(d + 0x100, "NCSD", 4);
    d[0x104] = 0x40; /* (its size in media units) */
    d[0x120] = 0x10; /* partition 0 at 0x2000 */
    d[0x124] = 0x30;
    memcpy(d + 0x2000 + 0x100, "NCCH", 4);
    memcpy(d + 0x2000 + 0x150, "CTR-P-TEST", 10);
    d[0x2000 + 0x1B0] = 0x8; /* its RomFS at 0x1000 in, encrypted (no IVFC there) */
    d[0x2000 + 0x1B4] = 0x8;
    f = fopen(path, "wb");
    if (f == NULL) {
        return;
    }
    fwrite(d, 1, 0x8000, f);
    fclose(f);
    free(d);
    r = ctrRomOpen(path, &err);
    CHECK(r == NULL && err == CTR_ROM_ENCRYPTED, "an encrypted NCSD read (%d)", err);
    ctrRomClose(r);
    remove(path);
}

static CtrCgfx* loadModel(CtrRom* r, const char* path) {
    size_t n = 0;
    char why[256];
    void* d = ctrRomLoad(r, path, 16u << 20, &n);
    CtrCgfx* c;
    d = d != NULL ? ctrUnpackOwned(d, &n, 16u << 20) : NULL;
    c = d != NULL ? ctrCgfxOpen((uint8_t*)d, n, why, sizeof(why)) : NULL;
    CHECK(c != NULL, "%s: %s", path, d != NULL ? why : "not read");
    return c;
}

/* the Star Haven bosses' models (ss_bosses_aurora.c): what was once read wrong */
static void testBosses(CtrRom* r) {
    CtrCgfx* c = loadModel(r, "/Graphics/enemy/e_koopa.bcrez");
    if (c != NULL) {
        /* a bone track's translation is in slots 7-9 (6 is the rotation's W): "all" stands 21.7 up, not forward */
        const int b = ctrCgfxBoneFind(c, "all"), a = ctrCgfxAnimFind(c, CTR_ANIM_SKELETAL, "KPA_S_1");
        CtrSrt* s = (CtrSrt*)calloc((size_t)ctrCgfxBoneCount(c) + 1, sizeof(CtrSrt));
        float* five = (float*)calloc((size_t)ctrCgfxMaterialCount(c) * 5 + 5, sizeof(float));
        int m;
        if (s != NULL && b >= 0 && a >= 0) {
            ctrCgfxSampleSkeleton(c, a, 0.0f, s);
            CHECK(s[b].translate[1] > 20.0f && fabsf(s[b].translate[2]) < 1.0f, "Bowser's all at %.1f %.1f %.1f",
                  s[b].translate[0], s[b].translate[1], s[b].translate[2]);
        }
        /* a material track ("Materials[\"body_mat\"].TextureCoordinators[0].Scale") reaches its material */
        for (m = 0; m < ctrCgfxMaterialCount(c) && strcmp(ctrCgfxMaterial(c, m)->name, "body_mat") != 0; m++) {
        }
        if (five != NULL && m < ctrCgfxMaterialCount(c)) {
            ctrCgfxSampleMaterials(c, ctrCgfxAnimFind(c, CTR_ANIM_MATERIAL, "KPA_S_1"), 0.0f, five, NULL);
            CHECK(fabsf(five[m * 5 + 3] - ctrCgfxMaterial(c, m)->uvScale[0]) > 0.01f, "Bowser's body_mat unmoved");
        }
        free(s);
        free(five);
        ctrCgfxClose(c);
    }
    c = loadModel(r, "/Graphics/enemy/e_dekasanbo_head.bcrez");
    if (c != NULL) {
        /* segment scale compensation is each bone's own flag: the eyes sit in the face, not 200 out */
        const int b = ctrCgfxBoneFind(c, "eye");
        CHECK(b >= 0 && fabsf(ctrCgfxBone(c, b)->world[0][3]) < 40.0f, "Pokey's eye at x %.1f",
              b >= 0 ? ctrCgfxBone(c, b)->world[0][3] : 0.0f);
        ctrCgfxClose(c);
    }
    c = loadModel(r, "/Graphics/enemy/e_dekasanbo_all.bcrez");
    if (c != NULL) {
        /* a model the file never shows (its game shows it by code): its textured meshes shown */
        int m, shown = 0;
        for (m = 0; m < ctrCgfxMeshCount(c); m++) {
            shown += ctrCgfxMesh(c, m)->visible != 0;
        }
        CHECK(shown > 30, "Tower Power Pokey: %d of %d meshes shown", shown, ctrCgfxMeshCount(c));
        ctrCgfxClose(c);
    }
}

static void testDump(const char* path) {
    int err = -1, i;
    CtrRom* r = ctrRomOpen(path, &err);
    size_t n = 0;
    void* d;
    char why[256];
    CtrCgfx* c;
    CHECK(r != NULL, "the dump can't be opened (%s)", ctrRomError(err));
    if (r == NULL) {
        return;
    }
    if (ctrRomKind(r) != CTR_ROM_FOLDER) {
        CHECK(strstr(ctrRomProductCode(r), "AG5") != NULL, "product code %s", ctrRomProductCode(r));
    }
    CHECK(ctrRomCount(r) > 1000, "only %d files", ctrRomCount(r));
    CHECK(ctrRomFind(r, "sound/stream/STRM_BGM_TITLE.bcstm") >= 0, "no title music");
    /* text: the enemy names */
    d = ctrRomLoad(r, "/messages/US_English/Enemy.msbt", 1u << 20, &n);
    if (d != NULL) {
        CtrMsbt* m = ctrMsbtOpen(d, n);
        const int k = m != NULL ? ctrMsbtFind(m, "enemy_name_LUCIE") : -1;
        CHECK(m != NULL && ctrMsbtCount(m) > 10, "Enemy.msbt not read");
        CHECK(k >= 0 && strcmp(ctrMsbtText(m, k), "Kersti") == 0, "Kersti's name: %s", k >= 0 ? ctrMsbtText(m, k) : "-");
        ctrMsbtClose(m);
        free(d);
    }
    /* music: every stream plays to its end at its length, and a looping one seeks back to its loop */
    {
        int streams = 0, played = 0;
        for (i = 0; i < ctrRomCount(r); i++) {
            const char* p = ctrRomPath(r, i);
            NxAudioInfo info;
            NxAudio* a;
            static short buf[8192];
            unsigned total = 0;
            int got;
            if (strncmp(p, "/sound/stream/", 14) != 0) {
                continue;
            }
            streams++;
            d = ctrRomLoad(r, p, 64u << 20, &n);
            a = d != NULL ? portNxAudioOpenMem((unsigned char*)d, n, &info, why, sizeof(why)) : NULL;
            CHECK(a != NULL, "%s: %s", p, d != NULL ? why : "not read");
            if (a == NULL) {
                continue;
            }
            while ((got = portNxAudioRead(a, buf, 4096)) > 0) {
                total += (unsigned)got;
            }
            CHECK(total == info.length, "%s: %u frames of %u", p, total, info.length);
            CHECK(!info.hasLoop || portNxAudioSeek(a, info.loopStart), "%s: no seek to its loop", p);
            portNxAudioClose(a);
            played++;
        }
        CHECK(streams > 100 && played == streams, "%d of %d streams", played, streams);
    }
    /* a model: Kersti's, decoded and made into the game's */
    d = ctrRomLoad(r, "/Graphics/party/p_lucie02.bcrez", 16u << 20, &n);
    d = d != NULL ? ctrUnpackOwned(d, &n, 16u << 20) : NULL;
    c = d != NULL ? ctrCgfxOpen((uint8_t*)d, n, why, sizeof(why)) : NULL;
    CHECK(c != NULL, "Kersti's model: %s", d != NULL ? why : "not read");
    if (c != NULL) {
        SsMakeOptions o = {0.55f, 1.0f, 2, NULL, 0};
        uint8_t *m = NULL, *t = NULL;
        uint32_t ms = 0, ts = 0;
        int w = 0, h = 0;
        unsigned char* px;
        float b[6];
        CHECK(ctrCgfxBoneCount(c) > 10 && ctrCgfxMeshCount(c) > 3, "bones %d meshes %d", ctrCgfxBoneCount(c),
              ctrCgfxMeshCount(c));
        CHECK(ctrCgfxAnimFind(c, CTR_ANIM_SKELETAL, "p_lucie02_s") >= 0, "no stand animation");
        CHECK(ctrCgfxBounds(c, b) && b[4] - b[1] > 10.0f && b[4] - b[1] < 40.0f, "her height %.1f", b[4] - b[1]);
        px = ctrCgfxTextureDecode(c, 0, &w, &h);
        CHECK(px != NULL && w >= 8 && h >= 8, "her first texture");
        free(px);
        CHECK(ssModelMake(c, &o, "ss_test", &m, &ms, &t, &ts, why, sizeof(why)), "not made: %s", why);
        CHECK(m == NULL || portAnimCheckModel(m, ms, strictAll, NULL, why, sizeof(why)), "made, not right: %s", why);
        free(m);
        free(t);
        ctrCgfxClose(c);
    }
    testBosses(r);
    ctrRomClose(r);
}

int main(void) {
    const char* dump = getenv("PAPERCUT_SS_DISC");
    testPacking();
    testEncrypted();
    if (dump == NULL || dump[0] == '\0') {
        printf("ctr_rom_test: no Sticker Star dump ($PAPERCUT_SS_DISC): its own checks skipped\n");
    } else {
        testDump(dump);
    }
    printf("ctr_rom_test: %s\n", sFails ? "FAILED" : "passed");
    return sFails ? 1 : 0;
}
