/* The rooms' small pictures (port/include/port/room_thumbs.h): taken on a quiet frame of each visit, saved as
 * <user>/thumbs/<room>.png, drawn on fast travel's map (warp_map_aurora.c). The capture and the textures as the
 * Scrapbook's (scrapbook_aurora.c): the picture made small on the capture's thread, the PNG made here (and written
 * by the writer thread), a few
 * textures kept, one replaced only when no draw of the last frames can still read it. */
#include "port/room_thumbs.h"
#include "port/area_maps.h"
#include "port/bg_write.h"
#include "port/file_pc.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/practice.h"
#include "port/replay.h"
#include "driver/camdrv.h"
#include "driver/fadedrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "system.h"
#include "win/win_main.h"
#include <aurora/picture.h>
#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_surface.h>
#include <dolphin/gx.h>
#include <dolphin/vi.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define THUMB_W 128
#define THUMB_H 96
#define TEXS 3

/* --- taking them --- */

/* the picture under way: 0 none, 1 asked, 2 here (sSmall), 3 can't be read */
static SDL_AtomicInt sCapState, sCapGen;
static u8 sSmall[THUMB_W * THUMB_H * 3];
static int sSmallMean;
static int sCapWaited, sCapTries;
static char sCapRoom[8]; /* the room the picture asked for is of */
static char sVisit[8];   /* the room of this visit; "" once its picture is taken (or none to take) */
static int sSteady;

static void forget(const char* room);

/* on the GPU's map callback's thread: the middle 4:3 of the picture, made small (a box filter), its brightness */
static void capRead(void* user, const unsigned char* rgba, unsigned int w, unsigned int h) {
    unsigned cw, ch, cx0, cy0;
    long long sum = 0;
    int x, y;
    if ((int)(intptr_t)user != SDL_GetAtomicInt(&sCapGen) || SDL_GetAtomicInt(&sCapState) != 1) {
        return;
    }
    if (rgba == NULL || w < 32 || h < 32) {
        SDL_SetAtomicInt(&sCapState, 3);
        return;
    }
    /* (wider than 4:3: its sides cut; taller (a phone held upright): its top and foot) */
    cw = w * 3 > h * 4 ? h * 4 / 3 : w;
    ch = w * 3 > h * 4 ? h : w * 3 / 4;
    cx0 = (w - cw) / 2;
    cy0 = (h - ch) / 2;
    for (y = 0; y < THUMB_H; y++) {
        const unsigned sy0 = cy0 + (unsigned)((long long)y * ch / THUMB_H);
        const unsigned sy1 = cy0 + (unsigned)((long long)(y + 1) * ch / THUMB_H);
        for (x = 0; x < THUMB_W; x++) {
            const unsigned sx0 = cx0 + (unsigned)((long long)x * cw / THUMB_W);
            const unsigned sx1 = cx0 + (unsigned)((long long)(x + 1) * cw / THUMB_W);
            unsigned r = 0, g = 0, b = 0, n = 0, sx, sy;
            u8* out = &sSmall[((size_t)y * THUMB_W + x) * 3];
            for (sy = sy0; sy < (sy1 > sy0 ? sy1 : sy0 + 1); sy++) {
                const unsigned char* row = rgba + (size_t)sy * w * 4;
                for (sx = sx0; sx < (sx1 > sx0 ? sx1 : sx0 + 1); sx++) {
                    r += row[sx * 4];
                    g += row[sx * 4 + 1];
                    b += row[sx * 4 + 2];
                    n++;
                }
            }
            out[0] = (u8)(r / n);
            out[1] = (u8)(g / n);
            out[2] = (u8)(b / n);
            sum += out[0] + out[1] + out[2];
        }
    }
    sSmallMean = (int)(sum / ((long long)THUMB_W * THUMB_H * 3));
    SDL_SetAtomicInt(&sCapState, 2);
}

static void thumbPath(const char* room, char* out, size_t size) {
    snprintf(out, size, "%s/thumbs/%.6s.png", portPracticeUserDir(), room);
}

