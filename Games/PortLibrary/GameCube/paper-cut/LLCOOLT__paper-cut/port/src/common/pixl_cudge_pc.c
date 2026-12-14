/* Cudge, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h).
 * Owned by its Pixl writer: only this file, port/assets/lang/<code>/pixl-cudge.txt and its rows change for it.
 *
 * In Super Paper Mario, Cudge is a hammer of titanic force: he pulverizes the big yellow blocks Mario can't.
 * Here he wears Vivian's place (rank, HP, menus; since the spread: was Koops') and never shows anything
 * of hers (no shadow, no dive): his Cudge Smash in Shade Fist's slot, the heavy whack.
 * - the field (partner button): he flies ahead of Mario, winds up and smashes the floor in front of him: one press,
 *   one swing, as in SPM (its hammer swing has no charge and reads no held button). Where his head lands: his
 *   own blocks (PIXL_GATE_SMASH: SPM's MOBJ_hunmer_block_lv1 needs the Super Hammer, _lv2 the Ultra Hammer) and a
 *   foe: the battle starts with Mario's first strike and Cudge's hit (pixlFirstStrike). Vivian's own field job, her
 *   hide, is no hammer's: where the story asks for it, Slim (her other Pixl) or Vivian herself does it;
 * - battle: Cudge Smash, Crack, Domino Smash (Super) and Megaton Cudge (Ultra), his own scripts on his own weapons;
 *   a hammer's reach, honestly: the front ground foe.
 * His model is the linked disc's a/FRY_hummr: Z_1 S_1 W_1 R_1 N_1 T_1 A_1 (8 f, the whack) O_1 O_2; the swing's arc
 * is a rotation on top (pixlFieldFxSet / pixlBtlFxSet). Sounds: SPM's SFX_F_HAMMER_SWING1 / HIT1 from the linked
 * disc, else TTYD's. */
#include "evt/evt_cmd.h" /* before pixl.h: declares the pixlBtl* USER_FUNCs */
#include "port/pixl.h"

#include "battle/ac/ac_timing_a.h"
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/npcdrv.h"
#include "evt/evt_audience.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_story.h" /* STORY_STG4_13_VIVIAN_JOINS: his blocks' window */
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "system.h"
#include "version.h"

#include <dolphin/pad.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* ------------------------------------------------------------------------------------------------ the field */

#define SWING_AHEAD 34.0f /* where Cudge hangs before the swing: ahead of Mario */
#define SWING_UP 30.0f
#define HEAD_AHEAD 40.0f  /* where his head lands */
#define HIT_R 28.0f       /* a Smash's reach */
#define FLY_FRAMES 10
#define WIND_FRAMES 10
#define SWING_FRAMES 6
#define RECOIL_FRAMES 14
#define STRUCK_FRAMES 90  /* a foe struck: he holds the hit this long for the battle, then recoils (none came) */
#define WIND_TILT 70.0f   /* degrees back at the top of the wind-up */
#define SWING_TILT -20.0f /* and forward at the hit */

enum { ST_FLY, ST_WIND, ST_SWING, ST_STRUCK, ST_RECOIL, ST_BACK };

/* Mario's facing (a co-op companion's: its own, pixlFieldAnchor) */
static float facing(const PixlField* f) {
    return toMovedir2(pixlFieldDir(f, 1), 0.0f);
}

static void ahead(const PixlField* f, float dist, float up, float out[3]) {
    float at[3];
    pixlFieldAnchor(f, at);
    movePos(&at[0], &at[2], dist, facing(f));
    out[0] = at[0];
    out[1] = at[1] + up;
    out[2] = at[2];
}

/* the hammer upgrade one of his blocks needs (Mario's hammer level) */
static int blockLevel(const PixlGate* g) {
    if (g->model != NULL && strstr(g->model, "lv2") != NULL) {
        return 3; /* the Ultra Hammer */
    }
    return 2; /* the Super Hammer */
}

static NpcEntry* foeAt(const float c[3], float r) {
    NpcEntry* npc = npcNearDistCheck(c[0], c[1], c[2], r);
    const s32 need = NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY | NPC_FLAG_HAS_BATTLE_INFO;
    if (npc == NULL || (npc->flags & need) != need) {
        return NULL;
    }
    if (npc->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_FIELD_ATTACK)) {
        return NULL;
    }
    return npc;
}

static BattleWeapon sCudgeFirstStrike;

