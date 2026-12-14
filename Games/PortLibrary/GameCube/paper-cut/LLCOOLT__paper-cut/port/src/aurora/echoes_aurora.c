/* Paper echoes in the room (port/include/port/echoes.h, docs/PAPER_ECHOES.md).
 *
 * Recording: once in a room visit, while the setting is on (and no echo was sent for a few minutes),
 * Mario's place, facing and pose class are kept four times a second; once six seconds of it walk far
 * enough, they go to the relay (echoes.cpp), with the Play as pick: no name, nothing else. A room left,
 * a battle or a scene before that drops what was kept. Mario is only read.
 *
 * Showing: entering a room, up to two of the echoes the relay keeps for it walk their paths, one after
 * the other, as faint paper silhouettes: Mario's own model (or the pick's, as online ghosts stand in)
 * tinted grey-blue and see-through, drawn three times a little apart for a soft blur, fading in and out.
 * Each is a pose of our own in the game's pose pool (marked as hub_pc.c's ghosts are, so one a save
 * state or a rewind took back is never drawn), stepped here, let go when its walk ends or the room
 * changes. No collision, nothing of the game's changed, no random number taken: online co-op shows them
 * too, each game its own, and the games stay the same. Off in replays (portEchoesOn). */
#include "port/echoes.h"
#include "port/house_light.h"
#include "port/costume.h"
#include "port/labs.h"
#include "port/luigi.h"
#include "port/menu_tap.h"
#include "port/platform.h"
#include "port/pou.h"
#include "port/ui_kit.h"
#include "port/view.h"
#include "system.h"
#include <dolphin/pad.h>
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <dolphin/mtx.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const char* marioAnimeGroupData[4][3];

#define REC_EVERY 15        /* frames between samples (250 ms) */
#define REC_SAMPLES 24      /* six seconds */
#define REC_MIN_PATH 90.0f  /* units walked at least, across the ground, for a walk worth sending */
#define REC_SLIDE 8         /* samples dropped from the front when it wasn't (still standing about) */
#define REC_SETTLE 45       /* frames in a room before recording (an entrance's walk in) */
#define SHOW_MAX 2          /* echoes walking in a room */
#define SHOW_FIRST 30       /* frames in a room before the first starts */
#define SHOW_GAP 90         /* and between the first's start and the second's */
#define FADE_IN 24
#define FADE_OUT 36
#define ECHO_ALPHA 0x70     /* the silhouette's alpha at its fullest; the blur's copies less */
#define BLUR_ALPHA 0x2C
#define BLUR_SPREAD 1.8f    /* units each blur copy is drawn to the side */
#define ECHO_MAGIC 0x4F484345u /* "ECHO" */

static const char* const kPoseAnims[PORT_ECHO_POSES] = {"M_S_1", "M_W_1", "M_R_1", "M_J_1B", "M_J_1C"};

/* --- recording --- */
static struct {
    char map[16];
    int frames; /* field frames in this room */
    int done;   /* an echo sent this visit */
    int tick;
    PortEcho rec;
} R;

static int poseClass(const MarioWork* m) {
    const char* a = m->animName;
    size_t n;
    int back, cls = PORT_ECHO_POSE_STAND;
    if (a == NULL || (n = strlen(a)) < 4) {
        return cls;
    }
    back = n > 5 && a[n - 1] == 'R';
    if (!strncmp(a, "M_W_", 4)) {
        cls = PORT_ECHO_POSE_WALK;
    } else if (!strncmp(a, "M_R_", 4)) {
        cls = PORT_ECHO_POSE_RUN;
    } else if (!strncmp(a, "M_J_1C", 6)) {
        cls = PORT_ECHO_POSE_FALL;
    } else if (!strncmp(a, "M_J_", 4)) {
        cls = PORT_ECHO_POSE_JUMP;
    }
    return cls + (back ? PORT_ECHO_POSE_BACK : 0);
}

