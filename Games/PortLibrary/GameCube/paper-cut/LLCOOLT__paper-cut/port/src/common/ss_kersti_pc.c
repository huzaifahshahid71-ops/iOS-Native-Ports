/* Kersti beside Mario (port/include/port/ss_kersti.h): the player's own linked Sticker Star's Kersti floats at
 * Mario's shoulder in the field and answers questions about the room, the people and the foes in it, in Paper Cut's
 * own words. There is no Sticker Star decompilation: how she follows and what she says are our own design, from how
 * the game is known to play (she hovers by Mario's head, bobs as she flies, turns to face where he goes, and has
 * plenty to say). Her model and animations are the linked game's own (portSsModelInstall: made into the game's model
 * files on this device, drawn by the game's own animation driver); her animations are found by their kind (stand,
 * fly, talk, a mood) from the names the model has, so nothing of the game is written here.
 *
 * Her follow is the Pixls' (spm_pixls_pc.c), nearer and higher: she sits by Mario's head, not behind his heels, so
 * a Pixl beside him too never meets her. */
#include "port/ss_kersti.h"
#include "port/ctr_cgfx.h"
#include "port/sticker_star.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "battle/battle_unit.h"
#include "evt/evt_cmd.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h" /* pouchCheckItem: the Boat and Plane Curses (Y's own use) */
#include "mario/mario_sbr.h" /* toMovedir, marioChkPlanePlace */
#include "mot/mot_ship.h"    /* marioChkShipPlace */
#include <dolphin/pad.h>
#include "mario/mariost.h"
#include "party.h"
#include "system.h"
#include <dolphin/mtx.h>

#include "port/costume.h"
#include "port/echoes.h" /* portEchoesPromptBox */
#include "port/ping.h"   /* portPingPromptBox */
#include "port/discover.h"
#include "port/gameplus.h"     /* portCollectiblesHere */
#include "port/house_light.h"
#include "port/journal_hint.h" /* portJournalNextStep */
#include "port/labs.h"
#include "port/luigi.h"        /* portPlayAs */
#include "port/menu_tap.h"
#include "port/place_names.h"
#include "port/qol.h" /* portQol, portPartnerHintQueue */
#include "port/platform.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/view.h"
#include "port/who_speaks.h"
#include "wide_x.h"
#ifdef PORT_MODS
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#endif

#define MODEL "p_lucie02"  /* (Graphics/party/: Kersti, every release) */
#define TALL 26.0f         /* her bounds' height in the world: they hold her square sheen card, twice her body's
                              height, so her body stands about 13 tall, Mario's head's width, as in Sticker Star */
#define HIDE_AFTER 90      /* frames of a scene (controls off) before she hides */
#define TATTLE_FRAMES 300  /* how long she stays by the one Goombella tattles */
#define FAR 500.0f
#define NEAR_NPC 600.0f    /* the people and foes she talks about: this near Mario */
#define IDLE_AFTER 420     /* frames standing still before a turn of her idle */

/* her animations by kind: the first of each kind's endings the model has (case aside) */
enum { A_STILL, A_FLY, A_TALK, A_IDLE, A_FUN, A_SAD, A_ANGRY, A_SURPRISE, A_KINDS };
static const char* const kEndings[A_KINDS][3] = {
    {"_s", NULL, NULL},          {"_w", NULL, NULL},         {"_t", "_t2", NULL},
    {"_z", "_preen", NULL},      {"_test_fun", NULL, NULL},  {"_test_sad", NULL, NULL},
    {"_test_angry", NULL, NULL}, {"_test_surprise", NULL, NULL},
};

static struct {
    int failed;          /* 1: her model couldn't be made (not tried again this run) */
    char as[80];         /* her model, as the game loads it */
    int pose;            /* + 1, 0 none */
    char anim[A_KINDS][60]; /* her animations by kind ("" none) */
    int animFrames[A_KINDS]; /* their length in the game's frames */
    int now;             /* the kind playing, -1 none */
    int oneShot;         /* frames left of a one-off (an idle turn, a mood) */
    float scale, lift;   /* her draw scale and her middle's height over her origin (the world's units) */
    float side;          /* which of Mario's sides she floats at (-1 left, 1 right; 0 not yet) */
    int sideHold;        /* frames the other side has been asked for */
    int placed;
    float g;
    Vec at;
    float face;
    unsigned shown, frame;
    int ctrlOff, still;
    int tattle;          /* frames left by the one tattled */
    const float* focus;  /* who she floats over to (an NPC's position, the game's) */
    int talking;         /* her talk is up */
    int mood;            /* the talk's mood (A_*, -1 none) */
    int asked;           /* asked: how + 1, waiting for Mario to be free */
    int out;             /* drawn this frame or the last (portSsKerstiOut) */
    unsigned outFrame;
    float boxX, boxY, boxHalf; /* her box on the picture (the game's 2D units) */
    int boxOn;
    int told;            /* the discover notice said ready */
} s = {.now = -1, .scale = 1.0f, .face = 1.0f};

void portSsKerstiDeclare(void) {
    static int sDone;
    if (!sDone) {
        sDone = 1;
        portSettingsDeclare("ss_kersti", 1, 0, 1);
    }
}

int portSsKerstiOn(void) {
    const int* v = (portSsKerstiDeclare(), portSettingsFind("ss_kersti"));
    return v != NULL && *v != 0 && portSsOn() && portLabOn("ss_kersti");
}

int portSsKerstiOut(void) {
    return s.out && gp != NULL && gp->retraceCount - s.outFrame < 3;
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
    s.now = -1;
    s.out = 0;
    s.boxOn = 0;
    s.tattle = 0;
    s.focus = NULL;
}

static int endsWith(const char* name, const char* end) {
    const size_t n = strlen(name), e = strlen(end);
    size_t i;
    if (e > n) {
        return 0;
    }
    for (i = 0; i < e; i++) {
        char a = name[n - e + i], b = end[i];
        a = (char)(a >= 'A' && a <= 'Z' ? a + 32 : a);
        b = (char)(b >= 'A' && b <= 'Z' ? b + 32 : b);
        if (a != b) {
            return 0;
        }
    }
    return 1;
}

