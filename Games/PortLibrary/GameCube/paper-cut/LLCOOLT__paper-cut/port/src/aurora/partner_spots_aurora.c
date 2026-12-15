/* Where a partner can help (port/include/port/partner_spots.h): the spots in this room, each a partner's face from
 * the battle menu (the game's own icon), faint, floating and bobbing a little over the spot as the game's icons float,
 * fading in as Mario comes near and out as he goes, and out whenever he isn't free (a scene, a message, a menu).
 * Only partners in the party now (not away). Worked out each frame; drawn on the 2D layer at the spot's place on
 * screen, as the game draws its "!" over a head. */
#include "port/partner_spots.h"
#include "port/discover.h"
#include "port/settings.h"
#include "port/view.h"
#include "driver/camdrv.h"
#include "driver/casedrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/icondrv.h"
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "icon_ids.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

int portCaseCount(void); /* src/driver/casedrv.c */

#define MAX_SPOTS 24
#define NEAR 220.0f  /* fully shown within this of Mario (x and z) */
#define FAR 420.0f   /* gone past this */
#define FAINT 0.62f  /* the face's most alpha: faint, never a solid marker */
#define SCALE 0.85f  /* the face's size: a marker, never mistaken for a small partner standing there */

/* the anchor: a thing of the room's own the spot is at */
enum { A_MOBJ, A_ITEM, A_HIT };

typedef struct HandSpot {
    const char* map;
    int partner; /* PARTY_MEMBER_* */
    int anchor;
    const char* name;
    float lift;     /* over the anchor's place */
    int doneFlag;   /* the GSWF set once it no longer matters (-1 none: the anchor going away says so) */
    int storyMax;   /* shown up to this story value (-1 always) */
} HandSpot;

/* (the rooms' scripts: each anchor's name as their evt_mobj_* / evt_item_entry / evt_*cloud_ent gives it) */
static const HandSpot kSpots[] = {
    /* Koops: switches and things only his shell reaches */
    {"hei_01", PARTY_MEMBER_KOOPS, A_MOBJ, "bg_switch", 40.0f, -1, STORY_STG1_01_THE_FLIP_BRIDGE - 1}, /* across the river */
    {"hei_00", PARTY_MEMBER_KOOPS, A_MOBJ, "sw_1", 40.0f, GSWF_HEI00_TIMER_SWITCH, -1}, /* the pair that must be hit at once */
    {"hei_00", PARTY_MEMBER_KOOPS, A_MOBJ, "sw_2", 40.0f, GSWF_HEI00_TIMER_SWITCH, -1},
    {"hei_13", PARTY_MEMBER_KOOPS, A_ITEM, "i", 34.0f, -1, -1},
    {"gon_01", PARTY_MEMBER_KOOPS, A_ITEM, "item00", 34.0f, -1, -1},
    {"gon_04", PARTY_MEMBER_KOOPS, A_MOBJ, "mobj_hashi0", 40.0f, GSWF_GON04_BRIDGE_SWITCH_A, -1}, /* the paper bridges */
    {"gon_04", PARTY_MEMBER_KOOPS, A_MOBJ, "mobj_hashi1", 40.0f, GSWF_GON04_BRIDGE_SWITCH_B, -1},
    {"gon_06", PARTY_MEMBER_KOOPS, A_MOBJ, "mobj_switch1", 40.0f, GSWF_GON06_CELL_SWITCH, -1}, /* behind the bars */
    {"win_02", PARTY_MEMBER_KOOPS, A_MOBJ, "pblk00", 48.0f, GSWF_WIN02_SHINE_SPRITE, -1},
    {"tou_01", PARTY_MEMBER_KOOPS, A_ITEM, "item_04", 34.0f, -1, -1},
    {"jin_00", PARTY_MEMBER_KOOPS, A_ITEM, "key00", 34.0f, -1, -1},
    {"eki_02", PARTY_MEMBER_KOOPS, A_ITEM, "key", 34.0f, -1, -1},
    {"dou_10", PARTY_MEMBER_KOOPS, A_MOBJ, "pblk00", 48.0f, GSWF_DOU10_SHINE_SPRITE, -1},
    {"aji_07", PARTY_MEMBER_KOOPS, A_ITEM, "haguruma", 34.0f, -1, -1}, /* the Cog on its ledge */
    /* Yoshi: over what lies past a gap only his flutter crosses */
    {"gor_02", PARTY_MEMBER_YOSHI, A_MOBJ, "pblk1", 48.0f, GSWF_GOR02_SHINE_SPRITE_1, -1},
    {"gor_02", PARTY_MEMBER_YOSHI, A_ITEM, "item_star2", 34.0f, -1, -1},
    {"tik_07", PARTY_MEMBER_YOSHI, A_MOBJ, "pblk2", 48.0f, GSWF_TIK07_SHINE_SPRITE, -1},
    {"tik_07", PARTY_MEMBER_YOSHI, A_ITEM, "item_00", 34.0f, -1, -1},
    {"tik_20", PARTY_MEMBER_YOSHI, A_ITEM, "item_01", 34.0f, -1, -1},
    {"tou_06", PARTY_MEMBER_YOSHI, A_ITEM, "item_01", 34.0f, -1, -1},
    {"tou_08", PARTY_MEMBER_YOSHI, A_ITEM, "item_01", 34.0f, -1, -1},
    {"muj_03", PARTY_MEMBER_YOSHI, A_MOBJ, "pblk01", 48.0f, GSWF_MUJ03_SHINE_SPRITE, -1},
    {"muj_04", PARTY_MEMBER_YOSHI, A_MOBJ, "pblk00", 48.0f, GSWF_MUJ04_SHINE_SPRITE, -1},
    {"dou_04", PARTY_MEMBER_YOSHI, A_MOBJ, "pblk00", 48.0f, GSWF_DOU04_SHINE_SPRITE, -1},
    {"dou_05", PARTY_MEMBER_YOSHI, A_MOBJ, "pblk1", 48.0f, GSWF_DOU05_SHINE_SPRITE, -1},
    /* Vivian: the switch only her shadow shows */
    {"las_18", PARTY_MEMBER_VIVIAN, A_MOBJ, "switch", 40.0f, GSWF_LAS18_SWITCH_PRESSED, -1},
    /* Flurrie: blow-away pieces set up by the rooms' own copies of the cloud code (evt_cloud.c's are found) */
    {"mri_00", PARTY_MEMBER_FLURRIE, A_HIT, "A_kaze", 30.0f, -1, STORY_STG2_09_FLURRIE_JOINS}, /* the Great Tree's door */
    {"las_14", PARTY_MEMBER_FLURRIE, A_HIT, "A_kura", 30.0f, GSWF_LAS14_FLURRIE_GUST_SOLVED, -1},
};

