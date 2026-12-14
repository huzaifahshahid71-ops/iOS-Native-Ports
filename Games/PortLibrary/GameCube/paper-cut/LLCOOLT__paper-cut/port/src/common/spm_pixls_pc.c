/* Super Paper Mario's Pixls beside Mario (port/include/port/spm.h, a Lab "spm_pixls"): the Pixl the player picks
 * (the setting "spm_pixl", the Start menu's Link Super Paper Mario form) floats after Mario in the field, drawn from
 * the player's own linked disc's model (spm_models_pc.c portSpmModelInstall: read, checked, handed to the game under
 * a name of ours) by the game's own animation driver. It follows as in Super Paper Mario (followPlace: 69 behind
 * Mario's facing and 10 up for Mario, more as he speeds up; Tippi and Tiptron nearer and higher), at SPM's speeds,
 * facing the way it moves; standing still it hovers (S_1), moving it flies (W_1, R_1 when fast). Hidden in battle, through long
 * scenes (Mario's controls off for over a second and a half: back at his side when they return), and with the Lab
 * off or nothing linked, and while the Pixl party is on (spm_pixl_party_pc.c: the Pixls are the partners then, so
 * this one steps aside and no Pixl shows twice). Tippi joins in on Goombella's field Tattle: she floats over to the one being tattled
 * (party_kuribo.c calls portSpmPixlTattle) and talks there (T_1) while Goombella speaks, then comes back. The words
 * are the game's own Tattle; nothing new is written.
 *
 * Who's who on the disc (US, checked on a real extraction; the files' names, nothing else): FRY_* are the Pixls. */
#include "port/ap_native.h"
#include "port/spm.h"
#include "port/house_light.h"
#include "port/ss_kersti.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "driver/animdrv.h"
#include "driver/dispdrv.h"
#include "mario/mario.h"
#include "mario/mario_sbr.h" /* toMovedir */
#include "mario/mariost.h"
#include "port/costume.h"
#include "port/luigi.h" /* portPlayAs */
#include "port/labs.h"
#include "port/settings.h"
#include "system.h"
#include <dolphin/mtx.h>
#include "port/platform.h"

#define HIDE_AFTER 90     /* frames of a scene (controls off) before it hides */
#define TATTLE_FRAMES 300 /* how long Tippi stays by the one tattled (Goombella's message is up meanwhile) */
#define FIELD_SCALE 2.0f  /* every field model's draw scale (npcdrv.c) */
#define TATTLE_ABOVE 62.0f /* over the one tattled: by its head */
#define FAR 500.0f        /* never further than this from its place (as in SPM) */

/* Super Paper Mario's follow (fairy.c; Tippi and Tiptron: guide.c, the same
 * speeds), per who Mario is (Mario, Peach, Bowser, Luigi): behind Mario's facing by back + g
 * (g grows with his speed: trailFor) and up over his feet. World units, which TTYD and SPM share (Mario's box is
 * 20 x 37 here, 20 x 39 there); no bob of its own (SPM's comes from the model's own S_1). */
static void followPlace(int which, float* back, float* up) {
    static const float kCharBack[4] = {14.0f, 18.0f, 36.0f, 14.0f}; /* (Tippi's: the same) */
    static const float kCharUp[4] = {10.0f, 12.5f, 20.0f, 12.5f};
    static const float kGuideUp[4] = {26.0f, 35.0f, 55.0f, 30.0f};
    int c;
    switch (portPlayAs()) {
    case PORT_PLAY_AS_PEACH:
        c = 1;
        break;
    case PORT_PLAY_AS_BOWSER:
        c = 2;
        break;
    case PORT_PLAY_AS_LUIGI:
        c = 3;
        break;
    default:
        c = 0; /* (Mario, and whoever Mario stands in for) */
        break;
    }
    if (which == 1 || which == 13) { /* Tippi, Tiptron: the guide's own place, nearer and higher */
        *back = 12.5f + 10.0f + kCharBack[c];
        *up = 10.0f + kGuideUp[c];
    } else {
        *back = 15.0f + 40.0f + kCharBack[c]; /* Mario: 69 */
        *up = kCharUp[c];                     /* Mario: 10 */
    }
}

