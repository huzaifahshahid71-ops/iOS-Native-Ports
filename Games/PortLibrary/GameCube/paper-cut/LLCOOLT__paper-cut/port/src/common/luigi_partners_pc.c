/* Luigi's partners in the main game (port/include/port/superluigi.h): Blooey, Jerry, Torque, Hayzee and Screamy from
 * Super Luigi, and Patty, the disc's unused sixth (luigi_patty_pc.c). Common code: it all runs headless.
 *
 * Each is a member of his own (port/members.h 29..34): his joined bit, rank,
 * HP, battle unit (portMemberRegisterUnit) and moves (portMemberRegisterMoves) are his, and the host's menus, units
 * and message tags are never written over. Underneath he rides his host's engine (1 Goombella, 2 Koops, 3 Bobbery,
 * 4 Yoshi, 5 Flurrie, 6 Vivian), so the story's partner gates work. While he is worn there (portMemberWorn, the
 * engine's worn word 22..27) the field draws and moves him: the engine's model name, pose table and field move are
 * his, put on and taken off here (swapIn / swapOut).
 *
 * Setting "luigi_partners" (Adventure > Style and hero): 0 Off, 1 On (2, an older build's "Luigi & his partners", is
 * read as On: luigi_setting_pc.c). */
#include "port/superluigi.h"
#include "port/superluigi_evt.h"
#include "port/superluigi_lang.h"
#include "port/gameplus.h"
#include "port/costume.h"
#include "port/host_jobs.h"
#include "port/luigi.h"
#include "port/luigi_join.h"
#include "port/ap_native.h"
#include "port/replay.h"
#include "port/hook_list.h"
#include "port/members.h"
#include "port/mod_host.h"
#include "port/pm64.h"
#include "port/spm.h"
#include "port/save_words.h"
#include "port/tr.h"
#include "battle/battle.h"
#include "battle/battle_attack_audience.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "data/party_data.h"
#include "driver/animdrv.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "win/win_main.h"
#include "system.h"
#include "pmario_sound.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

extern BattleUnitSetup entryunit_party[7];

/* Statue boss battle check used by Blooey's Blooey Toss (not active in main game) */
int portSlBossBattle(void) {
    return 0;
}

const PortSlFriend* portSlGetFriend(int friendId) {
    static const PortSlFriend* (*const kGet[PORT_SL_FRIENDS])(void) = {
        NULL,
        portSlFriendBlooey,
        portSlFriendJerry,
        portSlFriendTorque,
        portSlFriendHayzee,
        portSlFriendScreamy,
        portSlFriendPatty,
    };
    return friendId > 0 && friendId < PORT_SL_FRIENDS && kGet[friendId] != NULL ? kGet[friendId]() : NULL;
}

const char* portSlFriendName(int friendId) {
    return portMemberName(portMemberOfLuigi(friendId)); /* (English: the lang tables carry each language's) */
}

/* --- Message overrides (move names, descriptions, and active slot names) --- */

#define SL_MSG_MAX 256
static struct {
    char tag[64];
    char text[512];
    int used;
} sMsgs[SL_MSG_MAX];
static int sMsgCount;

void portSlSetMessage(const char* tag, const char* text) {
    int i;
    if (tag == NULL || tag[0] == '\0') {
        return;
    }
    for (i = 0; i < sMsgCount; i++) {
        if (strcmp(sMsgs[i].tag, tag) == 0) {
            if (text == NULL) {
                sMsgs[i].used = 0;
                sMsgs[i].text[0] = '\0';
            } else {
                snprintf(sMsgs[i].text, sizeof(sMsgs[i].text), "%s", text);
                sMsgs[i].used = 1;
            }
            return;
        }
    }
    if (text == NULL || sMsgCount >= SL_MSG_MAX) {
        return;
    }
    snprintf(sMsgs[sMsgCount].tag, sizeof(sMsgs[sMsgCount].tag), "%s", tag);
    snprintf(sMsgs[sMsgCount].text, sizeof(sMsgs[sMsgCount].text), "%s", text);
    sMsgs[sMsgCount].used = 1;
    sMsgCount++;
}

const char* portSlTagText(const char* tag, const char* english) {
    int i;
    if (tag != NULL) {
        for (i = 0; i < sMsgCount; i++) {
            if (sMsgs[i].used && strcmp(sMsgs[i].tag, tag) == 0) {
                return sMsgs[i].text;
            }
        }
    }
    return english;
}

/* (through the text system: a translation where the tables have one, in the release's encoding) */
const char* portSlPartnerMsg(const char* tag) {
    int i;
    if (tag == NULL) {
        return NULL;
    }
    for (i = 0; i < sMsgCount; i++) {
        if (sMsgs[i].used && strcmp(sMsgs[i].tag, tag) == 0) {
            return portTrGameNoPlayAs(sMsgs[i].text);
        }
    }
    return NULL;
}

/* --- His place: the engine's field tables while he is worn there --- */

/* the engines (party ids) and their entryunit_party rows (Goombella, Koops, Yoshi, Flurrie, Vivian, Bobbery, Mowz) */
static const struct {
    int partyId, entry;
} kSlots[] = {
    {1, 0}, {2, 1}, {3, 5}, {5, 3}, {6, 4}, {4, 2},
};
#define SLOTS ((int)(sizeof(kSlots) / sizeof(kSlots[0])))

static struct {
    const PortSlFriend* in;
    PartyData field;      /* the host's own field entry, while he is in */
    char* poses[15];      /* the host's own pose names */
    int posesSaved;
} sSlot[SLOTS];

/* his battle unit, a member's own (portMemberRegisterUnit): the host's entry with his kind */
static BattleUnitSetup sSetup[PORT_SL_FRIENDS];

static int sFriends;        /* PORT_SL_BIT per friend in his engine's place now */
static int sRefreshPending; /* refresh field partner once SEQ_GAME is active */
/* the pose table to put on an engine once its old partner has gone (its model still out asks for the old names:
 * "[anim] pose name not found: 'S_1' in 'c_pnk'") */
static int sPosesPending;
/* the relook hold (members_pc.c relookSlot, portLuigiSlotLook): the party slot drawn in its old look while the game's
 * own switch takes it away; its engine's tables wait for that, the switch brings the new one out */
static int sHoldSlot = -1;
static void slotUse(PartyEntry* party);
static void slotPost(PartyEntry* party);
static void (*sUseNow[SLOTS])(PartyEntry*); /* the field move running in each slot: his own or his host's (slotUse) */

static int slotIndex(int partyId) {
    int i;
    for (i = 0; i < SLOTS; i++) {
        if (kSlots[i].partyId == partyId) {
            return i;
        }
    }
    return -1;
}

