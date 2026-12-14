// Goombella (kuribo): partner init, follow and the tattle ability.
#include "port_hook.h"
#include "party/party_hit.h"
#include "party/party_kuribo.h"
#include "evt/evt_cmd.h"
#include "mario/mario_party.h"
#include "party.h"
#include "pmario_sound.h"
#include <string.h>
#include "driver/hitdrv.h"
#include "mario/mario_pouch.h"
#ifdef TARGET_PC
#include "driver/npcdrv.h"
#include "driver/msgdrv.h"
#include "port/qol.h"
#include "port/host_jobs.h" /* portFieldHostStateMasked: a Luigi friend's own move is not her Tattle */
#include "port/pm64.h"
#include "port/spm.h"
#include <stdio.h>
/* the room's own Tattle; a room with none (the disc has rooms without one, and the modes' and the open
 * world's rooms read another's): Goombella's line for those, not the red "No messages". Goombario, out in
 * her place, says his own Paper Mario line where one fits (portPm64FieldTattle). */
/* Paper Cut's own rooms: their own (portTattleMapTag, the Lab tattles_plus: port/include/port/tattles_plus.h) */
#define KURI_MAP                                                                                                   \
    ((char*)portPm64FieldTattle(NULL,                                                                              \
                                portTattleMapTag(portMsgHas("msg_kuri_map") ? "msg_kuri_map" : "pc_tattle_map")))
#else
#define KURI_MAP "msg_kuri_map"
#endif
#include "driver/mobjdrv.h"
#include "evt/evt_msg.h"
#include "manager/evtmgr_cmd.h" /* (port_kurio_voice) */
#include "mario/mariost.h"
#include "party/party_move.h"
#include "system.h"
#include "version.h"
#ifdef PORT_MODS
#include "port/hooks/src_party_party_kuribo.h"
#endif

//.sbss
u32 msg_ep; // unknown since it only gets written to once and never used

/**
 * TRUE while Goombella is the active partner and her Tattle ability is in use;
 * marioChkKey checks it to keep Mario's controls locked while she talks.
 */
BOOL PORT_HOOKABLE(christineGetStatus)(void) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    if (!party || party->currentMemberId != PARTY_MEMBER_GOOMBELLA || !(party->flags & PARTY_FLAG_IS_BEING_USED)) {
        return FALSE;
    }
#ifdef TARGET_PC
    if (portFieldHostStateMasked(party)) {
        return FALSE; /* one of Luigi's partners on his own move (or a held job) on her entry: not the host's ability */
    }
#endif
    return TRUE;
}

/**
 * First step of the field Tattle script: picks the message Goombella says into LW(0).
 * If the script was handed an NPC Mario can talk to,
 * LW(0) is moved to that NPC's description (its tattle message);
 * otherwise it looks at the map object Mario pushes, faces or stands on and picks the hint for that block,
 * switch, chest or sign, falling back to the "msg_kuri_map" comment on the map itself.
 * Mutes sound effects for the duration; retail also lifts her off the floor collision,
 * and returns early when she is in paper form (the US demo instead requires her on the ground).
 */
