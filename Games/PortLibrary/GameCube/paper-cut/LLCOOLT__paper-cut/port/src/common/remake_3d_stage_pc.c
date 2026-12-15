/* Remake maps, battle stages: the game's side (the C++ half is port/settings/hd/remake_3d_stage.inc). The battle
 * says which stage it is and when it ends; each frame the GameCube stage objects the remake's pieces move with are
 * read from their map objects. */
#include "port/remake_3d.h"
#include "port/remake_3d_stage_pc.h"
#include "../../settings/hd/remake_3d_stage.h"

#include <stdio.h>
#include <string.h>

#include "battle/battle.h"
#include "battle/battle_stage.h"
#include "driver/mapdrv.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

/* the stage's objects as "<stage map>:<name>,<name>,...", the key remake_3d_stages.inc pairs stages by */
static char sSig[1024];

void portRemakeStageBegin(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleStageData* stage;
    char area[8];
    size_t n;
    u32 i;
    /* (chosen: the stage is set up while the live remake toggle holds the GameCube look too) */
    if (!portRemakeMapsChosen() || wp == NULL || wp->fbatInfo == NULL || wp->fbatInfo->setup == NULL) {
        return;
    }
    stage = wp->fbatInfo->setup->stageData;
    if (stage == NULL) {
        return;
    }
    snprintf(sSig, sizeof(sSig), "%s:", stage->specificStageDataDir != NULL ? stage->specificStageDataDir : "");
    for (i = 0; stage->objects != NULL && i < stage->numObjects; i++) {
        n = strlen(sSig);
        snprintf(sSig + n, sizeof(sSig) - n, "%s%s", i > 0 ? "," : "",
                 stage->objects[i].name != NULL ? stage->objects[i].name : "");
    }
    /* the field's area (its map's first three letters: "hei_00" -> "hei"), which picks between stages two areas
       share */
    memset(area, 0, sizeof(area));
    strncpy(area, gp->currentMapName, 3);
    portRemake3dStageSet(area, sSig, pouchGetPtr()->rank);
}

void portRemakeStageEnter(void) {
    portRemake3dStageSet("", "", 0);
}

void portRemakeStageEnd(void) {
    portRemake3dStageSet(NULL, NULL, 0);
}

void portRemakeStageAnchorsUpdate(void) {
    const int n = portRemake3dStageAnchors();
    int i;
    for (i = 0; i < n; i++) {
        MapObject* obj = mapGetMapObj(portRemake3dStageAnchorName(i));
        int shown, alpha = 0xFF;
        if (obj == NULL) {
            portRemake3dStageAnchor(i, NULL, 0, 0);
            continue;
        }
        shown = !(obj->flags & (MAPOBJ_FLAG_HIDE | MAPOBJ_FLAG_DISABLE));
        if (obj->flags & MAPOBJ_FLAG_COLOR_ALPHA) {
            alpha = obj->color.a;
        }
        portRemake3dStageAnchor(i, obj->modelWorldMtx, shown, alpha);
    }
}

/* the level-up's spotlight (room_lamps.cpp): shown while the battle's first spotlight cone is (flags 1 and
 * 2: battle_seq_end.c _lvup_spot_on, which keeps it on Mario), Mario's place, the cone's alpha (0..1) */
int portRemakePlayerPos(float out[3]) {
    MarioWork* mp = marioGetPtr();
    if (mp == NULL || out == NULL) {
        return 0;
    }
    out[0] = mp->position.x;
    out[1] = mp->position.y;
    out[2] = mp->position.z;
    return 1;
}

int portRemakeLvUpSpot(float mario[3], float* alpha) {
    BattleWork* wp = _battleWorkPointer;
    BattleSpotWork* spot;
    BattleUnit* m;
    if (wp == NULL || mario == NULL || alpha == NULL) {
        return 0;
    }
    spot = BatSpotGetPtr();
    if (spot == NULL || spot->entries == NULL || spot->count < 1 || (spot->entries[0].flags & 3) != 3) {
        return 0;
    }
    m = BattleGetMarioPtr(wp);
    if (m == NULL) {
        return 0;
    }
    mario[0] = m->position.x;
    mario[1] = m->position.y;
    mario[2] = m->position.z;
    *alpha = (float)spot->entries[0].color.a / 255.0f;
    return 1;
}
