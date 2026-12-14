/* Patty, the sixth of Luigi's partners: the disc's unused c_lp_hannya, a Spania stacked like a burger (a sesame bun
 * on top, then red, patty-brown, lettuce, cheese and the rest), authored in the five friends' folder and never used.
 * The name is ours: "the friend who never made it into Luigi's book".
 * He is member 34 (port/members.h), worn on Yoshi's engine (party id 4); the framework (luigi_partners_pc.c) puts
 * his model, poses and use function on the engine while he is out, as for the five.
 *
 * Field: Spin Ride, Yoshi's job (port/host_jobs.h portHostRideUse): X while walking, or with a flutter gap ahead,
 * and he spins up like a top and Luigi hops onto his bun: the game's own yoshi_use on his entry (the mount, the
 * ride's speed, A held in the air over a gap: the flutter, drawn as his hover with the rings fanned out; X again or
 * a blocked spot gets off). Every story ride (a script's) is the same ride. X standing still with nothing to ride
 * for: Hop, a spinning hop in place with the game's landing dust; a field foe in front: he hops onto it and the
 * battle opens with his own first strike. No X glyph (Mario's partners show none).
 *
 * Battle: his own unit (on Yoshi's kind, his model and poses) and three moves, each with its own action command:
 *   Spin Hop (0 FP)    he spins up and hops onto one foe (ground or air): press A as he lands (TimingWide) and he
 *                      hops again, up to 2 hops (3 at Ultra), each 1/1, 1/2, 2/2 (fail/success by rank);
 *   Top Spin (3 FP)    he revs his spin while the gauge fills, L and R together to stop it (PowerGaugeLv), then
 *                      whirls across every foe on the ground: 2/3/4 by the level reached (+1 Super, +2 Ultra; 1
 *                      missed), Dizzy 30% at full;
 *   Layer Toss (4 FP, from Super)  he flings his rings one by one, the sight steered onto each foe in turn
 *                      (ShotTarget): 3 shots (5 at Ultra), 1 each (2 at Ultra), any foe; the last, the bun, also
 *                      takes 1 Defense off for a turn. Each ring flies as itself: his own model's ring, its colour.
 * His field first strike, appeal (O_1: he tips his bun like a hat, a sesame sparkle) and victory pose (Y_1) are his
 * own. Every look of his is a clip of his own layers (the recipe), never the unit squashed, tilted or spun as a pose;
 * only Top Spin turns the unit, its rev, with his clip moving under it.
 *
 * Poses: the disc's c_lp_hannya has only Z_1 S_1 T_1 (and a _2 set); the rest come from the anim recipe (
 * port/assets/luigi/art/recipes/patty.anim, made at startup), which makes every pose he uses. */
#include "port/superluigi.h"
#include "port/superluigi_evt.h"
#include "port/host_jobs.h"
#include "port/members.h"
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_event_subset.h"
#include "battle/battle_party.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "eff/eff_kemuri.h"
#include "evt/evt_audience.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_yoshi.h"
#include "pmario_sound.h"
#include "system.h"
#include "unit/party/unit_party_yoshi.h"

#include <dolphin/mtx.h>
#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SLOT 4                 /* Yoshi's: partyDataTbl, partyPoseTbl, the pouch's place */
#define MODEL "c_lp_hannya"    /* the disc's own, all three releases (2e2d5d55) */
#define GAP_REACH 300.0f       /* how far ahead a flutter gap makes X a ride (and shows the glyph) */
#define STRIKE_AHEAD 40.0f     /* a foe this far in front of Luigi ... */
#define STRIKE_REACH 44.0f     /* ... within this: X hops onto it */
#define SEAT_LIFT 17.0f        /* Luigi sits on his bun, higher than Yoshi's saddle: 12 for the disc's 12-unit
                                  stack, + the 5 his taller rest (patty_motions.py TALL, SPREAD) adds under the bun */
#define HOP_SPIN_FRAMES 12
#define HOP_AIR_FRAMES 20
#define HOP_HEIGHT 22.0f
#define HOP_LAND_FRAMES 14
/* his Hop's own steps (sHopWork.step, never the entry's useMotionId: yoshiGetStatus read his 200..202 as Yoshi's
   "anything else" ride state, 5, so Mario's ride checks took the Hop for a ride) */
enum { HOP_NONE, HOP_SPIN = 200, HOP_AIR, HOP_LAND };

static void say(const char* fmt, ...) {
    char line[240];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    printf("[patty] %s\n", line);
    fflush(stdout);
}

/* his rank (0 Normal, 1 Super, 2 Ultra): his own thermometer (members.h), never Yoshi's */
static int rank(void) {
    const int r = portMemberRank(portMemberOfLuigi(PORT_SL_FRIEND_PATTY));
    return r < 0 ? 0 : r > 2 ? 2 : r;
}

/* ======================================================================
 * Poses
 * ====================================================================== */

/* field poses, partyPoseTbl's columns (stand, walk, run, jump, fall, ..., talk, ...): the ones his model has once
   the recipe has made them (no jump of his own: his run) */
static char* const kPoses[15] = {"Z_1", "S_1", "W_1", "R_1", "R_1", "R_1", "N_1", "T_1",
                                 "S_1", "D_1", "S_1", "S_1", "X_1", "W_1", "R_1"};

static PoseTableEntry kBattlePoses[] = {
    {1, "N_1"}, {2, "Y_1"}, {9, "Y_1"}, {5, "K_1"}, {4, "X_1"}, {3, "X_1"}, {27, "D_1"},
    {BTL_POSE_NORMAL, "S_1"}, {29, "Q_1"}, {30, "Q_1"}, {37, "S_1"}, {31, "S_1"}, {BTL_POSE_DAMAGE, "D_1"},
    {BTL_POSE_WALK, "W_1"}, {BTL_POSE_RUN, "R_1"}, {BTL_POSE_PERIL, "X_1"}, {BTL_POSE_DANGER, "X_1"},
    {BTL_POSE_ESCAPE_FAIL, "D_1"}, {BTL_POSE_ESCAPE_FAIL_END, "S_1"}, {BTL_POSE_TALK, "T_1"},
    {BTL_POSE_ITEM_USE, "S_1"}, {BTL_POSE_COMMAND_WAIT, "S_1"}, {BTL_POSE_APPEAL, "O_1"},
    {BTL_POSE_ZERO_GRAVITY, "S_1"}, {49, "S_1"}, {BTL_POSE_DEFEND, "S_1"}, {BTL_POSE_STAY_DEFAULT, "S_1"},
};

/* Yoshi's ride poses (party_yoshi.c) as his: the spin-up as Luigi hops on, the ride loop, the hover */
static const struct {
    const char* host;
    const char* own;
} kHostPoses[] = {
    {"PYS_H_1", "F_1"}, /* Luigi hops on: he spins up */
    {"PYS_H_2", "F_1"},
    {"PYS_S_2", "F_2"}, /* the ride, standing and running: his spin loop under Luigi */
    {"PYS_R_2", "F_2"},
    {"PYS_F_1", "F_3"}, /* the flutter: his hover, spinning harder, rings fanned out */
};