/* the battle menu's partner faces, by the party's ids (1 Goombella .. 7 Ms. Mowz): portUiPartnerIcon's */
static int faceOf(int partner) {
    static const int kFaces[8] = {-1, ICON_155, ICON_156, ICON_157, ICON_158, ICON_15F, ICON_160, ICON_161};
    return partner >= 1 && partner <= 7 ? kFaces[partner] : -1;
}

typedef struct Spot {
    Vec at;
    int icon;
    float alpha;
    Vec screen; /* where it is on screen this frame (spotProject), for the 2D draw */
    int onScreen;
} Spot;

static Spot sSpots[MAX_SPOTS];
static int sCount;
static float sShow;  /* all spots' fade: in while Mario is free in the field */
static int* sOn;

int portPartnerSpotsOn(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("partner_spots", 0, 0, 1);
    }
    return *sOn != 0;
}

/* the partner is in the party now (joined and not away) */
static int have(int partner) {
    const PouchData* pouch = pouchGetPtr();
    if (pouch == NULL || partner < 1 || partner > 7) {
        return 0;
    }
    return (pouch->partyData[partner].flags & POUCH_PARTY_FLAG_JOINED) &&
           !(pouch->partyData[partner].flags & POUCH_PARTY_FLAG_AWAY);
}

/* a hit object's middle, when it is there and on */
static int hitAt(const char* name, Vec* at) {
    HitEntry* hit = hitNameToPtr(name);
    if (hit == NULL || (hit->flags & HIT_FLAG_OFF)) {
        return 0;
    }
    hitObjGetPos(name, at);
    return 1;
}

static void add(int partner, const Vec* at, float lift) {
    Spot* s;
    int i;
    if (sCount >= MAX_SPOTS || !have(partner) || faceOf(partner) < 0) {
        return;
    }
    for (i = 0; i < sCount; i++) {
        if (fabsf(sSpots[i].at.x - at->x) < 8.0f && fabsf(sSpots[i].at.z - at->z) < 8.0f &&
            fabsf(sSpots[i].at.y - (at->y + lift)) < 8.0f) {
            return; /* (two cases on one wall: one face) */
        }
    }
    s = &sSpots[sCount++];
    s->at = (Vec){at->x, at->y + lift, at->z};
    s->icon = faceOf(partner);
    s->alpha = 0.0f;
}

static void find(void) {
    const char* names[16];
    const int story = swStoryPeek();
    Vec at;
    int i, n;
    sCount = 0;
    /* Flurrie's blow-away pieces */
    n = portCloudPieces(names, 16);
    for (i = 0; i < n; i++) {
        if (hitAt(names[i], &at)) {
            add(PARTY_MEMBER_FLURRIE, &at, 10.0f);
        }
    }
    /* Bobbery's cracks: the cases his blast sets off */
    n = portCaseCount();
    for (i = 0; i < n; i++) {
        CaseEntry* c = caseIdToPtr(i);
        if (c != NULL && c->conditionId == CASE_COND_BOBBERY && hitAt(c->hitObjName, &at)) {
            add(PARTY_MEMBER_BOBBERY, &at, 10.0f);
        }
    }
    /* the hand list */
    for (i = 0; i < (int)(sizeof(kSpots) / sizeof(kSpots[0])); i++) {
        const HandSpot* h = &kSpots[i];
        if (strcmp(h->map, gp->currentMapName) != 0 || (h->doneFlag >= 0 && swGet(h->doneFlag)) ||
            (h->storyMax >= 0 && story > h->storyMax)) {
            continue;
        }
        if (h->anchor == A_MOBJ) {
            MapObjectEntry* m = mobjNameToPtrNoAssert(h->name);
            if (m != NULL) {
                add(h->partner, &m->position, h->lift);
            }
        } else if (h->anchor == A_ITEM) {
            ItemEntry* it = itemNameToPtr((char*)h->name);
            if (it != NULL && (it->flags & ITEM_FLAG_USED)) {
                add(h->partner, &it->position, h->lift);
            }
        } else if (hitAt(h->name, &at)) {
            add(h->partner, &at, h->lift);
        }
    }
}