/* the head lands: his blocks, a foe */
static int impact(PixlField* f) {
    float head[3];
    const float r = HIT_R;
    const PixlGate* g;
    NpcEntry* foe;
    ahead(f, HEAD_AHEAD, 0.0f, head);
    pixlLog(PIXL_CUDGE, "Smash at %.0f %.0f %.0f", head[0], head[1], head[2]);
    pixlFxModel("EFF_block", "S_1", head, 1.0f, facing(f));
    pixlSfxAt("SFX_F_HAMMER_HIT1", "SFX_MARIO_HAMMER_HIT_GROUND2", head);

    g = pixlGateNear(PIXL_GATE_SMASH, head, r + 26.0f);
    if (g != NULL) {
        const int need = blockLevel(g);
        const int have = pouchGetHammerLv();
        if (have >= need) {
            float at[3];
            at[0] = g->x;
            at[1] = g->y;
            at[2] = g->z;
            if (pixlGateHit(PIXL_GATE_SMASH, at, g->r + 2.0f) > 0) {
                pixlLog(PIXL_CUDGE, "smashed a Cudge block (%s)", g->model != NULL ? g->model : "?");
            }
        } else {
            /* too hard: a clang, he bounces */
            pixlSfxAt(NULL, "SFX_MOBJ_BLOCK_OJAMA1", head);
            pixlFieldFx(f, PIXL_FX_FLINCH);
            pixlLog(PIXL_CUDGE, "too hard (needs the %s)", need >= 3 ? "Ultra Hammer" : "Super Hammer");
        }
    }
    foe = f->actor == 0 ? foeAt(head, r + 10.0f) : NULL; /* (a co-op companion's swing starts no battle) */
    if (foe != NULL) {
        pixlLog(PIXL_CUDGE, "smashed foe %s", foe->description);
        pixlFirstStrike(foe, &sCudgeFirstStrike);
        return 1;
    }
    return 0;
}

/* where he hangs for the swing, eased; his tilt (rz) and a lift on top */
static void hang(PixlField* f, float t, float tilt, float lift) {
    float spot[3];
    const float dir = pixlFieldDir(f, 1);
    ahead(f, SWING_AHEAD, SWING_UP + lift, spot);
    f->party->position.x = f->work[3] + (spot[0] - f->work[3]) * t;
    f->party->position.y = f->work[4] + (spot[1] - f->work[4]) * t;
    f->party->position.z = f->work[5] + (spot[2] - f->work[5]) * t;
    f->party->displayDirection = pixlFieldDir(f, 0);
    /* the tilt leans away from Mario's facing: back is up and behind */
    pixlFieldFxSet(f, 0.0f, 0.0f, (dir > 90.0f && dir <= 270.0f) ? -tilt : tilt, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
}

/* step: ST_*; iwork[0]: frames in the step; work[3..5]: start */
/* Vivian's hide is no hammer's (the spread put Cudge in her place): in a room where the story
 * waits for Mario hidden in her shadow (vivianGetStatus 2: the crows of usu_00/01, the Creepy Steeple's parrot of
 * jin_08, jin_10, the fire bars of las_04/05/18; pixl_slim_pc.c's list), the partner button says so and names the
 * Pixl that can, once a room visit, as Piccolo's gust hint does (pixl_piccolo_pc.c), and the press is refused: the
 * Start menu's Party tab (Y) or the partner wheel switches him out there as anywhere. The one scene that holds Mario
 * in her shadow itself (usu_00's lesson, evt_party_vivian_hold) runs her own code whoever wears her place. */
#define CUDGE_HIDE_HINT "%s can't hide.\nSwitch to %s.<k>"
static const char* const kHideRooms[] = {"usu_00", "usu_01", "jin_08", "jin_10", "las_04", "las_05", "las_18"};
static char sHintRoom[16];

#ifdef PORT_MODS
#include "port/mod_host.h"
#include "port/spm.h"
#include "port/tr.h"
static void setHideHint(void) {
    char me[64] = "", slim[64] = "", text[300];
    const char* a = portSpmPixlName(PIXL_CUDGE);
    const char* b = portSpmPixlName(PIXL_SLIM);
    if (a != NULL) {
        portTextFromGame(a, me, sizeof(me)); /* (the game's encoding to UTF-8) */
    }
    if (b != NULL) {
        portTextFromGame(b, slim, sizeof(slim));
    }
    snprintf(text, sizeof(text), portTrMessage(CUDGE_HIDE_HINT), me, slim);
    portModsSetMessage("pixl_cudge_hide_hint", text);
}
#else
static void setHideHint(void) {
}
#endif

static EVT_BEGIN(sHideHintEvt)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_msg_print, 0, STRING("pixl_cudge_hide_hint"), 0, STRING("party"))
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* 1: the hint shown (the press refused) */
static int hideHint(void) {
    const char* map = gp != NULL ? gp->currentMapName : "";
    size_t i;
    for (i = 0; i < sizeof(kHideRooms) / sizeof(kHideRooms[0]); i++) {
        if (strcmp(kHideRooms[i], map) == 0) {
            break;
        }
    }
    if (i == sizeof(kHideRooms) / sizeof(kHideRooms[0]) || strcmp(sHintRoom, map) == 0) {
        return 0;
    }
    snprintf(sHintRoom, sizeof(sHintRoom), "%s", map);
    setHideHint(); /* (each time: the language may have changed) */
    if (evtEntryType(sHideHintEvt, 0, 0, 26) == NULL) {
        return 0;
    }
    pixlLog(PIXL_CUDGE, "a hide spot (%s): the hint (Slim or Vivian)", map);
    return 1;
}