static USER_FUNC(pre_kurio_use) {
    HitEntry* hit;
    char* msg;
    MarioWork* mario;
    PartyEntry* party = partyGetPtr(marioGetPartyId());

    if (!party) {
        return EVT_RETURN_DONE;
    }

#if VERSION <= VERSION_DEMO_JP
    if (!(party->flags & PARTY_FLAG_IS_GROUNDED)) {
        return EVT_RETURN_DONE;
    }

    psndSetFlag(PSND_FLAG_MUTE_SFX);
#else
    if (party->flags2 & PARTY_DISP_FLAG_PAPER_ON) {
        return EVT_RETURN_DONE;
    }

    psndSetFlag(PSND_FLAG_MUTE_SFX);
    party->flags |= PARTY_FLAG_DISABLE_FLOORS;
    party->flags |= PARTY_FLAG_FORCE_FALL;
#endif

    mario = party->playerPtr;
    if (event->lwData[0]) {
#ifdef TARGET_PC
        portTattleHeard(((NpcEntry*)event->lwData[0])->description, 1); /* "!" prompts: heard (port/include/port/qol.h) */
        portSpmPixlTattle((const float*)&((NpcEntry*)event->lwData[0])->position); /* Tippi floats over (spm_pixls_pc.c, a Lab) */
        /* the NPC's name is its Tattle's tag; one with none (Paper Cut's own NPCs
         * without a Tattle of theirs): Goombella's line for those, not "No messages" */
        {
            const char* who = ((NpcEntry*)event->lwData[0])->description;
            event->lwData[0] = (EvtWord)portPm64FieldTattle(who, portTattleTag(who));
            /* (the NPC and the tag said: the tattle rows check each one has its own, not "pc_tattle_npc") */
            printf("[tattle] npc %s: %s\n", who != NULL ? who : "?", (const char*)event->lwData[0]);
            fflush(stdout);
        }
        return EVT_RETURN_DONE;
#else
        event->lwData[0] += 8;
        return EVT_RETURN_DONE;
#endif
    }
    {
        MapObjectEntry* mobj;
        hit = mario->hitobjPush;
        if (!hit || !(hitGetAttr(hit) & HIT_ATTR_MOBJ)) {
            hit = mario->hitobjFront;
            if (!hit || !(hitGetAttr(hit) & HIT_ATTR_MOBJ)) {
                hit = mario->hitobjStandOn;
                if (!hit || !(hitGetAttr(hit) & HIT_ATTR_MOBJ)) {
                    event->lwData[0] = (EvtWord)KURI_MAP;
                    return EVT_RETURN_DONE;
                }
            }
        }
        mobj = mobjHitObjPtrToPtr(hit);
        if (!strcmp(mobj->animName, "MOBJ_Lv1Block")) {
            if (pouchGetHammerLv() < 1)
                msg = "obj_hlp_block_y_0";
            else
                msg = "obj_hlp_block_y_1";
        } else if (!strcmp(mobj->animName, "MOBJ_Lv1BigBlock")) {
            if (pouchGetHammerLv() < 1)
                msg = "obj_hlp_block_y_0";
            else
                msg = "obj_hlp_block_y_1";
        } else if (!strcmp(mobj->animName, "MOBJ_Lv1BigBigBlock")) {
            if (pouchGetHammerLv() < 1)
                msg = "obj_hlp_block_y_0";
            else if (pouchGetHammerLv() < 2)
                msg = "obj_hlp_block_y_2";
            else
                msg = "obj_hlp_block_y_3";
        } else if (!strcmp(mobj->animName, "MOBJ_Lv2Block") || !strcmp(mobj->animName, "MOBJ_Lv2BigBlock")) {
            if (pouchGetHammerLv() < 1)
                msg = "obj_hlp_block_s_0";
            else if (pouchGetHammerLv() < 3)
                msg = "obj_hlp_block_s_1";
            else
                msg = "obj_hlp_block_s_2";
        } else if (!strcmp(mobj->animName, "MOBJ_Lv2BigBigBlock")) {
            if (pouchGetHammerLv() < 1)
                msg = "obj_hlp_block_s_0";
            else if (pouchGetHammerLv() < 3)
                msg = "obj_hlp_block_s_1";
            else
                msg = "obj_hlp_block_s_3";
        } else if (!strcmp(mobj->animName, "MOBJ_Lv3BigBigBlock") || !strcmp(mobj->animName, "MOBJ_Lv3BigBlock") || !strcmp(mobj->animName, "MOBJ_Lv3Block")) {
            msg = "obj_hlp_redyellow_block";
        } else if (!strcmp(mobj->animName, "MOBJ_Block") || !strcmp(mobj->animName, "MOBJ_PinkBlock")) {
            msg = "obj_hlp_su_block";
        } else if (!strcmp(mobj->animName, "MOBJ_PowerUpBlock")) {
            msg = "obj_hlp_shine";
        } else if (!strcmp(mobj->animName, "MOBJ_HatenaBlock")) {
            msg = "obj_hlp_hatena";
        } else if (!strcmp(mobj->animName, "MOBJ_BadgeBlock")) {
            msg = "obj_hlp_badge_hatena";
        } else if (!strcmp(mobj->animName, "MOBJ_green_FlowBlock") || !strcmp(mobj->animName, "MOBJ_green_big_FlowBlock") ||
                   !strcmp(mobj->animName, "MOBJ_green_big02_FlowBlock") || !strcmp(mobj->animName, "MOBJ_purple_FlowBlock") ||
                   !strcmp(mobj->animName, "MOBJ_purple_big_FlowBlock") || !strcmp(mobj->animName, "MOBJ_purple_big02_FlowBlock") ||
                   !strcmp(mobj->animName, "MOBJ_orange_FlowBlock") || !strcmp(mobj->animName, "MOBJ_orange_big_FlowBlock") ||
                   !strcmp(mobj->animName, "MOBJ_orange_big02_FlowBlock")) {
            msg = "obj_hlp_huyuu";
        } else if (!strcmp(mobj->animName, "MOBJ_green_FlowBlockSwitch") || !strcmp(mobj->animName, "MOBJ_purple_FlowBlockSwitch") ||
                   !strcmp(mobj->animName, "MOBJ_orange_FlowBlockSwitch")) {
            msg = "obj_hlp_huyuu_switch";
        } else if (!strcmp(mobj->animName, "MOBJ_BlueTornadoSwitch") || !strcmp(mobj->animName, "MOBJ_RedTornadoSwitch")) {
            msg = pouchGetJumpLv() < 2 ? "obj_hlp_big_switch_1" : "obj_hlp_big_switch_2";
        } else if (!strcmp(mobj->animName, "MOBJ_TreasureBox") || !strcmp(mobj->animName, "MOBJ_GrayTreasureBox") ||
                   !strcmp(mobj->animName, "MOBJ_BigTreasureBox")) {
            msg = mobjCheckItemboxOpen((void*)mobj) == 2 ? "obj_hlp_takara_1" : "obj_hlp_takara_0";
        } else if (!strcmp(mobj->animName, "MOBJ_BlackTreasureBox")) {
            msg = mobjCheckItemboxOpen((void*)mobj) == 2 ? "obj_hlp_blackbox_1" : "obj_hlp_blackbox_0";
        } else if (!strcmp(mobj->animName, "MOBJ_RedJumpStand") || !strcmp(mobj->animName, "MOBJ_RedJumpStand2") ||
                   !strcmp(mobj->animName, "MOBJ_BlueJumpStand") || !strcmp(mobj->animName, "MOBJ_BlueJumpStand2") ||
                   !strcmp(mobj->animName, "MOBJ_MapJumpStand")) {
            msg = "obj_hlp_jump";
        } else if (!strcmp(mobj->animName, "MOBJ_RedTimerSwitch") || !strcmp(mobj->animName, "MOBJ_BlueTimerSwitch")) {
            msg = "obj_hlp_timer_switch";
        } else if (!strcmp(mobj->animName, "MOBJ_RedSwitch") || !strcmp(mobj->animName, "MOBJ_BlueSwitch") ||
                   !strcmp(mobj->animName, "MOBJ_WhiteSwitch") || !strcmp(mobj->animName, "MOBJ_BlackSwitch")) {
            msg = "obj_hlp_switch";
        } else if (!strcmp(mobj->animName, "MOBJ_RideSwitchA") || !strcmp(mobj->animName, "MOBJ_RideSwitchB") ||
                   !strcmp(mobj->animName, "MOBJ_RideSwitchC")) {
            msg = "obj_hlp_yuka_switch";
        } else if (!strcmp(mobj->animName, "MOBJ_BreakingFloor") || !strcmp(mobj->animName, "MOBJ_BlackBreakingFloor")) {
            msg = "obj_hlp_hip_attack";
            if (pouchGetJumpLv() >= 2)
                msg = "obj_hlp_hip_attack_1";
        } else if (!strcmp(mobj->animName, "MOBJ_BombRock")) {
            msg = "obj_hlp_bomb_rock";
        } else if (!strcmp(mobj->animName, "MOBJ_Signboard")) {
            msg = "obj_hlp_kanban";
        } else if (!strcmp(mobj->animName, "MOBJ_Arrow")) {
            msg = "obj_hlp_yajirushi";
        } else if (!strcmp(mobj->animName, "MOBJ_Lock")) {
            msg = "obj_hlp_lock";
        } else if (!strcmp(mobj->animName, "MOBJ_KururinFloor")) {
            msg = KURI_MAP;
        } else {
            msg = KURI_MAP;
        }
        if (msg) {
            event->lwData[0] = (EvtWord)msg;
            partyChgPoseId(party, 7);
        }
        return EVT_RETURN_DONE;
    }
}

