/* Exploring the world (port/include/port/explore_aids.h): the game side of the seven helpers. What is worked out
 * here each game frame (the landing mark, the partner aids, the corner map's room) is drawn by
 * port/src/aurora/explore_aids_aurora.c and port/settings/features/explore_aids.cpp; the signposts are posted to the
 * UI kit from here (drawn in the game's windows next frame). Every build; the headless one only logs. Plain C. */
#include "port/host_jobs.h"
#include "port/explore_aids.h"
#include "port/area_maps.h"
#include "port/discover.h"
#include "port/gameplus.h"
#include "port/field_remake.h"
#include "port/place_names.h"
#include "port/pm64.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/view.h"
#include "driver/camdrv.h"
#include "driver/hitdrv.h"
#include "driver/mapdrv.h"
#include "driver/mobjdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_bero.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_cloud.h"
#include "party/party_yoshi.h"
#include "system.h"
#include "win/win_main.h"
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MapObjectWork* portMobjGetWork(void); /* src/driver/mobjdrv.c */
extern char portBeroInfoMap[0x10];    /* src/event/evt_bero.c: the room BeroINFOARR was filled for */

/* --- the switches ------------------------------------------------------------------------------------------------- */

static int *sLanding, *sCorner, *sSigns, *sAids, *sBeaten, *sQuick, *sQuickPart[4], *sWheel;

static void declare(void) {
    if (sLanding != NULL) {
        return;
    }
    sLanding = portSettingsDeclare("landing_marker", 1, 0, 1);
    sCorner = portSettingsDeclare("corner_map", 0, 0, 2);
    sSigns = portSettingsDeclare("signposts", 1, 0, 1);
    sAids = portSettingsDeclare("partner_aids", 1, 0, 1);
    sBeaten = portSettingsDeclare("stay_beaten", 0, 0, 1);
    sQuick = portSettingsDeclare("quick_moments", 0, 0, 1);
    sQuickPart[0] = portSettingsDeclare("quick_itemget", 1, 0, 1);
    sQuickPart[1] = portSettingsDeclare("quick_chest", 1, 0, 1);
    sQuickPart[2] = portSettingsDeclare("quick_saveblock", 1, 0, 1);
    sQuickPart[3] = portSettingsDeclare("quick_pipe", 1, 0, 1);
    sWheel = portSettingsDeclare("wheel_abilities", 1, 0, 1);
}

int portLandingMarkerOn(void) {
    declare();
    return *sLanding != 0;
}

int portCornerMapCorner(void) {
    declare();
    return *sCorner;
}

int portSignpostsOn(void) {
    declare();
    return *sSigns != 0;
}

int portPartnerAidsOn(void) {
    declare();
    return *sAids != 0;
}

int portStayBeatenOn(void) {
    declare();
    return *sBeaten != 0;
}

int portWheelAbilitiesOn(void) {
    declare();
    return *sWheel != 0;
}

int portQuickMomentOn(int moment) {
    declare();
    return *sQuick != 0 && moment >= 0 && moment < 4 && *sQuickPart[moment] != 0;
}

/* the field, Mario's own (not a battle, a menu, the title) */
static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && marioGetPtr() != NULL;
}

/* the field and Mario free to move (no scene, menu or message) */
static int fieldCalm(void) {
    return inField() && marioKeyOffChk() == 0 && marioCtrlOffChk() == 0 && !winCheck() && !portSpeechWindowUp();
}

/* --- Landing marker ----------------------------------------------------------------------------------------------- */

#define LAND_FADE_FROM 14.0f /* over the floor: under this the game's own shadow says it */
#define LAND_FADE_SPAN 26.0f /* and full this much higher */

static PortLandingMark sLand;

const PortLandingMark* portLandingMark(void) {
    return &sLand;
}

static void landingFrame(void) {
    static int sWasShown;
    static float sPeak;
    const MarioWork* mp = marioGetPtr();
    float dy;
    int air;
    sLand.shown = 0;
    if (!*sLanding || !inField() || mp == NULL || (mp->flags & MARIO_FLAG_BG_MODE)) {
        sWasShown = 0;
        return;
    }
    air = (mp->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING)) != 0 || mp->airTimer != 0 ||
          mp->currMotionId == MARIO_MOTION_PLANE || yoshiGetStatus() == 2;
    dy = mp->position.y - mp->groundY;
    if (!air || mp->groundY <= -2999.0f || dy < LAND_FADE_FROM || dy > 1000.0f || mp->hitobjStandOn != NULL) {
        if (sWasShown) {
            printf("[explore] landing marker: down from %.0f over the floor\n", sPeak);
            fflush(stdout);
        }
        sWasShown = 0;
        return;
    }
    sLand.shown = 1;
    sLand.x = mp->position.x;
    sLand.y = mp->groundY;
    sLand.z = mp->position.z;
    sLand.height = dy;
    sLand.alpha = (dy - LAND_FADE_FROM) / LAND_FADE_SPAN;
    sLand.alpha = sLand.alpha < 0.0f ? 0.0f : sLand.alpha > 1.0f ? 1.0f : sLand.alpha;
    if (!sWasShown) {
        sPeak = 0.0f;
        printf("[explore] landing marker: shown under Mario (%s)\n",
               mp->currMotionId == MARIO_MOTION_PLANE ? "plane" : yoshiGetStatus() == 2 ? "flutter" : "jump");
        fflush(stdout);
        portDiscoverReady("landing_marker");
    }
    sPeak = dy > sPeak ? dy : sPeak;
    sWasShown = 1;
}