/* his model's data while a pose of it is loaded (the field partner, his battle unit, a flung ring), else NULL */
static AnimationPoseData* pattyData(void) {
    static int sLast = -1;
    AnimationWork* wp = animGetPtr();
    int i;
    if (wp == NULL || wp->poses == NULL) {
        return NULL;
    }
    for (i = -1; i < wp->totalPoses; i++) {
        const int id = i < 0 ? sLast : i;
        AnimationPoseData* d;
        if (id < 0 || id >= wp->totalPoses || !(wp->poses[id].flags & ANIM_POSE_FLAG_USED) ||
            (wp->poses[id].typeFlags & ANIM_POSE_TYPE_PAPER)) {
            continue;
        }
        d = animPoseGetAnimBaseDataPtr(id);
        if (d != NULL && strcmp(d->fileName, MODEL) == 0) {
            sLast = id;
            return d;
        }
    }
    return NULL;
}

static int hasAnim(const AnimationPoseData* d, const char* name) {
    int i;
    for (i = 0; d != NULL && name != NULL && i < d->animCount; i++) {
        if (strcmp(d->anims[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

const char* portSlPattyHostPose(const char* hostPose) {
    size_t k;
    if ((uintptr_t)hostPose < 0x10000) {
        return NULL;
    }
    for (k = 0; k < sizeof(kHostPoses) / sizeof(kHostPoses[0]); k++) {
        if (strcmp(hostPose, kHostPoses[k].host) == 0) {
            return kHostPoses[k].own;
        }
    }
    return NULL;
}

/* a pose by its host's name or a scene's PYS_ name: his own (the recipe makes every pose he is asked for; a missing
   one is logged once, for the rows) */
const char* portSlPattyPoseAlias(const char* name) {
    const AnimationPoseData* d;
    const char* own;
    if ((uintptr_t)name < 0x10000) {
        return name;
    }
    own = portSlPattyHostPose(name);
    if (own != NULL) {
        return own;
    }
    if (strncmp(name, "PYS_", 4) == 0) {
        name += 4; /* (a scene's Yoshi pose: his own of that name) */
    }
    d = pattyData();
    if (d != NULL && !hasAnim(d, name)) {
        static char sSaid[8][8];
        static int sNext;
        int k;
        for (k = 0; k < 8 && strncmp(sSaid[k], name, sizeof(sSaid[k]) - 1) != 0; k++) {
        }
        if (k == 8) {
            snprintf(sSaid[sNext], sizeof(sSaid[sNext]), "%s", name);
            sNext = (sNext + 1) & 7;
            say("pose %s missing from his model", name);
        }
    }
    return name;
}

/* ======================================================================
 * Battle
 * ====================================================================== */

static BattleWeapon sHop, sSpin, sSpinFull, sToss, sBun, sFirst;
/* the party menu's rows, in rank order (Normal: Spin Hop, Top Spin; Super: Layer Toss) */
static BattleWeapon* sWaza[4] = {&sHop, &sSpin, &sToss, NULL};
static BattleUnitKind sKind;
static BattleUnitKindPart sParts[1];
static BattleDataEntry sData[16];
static int sSpinLevel; /* Top Spin's gauge level reached (0 missed .. 3 full) */

static const char* moveName(const BattleWeapon* w) {
    return w == NULL ? "?" : w == &sHop ? "Spin Hop" : w == &sSpin || w == &sSpinFull ? "Top Spin"
                           : w == &sToss ? "Layer Toss" : w == &sBun ? "Layer Toss (the bun)"
                           : w == &sFirst ? "first strike" : "?";
}

/* a (fail, success) pair per rank (Normal, Super, Ultra): the command's success bit and his own rank */
static s32 pattyPower(BattleUnit* attacker, BattleWeapon* weapon, BattleUnit* target, BattleUnitPart* part) {
    const int ok = _battleWorkPointer != NULL && ((_battleWorkPointer->actionCommands.result >> 1) & 1);
    const int r = rank();
    const s32 power = weapon->hpDamageWork[ok + 2 * r];
    (void)attacker;
    (void)part;
    say("%s hits unit kind %d: %d (rank %d, command %s)", moveName(weapon), target != NULL ? (int)target->currentKind : -1,
        (int)power, r, ok ? "ok" : "missed");
    return power;
}

/* Top Spin: by the gauge level reached (hpDamageWork[level]), his rank added */
static s32 pattyLevelPower(BattleUnit* attacker, BattleWeapon* weapon, BattleUnit* target, BattleUnitPart* part) {
    const int lv = sSpinLevel < 0 ? 0 : sSpinLevel > 3 ? 3 : sSpinLevel;
    const int r = rank();
    const s32 power = weapon->hpDamageWork[lv] + r;
    (void)attacker;
    (void)part;
    say("%s hits unit kind %d: %d (rank %d, gauge level %d)", moveName(weapon),
        target != NULL ? (int)target->currentKind : -1, (int)power, r, lv);
    return power;
}

static void addMove(BattleCommand* command, s32* count, BattleWeapon* weapon) {
    command->weapon[*count].index = -1;
    command->weapon[*count].itemId = 0;
    command->weapon[*count].weapon = weapon;
    command->weapon[*count].enabled = 0;
    command->weapon[*count].icon = weapon->icon;
    command->weapon[*count].name = msgSearch(weapon->name);
    (*count)++;
}

/* his battle menu (unit data tag 1): Spin Hop and Top Spin, Layer Toss from Super (as the party menu) */
static void makeMenu(BattleCommand* command, s32* count) {
    addMove(command, count, &sHop);
    addMove(command, count, &sSpin);
    if (rank() >= 1) {
        addMove(command, count, &sToss);
    }
}

/* out: Spin Hop's most hops (2, 3 at Ultra); Layer Toss's shots (3, 5 at Ultra) */
static USER_FUNC(patty_counts) {
    const int r = rank();
    (void)isFirstCall;
    evtSetValue(event, event->args[0], r >= 2 ? 3 : 2);
    evtSetValue(event, event->args[1], r >= 2 ? 5 : 3);
    return EVT_RETURN_DONE;
}

/* in: the move's name, which (hop, shot), the command's result word, its output 0: logged (the rows read it) */
static USER_FUNC(patty_ac_log) {
    const char* move = (const char*)evtGetValue(event, event->args[0]);
    const int which = evtGetValue(event, event->args[1]);
    const int result = evtGetValue(event, event->args[2]);
    const int out = evtGetValue(event, event->args[3]);
    (void)isFirstCall;
    say("%s %d: %s, result %d, output %d", move != NULL ? move : "?", which,
        result & 2 ? "command ok" : "command missed", result, out);
    return EVT_RETURN_DONE;
}

/* in: the gauge level Top Spin's command reached (0 missed): out: the weapon it hits with (at full, the Dizzy) */
static USER_FUNC(patty_spin_level) {
    const int lv = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    sSpinLevel = lv < 0 ? 0 : lv > 3 ? 3 : lv;
    evtSetValue(event, event->args[1], (EvtWord)(sSpinLevel >= 3 ? &sSpinFull : &sSpin));
    say("Top Spin: PowerGaugeLv level %d", sSpinLevel);
    return EVT_RETURN_DONE;
}

/* in: the gauge level, the sign level it earned (the tests read the log) */
static USER_FUNC(patty_sign_log) {
    (void)isFirstCall;
    say("Top Spin: gauge level %d, sign level %d", (int)evtGetValue(event, event->args[0]),
        (int)evtGetValue(event, event->args[1]));
    return EVT_RETURN_DONE;
}

/* in: the shot (0..), the shots: out: its weapon (the last one, the bun's, lowers Defense) and its ring's colour
   (0 the bun .. 8: wa.1 .. wa.9 in his texture; the layers under the bun first) */
static USER_FUNC(patty_toss_shot) {
    const int i = evtGetValue(event, event->args[0]);
    const int n = evtGetValue(event, event->args[1]);
    const int last = i + 1 >= n;
    (void)isFirstCall;
    evtSetValue(event, event->args[2], (EvtWord)(last ? &sBun : &sToss));
    evtSetValue(event, event->args[3], last ? 0 : 1 + i % 8);
    return EVT_RETURN_DONE;
}

/* ---------------------------------------------------------------- a flung ring: his own model's ring */

/* one of his ring groups (their texture is a wa.* ring's): the group, its visibility index and its texture slot */
typedef struct RingGroup {
    int group;
    int vis;
    int slot;
} RingGroup;

static struct {
    int pose1;      /* the ring's own pose of his model, + 1 (0 none) */
    RingGroup ring; /* the group drawn */
    int bind;       /* the colour's texture bind */
    int frame, frames;
    float from[3], to[3], at[3], spin;
} sRing;

static const char* texBase(const AnimationPoseData* d, int bind, char out[56]) {
    const char* slash;
    if (bind < 0 || bind >= d->texBindCount) {
        out[0] = '\0';
        return out;
    }
    memcpy(out, d->texBinds[bind].pad_0C, sizeof(d->texBinds[bind].pad_0C));
    out[sizeof(d->texBinds[bind].pad_0C)] = '\0';
    slash = strrchr(out, '/');
    return slash != NULL ? slash + 1 : out;
}

static int ringValid(void) {
    AnimationPose* p;
    if (sRing.pose1 == 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(sRing.pose1 - 1);
    return p != NULL && (p->flags & ANIM_POSE_FLAG_USED) &&
           strcmp(animPoseGetAnimBaseDataPtr(sRing.pose1 - 1)->fileName, MODEL) == 0;
}

/* his ring groups in the pose's own texture slots now: n */
static int ringGroups(const AnimationPoseData* d, const AnimationPose* pose, RingGroup* out, int max) {
    int n = 0, g;
    for (g = 0; g < d->groupCount && n < max; g++) {
        const AnimPoseGroup* gr = &d->groups[g];
        const AnimPoseShape* sh;
        int k, found = 0;
        if (gr->shapeId < 0 || gr->shapeId >= d->shapeCount) {
            continue;
        }
        sh = &d->shapes[gr->shapeId];
        for (k = sh->shapeDrawStart; !found && k < sh->shapeDrawStart + sh->shapeDrawCount && k < d->drawCount; k++) {
            const AnimPoseShapeDraw* dr = &d->draws[k];
            int t;
            for (t = 0; !found && t < dr->texCount && t < 8; t++) {
                const int id = dr->texDataIds[t];
                char buf[56];
                if (id < 0 || id >= d->texDataCount) {
                    continue;
                }
                if (strncmp(texBase(d, d->texData[id].bindId + pose->texAnimEntries[id].texBindIdx, buf), "wa.", 3) ==
                    0) {
                    out[n].group = g;
                    out[n].vis = gr->visibilityId;
                    out[n].slot = id;
                    n++;
                    found = 1;
                }
            }
        }
    }
    return n;
}

/* the texture bind of ring colour c (wa.<c + 1>), -1 none */
static int ringBind(const AnimationPoseData* d, int c) {
    char want[16], buf[56];
    int b;
    snprintf(want, sizeof(want), "wa.%d.", c + 1);
    for (b = 0; b < d->texBindCount; b++) {
        if (strncmp(texBase(d, b, buf), want, strlen(want)) == 0) {
            return b;
        }
    }
    return -1;
}

static void ringDisp(CameraId cam, void* param) {
    Mtx t, r, a;
    int xlu;
    (void)cam;
    (void)param;
    if (!ringValid()) {
        return;
    }
    PSMTXTrans(t, sRing.at[0], sRing.at[1], sRing.at[2]);
    PSMTXRotRad(r, 'y', sRing.spin);
    PSMTXConcat(t, r, a);
    animPoseSetMaterialEvtColor(sRing.pose1 - 1, (GXColor){255, 255, 255, 255});
    animPoseSetMaterialFlagOn(sRing.pose1 - 1, ANIM_MATERIAL_FLAG_EVT_COLOR);
    for (xlu = 1; xlu <= 3; xlu++) {
        animPoseDrawMtx(sRing.pose1 - 1, a, xlu, 0.0f, 2.0f);
    }
}

/* this frame's ring: only its own group shown (his locators kept, so it sits where it is in his stack), in its
   colour */
static void ringShow(void) {
    AnimationPose* p = animPoseGetAnimPosePtr(sRing.pose1 - 1);
    AnimationPoseData* d = animPoseGetAnimBaseDataPtr(sRing.pose1 - 1);
    Vec v;
    int g;
    animPoseMain(sRing.pose1 - 1);
    for (g = 0; g < d->groupCount; g++) {
        const AnimPoseGroup* gr = &d->groups[g];
        if (gr->visibilityId >= 0 && (u32)gr->visibilityId < d->bufferVisibilityNum) {
            p->groupVisibility[gr->visibilityId] = gr->shapeId < 0 || g == sRing.ring.group;
        }
    }
    if (sRing.bind >= 0) {
        p->texAnimEntries[sRing.ring.slot].texBindIdx = (u8)(sRing.bind - d->texData[sRing.ring.slot].bindId);
    }
    v.x = sRing.at[0];
    v.y = sRing.at[1];
    v.z = sRing.at[2];
    dispEntry(CAMERA_3D, dispCalcZ(&v), 1, ringDisp, NULL);
}

/* the rings flung so far this Layer Toss, by his model's group: gone from his own stack (his battle unit's pose)
   until they come back (patty_ring_done), so a ring is never drawn twice, flying and still on him */
#define RING_GROUPS 64
static unsigned char sFlung[RING_GROUPS];
static int sSelfPose = -1; /* his battle unit's pose */

static void flungHide(int shown) {
    AnimationPose* p;
    AnimationPoseData* d;
    int g;
    if (sSelfPose < 0 || animPoseGetAnimPosePtr(sSelfPose) == NULL) {
        return;
    }
    p = animPoseGetAnimPosePtr(sSelfPose);
    d = animPoseGetAnimBaseDataPtr(sSelfPose);
    if (!(p->flags & ANIM_POSE_FLAG_USED) || d == NULL || strcmp(d->fileName, MODEL) != 0) {
        return;
    }
    for (g = 0; g < d->groupCount && g < RING_GROUPS; g++) {
        const int vis = d->groups[g].visibilityId;
        if (sFlung[g] && vis >= 0 && (u32)vis < d->bufferVisibilityNum) {
            p->groupVisibility[vis] = (s8)shown;
        }
    }
}

/* each frame of the move (a sibling of it): the flung rings kept off his stack, whatever his pose's change or loop
   put back */
static USER_FUNC(patty_rings_hide) {
    (void)event;
    (void)isFirstCall;
    flungHide(0);
    return EVT_RETURN_DONE;
}

/* in: the ring's colour (0 the bun .. 8), which of his rings (its stack place), from x y z, to x y z, frames.
   Blocks while it flies: his ring, spinning flat, on an arc from his stack to there (and gone from his stack) */
static USER_FUNC(patty_ring_fly) {
    if (isFirstCall) {
        const int colour = evtGetValue(event, event->args[0]);
        const int which = evtGetValue(event, event->args[1]);
        RingGroup rings[12];
        AnimationPoseData* d;
        int n, k;
        for (k = 0; k < 3; k++) {
            sRing.from[k] = (float)evtGetValue(event, event->args[2 + k]);
            sRing.to[k] = (float)evtGetValue(event, event->args[5 + k]);
        }
        sRing.frames = evtGetValue(event, event->args[8]);
        sRing.frame = 0;
        if (sRing.frames < 1) {
            sRing.frames = 1;
        }
        if (!ringValid()) {
            const int id = animPoseEntry(MODEL, 2);
            sRing.pose1 = id >= 0 ? id + 1 : 0;
            if (id >= 0) {
                animPoseSetAnim(id, "S_1", TRUE);
                animPoseMain(id);
            }
        }
        if (!ringValid()) {
            say("Layer Toss: his ring could not be drawn (no pose of %s)", MODEL);
            return EVT_RETURN_DONE;
        }
        d = animPoseGetAnimBaseDataPtr(sRing.pose1 - 1);
        n = ringGroups(d, animPoseGetAnimPosePtr(sRing.pose1 - 1), rings, 12);
        if (n == 0) {
            say("Layer Toss: no ring groups found in %s", MODEL);
            return EVT_RETURN_DONE;
        }
        sRing.ring = rings[(which < 0 ? 0 : which) % n];
        sRing.bind = ringBind(d, colour);
        sRing.spin = 0.0f;
        {
            BattleUnit* self = _battleWorkPointer != NULL
                                   ? BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, BTL_UNIT_SELF))
                                   : NULL;
            sSelfPose = self != NULL && self->parts != NULL ? self->parts->poseId : -1;
            if (sRing.ring.group >= 0 && sRing.ring.group < RING_GROUPS) {
                sFlung[sRing.ring.group] = 1;
            }
        }
    }
    flungHide(0);
    if (!ringValid()) {
        return EVT_RETURN_DONE;
    }
    {
        const float t = (float)++sRing.frame / (float)sRing.frames;
        int k;
        for (k = 0; k < 3; k++) {
            sRing.at[k] = sRing.from[k] + (sRing.to[k] - sRing.from[k]) * t;
        }
        /* (from his stack: the model's own ring height comes with it, so the arc starts at 0) */
        sRing.at[1] = sRing.from[1] + (sRing.to[1] - sRing.from[1]) * t + 26.0f * sinf(3.14159265f * t) - 20.0f * t;
        sRing.spin += 0.55f;
        ringShow();
    }
    return sRing.frame >= sRing.frames ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

/* the move is over (or starting): his ring's pose let go, his rings back on his stack */
static USER_FUNC(patty_ring_done) {
    (void)event;
    (void)isFirstCall;
    flungHide(1);
    memset(sFlung, 0, sizeof(sFlung));
    sSelfPose = -1;
    if (ringValid()) {
        animPoseRelease(sRing.pose1 - 1);
    }
    sRing.pose1 = 0;
    return EVT_RETURN_DONE;
}

/* his unit's work word for Top Spin's whirl sound while it plays (patty_damage stops it) */
#define UW_PATTY_SPIN_SFX 15
/* and Layer Toss's ring-hiding sibling's event id while the move runs */
#define UW_PATTY_RINGS_EVT 14

/* a foe out of the way (LW(5): PreCheckDamage's answer): its own dodge */
#define PATTY_AVOID                                   \
    IF_INT_EQUAL(LW(5), 3)                            \
        CALL(btlevtcmd_StartAvoid, LW(3), 38)         \
    END_IF                                            \
    IF_INT_EQUAL(LW(5), 6)                            \
        CALL(btlevtcmd_StartAvoid, LW(3), 39)         \
    END_IF                                            \
    IF_INT_EQUAL(LW(5), 2)                            \
        CALL(btlevtcmd_StartAvoid, LW(3), 40)         \
    END_IF

/* his landing puff is kemuri_test 5 (Koops's shell puff), never 4: that is the enemies' KO smoke, and read as him
   being knocked out on every landing (12-11 clips) */

/* back to his place in a spinning hop: A as he lands for a Stylish (A_1E: he tips his bun like a hat); no Stylish,
   his landing (A_1D). (No whole-unit squash or spin as a pose; every look is a clip of his.) */
static EVT_BEGIN(patty_hop_home)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1C"))
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5f)) /* (0.7 took him out of the top of the shot) */
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL_CHILD(portSlFriendFaceTo)
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 26, -1)
    END_SIBLING_EVENT
    CALL(btlevtcmd_ACRStart, BTL_UNIT_SELF, 0, 25, 25, 15)
    CALL(btlevtcmd_ACRGetResult, LW(6), LW(7))
    CALL(btlevtcmd_WaitEventEnd, LW(15))
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF) /* (home: to the foes for his landing and Stylish) */
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 5, LW(0), LW(1), LW(2), FLOAT(0.7f), 0, 0, 0, 0, 0, 0, 0)
    IF_INT_GREATER_OR_EQUAL(LW(6), 2)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1E"))
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_AudienceDeclareAcrobatResult, LW(0), 1, 0, 0, 0)
        WAIT_FRAMES(42)
    ELSE
        CALL(evt_audience_acrobat_notry)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1D"))
        WAIT_FRAMES(20)
    END_IF
    RETURN
