/* High refresh rates, step 3 (docs/FRAME_INTERPOLATION.md): everything else
 * that moves, for interp_aurora.c's in-between frames. Regions of memory are
 * kept at each game frame and blended between the two frames, as the
 * cameras and the actors' positions are. Only words the game declares f32 are
 * blended (and the windows' alpha, an int fade):
 * - the effects' own data: their particles (smoke, sparkles, stars, the
 *   weather, the battle's dust), by each effect's layout: the f32 words of its
 *   structs, a table at the end of each effect file written from them by
 *   tools/port/gen_eff_layouts.py (port/include/port/eff_layout.h). A packed
 *   colour, a flag or an id is drawn as the game frame has it, and an effect
 *   with no table isn't blended;
 * - the items (position, scale) and the map objects: blocks, switches,
 *   moving platforms (position, scale, rotation);
 * - the battle's units and each of their parts (position, offsets,
 *   rotations, scales);
 * - the HUD's slide in and out (statuswindow.c), and the windows' fades,
 *   zooms and turns (winmgr.c);
 * - Mario's, the partners' and the field NPCs' turn, spin, tilt, scale and draw offsets (their positions are
 *   interp_aurora.c's): Mario's spin down a pipe, the Spin Jump, a partner's hover, an NPC's turn moved on the
 *   game's frames only, in steps of 2 and 3 frames shown at 144 Hz;
 * - the screen fades' progress, spot and turn (fadedrv.c: to and from black, the iris, the spot): a room's
 *   fade out and in stepped the same way;
 * - the message windows' fade in and out (windowdrv.c, msgdrv.c: a speech bubble's pop, from its alpha).
 * A value that changed by more than 150 in one frame (a jump, an angle
 * wrapping from 359 to 0) is drawn as it is now. Each region is blended only
 * while it is still the same thing (its identity bytes as they were: the
 * slot still in use, the same effect in it), and every region is put back
 * after the in-between frame, with whatever its draw wrote: the logic only
 * ever sees its own frames.
 *
 * $TTYD_INTERP_CHECK=1 checks every in-between frame: each effect's bytes
 * outside its f32 words (its colours, flags, ids) must be as one of the two
 * game frames has them, and each blended f32 must be a float in both
 * ([interp-check] FAIL); it also names the words the old guess (any word that
 * reads as a float) would have blended ([interp-check] guess). */
#include <dolphin/os.h>
#include <dolphin/os/OSAlloc.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/effdrv.h"
#include "driver/fadedrv.h"
#include "driver/npcdrv.h"
#include "driver/windowdrv.h"
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "manager/winmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "party.h"
#include <stdio.h>
#include "statuswindow.h"
#include "port/eff_layout.h"

#undef bool

enum { REGION_FLOATS, REGION_INTS, REGION_EFFECT, REGION_SHORT };

typedef struct {
    u8* p;
    u32 size, at;          /* at: its frame-n bytes in sPrev */
    u8 kind;
    u8 identLen;
    u8 blended;
    const void* identAddr; /* still the same thing: these bytes as they were */
    u8 ident[16];
    const PortEffLayout* layout; /* REGION_EFFECT: its f32 words, in size / layout->elemSize elements */
    const char* name;            /* REGION_EFFECT: the effect's type, for the check's messages */
} Region;

#define REGION_MAX 1024
#define REGION_BYTES (2u << 20)
#define REGION_EFFECT_MAX 0x8000u /* an effect's data blended up to this size */
#define REGION_JUMP 150.0f        /* a value changing more in one frame: drawn as it is */

static Region sRegions[REGION_MAX];
static int sCount;
static u8* sPrev; /* frame n's bytes */
static u8* sLive; /* frame n+1's, kept while an in-between frame is drawn */
static u32 sUsed;

