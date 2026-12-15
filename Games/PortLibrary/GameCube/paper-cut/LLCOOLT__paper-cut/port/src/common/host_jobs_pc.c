/* The host partners' field jobs by whoever wears the host's slot (port/include/port/host_jobs.h): a Pixl or one of
 * Luigi's partners. Each runs the game's own code on the wearer's partner entry (its party id is the host's), so the
 * room scripts, cases and map objects that read the partner answer as for the host. */
#include "port/host_jobs.h"
#include "port/coop_abilities.h"
#include "port/members.h"
#include "port/pixl.h"
#include "port/superluigi.h"
#include "port/ui_kit.h"
#include "port/view.h"
#include "port/players.h"

#include "port/hook_list.h"
#include "port/mod_host.h"

#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "driver/camdrv.h"
#include "driver/casedrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_cloud.h"
#include "party/party_nokonoko.h"
#include "party/party_vivian.h"
#include "party/party_yoshi.h"
#include "system.h"
#include "version.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* party_bomhei.c, party_cloud.c, party_kuribo.c (TARGET_PC blocks) */
int portBomheiBlastAt(PartyEntry* party, int fx, int wide);
void portCloudBlowFrame(PartyEntry* party, f32 dir, int blowing);
void portCloudBlowEnd(PartyEntry* party);
int portKuriboTattle(NpcEntry* npc);
int portKuriboTattleBusy(void);

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static void say(const char* fmt, ...) {
    char line[200];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    printf("[host_jobs] %s\n", line);
    fflush(stdout);
}

/* the member worn on engine slot is a Pixl or one of Luigi's partners (members.h 16..34): not the host, nor a
   Paper Mario 64 partner (whose field moves are pm64_field_pc.c's) */
static int wornByOther(int slot) {
    const int m = portMemberWorn(slot);
    return m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_COUNT;
}

PartyEntry* portHostWornEntry(int slot) {
    PartyEntry* party;
    if (gp == NULL || gp->inBattle || slot < 1 || slot > 7) {
        return NULL;
    }
    party = partyGetPtr(marioGetPartyId());
    if (party == NULL || party->currentMemberId != slot) {
        return NULL;
    }
    return pixlOut() != 0 || wornByOther(slot) ? party : NULL;
}

/* ---------------------------------------------------------------- who is really out */

static const char* hostName(int id) {
    static const char* const kNames[8] = {"none", "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian",
                                          "Ms. Mowz"};
    return id >= 0 && id < 8 ? kNames[id] : "?";
}

/* entry is Mario's field partner (the one the worn word describes) */
static int marioPartner(const PartyEntry* entry) {
    return entry != NULL && gp != NULL && !gp->inBattle && entry == partyGetPtr(marioGetPartyId()) &&
           entry->currentMemberId >= 1 && entry->currentMemberId <= 7;
}

int portFieldPartnerRealId(const PartyEntry* entry) {
    if (entry == NULL) {
        return 0;
    }
    return marioPartner(entry) ? portMemberWorn(entry->currentMemberId) : entry->currentMemberId;
}

int portFieldPartnerIsHost(const PartyEntry* entry) {
    return entry != NULL && entry->currentMemberId >= 1 && entry->currentMemberId <= 7 &&
           portFieldPartnerRealId(entry) == entry->currentMemberId;
}

int portFieldPartnerIsLuigi(const PartyEntry* entry) {
    return marioPartner(entry) && portMemberLuigi(portMemberWorn(entry->currentMemberId)) != 0;
}

int portFieldHostJobRunning(const PartyEntry* entry) {
    const PortSlFriend* f;
    if (!portFieldPartnerIsLuigi(entry)) {
        return 1;
    }
    if (entry->flags & PARTY_FLAG_IS_EVT_USE) {
        return 1; /* a script's use is always the host's job (portSlHostJobGo never holds it) */
    }
    f = portSlFriendInSlot(entry->currentMemberId);
    return f != NULL && f->hostJob != NULL && f->hostJob(entry);
}

