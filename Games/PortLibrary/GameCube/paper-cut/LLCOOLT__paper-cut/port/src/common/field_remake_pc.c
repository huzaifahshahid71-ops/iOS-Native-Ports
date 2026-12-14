/* The remake's field changes (port/include/port/field_remake.h): every one a
 * setting, off by default, so the field plays as the original until one is
 * turned on. */
#include <stdio.h>
#include "port/field_remake.h"
#include "port/explore_aids.h"
#include "port/prompt_check.h"
#include "port/rules.h"
#include "port/settings.h"
#include "driver/npcdrv.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "eff/eff_small_star.h"
#include "pmario_sound.h"
#include "driver/casedrv.h"
#include "mario/mario_sbr.h"
#include "manager/evtmgr.h"
#include "evt/evt_cmd.h"
#include <math.h>
#include <string.h>
#include "system.h"
#include "party.h"
#include "mario/mario_party.h"
#include "port/players.h"
#include "mario/mariost.h"
#include "driver/camdrv.h"
#include "driver/itemdrv.h"
#include "driver/mapdrv.h"
#include "driver/effdrv.h"
#include "eff/eff_nokotarou.h"
#include "eff/eff_ripple.h"
#include "eff/n64/eff_ripple_n64.h"
#include "party/party_yoshi.h"
#include "mario/mario_motion.h"
#include "mario/mario_hit.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "battle/battle_disp.h"
#include <dolphin/pad.h>

/* the field settings: key, default, range */
static const struct {
    const char* key;
    int def, min, max;
} kSettings[] = {
    {"remake_notice_range", 0, 0, 1},
    {"remake_projectile_hurt", 0, 0, 1},
    {"remake_pipe_a", 0, 0, 1},
    {"remake_field_hammer", 0, 0, 1},
    {"remake_koops_aim", 0, 0, 1},
    {"remake_plane_steady", 0, 0, 1},
    {"remake_yoshi", 0, 0, 1},
    {"remake_guard_stance", 0, 0, 1},
};

void portFieldRemakeDeclare(void) {
    static int declared;
    size_t i;
    if (declared) {
        return;
    }
    declared = 1;
    for (i = 0; i < sizeof(kSettings) / sizeof(kSettings[0]); i++) {
        portSettingsDeclare(kSettings[i].key, kSettings[i].def, kSettings[i].min, kSettings[i].max);
    }
}

static int setting(const char* key) {
    int* v;
    portFieldRemakeDeclare();
    v = portSettingsFind(key);
    return v != NULL ? *v : 0;
}

/* --- Shorter enemy notice range --- */

/* the search range a third shorter: the distance counts as this much more */
#define NOTICE_RANGE 0.65f

float portNoticeDistScale(void) {
    const int on = setting("remake_notice_range");
    portRuleTrace("remake_notice_range", on, "an enemy's sight to Mario measured x%.2f", on ? 1.0f / NOTICE_RANGE : 1.0f);
    return on ? 1.0f / NOTICE_RANGE : 1.0f;
}

/* --- Field projectiles hurt --- */

int portFieldProjectileHit(struct NpcEntry* npc, unsigned kind) {
    MarioWork* mario = marioGetPtr();
    if (npc == NULL || mario == NULL) {
        return 0;
    }
    /* only touches (not Mario's own jump or hammer on it), only a thing an
     * enemy sent (a slave with an attack), only Mario himself (not Peach's or
     * Bowser's chapters), and never the last HP: then the battle starts */
    if ((kind != FBAT_HIT_CONTACT && kind != FBAT_HIT_ENEMY_FIRST) || npc->master == NULL || npc->attackMode == 0 ||
        mario->characterId != 0 || pouchGetHP() <= 1) {
        return 0;
    }
    portRuleTrace("remake_projectile_hurt", setting("remake_projectile_hurt"), "%s's projectile touched Mario: %s",
                  npc->description, setting("remake_projectile_hurt") ? "1 HP" : "a battle");
    if (!setting("remake_projectile_hurt")) {
        return 0;
    }
    pouchAddHP(-1);
    marioSetMutekiTime(1500); /* blinks, and nothing touches him meanwhile */
    psndSFXOn_3D("SFX_BTL_FLD_MARIO_DAMAGED1", &mario->position);
    effSmallStarEntry(3, 3, mario->position.x, mario->position.y + mario->wPlayerCollisionBox.y, mario->position.z,
                      0.0f, -1.0f, 0.0f);
    printf("[field] projectile %s: 1 HP\n", npc->description);
    fflush(stdout);
    return 1;
}