size_t portHeapOverflowSize(const void* p); /* heap_overflow_pc.c */
EffectWork* portEffWork(void);              /* effdrv.c */
ItemWork* portItemWork(void);               /* itemdrv.c */
MapObjectWork* portMobjWork(void);          /* mobjdrv.c */
StatusWindowWork* portStatusWinWork(void);  /* statuswindow.c */
WinMgrWork* portWinMgrWork(void);           /* winmgr.c */
FadeWork* portFadeWork(void);               /* fadedrv.c */
extern WindowEntry* WinObjects;             /* windowdrv.c */
int portInterp144Fix(void);                 /* interp_aurora.c */

static Region* add(void* p, u32 size, int kind, const void* identAddr, u32 identLen) {
    Region* r;
    if (p == NULL || size == 0 || sCount == REGION_MAX || sUsed + size > REGION_BYTES || identLen > 16) {
        return NULL;
    }
    r = &sRegions[sCount++];
    r->p = (u8*)p;
    r->size = size;
    r->at = sUsed;
    r->kind = (u8)kind;
    r->blended = 0;
    r->layout = NULL;
    r->name = NULL;
    r->identAddr = identAddr;
    r->identLen = (u8)identLen;
    if (identLen > 0) {
        memcpy(r->ident, identAddr, identLen);
    }
    memcpy(sPrev + sUsed, p, size);
    sUsed += (size + 7) & ~7u;
    return r;
}

/* the size of a block from the game's heaps (an effect's data), 0 if unknown */
static u32 heapBlockSize(void* p) {
    size_t n = portHeapOverflowSize(p);
    if (n == 0) {
        n = OSReferentSize(p);
    }
    return (u32)n;
}