/* the extra trail g's target: 0 standing, his speed when slow, 4 x his walk (or run) speed moving, at
 * most 12; g eases toward it by 0.3 a frame */
static float trailFor(const MarioWork* m) {
    const float v = m->baseSpeed;
    float g;
    if (v <= 0.1f) {
        return 0.0f;
    }
    if (v <= 1.0f) {
        return v;
    }
    g = 4.0f * (v > m->baseWalkSpeed + 0.5f ? m->baseDashSpeed : m->baseWalkSpeed);
    return g > 12.0f ? 12.0f : g;
}

/* its speed across toward its place: d the distance, v0 Mario's run speed + 0.1 */
static float speedAcross(float d, float v0, int marioMoving) {
    if (d >= 350.0f) {
        return 15.0f;
    }
    if (d >= 250.0f) {
        return v0 + (15.0f - v0) * (d - 250.0f) / 100.0f;
    }
    if (!marioMoving && d < 50.0f) {
        return 0.5f + (v0 - 0.5f) * (d - 0.5f) / 49.5f; /* (Mario standing: it slows as it arrives) */
    }
    return v0;
}

/* and its speed up or down (dy: the height to go) */
static float speedUp(float dy) {
    if (dy < 1.0f) {
        return 0.5f;
    }
    if (dy < 50.0f) {
        return 0.5f + 3.5f * (dy - 1.0f) / 49.0f;
    }
    if (dy < 100.0f) {
        return 4.0f;
    }
    if (dy < 250.0f) {
        return 4.0f + 11.0f * (dy - 100.0f) / 150.0f;
    }
    return 15.0f;
}


static const struct {
    const char* name;
    const char* file;
} kPixls[PORT_SPM_PIXLS] = {
    {"Tippi", "FRY_infom"},   {"Thoreau", "FRY_throw"}, {"Boomer", "FRY_bakudan"}, {"Slim", "FRY_slit"},
    {"Thudley", "FRY_hipat"}, {"Carrie", "FRY_move"},   {"Fleep", "FRY_mekri"},    {"Cudge", "FRY_hummr"},
    {"Dottie", "FRY_mini"},   {"Barry", "FRY_count"},   {"Dashell", "FRY_dash"},   {"Piccolo", "FRY_pkyrn"},
    {"Tiptron", "FRY_info2"},
};

static struct {
    int which;        /* the Pixl drawn (1..), 0 none */
    int failed;       /* the Pixl that couldn't be given to the game (not tried again) */
    char as[80];      /* its model, as the game loads it */
    int pose;         /* + 1, 0 none */
    char anim[16];    /* its animation now */
    int placed;       /* 0: put at its place on the next frame (a new room, back from a scene) */
    float g;          /* SPM's speed-dependent extra trail (trailFor) */
    Vec at;           /* where it is */
    float face;       /* 1 or -1 */
    unsigned shown;   /* (the frame it was stepped) */
    unsigned frame;
    int ctrlOff;      /* frames Mario's controls have been off */
    int tattle;       /* frames left by the one tattled */
    const float* tattleOf; /* its position (its NPC entry's: the NPC table is the game's, never freed) */
} s = {0, 0, "", 0, "", 0, 0.0f, {0}, 1.0f};

/* (its name as the linked disc's own text has it, else ours: spm_pixl_party_pc.c) */
const char* portSpmPixlName(int i) {
    const char* disc = portSpmPixlDiscName(i);
    return disc != NULL ? disc : i >= 1 && i <= PORT_SPM_PIXLS ? kPixls[i - 1].name : "";
}