const PortSlFriend* portSlFriendInSlot(int partyId) {
    const int i = slotIndex(partyId);
    return i >= 0 ? sSlot[i].in : NULL;
}

int portSlFriendWalks(int partyId) {
    const PortSlFriend* f = portSlFriendInSlot(partyId);
    return f != NULL && f->walks;
}

/* the engine out with Mario, held in its old look by the relook (its switch on the way) */
static int heldOut(int partyId) {
    const PartyEntry* party;
    return sHoldSlot >= 0 && (party = partyGetPtr(sHoldSlot)) != NULL && party->currentMemberId == partyId;
}

static void refreshFieldPartner(int partyId) {
    if (heldOut(partyId)) {
        return; /* (the game's own switch takes the old look away and brings the new one: win_main.c 100-102) */
    }
    if (gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && marioGetParty() == partyId &&
        partyGetPtr(marioGetPartyId()) != NULL) {
        marioPartyKill();
        marioPartyEntry(partyId);
    } else if (partyId >= 1 && partyId <= 7) {
        sRefreshPending |= (1 << partyId);
    }
}

/* the pose names on engine slot i: his, or the host's own */
static void posesPut(int i) {
    const PortSlFriend* f = sSlot[i].in;
    if (f != NULL && f->fieldPoses != NULL) {
        memcpy(partyPoseTbl[kSlots[i].partyId], f->fieldPoses, sizeof(sSlot[i].poses));
    } else if (sSlot[i].posesSaved) {
        memcpy(partyPoseTbl[kSlots[i].partyId], sSlot[i].poses, sizeof(sSlot[i].poses));
    }
}

/* now, unless the engine's old model is still out (about to be swapped, or held by the relook) */
static void posesLater(int i) {
    const int partyId = kSlots[i].partyId;
    if (heldOut(partyId) || (gp != NULL && (seqGetSeq() != SEQ_GAME || gp->inBattle) &&
                             marioGetParty() == partyId && partyGetPtr(marioGetPartyId()) != NULL)) {
        sPosesPending |= 1 << partyId;
    } else {
        sPosesPending &= ~(1 << partyId);
        posesPut(i);
    }
}

static void swapIn(const PortSlFriend* f) {
    const int i = slotIndex(f->partyId);
    if (i < 0 || sSlot[i].in != NULL) {
        return;
    }
    sSlot[i].in = f;
    sSlot[i].field = partyDataTbl[f->partyId];
    if (!sSlot[i].posesSaved) {
        memcpy(sSlot[i].poses, partyPoseTbl[f->partyId], sizeof(sSlot[i].poses));
        sSlot[i].posesSaved = 1;
    }
    sUseNow[i] = NULL;
    partyDataTbl[f->partyId].name = (char*)f->model;
    /* his field move, or his host's where the story needs the host's (slotUse) */
    partyDataTbl[f->partyId].use_func = slotUse;
    partyDataTbl[f->partyId].post_func = slotPost;
    posesLater(i);
    if (f->battleUnit != NULL && f->id < PORT_SL_FRIENDS && sSetup[f->id].unitKindParams != NULL) {
        sSetup[f->id].unitKindParams = f->battleUnit(); /* (his moves made again: his rank now) */
    }
    if (f->swapped != NULL) {
        f->swapped(1);
    }
    refreshFieldPartner(f->partyId);
    printf("[luigi_partners] %s in partner slot %d\n", f->name, f->partyId);
    fflush(stdout);
}

static void swapOut(int i) {
    const PortSlFriend* f = sSlot[i].in;
    int partyId;
    if (f == NULL) {
        return;
    }
    partyId = f->partyId;
    partyDataTbl[partyId] = sSlot[i].field;
    sSlot[i].in = NULL;
    sUseNow[i] = NULL;
    posesLater(i);
    if (f->swapped != NULL) {
        f->swapped(0);
    }
    refreshFieldPartner(partyId);
    printf("[luigi_partners] %s out of partner slot %d\n", f->name, partyId);
    fflush(stdout);
}

static void swapFriends(int mask) {
    int id, i;
    for (i = 0; i < SLOTS; i++) {
        if (sSlot[i].in != NULL && !(mask & PORT_SL_BIT(sSlot[i].in->id))) {
            swapOut(i);
        }
    }
    for (id = 1; id < PORT_SL_FRIENDS; id++) {
        const PortSlFriend* f = portSlGetFriend(id);
        if ((mask & PORT_SL_BIT(id)) && f != NULL) {
            swapIn(f);
        }
    }
    sFriends = mask;
}

/* --- Field ability points & evt helpers --- */

static PortSlPoint sPoints[PORT_SL_ABILITIES][PORT_SL_POINTS];
static int sAbilityDone;
/* A friend's own field move's steps (portSlFieldUse's script, portSlFieldHeld's beat): his own, never the host
   entry's useMotionId. Written there (0/1/11, 300), the host's getters read them as her ability: vivianGetStatus 4,
   nokonokoGetStatus 1 or 7, cloudGetBreathPower Gale Force (playtest 3's Boggly Woods crash) */
enum { OWN_IDLE, OWN_START, OWN_SCRIPT, OWN_END, OWN_HELD };
static struct {
    PartyEntry* party;
    int step;
} sOwnStep;

PortSlPoint* portSlPointGet(int ability, int id) {
    if (ability < 0 || ability >= PORT_SL_ABILITIES || id < 0 || id >= PORT_SL_POINTS) {
        return NULL;
    }
    return &sPoints[ability][id];
}

PortSlPoint* portSlPointNear(int ability, float x, float z, int* end) {
    PortSlPoint* best = NULL;
    float bestD = 1e9f;
    int i;
    if (ability < 0 || ability >= PORT_SL_ABILITIES) {
        return NULL;
    }
    for (i = 0; i < PORT_SL_POINTS; i++) {
        PortSlPoint* p = &sPoints[ability][i];
        float d0, d1;
        if (!p->on) {
            continue;
        }
        d0 = hypotf(x - p->x, z - p->z);
        d1 = hypotf(x - p->x2, z - p->z2);
        if (d0 <= p->radius && d0 < bestD) {
            best = p;
            bestD = d0;
            if (end != NULL) {
                *end = 0;
            }
        }
        if (d1 <= p->radius && d1 < bestD) {
            best = p;
            bestD = d1;
            if (end != NULL) {
                *end = 1;
            }
        }
    }
    return best;
}

void* portSlPointRun(int ability, PortSlPoint* point) {
    EventEntry* e;
    if (point == NULL || point->script == NULL) {
        return NULL;
    }
    point->used = 1;
    e = evtEntry((EvtWord*)point->script, 0, 0);
    if (e != NULL) {
        e->lwData[0] = (EvtWord)(point - sPoints[ability]);
    }
    return e;
}