/* --- Koops's shell path ------------------------------------------------------------------------------------------ */

#define SHELL_NO_FLOOR (-30000.0f)
#define SHELL_TRACE 48

/* the floor straight down from (x, y, z) within reach (strict: not one the shell's own floor check skips, its
   attribute bit 9), or SHELL_NO_FLOOR */
static float shellFloor(float x, float y, float z, float reach, int strict) {
    float hx, hy, hz, nx, ny, nz, dist = reach;
    HitEntry* hit = hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y, z, 0.0f, -1.0f, 0.0f);
    if (hit == NULL || (strict && ((hitGetAttr(hit) >> 9) & 1))) {
        return SHELL_NO_FLOOR;
    }
    return hy;
}

int portKoopsShellPath(const PartyEntry* pe, PortAimPoint* out, int max, float stop[3]) {
    float tx[SHELL_TRACE], ty[SHELL_TRACE], tz[SHELL_TRACE], cum[SHELL_TRACE];
    int nt = 0, m, k, n, count;
    float x, y, z, md, v, s, c, half, h, len;
    if (pe == NULL || out == NULL || max < 2) {
        return 0;
    }
    m = pe->useMotionId;
    if (!((m >= 10 && m <= 13) || m == 20 || m == 21)) {
        return 0;
    }
    x = pe->position.x;
    y = pe->position.y;
    z = pe->position.z;
    md = pe->moveDistance;
    v = pe->moveSpeed;
    half = 0.5f * pe->width;
    h = pe->height;
    sincosf(&s, &c, pe->targetDir);
    tx[nt] = x, ty[nt] = y, tz[nt] = z, nt++;
    /* the outbound frames as nokonoko_use plays them (cases 10-12, then partyMoveNoHosei by moveSpeed); a held or
       waiting shell (13, 20, 21) goes nowhere */
    for (k = 0; m <= 12 && k < 60 && nt < SHELL_TRACE; k++) {
        float hx, hy, hz, nx, ny, nz, dist, fy;
        HitEntry* hit;
        if (m <= 11) {
            v += 2.0f;
            v = v > 10.0f ? 10.0f : v;
            m = 11;
        }
        md += v;
        /* ccwall's floor (mode 0): up onto one within 11, down onto one within 6; else on at its height */
        fy = shellFloor(x, y + h + 10.0f, z, h + 30.0f, 1);
        if (fy > SHELL_NO_FLOOR && fabsf(y - fy) <= 11.0f && (y <= fy || fabsf(y - fy) <= 6.0f)) {
            y = fy;
        }
        /* its wall ahead: the shell stops there and comes back */
        dist = half + v;
        hit = hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y + 11.0f, z, s, 0.0f, c);
        if (hit != NULL && !(hitGetAttr(hit) & 5)) {
            x = hx - s * half;
            z = hz - c * half;
            tx[nt] = x, ty[nt] = y, tz[nt] = z, nt++;
            break;
        }
        if (md >= 120.0f) {
            m = 12;
            v += 0.15f * (-1.0f - v);
            if (v <= 0.0f) {
                break;
            }
        }
        x += s * v;
        z += c * v;
        tx[nt] = x, ty[nt] = y, tz[nt] = z, nt++;
    }
    if (stop != NULL) {
        stop[0] = tx[nt - 1];
        stop[1] = ty[nt - 1];
        stop[2] = tz[nt - 1];
    }
    /* its way resampled every 4 units or so (the last point the stop), each on the floor under the shell there */
    cum[0] = 0.0f;
    for (k = 1; k < nt; k++) {
        cum[k] = cum[k - 1] + sqrtf((tx[k] - tx[k - 1]) * (tx[k] - tx[k - 1]) + (tz[k] - tz[k - 1]) * (tz[k] - tz[k - 1]));
    }
    len = cum[nt - 1];
    count = 2 + (int)(len / 4.0f);
    count = count > max ? max : count;
    k = 1;
    for (n = 0; n < count; n++) {
        const float at = n == count - 1 ? len : len * (float)n / (float)(count - 1);
        float f, sx, sy, sz, fy;
        while (k < nt - 1 && cum[k] < at) {
            k++;
        }
        if (nt == 1) {
            sx = tx[0], sy = ty[0], sz = tz[0];
        } else {
            f = cum[k] - cum[k - 1] > 0.001f ? (at - cum[k - 1]) / (cum[k] - cum[k - 1]) : 1.0f;
            f = f < 0.0f ? 0.0f : f > 1.0f ? 1.0f : f;
            sx = tx[k - 1] + (tx[k] - tx[k - 1]) * f;
            sz = tz[k - 1] + (tz[k] - tz[k - 1]) * f;
            sy = f >= 1.0f ? ty[k] : ty[k - 1]; /* (its height steps where the shell steps up or down) */
        }
        fy = shellFloor(sx, sy + 10.0f, sz, 3000.0f, 0);
        out[n].x = sx;
        out[n].z = sz;
        if (fy <= SHELL_NO_FLOOR) {
            out[n].y = sy;
            out[n].air = 2;
        } else {
            out[n].y = fy;
            out[n].air = sy - fy > 6.5f;
        }
    }
    return n;
}

/* --- Partner aids ------------------------------------------------------------------------------------------------- */

typedef struct BobbWork { /* party_bomhei.c's BomheiWork (useStruct while Bobbery is used) */
    u32 flags;
    s32 timer;
} BobbWork;

static PortPartnerAid sAid[PORT_PARTNER_AIDS_MAX];
static int sAidCount;

int portPartnerAidsNow(const PortPartnerAid** out) {
    *out = sAid;
    return sAidCount;
}