/* --- Pipes with A --- */

int portPipeByA(void) {
    return setting("remake_pipe_a");
}

int portPipeUnder(struct HitEntry* standOn) {
    CaseEntry* ce;
    if (standOn == NULL) {
        return 0;
    }
    ce = caseCheckHitObj(standOn);
    /* (and the pipe there now, and A takes it now: port/prompt_check.h) */
    return ce != NULL && ce->conditionId == CASE_COND_STAND_ON_STICK_DOWN && portPromptMissing(standOn, ce) == NULL &&
           portPromptCaseByA(standOn, ce) == NULL;
}

int portEvtPipeFaceFront(struct EventEntry* event, int isFirstCall) {
    MarioWork* mario = marioGetPtr();
    float diff;
    (void)event;
    (void)isFirstCall;
    portRuleTrace("remake_pipe_a", setting("remake_pipe_a"), "out of a pipe %s",
                  setting("remake_pipe_a") ? "taken on A, facing the camera" : "taken with the stick");
    if (!setting("remake_pipe_a") || mario == NULL) {
        return EVT_RETURN_DONE;
    }
    /* walking away from the camera shows his back (mario.c marioRearAnime:
     * within 70 degrees of the camera's yaw): mirror that across the screen's
     * left-right line, so he keeps his side and faces the camera */
    diff = revise360(mario->moveDirection - mario->targetYaw);
    if (diff >= 290.0f || diff <= 70.0f) {
        mario->moveDirection = revise360(mario->targetYaw + 180.0f - diff);
        mario->directionView = mario->moveDirection;
    }
    return EVT_RETURN_DONE;
}

/* --- Field hammer --- */

int portFieldHammer(void) {
    return setting("remake_field_hammer");
}

int portFieldHammerBackFrame(int frame) {
    /* the head is over Mario (npcdrv.c npcHammerPos: frames 0-3 straight up)
     * while it comes round from behind */
    return frame <= 4 && portFieldHammer();
}

/* the last swing's impact: where, and on which frame */
static struct {
    float x, y, z;
    unsigned frame;
} sImpact;
static unsigned sFrame = 1;

int portFieldHammerNear(float x, float y, float z, float r) {
    float dx = sImpact.x - x, dz = sImpact.z - z;
    if (sImpact.frame == 0 || sFrame - sImpact.frame > 1 || fabsf(sImpact.y - y) > 40.0f) {
        return 0;
    }
    return dx * dx + dz * dz <= r * r;
}

/* NPCs and the party flinching: a squash and back over FLINCH frames. The party is every entry out in the
 * field (src/party.c partyPtrTbl): the partner, the follower (Frankly, Flavio...), players 3 and 4's companions,
 * Brothers mode's Luigi, a lent partner; Pixls and Paper Mario 64 partners are drawn on those entries. */
#define FLINCH 16
#define FLINCH_MAX 8
extern PartyEntry* partyPtrTbl[]; /* src/party.c (PORT_PARTY_SLOTS) */
static struct {
    NpcEntry* npc;     /* or NULL for a party entry */
    PartyEntry* party; /* the party entry's, to know it is still out */
    int slot;          /* its partyPtrTbl slot */
    char name[32]; /* the NPC's, to know it is still the same one */
    Vec scale;     /* as it was */
    int t;         /* frames left, 0 free */
} sFlinch[FLINCH_MAX];