USER_FUNC(evt_sl_point_off) {
    PortSlPoint* p = portSlPointGet((int)evtGetValue(event, event->args[0]), (int)evtGetValue(event, event->args[1]));
    (void)isFirstCall;
    if (p != NULL) {
        p->on = 0;
    }
    return EVT_RETURN_DONE;
}

/* in: a label: Luigi's position and LW(0)-LW(2) to the log */
USER_FUNC(evt_sl_where) {
    MarioWork* m = marioGetPtr();
    (void)isFirstCall;
    if (m != NULL && gp != NULL) {
        printf("[luigi_partners] %s: %s luigi %.0f %.0f %.0f lw %d %d %d\n",
               (const char*)evtGetValue(event, event->args[0]), gp->currentMapName, m->position.x, m->position.y,
               m->position.z, (int)event->lwData[0], (int)event->lwData[1], (int)event->lwData[2]);
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* in: a story pose of Luigi's (SL_HANG, ...) or 0: Luigi in the field plays it whatever Mario's is, until 0
   (port/include/port/luigi.h portLuigiSetStoryAnim: the nearest pose his model has, J_1B's arms up for the hang) */
USER_FUNC(evt_luigi_story_pose) {
    (void)isFirstCall;
    portLuigiSetStoryAnim((const char*)evtGetValue(event, event->args[0]));
    return EVT_RETURN_DONE;
}

/* --- prompts: the game's announcement window over the screen, for ms (msgdrv tags; the friends' own lines) --- */

static const char* sPrompt;
static int sPromptFrames;

void portSlPrompt(const char* tag, int ms) {
    sPrompt = ms > 0 ? tag : NULL;
    sPromptFrames = ms > 0 ? (ms * 60 + 999) / 1000 : 0;
}

static void promptDisp(CameraId cameraId, void* param) {
    const char* text = msgSearch((const char*)param);
    u16 lines = 0;
    u16 width;
    f32 x, y;
    (void)cameraId;
    if (text == NULL) {
        return;
    }
    width = FontGetMessageWidthLine(text, &lines);
    lines++;
    x = -(f32)((s32)width / 2);
    y = 170.0f;
    windowDispGX_Waku_col(0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, x - 10.0f, -29.0f + (3.0f + y), (f32)((s32)width + 20),
                          (f32)(s32)(lines * 29 + 3), 10.0f);
    FontDrawStart();
    FontDrawMessage((s32)x, (s32)y - 29, text);
}

static void promptFrame(void) {
    if (sPrompt == NULL) {
        return;
    }
    if (--sPromptFrames <= 0 || seqGetSeq() == SEQ_MAP_CHANGE) {
        sPrompt = NULL;
        return;
    }
    dispEntry(CAMERA_2D, 900.0f, 1, promptDisp, (void*)sPrompt);
}

/* in: a tag and how long (ms; 0 hides it) */
USER_FUNC(evt_sl_prompt) {
    (void)isFirstCall;
    portSlPrompt((const char*)evtGetValue(event, event->args[0]), (int)evtGetValue(event, event->args[1]));
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_sl_ability_done) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    (void)event;
    (void)isFirstCall;
    sAbilityDone = 1;
    marioStSystemLevel(0);
    if (party != NULL && (party->flags & PARTY_FLAG_IS_BEING_USED)) {
        partyChgRunMode(party, 2);
        partyChgMoveMode(party, 0);
        partyChgMot(party, 0);
        partyChgPoseId(party, 1);
        party->flags &= ~PARTY_FLAG_IS_BEING_USED;
        sOwnStep.step = OWN_IDLE;
        party->moveFrames = 0;
    }
    return EVT_RETURN_DONE;
}

/* --- The field move in a friend's slot: his own, or his host's job done by him ---
 *
 * The main story never waits on a Super Luigi ability point (none are placed in the main game's rooms), but it does
 * wait on bomb walls, shell switches, gusts and hides. So a friend's field move does his host partner's job, with his
 * own model and his poses for the host's (portSlPoseAlias):
 *   Blooey  (Goombella) his own: Swim at a swim point, else Ink Squirt at the foe in front (a first strike)
 *   Jerry   (Bobbery)   his own Blast, walked out to a bomb wall or rock in reach (portHostBlast: the wall gives way;
 *                       a foe caught: a first strike)
 *   Torque  (Koops)     his own use: Koops's shell (switches, items, foes), his Tune-up at a tune point
 *   Hayzee  (Flurrie)   Flurrie's gust (what it reveals, moves or blows away)
 *   Screamy (Vivian)    Vivian's hide (Luigi in Screamy's shadow), his own float at a float point
 * Chosen as the move starts, kept to its end (the host's post function with the host's move). */

static int ownFieldMove(const PortSlFriend* f, PartyEntry* party) {
    MarioWork* m = marioGetPtr();
    (void)party;
    if (m == NULL) {
        return 1;
    }
    switch (f->id) {
        case PORT_SL_FRIEND_BLOOEY:
        case PORT_SL_FRIEND_JERRY:  /* (his own walk to the wall and blast: portHostBlast gives the wall way) */
        case PORT_SL_FRIEND_TORQUE: /* (his own use picks Koops's shell or his Tune-up) */
        case PORT_SL_FRIEND_PATTY:  /* (his own use: Yoshi's ride on his entry, or his Hop: portHostRideUse) */
            return 1;
        case PORT_SL_FRIEND_SCREAMY:
            return portSlPointNear(PORT_SL_ABILITY_FLOAT, m->position.x, m->position.z, NULL) != NULL;
        default:
            return 0;
    }
}

/* --- A host's job held: a friend who joined before his host does no host-only job (bomb
 * walls, shell switches and far items, gust spots, hide spots, ride and flutter gaps), so no story gate opens early.
 * It fails quietly, as a partner's ability does with nothing to use it on: the game's "can't" sound and a beat, no
 * text. A script's use (PARTY_FLAG_IS_EVT_USE) is never held: the story asked for it. */


int portSlHostJobGo(int friendId, PartyEntry* party) {
    if (party != NULL && (party->flags & PARTY_FLAG_IS_EVT_USE)) {
        return 1;
    }
    if (portLuigiHostJobAllowed(friendId)) {
        return 1;
    }
    (void)portLuigiHostJobHeld(friendId); /* (its log; the line is not shown: a held job is quiet) */
    return 0;
}

void portSlFieldHeld(PartyEntry* party) {
    if ((party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) || sOwnStep.party != party || sOwnStep.step != OWN_HELD) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
        partyChgMoveMode(party, 0);
        partyChgMot(party, 0);
        partyChgPoseId(party, 1);
        psndSFXOn("SFX_SYS_MENU_NG1");
        party->moveFrames = 24;
        sOwnStep.party = party;
        sOwnStep.step = OWN_HELD;
    }
    if (--party->moveFrames <= 0) {
        partyChgRunMode(party, 2);
        partyChgMoveMode(party, 0);
        partyChgMot(party, 0);
        partyChgPoseId(party, 1);
        party->flags &= ~PARTY_FLAG_IS_BEING_USED;
        sOwnStep.step = OWN_IDLE;
        party->moveFrames = 0;
    }
    partyChkGnd(party);
}

static void slotUse(PartyEntry* party) {
    const int i = slotIndex(party->currentMemberId);
    const PortSlFriend* f = i >= 0 ? sSlot[i].in : NULL;
    if (f == NULL) {
        if (i >= 0 && sSlot[i].field.use_func != NULL) {
            sSlot[i].field.use_func(party);
        }
        return;
    }
    if ((party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) || sUseNow[i] == NULL) {
        const int own = ownFieldMove(f, party) || sSlot[i].field.use_func == NULL;
        sUseNow[i] = own                                ? f->fieldUse
                     : portSlHostJobGo(f->id, party) ? sSlot[i].field.use_func
                                                        : portSlFieldHeld;
        printf("[luigi_partners] %s's field move: %s\n", f->name,
               own ? "his own" : sUseNow[i] == portSlFieldHeld ? "his host's job, held" : "his host's job");
        fflush(stdout);
    }
    sUseNow[i](party);
}

static void slotPost(PartyEntry* party) {
    const int i = slotIndex(party->currentMemberId);
    const PortSlFriend* f = i >= 0 ? sSlot[i].in : NULL;
    void (*post)(PartyEntry*);
    if (f == NULL) {
        return;
    }
    post = sUseNow[i] == portSlFieldHeld                                 ? NULL
           : sUseNow[i] != NULL && sUseNow[i] == sSlot[i].field.use_func ? sSlot[i].field.post_func
                                                                         : f->fieldPost;
    if (post != NULL) {
        post(party);
    }
}

/* --- A friend's field move reaching a foe: his own first strike (npcdrv.c, battle_seq.c) --- */

static NpcEntry* sStrikeNpc;
static BattleWeapon* sStrikeW;
static int sStrikeFrames;
static BattleWeapon* sBattleW;

static int strikeable(const NpcEntry* npc) {
    return npc != NULL &&
           (npc->flags & (NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) == (NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY) &&
           !(npc->flags & (NPC_FLAG_NO_FIELD_ATTACK | NPC_FLAG_INTANGIBLE | NPC_FLAG_KOOPA_MODE)) &&
           !(npc->jumpFlags & NPC_STATUS_DEAD) && !npc->fbatHitCooldown;
}

NpcEntry* portSlStrikeFind(float x, float y, float z, float reach) {
    NpcWork* nw = npcGetWorkPtr();
    NpcEntry* hit = NULL;
    float best = reach;
    int i;
    for (i = 0; nw != NULL && i < nw->total; i++) {
        NpcEntry* npc = &nw->entries[i];
        float d;
        if (!strikeable(npc) || y >= npc->position.y + npc->height + 20.0f || y + 40.0f <= npc->position.y) {
            continue;
        }
        d = hypotf(npc->position.x - x, npc->position.z - z) - 0.5f * npc->width;
        if (d < best) {
            best = d;
            hit = npc;
        }
    }
    return hit;
}

int portSlFirstStrike(NpcEntry* npc, BattleWeapon* w) {
    if (!strikeable(npc) || w == NULL || w->attackEvtScript == NULL || gp == NULL || gp->fbatData == NULL ||
        gp->fbatData->mode != 1) {
        return 0;
    }
    sStrikeNpc = npc;
    sStrikeW = w;
    sStrikeFrames = 6;
    return 1;
}

NpcEntry* portSlFieldTouch(NpcEntry* npc, unsigned* kind) {
    NpcEntry* struck = sStrikeNpc;
    if (npc != NULL || kind == NULL || struck == NULL || sStrikeFrames <= 0) {
        return npc;
    }
    sStrikeNpc = NULL;
    sStrikeFrames = 0;
    if (!strikeable(struck)) {
        return npc;
    }
    sBattleW = sStrikeW;
    *kind = FBAT_HIT_SHELL; /* (the partner's first strike: battle_seq.c type 7, his weapon) */
    fbatSetAttackAnnounce(FBAT_HIT_SHELL);
    printf("[luigi_partners] first strike on '%s'\n", struck->description);
    fflush(stdout);
    return struck;
}

BattleWeapon* portSlFirstAttackWeapon(int type) {
    BattleWeapon* w = sBattleW;
    const PortSlFriend* f;
    sBattleW = NULL;
    if (type == 7 && w != NULL) {
        return w;
    }
    /* the game's own partner strikes (Koops's shell, Bobbery's blast) by the friend in that slot: his own move */
    f = type == 7 ? portSlFriendInSlot(2) : type == 8 ? portSlFriendInSlot(3) : NULL;
    if (f != NULL && f->firstStrike != NULL && f->firstStrike->attackEvtScript != NULL &&
        marioGetParty() == f->partyId) {
        return f->firstStrike;
    }
    return NULL;
}

void portSlFieldUse(PartyEntry* party, void* script) {
    if ((party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) || sOwnStep.party != party ||
        ((sOwnStep.step == OWN_IDLE || sOwnStep.step == OWN_HELD) && (party->flags & PARTY_FLAG_IS_BEING_USED))) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
        partyChgMoveMode(party, 0);
        partyChgMot(party, 0);
        partyChgPoseId(party, 1);
        party->moveFrames = 100;
        sOwnStep.party = party;
        sOwnStep.step = OWN_START;
    }
    switch (sOwnStep.step) {
        case OWN_START:
            sAbilityDone = 0;
            evtEntryType((EvtWord*)script, 0, 0, 26);
            marioStSystemLevel(1);
            sOwnStep.step = OWN_SCRIPT;
            break;
        case OWN_SCRIPT:
            if (!sAbilityDone) {
                break;
            }
            marioStSystemLevel(0);
            party->moveFrames = 5;
            sOwnStep.step = OWN_END;
            /* fall through */
        case OWN_END:
            if (--party->moveFrames > 0) {
                break;
            }
            partyChgRunMode(party, 2);
            partyChgMoveMode(party, 0);
            partyChgMot(party, 0);
            partyChgPoseId(party, 1);
            party->flags &= ~PARTY_FLAG_IS_BEING_USED;
            sOwnStep.step = OWN_IDLE;
            break;
    }
    partyChkGnd(party);
}

/* the host's own field poses (party_nokonoko.c, party_cloud.c, party_vivian.c, party_bomhei.c) as each friend's:
 * own, else (until his model has it) fallback, a pose the pack has */
static const struct {
    int friendId;
    const char* file;
    const char* host;
    const char* own;
    const char* fallback;
} kHostPoses[] = {
    {PORT_SL_FRIEND_TORQUE, "c_lp_met", "PNK_K_2", "F_3", "A_1A"},       /* tucks into his shell, aimed */
    {PORT_SL_FRIEND_TORQUE, "c_lp_met", "PNK_A_1", "A_1B", "A_1B"},      /* the shell's spin */
    {PORT_SL_FRIEND_HAYZEE, "c_lp_pansy", "PWD_A_5", "F_1", "F_1"},      /* the breath in: his song's wind-up */
    {PORT_SL_FRIEND_HAYZEE, "c_lp_pansy", "PWD_A_6", "F_3", "F_2"},      /* the gust: his belt */
    {PORT_SL_FRIEND_HAYZEE, "c_lp_pansy", "PWD_S_1", "S_1", "S_1"},
    {PORT_SL_FRIEND_HAYZEE, "c_lp_pansy", "PWD_Z_1", "Z_1", "Z_1"},
    {PORT_SL_FRIEND_SCREAMY, "c_lp_moa", "PTR_A2_1", "F_4", "E_1"},      /* wraps Luigi in his shade */
    {PORT_SL_FRIEND_SCREAMY, "c_lp_moa", "PTR_A2_2", "F_5", "F_3"},      /* a dark puddle with two eyes */
    {PORT_SL_FRIEND_SCREAMY, "c_lp_moa", "PTR_A2_3", "F_5", "F_3"},
    {PORT_SL_FRIEND_SCREAMY, "c_lp_moa", "PTR_A2_4", "F_6", "E_1"},      /* out again */
};

/* the model data of the pose playing file (the partner out's field pose, else a battle unit's): NULL unknown */
static AnimationPoseData* modelData(const char* file) {
    PartyEntry* party = gp != NULL ? partyGetPtr(marioGetPartyId()) : NULL;
    AnimationPoseData* d;
    if (party == NULL || party->paperAnimGroup < 0) {
        return NULL;
    }
    d = animPoseGetAnimBaseDataPtr(party->paperAnimGroup);
    return d != NULL && strcmp(d->fileName, file) == 0 ? d : NULL;
}

const char* portSlPoseOr(int poseId, const char* want, const char* fallback) {
    AnimationPoseData* d = poseId >= 0 ? animPoseGetAnimBaseDataPtr(poseId) : NULL;
    if (want == NULL || d == NULL) {
        return fallback != NULL ? fallback : want;
    }
    return portCosmeticFindAnim(d, want) != NULL || fallback == NULL ? want : fallback;
}

const char* portSlHostPose(int friendId, const char* hostPose) {
    size_t k;
    if ((uintptr_t)hostPose < 0x10000) {
        return NULL;
    }
    if (friendId == PORT_SL_FRIEND_PATTY) {
        return portSlPattyHostPose(hostPose); /* (Yoshi's ride poses as his: luigi_patty_pc.c) */
    }
    for (k = 0; k < sizeof(kHostPoses) / sizeof(kHostPoses[0]); k++) {
        if (kHostPoses[k].friendId == friendId && strcmp(hostPose, kHostPoses[k].host) == 0) {
            AnimationPoseData* d = modelData(kHostPoses[k].file);
            return d != NULL && portCosmeticFindAnim(d, kHostPoses[k].own) != NULL ? kHostPoses[k].own
                                                                                   : kHostPoses[k].fallback;
        }
    }
    return NULL;
}

const char* portSlPoseAlias(const char* file, const char* name) {
    size_t k;
    if (file == NULL || (uintptr_t)name < 0x10000) {
        return name;
    }
    if (strncmp(file, "c_lp_", 5) != 0) {
        return name;
    }
    if (strcmp(file, "c_lp_hannya") == 0) {
        /* Patty's (Yoshi's PYS_ poses, and the nearest he has until his recipe made it: luigi_patty_pc.c) */
        return portSlPattyPoseAlias(name);
    }
    for (k = 0; k < sizeof(kHostPoses) / sizeof(kHostPoses[0]); k++) {
        const PortSlFriend* f;
        if (strcmp(name, kHostPoses[k].host) == 0 && strcmp(file, kHostPoses[k].file) == 0 &&
            (sFriends & PORT_SL_BIT(kHostPoses[k].friendId)) &&
            (f = portSlGetFriend(kHostPoses[k].friendId)) != NULL && portSlFriendInSlot(f->partyId) == f) {
            const char* own = portSlHostPose(f->id, name);
            return own != NULL ? own : name;
        }
    }
    if (strncmp(name, "KNP_", 4) == 0 || strncmp(name, "BOM_", 4) == 0) {
        return name + 4;
    }
    return name;
}

/* --- A friend's trips across the stage ---
 * MovePosition (and Jump/DivePosition) never turn a unit, so a friend went home backwards, still facing the foe or
 * Luigi. Turned toward the spot first, as Mario's partners do before a trip (CalculateFaceDirection on the x), and
 * back to the foes once there (ResetFaceDirection). */

/* call as a child: turns the friend toward x = LW(0); LW(15) is overwritten */
EVT_BEGIN(portSlFriendFaceTo)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    RETURN
EVT_END()

/* call as a child: turned toward his place, he runs home at his set move speed (pose set by the caller), then faces
   the foes again; LW(0)-LW(2) end as his home position, LW(15) is overwritten */
EVT_BEGIN(portSlFriendGoHome)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL_CHILD(portSlFriendFaceTo)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* --- X at a troublemaker in the audience (battle_seq_command.c's actType 11): the friend's own run at him ---
 * Every friend's unit data tag 6 (btlataudGetAttackEventPtr). Their hosts' events played the hosts' named poses
 * (Yoshi's waits for PYS_A3_1 to finish, which no friend's model has), and the appeal some friends had there never
 * hit the member, so the battle waited on him for ever. This one plays pose types only (every friend's pose table
 * has them) and always ends: Goombella's run, jump and bonk, as Mario's partners do it. */
EVT_BEGIN(portSlFriendAudienceAttack)
    /* off the stage's back edge */
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetStageSize, LW(3), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetFaceDirection, BTL_UNIT_SELF, LW(4))
    SET_VALUE(LW(8), LW(3))
    MULTIPLY(LW(8), LW(4))
    MULTIPLY(LW(8), -1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(8), LW(2), 1, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(9))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(8), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF) /* (off stage: the audience spot below is from his facing) */
    WAIT_FRAMES(20)
    /* in at the audience's edge, the camera on him, up to the member */
    CALL(_get_attack_aud_no, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetStageAudienceAreaSize, LW(4), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetFaceDirection, BTL_UNIT_SELF, LW(5))
    SET_VALUE(LW(6), LW(4))
    MULTIPLY(LW(6), LW(5))
    MULTIPLY(LW(6), -1)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(6), LW(1), LW(2))
    CALL(evt_btl_camera_set_mode, 0, 13)
    CALL(evt_btl_camera_set_homing_unit_audience, 0, BTL_UNIT_SELF, 1, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 100)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 50)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY_DEFAULT)
    WAIT_FRAMES(15)
    /* the jump onto him, and the bonk */
    CALL(_get_attack_aud_no, LW(3), LW(0), LW(1), LW(2))
    ADD(LW(1), 28)
    ADD(LW(2), 5)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, 49)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, -1)
    CALL(_attack_aud, LW(3), 0)
    CALL(evt_btl_camera_set_mode, 0, 3)
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        WAIT_MS(1500)
        CALL(evt_btl_camera_set_mode, 0, 0)
        WAIT_MS(1000)
    END_SIBLING_EVENT
    /* back down to the floor, out past the audience's edge, and home from the back */
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 60)
    CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, -1)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5996094f))
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(6), LW(2), 1, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(9))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF) /* (in from the back, facing his place) */
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(8), LW(1), LW(2))
    CALL(btlevtcmd_WaitEventEnd, LW(15))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* --- Main game integration & Partner Wheel --- */