static PortPartnerAid* aidAdd(int kind) {
    PortPartnerAid* a;
    if (sAidCount >= PORT_PARTNER_AIDS_MAX) {
        return NULL;
    }
    a = &sAid[sAidCount++];
    memset(a, 0, sizeof(*a));
    a->kind = kind;
    a->alpha = 1.0f;
    return a;
}

/* once a use: "[explore] aid: <what>" (tests) */
static void aidTold(int member, const char* what) {
    static int sTold;
    if (sTold != member) {
        sTold = member;
        printf("[explore] partner aid: %s\n", what);
        fflush(stdout);
        portDiscoverUsed("partner_aids");
    }
}

static void aidsFrame(void) {
    static int sKoopsLaunched, sKoopsCount;
    static float sKoopsStopY; /* the shell's own height where it stops */
    static PortAimPoint sKoopsPath[PORT_AIM_POINTS];
    static int sLastMember;
    const MarioWork* mp = marioGetPtr();
    const s32 slot = marioGetPartyId();
    PartyEntry* pe;
    PortPartnerAid* a;
    int member, used;
    float sx, sy, sz;
    sAidCount = 0;
    if (!*sAids || !inField() || mp == NULL || slot < 0 || (pe = partyGetPtr(slot)) == NULL) {
        sKoopsLaunched = 0;
        sLastMember = 0;
        return;
    }
    member = pe->currentMemberId;
    used = (pe->flags & PARTY_FLAG_IS_BEING_USED) != 0;
    /* (Bobbery's own fuse: his BobbWork, never Jerry's walk on his engine, port/host_jobs.h) */
    if (member == PARTY_MEMBER_BOBBERY && used && pe->useStruct != NULL && pe->useMotionId < 50 &&
        portFieldPartnerIsHost(pe)) {
        const BobbWork* b = (const BobbWork*)pe->useStruct;
        const float full = (float)sysMsec2Frame(3000), end = (float)sysMsec2Frame(500), second = (float)sysMsec2Frame(1000);
        if (b->timer > 0 && (a = aidAdd(PORT_AID_RING)) != NULL) {
            const int carried = (mp->flags & MARIO_FLAG_IS_CARRYING_BOBBERY) != 0;
            a->x = carried ? mp->position.x : pe->position.x;
            a->z = carried ? mp->position.z : pe->position.z;
            a->y = carried ? mp->groundY : pe->position.y;
            if (a->y < -2999.0f) {
                a->y = pe->position.y;
            }
            a->r = 22.0f;
            a->fill = ((float)b->timer - end) / (full - end);
            a->fill = a->fill < 0.0f ? 0.0f : a->fill > 1.0f ? 1.0f : a->fill;
            a->warn = (float)b->timer - end < second;
            aidTold(member, "Bobbery's fuse");
        }
    } else if (member == PARTY_MEMBER_YOSHI && yoshiGetStatus() == 2) {
        const int limit = portYoshiFlutterFrames();
        if (limit > 0 && mp->groundY > -2999.0f && (a = aidAdd(PORT_AID_RING)) != NULL) {
            a->x = mp->position.x;
            a->z = mp->position.z;
            a->y = mp->groundY;
            a->r = 16.0f;
            a->fill = 1.0f - (float)mp->airTimer / (float)limit;
            a->fill = a->fill < 0.0f ? 0.0f : a->fill > 1.0f ? 1.0f : a->fill;
            a->warn = a->fill < 0.25f;
            aidTold(member, "Yoshi's flutter");
        }
    } else if (member == PARTY_MEMBER_FLURRIE && used && pe->useStruct != NULL &&
               (pe->useMotionId == 11 || pe->useMotionId == 12)) {
        const PartyCloud* c = (const PartyCloud*)pe->useStruct;
        if ((a = aidAdd(PORT_AID_FAN)) != NULL) {
            a->x = pe->position.x;
            a->z = pe->position.z;
            a->y = mp->groundY > -2999.0f && mp->position.y - mp->groundY < 30.0f ? mp->groundY : mp->position.y;
            a->dir = toMovedir(c->breathDir);
            a->spread = 30.0f; /* cloudGetBreathPower: within 30 degrees of the gust */
            a->r = c->breathDist;
            a->rMax = c->breathDistMax > 0.0f ? c->breathDistMax : 120.0f;
            aidTold(member, "Flurrie's gust");
        }
    } else if (member == PARTY_MEMBER_KOOPS && used && pe->useMotionId >= 10 && pe->useMotionId <= 21) {
        /* (its way worked out once a throw, as the shell leaves: the shell plays it out frame for frame, so the
           marks hold still; each on the floor the shell rides, or its shadow where it flies on over a drop) */
        if (!sKoopsLaunched) {
            float stop[3];
            sKoopsLaunched = 1;
            sKoopsCount = portKoopsShellPath(pe, sKoopsPath, PORT_AIM_POINTS, stop);
            sKoopsStopY = stop[1];
            if (sKoopsCount > 0) {
                const PortAimPoint* e = &sKoopsPath[sKoopsCount - 1];
                int i, k;
                printf("[explore] Koops's shell path: %d points from %.0f %.0f %.0f, stop %.0f %.0f %.0f over the floor at"
                       " %.0f (%s); floors:",
                       sKoopsCount, pe->position.x, pe->position.y, pe->position.z, stop[0], stop[1], stop[2], e->y,
                       e->air == 2 ? "no floor" : e->air ? "in the air: its shadow, and a mark at its height" : "on it");
                for (i = 0; i < 6; i++) {
                    k = i * (sKoopsCount - 1) / 5;
                    printf(" %.0f%s", sKoopsPath[k].y, sKoopsPath[k].air == 2 ? "x" : sKoopsPath[k].air ? "s" : "");
                }
                printf("\n");
                fflush(stdout);
            }
        }
        if (sKoopsCount > 1 && (a = aidAdd(PORT_AID_LINE)) != NULL) {
            const PortAimPoint* e = &sKoopsPath[sKoopsCount - 1];
            a->x = sKoopsPath[0].x;
            a->z = sKoopsPath[0].z;
            a->x2 = e->x;
            a->z2 = e->z;
            a->y = sKoopsStopY; /* (the shell's height at its stop: marked there too over a drop) */
            a->r = 10.0f;
            a->path = sKoopsPath;
            a->count = sKoopsCount;
        }
        if ((pe->useMotionId == 20 || pe->useMotionId == 21) && (a = aidAdd(PORT_AID_RING)) != NULL) {
            /* (held: a whole ring where it spins, on the floor under it) */
            const float fy = shellFloor(pe->position.x, pe->position.y + 10.0f, pe->position.z, 3000.0f, 0);
            a->x = pe->position.x;
            a->z = pe->position.z;
            a->y = fy > SHELL_NO_FLOOR ? fy : pe->position.y;
            a->r = 14.0f;
            a->fill = 1.0f;
        }
        aidTold(member, "Koops's shell");
    } else if (member == PARTY_MEMBER_VIVIAN && !used && portPm64SushieSpot(&sx, &sy, &sz) &&
               (a = aidAdd(PORT_AID_RING)) != NULL) {
        /* (Sushie out, Paper Mario 64's, on Vivian: a ring on the water X would hop Mario onto her back at, so
           where her move works shows before it's tried) */
        a->x = sx;
        a->y = sy;
        a->z = sz;
        a->r = 14.0f;
        a->fill = 1.0f;
        aidTold(member, "Sushie's water");
    } else {
        sKoopsLaunched = 0;
    }
    if (member != sLastMember) {
        sLastMember = member;
    }
}