EVT_END()

/* Spin Hop: he spins up before the foe and hops onto it; A just as he lands (TimingWide) and he hops again, up to
 * 2 hops (3 at Ultra) */
static EVT_BEGIN(patty_spin_hop)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.45f)) /* (a hop that stays in the shot) */
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 220)
    /* up to the foe, then the spin-up */
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 50)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 0)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_CHARGE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(patty_counts, LW(11), LW(9))
    SET_VALUE(LW(10), 0)
    LABEL(10)
    /* the command for this hop: A in the window that closes as he lands */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(5), 14)
        CASE_EQUAL(-2)
        SET_VALUE(LW(5), 12)
        CASE_EQUAL(-1)
        SET_VALUE(LW(5), 10)
        CASE_EQUAL(0)
        SET_VALUE(LW(5), 8)
        CASE_EQUAL(1)
        SET_VALUE(LW(5), 6)
        CASE_EQUAL(2)
        SET_VALUE(LW(5), 5)
        CASE_DEFAULT
        SET_VALUE(LW(5), 4)
    END_SWITCH
    SET_VALUE(LW(1), 28)
    SUBTRACT(LW(1), LW(5))
    CALL(btlevtcmd_AcSetParamAll, 5, 28, LW(1), 28, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(10), 0)
        CALL(btlevtcmd_AcSetFlag, 9)
    ELSE
        CALL(btlevtcmd_AcSetFlag, 8)
    END_IF
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 11, 1, 0)
    IF_INT_EQUAL(LW(10), 0)
        WAIT_FRAMES(22)
    ELSE
        WAIT_FRAMES(2)
    END_IF
    /* the hop, onto its head */
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(6))
    ADD(LW(1), LW(6))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1B"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_MOVE2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 28, -1)
    END_SIBLING_EVENT
    IF_INT_GREATER(LW(10), 0)
        CALL(btlevtcmd_StartAC, 0)
    ELSE
        CALL(btlevtcmd_StartAC, 1)
    END_IF
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_WaitEventEnd, LW(15))
    /* he lands: the dust, the Spania's stop, his landing (the layers pile down and spring: A_1D) */
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 5, LW(0), LW(1), LW(2), FLOAT(0.7f), 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_MOVE3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1D"))
    CALL(btlevtcmd_GetResultAC, LW(7))
    CALL(btlevtcmd_AcGetOutputParam, 0, LW(8))
    CALL(patty_ac_log, PTR("Spin Hop: TimingWide, hop"), LW(10), LW(7), LW(8))
    ADD(LW(10), 1)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), 256, LW(5))
    IF_INT_NOT_EQUAL(LW(5), 1)
        PATTY_AVOID
        GOTO(80)
    END_IF
    IF_BITS_SET(LW(7), 2)
        IF_INT_GREATER_OR_EQUAL(LW(10), LW(11))
            CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        ELSE
            CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_AC_SUCCESS, LW(5))
        END_IF
        SET_VALUE(LW(9), LW(10))
        SUBTRACT(LW(9), 1)
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), LW(9), LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(80)
    END_IF
    WAIT_FRAMES(4)
    /* another hop while the timing holds and the foe stands */
    CALL(btlevtcmd_GetHp, LW(3), LW(9))
    IF_INT_GREATER(LW(9), 0)
        IF_INT_LESS(LW(10), LW(11))
            GOTO(10)
        END_IF
    END_IF
    LABEL(80)
    CALL(btlevtcmd_StopAC)
    WAIT_FRAMES(4)
    CALL_CHILD(patty_hop_home)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Top Spin: he revs his spin, faster and faster, while the gauge fills: L and R together to stop it, the higher the
 * better (PowerGaugeLv); then he whirls across the stage through every foe on the ground, a smoke trail behind him,
 * and wobbles to a stop */