static int cudgeStart(PixlField* f) {
    if (f->mario == NULL || f->party == NULL) {
        return 0;
    }
    if (f->actor == 0 && hideHint()) {
        return 0; /* (Vivian's hide is Mario's: a companion's swing is only a swing) */
    }
    f->step = ST_FLY;
    f->iwork[0] = 0;
    f->work[3] = f->party->position.x;
    f->work[4] = f->party->position.y;
    f->work[5] = f->party->position.z;
    if (f->actor == 0) {
        marioKeyOff();
        marioChgPose("M_S_1");
    }
    pixlFieldAnim(f, "R_1", 1);
    pixlLog(PIXL_CUDGE, "swing");
    return 1;
}

static void next(PixlField* f, int step) {
    f->step = step;
    f->iwork[0] = 0;
}

static int cudgeFrame(PixlField* f) {
    const int n = f->iwork[0]++;
    switch (f->step) {
        case ST_FLY: {
            float t = (float)(n + 1) / (float)FLY_FRAMES;
            hang(f, t * (2.0f - t), 0.0f, 0.0f);
            if (n + 1 >= FLY_FRAMES) {
                f->work[3] = f->party->position.x; /* from here on he hangs at the spot itself */
                f->work[4] = f->party->position.y;
                f->work[5] = f->party->position.z;
                pixlFieldAnim(f, "S_1", 1);
                pixlSfx(NULL, "SFX_MARIO_HAMMER_HOLD2");
                next(f, ST_WIND);
            }
            break;
        }
        case ST_WIND: {
            float t = (float)(n + 1) / (float)WIND_FRAMES;
            hang(f, 1.0f, WIND_TILT * t, 20.0f * t);
            if (n + 1 >= WIND_FRAMES) {
                next(f, ST_SWING);
                pixlFieldAnim(f, "A_1", 0);
                pixlSfx("SFX_F_HAMMER_SWING1", "SFX_MARIO_HAMMER_SWING2");
            }
            break;
        }
        case ST_SWING: {
            float t = (float)(n + 1) / (float)SWING_FRAMES;
            hang(f, 1.0f, WIND_TILT + (SWING_TILT - WIND_TILT) * t, 20.0f - 34.0f * t);
            if (n + 1 >= SWING_FRAMES) {
                if (impact(f)) {
                    /* the battle cuts it (cudgeEnd still runs). Once: the swing's last frame struck again every
                       frame, and with the strike never taken (playtest2: the touch check skipped his keys-off
                       swing) Mario stayed held for good */
                    next(f, ST_STRUCK);
                    break;
                }
                pixlFieldFx(f, PIXL_FX_SQUASH);
                next(f, ST_RECOIL);
            }
            break;
        }
        case ST_STRUCK:
            if (n + 1 >= STRUCK_FRAMES) {
                pixlLog(PIXL_CUDGE, "no battle came: recoil");
                pixlFieldFx(f, PIXL_FX_SQUASH);
                next(f, ST_RECOIL);
            }
            break;
        case ST_RECOIL:
            if (n == 2) {
                pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
            }
            if (n + 1 >= RECOIL_FRAMES) {
                pixlFieldAnim(f, NULL, 0);
                pixlFieldFx(f, PIXL_FX_NONE);
                next(f, ST_BACK);
                return PIXL_DONE;
            }
            break;
        default:
            return PIXL_DONE;
    }
    return PIXL_RUN;
}

static void cudgeEnd(PixlField* f) {
    pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    pixlFieldAnim(f, NULL, 0);
    pixlFieldFx(f, PIXL_FX_NONE);
    if (f->actor == 0) {
        marioKeyOn();
    }
}

/* a smashed block's shards */
static void cudgeBlockSolved(const PixlGate* g, int which) {
    float at[3];
    (void)which;
    at[0] = g->x;
    at[1] = g->y + g->h * 0.5f;
    at[2] = g->z;
    pixlFxModel("EFF_block", "S_2", at, 1.2f, g->rotY);
    pixlSfxAt(NULL, "SFX_MARIO_HAMMER_HIT_GROUND2", at);
}

/* His blocks: SPM's Cudge blocks, set beside TTYD's own hammer blocks so they read as "the one Mario's hammer
 * can't"; solid until smashed (lv1: the Super Hammer; lv2: the Ultra Hammer). Coordinates are first
 * guesses beside the room scripts' own blocks (cudge.md section 3); a placement row fixes them. Windows:
 * GSW(0) (Cudge exists once Vivian has joined, STORY_STG4_13_VIVIAN_JOINS). */