/**
 * Last step of the field Tattle script: advances kuribo_use to its wind-down state,
 * lets Mario move again and unmutes sound effects (retail also restores her floor collision).
 */
static USER_FUNC(post_kurio_use) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());

    if (!party) {
        return EVT_RETURN_DONE;
    }
#if VERSION <= VERSION_DEMO_JP
    party->useMotionId = 10;
    marioStSystemLevel(0);
    psndClearFlag(PSND_FLAG_MUTE_SFX);
#else
    party->useMotionId = 20;
    marioStSystemLevel(0);
    psndClearFlag(PSND_FLAG_MUTE_SFX);
    party->flags &= ~PARTY_FLAG_DISABLE_FLOORS;
    party->flags &= ~PARTY_FLAG_FORCE_FALL;
#endif
    return EVT_RETURN_DONE;
}

/**
 * Party table init for Goombella, also used by the walking followers that reuse her routines (Professor Frankly,
 * Marco, the guide, the gatekeepers): sets the 26 wide by 24 tall collision size.
 */
void PORT_HOOKABLE(kuribo_init)(PartyEntry* party) {
    party->memberKind = PARTY_MEMBER_GOOMBELLA;
    party->moveKind = 0;
    party->height = 24.0f;
    party->width = 26.0f;
    msg_ep = 0;
}