static void saveSmall(void) {
    char path[760];
    SDL_Surface* s;
    int ok, i;
    /* (each channel to 6 bits: the same picture to the eye at this size, and a PNG a third smaller) */
    for (i = 0; i < THUMB_W * THUMB_H * 3; i++) {
        sSmall[i] = (u8)((sSmall[i] & 0xFC) | (sSmall[i] >> 6));
    }
    /* (its folder made by the writer thread, as it writes: port/bg_write.h) */
    thumbPath(sCapRoom, path, sizeof(path));
    s = SDL_CreateSurfaceFrom(THUMB_W, THUMB_H, SDL_PIXELFORMAT_RGB24, sSmall, THUMB_W * 3);
    ok = 0;
    if (s != NULL) {
        /* the PNG made in memory here and written by the writer thread (port/bg_write.h): written here, the file's
           create and close held a frame in the room's first seconds shown, up to 4 s on a PC, 12-05 */
        SDL_IOStream* io = SDL_IOFromDynamicMem();
        if (io != NULL) {
            if (SDL_SavePNG_IO(s, io, false)) {
                const void* mem =
                    SDL_GetPointerProperty(SDL_GetIOProperties(io), SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER, NULL);
                const Sint64 n = SDL_GetIOSize(io);
                if (mem != NULL && n > 0) {
                    portBgReplace(path, (const char*)mem, (size_t)n);
                    ok = 1;
                }
            }
            SDL_CloseIO(io);
        }
    }
    SDL_DestroySurface(s);
    if (ok) {
        forget(sCapRoom); /* (a picture of it drawn before: read again) */
        printf("[thumbs] %s taken (%dx%d, brightness %d)\n", sCapRoom, THUMB_W, THUMB_H, sSmallMean);
    } else {
        printf("[thumbs] %s: cannot write %s\n", sCapRoom, path);
    }
    fflush(stdout);
}

/* a quiet frame: the field up, Mario his own and free, nothing over the picture */
static int quiet(void) {
    const MarioWork* mp = marioGetPtr();
    return gp != NULL && mp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle &&
           marioStGetSystemLevel() == 0 && marioChkKey() && marioChkCtrl() && !winCheck() && fadeIsFinish() &&
           !statusWinCheck() && mp->characterId == 0 && !portReplayActive();
}

static int steadyFrames(void) {
    const char* e = getenv("TTYD_THUMBS_STEADY");
    return e != NULL && atoi(e) > 0 ? atoi(e) : 45;
}

static void frameHook(void) {
    const int state = SDL_GetAtomicInt(&sCapState);
    const SequenceType seq = seqGetSeq();
    int room;
    if (state == 2) {
        SDL_SetAtomicInt(&sCapState, 0);
        if (sSmallMean < 14 && ++sCapTries < 6) {
            sSteady = 0; /* black: a fade the checks didn't see; again a little later */
            snprintf(sVisit, sizeof(sVisit), "%s", sCapRoom);
            return;
        }
        saveSmall();
        sCapTries = 0;
        return;
    }
    if (state == 3) {
        SDL_SetAtomicInt(&sCapState, 0);
        printf("[thumbs] the picture can't be read here: none taken\n");
        fflush(stdout);
        return;
    }
    if (state == 1) {
        if (++sCapWaited > 120) { /* never came: asked again */
            SDL_AddAtomicInt(&sCapGen, 1);
            SDL_SetAtomicInt(&sCapState, 0);
            snprintf(sVisit, sizeof(sVisit), "%s", sCapRoom);
        }
        return;
    }
    if (seq == SEQ_MAP_CHANGE || seq == SEQ_TITLE || seq == SEQ_LOAD || gp == NULL) {
        sVisit[0] = '\0'; /* (the next room's visit starts when it is up) */
        sSteady = -1;
        sCapTries = 0;
        return;
    }
    if (seq != SEQ_GAME) {
        return;
    }
    if (sSteady < 0) { /* a new visit: the room's picture to take */
        room = portAreaRoomFind(gp->currentMapName);
        snprintf(sVisit, sizeof(sVisit), "%s", room >= 0 ? portAreaRooms[room].map : "");
        sSteady = 0;
    }
    if (sVisit[0] == '\0') {
        return;
    }
    if (!quiet()) {
        sSteady = 0;
        return;
    }
    if (++sSteady < steadyFrames()) {
        return;
    }
    {
        const int gen = SDL_AddAtomicInt(&sCapGen, 1) + 1;
        snprintf(sCapRoom, sizeof(sCapRoom), "%s", sVisit);
        SDL_SetAtomicInt(&sCapState, 1);
        sCapWaited = 0;
        if (!aurora_capture_picture(capRead, (void*)(intptr_t)gen)) {
            SDL_SetAtomicInt(&sCapState, 0); /* (another capture waiting: next frame) */
            sSteady = 0;
            return;
        }
        sVisit[0] = '\0'; /* once a visit */
    }
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portRoomThumbsInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    sSteady = -1;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}