static const PixlGate kGates[] = {
    /* tik_15: beside the two Lv1 big blocks (-370/-420 0 -25) */
    {"tik_15", 0, PIXL_GATE_SMASH, 1, 0, -470.0f, 0.0f, -25.0f, 26.0f, 50.0f, 0.0f, 0.0f, "MOBJ_hunmer_block_lv1", "S_1",
     NULL, 0, ITEM_THUNDER_RAGE, STORY_STG4_13_VIVIAN_JOINS, -1, cudgeBlockSolved},
    /* gon_04: beside the block row (395 200 -125) */
    {"gon_04", 1, PIXL_GATE_SMASH, 1, 0, 345.0f, 200.0f, -125.0f, 26.0f, 50.0f, 0.0f, 0.0f, "MOBJ_hunmer_block_lv1",
     "S_1", NULL, 0, ITEM_SUPER_SHROOM, STORY_STG4_13_VIVIAN_JOINS, -1, cudgeBlockSolved},
    /* tou_12: beside the big-big block (125 0 0) */
    {"tou_12", 2, PIXL_GATE_SMASH, 1, 0, 205.0f, 0.0f, 0.0f, 26.0f, 50.0f, 0.0f, 0.0f, "MOBJ_hunmer_block_lv1", "S_1",
     NULL, 0, ITEM_COURAGE_SHELL, STORY_STG4_13_VIVIAN_JOINS, -1, cudgeBlockSolved},
    /* tik_16: beside the big-big block (0 0 0): 50 coins */
    {"tik_16", 3, PIXL_GATE_SMASH, 1, 0, 90.0f, 0.0f, 0.0f, 26.0f, 50.0f, 0.0f, 0.0f, "MOBJ_hunmer_block_lv1", "S_1",
     NULL, 0, -50, STORY_STG4_13_VIVIAN_JOINS, -1, cudgeBlockSolved},
    /* tik_17: beside the Lv2 big-big block (0 0 0) */
    {"tik_17", 4, PIXL_GATE_SMASH, 1, 0, 90.0f, 0.0f, 0.0f, 26.0f, 50.0f, 0.0f, 0.0f, "MOBJ_hunmer_block_lv2", "S_1",
     NULL, 0, ITEM_LIFE_SHROOM, 351, -1, cudgeBlockSolved},
    /* las_24: beside the Lv2 big-big block (-495 100 0) */
    {"las_24", 5, PIXL_GATE_SMASH, 1, 0, -420.0f, 100.0f, 0.0f, 26.0f, 50.0f, 0.0f, 0.0f, "MOBJ_hunmer_block_lv2",
     "S_1", NULL, 0, ITEM_JAMMIN_JELLY, 382, -1, cudgeBlockSolved},
};

/* ------------------------------------------------------------------------------------------------ battle */

static BattleWeapon sSmash, sSmashMiss, sCrack, sCrackMiss, sDomino, sDom4, sDom3, sDom2, sDom1, sMega;

static BattleUnit* unitOf(EventEntry* event, EvtWord arg) {
    return BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, arg)));
}

/* cudgeBreakGuard(unit): Megaton Cudge ends the foe's Defend and its Defense up */
static USER_FUNC(cudgeBreakGuard) {
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    if (u != NULL) {
        if (u->statusFlags & STATUS_FLAG_DEFENDING) {
            u->statusFlags &= ~STATUS_FLAG_DEFENDING;
            pixlLog(PIXL_CUDGE, "Megaton broke a Defend");
        }
        if (BtlUnit_CheckStatus(u, STATUS_DEFENSE_UP)) {
            BtlUnit_SetStatus(u, STATUS_DEFENSE_UP, 0, 0);
            pixlLog(PIXL_CUDGE, "Megaton broke a Defense up");
        }
    }
    return EVT_RETURN_DONE;
}

/* cudgeDominoWeapon(n, LW out): the knock's weapon for the n-th foe down the line (0 the front: 4, 3, 2, 1) */
static USER_FUNC(cudgeDominoWeapon) {
    static BattleWeapon* const kLine[4] = {&sDom4, &sDom3, &sDom2, &sDom1};
    int n = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (n < 0) {
        n = 0;
    }
    if (n > 3) {
        n = 3;
    }
    evtSetValue(event, event->args[1], (EvtWord)kLine[n]);
    return EVT_RETURN_DONE;
}

#define CUDGE_BEGIN(declare)                                                                                \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                            \
    IF_INT_EQUAL(LW(3), -1)                                                                                 \
        GOTO(99)                                                                                            \
    END_IF                                                                                                  \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                          \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                               \
    declare                                                                                                 \
    CALL(btlevtcmd_WaitGuardMove)                                                                           \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                     \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
#define CUDGE_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define CUDGE_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)

#define CUDGE_END                                                                                           \
    LABEL(90)                                                                                               \
    CALL(btlevtcmd_StopAC)                                                                                  \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                     \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                              \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                            \
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), \
         FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f))                                                             \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)                                                         \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                          \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))                                                \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                  \
    LABEL(99)                                                                                               \
    CALL(evt_audience_ap_recovery)                                                                          \
    CALL(btlevtcmd_InviteApInfoReport)                                                                      \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                       \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                            \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                           \
    RETURN

/* to the front of the target, on the ground at a hammer's reach (he hangs at his float height) */
#define CUDGE_GO_TO_TARGET                                                                                  \
    CALL(evt_btl_camera_set_mode, 0, 11)                                                                    \
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))                            \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)                                                              \
    CALL(evt_btl_camera_set_zoom, 0, 200)                                                                   \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)                                                         \
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))                                                      \
    CALL(btlevtcmd_GetWidth, LW(3), LW(5))                                                                  \
    DIVIDE(LW(5), 2)                                                                                        \
    ADD(LW(5), 26)                                                                                          \
    CALL(btlevtcmd_FaceDirectionSub, LW(3), LW(0), LW(5))                                                   \
    ADD(LW(2), 5)                                                                                           \
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, EVT_NULLPTR, LW(1), EVT_NULLPTR)                                  \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))                                                \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)                              \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), -1, 16, LW(0))                         \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(0))                                               \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("S_1"), 1)