static EVT_BEGIN(patty_top_spin)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_CHARGE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    /* the gauge: the least for a hit at all, then levels 2 and 3 (harder, higher) */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-2)
        SET_VALUE(LW(0), 15)
        SET_VALUE(LW(1), 45)
        SET_VALUE(LW(2), 75)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 20)
        SET_VALUE(LW(1), 50)
        SET_VALUE(LW(2), 80)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 25)
        SET_VALUE(LW(1), 55)
        SET_VALUE(LW(2), 85)
        CASE_DEFAULT
        SET_VALUE(LW(0), 30)
        SET_VALUE(LW(1), 62)
        SET_VALUE(LW(2), 90)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 0, 3, LW(0), LW(1), LW(2), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 16, 1, 0)
    WAIT_FRAMES(22)
    /* he revs, spinning faster as the gauge fills */
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        SET_VALUE(LW(8), 0)
        SET_VALUE(LW(9), 6)
        LOOP(0)
            ADD(LW(8), LW(9))
            CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, LW(8), 0)
            IF_INT_LESS(LW(9), 30) /* (faster strobed: the cards flicked edge-on, he vanished) */
                ADD(LW(9), 1)
            END_IF
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(7))
    CALL(btlevtcmd_AcGetOutputParam, 0, LW(9))
    CALL(patty_ac_log, PTR("Top Spin: PowerGaugeLv"), 0, LW(7), LW(9))
    IF_BITS_CLEAR(LW(7), 2)
        SET_VALUE(LW(9), 0)
    END_IF
    CALL(patty_spin_level, LW(9), LW(13))
    /* the whirl across: the Spania's rush, a smoke trail */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2B"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_MOVE1"), EVT_NULLPTR, 0, LW(14))
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_PATTY_SPIN_SFX, LW(14))
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    BEGIN_SIBLING_EVENT_GET_ID(LW(11))
        LOOP(0)
            CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
            CALL(evt_eff, 0, STRING("kemuri_test"), 5, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
            WAIT_FRAMES(5)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(10.0f))
    LABEL(10)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 0)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), 256, LW(5))
    IF_INT_NOT_EQUAL(LW(5), 1)
        PATTY_AVOID
        GOTO(50)
    END_IF
    CALL(evt_btl_camera_shake_h, 0, 2, 0, 6, 13)
    IF_INT_GREATER(LW(9), 0)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        /* the sign follows the gauge level it hit with (1-3: each short of full drops it a step) */
        SET_VALUE(LW(6), LW(9))
        SUBTRACT(LW(6), 3)
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), LW(6), LW(6))
        CALL(patty_sign_log, LW(9), LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    LABEL(50)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    /* past the last: he wobbles to a stop */
    CALL(btlevtcmd_StopAC)
    DELETE_EVENT(LW(11))
    DELETE_EVENT(LW(15))
    CALL(evt_snd_sfxoff, LW(14))
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_PATTY_SPIN_SFX, 0)
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2C"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_MOVE3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(34) /* (A_2C: the spin runs down, the layers wobbling and settling) */
    /* home */
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL_CHILD(portSlFriendGoHome)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Layer Toss: his rings fan out; for each shot the sight is steered onto a foe in turn (ShotTarget) and he flings
 * one ring at it, spinning flat; the last is the bun (Defense -1 for a turn); then the rings come back */