void portInterpRegionsSnapshot(void) {
    EffectWork* eff = portEffWork();
    ItemWork* items = portItemWork();
    MapObjectWork* mobjs = portMobjWork();
    StatusWindowWork* status = portStatusWinWork();
    WinMgrWork* windows = portWinMgrWork();
    s32 i;
    if (sPrev == NULL) {
        sPrev = malloc(REGION_BYTES);
        sLive = malloc(REGION_BYTES);
    }
    sCount = 0;
    sUsed = 0;
    if (sPrev == NULL || sLive == NULL || gp == NULL) {
        return;
    }
    if (eff != NULL && eff->entries != NULL) {
        for (i = 0; i < eff->count; i++) {
            EffectEntry* e = &eff->entries[i];
            const PortEffLayout* layout;
            Region* r;
            u32 block, elems;
            if (!(e->flags & EFFECT_FLAG_IN_USE) || e->userdata == NULL) {
                continue;
            }
            layout = portEffLayoutFind(e->callback);
            if (layout == NULL || layout->elemSize == 0) {
                continue; /* no layout: drawn as the game frame has it */
            }
            block = heapBlockSize(e->userdata);
            if (block > REGION_EFFECT_MAX) {
                block = REGION_EFFECT_MAX;
            }
            elems = block / layout->elemSize; /* never past the block */
            if (layout->elems == PORT_EFF_ELEMS_ONE && elems > 1) {
                elems = 1;
            } else if (layout->elems == PORT_EFF_ELEMS_COUNT && (u32)e->count < elems) {
                elems = e->count > 0 ? (u32)e->count : 0;
            }
            if (elems == 0) {
                continue;
            }
            /* identity: the data and the effect's callback (the effect's kind) */
            r = add(e->userdata, elems * layout->elemSize, REGION_EFFECT, &e->userdata,
                    (u32)((u8*)(&e->callback + 1) - (u8*)&e->userdata));
            if (r != NULL) {
                r->layout = layout;
                r->name = e->type;
            }
        }
    }
    if (items != NULL && items->entries != NULL) {
        for (i = 0; i < items->count; i++) {
            ItemEntry* it = &items->entries[i];
            if (it->flags & 1) {
                add(&it->position, sizeof(Vec) + sizeof(f32), REGION_FLOATS, &it->flags,
                    (u32)((u8*)(&it->itemId + 1) - (u8*)&it->flags));
            }
        }
    }
    if (mobjs != NULL && mobjs->entries != NULL) {
        for (i = 0; i < mobjs->count; i++) {
            MapObjectEntry* m = &mobjs->entries[i];
            if (m->flags & 1) {
                add(&m->position, 3 * sizeof(Vec), REGION_FLOATS, &m->flags, sizeof(m->flags));
            }
        }
    }
    if (gp->inBattle && _battleWorkPointer != NULL) {
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            BattleUnit** slot = &_battleWorkPointer->units[i];
            BattleUnitPart* part;
            if (*slot == NULL) {
                continue;
            }
            add(&(*slot)->position, (u32)((u8*)(&(*slot)->baseScale + 1) - (u8*)&(*slot)->position), REGION_FLOATS,
                slot, sizeof(*slot));
            for (part = (*slot)->parts; part != NULL; part = part->nextPart) {
                add(&part->position, (u32)((u8*)(&part->baseScale + 1) - (u8*)&part->position), REGION_FLOATS,
                    slot, sizeof(*slot));
            }
        }
    }
    if (status != NULL) {
        add(&status->x, 2 * sizeof(f32), REGION_FLOATS, NULL, 0);
    }
    if (windows != NULL && windows->entries != NULL) {
        for (i = 0; i < windows->numEntries; i++) {
            WinMgrEntry* w = &windows->entries[i];
            if (w->flags & WINMGR_ENTRY_IN_USE) {
                add(&w->alpha, sizeof(s32), REGION_INTS, &w->flags, 2 * sizeof(s32));
                add(&w->scale, 2 * sizeof(f32), REGION_FLOATS, &w->flags, 2 * sizeof(s32));
            }
        }
    }
    if (!portInterp144Fix()) {
        return; /* ($TTYD_INTERP_144_FIX=0: as 0.6.0) */
    }
    if (!gp->inBattle) {
        MarioWork* mp = marioGetPtr();
        NpcWork* npcs = npcGetWorkPtr();
        s32 slot;
        if (mp != NULL) {
            /* dispOfs, dispOfs2, rotOfs, rot, scale (the fields from dispOfs to scale's end) and the facing */
            add(&mp->dispOfs, (u32)((u8*)(&mp->scale + 1) - (u8*)&mp->dispOfs), REGION_FLOATS, NULL, 0);
            add(&mp->displayDirection, sizeof(f32), REGION_FLOATS, NULL, 0);
        }
        for (slot = 0; slot < 2; slot++) {
            const s32 id = slot == 0 ? marioGetPartyId() : marioGetExtraPartyId();
            PartyEntry* p = id >= 0 ? partyGetPtr(id) : NULL;
            if (p != NULL) {
                /* rot, scale, dispOfs, rotOfs; the facing (identity: the entry's place, which is the partner's) */
                add(&p->rot, (u32)((u8*)(&p->rotOfs + 1) - (u8*)&p->rot), REGION_FLOATS, NULL, 0);
                add(&p->displayDirection, sizeof(f32), REGION_FLOATS, NULL, 0);
            }
        }
        if (npcs != NULL && npcs->entries != NULL) {
            for (i = 0; i < npcs->total && i < 128; i++) {
                NpcEntry* e = &npcs->entries[i];
                if (e->flags & 1) {
                    /* scale, rotation, its pivot; the facing (identity: the NPC's name) */
                    add(&e->scale, (u32)((u8*)(&e->rotationOffset + 1) - (u8*)&e->scale), REGION_FLOATS,
                        e->description, 16);
                    add(&e->direction, sizeof(f32), REGION_FLOATS, e->description, 16);
                }
            }
        }
    }
    if (WinObjects != NULL) {
        for (i = 0; i < PORT_WINDOW_SLOTS; i++) {
            WindowEntry* w = &WinObjects[i];
            if (w->flags & WINDOW_FLAG_USED) {
                /* alpha, an s16 (identity: the window owner's data, the message) */
                add(&w->alpha, sizeof(s16), REGION_SHORT, &w->userdata, sizeof(w->userdata));
            }
        }
    }
    {
        FadeWork* fades = portFadeWork();
        if (fades != NULL) {
            for (i = 0; i < 5; i++) {
                FadeEntry* f = &fades->entries[i];
                if (f->flags & FADE_ENTRY_ACTIVE) {
                    /* fadeSpotX/Y, progress, rotation; scale (identity: the entry's flags and type) */
                    add(&f->fadeSpotX, (u32)((u8*)(&f->rotation + 1) - (u8*)&f->fadeSpotX), REGION_FLOATS, &f->flags,
                        (u32)((u8*)(&f->type + 1) - (u8*)&f->flags));
                    add(&f->scale, sizeof(f32), REGION_FLOATS, &f->flags, (u32)((u8*)(&f->type + 1) - (u8*)&f->flags));
                }
            }
        }
    }
}