/* the wind-up: he leans back and rises (degrees in LW(10)) over 10 frames */
#define CUDGE_WIND(deg)                                                                                     \
    SET_VALUE(LW(10), 0)                                                                                    \
    LOOP(10)                                                                                                \
        ADD(LW(10), (deg) / 10)                                                                             \
        CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), LW(10), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), \
             FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f))                                                         \
        WAIT_FRAMES(1)                                                                                      \
    END_LOOP
/* the swing: A_1 and the lean brought down through the hit in 6 frames */
#define CUDGE_SWING(from)                                                                                   \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)                                                         \
    SET_VALUE(LW(10), from)                                                                                 \
    LOOP(6)                                                                                                 \
        SUBTRACT(LW(10), ((from) + 20) / 6)                                                                 \
        CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), LW(10), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), \
             FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f))                                                         \
        WAIT_FRAMES(1)                                                                                      \
    END_LOOP

/* the shards where his head lands (on the target) */
#define CUDGE_SHARDS(scale)                                                                                 \
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                            \
    CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_block"), PTR("S_1"), LW(0), LW(1), LW(2), FLOAT(scale))

#define CUDGE_RATING                                                                                        \
    CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))                                                       \
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))                                             \
    CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))

#define CUDGE_HIT(flags)                                                                                    \
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))        \
    IF_INT_NOT_EQUAL(LW(5), 1)                                                                              \
        IF_INT_EQUAL(LW(5), 3)                                                                              \
            CALL(btlevtcmd_StartAvoid, LW(3), 38)                                                           \
        END_IF                                                                                              \
        IF_INT_EQUAL(LW(5), 6)                                                                              \
            CALL(btlevtcmd_StartAvoid, LW(3), 39)                                                           \
        END_IF                                                                                              \
        IF_INT_EQUAL(LW(5), 2)                                                                              \
            CALL(btlevtcmd_StartAvoid, LW(3), 40)                                                           \
        END_IF                                                                                              \
    ELSE                                                                                                    \
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | (flags), LW(9)) \
    END_IF

/* a timed press (AC 1) */
#define CUDGE_AC_TIMED                                                                                      \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                         \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                   \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
#define CUDGE_AC_TIMED_WINDOW                                                                               \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                                                                     \
    CALL(btlevtcmd_ResultAC)

/* Cudge Smash (0 FP): the front ground foe; hold the stick left and let go when the light comes on (the
 * hammer's command); a hard hit, a light one on a miss */