static EVT_BEGIN(patty_layer_toss)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_CHARGE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(20)
    /* the aim, held (A_3D, from where A_3A leaves the wheel): never A_3A's last frame frozen through the sight */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3D"))
    /* (the rings he flings stay off his stack until they come back: a sibling, ended with the move) */
    CALL(patty_ring_done)
    BEGIN_SIBLING_EVENT_GET_ID(LW(13))
        LOOP(0)
            CALL(patty_rings_hide)
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_PATTY_RINGS_EVT, LW(13))
    CALL(patty_counts, LW(9), LW(11))
    SET_VALUE(LW(10), 0)
    LABEL(10)
    /* the sight onto this foe */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    CALL(btlevtcmd_AcSetParamAll, LW(3), LW(4), 80, LW(0), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 8, 1, 0)
    WAIT_FRAMES(20)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(7))
    CALL(patty_ac_log, PTR("Layer Toss: ShotTarget, shot"), LW(10), LW(7), 0)
    /* the fling: one ring off his stack, spinning flat, at it (a miss: over its head and on) */
    CALL(patty_toss_shot, LW(10), LW(11), LW(9), LW(8))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3B"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_MOVE2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetPos, LW(3), LW(13), LW(14), LW(15))
    IF_BITS_CLEAR(LW(7), 2)
        ADD(LW(14), 40)
    END_IF
    CALL(patty_ring_fly, LW(8), LW(10), LW(0), LW(1), LW(2), LW(13), LW(14), LW(15), 18)
    IF_BITS_SET(LW(7), 2)
        CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(9), 256, LW(5))
        IF_INT_NOT_EQUAL(LW(5), 1)
            PATTY_AVOID
            GOTO(50)
        END_IF
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(9), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("small_star"), 3, LW(0), LW(1), LW(2), 0, -1, 0, 3, 0, 0, 0, 0)
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), LW(10), LW(6))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    LABEL(50)
    ADD(LW(10), 1)
    IF_INT_LESS(LW(10), LW(11))
        /* the next foe (round again past the last) */
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        IF_INT_EQUAL(LW(3), -1)
            CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
        END_IF
        IF_INT_NOT_EQUAL(LW(3), -1)
            /* (A_3D again, not A_3A: that folded the wheel back into his stack and fanned it out each shot) */
            CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3D"))
            WAIT_FRAMES(6)
            GOTO(10)
        END_IF
    END_IF
    /* the rings come back */
    CALL(btlevtcmd_GetUnitWork, BTL_UNIT_SELF, UW_PATTY_RINGS_EVT, LW(0))
    DELETE_EVENT(LW(0))
    CALL(patty_ring_done)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3C"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_MOVE3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(30)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* his field first strike (his hop landed on a foe): in from offstage, the spin-up, one hop onto it */