/* --- Corner map's room -------------------------------------------------------------------------------------------- */

static char sBoundsMap[16];
static float sMinX, sMinZ, sMaxX, sMaxZ;
static int sBoundsOk;

static int beroThisRoom(void) {
    return gp != NULL && strncmp(portBeroInfoMap, gp->currentMapName, sizeof(portBeroInfoMap)) == 0;
}

static void grow(float x, float z, int* any) {
    if (!*any) {
        sMinX = sMaxX = x;
        sMinZ = sMaxZ = z;
        *any = 1;
        return;
    }
    sMinX = x < sMinX ? x : sMinX;
    sMaxX = x > sMaxX ? x : sMaxX;
    sMinZ = z < sMinZ ? z : sMinZ;
    sMaxZ = z > sMaxZ ? z : sMaxZ;
}

/* an exit's place in the world (its own, or its hit object's) */
static int exitAt(const BeroEntry* b, Vec* at) {
    if (b->hitName == NULL) {
        return 0;
    }
    if (b->centerPosition != BERO_POS_AUTO) {
        at->x = (float)b->centerPosition;
        at->y = (float)b->centerPositionY;
        at->z = (float)b->centerPositionZ;
        return 1;
    }
    if (hitNameToPtr(b->hitName) != NULL) {
        hitObjGetPos(b->hitName, at);
        return 1;
    }
    return 0;
}

/* the room's floor: the collision's points about Mario's height, and its ways out; once a room */
static void roomBounds(void) {
    const MarioWork* mp = marioGetPtr();
    MapWork* wp = mapGetWork();
    int any = 0, i, j, k;
    if (strncmp(sBoundsMap, gp->currentMapName, sizeof(sBoundsMap)) == 0 || mp == NULL || wp == NULL) {
        return;
    }
    snprintf(sBoundsMap, sizeof(sBoundsMap), "%s", gp->currentMapName);
    for (i = 0; i < wp->entries->count && i < 2; i++) {
        HitEntry* hit = wp->entries[i].hitEntries;
        for (j = 0; hit != NULL && j < wp->entries[i].hitNumJoints; j++, hit++) {
            if (hit->vectors == NULL || (hit->flags & (HIT_FLAG_OFF | HIT_FLAG_DELETED))) {
                continue;
            }
            for (k = 0; k < hit->vectorCount; k++) {
                const HitVector* v = &hit->vectors[k];
                const Vec* p[3] = {&v->v0, &v->v1, &v->v2};
                int c;
                for (c = 0; c < 3; c++) {
                    if (fabsf(p[c]->y - mp->position.y) < 400.0f) {
                        grow(p[c]->x, p[c]->z, &any);
                    }
                }
            }
        }
    }
    if (beroThisRoom()) {
        for (i = 0; i < 16 && BeroINFOARR[i] != NULL; i++) {
            Vec at;
            if (exitAt(BeroINFOARR[i], &at)) {
                grow(at.x, at.z, &any);
            }
        }
    }
    grow(mp->position.x, mp->position.z, &any);
    sBoundsOk = any && sMaxX - sMinX > 1.0f && sMaxZ - sMinZ > 1.0f;
    printf("[explore] corner map: room %s %.0f..%.0f by %.0f..%.0f\n", sBoundsMap, sMinX, sMaxX, sMinZ, sMaxZ);
    fflush(stdout);
}