/**
 * Field Tattle event: runs pre_kurio_use, prints the chosen message in Goombella's party speech balloon,
 * then post_kurio_use. Started by kuribo_use with LW(0) set to the NPC Mario faces, if any.
 */
EVT_BEGIN(kurio_msg_evt)
    CALL(pre_kurio_use)
    IF_INT_EQUAL(LW(0), 0)
        CALL(post_kurio_use)
        RETURN
    END_IF
    CALL(evt_msg_print, 0, LW(0), 0, STRING("party"))
    CALL(post_kurio_use)
    RETURN
EVT_END()
#if defined(TARGET_PC) && VERSION > VERSION_DEMO_JP
/* Goombella's field Tattle by whoever wears her slot (a Pixl, one of Luigi's partners: port/include/port/host_jobs.h
 * portHostTattle): kurio_msg_evt's choice and text, its end without kuribo_use's states (the wearer's own move runs
 * the entry), so post_kurio_use's useMotionId isn't touched */
static s32 sPortTattleId; /* its script's id while it runs (a room change ends it with the room's scripts) */
static USER_FUNC(port_kurio_end) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    (void)event;
    (void)isFirstCall;
    marioStSystemLevel(0);
    psndClearFlag(PSND_FLAG_MUTE_SFX);
    if (party != NULL) {
        party->flags &= ~PARTY_FLAG_DISABLE_FLOORS;
        party->flags &= ~PARTY_FLAG_FORCE_FALL;
    }
    sPortTattleId = 0;
    return EVT_RETURN_DONE;
}
/* in/out: the message chosen, the NPC tattled (or 0): the wearer's own words for it, if it has any
   (portHostTattleVoice: Blooey's), else the game's */