static void luigiSync(void);

/* a friend of Luigi's worn on engine and available: it comes out though its host hasn't joined (mario_party.c's
   marioPartyEntry / marioPartyHello; the host's joined flag is never set, sec. 1.3a) */
int portLuigiEngineCarried(int engine) {
    return portLuigiPartnerWorn(engine) > 0;
}

/* the setting on (1) or off (0): 0.7.0's one switch (an older build's 2, "Luigi & his partners", is On:
   luigi_setting_pc.c). A release whose c_lp_* models aren't the ones the friends' animations fit: off (luigi_model_pc.c) */
int portLuigiPartnersSetting(void) {
    return portLuigiFriendsFit() && portGameplus("luigi_partners") > 0 ? 1 : 0;
}

/* he can be put out: a member available (joined, the setting on, not a replay, not AP-locked; his host needn't have
   joined, sec. 1.3a), with his own code and model in this build */
int portLuigiPartnerAvailable(int friendId) {
    if (portSlGetFriend(friendId) == NULL || (friendId == PORT_SL_FRIEND_PATTY && !portLuigiPattyModel())) {
        return 0;
    }
    return portMemberAvailable(portMemberOfLuigi(friendId));
}

/* the friend worn on engine partyId (1..6), else 0: his worn word, whatever page reads the places as themselves
   (the Party tab's pages read portMemberWorn under own looks; this is who is in the place) */