/* the regions can't be trusted (a save state, a map change) */
void portInterpRegionsForget(void) {
    sCount = 0;
    sUsed = 0;
}

/* an ordinary float: zero, or about 2^-31 to 2^31 in size (no NaN, no tiny or huge value) */
static int plainFloat(u32 bits) {
    const u32 exp = (bits >> 23) & 0xFF;
    return (bits & 0x7FFFFFFF) == 0 || (exp >= 0x60 && exp <= 0x9E);
}

static void blendFloat(u8* live, const u8* prev, f32 t) {
    u32 a, b;
    f32 fa, fb, v;
    memcpy(&a, prev, 4);
    memcpy(&b, live, 4);
    if (a == b || !plainFloat(a) || !plainFloat(b)) {
        return;
    }
    memcpy(&fa, &a, 4);
    memcpy(&fb, &b, 4);
    if (fa - fb <= REGION_JUMP && fb - fa <= REGION_JUMP) {
        v = fa + (fb - fa) * t;
        memcpy(live, &v, 4);
    }
}

/* calls fn(offset) for each f32 word of an effect region */
#define FOR_EACH_F32(r, off, body)                                                                              \
    do {                                                                                                        \
        const PortEffRun* run_;                                                                                 \
        u32 e_, k_, w_;                                                                                         \
        for (e_ = 0; e_ + (r)->layout->elemSize <= (r)->size; e_ += (r)->layout->elemSize) {                    \
            for (run_ = (r)->layout->runs; run_->words != 0; run_++) {                                          \
                for (k_ = 0; k_ < run_->reps; k_++) {                                                           \
                    for (w_ = 0; w_ < run_->words; w_++) {                                                      \
                        const u32 off = e_ + run_->offset + k_ * run_->stride + w_ * 4;                         \
                        if (off + 4 <= (r)->size) {                                                             \
                            body;                                                                               \
                        }                                                                                       \
                    }                                                                                           \
                }                                                                                               \
            }                                                                                                   \
        }                                                                                                       \
    } while (0)

/* $TTYD_INTERP_CHECK: each effect region as an in-between frame draws it (see the top) */
static int sCheck = -1;
static u32 sCheckFrames, sCheckRegions, sCheckWords, sCheckFails;
static u8 sMask[REGION_EFFECT_MAX / 4];

static int sayOnce(const char* kind, const char* name, u32 off) {
    static struct {
        const char* kind;
        const char* name;
        u32 off;
    } said[256];
    static int n;
    int i;
    for (i = 0; i < n; i++) {
        if (said[i].kind == kind && said[i].name == name && said[i].off == off) {
            return 0;
        }
    }
    if (n < 256) {
        said[n].kind = kind;
        said[n].name = name;
        said[n].off = off;
        n++;
    }
    return 1;
}

