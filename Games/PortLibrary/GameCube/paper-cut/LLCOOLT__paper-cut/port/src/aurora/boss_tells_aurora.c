/* The other games' bosses' strikes, read from what is drawn (port/include/port/boss_tells.h). */
#include "port/boss_tells.h"
#include "port/costume.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_unit.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/effdrv.h"
#include "eff/n64/eff_magic1_n64.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TELL_GAP 0.0f /* (a lunge's stand: its front at the target's side, so a strike that barely moves still lands) */
#define TOUCH_MORE 2 /* (points newly in the target's box that make a touch) */
#define STALE 1.0e9f  /* (a group's place not evaluated since the last read) */

static const AnimationPose* poseOf(const BattleUnit* u) {
    const BattleUnitPart* part = u != NULL ? u->parts : NULL;
    return part != NULL && part->poseId >= 0 ? animPoseGetAnimPosePtr(part->poseId) : NULL;
}

static int neckOf(const BattleUnit* self);

void portBossTellsTrack(const BattleUnit* self) {
    const AnimationPose* pose = poseOf(self);
    if (pose != NULL) {
        neckOf(self); /* (its neck's end read with its points from here on, if it has one) */
    }
    {
        /* ($TTYD_BOSSTELL_GROUPS=1: its model's groups once: name, child, brother, shape, place) */
        static const void* dumped;
        const AnimationPoseData* d = pose != NULL ? animPoseGetAnimBaseDataPtr(self->parts->poseId) : NULL;
        if (d != NULL && d != dumped && getenv("TTYD_BOSSTELL_GROUPS") != NULL) {
            int g;
            dumped = d;
            for (g = 0; g < d->groupCount; g++) {
                const AnimPoseGroup* gr = &d->groups[g];
                const AnimPoseNode* nd = (const AnimPoseNode*)((const u32*)pose->nodes + gr->nodeId);
                printf("[bossgroups] %d %s child %d brother %d shape %d vis %d ssc %d at %.1f %.1f %.1f rot %.1f %.1f %.1f "
                       "scale %.2f\n",
                       g, gr->name, gr->childGroupId, gr->brotherGroupId, gr->shapeId, gr->visibilityId, gr->useSSC,
                       nd->translation.x, nd->translation.y, nd->translation.z, nd->rot1.x, nd->rot1.y, nd->rot1.z,
                       nd->scale.x);
            }
            fflush(stdout);
        }
    }
    if (pose != NULL && !(pose->flags & ANIM_POSE_FLAG_WORLD_POSITIONS)) {
        animPoseWorldPositionEvalOn(self->parts->poseId);
    }
    if (pose != NULL && !(pose->flags & ANIM_POSE_FLAG_WORLD_MATRICES)) {
        animPoseWorldMatrixEvalOn(self->parts->poseId); /* (its shapes' places: their vertices, as drawn) */
    }
}

/* Its joints as last evaluated: read once a frame into here, and the pose's own buffer (its boss's alone: nothing
 * else reads these models' places) marked stale after, so a group the evaluation skips (hidden, or under a hidden
 * one) is left out instead of read at a place it once had */
static struct {
    const BattleUnit* unit;
    unsigned frame;
    int n;
    float p[TELLS_JOINTS][3];
    unsigned char ok[TELLS_JOINTS];
} sJ;

/* the highest it has reached over its own place, this fight (its unit) */
static struct {
    const BattleUnit* unit;
    float top;
} sSeen;

#define TALL 190.0f /* (over its place: mode 8's zoom 200 two-shot loses it above this) */

int portBossTall(const BattleUnit* self) {
    return self != NULL && sSeen.unit == self && sSeen.top > TALL;
}

int gPortBossTellsShapes; /* (the last read: 1 its shapes' vertices, 0 its groups' origins; the trace's) */

/* the bite's neck (portBossBitePlan): its pose, its chain's joints (tail end first), its end's group and its place */
#define NECK_MAX 64
#define NECK_BENT 18 /* (the joints bent: the last of its chain, the neck) */
static struct {
    const AnimationPose* pose;
    int chain[NECK_MAX], n;
    float rad; /* each bent joint's */
    int group; /* its chain's end (the head's joint): its place read with the rest */
    const BattleUnit* unit;
    float at[2];
} sHead = {NULL, {0}, 0, 0.0f, -1, NULL, {0.0f, 0.0f}};