/* --- drawing them --- */

typedef struct Tex {
    char room[8];
    u8* px; /* NULL: none (missing: no file when last looked) */
    int missing;
    u32 used, looked;
    GXTexObj obj;
} Tex;
static Tex sTex[TEXS];

static void forget(const char* room) {
    int i;
    for (i = 0; i < TEXS; i++) {
        if (strcmp(sTex[i].room, room) == 0) {
            sTex[i].missing = 0;
            sTex[i].looked = 0;
            sTex[i].room[0] = sTex[i].px != NULL ? '!' : '\0'; /* (the pixels kept until no draw reads them) */
        }
    }
}

static Tex* texOf(const char* room) {
    const u32 now = VIGetRetraceCount();
    Tex* t = NULL;
    SDL_Surface *raw, *s;
    char path[760];
    int i, x, y, w, h;
    for (i = 0; i < TEXS; i++) {
        if (strcmp(sTex[i].room, room) == 0) {
            if (sTex[i].missing && now - sTex[i].looked > 120) {
                break; /* (looked again now and then: taken since) */
            }
            sTex[i].used = now;
            return sTex[i].missing ? NULL : &sTex[i];
        }
    }
    for (i = 0; i < TEXS; i++) {
        if (strcmp(sTex[i].room, room) == 0 || (sTex[i].px == NULL && sTex[i].room[0] == '\0')) {
            t = &sTex[i];
            break;
        }
        if (now - sTex[i].used > 8 && (t == NULL || sTex[i].used < t->used)) {
            t = &sTex[i];
        }
    }
    if (t == NULL) {
        return NULL; /* (all drawn just now: next frame) */
    }
    if (t->px != NULL && now - t->used <= 8) {
        return NULL;
    }
    if (t->px != NULL) {
        SDL_aligned_free(t->px);
        t->px = NULL;
    }
    snprintf(t->room, sizeof(t->room), "%.6s", room);
    t->used = t->looked = now;
    t->missing = 1;
    thumbPath(room, path, sizeof(path));
    raw = SDL_LoadPNG(path);
    s = raw != NULL ? SDL_ConvertSurface(raw, SDL_PIXELFORMAT_RGBA32) : NULL;
    SDL_DestroySurface(raw);
    if (s == NULL || s->w < 8 || s->h < 8) {
        SDL_DestroySurface(s);
        return NULL;
    }
    w = s->w & ~3;
    h = s->h & ~3;
    t->px = (u8*)SDL_aligned_alloc(32, (size_t)w * h * 4);
    if (t->px == NULL) {
        SDL_DestroySurface(s);
        return NULL;
    }
    for (y = 0; y < h; y++) { /* (RGBA8's 4x4 tiles: AR then GB) */
        const u8* row = (const u8*)s->pixels + (size_t)y * s->pitch;
        for (x = 0; x < w; x++) {
            u8* tile = t->px + ((y / 4) * (w / 4) + x / 4) * 64;
            const int at = ((y & 3) * 4 + (x & 3)) * 2;
            tile[at] = 0xFF;
            tile[at + 1] = row[x * 4];
            tile[32 + at] = row[x * 4 + 1];
            tile[32 + at + 1] = row[x * 4 + 2];
        }
    }
    SDL_DestroySurface(s);
    t->missing = 0;
    GXInitTexObj(&t->obj, t->px, (u16)w, (u16)h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&t->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return t;
}

int portRoomThumbDraw(const char* room, float x, float y, float w, float h) {
    static const GXColor kWhite = {0xFF, 0xFF, 0xFF, 0xFF};
    Tex* t = room != NULL && room[0] != '\0' ? texOf(room) : NULL;
    if (t == NULL) {
        return 0;
    }
    GXLoadTexObj(&t->obj, GX_TEXMAP0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, kWhite);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    return 1;
}
