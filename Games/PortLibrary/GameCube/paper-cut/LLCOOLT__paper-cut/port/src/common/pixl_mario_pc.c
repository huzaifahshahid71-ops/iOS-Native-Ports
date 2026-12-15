/* Pixls v2: what a Pixl does to Mario (his attributes, size, body) and the host contract's emitters (pixl.h): the
 * host's story gates fed from where the Pixl's own action acts. The case and map-object drivers read the partner's
 * party->hitobjAction while its party id is the host's (casedrv.c CASE_COND_BOBBERY, mobjdrv.c MOBJ_HIT_PARTY_ACTION /
 * MOBJ_HIT_BOMB), so an emitter finds the hit object at the Pixl's point and holds it there for two frames. */
#include "port/pixl.h"
#include "port/host_jobs.h"
#include "port/spm.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <dolphin/mtx.h>
#include <dolphin/pad.h>
#include "driver/casedrv.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "battle/battle_database_common.h"
#include "system.h"

/* ---------------------------------------------------------------- Mario */

static float sScale = 1.0f; /* the draw scale asked (1 off) */
static int sScaled;         /* Mario's scale is ours now */

int pixlMarioAttr(int attr, struct HitEntry* hit) {
    const PixlDef* d = pixlDef(pixlOut());
    if (d == NULL || d->marioAttr == NULL) {
        return attr;
    }
    return d->marioAttr(attr, hit != NULL ? hitGetName(hit) : NULL);
}

/* (Mario's look, body and states are never a co-op companion's move's: pixlFieldActorNow > 0 changes nothing) */
void pixlMarioScale(float s) {
    if (pixlFieldActorNow() > 0) {
        return;
    }
    sScale = s > 0.05f ? s : 1.0f;
}

static void notYet(const char* what) {
    static const char* sSaid[8];
    int i;
    for (i = 0; i < 8 && sSaid[i] != NULL; i++) {
        if (sSaid[i] == what) {
            return;
        }
    }
    if (i < 8) {
        sSaid[i] = what;
        printf("[pixl] framework: %s not in yet (asked)\n", what);
        fflush(stdout);
    }
}

static int sSmall, sWater, sSpecSmall, sFxRotOn;
static float sSpeed = 1.0f, sFxRot, sSpecSpeed = 1.0f;

void pixlMarioSmallBody(int on) {
    if (pixlFieldActorNow() > 0) {
        return;
    }
    sSmall = on;
}

void pixlMarioFx(float rotY) {
    if (pixlFieldActorNow() > 0) {
        return;
    }
    sFxRot = rotY;
}

void pixlWaterWalk(int on) {
    if (pixlFieldActorNow() > 0) {
        return;
    }
    sWater = on;
    if (on) {
        notYet("pixlWaterWalk (use PixlDef.marioAttr to keep HIT_ATTR_DEEP_WATER off meanwhile)");
    }
}

void pixlMarioSpeed(float k) {
    if (pixlFieldActorNow() > 0) {
        return;
    }
    sSpeed = k > 0.0f ? k : 1.0f;
}

/* a field strike: the NPC struck and the Pixl's weapon that opens the battle (battle_seq.c's type 7: the party's
   first attack, its script the Pixl's) */
static NpcEntry* sStrikeNpc;
static const struct BattleWeapon* sStrikeW;
static int sStrikeFrames;   /* the touch check takes it within these frames */
static const struct BattleWeapon* sBattleW; /* the weapon for the battle it starts */

int pixlFirstStrike(struct NpcEntry* npc, const struct BattleWeapon* w) {
    if (npc == NULL || w == NULL || w->attackEvtScript == NULL || pixlOut() == 0) {
        return 0;
    }
    if (pixlFieldActorNow() > 0) {
        /* (a co-op companion's Pixl: the battle's first act runs the partner's unit, never this Pixl's move; the foe
           is left be, and the companion's own touch starts battles as every companion's does) */
        pixlLog(pixlCompanionRunning(pixlFieldActorNow()),
                "player %d's companion: no first strike on the foe at %.0f %.0f %.0f (the partner's first act)",
                pixlFieldActorNow() + 2, npc->position.x, npc->position.y, npc->position.z);
        return 0;
    }
    sStrikeNpc = npc;
    sStrikeW = w;
    sStrikeFrames = 3;
    pixlLog(pixlOut(), "first strike on the foe at %.0f %.0f %.0f", npc->position.x, npc->position.y, npc->position.z);
    return 1;
}