/* her animations found by kind, and the list of them for portSsModelInstall (only those are made) */
static void findAnims(char* list, size_t size) {
    static PortSsAnimInfo sInfo[96];
    const int n = portSsModelAnims(MODEL, sInfo, 96);
    int k, e, i, pass;
    int need = 0; /* the stand's material and visibility tracks (her eyes: which cell, which of their meshes) */
    size_t at = 0;
    list[0] = '\0';
    for (k = 0; k < A_KINDS; k++) {
        s.anim[k][0] = '\0';
        s.animFrames[k] = 0;
        /* (first one with the tracks her stand has: one without them, her idle "_z", leaves her eyes on their rest
           cells, a half-shut one, with both eyes' meshes shown; then any) */
        for (pass = need != 0 ? 0 : 1; pass < 2 && s.anim[k][0] == '\0'; pass++) {
            for (e = 0; e < 3 && kEndings[k][e] != NULL && s.anim[k][0] == '\0'; e++) {
                for (i = 0; i < (n < 96 ? n : 96); i++) {
                    /* (a mood or an idle that moves no bones would leave her still: only skeletal ones) */
                    if ((sInfo[i].kinds & PORT_SS_ANIM_SKELETAL) && (pass == 1 || (sInfo[i].kinds & need) == need) &&
                        endsWith(sInfo[i].name, kEndings[k][e])) {
                        snprintf(s.anim[k], sizeof(s.anim[k]), "%s", sInfo[i].name);
                        s.animFrames[k] = (int)(sInfo[i].frames * PORT_SS_FRAME_RATE);
                        if (k == A_STILL) {
                            need = sInfo[i].kinds & (PORT_SS_ANIM_MATERIAL | PORT_SS_ANIM_VISIBILITY);
                        }
                        break;
                    }
                }
            }
        }
        if (s.anim[k][0] != '\0' && at + strlen(s.anim[k]) + 2 < size) {
            at += (size_t)snprintf(list + at, size - at, "%s%s", at > 0 ? "," : "", s.anim[k]);
        }
    }
}

/* her draw scale and lift from her model's bounds: TALL tall, her middle at her place */
static void fitSize(void) {
    float b[6];
    const char* env = getenv("TTYD_SS_KERSTI_SCALE"); /* (tests, tuning: times the fitted size) */
    s.scale = 2.0f; /* (a field model's own draw scale, npcdrv.c: when the bounds can't be read) */
    s.lift = 0.0f;
    if (portSsModelBounds(MODEL, b) && b[4] - b[1] > 0.01f) {
        const float h = (b[4] - b[1]) * PORT_SS_MODEL_SCALE;
        s.scale = TALL / h;
        s.lift = (b[1] + b[4]) * 0.5f * PORT_SS_MODEL_SCALE * s.scale;
    }
    if (env != NULL && atof(env) > 0.0) {
        s.scale *= (float)atof(env);
        s.lift *= (float)atof(env);
    }
}

static void disp(CameraId camId, void* param) {
    Mtx m, t;
    int xlu;
    (void)camId;
    (void)param;
    if (!poseOurs()) {
        return;
    }
    /* (her model looks toward its -x: her eyes on its -x side, her gem on its +x. Scaled by face itself she looked
       back at Mario, away from where he goes: "backwards" in a playtest. Mirrored, her culled sheets keep their
       sides: animdrv.c animSetCullMode, PORT_ANIM_CULL_OWN) */
    PSMTXScale(m, -s.face, 1.0f, 1.0f);
    PSMTXTrans(t, s.at.x, s.at.y - s.lift, s.at.z);
    PSMTXConcat(t, m, m);
    portPoseLitLikeMario(s.pose - 1);
    for (xlu = 1; xlu <= 3; xlu++) {
        animPoseDrawMtx(s.pose - 1, m, xlu, 0.0f, s.scale);
    }
}

/* kind k plays (looping), or a one-off of it: the first that has one of k, then fallback */
static void play(int k, int fallback, int once) {
    const int want = s.anim[k][0] != '\0' ? k : fallback;
    if (want < 0 || s.anim[want][0] == '\0') {
        return;
    }
    if (once && s.anim[want][0] != '\0') {
        s.oneShot = s.animFrames[want] > 20 ? s.animFrames[want] : 90;
    }
    if (want != s.now) {
        animPoseSetAnim(s.pose - 1, s.anim[want], 1);
        s.now = want;
    }
}

/* where she floats: at Mario's shoulder (back: how far to his side), per who Mario is */
static void followPlace(float* back, float* up) {
    switch (portPlayAs()) {
    case PORT_PLAY_AS_PEACH:
        *back = 28.0f;
        *up = 36.0f;
        break;
    case PORT_PLAY_AS_BOWSER:
        *back = 44.0f;
        *up = 52.0f;
        break;
    case PORT_PLAY_AS_LUIGI:
        *back = 26.0f;
        *up = 34.0f;
        break;
    default:
        *back = 22.0f;
        *up = 30.0f;
        break;
    }
}

static float approach(float d, float v0) {
    if (d >= 350.0f) {
        return 15.0f;
    }
    if (d >= 200.0f) {
        return v0 + (15.0f - v0) * (d - 200.0f) / 150.0f;
    }
    return d < 40.0f ? 0.4f + (v0 - 0.4f) * d / 40.0f : v0;
}

/* the world point through the 3D camera, in the game's 2D units (as notes_aurora.c's) */
static void screenOf(const Vec* where, Vec* out) {
    Vec at = *where;
    getScreenPoint(&at, out);
    if (portViewMirrored()) {
        out->x = -out->x;
    }
}

static void boxUpdate(void) {
    Vec mid, top, a, b;
    mid = s.at;
    top = s.at;
    top.y += TALL * 0.5f;
    screenOf(&mid, &a);
    screenOf(&top, &b);
    s.boxX = a.x;
    s.boxY = a.y;
    s.boxHalf = fabsf(b.y - a.y);
    s.boxHalf = s.boxHalf < 30.0f ? 30.0f : s.boxHalf > 80.0f ? 80.0f : s.boxHalf;
    s.boxOn = 1;
}

/* her tap and click target: her box and this much around it (a finger's width: she is small and floats) */
#define TAP_MARGIN 16.0f