int portFieldHostStateMasked(const PartyEntry* entry) {
    return entry != NULL && (entry->flags & PARTY_FLAG_IS_BEING_USED) && portFieldPartnerIsLuigi(entry) &&
           !portFieldHostJobRunning(entry);
}

int portFieldPartnerTalkId(void) {
    const PartyEntry* party;
    int m;
    if (gp == NULL) {
        return 0;
    }
    party = partyGetPtr(marioGetPartyId());
    if (party == NULL) {
        return 0;
    }
    m = portFieldPartnerRealId(party);
    if (portMemberLuigi(m) == 0) {
        return party->currentMemberId;
    }
    say("who's out (a script's identity check): %s, not %s: %d", portSlFriendName(portMemberLuigi(m)),
        hostName(party->currentMemberId), m);
    return m;
}

/* the engine's state as the host's getters read it, logged as it changes: his own move (neutral) or the host's job */
static void engineStateFrame(void) {
    static int sLast;   /* 0 not in use (or no friend), 1 his own move, 2 the host's job */
    static int sLastId; /* the member it was said for */
    PartyEntry* p = partyGetPtr(marioGetPartyId());
    int now = 0, m = 0;
    if (portFieldPartnerIsLuigi(p) && (p->flags & PARTY_FLAG_IS_BEING_USED)) {
        m = portFieldPartnerRealId(p);
        now = portFieldHostStateMasked(p) ? 1 : 2;
    }
    if (now != sLast || (now != 0 && m != sLastId)) {
        if (now != 0) {
            say("%s on %s's engine: %s", portSlFriendName(portMemberLuigi(m)), hostName(p->currentMemberId),
                now == 1 ? "his own move, the host's state reads neutral" : "the host's job, the host's state is live");
        }
        sLast = now;
        sLastId = m;
    }
}

/* A friend's own move (or a held job) left "in use" with its use run mode gone (a script or a room's code moved the
   entry on mid-move): nothing would clear the in-use flag again, and while it stands Mario's keys stay held as for
   the host's ability (mario.c, portFieldHostStateMasked) and no new use starts: a softlock. His own moves only ever
   run in the use run mode (3), so the flag goes once he has been out of it two frames running */
static void ownMoveNet(void) {
    static int sFrames;
    PartyEntry* p = partyGetPtr(marioGetPartyId());
    if (p == NULL || p->runMode == 3 || !portFieldHostStateMasked(p)) {
        sFrames = 0;
        return;
    }
    if (++sFrames < 2) {
        return;
    }
    sFrames = 0;
    p->flags &= ~PARTY_FLAG_IS_BEING_USED;
    say("%s's own move left in use out of the use run mode (%d): ended, Mario's keys back",
        portSlFriendName(portMemberLuigi(portFieldPartnerRealId(p))), (int)p->runMode);
}

/* Mario's facing as a unit step on the ground (dx, dz) */
static void facing(float* dx, float* dz) {
    MarioWork* m = marioGetPtr();
    *dx = 0.0f;
    *dz = 0.0f;
    if (m != NULL) {
        movePos(dx, dz, 1.0f, toMovedir(m->displayDirectionTarget));
    }
}

/* ---------------------------------------------------------------- Bobbery */

static PartyEntry* sHeld;     /* the entry whose hitobjAction a blast set, cleared after two frames */
static HitEntry* sHeldHit;
static int sHeldFrames;

int portHostBlast(PartyEntry* p, int playGameEffect) {
    int broke;
    if (p == NULL || p->currentMemberId != PARTY_MEMBER_BOBBERY) {
        return 0;
    }
    broke = portBomheiBlastAt(p, playGameEffect, 1);
    sHeld = p;
    sHeldHit = p->hitobjAction;
    sHeldFrames = 2;
    fbatSandersBombTriggerOn(); /* (the field's foes in the blast: the game's own check) */
    say("blast at the wearer's place (%.0f %.0f %.0f): %s%s", p->position.x, p->position.y, p->position.z,
        sHeldHit != NULL ? hitGetName(sHeldHit) : "nothing", broke ? " gave way" : "");
    return broke;
}

