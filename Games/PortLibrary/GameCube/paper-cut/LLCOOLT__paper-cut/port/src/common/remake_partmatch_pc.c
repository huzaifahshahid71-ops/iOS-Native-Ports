/* Remake maps: the part matcher's questions about the GameCube room (port/remake_partmatch.h). GameCube state only:
 * the room's map animations, its collision and its placed objects; the answers go to remake_3d_partmatch.inc. */
#include "port/remake_partmatch.h"

#include <string.h>

#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/mapdrv.h"
#include "driver/mobjdrv.h"

MapObjectWork* portMobjGetWork(void); /* (mobjdrv.c) */
ItemWork* portItemGetWork(void);      /* (itemdrv.c) */

/* does map animation list `jl` name joint `nm` */
static int animListNames(const MapAnimList* jl, const char* nm) {
    int k;
    for (k = 0; jl != NULL && k < jl->count; k++) {
        const char* n = (const char*)jl->items[k]->name;
        if (n != NULL && strcmp(n, nm) == 0) {
            return 1;
        }
    }
    return 0;
}

int portRemakePartAnimated(const char* name) {
    MapWork* wp = mapGetWork();
    MapObject* obj = name != NULL ? mapGetMapObj(name) : NULL;
    const MapFileJoint* j;
    int e;
    int a;
    if (wp == NULL || obj == NULL) {
        return 0;
    }
    for (j = obj->joints; j != NULL; j = j->parent) {
        if (j->name == NULL) {
            continue;
        }
        for (e = 0; e < wp->entries[0].count; e++) {
            MapEntry* entry = &wp->entries[e];
            MapEntryAnimData* ad = (MapEntryAnimData*)entry->animData;
            for (a = 0; ad != NULL && a < entry->numAnims; a++, ad++) {
                if (ad->anim != NULL && animListNames(ad->anim->jointAnims, j->name)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int portRemakePartWalkable(const char* name, const float* lo, const float* hi) {
    static const float kAt[5][2] = {{0.5f, 0.5f}, {0.2f, 0.2f}, {0.8f, 0.2f}, {0.2f, 0.8f}, {0.8f, 0.8f}};
    int i;
    if (name != NULL && hitNameToPtr(name) != NULL) {
        return 2;
    }
    for (i = 0; i < 5; i++) {
        f32 hx, hy, hz, nx, ny, nz;
        const f32 x = lo[0] + kAt[i][0] * (hi[0] - lo[0]);
        const f32 z = lo[2] + kAt[i][1] * (hi[2] - lo[2]);
        f32 dist = hi[1] - lo[1] + 4.0f;
        if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, hi[1] + 2.0f, z, 0.0f, -1.0f, 0.0f) != NULL &&
            ny > 0.5f && hy >= lo[1] - 2.0f && hy <= hi[1] + 2.0f) {
            return 1;
        }
    }
    return 0;
}

int portRemakeSupportObject(int i, const char** name, float* base) {
    MapObjectWork* mw = portMobjGetWork();
    ItemWork* iw = portItemGetWork();
    int k;
    for (k = 0; mw != NULL && k < mw->count; k++) {
        const MapObjectEntry* m = &mw->entries[k];
        if (!(m->flags & MOBJ_FLAG_USED)) {
            continue;
        }
        if (i-- == 0) {
            *name = m->name;
            base[0] = m->position.x;
            base[1] = m->position.y;
            base[2] = m->position.z;
            return 1;
        }
    }
    for (k = 0; iw != NULL && k < iw->count; k++) {
        const ItemEntry* it = &iw->entries[k];
        if (!(it->flags & ITEM_FLAG_USED)) {
            continue;
        }
        if (i-- == 0) {
            *name = it->name;
            base[0] = it->position.x;
            base[1] = it->position.y;
            base[2] = it->position.z;
            return 1;
        }
    }
    return 0;
}