static EVT_BEGIN(sSmashEvt)
    CUDGE_BEGIN(CUDGE_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Cudge Smash"))
    CUDGE_GO_TO_TARGET
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(0), 360)
        SET_VALUE(LW(1), 100)
        CASE_EQUAL(-2)
        SET_VALUE(LW(0), 280)
        SET_VALUE(LW(1), 150)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 240)
        SET_VALUE(LW(1), 200)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 200)
        SET_VALUE(LW(1), 250)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 200)
        SET_VALUE(LW(1), 360)
        CASE_EQUAL(2)
        SET_VALUE(LW(0), 200)
        SET_VALUE(LW(1), 600)
        CASE_DEFAULT
        SET_VALUE(LW(0), 200)
        SET_VALUE(LW(1), 960)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 2, LW(0), 0, 1, LW(1), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 3)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 19, 1, 60)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_HOLD2"))
    CALL(btlevtcmd_StartAC, 1)
    CUDGE_WIND(70)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    CALL(btlevtcmd_ResultAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_SWING2"))
    CUDGE_SWING(70)
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CUDGE_SHARDS(1.0f)
        CUDGE_HIT(DAMAGE_FLAG_AC_SUCCESS)
        IF_INT_EQUAL(LW(5), 1)
            CUDGE_RATING
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Cudge Smash: Nice"))
    ELSE
        SET_VALUE(LW(12), PTR(&sSmashMiss))
        CUDGE_HIT(0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Cudge Smash: missed"))
    END_IF
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_HIT_GROUND2"))
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SQUASH)
    WAIT_FRAMES(24)
    CUDGE_END
EVT_END()

/* Crack (3 FP): the front ground foe; A at the hit (and his second tap is the crack); it pierces Defense, and a
 * Nice lowers it by 1 for 3 turns and flips a shelled foe */
static EVT_BEGIN(sCrackEvt)
    CUDGE_BEGIN(CUDGE_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Crack"))
    CUDGE_GO_TO_TARGET
    CUDGE_AC_TIMED
    CALL(btlevtcmd_StartAC, 1)
    CUDGE_WIND(50)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_SWING1"))
    CUDGE_SWING(50)
    CUDGE_AC_TIMED_WINDOW
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        /* the second tap: the crack */
        CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), FLOAT(15.0f), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f),
             FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f))
        WAIT_FRAMES(4)
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
        CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), FLOAT(-20.0f), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f),
             FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f))
        CUDGE_SHARDS(0.8f)
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MOBJ_BLOCK_OJAMA1"))
        CUDGE_HIT(DAMAGE_FLAG_AC_SUCCESS)
        IF_INT_EQUAL(LW(5), 1)
            CUDGE_RATING
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Crack: Nice"))
    ELSE
        SET_VALUE(LW(12), PTR(&sCrackMiss))
        CUDGE_HIT(0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Crack: missed"))
    END_IF
    WAIT_FRAMES(24)
    CUDGE_END
EVT_END()

/* Domino Smash (Super, 4 FP): mash A while he winds up; the front ground foe takes the knock and passes it down
 * the line (4, 3, 2, 1); the fuller the gauge, the farther it goes (1 to 4 foes) */
static EVT_BEGIN(sDominoEvt)
    CUDGE_BEGIN(CUDGE_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Domino Smash"))
    CUDGE_GO_TO_TARGET
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(0), 300)
        SET_VALUE(LW(1), 20)
        SET_VALUE(LW(2), 20)
        CASE_EQUAL(-2)
        SET_VALUE(LW(0), 270)
        SET_VALUE(LW(1), 18)
        SET_VALUE(LW(2), 22)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 255)
        SET_VALUE(LW(1), 17)
        SET_VALUE(LW(2), 23)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 225)
        SET_VALUE(LW(1), 16)
        SET_VALUE(LW(2), 24)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 210)
        SET_VALUE(LW(1), 15)
        SET_VALUE(LW(2), 26)
        CASE_EQUAL(2)
        SET_VALUE(LW(0), 180)
        SET_VALUE(LW(1), 14)
        SET_VALUE(LW(2), 28)
        CASE_DEFAULT
        SET_VALUE(LW(0), 150)
        SET_VALUE(LW(1), 13)
        SET_VALUE(LW(2), 28)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 1, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)
    CALL(btlevtcmd_AcSetFlag, 64)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)
    CALL(btlevtcmd_StartAC, 1)
    CUDGE_WIND(80)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(14)) /* how full: 0..100 */
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_SWING3"))
    CUDGE_SWING(80)
    /* how far down the line: 1 + every third of the gauge */
    SET_VALUE(LW(13), LW(14))
    DIVIDE(LW(13), 34)
    ADD(LW(13), 1)
    SET_VALUE(LW(11), 0)
    CALL(evt_btl_camera_shake_h, 0, 4, 0, 16, 13)
    LABEL(10)
    CALL(cudgeDominoWeapon, LW(11), LW(12))
    CUDGE_SHARDS(1.0f)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_HIT_GROUND2"))
    IF_INT_GREATER_OR_EQUAL(LW(14), 50)
        CUDGE_HIT(DAMAGE_FLAG_AC_SUCCESS)
    ELSE
        CUDGE_HIT(0)
    END_IF
    ADD(LW(11), 1)
    IF_INT_GREATER_OR_EQUAL(LW(11), LW(13))
        GOTO(20)
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        WAIT_FRAMES(8)
        GOTO(10)
    END_IF
    LABEL(20)
    IF_INT_GREATER_OR_EQUAL(LW(14), 50)
        CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
        CUDGE_RATING
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Domino Smash: done"))
    WAIT_FRAMES(24)
    CUDGE_END
EVT_END()

/* Megaton Cudge (Ultra, 6 FP): the front ground foe; hold A and let go when the light comes on while he grows to
 * twice his size; a piercing smash that ends the foe's Defend and Defense up and flips a shelled foe */
static EVT_BEGIN(sMegaEvt)
    CUDGE_BEGIN(CUDGE_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Megaton Cudge"))
    CUDGE_GO_TO_TARGET
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(1), 60)
        CASE_EQUAL(-2)
        SET_VALUE(LW(1), 45)
        CASE_EQUAL(-1)
        SET_VALUE(LW(1), 30)
        CASE_EQUAL(0)
        SET_VALUE(LW(1), 25)
        CASE_EQUAL(1)
        SET_VALUE(LW(1), 20)
        CASE_EQUAL(2)
        SET_VALUE(LW(1), 12)
        CASE_DEFAULT
        SET_VALUE(LW(1), 6)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 2, 120, LW(1), 0, 100, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 15)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 15, 1, 0)
    CALL(btlevtcmd_StartAC, 1)
    /* he grows while the command runs (his own model, twice its size), leaning back */
    BEGIN_INLINE_EVENT
        SET_FLOAT_VALUE(LW(0), FLOAT(1.0f))
        SET_VALUE(LW(1), 0)
        LOOP(40)
            ADD_FLOAT(LW(0), FLOAT(0.025f))
            ADD(LW(1), 2)
            CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), LW(1), LW(0), LW(0), LW(0), FLOAT(0.0f),
                 FLOAT(0.0f), FLOAT(0.0f))
            WAIT_FRAMES(1)
        END_LOOP
    END_INLINE_EVENT
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_HOLD3"))
    CALL(btlevtcmd_ResultAC)
    WAIT_FRAMES(10)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_SWING3"))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), FLOAT(-20.0f), FLOAT(2.0f), FLOAT(2.0f), FLOAT(2.0f),
         FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f))
    CALL(evt_btl_camera_shake_h, 0, 8, 0, 30, 13)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_MARIO_HAMMER_ULTRAQUAKE1"))
    CUDGE_SHARDS(2.0f)
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CUDGE_HIT(DAMAGE_FLAG_AC_SUCCESS)
        IF_INT_EQUAL(LW(5), 1)
            CALL(cudgeBreakGuard, LW(3))
            CUDGE_RATING
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Megaton Cudge: Nice"))
    ELSE
        CUDGE_HIT(0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Megaton Cudge: missed"))
    END_IF
    WAIT_FRAMES(20)
    /* back to his size */
    SET_FLOAT_VALUE(LW(0), FLOAT(2.0f))
    LOOP(10)
        SUBTRACT_FLOAT(LW(0), FLOAT(0.1f))
        CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f), LW(0), LW(0), LW(0), FLOAT(0.0f),
             FLOAT(0.0f), FLOAT(0.0f))
        WAIT_FRAMES(1)
    END_LOOP
    CUDGE_END