int pixlStrikePending(void) {
    return sStrikeNpc != NULL && sStrikeFrames > 0 && pixlOut() != 0;
}

struct NpcEntry* pixlFieldTouch(struct NpcEntry* npc, unsigned* kind) {
    const int which = pixlOut();
    const PixlDef* d = pixlDef(which);
    if (which == 0 || kind == NULL) {
        sStrikeNpc = NULL;
        return npc;
    }
    if (sStrikeNpc != NULL && sStrikeFrames > 0) {
        NpcEntry* struck = sStrikeNpc;
        sStrikeNpc = NULL;
        sBattleW = sStrikeW;
        *kind = FBAT_HIT_SHELL; /* (the partner's first strike: battle_seq.c type 7, the Pixl's weapon) */
        fbatSetAttackAnnounce(FBAT_HIT_SHELL); /* (its banner, not the touch's) */
        return struck;
    }
    /* (a foe charging into the guard, its own first strike, is struck too: a Koopa's rush) */
    if (npc != NULL && (*kind == FBAT_HIT_CONTACT || *kind == FBAT_HIT_ENEMY_FIRST) &&
        (pixlState() & PIXL_STATE_GUARD) && d != NULL && d->guardWeapon != NULL &&
        d->guardWeapon->attackEvtScript != NULL) {
        sBattleW = d->guardWeapon;
        *kind = FBAT_HIT_SHELL;
        fbatSetAttackAnnounce(FBAT_HIT_SHELL);
        pixlLog(which, "guard: a foe touched Mario, first strike");
    }
    return npc;
}

struct BattleWeapon* pixlFirstAttackWeapon(void) {
    const struct BattleWeapon* w = sBattleW;
    sBattleW = NULL;
    return (struct BattleWeapon*)w;
}

/* a spin jump's landing at xyz (Thudley's thud): the flipping floor panel (MOBJ_KururinFloor) within r takes it as
 * Mario's own spin jump's (MOBJ_HIT_SPIN_JUMP), so its main function applies the game's rules: Super Boots, the
 * distance from Mario (close: the full flip and its Star Piece; farther: the half flip), nothing standing on it */
int pixlEmitSpinJump(const float xyz[3], float r) {
    char* names[2] = {(char*)kururinName, NULL};
    MapObjectEntry* mobj;
    if (xyz == NULL) {
        return 0;
    }
    mobj = mobjNearDistCheck2(xyz[0], xyz[1], xyz[2], r > 0.0f ? r : 30.0f, names);
    if (mobj == NULL || (mobj->flags & MOBJ_FLAG_HIT)) {
        return 0;
    }
    mobj->flags |= MOBJ_FLAG_HIT;
    mobj->hitFlag = MOBJ_HIT_SPIN_JUMP;
    pixlLog(pixlOut(), "spin jump at %.0f %.0f %.0f: floor panel at %.0f %.0f %.0f", xyz[0], xyz[1], xyz[2],
            mobj->position.x, mobj->position.y, mobj->position.z);
    return 1;
}

/* each frame (pixl_core_pc.c) */
void pixlMarioFrame(void) {
    MarioWork* mario = marioGetPtr();
    const int out = pixlOut() != 0;
    if (sStrikeFrames > 0 && --sStrikeFrames == 0) {
        sStrikeNpc = NULL;
    }
    if (mario == NULL) {
        return;
    }
    if (!out) {
        sScale = 1.0f;
        sSmall = sWater = 0;
        sSpeed = 1.0f;
        sFxRot = 0.0f;
    }
    if (sScale != 1.0f) {
        mario->scale.x = mario->scale.y = mario->scale.z = sScale;
        sScaled = 1;
    } else if (sScaled) {
        mario->scale.x = mario->scale.y = mario->scale.z = 1.0f;
        sScaled = 0;
    }
    /* speed and the small body: marioSetSpec again whenever they change (its post-hook, pixlMarioSpec, applies them) */
    if (sSpeed != sSpecSpeed || sSmall != sSpecSmall) {
        sSpecSpeed = sSpeed;
        sSpecSmall = sSmall;
        marioSetSpec();
    }
    /* the draw-only turn (Slim's edge-on): Mario's own rotation, reset by his next motion's start anyway */
    if (sFxRot != 0.0f) {
        mario->rot.y = sFxRot;
        sFxRotOn = 1;
    } else if (sFxRotOn) {
        mario->rot.y = 0.0f;
        sFxRotOn = 0;
    }
}