int portLuigiPartnerWorn(int partyId) {
    unsigned char worn[8];
    int f;
    if (gp == NULL || partyId < 1 || partyId > 7) {
        return 0;
    }
    portMemberWornGet(worn);
    f = worn[partyId - 1] - PORT_SL_WORN_CODE(0);
    return f >= 1 && f < PORT_SL_FRIENDS && portMemberEngine(portMemberOfLuigi(f)) == partyId &&
                   portLuigiPartnerAvailable(f)
               ? f
               : 0;
}

/* on: the friend whose engine partyId is put on it (if he can be); off: a friend worn there steps out for the
   engine itself, unless its host hasn't joined (never the host out unjoined: the place then waits for its next
   look, a Pixl or a PM64 partner, which needs the host anyway) */
void portLuigiPartnerWear(int partyId, int on) {
    int f;
    if (gp == NULL || partyId < 1 || partyId > 7) {
        return;
    }
    if (on) {
        for (f = 1; f < PORT_SL_FRIENDS; f++) {
            if (portMemberEngine(portMemberOfLuigi(f)) == partyId && portLuigiPartnerAvailable(f)) {
                portMemberWear(portMemberOfLuigi(f));
                return;
            }
        }
        return;
    }
    if (portLuigiPartnerWorn(partyId) > 0 && portMemberEngineUsable(partyId)) {
        portMemberWear(partyId);
    }
}