const char* portHostTattleVoice(const char* tag, NpcEntry* npc);
static USER_FUNC(port_kurio_voice) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0],
                (EvtWord)portHostTattleVoice((const char*)evtGetValue(event, event->args[0]),
                                             (NpcEntry*)evtGetValue(event, event->args[1])));
    return EVT_RETURN_DONE;
}
static EVT_BEGIN(port_kurio_tattle_evt)
    CALL(pre_kurio_use)
    IF_INT_EQUAL(LW(0), 0)
        CALL(port_kurio_end)
        RETURN
    END_IF
    CALL(port_kurio_voice, LW(0), LW(1))
    CALL(evt_msg_print, 0, LW(0), 0, STRING("party"))
    CALL(port_kurio_end)
    RETURN
EVT_END()

int portKuriboTattleBusy(void);
/* npc: the NPC tattled (NULL: the map object Mario is at, else the room). 1 begun */
int portKuriboTattle(NpcEntry* npc) {
    EventEntry* evt;
    if (portKuriboTattleBusy()) {
        return 0;
    }
    evt = evtEntryType(port_kurio_tattle_evt, 0, 0, 26);
    if (evt == NULL) {
        return 0;
    }
    marioStSystemLevel(1);
    evt->lwData[0] = (EvtWord)npc;
    evt->lwData[1] = (EvtWord)npc; /* (kept for port_kurio_voice: pre_kurio_use puts the message in LW(0)) */
    sPortTattleId = evt->eventId;
    return 1;
}

int portKuriboTattleBusy(void) {
    if (sPortTattleId != 0 && !evtCheckID(sPortTattleId)) {
        sPortTattleId = 0;
    }
    return sPortTattleId != 0;
}
#endif
f32 PSVECDistance(const Vec*, const Vec*);

/**
 * Party table post_func, run when Goombella leaves use mode (partyUsePost or a run-mode change out of mode 3):
 * retail clears the floor-collision overrides kuribo_use may have set; empty in the demos.
 */
void PORT_HOOKABLE(kuribo_use_post)(PartyEntry* party) {
#if VERSION >= VERSION_JP
    party->flags &= ~PARTY_FLAG_DISABLE_FLOORS;
    party->flags &= ~PARTY_FLAG_FORCE_FALL;
#endif
}

#if VERSION <= VERSION_DEMO_JP
/** The demo starts the message right where Goombella stands; retail first walks her next to Mario. */
void PORT_HOOKABLE(kuribo_use)(PartyEntry* party) {
    EventEntry* evt;

    if (party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
        partyChgMoveMode(party, 0);
        partyChgMot(party, 0);
        partyChgPoseId(party, 1);
        party->moveFrames = 100;
        party->useMotionId = 0;
    }

    switch (party->useMotionId) {
        case 0:
            evt = evtEntryType(kurio_msg_evt, 0, 0, 26);
            marioStSystemLevel(1);
            evt->lwData[0] = (EvtWord)fbatNpcTalkCheck();
            party->useMotionId = 1;
            break;
        case 10:
            party->moveFrames = 5;
            party->useMotionId = 11;
        case 11:
            if (--party->moveFrames > 0) {
                break;
            }
            partyChgRunMode(party, 2);
            partyChgMoveMode(party, 0);
            partyChgMot(party, 0);
            partyChgPoseId(party, 1);
            party->flags &= ~PARTY_FLAG_IS_BEING_USED;
            break;
    }
    partyChkGnd(party);
}
#else
/**
 * Retail Tattle: if Goombella is far from Mario or a wall separates them,
 * she first slides over 4 frames to a spot beside him,
 * then starts kurio_msg_evt with the NPC Mario can talk to and waits for the script to finish
 * before returning to normal follow mode.
 */