/* ---------------------------------------------------------------- Koops */

void portHostShellUse(PartyEntry* p) {
    if (p != NULL && p->currentMemberId == PARTY_MEMBER_KOOPS) {
        nokonoko_use(p);
    }
}

void portHostShellPost(PartyEntry* p) {
    if (p != NULL && p->currentMemberId == PARTY_MEMBER_KOOPS) {
        nokonoko_use_post(p);
    }
}

/* ---------------------------------------------------------------- Yoshi */

int portHostRideUse(PartyEntry* p) {
    static PartyEntry* sSaid;
    if (p == NULL || p->currentMemberId != PARTY_MEMBER_YOSHI || p != partyGetPtr(marioGetPartyId())) {
        return 0;
    }
    if ((p->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) || sSaid != p) {
        say("ride on the wearer's entry (%.0f %.0f %.0f)%s", p->position.x, p->position.y, p->position.z,
            (p->flags & PARTY_FLAG_IS_EVT_USE) ? ": a script's" : "");
        sSaid = p;
    }
    yoshi_use(p);
    return 1;
}

/* ---------------------------------------------------------------- Flurrie */

static PartyEntry* sGust; /* the entry blowing (portHostGustFrame), its work in useStruct */
static int sGustFrames;

/* sGust still one of the party's entries: a swap or a leave (partyKill) frees it with no word to us */
static int gustLive(void) {
    int i;
    if (sGust == NULL) {
        return 0;
    }
    for (i = 0; i < PORT_PARTY_SLOTS; i++) {
        if (partyGetPtr(i) == sGust) {
            return 1;
        }
    }
    sGust = NULL;
    sGustFrames = 0;
    return 0;
}

static void gustEnd(PartyEntry* p, float dir) {
    portCloudBlowFrame(p, dir, 0);
    portCloudBlowEnd(p);
    if (sGust == p) {
        sGust = NULL;
        sGustFrames = 0;
    }
}

void portHostGustFrame(PartyEntry* p, float dir, int blowing) {
    if (p == NULL || p->currentMemberId != PARTY_MEMBER_FLURRIE) {
        return;
    }
    if (!blowing) {
        if (p->useStruct != NULL) {
            gustEnd(p, dir);
            say("gust ended");
        }
        return;
    }
    if (sGust != p) {
        say("gust from the wearer's place (facing %.0f)", dir);
    }
    portCloudBlowFrame(p, dir, 1);
    sGust = p;
    sGustFrames = 2;
}

static PartyCloud* gustWork(PartyEntry** out) {
    if (!gustLive() || sGust->useStruct == NULL || sGust->currentMemberId != PARTY_MEMBER_FLURRIE) {
        return NULL;
    }
    *out = sGust;
    return (PartyCloud*)sGust->useStruct;
}

/* the game's gust getters, answered from the wearer's gust while it blows (as coop_abilities_pc.c's) */
static int breathRayPre(struct HitEntry** r, s32* ray) {
    PartyEntry* p;
    PartyCloud* cl = gustWork(&p);
    if (cl == NULL) {
        return 0;
    }
    *r = *ray == 0 ? cl->hitFront : *ray == 1 ? cl->hitDown : *ray == 2 ? cl->hitSweep[0] : *ray == 3 ? cl->hitSweep[1]
                                                                                                         : NULL;
    return 1;
}

static int breathPowerPre(f32* r, Vec* pos, f32* width) {
    PartyEntry* p;
    PartyCloud* cl = gustWork(&p);
    float power = 0.0f;
    if (cl == NULL) {
        return 0;
    }
    if (fabsf(p->position.y - pos->y - 18.0f) <= 10.0f &&
        -((0.5f * *width) - distABf(p->position.x, p->position.z, pos->x, pos->z)) <= cl->breathDist) {
        const float d = revise360(angleABf(p->position.x, p->position.z, pos->x, pos->z) - toMovedir(cl->breathDir));
        if (d <= 30.0f || d >= 330.0f) {
            power = 100.0f * fabsf(cosf(3.1415927f * d / 180.0f));
        }
    }
    *r = power;
    return 1;
}