/* the wheel's (and the Party tab's, the join's "come along") pick of LUIGI_WHEEL_BASE + f: he goes on his engine;
   the engine to switch to, or -1 (it is out already: the relook brings him) */
int portLuigiPartnerWheelChoice(int arg, int current) {
    const int friendId = arg - LUIGI_WHEEL_BASE;
    const int m = portMemberOfLuigi(friendId);
    const int engine = portMemberEngine(m);
    if (m == PORT_MEMBER_NONE || !portLuigiPartnerAvailable(friendId)) {
        return -1;
    }
    portMemberWear(m);
    luigiSync(); /* (his model on the engine before the switch loads it: win_main.c 100) */
    printf("[luigi] wheel: %s in partner %d's place\n", portSlFriendName(friendId), engine);
    fflush(stdout);
    return engine != current ? engine : -1;
}

/* the Party tab's (and battle Change Partner's) description of him, as portPm64PartyHelpFor: a message tag, never
   the text (the help window looks its argument up as a tag: his text itself read "No messages."). His English under
   pc_lp_party_help<id> in the friends' table, which msgSearch reads through portSlPartnerMsg, translated into the
   menu language as it is looked up; NULL: none (the row's own tag) */
const char* portLuigiPartyHelpFor(int friendId) {
    static const char* const kTag[PORT_SL_FRIENDS] = {
        NULL, "pc_lp_party_help1", "pc_lp_party_help2", "pc_lp_party_help3",
        "pc_lp_party_help4", "pc_lp_party_help5", "pc_lp_party_help6"};
    const PortSlFriend* f = portSlGetFriend(friendId);
    if (f == NULL || f->menuText == NULL || friendId <= 0 || friendId >= PORT_SL_FRIENDS) {
        return NULL;
    }
    portSlSetMessage(kTag[friendId], f->menuText);
    return kTag[friendId];
}

/* his moves at rank (0 Normal, 1 Super, 2 Ultra), his party menu's order: each the rank has unlocked
   (PortSlFriend.menuRanks, else entry n at max(0, n - 1)), up to his list's end (a NULL) or a repeat */