/* an exit of this room in the area maps' table (its index), or -1 */
static int areaExitOf(const char* hit) {
    const int room = portAreaRoomFind(gp->currentMapName);
    int e;
    if (room < 0 || hit == NULL) {
        return -1;
    }
    for (e = 0; e < portAreaExitCount; e++) {
        if (portAreaExits[e].room == room && portAreaExits[e].hit != NULL && strcmp(portAreaExits[e].hit, hit) == 0) {
            return e;
        }
    }
    return -1;
}

/* a way out usable now (the room's own exit state: sound_guide_pc.c's rule) */
static int exitOpen(int i, const BeroEntry* b) {
    HitEntry* h;
    if (i < 0 || i >= 16 || BeroSW[i] != 1 || (b->type & BERO_TYPE_MASK) == BERO_TYPE_NONE) {
        return 0;
    }
    h = hitNameToPtr(b->hitName);
    return h != NULL && !(h->flags & HIT_FLAG_OFF);
}

int portCornerMapRoom(PortCornerRoom* out) {
    const MarioWork* mp = marioGetPtr();
    int i;
    memset(out, 0, sizeof(*out));
    if (!inField() || mp == NULL || winCheck() || !sBoundsOk ||
        strncmp(sBoundsMap, gp->currentMapName, sizeof(sBoundsMap)) != 0) {
        return 0;
    }
    out->valid = 1;
    out->minX = sMinX;
    out->minZ = sMinZ;
    out->maxX = sMaxX;
    out->maxZ = sMaxZ;
    out->marioX = mp->position.x;
    out->marioZ = mp->position.z;
    for (i = 0; beroThisRoom() && i < 16 && BeroINFOARR[i] != NULL && out->exitCount < 16; i++) {
        const BeroEntry* b = BeroINFOARR[i];
        const int type = b->type & BERO_TYPE_MASK;
        const int e = areaExitOf(b->hitName);
        Vec at;
        if (b->nextMapName == NULL || b->nextMapName[0] == '\0' || !exitAt(b, &at)) {
            continue; /* (a door within the room, a scene's) */
        }
        out->exits[out->exitCount].x = at.x;
        out->exits[out->exitCount].z = at.z;
        out->exits[out->exitCount].kind = type == 1 ? 1 : type == 2 ? 2 : 0;
        out->exits[out->exitCount].taken = e >= 0 && portAreaMineWay(e);
        out->exits[out->exitCount].open = exitOpen(i, b);
        out->exitCount++;
    }
    return 1;
}

/* --- Signposts ---------------------------------------------------------------------------------------------------- */

#define SIGN_NEAR 150.0f /* across the floor */
#define SIGN_UP 58.0f    /* over the way out's middle */
#define SIGN_MAX 2

typedef struct AreaFallback {
    const char* area;
    const char* name;
} AreaFallback;

/* the areas' English names where the game's own text has none (as the Area map tab's) */
static const AreaFallback kAreaNames[] = {
    {"gor", "Rogueport"},        {"tik", "Rogueport Sewers"}, {"hei", "Petal Meadows"},    {"nok", "Petalburg"},
    {"gon", "Hooktail Castle"},  {"win", "Boggly Woods"},     {"mri", "The Great Tree"},   {"tou", "Glitzville"},
    {"usu", "Twilight Town"},    {"gra", "Twilight Trail"},   {"jin", "Creepy Steeple"},   {"muj", "Keelhaul Key"},
    {"dou", "Pirate's Grotto"},  {"hom", "Riverside Station"}, {"eki", "Riverside Station"}, {"rsh", "Excess Express"},
    {"pik", "Poshley Heights"},  {"bom", "Fahr Outpost"},     {"moo", "The Moon"},         {"aji", "X-Naut Fortress"},
    {"las", "Palace of Shadow"}, {"aaa", "Mario's house"},    {"jon", "Pit of 100 Trials"},
};

/* an area's name in the game's encoding (the game's own, else the Journal's, else Paper Cut's) */
static void areaGameName(const char* map, char* out, size_t size) {
    char area[4], tag[24];
    const char* remake;
    const char* name;
    size_t i;
    snprintf(area, sizeof(area), "%s", map);
    remake = portPlaceNameRemakeArea(area);
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", area);
    name = remake != NULL ? portTrGame(remake) : msgSearch(tag);
    if (name != NULL && name[0] != '\0' && strcmp(name, tag) != 0) {
        snprintf(out, size, "%s", name);
        return;
    }
    if ((name = portAreaName(area)) != NULL) {
        portTextForGame(name, out, size); /* (the Journal's, UTF-8) */
        return;
    }
    for (i = 0; i < sizeof(kAreaNames) / sizeof(kAreaNames[0]); i++) {
        if (strcmp(kAreaNames[i].area, area) == 0) {
            snprintf(out, size, "%s", portTrGame(portPlaceNameEnglish(kAreaNames[i].name)));
            return;
        }
    }
    snprintf(out, size, "%s", map);
}

/* where a way out leads, as its label says it (the game's encoding): another area by its name, a room of this one by
   the area map's number for it ("Rogueport Sewers 05") */
static void signText(const char* next, char* out, size_t size) {
    char name[96];
    areaGameName(next, name, sizeof(name));
    if (strncmp(next, gp->currentMapName, 3) != 0 || strlen(next) < 6) {
        snprintf(out, size, "%s", name);
    } else {
        snprintf(out, size, "%s %.2s", name, next + 4);
    }
}