static float pathLength(const PortEcho* e) {
    float d = 0.0f;
    int i;
    for (i = 1; i < e->count; i++) {
        const float dx = (float)(e->s[i].x - e->s[i - 1].x), dz = (float)(e->s[i].z - e->s[i - 1].z);
        d += sqrtf(dx * dx + dz * dz);
    }
    return d;
}

static void record(const MarioWork* m) {
    PortEchoSample* s;
    float dir;
    if (R.done || R.frames < REC_SETTLE) {
        return;
    }
    if ((m->dispFlags & MARIO_DISP_FLAG_HIDDEN) || m->keyOffCount > 0 || !portEchoesMaySend()) {
        R.rec.count = 0; /* (a scene, a talk, hidden: what was kept is dropped) */
        R.tick = 0;
        return;
    }
    if (R.tick++ % REC_EVERY != 0) {
        return;
    }
    s = &R.rec.s[R.rec.count++];
    s->x = (short)floorf(m->position.x + 0.5f);
    s->y = (short)floorf(m->position.y + 0.5f);
    s->z = (short)floorf(m->position.z + 0.5f);
    dir = fmodf(m->displayDirection, 360.0f);
    dir = dir < 0.0f ? dir + 360.0f : dir;
    s->dir = (unsigned char)((int)(dir / 10.0f + 0.5f) % 36);
    s->pose = (unsigned char)poseClass(m);
    if (R.rec.count < REC_SAMPLES) {
        return;
    }
    if (pathLength(&R.rec) < REC_MIN_PATH) {
        memmove(R.rec.s, R.rec.s + REC_SLIDE, sizeof(PortEchoSample) * (REC_SAMPLES - REC_SLIDE));
        R.rec.count = REC_SAMPLES - REC_SLIDE;
        return;
    }
    snprintf(R.rec.map, sizeof(R.rec.map), "%s", R.map);
    R.rec.hero = portPlayAs();
    R.rec.hero = R.rec.hero < 0 || R.rec.hero > 15 ? 0 : R.rec.hero;
    R.rec.every = REC_EVERY * 1000 / 60;
    printf("[echoes] recorded %s: %d samples, %.0f units walked, hero %d\n", R.map, R.rec.count,
           (double)pathLength(&R.rec), R.rec.hero);
    fflush(stdout);
    portEchoesSend(&R.rec);
    R.done = 1;
}

/* --- showing --- */
typedef struct Shown {
    int on;
    int wait; /* frames until it starts */
    int t;    /* frames since it started */
    int logged;
    PortEcho e;
    int pose1; /* our pose + 1, 0 none */
    char model[24];
    char anim[32];
    float scale;
    float x, y, z, alpha;
    int dir;
} Shown;

static Shown sShow[SHOW_MAX];
static int sPicked;     /* this visit's echoes picked */
static unsigned sTurn;  /* which of a room's echoes go first: turns about each visit (no random number) */