int portLuigiMemberMoves(int m, int rank, struct BattleWeapon** out, const char** names, int max) {
    const PortSlFriend* f = portSlGetFriend(portMemberLuigi(m));
    int n, k, count = 0;
    if (f == NULL || f->menuMoves == NULL) {
        return 0;
    }
    if (f->battleUnit != NULL) {
        (void)f->battleUnit(); /* (his weapons made for his rank now) */
    }
    for (n = 0; n < 4 && f->menuMoves[n] != NULL && count < max; n++) {
        for (k = 0; k < n && f->menuMoves[k] != f->menuMoves[n]; k++) {
        }
        if (k < n) {
            break;
        }
        if ((f->menuRanks != NULL ? f->menuRanks[n] : (n < 2 ? 0 : n - 1)) > rank) {
            continue;
        }
        out[count] = f->menuMoves[n];
        if (names != NULL) {
            names[count] = f->menuMoves[n]->name; /* (a tag: portMemberMoves looks it up) */
        }
        count++;
    }
    return count;
}

/* the relook's hold (members_pc.c relookSlot): slot drawn in its old look while the game's switch takes it away.
   friendId 1..6: it was him; -1: another look; 0: the hold ends (it comes back in the new one) */
void portLuigiSlotLook(int slot, int friendId) {
    int i;
    if (friendId != 0) {
        sHoldSlot = slot;
        return;
    }
    sHoldSlot = -1;
    /* (the old one gone, the new one not yet out: the engine's pose names now, as it comes) */
    for (i = 0; i < SLOTS; i++) {
        if (sPosesPending & (1 << kSlots[i].partyId)) {
            sPosesPending &= ~(1 << kSlots[i].partyId);
            posesPut(i);
        }
    }
}

/* one of them drawn on another's pose (a co-op companion's ghost wearing him: statesync_ghost_pc.c): his own model,
   its animation the one he has for the host's now (portSlHostPose, the host's name, his stand). 1 drawn */
int portLuigiDrawPoseAs(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale, int friendId) {
    static int sPose[PORT_SL_FRIENDS] = {-1, -1, -1, -1, -1, -1, -1};
    static char sAnim[PORT_SL_FRIENDS][16];
    const PortSlFriend* f = portSlGetFriend(friendId);
    const AnimTableEntry* now;
    AnimationPoseData* d;
    const char* host;
    const char* want;
    int pose;
    if (f == NULL || f->model == NULL || poseId < 0 || friendId >= PORT_SL_FRIENDS) {
        return 0;
    }
    if (sPose[friendId] < 0) {
        sPose[friendId] = animPoseEntry(f->model, 0);
        if (sPose[friendId] < 0) {
            return 0;
        }
    }
    pose = sPose[friendId];
    d = animPoseGetAnimBaseDataPtr(pose);
    now = animPoseGetCurrentAnim(poseId);
    host = now != NULL ? now->name : NULL;
    want = host != NULL ? portSlHostPose(friendId, host) : NULL;
    if (want == NULL && host != NULL) {
        const char* u = strchr(host, '_');
        want = u != NULL && u - host > 1 && strchr(u + 1, '_') != NULL ? u + 1 : host; /* (PNK_S_1 -> S_1) */
    }
    if (want == NULL || d == NULL || portCosmeticFindAnim(d, want) == NULL) {
        want = "S_1";
    }
    if (strncmp(sAnim[friendId], want, sizeof(sAnim[friendId]) - 1) != 0) {
        snprintf(sAnim[friendId], sizeof(sAnim[friendId]), "%s", want);
        animPoseSetAnim(pose, want, TRUE);
    }
    animPoseMain(pose);
    animPoseDrawMtx(pose, mtx, xluMode, rotY, scale);
    return 1;
}

/* the friends each engine wears now (its worn word, the members' own rule: joined, the setting on), in a room or a
   battle; the Party tab's own-looks page, a scene's hold and the save's canonical records aside (those change what
   is read, never what is out) */
static int wantedFriendsMask(void) {
    const int seq = seqGetSeq();
    unsigned char worn[8];
    int mask = 0, f;
    if (gp == NULL || portLuigiPartnersSetting() <= 0) {
        return 0;
    }
    if (seq != SEQ_GAME && seq != SEQ_MAP_CHANGE && seq != SEQ_BATTLE) {
        return 0;
    }
    portMemberWornGet(worn);
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        const int m = portMemberOfLuigi(f);
        const int engine = portMemberEngine(m);
        if (engine >= 1 && engine <= 7 && worn[engine - 1] == PORT_SL_WORN_CODE(f) && portLuigiPartnerAvailable(f)) {
            mask |= PORT_SL_BIT(f);
        }
    }
    return mask;
}

static void luigiSync(void) {
    const int wanted = wantedFriendsMask();
    if (wanted != sFriends) {
        swapFriends(wanted);
    }
}

/* An engine out whose host hasn't joined and who isn't worn by a friend any more (the setting turned off, a file
   with him worn loaded on a build without him): the host must never be out unjoined. He goes; Mario is alone. */
static void strayHostFrame(void) {
    const PouchData* pouch = pouchGetPtr();
    const int out = marioGetParty();
    unsigned char worn[8];
    portMemberWornGet(worn);
    /* (only a place a friend was worn on: a story scene's own unjoined partner is left alone) */
    if (gp == NULL || pouch == NULL || gp->inBattle || seqGetSeq() != SEQ_GAME || out < 1 || out > 7 ||
        worn[out - 1] < PORT_SL_WORN_CODE(1) || worn[out - 1] >= PORT_SL_WORN_CODE(PORT_SL_FRIENDS) ||
        (pouch->partyData[out].flags & POUCH_PARTY_FLAG_JOINED) || portSlFriendInSlot(out) != NULL ||
        heldOut(out) || partyGetPtr(marioGetPartyId()) == NULL || marioStGetSystemLevel() != 0) {
        return;
    }
    printf("[luigi] partner %d out without having joined (no friend of Luigi's in the place now): he goes\n", out);
    fflush(stdout);
    marioPartyKill();
}

static void registerMembers(void);

/* tests: $TTYD_LUIGI_JOINED=<mask> (bit f), $TTYD_LUIGI_RANK=<f:r,...> and $TTYD_LUIGI_WORN=<f,...> on a file loaded from a save too (the
   savestate catalog's starts: trace_pc.c's warp applies them to a map warp only), once, at the first free frame of
   play; what is already so is left as it is */