EVT_END()

/* the weapons (damage by rank: weaponGetPowerFromPartyAttackLv's {miss, Nice} pairs for Normal, Super, Ultra) */
#if VERSION >= VERSION_US
#define CUDGE_ICON 344
#else
#define CUDGE_ICON 336
#endif
/* a hammer's reach: the front ground foe (what Mario's hammer can hit) */
#define CUDGE_TARGET_FRONT                                                                                  \
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | \
                        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE,               \
    .targetPropertyFlags = TARGET_PROP_HAMMERLIKE | TARGET_PROP_NO_CEILING | TARGET_PROP_FRONTMOST |         \
                           TARGET_PROP_START_OPPOSING_SIDE,                                                 \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM
/* the line on the ground (Domino Smash) */
#define CUDGE_TARGET_LINE                                                                                   \
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | \
                        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS,                                     \
    .targetPropertyFlags = TARGET_PROP_HAMMERLIKE | TARGET_PROP_NO_CEILING | TARGET_PROP_NO_FLOATING |       \
                           TARGET_PROP_START_OPPOSING_SIDE,                                                 \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM
/* damagePattern 0, a plain hammer's knock: 14 is Spin Smash's (marioWeapon_KaitenHammer), whose struck foe flies
 * down the line and hits every unit on its way as its own attacker, Cudge too: that hit ran his damage event, which
 * killed his move's script mid-swing (pv2 cudge_battle "NOT BACK" after every Nice: frozen in A_1, tilted -20) */
#define CUDGE_COMMON(tag, fp)                                                                               \
    .name = tag, .icon = CUDGE_ICON, .description = tag "_desc", .baseAccuracy = 100, .baseFpCost = fp,     \
    .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 1, .bingoSlotChance = 100,           \
    .reserved_1B = 50, .element = ELEMENT_NORMAL, .reserved_6F = 2, .acLevel = 3, .damagePattern = 0,       \
    .counterResistFlags = COUNTER_RESIST_ALL
#define CUDGE_SPECIAL                                                                                       \
    (SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_SHATTERS_FREEZE |   \
     SPECIAL_USABLE_IF_CONFUSED | SPECIAL_UNGUARDABLE)