static void signsFrame(void) {
    static char sIds[16][16];
    static char sTold[16][16]; /* (tests: each label once a room) */
    static char sToldRoom[16];
    const MarioWork* mp = marioGetPtr();
    const CameraEntry* cam;
    float dist[16];
    int i, pick[SIGN_MAX], picked = 0, k;
    if (!*sSigns || !fieldCalm() || mp == NULL || !beroThisRoom() || (mp->flags & MARIO_FLAG_BG_MODE)) {
        return;
    }
    if (strncmp(sToldRoom, gp->currentMapName, sizeof(sToldRoom)) != 0) {
        snprintf(sToldRoom, sizeof(sToldRoom), "%s", gp->currentMapName);
        memset(sTold, 0, sizeof(sTold));
    }
    cam = camGetPtr(CAMERA_3D);
    for (i = 0; i < 16; i++) {
        dist[i] = -1.0f;
    }
    for (i = 0; i < 16 && BeroINFOARR[i] != NULL; i++) {
        const BeroEntry* b = BeroINFOARR[i];
        const int type = b->type & BERO_TYPE_MASK;
        const int e = areaExitOf(b->hitName);
        Vec at;
        float dx, dz, d;
        if ((type != 1 && type != 2) || b->nextMapName == NULL || b->nextMapName[0] == '\0' || e < 0 ||
            !portAreaMineWay(e) || !exitOpen(i, b) || !exitAt(b, &at)) {
            continue;
        }
        dx = at.x - mp->position.x;
        dz = at.z - mp->position.z;
        d = sqrtf(dx * dx + dz * dz);
        if (d > SIGN_NEAR || fabsf(at.y - mp->position.y) > 120.0f) {
            continue;
        }
        dist[i] = d;
    }
    while (picked < SIGN_MAX) { /* the nearest two */
        int best = -1;
        for (i = 0; i < 16; i++) {
            int seen = 0;
            for (k = 0; k < picked; k++) {
                seen |= pick[k] == i;
            }
            if (!seen && dist[i] >= 0.0f && (best < 0 || dist[i] < dist[best])) {
                best = i;
            }
        }
        if (best < 0) {
            break;
        }
        pick[picked++] = best;
    }
    for (k = 0; k < picked; k++) {
        const BeroEntry* b = BeroINFOARR[pick[k]];
        char text[128];
        Vec at, s;
        float scale, w, h, viewZ;
        exitAt(b, &at);
        at.y += SIGN_UP;
        /* (in front of the camera only) */
        viewZ = cam->view[2][0] * at.x + cam->view[2][1] * at.y + cam->view[2][2] * at.z + cam->view[2][3];
        if (viewZ > -1.0f) {
            continue;
        }
        getScreenPoint(&at, &s);
        if (portViewMirrored()) {
            s.x = -s.x;
        }
        signText(b->nextMapName, text, sizeof(text));
        scale = 0.55f * portUiReadScale();
        scale = scale < PORT_UI_TEXT_MIN ? PORT_UI_TEXT_MIN : scale;
        w = portUiMeasure(text, scale) + 22.0f;
        w = w > 260.0f ? 260.0f : w;
        h = 24.0f * scale + 12.0f;
        if (s.x + w * 0.5f > portUiSafeHalfWidth() - 6.0f) {
            s.x = portUiSafeHalfWidth() - 6.0f - w * 0.5f;
        }
        if (s.x - w * 0.5f < -portUiSafeHalfWidth() + 6.0f) {
            s.x = -portUiSafeHalfWidth() + 6.0f + w * 0.5f;
        }
        if (s.y + h > 200.0f || s.y < -200.0f) {
            continue; /* (off the picture, or under the HUD's rows) */
        }
        snprintf(sIds[pick[k]], sizeof(sIds[pick[k]]), "signpost%d", pick[k]);
        portUiPostWindow(sIds[pick[k]], s.x - w * 0.5f, s.y + h, w, h, PORT_UI_WHITE);
        portUiPostText(sIds[pick[k]], s.x, s.y + h - 5.0f, scale, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                       w - 20.0f, text);
        if (strcmp(sTold[pick[k]], b->hitName) != 0) {
            char utf8[160];
            snprintf(sTold[pick[k]], sizeof(sTold[pick[k]]), "%s", b->hitName);
            portTextFromGame(text, utf8, sizeof(utf8));
            printf("[explore] signpost %s %s -> %s: %s\n", (b->type & BERO_TYPE_MASK) == 2 ? "pipe" : "door",
                   b->hitName, b->nextMapName, utf8);
            fflush(stdout);
            portDiscoverReady("signposts");
        }
    }
}

/* --- Foes stay beaten --------------------------------------------------------------------------------------------- */

#define BEATEN_VISITS 3 /* the visits after the defeat the foes stay away for */

/* a record's visits since its last defeat, kept in its name's last byte (never part of the name: map names are 8
   letters at most; strcmp stops at the name's end, and a record the game starts is memset first) */
static unsigned char* visitsOf(NpcDeadInfo* d) {
    return strlen(d->mapName) < sizeof(d->mapName) - 1 ? (unsigned char*)&d->mapName[sizeof(d->mapName) - 1] : NULL;
}

int portStayBeatenMapLoad(NpcDeadInfo* dead, const char* mapName) {
    unsigned char* v;
    int n, kept = 0;
    declare();
    if (!*sBeaten || dead == NULL) {
        return 0;
    }
    v = visitsOf(&dead[0]);
    if (dead[0].mask != 0 && v != NULL) {
        int m = dead[0].mask;
        for (n = 0; m != 0; m &= m - 1) {
            n++;
        }
        if (*v + 1 > BEATEN_VISITS) {
            printf("[explore] stay beaten: %s's %d foes back (%d visits since)\n", mapName, n, BEATEN_VISITS);
            dead[0].mask = 0;
            *v = 0;
        } else {
            *v = (unsigned char)(*v + 1);
            kept = n;
            printf("[explore] stay beaten: %s's %d beaten foes stay away (visit %d of %d)\n", mapName, n, *v,
                   BEATEN_VISITS);
        }
        fflush(stdout);
    }
    if (kept > 0) {
        portDiscoverReady("stay_beaten");
        portDiscoverUsed("stay_beaten");
    }
    return 1;
}