#define PER_SHAPE 8 /* (vertices read of each drawn shape: spread over it) */

/* a point read into slot k, if it's in its reach (else a place its buffer held before it was ever evaluated) */
static void keep(const BattleUnit* self, int k, float x, float y, float z) {
    if (k < 0 || k >= TELLS_JOINTS || fabsf(x - self->position.x) >= 600.0f || fabsf(z - self->position.z) >= 600.0f ||
        y <= self->position.y - 200.0f || y >= self->position.y + 800.0f) {
        return;
    }
    sJ.p[k][0] = x, sJ.p[k][1] = y, sJ.p[k][2] = z;
    sJ.ok[k] = 1;
    if (k >= sJ.n) {
        sJ.n = k + 1;
    }
    if (y - self->position.y > sSeen.top) {
        sSeen.top = y - self->position.y;
    }
}

static void fetch(const BattleUnit* self) {
    AnimationPose* pose = (AnimationPose*)poseOf(self);
    const AnimationPoseData* data;
    int i, k;
    if (self == NULL) {
        sJ.n = 0;
        return;
    }
    if (sJ.unit == self && sJ.frame == gp->retraceCount) {
        return;
    }
    if (sSeen.unit != self) {
        sSeen.unit = self;
        sSeen.top = 0.0f;
    }
    sJ.unit = self;
    sJ.frame = gp->retraceCount;
    for (i = 0; i < sJ.n; i++) {
        sJ.ok[i] = 0;
    }
    sJ.n = 0;
    if (pose == NULL || pose->disableDraw) {
        return;
    }
    data = animPoseGetAnimBaseDataPtr(self->parts->poseId);
    /* its drawn shapes: a few vertices of each group evaluated this frame (a paper model's flip-book parts, shown and
       hidden, are its motion: their own outline, not their group's origin, is what reaches the target) */
    if ((pose->flags & ANIM_POSE_FLAG_WORLD_MATRICES) && pose->worldMatrices != NULL && *pose->worldMatrices != NULL &&
        data != NULL && data->groups != NULL && data->shapes != NULL && pose->bufferVtxPos != NULL) {
        Mtx* m = *pose->worldMatrices;
        const int groups = pose->numWorldMatrices < data->groupCount ? pose->numWorldMatrices : data->groupCount;
        for (i = 0; i < groups; i++) {
            const int sh = data->groups[i].shapeId;
            /* (a matrix never filled: its buffer as allocated, all zero, or stale since the last read) */
            if (m[i][0][3] != STALE && (m[i][0][0] != 0.0f || m[i][1][1] != 0.0f || m[i][2][2] != 0.0f) && sh >= 0 &&
                sh < data->shapeCount) {
                const AnimPoseShape* shape = &data->shapes[sh];
                const int count = shape->vtxPos.count;
                for (k = 0; k < count && k < PER_SHAPE * 64; k += count > PER_SHAPE ? count / PER_SHAPE : 1) {
                    const int v = shape->vtxPos.first + k;
                    const Vec* q;
                    if (v < 0 || (u32)v >= data->bufferPosNum) {
                        break;
                    }
                    q = &pose->bufferVtxPos[v];
                    keep(self, v % TELLS_JOINTS, m[i][0][0] * q->x + m[i][0][1] * q->y + m[i][0][2] * q->z + m[i][0][3],
                         m[i][1][0] * q->x + m[i][1][1] * q->y + m[i][1][2] * q->z + m[i][1][3],
                         m[i][2][0] * q->x + m[i][2][1] * q->y + m[i][2][2] * q->z + m[i][2][3]);
                }
            }
            if (i == sHead.group && m[i][0][3] != STALE && (m[i][0][0] != 0.0f || m[i][1][1] != 0.0f)) {
                sHead.unit = self; /* (its head, as drawn: the bite's) */
                sHead.at[0] = m[i][0][3], sHead.at[1] = m[i][1][3];
            }
            m[i][0][3] = STALE;
        }
    }
    gPortBossTellsShapes = sJ.n > 0;
    /* (and its groups' origins, where no shape was read) */
    if (sJ.n == 0 && (pose->flags & ANIM_POSE_FLAG_WORLD_POSITIONS) && pose->worldPositions != NULL &&
        *pose->worldPositions != NULL) {
        Vec* p = *pose->worldPositions;
        for (i = 0; i < pose->numWorldPositions && i < TELLS_JOINTS; i++) {
            if (p[i].x != STALE && (p[i].x != 0.0f || p[i].y != 0.0f || p[i].z != 0.0f)) {
                keep(self, i, p[i].x, p[i].y, p[i].z);
            }
        }
    }
    if ((pose->flags & ANIM_POSE_FLAG_WORLD_POSITIONS) && pose->worldPositions != NULL && *pose->worldPositions != NULL) {
        Vec* p = *pose->worldPositions;
        for (i = 0; i < pose->numWorldPositions; i++) {
            p[i].x = STALE;
        }
    }
}