static int poseOurs(void) {
    AnimationPose* p;
    if (s.pose == 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(s.pose - 1);
    return p != NULL && (p->flags & ANIM_POSE_FLAG_USED) &&
           strcmp(animPoseGetAnimBaseDataPtr(s.pose - 1)->fileName, s.as) == 0;
}

static void drop(void) {
    if (poseOurs()) {
        animPoseRelease(s.pose - 1);
    }
    s.pose = 0;
    s.which = 0;
    s.anim[0] = '\0';
}

static void disp(CameraId camId, void* param) {
    Mtx m, t;
    int xlu;
    (void)camId;
    (void)param;
    if (!poseOurs()) {
        return;
    }
    PSMTXScale(m, s.face, 1.0f, 1.0f);
    PSMTXTrans(t, s.at.x, s.at.y, s.at.z);
    PSMTXConcat(t, m, m);
    portPoseLitLikeMario(s.pose - 1); /* (in a house with him: lit, not blended away) */
    /* as the game draws a field model (npcdrv.c): the three passes, at its field scale */
    for (xlu = 1; xlu <= 3; xlu++) {
        animPoseDrawMtx(s.pose - 1, m, xlu, 0.0f, FIELD_SCALE);
    }
}

/* its animation: the first of names it has */
static void play(const char* a, const char* b) {
    AnimationPoseData* d = animPoseGetAnimBaseDataPtr(s.pose - 1);
    const char* want = portCosmeticFindAnim(d, a) != NULL ? a : portCosmeticFindAnim(d, b) != NULL ? b : NULL;
    if (want != NULL && strcmp(want, s.anim) != 0) {
        portSpmPixlSetAnim(s.pose - 1, want, 1.0f, 1); /* (its loops slowed, one going on from the other) */
        snprintf(s.anim, sizeof(s.anim), "%s", want);
    }
}

void portSpmPixlTattle(const float* xyz) {
    portSsKerstiTattle(xyz); /* (Kersti floats over too: ss_kersti_pc.c) */
    if (portSpmPixlPartyTattle(xyz)) {
        return; /* (Tippi in Goombella's own place, the Pixl party: spm_pixl_party_pc.c) */
    }
    if (xyz == NULL || s.which != 1 || !poseOurs()) {
        return; /* (Tippi only, and only while she's out) */
    }
    s.tattle = TATTLE_FRAMES;
    s.tattleOf = xyz; /* (the NPC's own position, read each frame: it may walk about while it's told of) */
    printf("[spm] Pixl Tippi: over to the one tattled (%.0f, %.0f, %.0f)\n", xyz[0], xyz[1], xyz[2]);
    fflush(stdout);
}

void portSpmPixlsFrame(void) {
    const int* pick = (portSpmPixlDeclare(), portSettingsFind("spm_pixl"));
    MarioWork* mario;
    /* (folded into the Pixl party when that is on: every Pixl is then in a partner's place, none beside it twice) */
    /* (a Paper Cut Archipelago slot's file: only a Pixl the slot has found) */
    const int want = pick != NULL && portLabOn("spm_pixls") && portSpmLinked() && !portSpmPixlPartyOn() &&
                             !portPcApLocked(PORT_PCAP_PIXL, *pick)
                         ? *pick
                         : 0;
    Vec target, v, step;
    float k;
    if (want != s.which) {
        drop();
    }
    /* (not before a map is up: the first map's loading would leave it at the title's origin) */
    if (want < 1 || want > PORT_SPM_PIXLS || want == s.failed || gp == NULL || gp->inBattle ||
        gp->currentMapName[0] == '\0' || (mario = marioGetPtr()) == NULL) {
        return;
    }
    /* a long scene: hidden, and back at Mario's side after */
    s.ctrlOff = marioCtrlOffChk() ? s.ctrlOff + 1 : 0;
    if (s.ctrlOff > HIDE_AFTER && s.tattle == 0) {
        s.placed = 0;
        return;
    }
    if (!poseOurs()) {
        char why[200];
        int id;
        s.pose = 0;
        if (!portSpmModelInstall(kPixls[want - 1].file, s.as, sizeof(s.as), why, sizeof(why))) {
            printf("[spm] Pixl %s: not given to the game: %s\n", kPixls[want - 1].name, why);
            fflush(stdout);
            s.failed = want;
            return;
        }
        if (!portCosmeticPoolRoom() || (id = animPoseEntry(s.as, 2)) < 0) {
            return;
        }
        s.pose = id + 1;
        s.which = want;
        s.anim[0] = '\0';
        s.placed = 0;
        printf("[spm] Pixl %s: follows Mario in %s (a/%s)\n", kPixls[want - 1].name, gp->currentMapName,
               kPixls[want - 1].file);
        fflush(stdout);
    }
    /* its place: SPM's, behind Mario's facing (followPlace) */
    {
        float back, up, fx = 0.0f, fz = 0.0f;
        const float gWant = trailFor(mario);
        followPlace(want, &back, &up);
        s.g = s.g < gWant ? (s.g + 0.3f < gWant ? s.g + 0.3f : gWant) : (s.g - 0.3f > gWant ? s.g - 0.3f : gWant);
        movePos(&fx, &fz, 1.0f, toMovedir(mario->displayDirectionTarget)); /* (his facing, as a step) */
        target.x = mario->position.x - (back + s.g) * fx;
        target.y = mario->position.y + up;
        target.z = mario->position.z - (back + s.g) * fz;
    }
    if (!s.placed) {
        s.at = target;
        s.g = 0.0f;
        s.placed = 1;
    }
    if (s.tattle > 0) {
        s.tattle--;
        /* by its head, on Mario's side of it */
        target.x = s.tattleOf[0] + (mario->position.x < s.tattleOf[0] ? -14.0f : 14.0f);
        target.y = s.tattleOf[1] + TATTLE_ABOVE;
        target.z = s.tattleOf[2] + 10.0f;
    }
    v.x = target.x - s.at.x;
    v.y = target.y - s.at.y;
    v.z = target.z - s.at.z;
    /* SPM's speeds: across at Mario's run speed (faster from far off), up and down by the height to
       go; never more than FAR from its place */
    {
        const int moving = mario->baseSpeed > 0.1f;
        const float v0 = mario->baseDashSpeed + 0.1f;
        const float dy = fabsf(v.y);
        float d = sqrtf(v.x * v.x + v.z * v.z);
        float sx, sy;
        if (d > FAR) {
            v.x = v.x / d * FAR;
            v.z = v.z / d * FAR;
            s.at.x = target.x - v.x;
            s.at.z = target.z - v.z;
            d = FAR;
        }
        if (d < (moving ? v0 : 0.5f)) {
            k = 1.0f; /* (there: snapped) */
        } else {
            sx = speedAcross(d, v0, moving);
            k = sx >= d ? 1.0f : sx / d;
        }
        step.x = v.x * k;
        step.z = v.z * k;
        sy = speedUp(dy);
        step.y = dy <= sy ? v.y : (v.y > 0.0f ? sy : -sy);
        s.at.x += step.x;
        s.at.y += step.y;
        s.at.z += step.z;
    }
    if (step.x > 0.4f) {
        s.face = 1.0f;
    } else if (step.x < -0.4f) {
        s.face = -1.0f;
    }
    /* SPM's anims (fairy.c): R_1 faster than Mario's walk + 0.5, W_1 moving, S_1 still. Tippi and Tiptron are
       guide.c's, not fairy.c's: still, they play S_2 (their wings beating); their S_1 is a rest pose with the wings
       held still ("Tippi doesn't flap") */
    {
        const float sp = sqrtf(step.x * step.x + step.z * step.z);
        const char* still = s.which == 1 || s.which == 13 ? "S_2" : "S_1"; /* (kPixls: Tippi, Tiptron) */
        if (s.tattle > 0 && fabsf(v.x) + fabsf(v.z) < 12.0f) {
            play("T_1", still);
        } else if (sp > mario->baseWalkSpeed + 0.5f) {
            play("R_1", "W_1");
        } else {
            play(sp > 0.05f ? "W_1" : still, "S_1");
        }
    }
    s.frame++;
    /* (an in-between frame at a high refresh rate: posed at that moment and put back after, never latched; the
       next real frame, same retrace, steps it: latched there, a 120 Hz screen froze it, Tippi) */
    if (portInterpInBetween()) {
        animPoseMain(s.pose - 1);
    } else if (s.shown != gp->retraceCount) {
        animPoseMain(s.pose - 1);
        portSpmPixlFollowRateWatch(s.pose - 1, s.which); /* (the rate rows) */
        s.shown = gp->retraceCount;
    }
    dispEntry(CAMERA_3D, dispCalcZ(&s.at), 1, disp, NULL);
}