void portStayBeatenDefeat(NpcDeadInfo* dead) {
    unsigned char* v = dead != NULL ? visitsOf(dead) : NULL;
    if (v != NULL) {
        *v = 0;
    }
}

/* --- Quicker moments ---------------------------------------------------------------------------------------------- */

#define QUICK_SPEED 200
#define PIPE_MAX 600 /* frames a pipe's trip may take at most (the map change's load in it) */

static int sQuickPct = 100;
static int sPipeFrames; /* frames left of a pipe trip under way (0 none) */
static int sPipeFree;   /* frames Mario has had his controls since */

int portQuickMomentsSpeedPct(void) {
    return sQuickPct;
}

void portQuickPipeMark(void) {
    declare();
    if (portQuickMomentOn(3) && sPipeFrames == 0) {
        printf("[explore] quick: pipe trip\n");
        fflush(stdout);
    }
    sPipeFrames = PIPE_MAX;
    sPipeFree = 0;
}

static const char* const kMomentName[4] = {"item-get pose", "chest", "Save Block", "pipe trip"};

static void quickFrame(void) {
    static int sLastMoment = -1;
    int moment = -1, phase, i;
    MapObjectWork* mw;
    if (sPipeFrames > 0) {
        sPipeFrames--;
        if (inField() && marioKeyOffChk() == 0 && marioCtrlOffChk() == 0) {
            if (++sPipeFree > 2) {
                sPipeFrames = 0; /* (out of the pipe, his own again) */
            }
        } else {
            sPipeFree = 0;
        }
    }
    sQuickPct = 100;
    if (!*sQuick || gp == NULL || portStateSyncOn() || portReplayPlaying() || seqGetSeq() == SEQ_BATTLE) {
        sLastMoment = -1;
        return;
    }
    phase = portItemGetPhase();
    if (phase == 2 || portSpeechWindowUp() || winCheck()) {
        sLastMoment = -1;
        return; /* (a window waits for the player: never hurried) */
    }
    if (phase == 1 && *sQuickPart[0]) {
        moment = 0;
    }
    mw = portMobjGetWork();
    for (i = 0; moment < 0 && inField() && mw != NULL && mw->entries != NULL && i < mw->count; i++) {
        const MapObjectEntry* m = &mw->entries[i];
        if (!(m->flags & MOBJ_FLAG_USED)) {
            continue;
        }
        if (*sQuickPart[1] && strstr(m->animName, "TreasureBox") != NULL && (m->state == 2 || m->state == 3)) {
            moment = 1;
        } else if (*sQuickPart[2] && strcmp(m->animName, "MOBJ_SaveBlock") == 0 && m->state == 1) {
            moment = 2;
        }
    }
    if (moment < 0 && *sQuickPart[3] && sPipeFrames > 0) {
        moment = 3;
    }
    if (moment >= 0) {
        sQuickPct = QUICK_SPEED;
        if (moment != sLastMoment) {
            printf("[explore] quick: %s at %dx\n", kMomentName[moment], QUICK_SPEED / 100);
            fflush(stdout);
            portDiscoverReady("quick_moments");
        }
    }
    sLastMoment = moment;
}

/* --- Wheel abilities ---------------------------------------------------------------------------------------------- */

#define WHEEL_WAIT_MAX 300 /* frames to wait for the partner to come out and Mario to be free */
#define WHEEL_STEADY 6     /* frames Mario must be free first (the partner's arrival done) */

static struct {
    int id;      /* the wheel's id asked for (0 none) */
    int port;    /* its player */
    int held;    /* the ability button still held from the ask (passed on while it is) */
    int frames;  /* since asked */
    int steady;  /* frames ready in a row */
    int press;   /* frames into the press (0 not pressing) */
    int tries;
    unsigned answers; /* portPm64FieldAnswers as the press began */
    char map[16]; /* the map it was asked in */
} sAsk;

int portWheelAbilityAsk(int wheelId, int port, int held) {
    declare();
    if (!*sWheel || wheelId <= 0 || port < 0 || port > 3) {
        return 0;
    }
    memset(&sAsk, 0, sizeof(sAsk));
    sAsk.id = wheelId;
    sAsk.port = port;
    sAsk.held = held;
    snprintf(sAsk.map, sizeof(sAsk.map), "%s", gp != NULL ? gp->currentMapName : "");
    printf("[explore] wheel ability: partner %d asked (%s)\n", wheelId, held ? "button" : "prompt");
    fflush(stdout);
    return 1;
}

int portWheelAbilityPending(void) {
    return sAsk.id != 0;
}

/* the wheel's id out with Mario now (its set's current), or 0 */
static int outNow(void) {
    int s;
    for (s = 0; s < PORT_WHEEL_SETS; s++) {
        int ids[48], cur = 0;
        portPartnerWheelSetList(s, ids, 48, &cur);
        if (cur != 0) {
            return cur;
        }
    }
    return 0;
}