int portBossJoints(const BattleUnit* self, float (*out)[3], int max) {
    int i, n = 0;
    fetch(self);
    for (i = 0; i < sJ.n && n < max; i++) {
        if (sJ.ok[i]) {
            out[n][0] = sJ.p[i][0], out[n][1] = sJ.p[i][1], out[n][2] = sJ.p[i][2];
            n++;
        }
    }
    return n;
}

int portBossJointsNow(const BattleUnit* self, float dir, float* low, float* high, float* lead) {
    int i, n = 0;
    fetch(self);
    for (i = 0; i < sJ.n; i++) {
        float f;
        if (!sJ.ok[i]) {
            continue;
        }
        f = dir * (sJ.p[i][0] - self->position.x);
        if (n == 0 || sJ.p[i][1] < *low) {
            *low = sJ.p[i][1];
        }
        if (n == 0 || sJ.p[i][1] > *high) {
            *high = sJ.p[i][1];
        }
        if (n == 0 || f > *lead) {
            *lead = f;
        }
        n++;
    }
    return n;
}

/* how many of its points are inside target's box (a little round it) */
static int touching(const BattleUnit* self, const BattleUnit* target) {
    float halfW, top;
    int i, n = 0;
    if (target == NULL) {
        return 0;
    }
    fetch(self);
    halfW = (float)target->width * target->sizeMultiplier * 0.5f + 6.0f;
    top = target->position.y + (float)target->height * target->sizeMultiplier + 8.0f;
    for (i = 0; i < sJ.n; i++) {
        if (sJ.ok[i] && fabsf(sJ.p[i][0] - target->position.x) <= halfW && sJ.p[i][1] >= target->position.y - 4.0f &&
            sJ.p[i][1] <= top) {
            n++;
        }
    }
    return n;
}

/* each joint's start (the first frame it is read) */
static void starts(BossStrike* s) {
    int i;
    for (i = 0; i < sJ.n; i++) {
        if (sJ.ok[i] && !s->had[i]) {
            s->had[i] = 1;
            s->y0[i] = sJ.p[i][1];
            s->x0[i] = sJ.p[i][0];
        }
    }
}

/* how far its highest-risen joint is over its own start now */
static float risen(const BossStrike* s) {
    float up = 0.0f;
    int i;
    for (i = 0; i < sJ.n; i++) {
        if (sJ.ok[i] && s->had[i] && sJ.p[i][1] - s->y0[i] > up) {
            up = sJ.p[i][1] - s->y0[i];
        }
    }
    return up;
}

float portBossRiser(const BossStrike* s, const BattleUnit* self, float* ahead) {
    float up = 0.0f;
    int i;
    *ahead = 0.0f;
    for (i = 0; i < sJ.n && self != NULL; i++) {
        if (sJ.ok[i] && s->had[i] && sJ.p[i][1] - s->y0[i] > up) {
            up = sJ.p[i][1] - s->y0[i];
            *ahead = s->dir * (sJ.p[i][0] - self->position.x);
        }
    }
    return up;
}