static Vec* flinchScale(int i) {
    PartyEntry* party;
    if (sFlinch[i].npc != NULL) {
        NpcEntry* npc = sFlinch[i].npc;
        if (!(npc->flags & NPC_FLAG_ACTIVE) || strncmp(npc->description, sFlinch[i].name, sizeof(sFlinch[i].name))) {
            return NULL;
        }
        return &npc->scale;
    }
    party = sFlinch[i].party;
    if (party == NULL || sFlinch[i].slot < 0 || sFlinch[i].slot >= PORT_PARTY_SLOTS ||
        partyPtrTbl[sFlinch[i].slot] != party || !(party->flags & PARTY_FLAG_IS_ACTIVE)) {
        return NULL;
    }
    return &party->scale;
}

static void flinch(NpcEntry* npc, int partySlot, Vec* pos) {
    int i, slot = -1;
    Vec* scale;
    PartyEntry* party = npc == NULL ? partyPtrTbl[partySlot] : NULL;
    for (i = 0; i < FLINCH_MAX; i++) {
        if (sFlinch[i].t > 0 && sFlinch[i].npc == npc && sFlinch[i].party == party) {
            return; /* already */
        }
        if (sFlinch[i].t <= 0 && slot < 0) {
            slot = i;
        }
    }
    if (slot < 0) {
        return;
    }
    sFlinch[slot].npc = npc;
    sFlinch[slot].party = party;
    sFlinch[slot].slot = partySlot;
    if (npc != NULL) {
        strncpy(sFlinch[slot].name, npc->description, sizeof(sFlinch[slot].name));
    }
    scale = flinchScale(slot);
    if (scale == NULL) {
        return;
    }
    sFlinch[slot].scale = *scale;
    sFlinch[slot].t = FLINCH;
    psndSFXOn_3D("SFX_BTL_FLD_ENEMY_DAMAGED1", pos);
    effSmallStarEntry(3, 2, pos->x, pos->y + 25.0f, pos->z, 0.0f, -1.0f, 0.0f);
    if (party != NULL) {
        printf("[field] hammer: party slot %d (member %d) flinches\n", partySlot, (int)party->currentMemberId);
        fflush(stdout);
    }
}

static void koopsAimFrame(void);

/* the cockroaches that have paid their coin this stay in Rogueport (bit: room 0 gor_01, 1 gor_02, times two) */
static unsigned sRoachesPaid;

void portFieldRemakeFrame(void) {
    int i;
    sFrame++;
    koopsAimFrame();
    if (gp != NULL && strncmp(gp->currentMapName, "gor_", 4) != 0) {
        sRoachesPaid = 0; /* (out of Rogueport, the title, another file: they pay again next time) */
    }
    for (i = 0; i < FLINCH_MAX; i++) {
        Vec* scale;
        float k;
        if (sFlinch[i].t <= 0) {
            continue;
        }
        sFlinch[i].t--;
        scale = flinchScale(i);
        if (scale == NULL) {
            sFlinch[i].t = 0; /* gone (a map change) */
            continue;
        }
        if (sFlinch[i].t == 0 || gp->inBattle) {
            *scale = sFlinch[i].scale;
            sFlinch[i].t = 0;
            continue;
        }
        /* squashed down and out, then back */
        k = sinf(3.14159265f * (float)(FLINCH - sFlinch[i].t) / (float)FLINCH);
        scale->x = sFlinch[i].scale.x * (1.0f + 0.2f * k);
        scale->y = sFlinch[i].scale.y * (1.0f - 0.3f * k);
        scale->z = sFlinch[i].scale.z * (1.0f + 0.2f * k);
    }
}

/* Rogueport's cockroaches (gor_01, gor_02: map objects a script walks about). Squashed whenever the hammer
 * finds one (back when the room is entered again), but each pays its coin once a stay in Rogueport: paid at
 * every entry, walking between the plaza and the east side was an endless farm of two coins a trip. Out of
 * Rogueport and back, they pay again (a small thank-you, not a living). */