/* marioSetSpec's post-hook (pixl_aurora.c): the Pixl's speed factor and small body over the character's spec */
void pixlMarioSpec(void) {
    MarioWork* mario = marioGetPtr();
    float k = sSpecSpeed * (sSpecSmall ? 0.75f : 1.0f);
    if (mario == NULL || pixlOut() == 0) {
        return;
    }
    if (k != 1.0f) {
        mario->baseWalkSpeed *= k;
        mario->baseDashSpeed *= k;
    }
    if (sSpecSmall) {
        mario->wPlayerCollisionBox.y *= 0.5f; /* about Tube Mode's height */
    }
}

/* ---------------------------------------------------------------- the host contract */

static HitEntry* sAction;
static int sActionFrames;
static HitEntry* sBreath[4]; /* a Pixl's gust: cloudGetHitBreathout's rays while sBreathFrames */
static int sBreathFrames;

/* the partner out when it wears its host's slot (a Pixl, or one of Luigi's partners: port/host_jobs.h), else NULL */
static PartyEntry* hostParty(void) {
    PartyEntry* party = gp != NULL && !gp->inBattle ? partyGetPtr(marioGetPartyId()) : NULL;
    return party != NULL ? portHostWornEntry(party->currentMemberId) : NULL;
}

/* the partner out with Mario (a Pixl or not), NULL none */
static PartyEntry* partnerEntry(void) {
    return gp != NULL && !gp->inBattle ? partyGetPtr(marioGetPartyId()) : NULL;
}

static void hold(PartyEntry* party, HitEntry* hit) {
    party->hitobjAction = hit;
    sAction = hit;
    sActionFrames = 2;
}

void pixlEmitFrame(void) {
    PartyEntry* party;
    if (sActionFrames > 0 && --sActionFrames == 0) {
        party = partnerEntry(); /* (a companion's blast held it there too: let go whoever is out now) */
        if (party != NULL && party->hitobjAction == sAction) {
            party->hitobjAction = NULL;
        }
        sAction = NULL;
    }
    if (sBreathFrames > 0 && --sBreathFrames == 0) {
        memset(sBreath, 0, sizeof(sBreath));
    }
}

static int bombRock(HitEntry* hit) {
    CaseEntry* c;
    if (hit == NULL) {
        return 0;
    }
    if (hitGetAttr(hit) & HIT_ATTR_MOBJ) {
        return strcmp(mobjHitObjPtrToPtr(hit)->animName, "MOBJ_BombRock") == 0;
    }
    c = caseCheckHitObj2(hit);
    return c != NULL && c->conditionId == CASE_COND_BOBBERY;
}

/* the hit object around xyz within r (eight ways, then below), the first `want` passes, else any (any != 0) */
static HitEntry* probe(const float xyz[3], float r, int (*want)(HitEntry*), int any) {
    HitCheckQuery q;
    HitEntry* hit;
    HitEntry* other = NULL;
    int i;
    for (i = 0; i < 8; i++) {
        sincosf(&q.targetDir.x, &q.targetDir.z, (float)(i * 45));
        q.targetDir.y = 0.0f;
        q.targetPos.x = xyz[0];
        q.targetPos.y = xyz[1];
        q.targetPos.z = xyz[2];
        q.targetDistance = r;
        hit = hitCheckVecFilter(&q, NULL);
        if (hit != NULL) {
            if (want == NULL || want(hit)) {
                return hit;
            }
            if (other == NULL) {
                other = hit;
            }
        }
    }
    q.targetPos.x = xyz[0];
    q.targetPos.y = xyz[1];
    q.targetPos.z = xyz[2];
    q.targetDir.x = q.targetDir.z = 0.0f;
    q.targetDir.y = -1.0f;
    q.targetDistance = r;
    hit = hitCheckVecFilter(&q, NULL);
    if (hit != NULL && (want == NULL || want(hit))) {
        return hit;
    }
    return any ? (other != NULL ? other : hit) : NULL;
}