/* how far its joint moved furthest toward its target (from its own start) is now: a still part (a tail, a prop,
 * a group the model never moves) can't hide the swing */
static float reached(const BossStrike* s) {
    float r = 0.0f;
    int i, n = 0;
    for (i = 0; i < sJ.n; i++) {
        if (sJ.ok[i] && s->had[i]) {
            const float d = s->dir * (sJ.p[i][0] - s->x0[i]);
            if (n == 0 || d > r) {
                r = d;
            }
            n++;
        }
    }
    return r;
}

static void firstRead(BossStrike* s, const BattleUnit* self, const BattleUnit* target, float lead, float high) {
    s->seen = 1;
    s->high0 = s->highMax = high;
    s->leadMin = s->leadMax = lead;
    s->touching0 = touching(self, target);
    starts(s);
}

void portBossStrikeBegin(BossStrike* s, const BattleUnit* self, const BattleUnit* target, int kind) {
    float low = 0.0f, high = 0.0f, lead = 0.0f;
    int i;
    s->kind = kind;
    s->frames = 0;
    s->seen = 0;
    s->touching0 = 0;
    s->leadMin = s->leadMax = 0.0f;
    s->upMax = 0.0f;
    s->above = 0;
    s->dir = target != NULL && self != NULL && target->position.x > self->position.x ? 1.0f : -1.0f;
    for (i = 0; i < TELLS_JOINTS; i++) {
        s->had[i] = 0;
    }
    if (self != NULL && portBossJointsNow(self, s->dir, &low, &high, &lead) > 0) {
        firstRead(s, self, target, lead, high);
    }
}

int portBossStrikeContact(BossStrike* s, const BattleUnit* self, const BattleUnit* target) {
    float low = 0.0f, high = 0.0f, lead = 0.0f, up, reach, near;
    int in, rising = 0, landed;
    s->frames++;
    if (self == NULL || portBossJointsNow(self, s->dir, &low, &high, &lead) == 0) {
        return 0;
    }
    if (!s->seen) {
        firstRead(s, self, target, lead, high); /* (its first frame read: the strike counts from here) */
        s->leadMin = s->leadMax = 0.0f;
        return 0;
    }
    starts(s);
    up = risen(s);
    reach = reached(s);
    if (high > s->highMax) {
        s->highMax = high;
    }
    if (up > s->upMax) {
        s->upMax = up;
        rising = 1;
    }
    /* a landing: up (its own leap, or its unit's) and back down near where it began; each joint against its own
       start, or its top against its top's (a squash on landing lifts a joint or two while its top is down) */
    near = s->upMax * 0.15f + 3.0f;
    if (s->kind == BOSS_STRIKE_STOMP && target != NULL && (float)target->height * target->sizeMultiplier > near) {
        near = (float)target->height * target->sizeMultiplier; /* (a stomp from where its target stands: its head) */
    }
    landed = !rising && ((s->upMax >= near + 10.0f && up <= near) ||
                         (s->highMax - s->high0 >= near + 10.0f && high - s->high0 <= near && high < s->highMax - 10.0f));
    /* the touch: more of it pushed into the target's box than the least there since it began (one that stands
       with its front against the target, as a lunge's stand puts it, touches as its strike goes in) */
    in = touching(self, target);
    if (in < s->touching0) {
        s->touching0 = in;
    }
    in = in >= s->touching0 + TOUCH_MORE;
    switch (s->kind) {
        case BOSS_STRIKE_STOMP:
        case BOSS_STRIKE_LAND:
            if (s->kind == BOSS_STRIKE_STOMP && target != NULL) {
                /* (its unit carried onto the head: all of it over the head, then down to it) */
                const float head = target->position.y + (float)target->height * target->sizeMultiplier;
                if (low > head + 10.0f) {
                    s->above = 1;
                } else if (s->above && low <= head + 6.0f) { /* (its feet on the head: a little over its top) */
                    return 1;
                }
            }
            return landed;
        case BOSS_STRIKE_AREA:
            /* (a move on everyone: its body on the first one, or its leap's landing) */
            return in || (landed && s->upMax >= 40.0f);
        default:
            if (in) {
                return 1;
            }
            if (landed && s->upMax >= 40.0f) {
                return 1; /* (a lunge its animation leaps into: Royal Charge's) */
            }
            /* the swing's end: its reach drawn back, thrown forward again and now falling back */
            if (reach < s->leadMin) {
                s->leadMin = s->leadMax = reach;
                return 0;
            }
            if (reach > s->leadMax) {
                s->leadMax = reach;
                return 0;
            }
            return s->leadMax - s->leadMin >= 4.0f && reach <= s->leadMax - 1.5f;
    }
}