static void testEnvFrame(void) {
    static int sDone;
    const char* j;
    const char* wn;
    unsigned mask;
    int f;
    if (sDone || gp == NULL || pouchGetPtr() == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return;
    }
    sDone = 1;
    portMemberMigrate(); /* (the file's own migration first, as its first frame would: then the test's set-up) */
    j = getenv("TTYD_LUIGI_JOINED");
    wn = getenv("TTYD_LUIGI_WORN");
    mask = j != NULL ? (unsigned)strtoul(j, NULL, 0) : 0u;
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        if ((mask & (unsigned)PORT_SL_BIT(f)) && !portMemberJoined(portMemberOfLuigi(f))) {
            portMemberSetJoined(portMemberOfLuigi(f));
            printf("[luigi] TTYD_LUIGI_JOINED: %s joined\n", portSlFriendName(f));
        }
    }
    for (j = getenv("TTYD_LUIGI_RANK"); j != NULL && *j; j = strchr(j, ',') != NULL ? strchr(j, ',') + 1 : NULL) {
        const int m = portMemberOfLuigi(atoi(j));
        const char* c = strchr(j, ':');
        if (m != PORT_MEMBER_NONE && c != NULL && portMemberRank(m) != atoi(c + 1)) {
            portMemberSetRank(m, atoi(c + 1));
        }
    }
    for (; wn != NULL && *wn; wn = strchr(wn, ',') != NULL ? strchr(wn, ',') + 1 : NULL) {
        const int m = portMemberOfLuigi(atoi(wn));
        f = portMemberLuigi(m);
        if (m != PORT_MEMBER_NONE && portMemberWorn(portMemberEngine(m)) != m) {
            portMemberWear(m);
            printf("[luigi] TTYD_LUIGI_WORN: %s on partner %d\n", portSlFriendName(f), portMemberEngine(m));
        }
    }
    /* a test's ability point in the starting room: TTYD_SL_POINT=ability,x,z,radius (PORT_SL_ABILITY_*: 2 a tune
       point, Torque's Tune-up there; no script) */
    j = getenv("TTYD_SL_POINT");
    if (j != NULL && *j) {
        int a = 0;
        float x = 0.0f, z = 0.0f, r = 0.0f;
        PortSlPoint* p;
        if (sscanf(j, "%d,%f,%f,%f", &a, &x, &z, &r) == 4 && (p = portSlPointGet(a, PORT_SL_POINTS - 1)) != NULL) {
            memset(p, 0, sizeof(*p));
            p->on = 1;
            p->x = p->x2 = x;
            p->z = p->z2 = z;
            p->radius = r;
            printf("[luigi] TTYD_SL_POINT: ability %d at %.0f %.0f (radius %.0f)\n", a, x, z, r);
        }
    }
    fflush(stdout);
}

static void frameHook(void) {
    static int sMembers;
    int i;
    if (!sMembers && gp != NULL && pouchGetPtr() != NULL) {
        sMembers = 1;
        registerMembers(); /* (his unit's moves read his rank from the pouch: not before there is one) */
    }
    if (portLuigiPartnersSetting() > 0) {
        portLuigiFriendsModels(); /* (their animations merged into the disc's models, once: luigi_model_pc.c) */
    }
    promptFrame();
    if (seqGetSeq() == SEQ_MAP_CHANGE) {
        portLuigiSetStoryAnim(NULL); /* (a story pose never outlives its room) */
        sStrikeNpc = NULL, sStrikeFrames = 0; /* (nor a strike waiting out his move) */
    }
    /* (the strike waits out his ability: the touch check, fbatEncountCheck, skips every frame Mario's system level is
       raised or his keys are off, as they are until the move ends; Blooey's ink reached the foe 36 frames before
       that, and the 6 frames ran out unseen: no battle) */
    if (sStrikeFrames > 0 && marioStGetSystemLevel() == 0 && !marioKeyOffChk() && !marioCtrlOffChk() &&
        --sStrikeFrames == 0) {
        sStrikeNpc = NULL;
    }
    if (sHoldSlot >= 0 && (partyGetPtr(sHoldSlot) == NULL || gp == NULL || gp->inBattle)) {
        portLuigiSlotLook(sHoldSlot, 0); /* (a hold the relook dropped: the switch never came) */
    }
    testEnvFrame();
    luigiSync();
    if (sPosesPending && gp != NULL) {
        for (i = 0; i < SLOTS; i++) {
            const int partyId = kSlots[i].partyId;
            /* (now, unless the engine's old model is still out: about to be swapped, or held by the relook) */
            if ((sPosesPending & (1 << partyId)) && !heldOut(partyId) &&
                (marioGetParty() != partyId || partyGetPtr(marioGetPartyId()) == NULL ||
                 (seqGetSeq() == SEQ_GAME && !gp->inBattle))) {
                sPosesPending &= ~(1 << partyId);
                posesPut(i);
            }
        }
    }
    if (sRefreshPending && gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle) {
        const int cur = marioGetParty();
        if (cur >= 1 && cur <= 7 && (sRefreshPending & (1 << cur)) && partyGetPtr(marioGetPartyId()) != NULL &&
            !heldOut(cur)) {
            sRefreshPending &= ~(1 << cur);
            marioPartyKill();
            marioPartyEntry(cur);
        }
    }
    strayHostFrame();
}

/* his battle unit and moves as a member's own (portMemberRegisterUnit / portMemberRegisterMoves): the host's
   entryunit_party row with his kind. Battle spawns him by portMemberWorn (battle.c), never by a rewritten row */
static void registerMembers(void) {
    int f;
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        const PortSlFriend* fr = portSlGetFriend(f);
        const int m = portMemberOfLuigi(f);
        const int i = fr != NULL ? slotIndex(fr->partyId) : -1;
        BattleUnitKind* kind;
        if (fr == NULL || i < 0 || fr->battleUnit == NULL || portMemberEngine(m) != fr->partyId) {
            continue;
        }
        kind = fr->battleUnit();
        if (kind == NULL) {
            continue;
        }
        sSetup[f] = entryunit_party[kSlots[i].entry];
        sSetup[f].unitKindParams = kind;
        portMemberRegisterUnit(m, &sSetup[f]);
    }
}

void portLuigiPartnerRegister(void) {
    static int sRegistered;
    int id;
    if (sRegistered) {
        return;
    }
    sRegistered = 1;
    for (id = 1; id < PORT_SL_FRIENDS; id++) {
        const PortSlFriend* f = portSlGetFriend(id);
        const char* const* t;
        if (f == NULL) {
            continue;
        }
        for (t = f->text; t != NULL && t[0] != NULL; t += 2) {
            portSlSetMessage(t[0], t[1]); /* (his own tags only: the host's are never written over) */
        }
    }
    portMemberRegisterMoves(PORT_MEMBER_LUIGI_FIRST, PORT_MEMBER_COUNT - 1, portLuigiMemberMoves);
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portSlHayzeeRegister(); /* his dancers' frame and first strike */
    portHostJobsRegister(); /* the host jobs' gust getters and the X prompt over Luigi */
    portLuigiJoinRegister(); /* how they join: talk in Rogueport, wait NPCs (luigi_join_pc.c) */
}