static void cockroaches(float x, float y, float z) {
    static const char* const kGoki[] = {"S_goki_01", "S_goki_02"};
    size_t i;
    const int room = strcmp(gp->currentMapName, "gor_02") == 0;
    if (strcmp(gp->currentMapName, "gor_01") != 0 && !room) {
        return;
    }
    for (i = 0; i < sizeof(kGoki) / sizeof(kGoki[0]); i++) {
        MapObject* obj = mapGetMapObj(kGoki[i]);
        Vec pos;
        float dx, dz;
        if (obj == NULL || (obj->flags & MAPOBJ_FLAG_HIDE)) {
            continue;
        }
        mapObjGetPos(kGoki[i], &pos);
        dx = pos.x - x;
        dz = pos.z - z;
        if (dx * dx + dz * dz > 35.0f * 35.0f || fabsf(pos.y - y) > 40.0f) {
            continue;
        }
        /* squashed: gone until the room is entered again, and its coin the first time this stay */
        mapObjFlagOn(kGoki[i], MAPOBJ_FLAG_HIDE);
        psndSFXOn_3D("SFX_BTL_FLD_ENEMY_DAMAGED1", &pos);
        effSmallStarEntry(3, 2, pos.x, pos.y + 5.0f, pos.z, 0.0f, -1.0f, 0.0f);
        if (!(sRoachesPaid & (1u << (room * 2 + (int)i)))) {
            sRoachesPaid |= 1u << (room * 2 + (int)i);
            itemEntry(pos.x, pos.y + 10.0f, pos.z, NULL, ITEM_COIN, ITEM_ENTRY_BOUNCE, -1, NULL);
            printf("[field] hammer: %s, a coin\n", kGoki[i]);
        } else {
            printf("[field] hammer: %s (its coin paid this stay)\n", kGoki[i]);
        }
        fflush(stdout);
    }
}

void portFieldHammerImpact(void) {
    MarioWork* mario = marioGetPtr();
    NpcWork* wp;
    PartyEntry* party;
    float reach, angle, x, y, z;
    int i;
    if (mario != NULL && !gp->inBattle) {
        portRuleTrace("remake_field_hammer", portFieldHammer(), "a hammer swing's impact %s",
                      portFieldHammer() ? "reaches bushes, panels, NPCs and roaches" : "as the game has it");
    }
    if (!portFieldHammer() || mario == NULL || gp->inBattle) {
        return;
    }
    /* the head where it lands (as npcdrv.c fbatHitCheck aims the swing) */
    reach = 1.5f * mario->wPlayerCollisionBox.x;
    angle = reviseAngle(mario->displayDirection - 90.0f + camGetPtr(CAMERA_3D)->viewYaw);
    x = mario->position.x + sinf(angle * 3.14159265f / 180.0f) * reach;
    z = mario->position.z + cosf(angle * 3.14159265f / 180.0f) * reach;
    y = mario->position.y;
    sImpact.x = x;
    sImpact.y = y;
    sImpact.z = z;
    sImpact.frame = sFrame;

    /* friendly NPCs with no hit event of their own (those run it: npcdrv.c,
     * field battle mode 3) */
    wp = npcGetWorkPtr();
    for (i = 0; wp != NULL && i < wp->total; i++) {
        NpcEntry* npc = &wp->entries[i];
        float dx, dz, r;
        if (!(npc->flags & NPC_FLAG_ACTIVE) || (npc->flags & (NPC_FLAG_ENEMY | NPC_FLAG_INTANGIBLE)) ||
            (npc->reactionFlags & 2)) {
            continue;
        }
        dx = npc->position.x - x;
        dz = npc->position.z - z;
        r = 0.5f * npc->width + 12.0f;
        if (dx * dx + dz * dz > r * r || y + 40.0f < npc->position.y || y > npc->position.y + npc->height) {
            continue;
        }
        flinch(npc, -1, &npc->position);
    }
    /* every party entry out, not only the partner: the follower, the co-op companions, Luigi */
    for (i = 0; i < PORT_PARTY_SLOTS; i++) {
        float dx, dz;
        party = partyPtrTbl[i];
        if (party == NULL || !(party->flags & PARTY_FLAG_IS_ACTIVE) || (party->flags2 & PARTY_DISP_FLAG_HIDDEN)) {
            continue;
        }
        dx = party->position.x - x;
        dz = party->position.z - z;
        if (dx * dx + dz * dz <= 22.0f * 22.0f && fabsf(party->position.y - y) < 40.0f) {
            flinch(NULL, i, &party->position);
        }
    }
    cockroaches(x, y, z);
}