float portBossStandOff(const BattleUnit* self, const BattleUnit* target) {
    float low = 0.0f, high = 0.0f, lead = 0.0f, dir;
    float half;
    if (self == NULL || target == NULL) {
        return self != NULL ? self->position.x : 0.0f;
    }
    dir = target->position.x > self->position.x ? 1.0f : -1.0f;
    if (portBossJointsNow(self, dir, &low, &high, &lead) == 0 || lead < 0.0f) {
        lead = (float)self->width * self->sizeMultiplier * 0.5f;
    }
    if (lead > 150.0f) {
        lead = 150.0f;
    }
    half = (float)target->width * target->sizeMultiplier * 0.5f;
    return target->position.x - dir * (half + TELL_GAP + lead);
}

#define LEAP_ROOM 240.0f /* (a leap's top over its start: Megasparkle Goomba's, the highest, 190, and its head) */
void portBossShot(const BattleUnit* self, const BattleUnit* target, int leap) {
    static float j[TELLS_JOINTS][3];
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    float minX, maxX, bottom, top, t;
    int i, n;
    if (self == NULL) {
        return;
    }
    n = portBossJoints(self, j, TELLS_JOINTS);
    minX = maxX = self->position.x;
    bottom = self->position.y;
    top = self->position.y + (float)self->height * self->sizeMultiplier;
    for (i = 0; i < n; i++) {
        minX = j[i][0] < minX ? j[i][0] : minX;
        maxX = j[i][0] > maxX ? j[i][0] : maxX;
        bottom = j[i][1] < bottom ? j[i][1] : bottom;
        top = j[i][1] > top ? j[i][1] : top;
    }
    if (target != NULL) {
        const float w = (float)target->width * target->sizeMultiplier * 0.5f;
        minX = target->position.x - w < minX ? target->position.x - w : minX;
        maxX = target->position.x + w > maxX ? target->position.x + w : maxX;
        bottom = target->position.y < bottom ? target->position.y : bottom;
    }
    if (leap == 1) {
        top += LEAP_ROOM;
    }
    if (sSeen.unit == self && self->position.y + sSeen.top > top) {
        top = self->position.y + sSeen.top; /* (its highest yet: a leap it has shown) */
    }
    bottom = bottom > 0.0f ? 0.0f : bottom;
    t = (float)tan((cam != NULL && cam->fovY > 1.0f ? cam->fovY : 25.0f) * 3.14159265f / 360.0f);
    /* (the default view: from z 750 at y 110 onto y 60; its half-height there 750 t, 4:3 wide) */
    if (leap == 0 && top <= 60.0f + 750.0f * t - 15.0f && bottom >= 60.0f - 750.0f * t &&
        maxX <= 750.0f * t * 1.25f - 20.0f && minX >= -750.0f * t * 1.25f + 20.0f) {
        btl_camera_set_mode(0, 0);
        btl_camera_set_moveSpeedLv(0, 2);
        return;
    }
    /* (one that doesn't fit: no further back than the theatre's frame fills the screen, the default view's distance,
       and from there no other place: off its middle, or further back, the dark round the theatre shows; the rest
       leaves the frame by its own animation, as Megasparkle Goomba's leap off the top does in Sticker Star) */
    btl_camera_set_mode(0, 0);
    btl_camera_set_moveSpeedLv(0, 2);
    printf("[bossshot] the default view (the theatre's frame): its joints %.0f..%.0f wide, %.0f..%.0f high%s\n", minX, maxX,
           bottom, top, leap == 1 ? " (its leap's room kept)" : leap ? " (its highest yet)" : "");
    fflush(stdout);
}