int pixlEmitBlast(const float xyz[3]) {
    /* a co-op companion's Pixl in Bobbery's place (player 3's or 4's): its blast, at its own place. The game's bomb
       walls answer the partner's entry alone (casedrv's CASE_COND_BOBBERY, mobjdrv's party action), so one opens
       for it only while the partner out is in Bobbery's place too; the blast's foe check (the partner's bomb) isn't
       its */
    const int companion = pixlFieldActorNow() > 0;
    PartyEntry* party = companion ? partnerEntry() : hostParty();
    HitEntry* hit;
    if (companion) {
        if (pixlFieldActorHost() != PARTY_MEMBER_BOBBERY || xyz == NULL) {
            return 0;
        }
    } else if (party == NULL || party->currentMemberId != 3 || xyz == NULL) {
        return 0;
    }
    hit = probe(xyz, 50.0f, bombRock, 1);
    if (!bombRock(hit)) {
        /* Bobbery's check_front reaches 30-50 along eight rays from his body; a wall whose faces sit just past
           that (tik_01's bom_kabe_1, a set down on the pipe beside it) still blows for a blast that size: the
           nearest bomb wall of the room's own cases within 90 across and 80 up or down */
        float best = 90.0f * 90.0f;
        int i;
        for (i = 0; i < 64; i++) {
            CaseEntry* c = caseIdToPtr(i);
            HitEntry* h;
            Vec p;
            float dx, dz, d;
            if (c == NULL || c->conditionId != CASE_COND_BOBBERY || c->hitObjName[0] == '\0') {
                continue;
            }
            h = hitNameToPtr(c->hitObjName);
            if (h == NULL) {
                continue;
            }
            hitObjGetPos(c->hitObjName, &p);
            dx = p.x - xyz[0];
            dz = p.z - xyz[2];
            d = dx * dx + dz * dz;
            pixlLog(pixlOut(), "bomb wall %s at %.0f %.0f %.0f (%.0f across)", c->hitObjName, p.x, p.y, p.z, sqrtf(d));
            if (d <= best && fabsf(p.y - xyz[1]) <= 80.0f) {
                best = d;
                hit = h;
            }
        }
    }
    if (companion) {
        const int through = party != NULL && party->currentMemberId == PARTY_MEMBER_BOBBERY;
        if (through && bombRock(hit)) {
            hold(party, hit);
        }
        pixlLog(pixlCompanionRunning(pixlFieldActorNow()), "player %d's companion's blast at %.0f %.0f %.0f: %s%s",
                pixlFieldActorNow() + 2, xyz[0], xyz[1], xyz[2], hit != NULL ? hitGetName(hit) : "nothing",
                !bombRock(hit) ? ""
                : through      ? " (a bomb wall)"
                               : " (a bomb wall: the partner out isn't in Bobbery's place)");
        return through && bombRock(hit);
    }
    if (hit != NULL) {
        hold(party, hit);
    }
    fbatSandersBombTriggerOn(); /* (the field's foes in the blast: the game's own check) */
    pixlLog(pixlOut(), "blast at %.0f %.0f %.0f: %s%s", xyz[0], xyz[1], xyz[2], hit != NULL ? hitGetName(hit) : "nothing",
            bombRock(hit) ? " (a bomb wall)" : "");
    return bombRock(hit);
}

/* the shell's other field job: an item out of Mario's reach (on a ledge, past a gap) within r of xyz fetched back
   to him, as Koops' shell brings one; every Pixl in Koops' place does it through here, or a player with Pixls on loses
   those items (hei_01's Star Piece on its ledge, spm_pixl_field_*_real). Items first: the hit probe also answers with
   the floor's own parts (a_hai_1 under that ledge), which hid the Star Piece behind them, gw12_n */
static int shellFetch(const float xyz[3], float r) {
    ItemEntry* it = itemHitCheck(xyz[0], xyz[1], xyz[2], r);
    if (it == NULL) {
        return 0;
    }
    itemSetPosition(it, marioGetPtr()->position.x, marioGetPtr()->position.y, marioGetPtr()->position.z);
    itemForceGet(it);
    pixlLog(pixlOut(), "shell fetch at %.0f %.0f %.0f: item %d", xyz[0], xyz[1], xyz[2], (int)it->itemId);
    return 1;
}

int pixlEmitShellHit(const float xyz[3], float r) {
    PartyEntry* party = hostParty();
    HitEntry* hit;
    if (pixlFieldActorNow() > 0) {
        return 0; /* (Koops' shell answers the partner's entry: never a co-op companion's Pixl's) */
    }
    if (party == NULL || party->currentMemberId != 2 || xyz == NULL) {
        return 0;
    }
    if (shellFetch(xyz, r > 0.0f ? r : 20.0f)) {
        return 1;
    }
    hit = probe(xyz, r > 0.0f ? r : 20.0f, NULL, 0);
    if (hit == NULL) {
        return 0;
    }
    hold(party, hit);
    pixlLog(pixlOut(), "shell hit at %.0f %.0f %.0f: %s", xyz[0], xyz[1], xyz[2], hitGetName(hit));
    return 1;
}