static BattleWeapon sSmash = {
    CUDGE_COMMON("pixl_cudge_smash", 0), CUDGE_TARGET_FRONT,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {1, 3, 2, 4, 3, 5, 0, 0},
    .acHelpMsg = "pixl_ac_left_gauge", .special = CUDGE_SPECIAL, .attackEvtScript = sSmashEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 4, 2, 0, 0, 0, 0, 0},
};
static BattleWeapon sSmashMiss = {
    CUDGE_COMMON("pixl_cudge_smash", 0), CUDGE_TARGET_FRONT,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {1, 0, 0, 0, 0, 0, 0, 0},
    .special = CUDGE_SPECIAL, .attackEvtScript = sSmashEvt,
};
static BattleWeapon sCrack = {
    CUDGE_COMMON("pixl_cudge_crack", 3), CUDGE_TARGET_FRONT,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {1, 2, 1, 2, 2, 3, 0, 0},
    .acHelpMsg = "pixl_ac_press",
    .special = CUDGE_SPECIAL | SPECIAL_PIERCES_DEFENSE | SPECIAL_FLIPS_SHELLED,
    .defChangeChance = 100, .defChangeTime = 3, .defChangeStrength = -1,
    .attackEvtScript = sCrackEvt, .stageEffectRates = {0, 0, 0, 100, 0, 4, 2, 0, 0, 0, 0, 0},
};
static BattleWeapon sCrackMiss = {
    CUDGE_COMMON("pixl_cudge_crack", 3), CUDGE_TARGET_FRONT,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {1, 0, 0, 0, 0, 0, 0, 0},
    .special = CUDGE_SPECIAL | SPECIAL_PIERCES_DEFENSE, .attackEvtScript = sCrackEvt,
};
/* the menu's Domino Smash: the line; the knock down the line is sDom4..sDom1 (cudgeDominoWeapon) */
static BattleWeapon sDomino = {
    CUDGE_COMMON("pixl_cudge_domino", 4), CUDGE_TARGET_LINE,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {4, 0, 0, 0, 0, 0, 0, 0},
    .acHelpMsg = "pixl_ac_mash_a", .special = CUDGE_SPECIAL, .attackEvtScript = sDominoEvt,
    .stageEffectRates = {0, 20, 20, 100, 20, 10, 2, 5, 10, 0, 0, 0},
};
static BattleWeapon sDom4 = {
    CUDGE_COMMON("pixl_cudge_domino", 4), CUDGE_TARGET_LINE,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {4, 0, 0, 0, 0, 0, 0, 0},
    .special = CUDGE_SPECIAL, .attackEvtScript = sDominoEvt,
};
static BattleWeapon sDom3 = {
    CUDGE_COMMON("pixl_cudge_domino", 4), CUDGE_TARGET_LINE,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {3, 0, 0, 0, 0, 0, 0, 0},
    .special = CUDGE_SPECIAL, .attackEvtScript = sDominoEvt,
};
static BattleWeapon sDom2 = {
    CUDGE_COMMON("pixl_cudge_domino", 4), CUDGE_TARGET_LINE,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {2, 0, 0, 0, 0, 0, 0, 0},
    .special = CUDGE_SPECIAL, .attackEvtScript = sDominoEvt,
};
static BattleWeapon sDom1 = {
    CUDGE_COMMON("pixl_cudge_domino", 4), CUDGE_TARGET_LINE,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {1, 0, 0, 0, 0, 0, 0, 0},
    .special = CUDGE_SPECIAL, .attackEvtScript = sDominoEvt,
};
static BattleWeapon sMega = {
    CUDGE_COMMON("pixl_cudge_mega", 6), CUDGE_TARGET_FRONT,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {3, 6, 4, 8, 5, 10, 0, 0},
    .acHelpMsg = "pixl_ac_hold_a", .special = CUDGE_SPECIAL | SPECIAL_PIERCES_DEFENSE | SPECIAL_FLIPS_SHELLED,
    .attackEvtScript = sMegaEvt, .stageEffectRates = {0, 30, 30, 100, 30, 10, 2, 5, 10, 0, 0, 0},
};
/* the field Smash's first strike: his Smash's numbers at Mario's first strike */
static BattleWeapon sCudgeFirstStrike = {
    CUDGE_COMMON("pixl_cudge_smash", 0), CUDGE_TARGET_FRONT,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {2, 2, 3, 3, 4, 4, 0, 0},
    .special = CUDGE_SPECIAL, .attackEvtScript = sSmashEvt,
};

/* his place's kinds drawn as Cudge (over the shared alias table): never a shell or a shadow; Koops' shell kinds and
   Vivian's dive (PTR_A2_*: "A" his whack) stand as he does */
static const PixlAnimMap kAnims[] = {
    {"S", "S_1", PIXL_FX_BOB},  {"Z", "S_1", PIXL_FX_BOB},   {"W", "W_1", 0}, {"R", "R_1", 0},
    {"F", "W_1", 0},            {"J", "W_1", 0},             {"T", "T_1", 0}, {"I", "T_1", 0},
    {"N", "N_1", PIXL_FX_SWAY}, {"A", "A_1", 0},             {"D", "S_1", PIXL_FX_FLINCH},
    {"E", "S_1", 0},            {"H", "S_1", 0},             {"K", "S_1", 0}, {"G", "S_1", 0},
    {"C", "S_1", PIXL_FX_SHAKE}, {"O", "O_2", 0},            {"U", "O_2", 0}, {"X", "O_2", 0},
    {"Y", "O_2", 0},
};

const PixlDef gPixl_cudge = {
    .which = PIXL_CUDGE,
    .name = "cudge",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = cudgeStart,
    .fieldFrame = cudgeFrame,
    .fieldEnd = cudgeEnd,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves = {
        {"pixl_cudge_smash", "Cudge Smash", "Smash the front enemy with titanic force.", &sSmash},
        {"pixl_cudge_crack", "Crack", "Crack the front enemy's guard: pierces Defense and lowers it.", &sCrack},
        {"pixl_cudge_domino", "Domino Smash", "Knock the front enemy into the ones behind it.", &sDomino},
        {"pixl_cudge_mega", "Megaton Cudge", "Charge up and bring down the biggest smash of all.", &sMega},
    },
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "A Pixl who is a hammer, and a heavy one. Smashes blocks Mario's hammer can't.",
    .fieldHelpEn = "Smash with Cudge: one swing each press. With the Ultra Hammer he breaks even the toughest blocks.",
    /* players 3 and 4: the swing ahead of the companion's own spot (Mario keeps his control, no hide hint); his
       blocks break for it, a foe isn't smashed into a battle (the first act is the partner's) */
    .companionOk = 1,
};