EffectWork* portEffWork(void); /* effdrv.c */

int portBossMagicIn(const BattleUnit* target) {
    const EffectWork* ew = portEffWork();
    float halfW, top;
    int i;
    if (target == NULL || ew == NULL) {
        return 0;
    }
    halfW = (float)target->width * target->sizeMultiplier * 0.5f + 10.0f;
    top = target->position.y + (float)target->height * target->sizeMultiplier + 10.0f;
    for (i = 0; i < ew->count; i++) {
        const EffectEntry* e = &ew->entries[i];
        if ((e->flags & EFFECT_FLAG_IN_USE) && e->userdata != NULL && e->type != NULL &&
            strcmp(e->type, "Magic1N64") == 0) {
            const EffMagic1N64Work* w = (const EffMagic1N64Work*)e->userdata;
            if (fabsf(w->position.x - target->position.x) <= halfW && w->position.y >= target->position.y - 6.0f &&
                w->position.y <= top) {
                return 1;
            }
        }
    }
    return 0;
}

static int bendHook(const AnimationPose* pose, s32 groupId, f32* rad) {
    int i;
    if (pose != sHead.pose || sHead.rad == 0.0f) {
        return 0;
    }
    for (i = sHead.n - NECK_BENT; i < sHead.n; i++) {
        if (i >= 0 && sHead.chain[i] == groupId) {
            *rad = sHead.rad;
            return 1;
        }
    }
    return 0;
}

extern int (*gPortPoseJointBend)(const AnimationPose* pose, s32 groupId, f32* rad);

/* its longest chain of "joint" groups, each the next's parent (tail end first); 0: none long enough */
/* the first group with a shape at or under g (its brothers too); inHed: only under a group named HED */
static int shapeUnder(const AnimationPoseData* d, int g, int inHed) {
    int depth = 0;
    for (; g >= 0 && g < d->groupCount && depth < 512; g = d->groups[g].brotherGroupId, depth++) {
        const int hed = !inHed || strcmp(d->groups[g].name, "HED") == 0;
        int r;
        if (hed && d->groups[g].shapeId >= 0) {
            return g;
        }
        r = shapeUnder(d, d->groups[g].childGroupId, hed ? 0 : 1);
        if (r >= 0) {
            return r;
        }
    }
    return -1;
}

static int neckOf(const BattleUnit* self) {
    const AnimationPose* pose = poseOf(self);
    const AnimationPoseData* d = pose != NULL ? animPoseGetAnimBaseDataPtr(self->parts->poseId) : NULL;
    int g, best = 0, bestStart = -1;
    if (d == NULL || d->groups == NULL) {
        return 0;
    }
    if (sHead.pose == pose && sHead.n > 0) {
        return sHead.n;
    }
    for (g = 0; g < d->groupCount; g++) {
        int c = g, len = 0;
        if (strncmp(d->groups[g].name, "joint", 5) != 0) {
            continue;
        }
        while (c >= 0 && c < d->groupCount && strncmp(d->groups[c].name, "joint", 5) == 0 && len < NECK_MAX) {
            len++;
            c = d->groups[c].childGroupId;
        }
        if (len > best) {
            best = len;
            bestStart = g;
        }
    }
    if (best < NECK_BENT + 2) {
        return 0;
    }
    sHead.pose = pose;
    sHead.n = 0;
    for (g = bestStart; g >= 0 && sHead.n < best; g = d->groups[g].childGroupId) {
        sHead.chain[sHead.n++] = g;
    }
    /* (its head: a drawn part under the neck's end, its HED group's if it has one; a joint's own place isn't kept) */
    sHead.group = shapeUnder(d, d->groups[sHead.chain[sHead.n - 1]].childGroupId, 1);
    if (sHead.group < 0) {
        sHead.group = shapeUnder(d, d->groups[sHead.chain[sHead.n - 1]].childGroupId, 0);
    }
    if (sHead.group < 0) {
        sHead.n = 0;
        return 0;
    }
    sHead.rad = 0.0f;
    sHead.unit = NULL;
    gPortPoseJointBend = bendHook;
    return sHead.n;
}