/* --- Koops' aim --- */


static EffectEntry* sAim;
static void* sAimWork;   /* its work, to know the effect is still ours */
static unsigned sAimSeen; /* the frame portKoopsAim last kept it */
/* the mark on the ground where it stops: the game's ripple (as Vivian's
 * shadow ring), in white, held at one size and kept on while the aim is
 * (its life topped up, its strength raised), and a fainter one pulsing out
 * from it every KOOPS_RING_EVERY frames; named for the log's proof they were
 * drawn (eff_ripple_n64.c, port/include/port/vfx_trace.h). Draw only. */
static EffectEntry* sRing;
static void* sRingWork;
static unsigned sRingNext;
#define KOOPS_RING_EVERY 12
#define KOOPS_RING_SIZE 3.0f /* (its 16-unit quad: about twice the shell's width) */
#define KOOPS_RING_ALPHA 255 /* (the ripple eases it to 120 each frame: about 214 drawn) */

static int ringOurs(void) {
    return sRing != NULL && sRing->flags != 0 && sRing->userdata == sRingWork;
}

static void aimOff(void) {
    if (sAim != NULL && sAim->userdata == sAimWork) {
        effSoftDelete(sAim);
    }
    sAim = NULL;
    sAimWork = NULL;
    if (ringOurs()) {
        EffRippleN64Work* w = (EffRippleN64Work*)sRingWork;
        w->lifetime = w->lifetime > 16 ? 16 : w->lifetime; /* (it fades out) */
    }
    sRing = NULL;
    sRingWork = NULL;
}

static void ringAt(float x, float y, float z) {
    EffRippleN64Work* w;
    if (!ringOurs()) {
        sRing = effRippleEntry(0, x, y, z);
        sRingWork = sRing != NULL ? sRing->userdata : NULL;
        if (sRing == NULL) {
            return;
        }
        effSetName(sRing, "pc_koops_aim");
    }
    w = (EffRippleN64Work*)sRingWork;
    w->position.x = x;
    w->position.y = y;
    w->position.z = z;
    w->scale = KOOPS_RING_SIZE;
    w->lifetime = 40;
    w->alpha = KOOPS_RING_ALPHA;
    if ((int)(sFrame - sRingNext) >= 0) {
        EffectEntry* pulse = effRippleEntry(0, x, y, z);
        if (pulse != NULL) {
            effSetName(pulse, "pc_koops_aim");
            ((EffRippleN64Work*)pulse->userdata)->scale = KOOPS_RING_SIZE;
        }
        sRingNext = sFrame + KOOPS_RING_EVERY;
    }
}

static void koopsAimFrame(void) {
    /* Koops put away, swapped or a map change: nothing kept it last frame */
    if (sAim != NULL && sFrame - sAimSeen > 2) {
        aimOff();
    }
}