/* in front of the room's camera */
static int inView(const Vec* at) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    return cam->view[2][0] * at->x + cam->view[2][1] * at->y + cam->view[2][2] * at->z + cam->view[2][3] < -1.0f;
}

/* the spot's place on screen, worked out in the room's camera (its viewport: getScreenPoint reads GX's) */
static void spotProject(CameraId camId, void* param) {
    Spot* s = &sSpots[(int)(intptr_t)param];
    Vec at = s->at;
    (void)camId;
    s->onScreen = inView(&at);
    if (!s->onScreen) {
        return;
    }
    /* (a slow bob, each spot its own phase: alive, never busy) */
    at.y += 20.0f + 3.0f * sinf((float)gp->retraceCount * 0.05f + at.x * 0.01f);
    getScreenPoint(&at, &s->screen);
    if (portViewMirrored()) {
        s->screen.x = -s->screen.x;
    }
    s->screen.z = 0.0f;
}

/* (the game's icon drawn on the 2D layer at the spot's place on screen, as the game's own "!" over a head: never cut
   into by the switch or wall it floats over) */
static void spotDisp(CameraId camId, void* param) {
    Spot* s = &sSpots[(int)(intptr_t)param];
    const float a = s->alpha * sShow * FAINT;
    (void)camId;
    if (a <= 0.01f || !s->onScreen) {
        return;
    }
    iconDispGxAlpha(&s->screen, ICON_DISP_2D, (u16)s->icon, (u8)(a * 255.0f), SCALE);
    s->onScreen = 0;
}

void portPartnerSpotsFrame(void) {
    static char sRoom[16];
    static int sTold; /* (the log: once a room) */
    MarioWork* mario;
    int i, isFree;
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle || seqCheckSeq() || pouchGetPtr() == NULL) {
        sShow = 0.0f;
        return;
    }
    if (strcmp(sRoom, gp->currentMapName) != 0) {
        snprintf(sRoom, sizeof(sRoom), "%s", gp->currentMapName);
        for (i = 0; i < sCount; i++) {
            sSpots[i].alpha = 0.0f;
        }
        sShow = 0.0f;
        sTold = 0;
    }
    {
        /* (each frame: a switch pressed, an item taken or a wall blown away goes at once; kept fades by place) */
        Spot old[MAX_SPOTS];
        const int had = sCount;
        memcpy(old, sSpots, sizeof(old));
        find();
        for (i = 0; i < sCount; i++) {
            int k;
            for (k = 0; k < had; k++) {
                if (old[k].icon == sSpots[i].icon && fabsf(old[k].at.x - sSpots[i].at.x) < 1.0f &&
                    fabsf(old[k].at.z - sSpots[i].at.z) < 1.0f) {
                    sSpots[i].alpha = old[k].alpha;
                }
            }
        }
    }
    if (sCount == 0) {
        return;
    }
    if (!portPartnerSpotsOn()) {
        portDiscoverReady("partner_spots"); /* (a spot here: the notice says it can be shown) */
        return;
    }
    mario = marioGetPtr();
    isFree = marioChkKey() && marioStGetSystemLevel() == 0;
    sShow += isFree ? 0.06f : -0.12f;
    sShow = sShow < 0.0f ? 0.0f : sShow > 1.0f ? 1.0f : sShow;
    for (i = 0; i < sCount; i++) {
        Spot* s = &sSpots[i];
        const float dx = s->at.x - mario->position.x, dz = s->at.z - mario->position.z;
        const float d = sqrtf(dx * dx + dz * dz);
        const float want = d <= NEAR ? 1.0f : d >= FAR ? 0.0f : 1.0f - (d - NEAR) / (FAR - NEAR);
        s->alpha += (want - s->alpha) * 0.12f;
        if (s->alpha * sShow > 0.01f) {
            dispEntry(CAMERA_3D, dispCalcZ(&s->at), 2, spotProject, (void*)(intptr_t)i);
            dispEntry(CAMERA_2D, 0.0f, 2, spotDisp, (void*)(intptr_t)i);
        }
    }
    if (!sTold) {
        sTold = 1;
        printf("[partner-spots] %d spot(s) in %s\n", sCount, gp->currentMapName);
        for (i = 0; i < sCount; i++) {
            printf("[partner-spots] spot %d at %.0f %.0f %.0f (icon %d)\n", i, sSpots[i].at.x, sSpots[i].at.y,
                   sSpots[i].at.z, sSpots[i].icon);
        }
        fflush(stdout);
    }
}