static int inBox(float gx, float gy) {
    return s.boxOn && portSsKerstiOut() && fabsf(gx - s.boxX) <= s.boxHalf + TAP_MARGIN &&
           fabsf(gy - s.boxY) <= s.boxHalf + TAP_MARGIN;
}

int portSsKerstiAt(float nx, float ny) {
    const float gx = (nx - 0.5f) * 608.0f * portWidescreenEdgeScale();
    const float gy = (0.5f - ny) * 480.0f;
    return inBox(gx, gy); /* (talking too: the ping a frame later must still see the click as hers; portSsKerstiAsk ignores it then) */
}

int portSsKerstiScreen(float* gx, float* gy) {
    if (!s.boxOn || !portSsKerstiOut()) {
        return 0;
    }
    *gx = s.boxX;
    *gy = s.boxY;
    return 1;
}

void portSsKerstiTattle(const float* xyz) {
    if (xyz == NULL || !portSsKerstiOut() || s.talking) {
        return;
    }
    s.tattle = TATTLE_FRAMES;
    s.focus = xyz;
}

static const char* const kHow[] = {"the Partner hint key or button", "a click on her", "a tap on her",
                                   "the settings page", "the game's Y", "the Ask Kersti key or button"};
#define HOW_COUNT ((int)(sizeof(kHow) / sizeof(kHow[0])))

int portSsKerstiAsk(int how) {
    if (!portSsKerstiOut() || portStateSyncOn() || portReplayActive()) {
        return 0;
    }
    if (!s.talking) {
        s.asked = how + 1;
    }
    return 1;
}

/* ---- what she says ---------------------------------------------------------------------------------------- */

/* the menu language's text for a game window, UTF-8 (portPgTr: English online and in replays) */
static const char* say(const char* english) {
#ifdef PORT_MODS
    return portPgTr(english);
#else
    return english;
#endif
}

/* a game message's text (a name) as UTF-8, its tags left out; "" none */
static void fromGame(const char* text, char* out, size_t size) {
    char raw[160];
    size_t n = 0;
    out[0] = '\0';
    if (text == NULL) {
        return;
    }
    for (; *text != '\0' && n + 1 < sizeof(raw); text++) {
        if (*text == '<') {
            while (*text != '\0' && *text != '>') {
                text++;
            }
            if (*text == '\0') {
                break;
            }
            continue;
        }
        raw[n++] = *text == '\n' ? ' ' : *text;
    }
    raw[n] = '\0';
    portTextFromGame(raw, out, size);
}

/* an area's name, as the Journal and the partner hint name it */
static void placeName(const char* area, char* out, size_t size) {
    char tag[48];
    const char* remake = portPlaceNameRemakeArea(area);
    out[0] = '\0';
    if (area == NULL || area[0] == '\0') {
        return;
    }
    if (remake != NULL) {
        snprintf(out, size, "%s", say(remake));
        return;
    }
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", area);
    fromGame(msgSearch(tag), out, size);
    if (strcmp(out, tag) == 0) {
        out[0] = '\0';
    }
}

static void add(char* out, size_t size, const char* text) {
    const size_t n = strlen(out);
    if (text[0] != '\0' && n + 2 < size) {
        snprintf(out + n, size - n, "%s%s", n > 0 ? " " : "", text);
    }
}

static void roomText(char* out, size_t size) {
    char place[96], next[96], line[256];
    const char* area = NULL;
    const char* name = NULL;
    int p = 0, pt = 0, sp = 0, st = 0;
    out[0] = '\0';
    s.mood = A_TALK;
    placeName(gp->currentAreaName, place, sizeof(place));
    if (!portJournalNextStep(&area, &name)) {
        if (place[0] != '\0') {
            snprintf(line, sizeof(line), say("We're in %s."), place);
            add(out, size, line);
        }
        add(out, size, say("The story's all done. Let's go wherever you like!"));
        s.mood = A_FUN;
    } else if (area != NULL && strcmp(area, gp->currentAreaName) == 0 && place[0] != '\0') {
        snprintf(line, sizeof(line), say("What we need next is right here in %s. Keep looking!"), place);
        add(out, size, line);
    } else {
        placeName(area, next, sizeof(next));
        if (place[0] != '\0') {
            snprintf(line, sizeof(line), say("We're in %s."), place);
            add(out, size, line);
        }
        if (next[0] != '\0') {
            snprintf(line, sizeof(line), say("Nothing for the story here. Next stop: %s."), next);
            add(out, size, line);
        }
    }
    if (portCollectiblesHere(&p, &pt, &sp, &st)) {
        if (pt - p > 0) {
            snprintf(line, sizeof(line), say("Star Pieces still hidden in this room: %d."), pt - p);
            add(out, size, line);
        }
        if (st - sp > 0) {
            snprintf(line, sizeof(line), say("Shine Sprites still hidden in this room: %d."), st - sp);
            add(out, size, line);
        }
        if (pt - p <= 0 && st - sp <= 0) {
            add(out, size, say("You've found everything hidden in this room. Nice work!"));
            s.mood = A_FUN;
        } else {
            s.mood = A_SURPRISE;
        }
    }
}

/* the nearest of the room's people (foes 0) or foes (1) to Mario, shown and in reach; how many there are */
static NpcEntry* nearest(int foes, int* count) {
    NpcWork* wp = npcGetWorkPtr();
    MarioWork* m = marioGetPtr();
    NpcEntry* best = NULL;
    float bestD = NEAR_NPC * NEAR_NPC;
    int i;
    *count = 0;
    for (i = 0; wp != NULL && wp->entries != NULL && m != NULL && i < wp->total; i++) {
        NpcEntry* n = &wp->entries[i];
        float dx, dz, d;
        if ((n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE)) != (NPC_FLAG_USED | NPC_FLAG_ACTIVE) ||
            (n->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_NO_DISPLAY)) || n->poseId < 0 ||
            ((n->flags & NPC_FLAG_ENEMY) != 0) != (foes != 0)) {
            continue;
        }
        (*count)++;
        dx = n->position.x - m->position.x;
        dz = n->position.z - m->position.z;
        d = dx * dx + dz * dz;
        if (d < bestD) {
            bestD = d;
            best = n;
        }
    }
    return best;
}