void portKoopsAim(struct PartyEntry* party) {
    const int m = party->useMotionId;
    EffNokotarouWork* work;
    /* (worked out once a throw, as the shell leaves: explore_aids_pc.c portKoopsShellPath, the shell's own
       ccwall rules; the shell then plays it out frame for frame, so the mark holds still) */
    static float sStop[3], sRingY;
    /* out (10-12) or held spinning (13, 20, 21), the player's own throw */
    if (!(party->flags & PARTY_FLAG_IS_EVT_USE) && ((m >= 10 && m <= 13) || m == 20 || m == 21)) {
        portRuleTrace("remake_koops_aim", setting("remake_koops_aim"), "Koops' shell out: %s",
                      setting("remake_koops_aim") ? "its stop marked" : "no mark");
    }
    if (!setting("remake_koops_aim") || (party->flags & PARTY_FLAG_IS_EVT_USE) ||
        !((m >= 10 && m <= 13) || m == 20 || m == 21)) {
        aimOff();
        return;
    }
    if (sAim == NULL || sAim->userdata != sAimWork) {
        PortAimPoint path[PORT_AIM_POINTS];
        const int n = portKoopsShellPath(party, path, PORT_AIM_POINTS, sStop);
        if (n <= 0) {
            return;
        }
        /* the ring on the floor under the stop: the shell's own height where it rides that floor, its shadow on
           the floor below where it stops out over a drop (the shell keeps its height over one: ccwall) */
        sRingY = path[n - 1].air == 2 ? sStop[1] : path[n - 1].y;
        sAim = effNokotarouEntry(0, 0, sStop[0], sStop[1], sStop[2], 1.5f);
        sAimWork = sAim != NULL ? sAim->userdata : NULL;
        if (sAim == NULL) {
            return;
        }
        /* (the streak grows in over 32 frames, longer than the shell takes to get there: from part way) */
        ((EffNokotarouWork*)sAimWork)->scale = 0.6f;
        sRingNext = sFrame;
        printf("[koops-aim] marker at %.0f %.0f\n", sStop[0], sStop[2]);
        printf("[koops-aim] stop at %.0f %.0f %.0f, its ring on the floor at %.0f\n", sStop[0], sStop[1], sStop[2],
               sRingY);
        fflush(stdout);
    }
    ringAt(sStop[0], sRingY + 1.5f, sStop[2]); /* (1.5 up, as Vivian's: over the floor) */
    sAimSeen = sFrame;
    work = (EffNokotarouWork*)sAimWork;
    /* the streak at the shell's height, from it to where it stops */
    work->start = party->position;
    work->position.x = sStop[0];
    work->position.y = sStop[1];
    work->position.z = sStop[2];
    work->size = 1.5f;
}

/* --- Steadier Paper Plane --- */

#define PLANE_PANEL 120.0f /* about a plane panel's width */

static struct {
    int on;
    float x, y, z;
} sGlide;

void portPlaneGlideStart(void) {
    MarioWork* mario = marioGetPtr();
    sGlide.on = setting("remake_plane_steady") && mario != NULL;
    portRuleTrace("remake_plane_steady", setting("remake_plane_steady"), "a Paper Plane glide %s",
                  setting("remake_plane_steady") ? "holds its height over the panel" : "drops as the game flies it");
    if (sGlide.on) {
        sGlide.x = mario->position.x;
        sGlide.y = mario->position.y;
        sGlide.z = mario->position.z;
    }
}

void portPlaneSteady(void) {
    MarioWork* mario = marioGetPtr();
    float dx, dz;
    if (!sGlide.on || mario == NULL) {
        return;
    }
    dx = mario->position.x - sGlide.x;
    dz = mario->position.z - sGlide.z;
    if (dx * dx + dz * dz >= PLANE_PANEL * PLANE_PANEL) {
        sGlide.on = 0; /* clear of the panel: the glide as the game flies it */
        return;
    }
    if (mario->position.y < sGlide.y) {
        mario->position.y = sGlide.y;
    }
}

/* --- Yoshi Kid --- */

int portYoshi(void) {
    return setting("remake_yoshi");
}

int portYoshiFlutterFrames(void) {
    /* a longer flutter (the original's 68 frames of air) */
    portRuleTrace("remake_yoshi", portYoshi(), "Yoshi's flutter: %d frames of air", portYoshi() ? 96 : 68);
    return portYoshi() ? 96 : 68;
}

int portYoshiTalk(void) {
    return portYoshi() && yoshiGetStatus() == 1;
}