static void checkEffect(const Region* r, const u8* prev) {
    const u8* live = sLive + r->at;
    const char* name = r->name != NULL ? r->name : "?";
    u32 i;
    memset(sMask, 0, (r->size + 3) / 4);
    FOR_EACH_F32(r, off, sMask[off / 4] = 1);
    sCheckRegions++;
    for (i = 0; i + 4 <= r->size; i += 4) {
        u32 a, b, d, j;
        memcpy(&a, prev + i, 4);
        memcpy(&b, live + i, 4);
        memcpy(&d, r->p + i, 4);
        if (sMask[i / 4]) {
            sCheckWords++;
            if (a != b && (!plainFloat(a) || !plainFloat(b)) && sayOnce("odd", name, i % r->layout->elemSize)) {
                printf("[interp-check] odd f32 in %s +0x%x: 0x%08x -> 0x%08x (left as it is)\n", name,
                       (unsigned)(i % r->layout->elemSize), (unsigned)a, (unsigned)b);
            }
            continue;
        }
        for (j = 0; j < 4; j++) {
            const u8 x = r->p[i + j];
            if (x != prev[i + j] && x != live[i + j]) {
                sCheckFails++;
                if (sayOnce("fail", name, i % r->layout->elemSize)) {
                    printf("[interp-check] FAIL %s +0x%x: drawn 0x%08x, the game frames 0x%08x and 0x%08x\n", name,
                           (unsigned)(i % r->layout->elemSize), (unsigned)d, (unsigned)a, (unsigned)b);
                }
                break;
            }
        }
        /* what the old guess (any word that reads as a float in both frames) would have blended here */
        if (a != b && plainFloat(a) && plainFloat(b) && sayOnce("guess", name, i % r->layout->elemSize)) {
            f32 fa, fb;
            memcpy(&fa, &a, 4);
            memcpy(&fb, &b, 4);
            if (fa - fb <= REGION_JUMP && fb - fa <= REGION_JUMP) {
                printf("[interp-check] guess would blend %s +0x%x (not an f32): 0x%08x -> 0x%08x\n", name,
                       (unsigned)(i % r->layout->elemSize), (unsigned)a, (unsigned)b);
            }
        }
    }
}

void portInterpRegionsBlend(f32 t) {
    int k;
    if (sCheck < 0) {
        const char* v = getenv("TTYD_INTERP_CHECK");
        sCheck = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    for (k = 0; k < sCount; k++) {
        Region* r = &sRegions[k];
        const u8* prev = sPrev + r->at;
        u32 i;
        r->blended = 0;
        if (r->identLen > 0 && memcmp(r->identAddr, r->ident, r->identLen) != 0) {
            continue; /* gone, or something else in its place */
        }
        r->blended = 1;
        memcpy(sLive + r->at, r->p, r->size);
        if (r->kind == REGION_EFFECT) {
            FOR_EACH_F32(r, off, blendFloat(r->p + off, prev + off, t));
            if (sCheck) {
                checkEffect(r, prev);
            }
            continue;
        }
        if (r->kind == REGION_SHORT) {
            s16 x, y;
            memcpy(&x, prev, 2);
            memcpy(&y, r->p, 2);
            if (x != y && x - y <= 255 && y - x <= 255) {
                const s16 v = (s16)(x + (s32)((f32)(y - x) * t + (y > x ? 0.5f : -0.5f)));
                memcpy(r->p, &v, 2);
            }
            continue;
        }
        for (i = 0; i + 4 <= r->size; i += 4) {
            if (r->kind == REGION_INTS) {
                s32 x, y;
                memcpy(&x, prev + i, 4);
                memcpy(&y, r->p + i, 4);
                if (x != y && x - y <= 255 && y - x <= 255) {
                    const s32 v = x + (s32)((f32)(y - x) * t + (y > x ? 0.5f : -0.5f));
                    memcpy(r->p + i, &v, 4);
                }
            } else {
                blendFloat(r->p + i, prev + i, t); /* REGION_FLOATS: declared f32s */
            }
        }
    }
    if (sCheck && ++sCheckFrames % 600 == 0) {
        printf("[interp-check] %u in-between frames: %u effect regions, %u f32 words, %u fails\n",
               (unsigned)sCheckFrames, (unsigned)sCheckRegions, (unsigned)sCheckWords, (unsigned)sCheckFails);
        fflush(stdout);
    }
}

void portInterpRegionsRestore(void) {
    int k;
    for (k = 0; k < sCount; k++) {
        if (sRegions[k].blended) {
            memcpy(sRegions[k].p, sLive + sRegions[k].at, sRegions[k].size);
            sRegions[k].blended = 0;
        }
    }
}