static void peopleText(char* out, size_t size) {
    static const char* const kNamed[3] = {
        "That's %s over there. Go on, talk to them: folks always know more than they let on.",
        "%s? Worth a chat. You never know what someone's heard.",
        "See %s? Say hi. People around here love to talk.",
    };
    char name[96], line[256];
    int count;
    NpcEntry* n = nearest(0, &count);
    out[0] = '\0';
    s.mood = A_FUN;
    if (n == NULL) {
        add(out, size, say("Nobody here but us. Quiet, isn't it?"));
        s.mood = A_SAD;
        return;
    }
    s.focus = &n->position.x;
    if (count > 1) {
        snprintf(line, sizeof(line), say("People in this room: %d."), count);
        add(out, size, line);
    }
    fromGame(portWhoSpeaksNpcName(n), name, sizeof(name));
    if (name[0] != '\0') {
        unsigned h = 0;
        const char* c;
        for (c = name; *c != '\0'; c++) {
            h = h * 31u + (unsigned char)*c;
        }
        snprintf(line, sizeof(line), say(kNamed[h % 3u]), name);
        add(out, size, line);
    } else {
        add(out, size, say("Someone's over there. Go say hello: they might know something."));
    }
}

static void foesText(char* out, size_t size) {
    char name[96], line[256];
    const BattleUnitKind* kind = NULL;
    const BattleUnitKindPart* main = NULL;
    const BattleGroupSetup* g;
    int count, i, def = 0;
    unsigned counter = 0, parts = 0;
    NpcEntry* n = nearest(1, &count);
    out[0] = '\0';
    s.mood = A_ANGRY;
    if (n == NULL) {
        add(out, size, say("No foes around. Let's enjoy the peace while it lasts."));
        s.mood = A_FUN;
        return;
    }
    s.focus = &n->position.x;
    g = n->battleInfo.groupSetup;
    if (g != NULL && g->numEnemies > 0 && g->enemyData != NULL) {
        kind = g->enemyData[0].unitKindParams;
    }
    if (kind == NULL) {
        add(out, size, say("That one's a foe, but I can't tell what kind. Careful!"));
        return;
    }
    for (i = 0; kind->parts != NULL && i < kind->numParts; i++) {
        const BattleUnitKindPart* p = &kind->parts[i];
        if (main == NULL || ((p->attributes & PART_ATTR_MAIN) && !(main->attributes & PART_ATTR_MAIN))) {
            main = p; /* (its main part, else its first) */
        }
        counter |= (unsigned)p->counterAttributes;
        parts |= (unsigned)p->attributes;
    }
    if (main != NULL && main->defense != NULL) {
        def = main->defense->defenses[0];
    }
    fromGame(msgSearch(kind->name), name, sizeof(name));
    snprintf(line, sizeof(line), say("Look out, %s! HP: %d. Defense: %d."), name[0] != '\0' ? name : "?",
             (int)kind->maxHp, def);
    add(out, size, line);
    if (g->numEnemies > 1) {
        snprintf(line, sizeof(line), say("It's not alone: %d foes in that fight."), (int)g->numEnemies);
        add(out, size, line);
    }
    /* how to beat it: the first that fits (its battle data's own marks) */
    if (counter & COUNTER_ATTR_TOP_SPIKY) {
        add(out, size, say("Spikes on top: don't jump on it. Use your hammer."));
    } else if (counter & (COUNTER_ATTR_FRONT_SPIKY | COUNTER_ATTR_PREEMPTIVE_FRONT_SPIKY)) {
        add(out, size, say("Spikes in front: hammering it hurts. Jump on it instead."));
    } else if (counter & (COUNTER_ATTR_FIERY | COUNTER_ATTR_FIERY_STATUS)) {
        add(out, size, say("It's on fire! Stomping it burns. Try ice, or keep your distance."));
    } else if (counter & (COUNTER_ATTR_ICY | COUNTER_ATTR_ICY_STATUS)) {
        add(out, size, say("It's freezing to the touch. Fire works wonders on it."));
    } else if (counter & (COUNTER_ATTR_ELECTRIC | COUNTER_ATTR_ELECTRIC_STATUS)) {
        add(out, size, say("It's all charged up: touching it gives you a shock."));
    } else if (counter & (COUNTER_ATTR_POISON | COUNTER_ATTR_POISON_STATUS)) {
        add(out, size, say("Touching it poisons you. Careful!"));
    } else if (counter & (COUNTER_ATTR_EXPLOSIVE | COUNTER_ATTR_VOLATILE_EXPLOSIVE)) {
        add(out, size, say("It blows up when it's hit! Don't stand too close."));
    } else if (kind->attributeFlags & UNIT_ATTR_CEILING) {
        add(out, size, say("It hangs from the ceiling, out of your hammer's reach. Jump!"));
    } else if ((kind->attributeFlags & UNIT_ATTR_FLOATING) || (parts & PART_ATTR_WINGED)) {
        add(out, size, say("It flies. Jump on it to bring it down to earth."));
    } else if (parts & (PART_ATTR_SHELLED | PART_ATTR_BOMB_FLIPPABLE)) {
        add(out, size, say("Flip it over first, and that shell won't help it one bit."));
    } else if (def >= 2) {
        add(out, size, say("That's one tough hide. Moves that pierce defense will help."));
    } else {
        add(out, size, say("Nothing tricky about it. Just stomp it!"));
    }
}

/* the choice's "Ask my partner" row (3, before Never mind) while the Partner hint is on, else -1: with her out the
   Partner hint key asks her, so the partner's own hint is asked from here (qol_pc.c) */
static int sHintRow = -1;

/* row (0 room, 1 people, 2 foes, sHintRow the partner's hint) answered into out; 0 none (Never mind, the hint) */
static int answer(int row, char* out, size_t size) {
    static const char* const kWhat[3] = {"room", "people", "foes"};
    char log[1024];
    s.focus = NULL;
    if (row >= 0 && row == sHintRow) {
        s.mood = -1;
        printf("[kersti] partner hint\n");
        fflush(stdout);
        portPartnerHintQueue(); /* (the partner says it once her talk has closed) */
        return 0;
    }
    switch (row) {
    case 0:
        roomText(out, size);
        break;
    case 1:
        peopleText(out, size);
        break;
    case 2:
        foesText(out, size);
        break;
    default:
        s.mood = -1;
        return 0;
    }
    snprintf(log, sizeof(log), "%s", out);
    printf("[kersti] %s: %s\n", kWhat[row], log);
    fflush(stdout);
    return 1;
}