void PORT_HOOKABLE(kuribo_use)(PartyEntry* party) {
    MarioWork* mario = party->playerPtr;
    HitEntry* wall;
    Vec pos;
    EventEntry* evt;

    if (party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
        if (PSVECDistance(&mario->position, &party->position) > 125.0f) {
            party->useMotionId = 0;
        } else {
            pos = party->position;
            wall = partySearchFrontWall(party, &pos, 150.0f,
                                        angleABf(party->position.x, party->position.z, mario->position.x, mario->position.z));
            if (wall) {
                if (party->frontWallDist < distABf(party->position.x, party->position.z, mario->position.x, mario->position.z)) {
                    party->useMotionId = 0;
                } else {
                    wall = NULL;
                }
            }
            if (!wall) {
                partyChgPoseId(party, 1);
                party->moveSpeed = 0.0f;
                party->moveFrames = 100;
                party->useMotionId = 10;
            }
        }
    }

    switch (party->useMotionId) {
        case 0:
            if (!partyGetAppearPos3(party, &party->moveTarget)) {
                party->flags |= PARTY_FLAG_DISABLE_FLOORS;
                party->flags |= PARTY_FLAG_FORCE_FALL;
            }
            party->moveFrames = 4;
            party->moveDir = angleABf(party->position.x, party->position.z, party->moveTarget.x, party->moveTarget.z);
            party->targetDir = party->moveDir;
            party->displayDirection = mario->displayDirection;
            party->displayDirectionTarget = mario->displayDirection;
            party->moveSpeed = distABf(party->position.x, party->position.z, party->moveTarget.x, party->moveTarget.z) / party->moveFrames;
            party->velY = 0.0f;
            party->useMotionId = 1;
            break;
        case 1:
            if (!partyGetAppearPos3(party, &party->moveTarget)) {
                party->flags |= PARTY_FLAG_DISABLE_FLOORS;
                party->flags |= PARTY_FLAG_FORCE_FALL;
            }
            party->position.x += (party->moveTarget.x - party->position.x) / party->moveFrames;
            party->position.y += (party->moveTarget.y - party->position.y) / party->moveFrames;
            party->position.z += (party->moveTarget.z - party->position.z) / party->moveFrames;
            if (--party->moveFrames > 0) {
                return;
            }
            partyChgPoseId(party, 1);
            party->moveSpeed = 0.0f;
            party->moveFrames = 100;
            party->useMotionId = 10;
            break;
        case 10:
            evt = evtEntryType(kurio_msg_evt, 0, 0, 26);
            marioStSystemLevel(1);
            evt->lwData[0] = (EvtWord)fbatNpcTalkCheck();
            party->useMotionId = 15;
            break;
        case 20:
            party->moveFrames = 5;
            party->useMotionId = 21;
        case 21:
            if (--party->moveFrames > 0) {
                break;
            }
            partyChgRunMode(party, 2);
            partyChgMoveMode(party, 0);
            partyChgMot(party, 0);
            partyChgPoseId(party, 1);
            party->flags &= ~PARTY_FLAG_IS_BEING_USED;
            party->flags &= ~PARTY_FLAG_DISABLE_FLOORS;
            party->flags &= ~PARTY_FLAG_FORCE_FALL;
            break;
    }
    partyChkGnd(party);
}
#endif

/**
 * Goodbye routine shared by Goombella, Flurrie, Vivian, Ms. Mowz and the walking NPC followers:
 * plays the standard leave-the-party motion and switches to run mode 14 once it ends.
 */
void PORT_HOOKABLE(kuribo_bye)(PartyEntry* party) {
    if (party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
        partyGoodbyeInit(party);
    }
    if (partyGoodbyeMain(party)) {
        partyChgRunMode(party, 14);
    }
}

#ifdef PORT_MODS
#include "port/hooks/src_party_party_kuribo.inc"
#endif