/* Koops' shell's reach for a Pixl in his place whose own move stays by Mario (Barry's flung spikes),
 * and for Thoreau's hand stopped short by a ledge's face: along Mario's facing, PIXL_SHELL_Y
 * over his feet so it carries over gaps and a low step's lip, out to PIXL_SHELL_REACH or the first wall. An item on
 * the way is fetched and ends it (the shell comes back with it); what it hits (switches, blocks) is struck and it
 * goes on, each once. 1 when something answered. */
#define PIXL_SHELL_REACH 160.0f
#define PIXL_SHELL_STEP 10.0f
#define PIXL_SHELL_Y 20.0f
int pixlEmitShellReach(void) {
    MarioWork* m = marioGetPtr();
    PartyEntry* party = hostParty();
    HitEntry* struck[4] = {NULL, NULL, NULL, NULL};
    int nStruck = 0, answered = 0, i;
    float dx = 0.0f, dz = 0.0f, d;
    if (pixlFieldActorNow() > 0) {
        return 0; /* (along Mario's facing: the partner's, never a co-op companion's) */
    }
    if (m == NULL || party == NULL || party->currentMemberId != 2) {
        return 0;
    }
    movePos(&dx, &dz, 1.0f, toMovedir(m->displayDirectionTarget));
    for (d = 20.0f; d <= PIXL_SHELL_REACH; d += PIXL_SHELL_STEP) {
        const float p[3] = {m->position.x + dx * d, m->position.y + PIXL_SHELL_Y, m->position.z + dz * d};
        f32 hx, hy, hz, nx, ny, nz, dist = PIXL_SHELL_STEP;
        HitEntry* hit;
        const int wall = hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, p[0] - dx * PIXL_SHELL_STEP, p[1],
                                        p[2] - dz * PIXL_SHELL_STEP, dx, 0.0f, dz) != NULL;
        const float at[3] = {wall ? hx - dx * 4.0f : p[0], p[1], wall ? hz - dz * 4.0f : p[2]};
        if (shellFetch(at, 24.0f)) {
            pixlLog(pixlOut(), "shell reach: fetched %.0f out", d);
            return 1;
        }
        hit = probe(at, 18.0f, NULL, 0);
        for (i = 0; hit != NULL && i < nStruck; i++) {
            if (struck[i] == hit) {
                hit = NULL;
            }
        }
        if (hit != NULL && nStruck < 4) {
            struck[nStruck++] = hit;
            hold(party, hit);
            pixlLog(pixlOut(), "shell reach: struck %s %.0f out", hitGetName(hit), d);
            answered = 1;
        }
        if (wall) {
            break; /* (the shell stops at a wall, after striking what is on it) */
        }
    }
    return answered;
}

/* evt_cloud.c (TARGET_PC): blow-away piece i's hit object while it still waits for a gust */
struct HitEntry* portCloudPendingHit(s32 i);
/* evt_cloud.c (TARGET_PC): that piece blown away whole by a Pixl (its end event sets the map's flag); 1 started */
s32 portCloudGust(struct HitEntry* hit);

#define PIXL_BREATH_REACH 120.0f /* about Flurrie's gust reach (cloudGetBreathDist) */

/* the pending blow-away piece nearest xyz within r (horizontal; 80 up or down), its spot in at */
static HitEntry* cloudNear(const float xyz[3], float r, float at[3]) {
    HitEntry* best = NULL;
    float bestD = r * r;
    int i;
    for (i = 0; i < 16; i++) {
        HitEntry* hit = portCloudPendingHit(i);
        Vec p;
        float dx, dz, d;
        if (hit == NULL || hitGetName(hit) == NULL) {
            continue;
        }
        hitObjGetPos(hitGetName(hit), &p);
        dx = p.x - xyz[0];
        dz = p.z - xyz[2];
        d = dx * dx + dz * dz;
        if (d <= bestD && fabsf(p.y - xyz[1]) <= 80.0f) {
            bestD = d;
            best = hit;
            if (at != NULL) {
                at[0] = p.x;
                at[1] = p.y;
                at[2] = p.z;
            }
        }
    }
    return best;
}