/* ---- the talk --------------------------------------------------------------------------------------------- */

static EventEntry* sEvt;
static char sSay[1024];

static int pickEnv(void) {
    const char* pick = getenv("TTYD_SS_KERSTI_PICK");
    return pick != NULL && pick[0] >= '0' && pick[0] <= '4' ? pick[0] - '0' : -1;
}

#ifdef PORT_MODS
#define ROWS 5
static void setChoice(void) {
    static char sChoice[512];
    const char* rows[ROWS];
    int i, n = 0, widest = 0, at;
    rows[n++] = say("This room");
    rows[n++] = say("The people here");
    rows[n++] = say("The foes here");
    sHintRow = -1;
    if (portQol("partner_hint")) {
        sHintRow = n;
        rows[n++] = say("Ask my partner");
    }
    rows[n++] = say("Never mind");
    for (i = 0; i < n; i++) {
        const int w = (int)portModsMessageWidth(rows[i]);
        widest = w > widest ? w : widest;
    }
    at = snprintf(sChoice, sizeof(sChoice), "<select 0 %d %d %d>", n - 1, widest + 110 > 400 ? 400 : widest + 110,
                  999); /* (the top 999: placed clear of the question, msgdrv.c portSelectPlace) */
    for (i = 0; i < n && at > 0 && at < (int)sizeof(sChoice); i++) {
        at += snprintf(sChoice + at, sizeof(sChoice) - (size_t)at, "\n%s", rows[i]);
    }
    portModsSetMessage("pc_kersti_rows", sChoice);
}

static void setSpeech(const char* tag, const char* text, const char* end) {
    static char sOut[1200];
    static char sKept[1024];
    char* p;
    /* a stat and its number kept on one line ("HP: 2", in every language's words: the space after a colon that a
       digit follows): the layout breaks only at spaces, so that one is a '~' while it lays out (the UI vet: "Look
       out, Goomba! HP: / 2. Defense: 0") */
    snprintf(sKept, sizeof(sKept), "%s", text);
    if (strchr(sKept, '~') == NULL) {
        for (p = sKept; p[0] != 0 && p[1] != 0 && p[2] != 0; p++) {
            if (p[0] == ':' && p[1] == ' ' && p[2] >= '0' && p[2] <= '9') {
                p[1] = '~';
            }
        }
    }
    snprintf(sOut, sizeof(sOut), "%s%s", portGameLayout(sKept, 30, 3), end);
    if (strchr(text, '~') == NULL) {
        for (p = sOut; *p != 0; p++) {
            if (*p == '~') {
                *p = ' ';
            }
        }
    }
    portModsSetMessage(tag, sOut);
}

/* LW(0): -1 ask (the hello and the choice), else the row to answer at once ($TTYD_SS_KERSTI_PICK) */
static USER_FUNC(kerstiOpen) {
    const int pick = pickEnv();
    (void)isFirstCall;
    s.talking = 1;
    s.mood = -1;
    setSpeech("pc_kersti_hi", say("Need something? Ask away."), "<o>");
    setChoice();
    evtSetValue(event, event->args[0], pick >= 0 ? pick : -1);
    return EVT_RETURN_DONE;
}

/* in: LW(0) the row; out: LW(1) 1 when there is an answer to say */
static USER_FUNC(kerstiAnswer) {
    const int row = evtGetValue(event, event->args[0]);
    int has;
    (void)isFirstCall;
    sSay[0] = '\0';
    has = answer(row, sSay, sizeof(sSay));
    if (has) {
        setSpeech("pc_kersti_say", sSay, "<k>");
        if (s.mood >= 0 && s.pose != 0) {
            play(s.mood, A_TALK, 1);
        }
    }
    evtSetValue(event, event->args[1], has);
    return EVT_RETURN_DONE;
}

/* the next balloon's tail at her (the UI vet: her hello and answers printed with no speaker read as narration,
   while Goombella's and Rowf's point at them): evt_msg_toge's kind 2, a world place (evt_msg.c), at the top of her
   model; from the window's left when she floats on Mario's left as seen (evt_msg_togelr's tail mode 3) */
#define TOGE_AT_PLACE 2u    /* (evt_msg.c: evt_msg_toge's kind pointing at msgPos) */
#define TOGE_LR 0x80000000u /* (evt_msg.c PRINT_WINDOW_TOGELR: tail mode 3) */
static USER_FUNC(kerstiTail) {
    (void)isFirstCall;
    if (s.placed && s.pose != 0) {
        Vec at = s.at, scr, mscr;
        MarioWork* mario = marioGetPtr();
        at.y += s.lift; /* (her middle up by its own height over her origin: her top) */
        event->printWindowFlags = TOGE_AT_PLACE;
        event->msgPosVec = at;
        if (mario != NULL) {
            getScreenPoint(&at, &scr);
            getScreenPoint(&mario->position, &mscr);
            if (portViewMirrored()) {
                scr.x = -scr.x;
                mscr.x = -mscr.x;
            }
            if (scr.x < mscr.x) {
                event->printWindowFlags |= TOGE_LR;
            }
        }
    }
    return EVT_RETURN_DONE;
}