/* Mario could use the partner now (marioChkUsePartner's own conditions, as far as they're Mario's) */
static int abilityReady(void) {
    const MarioWork* mp = marioGetPtr();
    const s32 slot = marioGetPartyId();
    const PartyEntry* pe;
    if (!inField() || mp == NULL || slot < 0 || (pe = partyGetPtr(slot)) == NULL || winCheck() ||
        marioKeyOffChk() != 0 || marioCtrlOffChk() != 0) {
        return 0;
    }
    if ((mp->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING)) || mp->airTimer != 0) {
        return 0;
    }
    if (mp->currMotionId != MARIO_MOTION_STAY && mp->currMotionId != MARIO_MOTION_WALK &&
        mp->currMotionId != MARIO_MOTION_DASH) {
        return 0;
    }
    return !(pe->flags & PARTY_FLAG_IS_BEING_USED) && pe->runMode != 3;
}

void portWheelAbilityPad(PADStatus* pads, const unsigned short raw[4]) {
    PADStatus* p;
    const s32 slot = marioGetPartyId();
    const PartyEntry* pe;
    if (sAsk.id == 0) {
        return;
    }
    if (!inField() || gp == NULL || strncmp(sAsk.map, gp->currentMapName, sizeof(sAsk.map) - 1) != 0) {
        /* a battle, a map change, the title: the ask goes with the moment it was made in (it held the player's X) */
        printf("[explore] wheel ability: partner %d dropped (the moment passed)\n", sAsk.id);
        fflush(stdout);
        memset(&sAsk, 0, sizeof(sAsk));
        return;
    }
    p = &pads[sAsk.port];
    if (sAsk.held && !(raw[sAsk.port] & PAD_BUTTON_X)) {
        sAsk.held = 0; /* (let go: the press below is a tap) */
    }
    if (++sAsk.frames > WHEEL_WAIT_MAX || !*sWheel) {
        printf("[explore] wheel ability: partner %d not ready in time\n", sAsk.id);
        fflush(stdout);
        sAsk.id = 0;
        return;
    }
    if (sAsk.press > 0) {
        /* the press: X down from its second frame (the first up, so the game sees it start), held while the player
           still holds it, else three frames; then whether the partner took it */
        sAsk.press++;
        if (sAsk.press == 2) {
            p->button &= (u16)~PAD_BUTTON_X;
        } else if (sAsk.press <= 5 || sAsk.held) {
            p->button |= PAD_BUTTON_X;
        }
        if (portPm64FieldAnswers() != sAsk.answers && !sAsk.held) {
            /* a PM64 partner answered X itself (pm64_field_pc.c): refused here (the buzzer once, not three times),
               or Sushie's hop onto her back; the partner is never "used", so pressing again would only repeat it */
            printf("[explore] wheel ability: partner %d answered by its PM64 partner\n", sAsk.id);
            fflush(stdout);
            sAsk.id = 0;
            return;
        }
        pe = slot >= 0 ? partyGetPtr(slot) : NULL;
        if (pe != NULL && (pe->flags & PARTY_FLAG_IS_BEING_USED) && sAsk.press > 2) {
            if (!sAsk.held) {
                printf("[explore] wheel ability: partner %d used\n", sAsk.id);
                fflush(stdout);
                portDiscoverUsed("wheel_abilities");
                sAsk.id = 0;
            }
            return;
        }
        if (sAsk.press > 30) {
            sAsk.press = 0; /* (not taken: once more when Mario is free) */
            sAsk.steady = 0;
            if (++sAsk.tries >= 3) {
                printf("[explore] wheel ability: partner %d didn't take it\n", sAsk.id);
                fflush(stdout);
                sAsk.id = 0;
            }
        }
        return;
    }
    p->button &= (u16)~PAD_BUTTON_X; /* (waiting: no X of the player's meanwhile) */
    if (outNow() != sAsk.id || !abilityReady()) {
        sAsk.steady = 0;
        return;
    }
    if (++sAsk.steady >= WHEEL_STEADY) {
        sAsk.press = 1;
        sAsk.answers = portPm64FieldAnswers();
        printf("[explore] wheel ability: partner %d out, the ability pressed\n", sAsk.id);
        fflush(stdout);
    }
}

/* --- each frame --------------------------------------------------------------------------------------------------- */

static void readyFrame(void) {
    static int sPolled;
    const PouchData* pouch;
    if (!inField() || ++sPolled % 60 != 0 || (pouch = pouchGetPtr()) == NULL) {
        return;
    }
    if (strncmp(gp->currentMapName, "gor_", 4) == 0) {
        portDiscoverReady("corner_map");
    }
    {
        int k, joined = 0, aid = 0;
        for (k = 1; k < 8; k++) {
            if (pouch->partyData[k].flags & POUCH_PARTY_FLAG_JOINED) {
                joined++;
                aid |= k == PARTY_MEMBER_KOOPS || k == PARTY_MEMBER_BOBBERY || k == PARTY_MEMBER_YOSHI ||
                       k == PARTY_MEMBER_FLURRIE;
            }
        }
        if (aid) {
            portDiscoverReady("partner_aids");
        }
        if (joined >= 2) {
            portDiscoverReady("wheel_abilities");
        }
    }
}

void portExploreAidsFrame(void) {
    declare();
    quickFrame();
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        sLand.shown = 0;
        sAidCount = 0;
        return;
    }
    landingFrame();
    aidsFrame();
    if (inField()) {
        roomBounds();
        if (*sCorner) {
            static int sToldCorner = -1;
            if (sToldCorner != *sCorner) {
                sToldCorner = *sCorner;
                printf("[explore] corner map: %s\n", *sCorner == 2 ? "top left" : "top right");
                fflush(stdout);
            }
        }
    }
    signsFrame();
    readyFrame();
}