int pixlEmitBreath(const float xyz[3], float dir) {
    /* (a co-op companion's Pixl in Flurrie's place: the piece's own blow-away alone, the partner's gust rays aren't
       its) */
    const int companion = pixlFieldActorNow() > 0;
    PartyEntry* party = hostParty();
    HitEntry* hit;
    float at[3];
    (void)dir;
    if (companion ? pixlFieldActorHost() != PARTY_MEMBER_FLURRIE
                  : party == NULL || party->currentMemberId != PARTY_MEMBER_FLURRIE || xyz == NULL) {
        return 0;
    }
    if (xyz == NULL) {
        return 0;
    }
    hit = cloudNear(xyz, PIXL_BREATH_REACH, at);
    if (hit == NULL) {
        pixlLog(pixlOut(), "gust at %.0f %.0f %.0f: no blow-away piece in reach", xyz[0], xyz[1], xyz[2]);
        return 0;
    }
    /* the piece's own state machine (evt_cloud_main) blows it away whole: a 2-frame ray only began the peel, and
       with no Gale Force motion it flapped back (GSWF_GOR02_WALL_COVER_BLOWN stayed 0) */
    if (!portCloudGust(hit)) {
        if (companion) {
            pixlLog(pixlCompanionRunning(pixlFieldActorNow()), "player %d's companion's gust: %s didn't start",
                    pixlFieldActorNow() + 2, hitGetName(hit));
            return 0;
        }
        sBreath[0] = hit;
        sBreathFrames = 2;
    }
    pixlLog(pixlOut(), "gust at %.0f %.0f %.0f: %s blown away (at %.0f %.0f %.0f)", xyz[0], xyz[1], xyz[2],
            hitGetName(hit), at[0], at[1], at[2]);
    return 1;
}

struct HitEntry* pixlBreathRay(int ray, int* set) {
    *set = sBreathFrames > 0 && ray >= 0 && ray < 4 && hostParty() != NULL;
    return *set ? sBreath[ray] : NULL;
}

int pixlHostGateNear(int host, const float xyz[3], float r, float at[3]) {
    HitEntry* hit;
    if (xyz == NULL || gp == NULL || gp->inBattle) {
        return 0;
    }
    if (host == PARTY_MEMBER_FLURRIE) {
        return cloudNear(xyz, r, at) != NULL;
    }
    if (host == PARTY_MEMBER_BOBBERY) {
        hit = probe(xyz, r, bombRock, 0);
        if (hit != NULL && at != NULL) {
            Vec p;
            hitObjGetPos(hitGetName(hit), &p);
            at[0] = p.x;
            at[1] = p.y;
            at[2] = p.z;
        }
        return hit != NULL;
    }
    return 0;
}

/* Vivian's hide, done by the Pixl in her place (Slim edge-on and still): vivianGetStatus answers 2 (hidden), so
   the game's own checks (fire bars, NPCs' sight, the crows' talk) treat Mario as Vivian hides him */
static int sHide;
void pixlEmitHide(int on) {
    PartyEntry* party = hostParty();
    if (pixlFieldActorNow() > 0) {
        return; /* (Vivian's hide is Mario's, never a companion's) */
    }
    on = on && party != NULL && party->currentMemberId == PARTY_MEMBER_VIVIAN;
    if (on != sHide) {
        pixlLog(pixlOut(), "hide %s (Vivian's check)", on ? "on" : "off");
    }
    sHide = on;
}

int pixlHideStatus(int* status) {
    int sx, sy;
    if (!sHide || hostParty() == NULL) {
        sHide = 0;
        return 0;
    }
    /* Vivian's hidden state also stops Mario's motion (mario.c): the stick pushed answers "not hidden", so he
       walks off and the Pixl's own frame drops the hide (moving = no longer still) */
    sx = keyGetStickX(0);
    sy = keyGetStickY(0);
    if (sx * sx + sy * sy > 20 * 20 || (keyGetButton(0) & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X))) {
        return 0;
    }
    *status = 2;
    return 1;
}

void portChuchuSniff(void); /* party_chuchu.c */

int pixlEmitSniff(void) {
    PartyEntry* party = hostParty();
    if (pixlFieldActorNow() > 0) {
        return 0; /* (Ms. Mowz's find is about Mario's place) */
    }
    if (party == NULL || party->currentMemberId != PARTY_MEMBER_MS_MOWZ) {
        return 0;
    }
    /* Ms. Mowz's own find: the nearest item, item block or hidden spot (her treasure table) near or far, the party's
       line said and the Pixl turned toward it, as her search reports it */
    portChuchuSniff();
    pixlLog(pixlOut(), "sniff: Ms. Mowz's find run");
    return 1;
}

int pixlEmitTattle(void) {
    if (pixlFieldActorNow() > 0) {
        return 0; /* (Goombella's Tattle is of what Mario faces) */
    }
    return portHostTattle();
}