static int breathDirPre(f32* r) {
    PartyEntry* p;
    PartyCloud* cl = gustWork(&p);
    if (cl == NULL) {
        return 0;
    }
    *r = toMovedir(cl->breathDir);
    return 1;
}

static int breathDistPre(f32* r) {
    PartyEntry* p;
    PartyCloud* cl = gustWork(&p);
    if (cl == NULL) {
        return 0;
    }
    *r = cl->breathDist;
    return 1;
}

/* ---------------------------------------------------------------- Vivian */

/* her shadow tail is hers (party.c draws it for party id 6): never drawn for a wearer */
static void noTail(PartyEntry* p) {
#if VERSION > VERSION_DEMO_JP
    p->tailFlags |= 1;
#else
    p->work.vivian.tailFlags |= 1;
#endif
}

void portHostHideUse(PartyEntry* p) {
    if (p == NULL || p->currentMemberId != PARTY_MEMBER_VIVIAN) {
        return;
    }
    vivian_use(p);
    noTail(p);
}

/* ---------------------------------------------------------------- Goombella */

/* the NPC (enemies too: foes 1) nearest xyz within r that Mario faces (60 degrees either side) */
static NpcEntry* facedNpc(const float xyz[3], float r, int foes) {
    NpcWork* nw = npcGetWorkPtr();
    NpcEntry* best = NULL;
    float bestD = r, fx, fz;
    int i;
    facing(&fx, &fz);
    for (i = 0; nw != NULL && i < nw->total; i++) {
        NpcEntry* npc = &nw->entries[i];
        float dx, dz, d;
        if (!(npc->flags & NPC_FLAG_ACTIVE) || (npc->flags & NPC_FLAG_HIDDEN) ||
            (!foes && (npc->flags & NPC_FLAG_ENEMY)) || npc->description == NULL) {
            continue;
        }
        if (fabsf(npc->position.y - xyz[1]) > 60.0f) {
            continue;
        }
        dx = npc->position.x - xyz[0];
        dz = npc->position.z - xyz[2];
        d = sqrtf(dx * dx + dz * dz);
        if (d > bestD || (d > 1.0f && (dx * fx + dz * fz) < 0.5f * d)) {
            continue;
        }
        best = npc;
        bestD = d;
    }
    return best;
}

/* the field Tattle by Mario's partner out in Goombella's slot (the game's own script reads it) */
static int tattleMarios(void) {
    MarioWork* m = marioGetPtr();
    NpcEntry* npc;
    if (m == NULL || gp == NULL || gp->inBattle || seqGetSeq() != SEQ_GAME || portKuriboTattleBusy()) {
        return 0;
    }
    npc = fbatNpcTalkCheck();
    if (npc == NULL) {
        const float at[3] = {m->position.x, m->position.y, m->position.z};
        npc = facedNpc(at, 80.0f, 1);
    }
    if (!portKuriboTattle(npc)) {
        return 0;
    }
    say("tattle: %s", npc != NULL ? npc->description : "the map object or the room");
    return 1;
}

int portHostTattle(void) {
    return portHostWornEntry(PARTY_MEMBER_GOOMBELLA) != NULL ? tattleMarios() : 0;
}

int portHostTattleAs(PartyEntry* p) {
    int h;
    if (p == NULL || gp == NULL || gp->inBattle) {
        return 0;
    }
    if (p == partyGetPtr(marioGetPartyId())) {
        return p->currentMemberId == PARTY_MEMBER_GOOMBELLA ? tattleMarios() : 0;
    }
    /* a co-op companion's entry (helpers 1, 2: players 3 and 4) */
    for (h = 1; h < 3; h++) {
        if (portCoopHelperEntry(h) == p) {
            const int ran = portCoopHelperTattle(h, 0);
            if (ran) {
                say("tattle by player %d's companion", h + 2);
            }
            return ran;
        }
    }
    return 0;
}

static const char* (*sTattleVoice)(const char* tag, NpcEntry* npc);