static int ours(int i) {
    AnimationPose* p;
    unsigned magic;
    if (sShow[i].pose1 == 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(sShow[i].pose1 - 1);
    memcpy(&magic, p->pad_16C, sizeof(magic));
    return (p->flags & ANIM_POSE_FLAG_USED) && magic == ECHO_MAGIC + (unsigned)i &&
           !strcmp(animPoseGetAnimBaseDataPtr(sShow[i].pose1 - 1)->fileName, sShow[i].model);
}

static void letGo(int i) {
    if (ours(i)) {
        AnimationPose* p = animPoseGetAnimPosePtr(sShow[i].pose1 - 1);
        memset(p->pad_16C, 0, sizeof(p->pad_16C));
        animPoseRelease(sShow[i].pose1 - 1);
    }
    sShow[i].pose1 = 0;
    sShow[i].model[0] = sShow[i].anim[0] = '\0';
}

static void endAll(void) {
    int i;
    for (i = 0; i < SHOW_MAX; i++) {
        letGo(i);
        sShow[i].on = 0;
    }
}

static int hasAnim(int pose, const char* anim) {
    AnimationPoseData* d = animPoseGetAnimBaseDataPtr(pose);
    int i;
    for (i = 0; i < d->animCount; i++) {
        if (!strcmp(d->anims[i].name, anim)) {
            return 1;
        }
    }
    return 0;
}

static int load(int i, const char* model) {
    Shown* s = &sShow[i];
    int id;
    if (s->pose1 != 0 && !ours(i)) {
        s->pose1 = 0; /* (a state put back: taken again) */
    }
    if (s->pose1 != 0 && strcmp(s->model, model) != 0) {
        letGo(i);
    }
    if (s->pose1 != 0) {
        return 1;
    }
    if (!portCosmeticPoolRoom()) {
        return 0;
    }
    id = animPoseEntry(model, 2);
    if (id < 0) {
        return 0;
    }
    {
        const unsigned magic = ECHO_MAGIC + (unsigned)i;
        memcpy(animPoseGetAnimPosePtr(id)->pad_16C, &magic, sizeof(magic));
    }
    s->pose1 = id + 1;
    snprintf(s->model, sizeof(s->model), "%s", model);
    s->anim[0] = '\0';
    return 1;
}

static void echoDisp(CameraId camId, void* param) {
    const int i = (int)(intptr_t)param;
    const Shown* s = &sShow[i];
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    MarioWork* mario = marioGetPtr();
    AnimationPose* p;
    const float dir = (float)s->dir * 10.0f;
    const float yaw = cam->viewYaw * 0.017453292f;
    const float rx = cosf(yaw), rz = sinf(yaw);
    Mtx m, t;
    int k, xlu;
    (void)camId;
    if (!ours(i) || mario == NULL || s->alpha <= 0.0f) {
        return;
    }
    p = animPoseGetAnimPosePtr(s->pose1 - 1);
    p->materialFlag |= ANIM_MATERIAL_FLAG_EVT_COLOR;
    portPoseLitLikeMario(s->pose1 - 1); /* (in a house with him: lit, not blended away) */
    /* the main silhouette, then a copy to each side fainter: a soft blur */
    for (k = 0; k < 3; k++) {
        const float off = k == 0 ? 0.0f : k == 1 ? BLUR_SPREAD : -BLUR_SPREAD;
        const float a = (k == 0 ? ECHO_ALPHA : BLUR_ALPHA) * s->alpha;
        p->materialColor = (GXColor){0xB4, 0xC0, 0xD6, (u8)(a > 255.0f ? 255.0f : a)};
        PSMTXScale(m, s->scale, s->scale, s->scale);
        if (dir >= 90.0f && dir <= 270.0f) {
            PSMTXScale(t, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(t, m, m);
        }
        PSMTXRotRad(t, 'y', 0.017453292f * (dir - mario->targetYaw));
        PSMTXConcat(t, m, m);
        PSMTXTrans(t, s->x + rx * off, s->y + (k == 0 ? 0.0f : 0.6f), s->z + rz * off);
        PSMTXConcat(t, m, m);
        for (xlu = 1; xlu <= 3; xlu++) {
            animPoseDrawMtx(s->pose1 - 1, m, xlu, 0.0f, 1.0f);
        }
    }
}

/* the walk's place at frame t: between its samples */
static void walkAt(Shown* s) {
    const float u = (float)s->t * 1000.0f / (60.0f * (float)s->e.every);
    int a = (int)u;
    float f;
    const PortEchoSample *p, *q;
    if (a >= s->e.count - 1) {
        a = s->e.count - 2;
        f = 1.0f;
    } else {
        f = u - (float)a;
    }
    p = &s->e.s[a];
    q = &s->e.s[a + 1];
    s->x = (float)p->x + ((float)q->x - (float)p->x) * f;
    s->y = (float)p->y + ((float)q->y - (float)p->y) * f;
    s->z = (float)p->z + ((float)q->z - (float)p->z) * f;
    s->dir = (f < 0.5f ? p : q)->dir;
}

static int walkFrames(const Shown* s) {
    return (s->e.count - 1) * s->e.every * 60 / 1000;
}

/* the Start menu up: the field is stopped under it, so an echo's walk is held where it is (it walked on behind the
   menu, its fade-in over before the menu closed: rel1208b grad_e_echoes_in_keys echo_60 with Settings still open) */
static int menuHolds(void) {
    const WindowWork* w = winGetPtr();
    return w != NULL && w->menuState > 0 && w->menuState < 100;
}

/* one echo this frame: its pose made and stepped, drawn; 0 once its walk is over */
static int showFrame(int i) {
    Shown* s = &sShow[i];
    const int held = menuHolds();
    const int len = walkFrames(s);
    const PortEchoSample* now;
    const char* model = marioAnimeGroupData[0][0];
    const char* anim;
    const char* stand = NULL;
    int cls, back, at;
    Vec v;
    if (s->wait > 0) {
        s->wait -= held ? 0 : 1;
        return 1;
    }
    if (s->t > len) {
        printf("[echoes] %s: echo %d faded out\n", gp->currentMapName, i);
        fflush(stdout);
        return 0;
    }
    walkAt(s);
    at = (int)((float)s->t * 1000.0f / (60.0f * (float)s->e.every));
    now = &s->e.s[at < s->e.count ? at : s->e.count - 1];
    cls = now->pose & 7;
    back = (now->pose & PORT_ECHO_POSE_BACK) != 0;
    {
        static char name[16];
        snprintf(name, sizeof(name), "%s%s", kPoseAnims[cls < PORT_ECHO_POSES ? cls : 0], back ? "R" : "");
        anim = name;
    }
    s->alpha = s->t < FADE_IN ? (float)s->t / FADE_IN : 1.0f;
    if (len - s->t < FADE_OUT) {
        const float out = (float)(len - s->t) / FADE_OUT;
        s->alpha = out < s->alpha ? out : s->alpha;
    }
    s->alpha = s->alpha < 0.0f ? 0.0f : s->alpha;
    s->t += held ? 0 : 1;
    s->scale = marioGetScale();
    /* the pick, standing in for Mario's model where its animation has a version of this one (as online ghosts) */
    if (s->e.hero > 0) {
        stand = portPlayAsGhostModel(s->e.hero, anim);
    }
    if (stand != NULL && load(i, stand)) {
        const char* a = portPlayAsGhostAnim(s->e.hero, anim, s->pose1 - 1);
        if (a != NULL && hasAnim(s->pose1 - 1, a)) {
            anim = a;
            s->scale *= portPlayAsScale(s->e.hero);
        } else {
            stand = NULL;
        }
    } else {
        stand = NULL;
    }
    if (stand == NULL && !load(i, model)) {
        return 1; /* (no room in the pool now: tried again next frame) */
    }
    if (!hasAnim(s->pose1 - 1, anim)) {
        anim = hasAnim(s->pose1 - 1, kPoseAnims[0]) ? kPoseAnims[0] : NULL;
    }
    if (anim != NULL && strcmp(s->anim, anim) != 0) {
        animPoseSetAnim(s->pose1 - 1, anim, 1);
        snprintf(s->anim, sizeof(s->anim), "%s", anim);
    }
    if (!held) {
        animPoseMain(s->pose1 - 1);
    }
    if (i == 0 && !held) {
        /* tests ($TTYD_ECHOES_TEST_SHOT="F1,F2,..."): a capture "echo_<F>" as the first echo's walk reaches frame F */
        const char* shots = getenv("TTYD_ECHOES_TEST_SHOT");
        while (shots != NULL && *shots != '\0') {
            const int f = atoi(shots);
            if (f == s->t) {
                char name[32];
                snprintf(name, sizeof(name), "echo_%d", f);
                portShotRequest(name);
                printf("[echoes] %s: capture %s, echo 0 at %.0f %.0f %.0f, alpha %.2f\n", gp->currentMapName, name,
                       (double)s->x, (double)s->y, (double)s->z, (double)s->alpha);
                fflush(stdout);
            }
            shots = strchr(shots, ',');
            shots = shots != NULL ? shots + 1 : NULL;
        }
    }
    if (!s->logged) {
        s->logged = 1;
        printf("[echoes] %s: drawing echo %d (hero %d, %d samples, %d frames) as %s\n", gp->currentMapName, i,
               s->e.hero, s->e.count, len, s->model);
        fflush(stdout);
    }
    v.x = s->x;
    v.y = s->y;
    v.z = s->z;
    dispEntry(CAMERA_3D, dispCalcZ(&v), 2, echoDisp, (void*)(intptr_t)i);
    return 1;
}

static void pick(const char* map) {
    const int n = portEchoesCount(map);
    int i, k = 0;
    if (n <= 0) {
        return;
    }
    sPicked = 1;
    for (i = 0; i < n && k < SHOW_MAX; i++) {
        Shown* s = &sShow[k];
        if (!portEchoesGet(map, (int)((sTurn + (unsigned)i) % (unsigned)n), &s->e) || s->e.count < 2) {
            continue;
        }
        s->on = 1;
        s->wait = k == 0 ? SHOW_FIRST : SHOW_GAP;
        s->t = 0;
        s->logged = 0;
        s->alpha = 0.0f;
        k++;
    }
    sTurn++;
    printf("[echoes] %s: %d of the room's %d echoes to walk\n", map, k, n);
    fflush(stdout);
}

/* --- Options where an echo is met (port/include/port/pou.h) ---
 * An echo can't be touched or talked to: the nearest way to meet one is to stand by it. While Mario, free in the
 * field, stands within MEET_NEAR of one that has faded in, the Options window's own prompt shows over its head (the
 * UI kit's window and text: no random number taken); the game's Y, a click or a tap on the prompt opens the echoes'
 * Options (the same switch as Settings' Paper echoes). */
#define MEET_NEAR 70.0f  /* units across the ground */
#define MEET_ALPHA 0.5f  /* the echo this much faded in */
#define MEET_SCALE 0.5f  /* the prompt's letters */
#define MEET_FINGER 16.0f /* the room round the prompt a tap still counts in */

static struct {
    int up;               /* the prompt is drawn this frame */
    float box[4];         /* its box in window points, for the mouse (left, top, right, bottom) */
    volatile int clicked; /* the mouse clicked it (echoes.cpp) */
} sMeet;

int portEchoesPromptBox(float out[4]) {
    memcpy(out, sMeet.box, sizeof(sMeet.box));
    return sMeet.up && sMeet.box[2] > sMeet.box[0];
}

void portEchoesOptionsClick(void) {
    sMeet.clicked = 1;
}

static void meet(const MarioWork* mario) {
    static int sSaid = -1; /* the echo whose prompt was logged (once each time it comes up) */
    const char* text;
    float best = MEET_NEAR * MEET_NEAR, w, h, x, y, edge, gx, gy;
    int i, nearest = -1, tapped = 0;
    Vec at, screen;
    if (portPouShowing() || !marioChkCtrl() || mario->keyOffCount > 0 || portMenuOpen()) {
        sSaid = -1;
        return;
    }
    for (i = 0; i < SHOW_MAX; i++) {
        const Shown* s = &sShow[i];
        float dx, dz;
        if (!s->on || s->wait > 0 || s->alpha < MEET_ALPHA || !ours(i)) {
            continue;
        }
        dx = s->x - mario->position.x;
        dz = s->z - mario->position.z;
        if (dx * dx + dz * dz < best && fabsf(s->y - mario->position.y) < MEET_NEAR) {
            best = dx * dx + dz * dz;
            nearest = i;
        }
    }
    if (nearest < 0) {
        sSaid = -1;
        return;
    }
    at.x = sShow[nearest].x;
    at.y = sShow[nearest].y + 52.0f; /* (over its head) */
    at.z = sShow[nearest].z;
    getScreenPoint(&at, &screen);
    if (portViewMirrored()) {
        screen.x = -screen.x;
    }
    text = portPouPrompt();
    h = 24.0f * MEET_SCALE + 12.0f;
    w = portUiMeasure(text, MEET_SCALE);
    w = (w > 220.0f ? 220.0f : w) + 24.0f;
    /* over the echo, kept on the picture (never up at its top edge: under it, there), off the touch controls */
    edge = portUiSafeHalfWidth() - 8.0f;
    x = screen.x - w * 0.5f;
    x = x < -edge ? -edge : x + w > edge ? edge - w : x;
    y = screen.y + h + 4.0f;
    y = y > 150.0f ? 150.0f : y < portUiSafeBottom() + h + 8.0f ? portUiSafeBottom() + h + 8.0f : y;
    portUiTouchPlace(&x, &y, w, h);
    portUiPostWindow("echooptions", x, y, w, h, PORT_UI_WHITE);
    portUiPostText("echooptions", x + w * 0.5f, y - 5.0f, MEET_SCALE, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   w - 24.0f, text);
    portUiHitRect(x, y, w, h, sMeet.box);
    sMeet.up = 1;
    if (sMeet.clicked) { /* (the mouse's click on it, echoes.cpp) */
        sMeet.clicked = 0;
        tapped = 1;
    }
    if (sSaid != nearest) {
        sSaid = nearest;
        printf("[s3] echo: prompt over echo %d\n", nearest);
        fflush(stdout);
    }
    /* a tap or a click on it is its own (the touch controls hand it over instead of pressing A; never a ping) */
    portMenuTapZone(x - MEET_FINGER, y - h - MEET_FINGER, x + w + MEET_FINGER, y + MEET_FINGER);
    if (portMenuTapPeek(&gx, &gy) && gx >= x - MEET_FINGER && gx <= x + w + MEET_FINGER &&
        gy >= y - h - MEET_FINGER && gy <= y + MEET_FINGER) {
        portMenuTapTake();
        tapped = 1;
    }
    if (tapped || (keyGetButtonTrg(0) & PAD_BUTTON_Y)) {
        printf("[s3] echo: options\n");
        fflush(stdout);
        portPouOpenFor("echoes");
    }
}

void portEchoesFrame(void) {
    MarioWork* mario;
    static int sOffSaid;
    int i;
    if (!sMeet.up) {
        sMeet.clicked = 0; /* (a click on a prompt that is gone) */
    }
    sMeet.up = 0;
    if (!portLabOn("echoes")) {
        return;
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle || (mario = marioGetPtr()) == NULL) {
        R.rec.count = 0; /* (a battle, a map change: the walk kept so far dropped) */
        R.tick = 0;
        return;
    }
    if (!portEchoesOn()) {
        if (!sOffSaid) {
            sOffSaid = 1;
            printf("[echoes] off: nothing fetched or sent\n");
            fflush(stdout);
        }
        endAll();
        return;
    }
    if (strcmp(R.map, gp->currentMapName) != 0) {
        /* a new room visit */
        endAll();
        memset(&R, 0, sizeof(R));
        snprintf(R.map, sizeof(R.map), "%s", gp->currentMapName);
        sPicked = 0;
    }
    R.frames++;
    portEchoesWant(gp->currentMapName);
    record(mario);
    if (!sPicked) {
        pick(gp->currentMapName);
    }
    for (i = 0; i < SHOW_MAX; i++) {
        if (sShow[i].on && !showFrame(i)) {
            letGo(i);
            sShow[i].on = 0;
        }
    }
    meet(mario);
}