int portYoshiActionAhead(void) {
    MarioWork* mario = marioGetPtr();
    HitEntry* ahead[2];
    int i;
    if (!portYoshiTalk() || mario == NULL) {
        return 0;
    }
    if (fbatNpcTalkCheck() != NULL) {
        return 1;
    }
    ahead[0] = mario->hitobjFrontA;
    ahead[1] = mario->hitobjFront;
    for (i = 0; i < 2; i++) {
        CaseEntry* ce = ahead[i] != NULL ? caseCheckHitObj(ahead[i]) : NULL;
        if (ce != NULL && (ce->conditionId == CASE_COND_FRONT_A || ce->conditionId == CASE_COND_PUSH_A)) {
            return 1;
        }
    }
    return 0;
}

static int sJumpstandRide;

void portYoshiJumpstandStart(void) {
    sJumpstandRide = portYoshi() && yoshiGetStatus() != 0;
}

int portYoshiJumpstandLand(void) {
    PartyEntry* party;
    if (!sJumpstandRide) {
        return 0;
    }
    sJumpstandRide = 0;
    party = partyGetPtr(marioGetPartyId());
    if (party == NULL || party->currentMemberId != PARTY_MEMBER_YOSHI) {
        return 0;
    }
    marioChgMot(MARIO_MOTION_YOSHI);
    marioRideYoshi();
    return 1;
}

/* --- Guard and Superguard stances --- */

/* Mario's battle poses for them (b_mario; every Play as pick has its own):
 * the Defend command's brace, and the arms thrust out of using an item */
#define GUARD_POSE "M_B_2"
#define SUPERGUARD_POSE "M_C_4"
#define STANCE_FRAMES 14

void* portAcCueDefender(void); /* ac_cue_pc.c */

static struct {
    BattleUnit* unit;
    const char* pose;
    char saved[0x40];
    u32 savedFlags;
    int t;
} sStance;

void portGuardStanceUpdate(BattleWork* wp) {
    BattleUnit* unit;
    BattleUnitPart* part;
    u32 trg;
    if (sStance.t > 0 && --sStance.t == 0) {
        /* back to the pose it had, unless something else changed it meanwhile (a hit) */
        part = sStance.unit != NULL ? BtlUnit_GetPartsPtr(sStance.unit, BtlUnit_GetBodyPartsId(sStance.unit)) : NULL;
        if (part != NULL && strcmp(part->poseName, sStance.pose) == 0) {
            strcpy(part->poseName, sStance.saved);
            part->animFlags = sStance.savedFlags | PART_ANIM_CHANGE;
        }
        sStance.unit = NULL;
    }
    if (wp == NULL) {
        return;
    }
    trg = wp->actionCommands.pad.buttonsPressedHistory[0];
    if (!(trg & (PAD_BUTTON_A | PAD_BUTTON_B))) {
        return;
    }
    /* only while an enemy's attack on Mario is coming (not a menu's A) */
    unit = (BattleUnit*)portAcCueDefender();
    if (unit == NULL || unit != BattleGetMarioPtr(wp) || unit->currentHp <= 0) {
        return;
    }
    portRuleTrace("remake_guard_stance", setting("remake_guard_stance"), "%s pressed at an attack: %s",
                  (trg & PAD_BUTTON_B) ? "B" : "A", setting("remake_guard_stance") ? "a stance shown" : "no stance");
    if (!setting("remake_guard_stance")) {
        return;
    }
    part = BtlUnit_GetPartsPtr(unit, BtlUnit_GetBodyPartsId(unit));
    if (part == NULL) {
        return;
    }
    if (sStance.t == 0) {
        strncpy(sStance.saved, part->poseName, sizeof(sStance.saved) - 1);
        sStance.savedFlags = part->animFlags;
    }
    sStance.unit = unit;
    sStance.pose = (trg & PAD_BUTTON_B) ? SUPERGUARD_POSE : GUARD_POSE;
    sStance.t = STANCE_FRAMES;
    btlDispChangeAnime(part, sStance.pose, 0);
}