/* its neck's end in its model's own space with each bent joint at rad: 0 if not read */
static int headModel(const BattleUnit* self, float rad, float out[2]) {
    static Mtx m[512];
    Mtx id;
    const float keep = sHead.rad;
    int n;
    PSMTXIdentity(id);
    sHead.rad = rad;
    n = portAnimPoseGroupMatrices(self->parts->poseId, id, m, 512);
    sHead.rad = keep;
    if (n <= sHead.group) {
        return 0;
    }
    out[0] = m[sHead.group][0][3], out[1] = m[sHead.group][1][3];
    return 1;
}

int portBossBitePlan(const BattleUnit* self, const BattleUnit* target, float* standX, float* deg) {
    float m0[2], m[2], kx, ky, want;
    int step, sign;
    if (self == NULL || target == NULL || neckOf(self) == 0) {
        return 0;
    }
    fetch(self);
    if (sHead.unit != self || !headModel(self, 0.0f, m0) || fabsf(m0[0]) < 1.0f || fabsf(m0[1]) < 1.0f) {
        return 0;
    }
    /* (model to world: its draw's scale and the way it faces, from its head's own place as drawn, unbent) */
    kx = (sHead.at[0] - self->position.x) / m0[0];
    ky = (sHead.at[1] - self->position.y) / m0[1];
    /* (the head's joint down to a little over the target's middle: the jaw on its head) */
    want = target->position.y + (float)target->height * target->sizeMultiplier * 0.75f;
    /* (the least bend either way that brings it down with its head still ahead of it: not curled back over itself) */
    for (step = 1; step <= 18; step++) {
        for (sign = -1; sign <= 1; sign += 2) {
            const float d = (float)(sign * step) * 10.0f;
            if (!headModel(self, d * 3.14159265f / 180.0f / NECK_BENT, m)) {
                return 0;
            }
            if (self->position.y + ky * m[1] <= want && m[0] * m0[0] > 0.0f && fabsf(m[0]) >= fabsf(m0[0]) * 0.5f) {
                *deg = d;
                *standX = target->position.x - kx * m[0];
                printf("[bossbite] %d joints, bent %.0f degrees: the head from %.0f down to %.0f (the target's %.0f), "
                       "standing at %.0f\n",
                       sHead.n, d, sHead.at[1], self->position.y + ky * m[1], want, *standX);
                fflush(stdout);
                return 1;
            }
        }
    }
    printf("[bossbite] %d joints: no bend brings the head down to %.0f\n", sHead.n, want);
    fflush(stdout);
    return 0;
}

void portBossBend(const BattleUnit* self, float deg) {
    if (self != NULL && neckOf(self) > 0) {
        sHead.rad = deg * 3.14159265f / 180.0f / NECK_BENT;
    }
}

float portBossBendNow(const BattleUnit* self) {
    return self != NULL && sHead.pose == poseOf(self) ? sHead.rad * NECK_BENT * 180.0f / 3.14159265f : 0.0f;
}

static int sRefightUp;

void portBossRefightSet(const char* boss, int chapter) {
    const PouchData* p = pouchGetPtr();
    const int point = 4 + 2 * (chapter > 0 ? chapter : 1);
    const int level = p != NULL ? p->level : 1;
    sRefightUp = level > point ? (level - point + 2) / 4 : 0;
    if (sRefightUp > 6) {
        sRefightUp = 6;
    }
    printf("[bossrefight] %s (after chapter %d, Mario's level there %d): Mario level %d, its moves %+d\n",
           boss != NULL ? boss : "?", chapter, point, level, sRefightUp);
    fflush(stdout);
}

int portBossRefightPower(BattleUnit* attacker, BattleWeapon* weapon, BattleUnit* target, BattleUnitPart* part) {
    (void)attacker, (void)target, (void)part;
    return weapon != NULL ? weapon->hpDamageWork[0] + (weapon->hpDamageWork[0] > 0 ? sRefightUp : 0) : 0;
}