static USER_FUNC(kerstiDone) {
    (void)event;
    (void)isFirstCall;
    s.talking = 0;
    s.focus = NULL;
    s.mood = -1;
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(kersti_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL(kerstiOpen, LW(0))
    IF_INT_EQUAL(LW(0), -1)
        CALL(kerstiTail)
        CALL(evt_msg_print, 0, STRING("pc_kersti_hi"), 0, 0)
        CALL(evt_msg_select, 0, STRING("pc_kersti_rows"))
        CALL(evt_msg_continue)
    END_IF
    CALL(kerstiAnswer, LW(0), LW(1))
    IF_INT_EQUAL(LW(1), 1)
        CALL(kerstiTail)
        CALL(evt_msg_print, 0, STRING("pc_kersti_say"), 0, 0)
    END_IF
    CALL(kerstiDone)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()
#endif

static void askNow(void) {
    printf("[kersti] asked (%s)\n", kHow[s.asked - 1 >= 0 && s.asked - 1 < HOW_COUNT ? s.asked - 1 : 0]);
    fflush(stdout);
    s.asked = 0;
    portDiscoverUsed("ss_kersti");
#ifdef PORT_MODS
    sEvt = evtEntry(kersti_evt, 0, 0);
#else
    /* (headless: no windows of Paper Cut's own; what she would say, logged) */
    {
        const int pick = pickEnv();
        int row;
        for (row = 0; row < 3; row++) {
            if (pick < 0 || pick == row) {
                answer(row, sSay, sizeof(sSay));
            }
        }
        s.focus = NULL;
    }
#endif
}

/* (once a run, for checking from a log) her eyes in her stand and her flight: each eye a cell of an atlas its
 * material's texture coordinates pick, set by the animation's material track, and its corners on bones of her face's
 * lattice, which the animation moves: the cell each eye holds and how many bones move (0: her curves not read, her
 * face at rest, her eyes squashed into slits as they were) */
static void logEyes(void) {
    static const int kKinds[2] = {A_STILL, A_FLY};
    size_t size = 0;
    void* data = portSsLoad(MODEL, (size_t)48 << 20, &size);
    char why[160] = "";
    CtrCgfx* c;
    int k;
    if (data == NULL || size == 0) {
        free(data);
        return;
    }
    c = ctrCgfxOpen((uint8_t*)data, size, why, sizeof(why)); /* (owns data from here) */
    if (c == NULL) {
        return;
    }
    for (k = 0; k < 2; k++) {
        const char* name = s.anim[kKinds[k]];
        const int sk = name[0] != '\0' ? ctrCgfxAnimFind(c, CTR_ANIM_SKELETAL, name) : -1;
        const int ma = name[0] != '\0' ? ctrCgfxAnimFind(c, CTR_ANIM_MATERIAL, name) : -1;
        const int vi = name[0] != '\0' ? ctrCgfxAnimFind(c, CTR_ANIM_VISIBILITY, name) : -1;
        const int nb = ctrCgfxBoneCount(c), nm = ctrCgfxMeshCount(c), nmat = ctrCgfxMaterialCount(c);
        CtrSrt* a = (CtrSrt*)calloc((size_t)(nb > 0 ? nb : 1), sizeof(CtrSrt));
        CtrSrt* b = (CtrSrt*)calloc((size_t)(nb > 0 ? nb : 1), sizeof(CtrSrt));
        uint8_t* shown = (uint8_t*)calloc((size_t)(nm > 0 ? nm : 1), 1);
        float* five = (float*)calloc((size_t)(nmat > 0 ? nmat : 1) * 5, sizeof(float));
        char eyes[300];
        size_t at = 0;
        int moved = 0, j, m;
        if (sk >= 0 && a != NULL && b != NULL && shown != NULL && five != NULL) {
            ctrCgfxSampleSkeleton(c, sk, 0.0f, a);
            ctrCgfxSampleSkeleton(c, sk, ctrCgfxAnimFrames(c, CTR_ANIM_SKELETAL, sk) / 3.0f, b);
            for (j = 0; j < nb; j++) {
                int e, differs = 0;
                for (e = 0; e < 3; e++) {
                    differs |= fabsf(a[j].translate[e] - b[j].translate[e]) > 0.001f ||
                               fabsf(a[j].rotate[e] - b[j].rotate[e]) > 0.0001f ||
                               fabsf(a[j].scale[e] - b[j].scale[e]) > 0.0001f;
                }
                moved += differs;
            }
            ctrCgfxSampleVisibility(c, vi, 0.0f, shown);
            ctrCgfxSampleMaterials(c, ma, 0.0f, five, NULL);
            eyes[0] = '\0';
            for (m = 0; m < nmat; m++) {
                const CtrMaterial* mt = ctrCgfxMaterial(c, m);
                int used = 0;
                for (j = 0; j < nm && !used; j++) {
                    used = shown[j] && ctrCgfxMesh(c, j)->material == m;
                }
                if (used && mt->texture >= 0 && strstr(mt->name, "eye") != NULL && at + 80 < sizeof(eyes)) {
                    at += (size_t)snprintf(eyes + at, sizeof(eyes) - at, "%s%s on the cell at %g,%g (rest %g,%g)",
                                           at > 0 ? ", " : "", mt->name, five[m * 5], five[m * 5 + 1],
                                           mt->uvTranslate[0], mt->uvTranslate[1]);
                }
            }
            printf("[kersti] her eyes in %s: %s; %d of %d bones move\n", name, at > 0 ? eyes : "none", moved, nb);
            fflush(stdout);
        }
        free(a);
        free(b);
        free(shown);
        free(five);
    }
    ctrCgfxClose(c);
}

/* her animations and size read (once a run: each read decompresses her file) and her model given to the game;
 * 0 when it can't be (not tried again this run) */
static char sAnimList[600];
static int install(void) {
    static int sRead;
    char why[200];
    PortSsModelOptions opt;
    if (s.failed) {
        return 0;
    }
    memset(&opt, 0, sizeof(opt));
    if (!sRead) {
        sRead = 1;
        findAnims(sAnimList, sizeof(sAnimList));
        fitSize();
        logEyes();
    }
    opt.anims = sAnimList[0] != '\0' ? sAnimList : NULL;
    if (!portSsModelInstall(MODEL, &opt, s.as, sizeof(s.as), why, sizeof(why))) {
        printf("[kersti] her model: not given to the game: %s\n", why);
        fflush(stdout);
        s.failed = 1;
        return 0;
    }
    return 1;
}

/* ---- the Start menu's Party tab (win_party.c's Sticker Star tab): her model in the partners' wheel's place ---- */

#define MENU_SIZE 3.0f /* (times her field size: about a menu partner's height, as the Pixls stand there) */
static int sMenuNow = -1; /* the kind playing on the menu's pose */
static unsigned sMenuStepped;

static int menuPoseOurs(int pose) {
    AnimationPose* p;
    if (pose < 0 || s.as[0] == '\0') {
        return 0;
    }
    p = animPoseGetAnimPosePtr(pose);
    return p != NULL && (p->flags & ANIM_POSE_FLAG_USED) &&
           strcmp(animPoseGetAnimBaseDataPtr(pose)->fileName, s.as) == 0;
}

int portSsKerstiMenuOpen(void) {
    int id;
    if (!portSsOn() || !install() || !portCosmeticMenuRoom() || (id = animPoseEntry(s.as, 0)) < 0) {
        printf("[kersti] the Party tab: no model for her (%s)\n", portSsOn() ? "none made" : "not linked");
        fflush(stdout);
        return -1;
    }
    sMenuNow = -1;
    sMenuStepped = 0;
    printf("[kersti] the Party tab: her model (a/%s)\n", s.as);
    fflush(stdout);
    return id;
}

void portSsKerstiMenuClose(int pose) {
    if (menuPoseOurs(pose)) {
        animPoseRelease(pose);
    }
}

int portSsKerstiMenuDraw(int pose, float (*mtx)[4], int on) {
    /* (her stand, on or off: her flight "_w" folds her face's lattice flat and tilted, the way she flies along in the
       field; face on in the menu that reads as a crumpled scrap, not her crown) */
    const int k = A_STILL;
    Mtx m, t;
    int xlu;
    if (!menuPoseOurs(pose) || gp == NULL) {
        return 0;
    }
    if (k != sMenuNow && s.anim[k][0] != '\0') {
        animPoseSetAnim(pose, s.anim[k], 1);
        sMenuNow = k;
    }
    /* (stepped once a game frame; an in-between frame at a high refresh rate posed at its moment, as the Pixls') */
    if (portInterpInBetween()) {
        animPoseMain(pose);
    } else if (sMenuStepped != gp->retraceCount + 1) {
        sMenuStepped = gp->retraceCount + 1;
        animPoseMain(pose);
    }
    /* (off: the menu's grey, as a partner not chosen) */
    if (on) {
        animPoseSetMaterialFlagOff(pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
    } else {
        animPoseSetMaterialFlagOn(pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
        animPoseSetMaterialEvtColor(pose, (GXColor){0x80, 0x80, 0x80, 0xFF});
    }
    /* her middle at the matrix's place, as her field place is her middle */
    PSMTXTrans(t, 0.0f, -s.lift * MENU_SIZE, 0.0f);
    PSMTXConcat(mtx, t, m);
    for (xlu = 1; xlu <= 3; xlu++) {
        animPoseDrawMtx(pose, m, xlu, 0.0f, s.scale * MENU_SIZE);
    }
    return 1;
}

/* ---- each frame ------------------------------------------------------------------------------------------- */

/* player 1's Y is hers this frame: nothing of the game's or Paper Cut's has it. The field's own Y is the Boat and
   Plane Curses' panel (marioChkTransform) and the boat's harbour (mot_ship.c): she takes it only with Mario free on
   his feet (standing, walking, running) and off such a panel. Paper Cut's: a helper's recall in co-op (player 1's
   Y, second_player_pc.c) and the echoes' and pings' Options prompts; the wheels and a thing's Options take Y from
   the game themselves (pou_aurora.c, item_wheel_pc.c, partner_wheel_pc.c), so it never gets here. Players 2-4's Y
   stay theirs. */
static int yFree(const MarioWork* mario) {
    float box[4];
    int h;
    if (!marioChkKey() || marioStGetSystemLevel() != 0 || seqCheckSeq() || gPortPartnerWheelOpen) {
        return 0;
    }
    if (mario->currMotionId != MARIO_MOTION_STAY && mario->currMotionId != MARIO_MOTION_WALK &&
        mario->currMotionId != MARIO_MOTION_DASH) {
        return 0;
    }
    if ((pouchCheckItem(ITEM_BOAT_CURSE) > 0 && marioChkShipPlace(mario->hitobjStandOn)) ||
        (pouchCheckItem(ITEM_PLANE_CURSE) > 0 && marioChkPlanePlace(mario->hitobjStandOn))) {
        return 0;
    }
    for (h = 0; h < 3; h++) {
        if (portCoopHelperFree(h)) {
            return 0;
        }
    }
    if (portPingPromptBox(box)) {
        return 0;
    }
#ifdef TTYD_BACKEND_AURORA
    if (portEchoesPromptBox(box)) {
        return 0;
    }
#endif
    return 1;
}

void portSsKerstiFrame(void) {
    MarioWork* mario;
    Vec target, v;
    const int on = portSsKerstiOn();
    if (sEvt != NULL && !evtCheckID(sEvt->eventId)) {
        sEvt = NULL;
        s.talking = 0;
        s.focus = NULL;
    }
    if (!on) {
        if (s.pose != 0) {
            drop();
        }
        s.asked = 0;
        return;
    }
    if (s.failed || gp == NULL || gp->inBattle || gp->currentMapName[0] == '\0' || seqGetSeq() != SEQ_GAME ||
        (mario = marioGetPtr()) == NULL) {
        s.out = 0;
        s.boxOn = 0;
        s.tattle = 0;
        s.focus = NULL;
        return;
    }
    s.ctrlOff = marioCtrlOffChk() ? s.ctrlOff + 1 : 0;
    if (s.ctrlOff > HIDE_AFTER && s.tattle == 0 && !s.talking) {
        s.placed = 0;
        s.out = 0;
        s.boxOn = 0;
        return;
    }
    if (!poseOurs()) {
        int id;
        s.pose = 0;
        if (!install()) {
            return;
        }
        if (!portCosmeticPoolRoom() || (id = animPoseEntry(s.as, 2)) < 0) {
            return;
        }
        s.pose = id + 1;
        s.now = -1;
        s.placed = 0;
        printf("[kersti] follows Mario in %s (a/%s; anims %s; scale %.3f)\n", gp->currentMapName, s.as, sAnimList,
               s.scale);
        fflush(stdout);
    }
    /* her place: at Mario's shoulder, on the side away from the partner out (else away from his facing), a little
       toward the camera, so she never stands in the partner's place */
    {
        float back, up;
        const PartyEntry* party = partyGetPtr(marioGetPartyId());
        const float gWant = mario->baseSpeed > 1.0f ? 8.0f : 0.0f;
        float side;
        followPlace(&back, &up);
        s.g += s.g < gWant ? 0.3f : s.g > gWant ? -0.3f : 0.0f;
        if (party != NULL && party->currentMemberId >= 1 && party->currentMemberId <= 7 &&
            fabsf(party->position.x - mario->position.x) > 4.0f) {
            side = party->position.x > mario->position.x ? -1.0f : 1.0f;
        } else {
            float fx = 0.0f, fz = 0.0f;
            movePos(&fx, &fz, 1.0f, toMovedir(mario->displayDirectionTarget));
            side = fx > 0.1f ? -1.0f : 1.0f;
        }
        if (s.side == 0.0f || (s.side != side && s.sideHold++ > 40)) { /* (a moment's crossing never flips her) */
            s.side = side;
            s.sideHold = 0;
        } else if (s.side == side) {
            s.sideHold = 0;
        }
        target.x = mario->position.x + s.side * (back + s.g);
        target.y = mario->position.y + up + 1.5f * sinf((float)s.frame * 0.06f); /* (her hover) */
        target.z = mario->position.z + 10.0f; /* (a little toward the camera) */
    }
    if (!s.placed) {
        s.at = target;
        s.g = 0.0f;
        s.placed = 1;
    }
    if (s.tattle > 0) {
        s.tattle--;
    }
    if (s.focus != NULL && (s.talking || s.tattle > 0)) {
        /* by the head of the one she talks about, on Mario's side of it */
        target.x = s.focus[0] + (mario->position.x < s.focus[0] ? -18.0f : 18.0f);
        target.y = s.focus[1] + 52.0f;
        target.z = s.focus[2] + 10.0f;
    } else if (s.tattle == 0 && !s.talking) {
        s.focus = NULL;
    }
    v.x = target.x - s.at.x;
    v.y = target.y - s.at.y;
    v.z = target.z - s.at.z;
    {
        const float v0 = mario->baseDashSpeed + 0.2f;
        float d = sqrtf(v.x * v.x + v.z * v.z), k, sy;
        const float dy = fabsf(v.y);
        Vec step;
        if (d > FAR) {
            s.at.x = target.x - v.x / d * FAR;
            s.at.z = target.z - v.z / d * FAR;
            v.x = target.x - s.at.x;
            v.z = target.z - s.at.z;
            d = FAR;
        }
        k = d < 0.4f ? 1.0f : (approach(d, v0) >= d ? 1.0f : approach(d, v0) / d);
        step.x = v.x * k;
        step.z = v.z * k;
        sy = dy < 1.0f ? 0.5f : dy < 60.0f ? 0.5f + 3.5f * dy / 60.0f : 6.0f;
        step.y = dy <= sy ? v.y : (v.y > 0.0f ? sy : -sy);
        s.at.x += step.x;
        s.at.y += step.y;
        s.at.z += step.z;
        if (step.x > 0.4f) {
            s.face = 1.0f;
        } else if (step.x < -0.4f) {
            s.face = -1.0f;
        } else if (s.focus != NULL && fabsf(s.focus[0] - s.at.x) > 2.0f) {
            s.face = s.focus[0] > s.at.x ? 1.0f : -1.0f; /* (facing the one she talks about) */
        } else if (mario != NULL) {
            /* (settled, she looks the way Mario looks: not back at him from where she stopped) */
            float fx = 0.0f, fz = 0.0f;
            movePos(&fx, &fz, 1.0f, toMovedir(mario->displayDirectionTarget));
            if (fabsf(fx) > 0.1f) {
                s.face = fx > 0.0f ? 1.0f : -1.0f;
            }
        }
        /* her animations: a one-off plays out; talking; flying; still, now and then her idle */
        if (s.oneShot > 0) {
            s.oneShot--;
        } else if (s.talking || (s.tattle > 0 && fabsf(v.x) + fabsf(v.z) < 14.0f)) {
            play(A_TALK, A_STILL, 0);
        } else if (sqrtf(step.x * step.x + step.z * step.z) > 0.3f) {
            s.still = 0;
            /* (following, she keeps her stand: her own flight animation folds her face flat, and from the field's
               camera she reads as a scrap with her eyes hidden; the follow already bobs her as she floats) */
            play(A_STILL, -1, 0);
        } else if (++s.still > IDLE_AFTER && s.anim[A_IDLE][0] != '\0') {
            s.still = 0;
            play(A_IDLE, A_STILL, 1);
        } else {
            play(A_STILL, -1, 0);
        }
    }
    s.frame++;
    if (portInterpInBetween()) {
        animPoseMain(s.pose - 1);
    } else if (s.shown != gp->retraceCount) {
        animPoseMain(s.pose - 1);
        s.shown = gp->retraceCount;
    }
    dispEntry(CAMERA_3D, dispCalcZ(&s.at), 1, disp, NULL);
    s.out = 1;
    s.outFrame = gp->retraceCount;
    boxUpdate();
    if (!s.told) {
        s.told = 1;
        portDiscoverReady("ss_kersti");
    }
    /* a tap on her (the touch controls hand it over: her zone) */
    if (!s.talking && marioChkKey()) {
        float gx, gy;
        const float r = s.boxHalf + TAP_MARGIN;
        portMenuTapZone(s.boxX - r, s.boxY - r, s.boxX + r, s.boxY + r);
        if (portMenuTapPeek(&gx, &gy) && inBox(gx, gy)) {
            portMenuTapTake();
            portSsKerstiAsk(PORT_KERSTI_BY_TAP); /* (the mouse's left click in the field: portSsKerstiAt) */
        }
    }
    /* the game's Y: one press on a controller (its Y) and on the keyboard (F, the game's Y there) */
    if (!s.talking && !s.asked && (keyGetButtonTrg(0) & PAD_BUTTON_Y) && yFree(mario)) {
        portSsKerstiAsk(PORT_KERSTI_BY_Y);
    }
    {
        static int sEnvAsk = -2;
        if (sEnvAsk == -2) {
            const char* e = getenv("TTYD_SS_KERSTI_ASK");
            sEnvAsk = e != NULL ? atoi(e) : -1;
        }
        if (sEnvAsk > 0 && --sEnvAsk == 0) {
            portSsKerstiAsk(PORT_KERSTI_BY_BUTTON);
        }
    }
    /* asked: once Mario is free in the field */
    if (s.asked && sEvt == NULL && !s.talking && !seqCheckSeq() && marioStGetSystemLevel() == 0 && marioChkKey() &&
        !portStateSyncOn() && !portReplayActive()) {
        askNow();
    }
}