void portHostTattleVoiceSet(const char* (*voice)(const char* tag, NpcEntry* npc)) {
    sTattleVoice = voice;
}

const char* portHostTattleVoice(const char* tag, NpcEntry* npc) {
    return sTattleVoice != NULL && tag != NULL ? sTattleVoice(tag, npc) : tag;
}

int portHostTattleSpot(float at[3]) {
    MarioWork* m = marioGetPtr();
    NpcEntry* npc;
    if (m == NULL || at == NULL) {
        return 0;
    }
    npc = fbatNpcTalkCheck();
    if (npc == NULL) {
        const float xyz[3] = {m->position.x, m->position.y, m->position.z};
        npc = facedNpc(xyz, 80.0f, 1);
    }
    if (npc == NULL) {
        return 0;
    }
    at[0] = npc->position.x;
    at[1] = npc->position.y + (npc->height > 1.0f ? npc->height * 0.6f : 20.0f);
    at[2] = npc->position.z;
    return 1;
}

int portHostTattleBusy(void) {
    return portKuriboTattleBusy();
}

/* out LW: 1 if a tattle ran; waits (blocks the calling script) until its text is closed */
USER_FUNC(evt_host_tattle) {
    if (isFirstCall) {
        const int ran = portHostTattle();
        evtSetValue(event, event->args[0], ran);
        if (!ran) {
            return EVT_RETURN_DONE;
        }
    }
    return portHostTattleBusy() ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

/* ---------------------------------------------------------------- targets */

/* a switch or block a partner's action hits (MOBJ_HIT_PARTY_ACTION), or an item, along Mario's facing from xyz out
   to r, 20 over his feet, up to the first wall */
static int shellTarget(const float xyz[3], float r, float at[3]) {
    float dx, dz, d;
    facing(&dx, &dz);
    for (d = 20.0f; d <= r; d += 10.0f) {
        const float p[3] = {xyz[0] + dx * d, xyz[1] + 20.0f, xyz[2] + dz * d};
        f32 hx, hy, hz, nx, ny, nz, dist = 10.0f;
        HitEntry* wall = hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, p[0] - dx * 10.0f, p[1],
                                        p[2] - dz * 10.0f, dx, 0.0f, dz);
        const float q[3] = {wall != NULL ? hx - dx * 4.0f : p[0], p[1], wall != NULL ? hz - dz * 4.0f : p[2]};
        if (itemHitCheck(q[0], q[1], q[2], 24.0f) != NULL) {
            if (at != NULL) {
                memcpy(at, q, sizeof(q));
            }
            return 1;
        }
        if (wall != NULL) {
            MapObjectEntry* mobj = (hitGetAttr(wall) & HIT_ATTR_MOBJ) ? mobjHitObjPtrToPtr(wall) : NULL;
            if (mobj != NULL && (mobj->flags & MOBJ_HIT_PARTY_ACTION) && !(mobj->flags & MOBJ_FLAG_INVISIBLE)) {
                if (at != NULL) {
                    memcpy(at, q, sizeof(q));
                }
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

/* the room's CASE_COND_BOBBERY walls within r across and 80 up or down */
static int bombCase(const float xyz[3], float r, float at[3]) {
    float best = r * r;
    int i, found = 0;
    for (i = 0; i < 64; i++) {
        CaseEntry* c = caseIdToPtr(i);
        Vec p;
        float dx, dz, d;
        if (c == NULL || c->conditionId != CASE_COND_BOBBERY || c->hitObjName[0] == '\0' ||
            (c->flags & CASE_ENTRY_FLAG_TRIGGERED) || hitNameToPtr(c->hitObjName) == NULL) {
            continue;
        }
        hitObjGetPos(c->hitObjName, &p);
        dx = p.x - xyz[0];
        dz = p.z - xyz[2];
        d = dx * dx + dz * dz;
        if (d <= best && fabsf(p.y - xyz[1]) <= 80.0f) {
            best = d;
            found = 1;
            if (at != NULL) {
                at[0] = p.x;
                at[1] = p.y;
                at[2] = p.z;
            }
        }
    }
    return found;
}

/* the floor (no map object: a block isn't a way across; deep water is no floor) under x, z, from y + 30 down to 60
   under y: 1 and its height, else 0 */
static BOOL gapFloorFilter(HitCheckQuery* q, HitEntry* e) {
    (void)q;
    return (e->attributes & (HIT_ATTR_MOBJ | HIT_ATTR_DEEP_WATER)) == 0;
}

static int floorUnder(float x, float y, float z, float* at) {
    f32 hx, hy, hz, nx, ny, nz, dist = 90.0f;
    if (hitCheckFilter(gapFloorFilter, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y + 30.0f, z, 0.0f, -1.0f, 0.0f) ==
        NULL) {
        return 0;
    }
    *at = hy;
    return 1;
}

/* Yoshi's flutter gap along Mario's facing from xyz out to r: the floor gives way for wider than a jump and comes
   back at about his height, with no wall at his chest between */
#define GAP_MIN 64.0f
static int flutterGap(const float xyz[3], float r, float at[3]) {
    float dx, dz, d, h, gapFrom = -1.0f;
    facing(&dx, &dz);
    if (dx == 0.0f && dz == 0.0f) {
        return 0;
    }
    for (d = 16.0f; d <= r; d += 8.0f) {
        const float x = xyz[0] + dx * d, z = xyz[2] + dz * d;
        f32 hx, hy, hz, nx, ny, nz, dist = 8.0f;
        if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x - dx * 8.0f, xyz[1] + 20.0f, z - dz * 8.0f,
                           dx, 0.0f, dz) != NULL) {
            return 0; /* a wall before the far side */
        }
        if (!floorUnder(x, xyz[1], z, &h) || h < xyz[1] - 30.0f) {
            if (gapFrom < 0.0f) {
                gapFrom = d;
            }
            continue;
        }
        if (gapFrom < 0.0f) {
            continue; /* still on the near side */
        }
        if (d - gapFrom >= GAP_MIN && h <= xyz[1] + 20.0f) {
            if (at != NULL) {
                const float mid = 0.5f * (gapFrom + d);
                at[0] = xyz[0] + dx * mid;
                at[1] = xyz[1];
                at[2] = xyz[2] + dz * mid;
            }
            return 1;
        }
        gapFrom = -1.0f; /* a step over a crack: not a gap to flutter */
    }
    return 0;
}

/* the rooms whose story reads Vivian's hide (fire bars, sight gates, the lectures) */
static const char* const kHideRooms[] = {"bom_", "las_04", "las_05", "moo_00", "usu_00", "usu_01"};

int portHostTargetNear(int host, const float xyz[3], float r, float at[3]) {
    size_t k;
    if (xyz == NULL || gp == NULL || gp->inBattle) {
        return 0;
    }
    switch (host) {
        case PARTY_MEMBER_GOOMBELLA: {
            NpcEntry* npc = facedNpc(xyz, r, 1);
            if (npc != NULL && at != NULL) {
                at[0] = npc->position.x;
                at[1] = npc->position.y;
                at[2] = npc->position.z;
            }
            return npc != NULL;
        }
        case PARTY_MEMBER_KOOPS:
            return shellTarget(xyz, r, at);
        case PARTY_MEMBER_BOBBERY:
            return pixlHostGateNear(PARTY_MEMBER_BOBBERY, xyz, r, at) || bombCase(xyz, r, at);
        case PARTY_MEMBER_YOSHI:
            return flutterGap(xyz, r, at);
        case PARTY_MEMBER_FLURRIE:
            return pixlHostGateNear(PARTY_MEMBER_FLURRIE, xyz, r, at);
        case PARTY_MEMBER_VIVIAN:
            for (k = 0; k < sizeof(kHideRooms) / sizeof(kHideRooms[0]); k++) {
                if (strncmp(gp->currentMapName, kHideRooms[k], strlen(kHideRooms[k])) == 0) {
                    if (at != NULL) {
                        at[0] = xyz[0];
                        at[1] = xyz[1];
                        at[2] = xyz[2];
                    }
                    return 1;
                }
            }
            return 0;
        default:
            return 0;
    }
}

/* ---------------------------------------------------------------- the X prompt */

static int (*sPrompt[8])(void);
static int sPromptKind; /* drawn this frame: 1 X, 2 Hold X */
static int sPromptShown;

void portHostPromptRegister(int slot, int (*hasTarget)(void)) {
    if (slot >= 1 && slot <= 7) {
        sPrompt[slot] = hasTarget;
    }
}

static void promptDisp(CameraId camId, void* param) {
    MarioWork* m = marioGetPtr();
    Vec at, s;
    (void)camId;
    (void)param;
    if (m == NULL || sPromptKind == 0) {
        return;
    }
    at.x = m->position.x;
    at.y = m->position.y + m->wPlayerCollisionBox.y + 18.0f;
    at.z = m->position.z;
    getScreenPoint(&at, &s);
    if (portViewMirrored()) {
        s.x = -s.x;
    }
    if (m->dispFlags & MARIO_DISP_FLAG_BALLOON_ON) {
        s.x += 30.0f; /* (beside the game's "!", not over it) */
    }
    portUiText(s.x, s.y + 30.0f, PORT_UI_KEY_ICON, PORT_UI_WHITE, PORT_UI_CENTRE | PORT_UI_EDGE, 0.0f,
               sPromptKind == 2 ? portUiGameText("Hold {X}") : "{X}");
}

static void promptFrame(void) {
    const int slot = marioGetParty();
    MarioWork* m = marioGetPtr();
    PartyEntry* party;
    int kind = 0;
    if (seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && slot >= 1 && slot <= 7 && sPrompt[slot] != NULL &&
        m != NULL && (party = portHostWornEntry(slot)) != NULL && !(party->flags & PARTY_FLAG_IS_BEING_USED) &&
        marioChkKey() && m->airTimer == 0 && !(m->flags & MARIO_FLAG_PAPER_MODE) &&
        (m->currMotionId == MARIO_MOTION_STAY || (u16)(m->currMotionId - 1) <= 1)) {
        kind = sPrompt[slot]();
    }
    sPromptKind = kind;
    if (kind != 0) {
        dispEntry(CAMERA_2D, 900.0f, 1, promptDisp, NULL);
    }
    if ((kind != 0) != sPromptShown) {
        sPromptShown = kind != 0;
        if (sPromptShown) {
            say("X prompt over Mario: partner %d's job (%s)", slot, kind == 2 ? "hold" : "tap");
        } else {
            say("X prompt off");
        }
    }
}

/* ---------------------------------------------------------------- the frame */

static void frameHook(void) {
    PartyEntry* party;
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        /* (a room change or a battle remade the party: nothing of the last room's is held) */
        sHeld = NULL;
        sHeldFrames = 0;
        sGust = NULL;
        sGustFrames = 0;
        sPromptKind = 0;
        return;
    }
    if (sHeldFrames > 0 && --sHeldFrames == 0) {
        if (sHeld != NULL && sHeld->hitobjAction == sHeldHit) {
            sHeld->hitobjAction = NULL;
        }
        sHeld = NULL;
    }
    if (gustLive() && --sGustFrames <= 0) {
        gustEnd(sGust, 0.0f); /* (not fed: the caller's move ended without saying so) */
    }
    party = portHostWornEntry(PARTY_MEMBER_VIVIAN);
    if (party != NULL && portMemberLuigi(portMemberWorn(PARTY_MEMBER_VIVIAN)) != 0) {
        noTail(party);
    }
    engineStateFrame();
    ownMoveNet();
    promptFrame();
}

void portHostJobsRegister(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    /* (headless too: port/src/headless/hooks_headless.c) */
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_cloudGetHitBreathout, (void*)breathRayPre);
    portModHostAddHook(0, kSlot_cloudGetBreathPower, (void*)breathPowerPre);
    portModHostAddHook(0, kSlot_cloudGetBreathDir, (void*)breathDirPre);
    portModHostAddHook(0, kSlot_cloudGetBreathDist, (void*)breathDistPre);
}