static EVT_BEGIN(patty_first_attack)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.45f)) /* (a hop that stays in the shot) */
    CALL(btlevtcmd_GetFirstAttackTarget, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    SET_VALUE(LW(12), PTR(&sFirst))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 220)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 250)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    WAIT_FRAMES(40)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 50)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -2, 0)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_CHARGE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(12)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(6))
    ADD(LW(1), LW(6))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1B"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_MOVE2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 26, -1)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 5, LW(0), LW(1), LW(2), FLOAT(0.7f), 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_HANNYA_MOVE3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    CALL_CHILD(patty_hop_home)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static EVT_BEGIN(patty_wait)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(patty_damage)
    /* (a spike counter mid-whirl ends Top Spin's event before it stops its whirl sound) */
    CALL(btlevtcmd_GetUnitWork, BTL_UNIT_SELF, UW_PATTY_SPIN_SFX, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(evt_snd_sfxoff, LW(0))
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_PATTY_SPIN_SFX, 0)
    END_IF
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    SET_VALUE(LW(10), -2)
    SET_VALUE(LW(11), 1)
    CALL_CHILD(btldefaultevt_Damage)
    RETURN
EVT_END()

static EVT_BEGIN(patty_attack)
    RETURN
EVT_END()

/* he spins in from offstage to his place */
static EVT_BEGIN(patty_entry)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 250)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    WAIT_FRAMES(40)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_SetMoveSoundDataWork, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_SUBMOVE1L"), STRING("SFX_PARTY_BATTLE_SUBMOVE1R"), 0, 6, 6, 0, 0)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 0)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(patty_init)
    CALL(btlevtcmd_SetEventWait, BTL_UNIT_SELF, PTR(patty_wait))
    CALL(btlevtcmd_SetEventAttack, BTL_UNIT_SELF, PTR(patty_attack))
    CALL(btlevtcmd_SetEventDamage, BTL_UNIT_SELF, PTR(patty_damage))
    CALL(btlevtcmd_SetEventConfusion, BTL_UNIT_SELF, PTR(btldefaultevt_Confuse))
    CALL(btlevtcmd_SetWalkSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_MOVE1L"), STRING("SFX_PARTY_BATTLE_MOVE1R"), 0, 15, 13)
    CALL(btlevtcmd_SetRunSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_MOVE1L"), STRING("SFX_PARTY_BATTLE_MOVE1R"), 0, 6, 6)
    CALL(btlevtcmd_SetJumpSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), STRING("SFX_PARTY_BATTLE_LANDING1"))
    CALL(btlevtcmd_SetEventEntry, BTL_UNIT_SELF, PTR(patty_entry))
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static EVT_BEGIN(patty_win)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
    WAIT_FRAMES(48)
    RETURN
EVT_END()

/* his Appeal: he tips his bun like a hat, it turns over twice in the air (O_1), and a sesame sparkle */
static EVT_BEGIN(patty_appeal)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("O_1"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_snd_sfxon_3d, STRING("SFX_MARIO_APPEAL1"), LW(0), LW(1), LW(2), 0)
    WAIT_FRAMES(18)
    ADD(LW(1), 48)
    CALL(evt_eff, 0, STRING("small_star"), 3, LW(0), LW(1), LW(2), 0, -1, 0, 3, 0, 0, 0, 0)
    CALL(btlevtcmd_AnimeWaitPlayComplete, BTL_UNIT_SELF, 1)
    CALL(btlevtcmd_AudienceAppeal, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static void makeWeapons(void) {
    const int r = rank();
    /* Spin Hop: 0 FP, one foe (ground or air), hops: 1/1, 1/2, 2/2 (fail/success; Normal, Super, Ultra) */
    sHop = partyWeapon_YoshiNormalAttack;
    sHop.name = "sl_pa_hop";
    sHop.description = "sl_pa_hop_h";
    sHop.acHelpMsg = "sl_pa_hop_ac";
    sHop.baseFpCost = 0;
    sHop.hpDamageFn = pattyPower;
    memset(sHop.hpDamageWork, 0, sizeof(sHop.hpDamageWork));
    sHop.hpDamageWork[0] = 1, sHop.hpDamageWork[1] = 1;
    sHop.hpDamageWork[2] = 1, sHop.hpDamageWork[3] = 2;
    sHop.hpDamageWork[4] = 2, sHop.hpDamageWork[5] = 2;
    sHop.special &= ~SPECIAL_DIMINISHING_BY_HIT; /* (Yoshi's pounds lessen by the hit: his hops don't) */
    sHop.targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_JUMPLIKE | TARGET_PROP_START_OPPOSING_SIDE;
    sHop.attackEvtScript = patty_spin_hop;
    /* Top Spin: 3 FP, every foe on the ground: by the gauge level 1/2/3/4 (missed, 1, 2, full), his rank added */
    sSpin = partyWeapon_YoshiNormalAttack;
    sSpin.name = "sl_pa_spin";
    sSpin.description = "sl_pa_spin_h";
    sSpin.acHelpMsg = "sl_pa_spin_ac";
    sSpin.baseFpCost = 3;
    sSpin.hpDamageFn = pattyLevelPower;
    memset(sSpin.hpDamageWork, 0, sizeof(sSpin.hpDamageWork));
    sSpin.hpDamageWork[0] = 1, sSpin.hpDamageWork[1] = 2;
    sSpin.hpDamageWork[2] = 3, sSpin.hpDamageWork[3] = 4;
    sSpin.targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |
                             TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_MULTIPLE;
    sSpin.targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE;
    sSpin.special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_FLIPS_SHELLED |
                    SPECIAL_UNGUARDABLE;
    sSpin.attackEvtScript = patty_top_spin;
    sSpinFull = sSpin; /* at full: Dizzy, 30% */
    sSpinFull.dizzyChance = 30;
    sSpinFull.dizzyTime = 2;
    /* Layer Toss: 4 FP, from Super, any foe, a ring a shot: 1 each (Ultra 2); a miss is a miss; no contact */
    sToss = sSpin;
    sToss.name = "sl_pa_toss";
    sToss.description = "sl_pa_toss_h";
    sToss.acHelpMsg = "sl_pa_toss_ac";
    sToss.baseFpCost = 4;
    sToss.hpDamageFn = pattyPower;
    sToss.dizzyChance = 0;
    sToss.dizzyTime = 0;
    memset(sToss.hpDamageWork, 0, sizeof(sToss.hpDamageWork));
    sToss.hpDamageWork[0] = 1, sToss.hpDamageWork[1] = 1;
    sToss.hpDamageWork[2] = 1, sToss.hpDamageWork[3] = 1;
    sToss.hpDamageWork[4] = 2, sToss.hpDamageWork[5] = 2;
    sToss.targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE;
    sToss.special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_UNGUARDABLE;
    sToss.counterResistFlags = COUNTER_RESIST_ALL;
    sToss.attackEvtScript = patty_layer_toss;
    sBun = sToss; /* the last ring, the bun: Defense -1 for a turn too */
    sBun.defChangeChance = 100;
    sBun.defChangeTime = 1;
    sBun.defChangeStrength = -1;
    /* his field first strike: one hop, 1 (Super and Ultra 2) */
    sFirst = partyWeapon_YoshiNormalAttack;
    sFirst.name = "sl_pa_hop";
    sFirst.hpDamageFn = weaponGetPowerDefault;
    memset(sFirst.hpDamageWork, 0, sizeof(sFirst.hpDamageWork));
    sFirst.hpDamageWork[0] = r >= 1 ? 2 : 1;
    sFirst.special &= ~SPECIAL_DIMINISHING_BY_HIT;
    sFirst.attackEvtScript = patty_first_attack;
}

static BattleUnitKind* pattyUnit(void) {
    const BattleDataEntry* d;
    int n = 0;
    makeWeapons();
    sParts[0] = unitdata_Party_Yoshi.parts[0];
    sParts[0].partName = "sl_name_patty";
    sParts[0].modelName = MODEL;
    sParts[0].poseTable = kBattlePoses;
    /* his size, not Yoshi's: the stack stands about 17.4 model units (the recipe's rest), 32 in battle as the
       friends are drawn (Hayzee's 16.4 -> 30): the cursor, the hit and the shadow where he is */
    sParts[0].hitBaseOffset.y = 16.0f;
    sParts[0].hitCursorBaseOffset.y = 28.0f;
    sParts[0].hitHeight = 30;
    sParts[0].shadowSize = 22;
    for (d = unitdata_Party_Yoshi.dataTable; d != NULL && d->tag != 0 && n < 15; d++) {
        sData[n] = *d;
        if (d->tag == 1) {
            sData[n].data = (void*)makeMenu;
        } else if (d->tag == 5) {
            sData[n].data = patty_appeal;
        } else if (d->tag == 6) {
            sData[n].data = portSlFriendAudienceAttack; /* (his appeal there never hit the member: a softlock) */
        } else if (d->tag == 64) {
            sData[n].data = patty_win;
        }
        n++;
    }
    sData[n].tag = 0;
    sData[n].data = NULL;
    sKind = unitdata_Party_Yoshi;
    sKind.name = "sl_name_patty";
    sKind.maxHp = 10;
    sKind.height = 32;
    sKind.width = 24;
    sKind.hitOffset[1] = 26;
    sKind.centerOffset.y = 15.0f;
    sKind.numParts = 1; /* (Yoshi's six Mini-Egg parts are his) */
    sKind.parts = sParts;
    sKind.initEventCode = patty_init;
    sKind.dataTable = sData;
    return &sKind;
}

/* ======================================================================
 * Field: Spin Ride (Yoshi's job), Hop
 * ====================================================================== */

/* Luigi's facing as a unit step on the ground */
static void facing(float* dx, float* dz) {
    MarioWork* m = marioGetPtr();
    *dx = 0.0f;
    *dz = 0.0f;
    if (m != NULL) {
        movePos(dx, dz, 1.0f, toMovedir(m->displayDirectionTarget));
    }
}

static int gapAhead(void) {
    MarioWork* m = marioGetPtr();
    if (m == NULL) {
        return 0;
    }
    {
        const float at[3] = {m->position.x, m->position.y, m->position.z};
        return portHostTargetNear(PARTY_MEMBER_YOSHI, at, GAP_REACH, NULL);
    }
}

static NpcEntry* foeAhead(void) {
    MarioWork* m = marioGetPtr();
    float dx, dz;
    if (m == NULL || gp == NULL || gp->fbatData == NULL || gp->fbatData->mode != 1) {
        return NULL;
    }
    facing(&dx, &dz);
    return portSlStrikeFind(m->position.x + dx * STRIKE_AHEAD, m->position.y, m->position.z + dz * STRIKE_AHEAD,
                            STRIKE_REACH);
}

static struct {
    NpcEntry* foe;
    Vec from, to;
    Vec scale;
    int frame;
    int step;     /* HOP_*: his own move's step */
    int air;      /* this hop's frames in the air */
    float height; /* its arc's rise over the straight line */
    float top;    /* where it ends above the floor: a foe's head (0 in place) */
} sHopWork;

static void hopStart(PartyEntry* party, NpcEntry* foe) {
    party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
    partyChgMoveMode(party, 0);
    partyChgMot(party, 0);
    party->moveSpeed = 0.0f;
    sHopWork.foe = foe;
    sHopWork.from = party->position;
    sHopWork.to = party->position;
    sHopWork.scale = party->scale;
    sHopWork.frame = 0;
    sHopWork.air = HOP_AIR_FRAMES;
    sHopWork.height = HOP_HEIGHT;
    sHopWork.top = 0.0f;
    if (foe != NULL) {
        /* onto its head, a little short of its middle on his side. He follows behind Luigi, so the way there can
           pass over Luigi: the arc grows with the distance (clear of Luigi's cap) and takes longer (12-11 clip: the
           flat hop went through Luigi and ended inside the foe, on the floor) */
        const float d = hypotf(foe->position.x - party->position.x, foe->position.z - party->position.z);
        const float back = d > 1.0f ? 0.1f * foe->width / d : 0.0f;
        sHopWork.to.x = foe->position.x - (foe->position.x - party->position.x) * back;
        sHopWork.to.z = foe->position.z - (foe->position.z - party->position.z) * back;
        sHopWork.top = foe->height > 0.0f && foe->height < 80.0f ? foe->height : 0.0f;
        sHopWork.height = HOP_HEIGHT + 0.35f * d;
        if (sHopWork.height > 60.0f) {
            sHopWork.height = 60.0f;
        }
        sHopWork.air = HOP_AIR_FRAMES + (int)(d / 8.0f);
        if (sHopWork.air > 34) {
            sHopWork.air = 34;
        }
    }
    sHopWork.step = HOP_SPIN;
    partyChgPose(party, "A_1A");
    psndSFXOn_3D("SFX_ENM_HANNYA_CHARGE1", &party->position);
    if (foe != NULL) {
        say("Hop: onto '%s'", foe->description);
    } else {
        say("Hop in place");
    }
}

static void hopEnd(PartyEntry* party) {
    party->dispOfs.y = 0.0f;
    party->scale = sHopWork.scale;
    partyChgRunMode(party, 2);
    partyChgMoveMode(party, 0);
    partyChgMot(party, 0);
    partyChgPoseId(party, 1);
    party->flags &= ~PARTY_FLAG_IS_BEING_USED;
    sHopWork.foe = NULL;
    sHopWork.step = HOP_NONE;
}

static void hopFrame(PartyEntry* party) {
    switch (sHopWork.step) {
        case HOP_SPIN:
            if (++sHopWork.frame >= HOP_SPIN_FRAMES) {
                sHopWork.frame = 0;
                sHopWork.step = HOP_AIR;
                partyChgPose(party, "A_1B");
                psndSFXOn_3D("SFX_ENM_HANNYA_MOVE2", &party->position);
            }
            break;
        case HOP_AIR: {
            const float t = (float)++sHopWork.frame / (float)sHopWork.air;
            party->dispOfs.y = sHopWork.top * t + 4.0f * sHopWork.height * t * (1.0f - t);
            if (sHopWork.foe != NULL) {
                party->position.x = sHopWork.from.x + (sHopWork.to.x - sHopWork.from.x) * t;
                party->position.z = sHopWork.from.z + (sHopWork.to.z - sHopWork.from.z) * t;
            }
            if (sHopWork.frame >= sHopWork.air) {
                /* he lands (on a foe, on its head): the game's dust, the Spania's stop, a squash; on a foe, the
                   first strike */
                party->dispOfs.y = sHopWork.top;
                effKemuriEntry(0, party->position.x, party->position.y + sHopWork.top, party->position.z, 0.0f);
                psndSFXOn_3D("SFX_ENM_HANNYA_MOVE3", &party->position);
                if (sHopWork.foe != NULL && portSlFirstStrike(sHopWork.foe, &sFirst)) {
                    say("Hop: first strike on '%s'", sHopWork.foe->description);
                }
                sHopWork.frame = 0;
                sHopWork.step = HOP_LAND;
                partyChgPose(party, "A_1C");
            }
            break;
        }
        case HOP_LAND: {
            const float t = (float)++sHopWork.frame / (float)HOP_LAND_FRAMES;
            if (sHopWork.top > 0.0f) {
                /* off its head as Mario's stomp rebounds: a little bounce back his way, down to the floor before
                   the curtain (the battle's own first strike lands on it again) */
                const float u = t > 1.0f ? 1.0f : t;
                party->dispOfs.y = sHopWork.top * (1.0f - u * u) + 4.0f * 8.0f * u * (1.0f - u);
                party->position.x = sHopWork.to.x + (sHopWork.from.x - sHopWork.to.x) * 0.3f * u;
                party->position.z = sHopWork.to.z + (sHopWork.from.z - sHopWork.to.z) * 0.3f * u;
            }
            if (sHopWork.frame >= HOP_LAND_FRAMES) {
                hopEnd(party);
                return;
            }
            break;
        }
        default:
            hopEnd(party);
            return;
    }
    partyChkGnd(party);
}

/* Luigi on his bun: higher than Yoshi's saddle, over his middle (yoshi_use set the seat this frame) */
static void seatLift(PartyEntry* party) {
    MarioWork* m = party->playerPtr;
    s32 st;
    if (m == NULL || !(party->flags & PARTY_FLAG_IS_BEING_USED)) {
        return;
    }
    st = yoshiGetStatus();
    if (party->useMotionId == 13 || st == 2 || st == 3 || st == 4) {
        m->dispOfs2.y += SEAT_LIFT;
        m->dispOfs.x = 0.0f;
        m->dispOfs.z = 0.0f;
    }
}

/* the engine's use function while he is out (the framework's slotUse calls it each frame of a use) */
static int sRideHeld; /* Yoshi hasn't joined: no ride (no flutter gap crossed early; sec. 1.3a) */

/* his ride is Yoshi's (yoshi_use on his entry): the host's job; his Hop and a held ride are his own (host_jobs.h
   portFieldHostJobRunning) */
static int pattyHostJob(const PartyEntry* party) {
    (void)party;
    return sHopWork.step == HOP_NONE && !sRideHeld;
}

static void pattyUse(PartyEntry* party) {
    if (party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) {
        MarioWork* m = marioGetPtr();
        const int script = (party->flags & PARTY_FLAG_IS_EVT_USE) != 0;
        NpcEntry* foe = script ? NULL : foeAhead();
        sRideHeld = 0;
        sHopWork.step = HOP_NONE;
        if (!script && (foe != NULL || (m != NULL && m->currMotionId == MARIO_MOTION_STAY && !gapAhead()))) {
            hopStart(party, foe);
            partyChkGnd(party);
            return;
        }
        sRideHeld = !portSlHostJobGo(PORT_SL_FRIEND_PATTY, party);
        say("Spin Ride%s%s", script ? " (a script's)" : "", sRideHeld ? ", held" : "");
    }
    if (sHopWork.step != HOP_NONE) {
        hopFrame(party);
        return;
    }
    if (sRideHeld) {
        portSlFieldHeld(party);
        return;
    }
    if (portHostRideUse(party)) {
        seatLift(party);
    }
}

static void swapped(int on) {
    makeWeapons();
    /* (no X glyph near a gap or foe: Mario's partners show none) */
    if (!on) {
        sHopWork.foe = NULL;
        sHopWork.step = HOP_NONE;
    }
    say("%s Yoshi's place (rank %d)", on ? "in" : "out of", rank());
}

/* ======================================================================
 * His words (English: the key; luigi_partners_pc.c registers them through portTrGameNoPlayAs, so each has its row
 * in port/assets/lang/<code>/luigi-patty.txt)
 * ====================================================================== */

#define PATTY_MENU "A Spania stacked like a burger.\nHe was on Luigi's adventure\ntoo. The book just forgot him."

static const char* const kText[] = {
    "sl_name_patty", "Patty",
    "sl_pa_menu", PATTY_MENU,
    "sl_pa_hop", "Spin Hop",
    "sl_pa_hop_h", "Spins up and hops onto a foe.\nTime it right to hop again.",
    "sl_pa_hop_ac", "Press <icon PAD_A 0.6 1 2 6> just as Patty\nlands!",
    "sl_pa_spin", "Top Spin",
    "sl_pa_spin_h", "Revs up and whirls through\nevery foe on the ground.",
    "sl_pa_spin_ac", "Press <icon BUTTON_L 0.6 1 2 6> and <icon BUTTON_R 0.6 1 2 6> together\nwhen the gauge is high!",
    "sl_pa_toss", "Layer Toss",
    "sl_pa_toss_h", "Flings his rings at foes. The\nlast, the bun, lowers Defense.",
    "sl_pa_toss_ac", "Steer the sight onto the foe\nwith <icon STICK 0.6 0 12 -6>!",
    /* Goombella's tattle of him (his wait NPC in tik_07: luigi_join_aurora.c's) */
    "sl_pa_tattle", "That's Patty. He's a Spania...\nstacked up like a burger?\n<k>\n<p>\nHe says he went on Luigi's\nadventure too, but Luigi's book\nnever mentions him.\n<k>\n<p>\nHe rides like Yoshi does. Walk\nand press <icon PAD_X_ON 0.5 -20 35 -10>, and he'll spin\nyou right over a gap!\n<k>",
    NULL,
};

/* the rank each sWaza row comes at, as makeMenu offers them (Spin Hop, Top Spin; Layer Toss from Super) */
static const signed char kMenuRanks[4] = {0, 0, 1, 2};

static const PortSlFriend kPatty = {
    PORT_SL_FRIEND_PATTY,
    SLOT,
    "Patty",
    MODEL,
    PATTY_MENU,
    kPoses,
    pattyUse,
    NULL,
    "S_1",
    pattyUnit,
    sWaza,
    "art/icons/patty/patty_menu.png",
    "art/icons/patty/patty_hud.png",
    10,
    0,
    kText,
    swapped,
    &sFirst, /* his hop landing on a foe: his own first strike opens the battle */
    .menuRanks = kMenuRanks,
    .hostJob = pattyHostJob,
};

const PortSlFriend* portSlFriendPatty(void) {
    return &kPatty;
}
