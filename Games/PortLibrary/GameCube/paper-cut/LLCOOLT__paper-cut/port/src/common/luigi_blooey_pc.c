/* Blooey, Luigi's friend from chapter 1:
 * a partner of Luigi's in Goombella's slot (the framework swaps
 * him in, port/include/port/superluigi.h's PortSlFriend): his field entry
 * (model, poses, ability), party-menu entry, battle unit and the texts that
 * name the slot; nothing on the disc or in a save changes.
 *
 * Field (X): Swim where a room marks a crossing (evt_sl_swim_point's
 * PORT_SL_ABILITY_SWIM points, or kSwimSpots below); else Ink Squirt, any
 * time: he floats clear of Luigi, lies sideways and squirts ahead, a first
 * strike on a foe it meets. An action, never a word: no field Tattle (his Tattle
 * is the battle Ink Read). No X glyph (Mario's partners show none).
 * Battle: his own move scripts on the game's action commands: Torpedo (the
 * charge gauge: hold left, let go on the star; he shoots head first and
 * rebounds), Ink Squirt (mash A; every grounded foe dizzy), Ink Read (the
 * game's Tattle: line up the cursors, the Tattle Log fills), Tentacle Hold
 * (a timed A; the foe can't move for a turn), and Blooey Toss in the
 * statue's fight (the Torpedo, high in an arc), with his A_1A-A_3C poses. */
#include "port/superluigi.h"
#include "port/superluigi_evt.h"
#include "port/mod_host.h"
#include "battle/battle.h"
#include "battle/battle_party.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "data/party_data.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_kuribo.h"
#include "unit/party/unit_party_christine.h"
#include "unit/party/unit_party_clauda.h"
#include "win/win_main.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "pmario_sound.h"
#include "system.h"

#include <math.h>
#include <stdio.h>
#include <string.h>



BattleWeapon* BattleGetSelectWeapon(BattleWork* wp);
extern BattleUnitKindPart unitpartsdata_Party_Christine[];
extern EvtWord christine_dictionary_event[];
#include "eff/n64/eff_opuku_jetw_n64.h"
#include "driver/effdrv.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_damage.h"
#include "battle/battle_disp.h"
#include "battle/battle_sub.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_default.h"
#include "battle/battle_audience.h"
#include "evt/evt_audience.h"
#include "evt/evt_eff.h"
#include "battle/battle_monosiri.h"

#define SLOT 1 /* Goombella's: partyDataTbl, partyPoseTbl, pouch partyData */

#include "port/host_jobs.h" /* the shared host-jobs layer */

/* his own poses from the animation pack */
#define BL_POSE_SWIM "F_4"       /* the swim-carry loop */
#define BL_POSE_SQUEEZE "A_3D"   /* the squeeze loop */
#define BL_POSE_AIM "A_4A"
#define BL_POSE_READ "A_4B"
#define BL_POSE_APPEAL "O_2"     /* the chest puff */

/* Blooey's poses by the field pose index (party.c's partyPoseTbl columns),
 * the friends' animations (docs/LUIGI_ANIMS.md, "Luigi's friends") */
static char* const kPoses[15] = {"Z_1", "S_1", "W_1", "R_1", "J_1A", "J_1B", "N_1", "T_1",
                                 "D_1", "D_4", "S_1", "S_1", "D_2", "W_2", "R_2"};

/* the battle poses, as the partners' tables have them */
static PoseTableEntry kBattlePoses[] = {
    {9, "D_5"}, {2, "D_5"}, {3, "X_1"}, {4, "D_2"}, {5, "X_1"}, {1, "N_1"}, {27, "D_3"},
    {BTL_POSE_NORMAL, "S_1"}, {37, "G_2"}, {31, "G_1"}, {BTL_POSE_DAMAGE, "D_1"},
    {BTL_POSE_WALK, "W_1"}, {BTL_POSE_RUN, "R_1"}, {BTL_POSE_PERIL, "D_2"}, {BTL_POSE_DANGER, "D_2"},
    {BTL_POSE_ESCAPE_FAIL, "D_4"}, {BTL_POSE_ESCAPE_FAIL_END, "D_2"}, {BTL_POSE_TALK, "T_1"},
    {BTL_POSE_ITEM_USE, "I_1"}, {BTL_POSE_COMMAND_WAIT, "C_1"}, {BTL_POSE_APPEAL, "O_1"},
    {BTL_POSE_ZERO_GRAVITY, "J_1B"}, {49, "J_1A"}, {BTL_POSE_DEFEND, "G_1"}, {BTL_POSE_STAY_DEFAULT, "S_1"},
};

/* his moves: the weapons (made from Goombella's Headbonk and Flurrie's Gale
 * Force for their targeting and stats) and the move scripts below */
static BattleWeapon sTorpedo, sInk, sInkWeak, sInkUltra, sHold, sHoldWeak, sHoldUltra, sRead, sToss;
int portSlBossBattle(void); /* superluigi_statue_aurora.c: the statue's fight */
static BattleWeapon* sWaza[4] = {&sTorpedo, &sInk, &sRead, &sHold};
static BattleUnitKind sKind;
static BattleUnitKindPart sParts[1];
static BattleDataEntry sData[16];

/* Blooey Toss: the statue's gem's move (superluigi_statue_aurora.c's gate) */
const BattleWeapon* portSlBlooeyToss(void) {
    return &sToss;
}

static void addMove(BattleCommand* command, s32* count, BattleWeapon* weapon) {
    command->weapon[*count].index = -1;
    command->weapon[*count].itemId = 0;
    command->weapon[*count].weapon = weapon;
    command->weapon[*count].enabled = 0;
    command->weapon[*count].icon = weapon->icon;
    command->weapon[*count].name = msgSearch(weapon->name);
    (*count)++;
}

/* Blooey's battle menu (unit data tag 1): Torpedo, Ink Squirt and Ink Read (his host's Tattle, so the Tattle
 * Log can be filled), Tentacle Hold from Super rank, Blooey Toss in the statue's fight */
static void makeMenu(BattleCommand* command, s32* count) {
    addMove(command, count, &sTorpedo);
    addMove(command, count, &sInk);
    addMove(command, count, &sRead);
    if (pouchGetPtr()->partyData[SLOT].attackLevel >= 1) {
        addMove(command, count, &sHold);
    }
    if (portSlBossBattle()) {
        addMove(command, count, &sToss);
    }
}

/* Ink Squirt in battle: where the ink leaves him once A_2B has him over on his side (his own animation lays him
   there, tentacles at the foes, head away): his tentacles' tips, ahead of him and up from his feet */
#define BL_BTL_TIP_X 18.0f
#define BL_BTL_TIP_Y 15.0f

/* Blooey's ink, aimed: a jet of black ink from (ox, oy) that travels to (tx, ty) and ends on it. The Blooper's jet
 * (eff_opuku_jetw_n64) runs along its local up turned by rotZ, so rotZ points it (up = 0, right = -90); its length
 * is set by scaleY (along the jet), its blob size by scale. type 0 is the boss's long jet (60 long at scale 1),
 * type 1 the short one (52) */
static EffectEntry* inkJet(int type, int frames, float ox, float oy, float oz, float tx, float ty, float tz,
                           float scale) {
    const float len = type == 0 ? 60.0f : 52.0f;
    float dx = tx - ox, dy = ty - oy;
    float d, sy;
    /* out of his front, never up or down: a target right on top of him (a foe he stands against) still gets a jet
       that leaves him sideways, at most 35 degrees off level */
    if (fabsf(dx) < 24.0f) {
        dx = dx < 0.0f ? -24.0f : 24.0f;
    }
    if (fabsf(dy) > fabsf(dx) * 0.7f) {
        dy = dy < 0.0f ? -fabsf(dx) * 0.7f : fabsf(dx) * 0.7f;
    }
    d = sqrtf(dx * dx + dy * dy);
    EffectEntry* eff = effOpukuJetwN64Entry(type, frames, ox, oy - 10.0f * scale, oz, scale);
    EffOpukuJetwN64Work* w;
    (void)tz;
    if (eff == NULL) {
        return NULL;
    }
    w = (EffOpukuJetwN64Work*)eff->userdata;
    sy = d / (len * scale);
    w->rotZ = atan2f(-dx, dy) * (180.0f / 3.14159265f);
    printf("[superluigi] Blooey's ink jet: type %d from %.0f %.0f, rotZ %.0f, length x%.2f\n", type, ox, oy, w->rotZ, sy);
    fflush(stdout);
    w->scaleY = sy < 0.8f ? 0.8f : sy > 3.0f ? 3.0f : sy;
    /* the streams' sideways spread kept to the jet's length: a short jet at full width spread up and down past its
       length and read as a column of ink, not a squirt */
    w->scaleX = w->scaleY < 1.0f ? (w->scaleY > 0.35f ? w->scaleY : 0.35f) : 1.0f;
    w->colorR = w->colorG = w->colorB = 0;
    w->color2R = w->color2G = w->color2B = 0;
    return eff;
}

/* the ink landing: a small black splat on the spot it hit (the short jet squashed flat and wide, so its streams
   spread out from the middle instead of rising as a column) */
static void inkSplat(float x, float y, float z, float scale) {
    EffectEntry* eff = effOpukuJetwN64Entry(1, 22, x, y - 4.0f * scale, z, scale);
    if (eff != NULL) {
        EffOpukuJetwN64Work* w = (EffOpukuJetwN64Work*)eff->userdata;
        w->scaleX = 1.5f;
        w->scaleY = 0.35f;
        w->colorR = w->colorG = w->colorB = 0;
        w->color2R = w->color2G = w->color2B = 0;
    }
}

/* in: the unit (Blooey), how long (frames), the foe aimed at: the ink he squirts, out of his front (he leans in
 * at it: bl_ink's tilt), travelling to the foe's middle, black as the Blooper's own (unit_boss_gesso.c's
 * _ikasumi_effect). With no foe, ahead of him, a little down */
static USER_FUNC(bl_ink_effect) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* unit = BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[0])));
    const s32 foeArg = evtGetValue(event, event->args[2]);
    BattleUnit* foe = foeArg >= 0 ? BattleGetUnitPtr(wp, BattleTransID(event, foeArg)) : NULL;
    Vec pos, at;
    (void)isFirstCall;
    BtlUnit_GetPos(unit, &pos.x, &pos.y, &pos.z);
    /* the tips of his tentacles, A_2B laying him over toward the foes on his right */
    pos.x += BL_BTL_TIP_X;
    pos.y += BL_BTL_TIP_Y;
    if (foe != NULL) {
        BtlUnit_GetPos(foe, &at.x, &at.y, &at.z);
        at.y += BtlUnit_GetHeight(foe) * 0.5f;
    } else {
        at.x = pos.x + 120.0f, at.y = pos.y - 10.0f, at.z = pos.z;
    }
    inkJet(0, evtGetValue(event, event->args[1]), pos.x, pos.y, pos.z + 5.0f, at.x, at.y, at.z, 1.4f);
    return EVT_RETURN_DONE;
}

/* in: a foe, its part, the weapon: the ink's dizziness lands on it as a status alone. Ink Squirt does no damage, and
 * the game's damage check played the hurt reaction for it (the foe spun as a dark-blue shape for half a second);
 * as Hayzee's Lullaby, the status is set straight from the weapon and the part goes back to its pose */
static USER_FUNC(bl_ink_status) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* self = BattleGetUnitPtr(wp, BattleTransID(event, BTL_UNIT_SELF));
    BattleUnit* foe = BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[0])));
    BattleUnitPart* part = foe != NULL ? BtlUnit_GetPartsPtr(foe, evtGetValue(event, event->args[1])) : NULL;
    BattleWeapon* weapon = (BattleWeapon*)(AddrWord)evtGetValue(event, event->args[2]);
    (void)isFirstCall;
    if (self != NULL && foe != NULL && part != NULL && weapon != NULL) {
        const s32 st = BattleSetStatusDamageFromWeapon(self, foe, part, weapon, DAMAGE_FLAG_LAST_HIT);
        btlDispPoseAnime(part);
        printf("[superluigi] Ink Squirt: unit kind %d, status result 0x%x, dizzy %d\n", (int)foe->currentKind,
               (int)st, (int)BtlUnit_CheckStatus(foe, STATUS_DIZZY));
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* in: a foe: the ink lands on it (a black burst at its middle) */
static USER_FUNC(bl_ink_splat) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* foe = BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[0])));
    float x, y, z;
    (void)isFirstCall;
    if (foe != NULL) {
        BtlUnit_GetPos(foe, &x, &y, &z);
        inkSplat(x, y + BtlUnit_GetHeight(foe) * 0.5f, z + 5.0f, 0.9f);
    }
    return EVT_RETURN_DONE;
}

/* in: the unit, the foe; out: the x he squirts from, and 1 if he must move there: a jet's length short of the foe, never
 * on top of Luigi (a first strike puts Luigi's place right there: the two stood in one spot through the gauge), so
 * just in front of Luigi then, or behind him with no room in front */
static USER_FUNC(bl_squirt_spot) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* self = BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[0])));
    BattleUnit* foe = BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[1])));
    BattleUnit* luigi = BattleGetMarioPtr(wp);
    float sx, sy, sz, fx, fy, fz, lx, ly, lz, tx;
    int move = 0;
    (void)isFirstCall;
    if (self == NULL || foe == NULL) {
        evtSetValue(event, event->args[2], 0);
        evtSetValue(event, event->args[3], 0);
        return EVT_RETURN_DONE;
    }
    BtlUnit_GetPos(self, &sx, &sy, &sz);
    BtlUnit_GetPos(foe, &fx, &fy, &fz);
    tx = fx - 130.0f;
    if (tx > sx) {
        move = 1;
    } else {
        tx = sx;
    }
    if (luigi != NULL && luigi != self) {
        BtlUnit_GetHomePos(luigi, &lx, &ly, &lz);
        if (fabsf(tx - lx) < 36.0f) {
            tx = lx + 36.0f < fx - 70.0f ? lx + 36.0f : lx - 36.0f;
            move = 1;
        }
    }
    evtSetValue(event, event->args[2], (s32)tx);
    evtSetValue(event, event->args[3], move);
    return EVT_RETURN_DONE;
}

/* in: a weapon address, the action command's result: out: the weapon to deal (the strong one on a success) */
static USER_FUNC(bl_pick_weapon) {
    EvtWord* a = event->args;
    BattleWeapon* w = (BattleWeapon*)evtGetValue(event, a[0]);
    const s32 ok = (evtGetValue(event, a[1]) & 2) != 0;
    (void)isFirstCall;
    const int ultra = pouchGetPtr()->partyData[SLOT].attackLevel >= 2;
    if (w == &sInk || w == &sInkWeak || w == &sInkUltra) {
        w = !ok ? &sInkWeak : ultra ? &sInkUltra : &sInk;
    } else if (w == &sHold || w == &sHoldWeak || w == &sHoldUltra) {
        w = !ok ? &sHoldWeak : ultra ? &sHoldUltra : &sHold;
    }
    evtSetValue(event, a[2], (EvtWord)(AddrWord)w);
    return EVT_RETURN_DONE;
}

/* out: 1 if the move chosen is Blooey Toss */
static USER_FUNC(bl_is_toss) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], BattleGetSelectWeapon(_battleWorkPointer) == &sToss);
    return EVT_RETURN_DONE;
}

/* Torpedo, and Blooey Toss: he winds up while the stick is held left (the
 * game's charge gauge, as Koops's Shell Toss), and on the release shoots head
 * first at the foe, low along the stage (Torpedo) or high in an arc (the Toss,
 * reaching what no jump can); he bounces off and rights himself, with a
 * stylish window on the rebound. */
static EVT_BEGIN(bl_torpedo)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(bl_is_toss, LW(9))
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, 1)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    CALL(evt_btl_camera_set_posoffset, 0, 20, 0, 0)
    WAIT_FRAMES(20)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    /* the wind-up: A_1A, his coil (held as long as the stick is) */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1A"))
    CALL(evt_snd_sfxon, STRING("SFX_BOSS_GESSO_ATTACK1"), LW(13))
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
    WAIT_FRAMES(22)
    /* held: the whirr rises as he winds tighter */
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        LOOP(10000)
            CALL(btlevtcmd_AcGetOutputParam, 0, LW(0))
            IF_INT_NOT_EQUAL(LW(0), 0)
                BREAK_LOOP
            END_IF
            WAIT_FRAMES(1)
        END_LOOP
        SET_VALUE(LW(6), 0)
        LOOP(10000)
            ADD(LW(6), 2)
            IF_INT_GREATER(LW(6), 100)
                SET_VALUE(LW(6), 100)
            END_IF
            SET_VALUE(LW(0), 1000)
            ADD(LW(0), LW(6))
            ADD(LW(0), LW(6))
            CALL(evt_snd_sfx_pit, LW(13), LW(0))
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(6))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 4)
    CALL(evt_btl_camera_set_zoom, 0, 400)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(15))
    CALL(evt_snd_sfxoff, LW(13))
    /* released: the White Torpedo */
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BOSS_GESSO_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_posoffset, 0, 0, 0, 0)
    /* out of the coil and over head first (A_1E, 8 frames), then the dash (A_1B) */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1E"))
    WAIT_FRAMES(8)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1B"))
    /* the white streak: puffs of smoke along his path (at 0.6 and every 3 frames the trail piled into a cloud that
       hid the foe and the hit for a second) */
    BEGIN_SIBLING_EVENT
        LOOP(10)
            CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
            ADD(LW(1), 12)
            CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.4f), 0, 0, 0, 0, 0, 0, 0)
            WAIT_FRAMES(4)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 5)
    IF_INT_EQUAL(LW(9), 1)
        /* the Toss: high, in an arc, onto the part itself */
        CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5f))
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, -1)
    ELSE
        CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(10.0f))
        CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(13))
        CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(13), 0, 0)
    END_IF
    /* a miss: past it, and home */
    IF_INT_NOT_EQUAL(LW(6), 1)
        IF_INT_EQUAL(LW(6), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(6), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(6), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        CALL(btlevtcmd_StopAC)
        CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(0), 40)
        CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.69921875f))
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1C")) /* (righting himself on the way down) */
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 16, -1)
        WAIT_FRAMES(10)
        CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
        WAIT_FRAMES(20)
        GOTO(95)
    END_IF
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(0), LW(6))
    ELSE
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(0), -1)
    END_IF
    /* the rebound: he bounces off and rights himself, a stylish window on the way */
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1C"))
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.69921875f))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 40)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_ACRStart, BTL_UNIT_SELF, 0, 17, 17, 0)
    END_SIBLING_EVENT
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 20, -1)
    CALL(btlevtcmd_ACRGetResult, LW(6), LW(7))
    IF_INT_EQUAL(LW(6), 2)
        /* stylish: a hop into his show-off swirl (O_2: mantle thrown back, tentacles fanned; his own animation,
           not a spin of the whole of him) */
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_AudienceDeclareAcrobatResult, LW(0), 1, 0, 0, 0)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(BL_POSE_APPEAL))
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 14, -1)
        WAIT_FRAMES(36)
    ELSE
        CALL(evt_audience_acrobat_notry)
        CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 15)
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 10, -1)
        WAIT_FRAMES(20)
    END_IF
    LABEL(95)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL_CHILD(portSlFriendGoHome)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Ink Squirt: he draws a breath, his head swelling, while A is pressed again
 * and again (the game's mash gauge, as Goombella's Rally Wink); then he
 * squirts a cloud of ink over every foe on the ground. A full gauge inks them
 * dizzy for two turns; less, a chance of one. */
static EVT_BEGIN(bl_ink)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    /* up to a jet's length short of the first foe: from his place behind Luigi the jet ran through
     * Luigi and stopped halfway to the foes */
    CALL(bl_squirt_spot, BTL_UNIT_SELF, LW(3), LW(0), LW(8))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(5), LW(6), LW(7))
    IF_INT_EQUAL(LW(8), 1)
        CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
        CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
        CALL_CHILD(portSlFriendFaceTo)
        CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(6), LW(7), 0, -1, 0)
        CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF) /* (facing the foes, also after a step back) */
        CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    END_IF
    WAIT_FRAMES(20)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 280)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-2)
        SET_VALUE(LW(0), 27)
        SET_VALUE(LW(1), 27)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 25)
        SET_VALUE(LW(1), 30)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 23)
        SET_VALUE(LW(1), 30)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 20)
        SET_VALUE(LW(1), 30)
        CASE_DEFAULT
        SET_VALUE(LW(0), 20)
        SET_VALUE(LW(1), 35)
    END_SWITCH
    /* mode 1: A alone, as the help says (16, Rally Wink's, switches between A and B) */
    CALL(btlevtcmd_AcSetParamAll, 1, 220, 70, 0, 0, LW(0), LW(1), 0)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 5, 1, 60)
    /* the breath: A_2A, his own (a loop): the mantle filling in pulls, the tentacles drawn up under him each time */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BTL_CLAUD_BREATH1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(7))
    CALL(btlevtcmd_StopAC)
    IF_BITS_SET(LW(7), 2)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHeight, BTL_UNIT_SELF, LW(6))
        ADD(LW(1), LW(6))
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(6))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
    END_IF
    /* the squirt */
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_zoom, 0, 0)
    /* A_2B, his own: he rears back, whips over onto his side with his tentacles' end at the foes (his
       head back, his tentacles toward them) and pumps the ink out in three strokes; the ink leaves the tips as he
       lands on his side (frame 12) */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2B"))
    WAIT_FRAMES(12)
    CALL(bl_ink_effect, BTL_UNIT_SELF, 60, LW(3))
    /* (Gesso's ink is a loop in the boss's fight: stopped once the jet is spent, else it played on after the move,
       the move sweep's "a sound left playing") */
    CALL(evt_snd_sfxon, STRING("SFX_BOSS_GESSO_SUMI1"), LW(14))
    WAIT_FRAMES(20)
    CALL(bl_pick_weapon, LW(12), LW(7), LW(12))
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(80)
    END_IF
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(6))
    IF_INT_NOT_EQUAL(LW(6), 1)
        IF_INT_EQUAL(LW(6), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(6), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(6), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        GOTO(50)
    END_IF
    CALL(bl_ink_status, LW(3), LW(4), LW(12)) /* (no damage: the status alone, no hurt reaction) */
    IF_BITS_SET(LW(7), 2)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 0)
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(bl_ink_splat, LW(3)) /* the ink lands on it */
    LABEL(50)
    WAIT_FRAMES(10)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(80)
    CALL(evt_snd_sfxoff, LW(14))
    WAIT_FRAMES(20)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2C")) /* he swims back upright (26 frames) */
    WAIT_FRAMES(26)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    CALL(btlevtcmd_ACRStart, BTL_UNIT_SELF, 0, 25, 25, 20)
    CALL(btlevtcmd_ACRGetResult, LW(6), LW(7))
    IF_INT_EQUAL(LW(6), 2)
        CALL(btlevtcmd_AudienceDeclareAcrobatResult, LW(12), 1, 0, 0, 0)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(BL_POSE_APPEAL))
        WAIT_FRAMES(50)
    ELSE
        CALL(evt_audience_acrobat_notry)
        WAIT_FRAMES(20)
    END_IF
    /* home again */
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL_CHILD(portSlFriendGoHome)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    LABEL(99)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Tentacle Hold: he lunges at the foe, tentacles flung wide, and A as they
 * close (the game's timed press, as Goombella's Headbonk) wraps it up tight:
 * it can't move for a turn. Late, he only squeezes it. */
static EVT_BEGIN(bl_hold)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    /* up to the foe */
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 45)
    CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(14))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(14), -1, 0)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(6))
    /* the lunge: the command's window is as the tentacles close */
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    /* onto its front, on the floor: tentacles round its body (the hop went to the part's hit spot, on top of the foe:
       he stood on its head, and on a spiky one bounced off hurt) */
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 16)
    SUBTRACT(LW(1), 20) /* (a low flyer: up level with its body; the stage floor at the least) */
    IF_INT_LESS(LW(1), 0)
        SET_VALUE(LW(1), 0)
    END_IF
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5f))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 20, -1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(7))
    CALL(btlevtcmd_StopAC)
    IF_INT_NOT_EQUAL(LW(6), 1)
        IF_INT_EQUAL(LW(6), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(6), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(6), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        WAIT_FRAMES(20)
        GOTO(95)
    END_IF
    /* the squeeze */
    CALL(bl_pick_weapon, LW(12), LW(7), LW(12))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(BL_POSE_SQUEEZE))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BOSS_GESSO_ARM_APPEAR1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(20)
    IF_BITS_SET(LW(7), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    WAIT_FRAMES(30)
    /* letting go */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3C"))
    WAIT_FRAMES(16)
    LABEL(95)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.69921875f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL_CHILD(portSlFriendFaceTo)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1A"))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 24, -1)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Ink Read's words: Blooey's own read of the foe, not Goombella's battle Tattle (her "makes me wanna yack"). The numbers
 * are the game's own for the kind: Max HP, Attack and Defense as its Tattle gives them (that text is where the game
 * keeps the Attack), else its data's; then the one thing about it that matters most, from its main part's own
 * attributes (spikes, fire, ice, a shell, wings...). Three pages, his voice; snapped (<snap>: never an empty bubble)
 * and placed clear of the Tattle card's corner (<wpos>: the speech window's place, a little shorter) */
static int readNumberAfter(const char* text, const char* what) {
    const char* at = text != NULL ? strstr(text, what) : NULL;
    int n = 0, any = 0;
    if (at == NULL) {
        return -1;
    }
    for (at += strlen(what); *at >= '0' && *at <= '9'; at++) {
        n = n * 10 + (*at - '0');
        any = 1;
    }
    return any ? n : -1;
}

static const char* readTrait(BattleUnit* unit, int def, int hp) {
    BattleUnitPart* part = BtlUnit_GetPartsPtr(unit, 1);
    const u32 counter = part != NULL ? (u32)part->counterAttributes : 0;
    const u32 attr = part != NULL ? (u32)part->attributes : 0;
    if (counter & COUNTER_ATTR_TOP_SPIKY) {
        return "Spikes up top, man! Don't\nstomp it. Squirt it, slide it,\nanything but your feet.";
    }
    if (counter & (COUNTER_ATTR_FRONT_SPIKY | COUNTER_ATTR_PREEMPTIVE_FRONT_SPIKY)) {
        return "Spiky up front, man. Swing a\nhammer at it and you'll feel\nit. Come down from above.";
    }
    if (counter & (COUNTER_ATTR_FIERY | COUNTER_ATTR_FIERY_STATUS)) {
        return "Hot stuff! Back home we'd\njust put it out. Keep your\nfeet off it, man.";
    }
    if (counter & (COUNTER_ATTR_ICY | COUNTER_ATTR_ICY_STATUS)) {
        return "Cold as the deep sea, man.\nTouch it and you'll be\nshivering for a week.";
    }
    if (counter & (COUNTER_ATTR_ELECTRIC | COUNTER_ATTR_ELECTRIC_STATUS)) {
        return "It's all zappy, man. Touch it\nand you get a jolt. Hit it\nwith something long.";
    }
    if (counter & (COUNTER_ATTR_POISON | COUNTER_ATTR_POISON_STATUS)) {
        return "Poison! Don't touch it, man.\nNot even with a tentacle.";
    }
    if (counter & (COUNTER_ATTR_EXPLOSIVE | COUNTER_ATTR_VOLATILE_EXPLOSIVE)) {
        return "That one goes boom when it\ngets hit, man. Hit it from\nfar away.";
    }
    if (attr & PART_ATTR_WINGED) {
        return "It flies, man. Knock it out\nof the sky and it's a whole\nlot easier to bonk.";
    }
    if (attr & (PART_ATTR_SHELLED | PART_ATTR_BOMB_FLIPPABLE)) {
        return "Hard shell on that one. Flip\nit over and its Defense goes\nbye-bye, man.";
    }
    if (def >= 2) {
        return "Tough hide, man. Hit it with\nsomething that goes right\nthrough, or ink it and wait.";
    }
    if (hp >= 0 && hp <= 5) {
        return "Small fry, man. A couple of\ngood bonks and it's done.";
    }
    return "Big one, man. Keep the\npressure on and don't let it\ncatch its breath.";
}

/* in: the foe; out: his read's text (the game's encoding, printed as it is: flags bit 0) */
static USER_FUNC(bl_read_text) {
    static char sText[640];
    static const char* const kOpen[] = {
        "Ink-spection time! Name's\n%s, man.",
        "Ink-spection time! That one's\ncalled %s.",
        "Here's my read, man. It goes\nby %s.",
    };
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, evtGetValue(event, event->args[0]));
    const TattleEntry* t = unit != NULL ? battleGetUnitMonosiriPtr(unit->currentKind) : NULL;
    const char* name = t != NULL && t->enemyTag != NULL ? msgSearch(t->enemyTag) : NULL;
    const char* said = t != NULL && t->tattleBtlTag != NULL ? msgSearch(t->tattleBtlTag) : NULL;
    BattleUnitPart* part = unit != NULL ? BtlUnit_GetPartsPtr(unit, 1) : NULL;
    int hp = readNumberAfter(said, "Max HP is ");
    int atk = readNumberAfter(said, "Attack is ");
    int def = readNumberAfter(said, "Defense is ");
    char open[128], stats[128];
    (void)isFirstCall;
    if (unit == NULL) {
        evtSetValue(event, event->args[1], (EvtWord)(AddrWord)"<snap>...<k>");
        return EVT_RETURN_DONE;
    }
    if (hp < 0 && unit->kindParams != NULL) {
        hp = unit->kindParams->maxHp;
    }
    if (def < 0) {
        def = part != NULL && part->defense != NULL ? part->defense->defenses[0] : 0;
    }
    snprintf(open, sizeof(open), kOpen[(unsigned)unit->currentKind % 3], name != NULL ? name : "...");
    if (atk >= 0) {
        snprintf(stats, sizeof(stats), "Max HP is %d, Attack is %d,\nand Defense is %d.", hp, atk, def);
    } else {
        snprintf(stats, sizeof(stats), "Max HP is %d, and Defense\nis %d.", hp, def);
    }
    snprintf(sText, sizeof(sText), "<snap><wpos -280 232 560 164>%s\n<k>\n<p>\n%s\n<k>\n<p>\n%s\n<k>", open, stats,
             readTrait(unit, def, hp));
    printf("[superluigi] Blooey's Ink Read: kind %d: HP %d, ATK %d, DEF %d\n", (int)unit->currentKind, hp, atk,
           def);
    fflush(stdout);
    evtSetValue(event, event->args[1], (EvtWord)(AddrWord)sText);
    return EVT_RETURN_DONE;
}

/* in: a unit: its kind counts as tattled from now on (its HP shows, its Tattle Log entry fills) */
static USER_FUNC(bl_flag_tattled) {
    (void)isFirstCall;
    battleSetUnitMonosiriFlag(BattleGetUnitPtr(_battleWorkPointer, evtGetValue(event, event->args[0]))->currentKind);
    return EVT_RETURN_DONE;
}

/* in: the unit: a small puff of his black ink over his head (his appeal's, and the read's) */
static USER_FUNC(bl_puff) {
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    EffectEntry* eff;
    Vec pos;
    (void)isFirstCall;
    BtlUnit_GetPos(unit, &pos.x, &pos.y, &pos.z);
    eff = effOpukuJetwN64Entry(0, 6, pos.x, pos.y + 30.0f, pos.z, 0.4f);
    if (eff != NULL) {
        EffOpukuJetwN64Work* w = (EffOpukuJetwN64Work*)eff->userdata;
        w->rotZ = 0.0f;
        w->colorR = w->colorG = w->colorB = 0;
        w->color2R = w->color2G = w->color2B = 0;
    }
    return EVT_RETURN_DONE;
}

/* Blooey's own jingles, made from his game's sounds (never Goombella's SFX_BTL_KURI_*), spawned so he keeps posing.
 * Learned: the Blooper's rise (SFX_BOSS_GESSO_UP1) and bubbles going up a major arpeggio (SFX_ENM_BUBBLE_MOVE1
 * at 0, +400, +700, +1200 cents). */
static EVT_BEGIN(bl_jingle_learned)
    CALL(evt_snd_sfxon, STRING("SFX_BOSS_GESSO_UP1"), 0)
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BUBBLE_MOVE1"), LW(14))
    CALL(evt_snd_sfx_pit, LW(14), 0)
    WAIT_FRAMES(6)
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BUBBLE_MOVE1"), LW(14))
    CALL(evt_snd_sfx_pit, LW(14), 400)
    WAIT_FRAMES(6)
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BUBBLE_MOVE1"), LW(14))
    CALL(evt_snd_sfx_pit, LW(14), 700)
    WAIT_FRAMES(6)
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BUBBLE_MOVE1"), LW(14))
    CALL(evt_snd_sfx_pit, LW(14), 1200)
    RETURN
EVT_END()

/* Failed: the Blooper's sink (SFX_BOSS_GESSO_DOWN1) and two bubbles falling a tritone */
static EVT_BEGIN(bl_jingle_fail)
    CALL(evt_snd_sfxon, STRING("SFX_BOSS_GESSO_DOWN1"), 0)
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BUBBLE_MOVE1"), LW(14))
    CALL(evt_snd_sfx_pit, LW(14), -300)
    WAIT_FRAMES(10)
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BUBBLE_MOVE1"), LW(14))
    CALL(evt_snd_sfx_pit, LW(14), -900)
    RETURN
EVT_END()

/* Ink Read, his host's Tattle: he peers at the foe with a tentacle raised like a pen, the game's own cursor command
 * lines up on it, and he reads out its tattle on the game's card (the Tattle Log fills, its HP shows from then on) */
static EVT_BEGIN(bl_read)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.69921875f))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 350)
    CALL(evt_btl_camera_set_posoffset, 0, 40, 0, 0)
    /* he peers: one tentacle up, the scribble of ink */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(BL_POSE_AIM))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BOSS_GESSO_ARM_APPEAR1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_MS(500)
    /* the scribble: A_4B carries on from where A_4A leaves his pen tentacle (a loop of quick strokes), never back
       to A_4A, which starts from rest and would drop the tentacle each time */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(BL_POSE_READ))
    LOOP(2)
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BOSS_GESSO_ARM_MOVE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(bl_puff, BTL_UNIT_SELF)
        WAIT_MS(750)
    END_LOOP
    /* the game's cursor command on the foe */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, LW(3), LW(4), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 21, 1, 0)
    BEGIN_SIBLING_EVENT
        CALL(evt_btl_camera_set_mode, 0, 0)
        CALL(evt_btl_camera_set_posoffset, 0, 0, 0, 0)
    END_SIBLING_EVENT
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_SET(LW(6), 2)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(6))
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(0), LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
    ELSE
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(0), -1)
    END_IF
    CALL(btlevtcmd_GetResultAC, LW(6))
    /* missed the lining up: a question mark over him and nothing learned */
    IF_BITS_CLEAR(LW(6), 2)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(evt_eff_fukidashi, 2, STRING(""), 0, 2, 0, LW(0), LW(1), LW(2), 30, 0, 56)
        SPAWN_EVENT(bl_jingle_fail)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Q_1"))
        WAIT_FRAMES(56)
        GOTO(90)
    END_IF
    /* lined up: his learned jingle, and a stylish window as he poses */
    SPAWN_EVENT(bl_jingle_learned)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(BL_POSE_APPEAL))
    WAIT_FRAMES(3)
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        WAIT_FRAMES(53)
    END_SIBLING_EVENT
    CALL(btlevtcmd_ftof, 0, LW(0))
    CALL(btlevtcmd_ftof, 53, LW(1))
    CALL(btlevtcmd_ACRStart, BTL_UNIT_SELF, LW(0), LW(1), LW(1), 0)
    CALL(btlevtcmd_ACRGetResult, LW(6), LW(7))
    IF_INT_GREATER_OR_EQUAL(LW(6), 2)
        DELETE_EVENT(LW(15))
        CALL(btlevtcmd_AudienceDeclareAcrobatResult, LW(12), 1, 0, 0, 0)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
        CALL(btlevtcmd_ftomsec, 28, LW(0))
        WAIT_MS(LW(0))
    ELSE
        CALL(evt_audience_acrobat_notry)
        CALL(btlevtcmd_WaitEventEnd, LW(15))
    END_IF
    /* the game's tattle card for the foe (work 0 is the card's step, as Goombella's), brought in his way: a tentacle
       flicks out (SFX_BOSS_GESSO_ARM_GOOUT1) with an ink puff over him as the card opens */
    CALL(btlevtcmd_SetTalkPose, BTL_UNIT_SELF, STRING(BL_POSE_READ))
    CALL(btlevtcmd_SetStayPose, BTL_UNIT_SELF, STRING(BL_POSE_READ))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BOSS_GESSO_ARM_GOOUT1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(bl_puff, BTL_UNIT_SELF)
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 0)
    SPAWN_EVENT(christine_dictionary_event)
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 1)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_off_posoffset_manual, 0)
    LABEL(10)
    CALL(btlevtcmd_GetUnitWork, BTL_UNIT_SELF, 0, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 3)
        WAIT_FRAMES(1)
        GOTO(10)
    END_IF
    CALL(bl_read_text, LW(3), LW(0))
    CALL(evt_msg_print, 3, LW(0), 0, BTL_UNIT_SELF) /* (his own words, as they are: bit 0) */
    CALL(bl_flag_tattled, LW(3))
    CALL(btlevtcmd_SetTalkPose, BTL_UNIT_SELF, STRING("T_1"))
    CALL(btlevtcmd_SetStayPose, BTL_UNIT_SELF, STRING("S_1"))
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 4)
    LABEL(20)
    CALL(btlevtcmd_GetUnitWork, BTL_UNIT_SELF, 0, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        WAIT_FRAMES(1)
        GOTO(20)
    END_IF
    LABEL(90)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_off_posoffset_manual, 0)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Appeal (data tag 5): his own, a puff of ink and the chest out, then the audience is fired up */
static EVT_BEGIN(bl_appeal)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(BL_POSE_APPEAL))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_MARIO_APPEAL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(bl_puff, BTL_UNIT_SELF)
    WAIT_MS(667)
    CALL(btlevtcmd_AudienceAppeal, BTL_UNIT_SELF)
    WAIT_FRAMES(30)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Victory (data tag 64): his cheer */
static EVT_BEGIN(bl_win)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
    WAIT_FRAMES(56)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    RETURN
EVT_END()

static void setDamage(BattleWeapon* w, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    memset(w->hpDamageWork, 0, sizeof(w->hpDamageWork));
    w->hpDamageWork[0] = a, w->hpDamageWork[1] = b, w->hpDamageWork[2] = c;
    w->hpDamageWork[3] = d, w->hpDamageWork[4] = e, w->hpDamageWork[5] = f;
}

static BattleUnitKind* blooeyUnit(void) {
    const BattleDataEntry* d;
    int n = 0;
    /* Torpedo, 0 FP: one foe on the ground or flying low (a fail, a success, by rank: 1/2, 2/3, 3/4) */
    sTorpedo = partyWeapon_ChristineNormalAttack;
    sTorpedo.name = "sl_bl_torpedo";
    sTorpedo.description = "sl_bl_torpedo_h";
    sTorpedo.acHelpMsg = "sl_bl_torpedo_ac";
    sTorpedo.targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE;
    /* a ram from the side, as the hammer: spikes up top can't reach him, spikes in front can (Goombella's Headbonk
       comes from above: top spikes bounced him off hurt mid-move and the foe took nothing) */
    sTorpedo.counterResistFlags = COUNTER_RESIST_TOP_SPIKY;
    setDamage(&sTorpedo, 1, 2, 2, 3, 3, 4);
    sTorpedo.attackEvtScript = bl_torpedo;
    /* Ink Squirt, 3 FP: every foe on the ground, no damage; dizzy (2 turns) on a full gauge, else a chance of 1 */
    sInk = partyWeapon_ClaudaBreathAttack;
    sInk.name = "sl_bl_ink";
    sInk.description = "sl_bl_ink_h";
    sInk.acHelpMsg = "sl_bl_ink_ac";
    sInk.baseFpCost = 3;
    sInk.hpDamageFn = NULL;
    setDamage(&sInk, 0, 0, 0, 0, 0, 0);
    sInk.galeForceChance = 0;
    sInk.damagePattern = 0; /* (Gale Force's 25 is the blown-away reaction: foes spun as dark blurs) */
    sInk.dizzyChance = 100;
    sInk.dizzyTime = 2;
    sInk.attackEvtScript = bl_ink;
    sInkWeak = sInk;
    sInkWeak.dizzyChance = 50;
    sInkWeak.dizzyTime = 1;
    /* Ultra: ink in the eyes as well, their defense down for a turn */
    sInkUltra = sInk;
    sInkUltra.defChangeChance = 100;
    sInkUltra.defChangeTime = 1;
    sInkUltra.defChangeStrength = -1;
    /* Ink Read, 0 FP: his host's Tattle (the game's own move, the card and the Tattle Log) */
    sRead = partyWeapon_ChristineMonosiri;
    sRead.name = "sl_bl_read";
    sRead.description = "sl_bl_read_h";
    sRead.attackEvtScript = bl_read;
    /* Tentacle Hold, 2 FP (Super rank): one foe; on time it can't move for a turn */
    sHold = partyWeapon_ChristineNormalAttack;
    sHold.name = "sl_bl_hold";
    sHold.description = "sl_bl_hold_h";
    sHold.acHelpMsg = "sl_bl_hold_ac";
    sHold.baseFpCost = 2;
    sHold.targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE;
    sHold.counterResistFlags = COUNTER_RESIST_TOP_SPIKY; /* (he wraps its body from the front, never its top) */
    setDamage(&sHold, 1, 1, 1, 2, 2, 2);
    sHold.stopChance = 100;
    sHold.stopTime = 1;
    sHold.attackEvtScript = bl_hold;
    sHoldWeak = sHold;
    sHoldWeak.stopChance = 0;
    sHoldWeak.stopTime = 0;
    sHoldUltra = sHold; /* Ultra: it can't move for two turns */
    sHoldUltra.stopTime = 2;
    /* Blooey Toss (the statue's fight only): the Torpedo's command, high in an arc */
    sToss = sTorpedo;
    sToss.name = "sl_bl_toss";
    sToss.description = "sl_bl_toss_h";
    sToss.targetClassFlags &= ~TARGET_CLASS_MAIN_PARTS;
    sToss.targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE;
    sToss.counterResistFlags = COUNTER_RESIST_PREEMPTIVE_SPIKY | COUNTER_RESIST_FRONT_SPIKY; /* (from above) */
    setDamage(&sToss, 2, 3, 3, 4, 4, 5);

    sParts[0] = unitpartsdata_Party_Christine[0];
    sParts[0].partName = "sl_name_blooey";
    sParts[0].modelName = "c_lp_gesso";
    sParts[0].poseTable = kBattlePoses;
    for (d = unitdata_Party_Christine.dataTable; d != NULL && d->tag != 0 && n < 15; d++) {
        sData[n] = *d;
        if (d->tag == 1) {
            sData[n].data = (void*)makeMenu;
        } else if (d->tag == 5) {
            sData[n].data = (void*)bl_appeal; /* Goombella's kiss is hers */
        } else if (d->tag == 64) {
            sData[n].data = (void*)bl_win; /* Goombella's played her PKR_Y_1, which he hasn't got */
        } else if (d->tag == 6) {
            sData[n].data = portSlFriendAudienceAttack; /* (Goombella's, her named poses) */
        }
        n++;
    }
    sData[n].tag = 0;
    sData[n].data = NULL;
    sKind = unitdata_Party_Christine;
    sKind.name = "sl_name_blooey";
    sKind.parts = sParts;
    sKind.dataTable = sData;
    return &sKind;
}

/* --- Swim --- */

static int sRiding;

/* Crossings in the story's own rooms where Swim works: the room's name, and the two shores (x, y, z each). Empty
 * until each room has been looked at, so Swim never skips a part of the story. Ends with a NULL map. */
static const struct {
    const char* map;
    float x, y, z, x2, y2, z2;
} kSwimSpots[] = {
    {NULL, 0, 0, 0, 0, 0, 0},
};
static PortSlPoint sTablePoint;

/* the swim point Luigi stands by: a room's own (evt_sl_swim_point), or a kSwimSpots crossing of this room;
 * end as portSlPointNear's (0: he stands by the first shore) */
static PortSlPoint* swimPoint(float x, float z, int* end) {
    PortSlPoint* p = portSlPointNear(PORT_SL_ABILITY_SWIM, x, z, end);
    size_t i;
    if (p != NULL || gp == NULL) {
        return p;
    }
    for (i = 0; kSwimSpots[i].map != NULL; i++) {
        const float d0 = hypotf(x - kSwimSpots[i].x, z - kSwimSpots[i].z);
        const float d1 = hypotf(x - kSwimSpots[i].x2, z - kSwimSpots[i].z2);
        if (strcmp(kSwimSpots[i].map, gp->currentMapName) != 0 || (d0 > 70.0f && d1 > 70.0f)) {
            continue;
        }
        memset(&sTablePoint, 0, sizeof(sTablePoint));
        sTablePoint.on = 1;
        sTablePoint.x = kSwimSpots[i].x, sTablePoint.y = kSwimSpots[i].y, sTablePoint.z = kSwimSpots[i].z;
        sTablePoint.x2 = kSwimSpots[i].x2, sTablePoint.y2 = kSwimSpots[i].y2, sTablePoint.z2 = kSwimSpots[i].z2;
        sTablePoint.radius = 70.0f;
        if (end != NULL) {
            *end = d0 <= 70.0f ? 0 : 1;
        }
        return &sTablePoint;
    }
    return NULL;
}

/* in: a swim point (0-7) and its two shores (x, y, z each); map scripts set them in their init */
USER_FUNC(evt_sl_swim_point) {
    EvtWord* a = event->args;
    PortSlPoint* p = portSlPointGet(PORT_SL_ABILITY_SWIM, (int)evtGetValue(event, a[0]));
    (void)isFirstCall;
    if (p != NULL) {
        p->on = 1;
        p->x = (f32)evtGetValue(event, a[1]);
        p->y = (f32)evtGetValue(event, a[2]);
        p->z = (f32)evtGetValue(event, a[3]);
        p->x2 = (f32)evtGetValue(event, a[4]);
        p->y2 = (f32)evtGetValue(event, a[5]);
        p->z2 = (f32)evtGetValue(event, a[6]);
        p->radius = 70.0f;
        p->script = NULL;
    }
    return EVT_RETURN_DONE;
}

/* kept for the rooms that call it: the points are cleared with every map change */
USER_FUNC(evt_sl_swim_clear) {
    (void)event;
    (void)isFirstCall;
    sRiding = 0;
    return EVT_RETURN_DONE;
}

/* out: whether Luigi rides Blooey now (the lava doesn't burn him) */
int portSlRiding(void) {
    return sRiding;
}

/* out: the shore to swim to from Luigi's place (x, y, z), and 1, or 0 when
 * no shore of a swim point is within reach */
static USER_FUNC(swim_find) {
    EvtWord* a = event->args;
    MarioWork* m = marioGetPtr();
    int end = 0;
    PortSlPoint* p = swimPoint(m->position.x, m->position.z, &end);
    (void)isFirstCall;
    evtSetValue(event, a[0], p == NULL ? 0 : (s32)(end ? p->x : p->x2));
    evtSetValue(event, a[1], p == NULL ? 0 : (s32)(end ? p->y : p->y2));
    evtSetValue(event, a[2], p == NULL ? 0 : (s32)(end ? p->z : p->z2));
    evtSetValue(event, a[3], p != NULL);
    if (p != NULL) {
        /* a long crossing takes its time: 3 ms a unit, 1.8 s at the least */
        const float tx = end ? p->x : p->x2, tz = end ? p->z : p->z2;
        const int ms = (int)(hypotf(tx - m->position.x, tz - m->position.z) * 3.0f);
        evtSetValue(event, a[4], ms < 1800 ? 1800 : ms);
    }
    sRiding = p != NULL;
    return EVT_RETURN_DONE;
}

static USER_FUNC(swim_done) {
    (void)event;
    (void)isFirstCall;
    sRiding = 0;
    return EVT_RETURN_DONE;
}

/* Swim's ride: Blooey under Luigi, his back at Luigi's feet, never below the shore he set off from */
#define SWIM_RIDE_H 24
static int sFollow;
static f32 sFollowFloor;

static USER_FUNC(swim_follow_on) {
    PartyEntry* p = partyGetPtr(marioGetPartyId());
    (void)event;
    (void)isFirstCall;
    sFollow = 1;
    sFollowFloor = p != NULL ? p->position.y : marioGetPtr()->position.y;
    return EVT_RETURN_DONE;
}

static USER_FUNC(swim_follow_off) {
    (void)event;
    (void)isFirstCall;
    sFollow = 0;
    return EVT_RETURN_DONE;
}

/* each frame until swim_follow_off */
static USER_FUNC(swim_follow) {
    MarioWork* m = marioGetPtr();
    PartyEntry* p = partyGetPtr(marioGetPartyId());
    (void)event;
    (void)isFirstCall;
    if (!sFollow) {
        return EVT_RETURN_DONE;
    }
    if (p != NULL) {
        const f32 y = m->position.y - SWIM_RIDE_H;
        p->position.x = m->position.x;
        p->position.y = y > sFollowFloor ? y : sFollowFloor;
        p->position.z = m->position.z;
    }
    return EVT_RETURN_BLOCK;
}

/* out: 1 while the ride goes on, and where Blooey is: a ripple trails him (the game's own water ripple) */
static USER_FUNC(swim_ripple_pos) {
    EvtWord* a = event->args;
    PartyEntry* p = partyGetPtr(marioGetPartyId());
    (void)isFirstCall;
    evtSetValue(event, a[0], p != NULL ? (s32)p->position.x : 0);
    evtSetValue(event, a[1], p != NULL ? (s32)p->position.y : 0);
    evtSetValue(event, a[2], p != NULL ? (s32)p->position.z : 0);
    evtSetValue(event, a[3], sFollow && p != NULL);
    return EVT_RETURN_DONE;
}

/* out: 1 if the swim point here has a script of its own (a dive: Blooey goes
 * alone, chapter 2's well), which then runs once the ability's handed back */
static USER_FUNC(swim_dive) {
    MarioWork* m = marioGetPtr();
    PortSlPoint* p = swimPoint(m->position.x, m->position.z, NULL);
    EventEntry* e = NULL;
    (void)isFirstCall;
    if (p != NULL && p->script != NULL) {
        /* the dive runs inside the ability (type 26, as the ability's own script): a plain
         * evtEntry would wait for the field's system level 1 to end, which only the dive ends */
        p->used = 1;
        e = evtEntryType((EvtWord*)p->script, 0, 0, 26);
        if (e != NULL) {
            e->lwData[0] = (EvtWord)(p - portSlPointGet(PORT_SL_ABILITY_SWIM, 0));
        }
    }
    evtSetValue(event, event->args[0], e != NULL);
    return EVT_RETURN_DONE;
}

/* which side Luigi faces: 1 right, -1 left */
static float faceSide(void) {
    return sinf(marioGetPtr()->directionView * 3.14159265f / 180.0f) >= 0.0f ? 1.0f : -1.0f;
}

/* the foe an ink squirt before him reaches, or NULL */
static NpcEntry* inkTarget(void) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    if (party == NULL || marioGetPtr() == NULL) {
        return NULL;
    }
    /* (ahead of Luigi, where the player aims: Blooey trails him, and a foe Luigi stood facing was read instead) */
    return portSlStrikeFind(marioGetPtr()->position.x + 40.0f * faceSide(), marioGetPtr()->position.y,
                            marioGetPtr()->position.z, 50.0f);
}

/* The squirt's aim: his tentacle end, the end the ink comes out of, points AT what he squirts at, head
 * away. His own A_2B lays him over onto his side toward his front (no turn of the whole of him), so he
 * only has to face it; sLeanSide is the side it's toward (1 right, -1 left) */
#define BL_FIELD_PIVOT 16.0f /* his middle, above his feet */
#define BL_FIELD_TIP 18.0f   /* his middle to the tips of his tentacles, A_2B having him on his side */
static float sLeanSide = 1.0f;

/* the tips of his tentacles in the field once A_2B has him on his side (the ink leaves from there) */
static void fieldFront(const PartyEntry* party, float side, float out[3]) {
    (void)side;
    out[0] = party->position.x + BL_FIELD_TIP * sLeanSide;
    out[1] = party->position.y + BL_FIELD_PIVOT;
    out[2] = party->position.z + 2.0f;
}

/* he faces the foe before Luigi (Luigi's way: what he squirts is before Luigi), or ahead with none */
static USER_FUNC(bl_face_target) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    MarioWork* m = marioGetPtr();
    NpcEntry* npc;
    float tx;
    (void)event;
    (void)isFirstCall;
    if (party == NULL || m == NULL) {
        return EVT_RETURN_DONE;
    }
    npc = inkTarget();
    tx = npc != NULL ? npc->position.x : party->position.x + 70.0f * faceSide();
    sLeanSide = tx >= party->position.x ? 1.0f : -1.0f;
    party->displayDirectionTarget = party->displayDirection =
        sLeanSide == faceSide() ? m->displayDirection : revise360(m->displayDirection + 180.0f);
    return EVT_RETURN_DONE;
}

/* before he squirts (never through Luigi): a short float to Luigi's target side, just ahead of him toward
 * it (in: 2 the foe before Luigi, or ahead with none), so the line from his tentacles
 * to it is clear. Over BL_FLOAT_FRAMES, eased; his follow takes him back after (evt_sl_ability_done) */
#define BL_FLOAT_AHEAD 30.0f
#define BL_FLOAT_FRAMES 18
static float sFloatFrom[2], sFloatTo[2];
static int sFloatT;
static USER_FUNC(bl_float_clear) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    MarioWork* m = marioGetPtr();
    const s32 mode = evtGetValue(event, event->args[0]);
    float e;
    if (party == NULL || m == NULL) {
        return EVT_RETURN_DONE;
    }
    if (isFirstCall) {
        float tx, side, ahead;
        NpcEntry* npc = inkTarget();
        if (npc != NULL) {
            tx = npc->position.x;
        } else {
            tx = m->position.x + 70.0f * faceSide();
        }
        side = tx >= m->position.x ? 1.0f : -1.0f;
        /* just ahead of Luigi, never past the target (a little short of it) */
        ahead = BL_FLOAT_AHEAD;
        if (fabsf(tx - m->position.x) - 46.0f < ahead) { /* (room for his body and the jet: never on top of it) */
            ahead = fabsf(tx - m->position.x) - 46.0f;
            ahead = ahead < 14.0f ? 14.0f : ahead;
        }
        sFloatFrom[0] = party->position.x, sFloatFrom[1] = party->position.z;
        sFloatTo[0] = m->position.x + side * ahead, sFloatTo[1] = m->position.z + 2.0f;
        sFloatT = 0;
        /* turning to it on the way (the game's own paper turn), not snapped round once there */
        party->displayDirectionTarget = side == faceSide() ? m->displayDirection : revise360(m->displayDirection + 180.0f);
        printf("[superluigi] Blooey floats to Luigi's %s side (%.0f %.0f), clear of him\n",
               side > 0.0f ? "right" : "left", sFloatTo[0], sFloatTo[1]);
        fflush(stdout);
    }
    sFloatT++;
    e = (float)sFloatT / BL_FLOAT_FRAMES;
    e = e > 1.0f ? 1.0f : e;
    e = e * e * (3.0f - 2.0f * e);
    party->position.x = sFloatFrom[0] + (sFloatTo[0] - sFloatFrom[0]) * e;
    party->position.z = sFloatFrom[1] + (sFloatTo[1] - sFloatFrom[1]) * e;
    return sFloatT >= BL_FLOAT_FRAMES ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

static int sInkSfx = -1; /* the field squirt's ink sound (Gesso's, a loop: stopped as the jet ends) */

/* the field squirt's sound off */
static USER_FUNC(bl_field_ink_stop) {
    (void)event;
    (void)isFirstCall;
    if (sInkSfx >= 0) {
        psndSFXOff(sInkSfx);
        sInkSfx = -1;
    }
    return EVT_RETURN_DONE;
}

static NpcEntry* sInkNpc; /* the foe the field squirt is aimed at (bl_field_ink), for bl_field_ink_land */
static float sInkEnd[3];  /* where the jet ends (aimed at nothing: a foe there when it lands takes it all the same) */

/* Ink Squirt in the field (no swim point here): A_2B lays him over at it and the jet leaves his front for the foe before
   him, landing on it; that foe is struck first (the battle opens with his Ink Squirt) */
static USER_FUNC(bl_field_ink) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    MarioWork* m = marioGetPtr();
    NpcEntry* npc;
    float side, o[3], t[3];
    (void)event;
    (void)isFirstCall;
    sInkNpc = NULL;
    if (party == NULL || m == NULL) {
        return EVT_RETURN_DONE;
    }
    side = faceSide();
    npc = inkTarget();
    if (npc != NULL) {
        t[0] = npc->position.x; /* (found ahead of him, on his facing side: the jet keeps that side) */
        t[1] = npc->position.y + (npc->height > 1.0f ? npc->height * 0.5f : 14.0f);
        t[2] = npc->position.z;
    }
    fieldFront(party, side, o);
    if (npc == NULL) {
        t[0] = o[0] + 70.0f * side, t[1] = party->position.y + 6.0f, t[2] = o[2];
    }
    inkJet(0, 60, o[0], o[1], o[2], t[0], t[1], t[2], 0.9f);
    sInkSfx = psndSFXOn_3D("SFX_BOSS_GESSO_SUMI1", &party->position);
    sInkNpc = npc;
    sInkEnd[0] = t[0], sInkEnd[1] = t[1], sInkEnd[2] = t[2];
    printf("[superluigi] Blooey squirts %s\n", npc != NULL ? "at a foe" : "ahead, at nothing in particular");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the field squirt's ink landing on the foe it was aimed at: struck first (the battle opens with his Ink Squirt) */
static USER_FUNC(bl_field_ink_land) {
    NpcEntry* npc = sInkNpc;
    (void)event;
    (void)isFirstCall;
    if (npc == NULL) {
        /* aimed at nothing: a foe that has come into the jet's end takes it all the same */
        npc = portSlStrikeFind(sInkEnd[0], sInkEnd[1], sInkEnd[2], 30.0f);
    }
    if (npc != NULL && (npc->flags & NPC_FLAG_ACTIVE)) {
        inkSplat(npc->position.x, npc->position.y + (npc->height > 1.0f ? npc->height * 0.5f : 14.0f),
                 npc->position.z + 4.0f, 0.7f);
        if (portSlFirstStrike(npc, &sInk)) {
            printf("[superluigi] Blooey's ink reaches '%s'\n", npc->description);
            fflush(stdout);
        }
    }
    sInkNpc = NULL;
    return EVT_RETURN_DONE;
}

/* Blooey's ability: Luigi climbs on and they cross to the other shore; with no shore in reach, Ink Squirt */
static EVT_BEGIN(swim_evt)
    CALL(swim_dive, LW(3))
    IF_INT_EQUAL(LW(3), 1)
        /* the dive's script was entered at system level 1, so it waits stopped until the
         * field is back at 0: hand the friend back here, and it runs */
        CALL(evt_sl_ability_done)
        RETURN
    END_IF
    CALL(swim_find, LW(0), LW(1), LW(2), LW(3), LW(7))
    IF_INT_EQUAL(LW(3), 0)
        CALL(swim_done)
        /* his field ability is the Ink Squirt, an action: X always squirts, never a word (his Tattle is
         * his battle Ink Read only) */
        /* into place first, then the breath, then the tip: he zipped across Luigi in 10 frames after the breath,
           straight into the squirt */
        CALL(bl_float_clear, 2) /* to Luigi's side toward the foe: never ink through him */
        CALL(bl_face_target)
        /* his own breath (A_2A), then over onto his side with his tentacles at it and three strokes (A_2B), then
           back upright (A_2C): the battle's Ink Squirt, his own animations */
        CALL(evt_party_set_pose, 0, STRING("A_2A"))
        CALL(evt_snd_sfxon, STRING("SFX_BTL_CLAUD_BREATH1"), 0)
        WAIT_FRAMES(28)
        CALL(evt_party_set_pose, 0, STRING("A_2B"))
        WAIT_FRAMES(12)
        CALL(bl_field_ink)
        WAIT_FRAMES(12)
        CALL(bl_field_ink_land)
        WAIT_FRAMES(24)
        CALL(bl_field_ink_stop)
        CALL(evt_party_set_pose, 0, STRING("A_2C"))
        WAIT_FRAMES(26)
        CALL(evt_party_set_pose, 0, STRING("S_1"))
        CALL(evt_sl_ability_done)
        RETURN
    END_IF
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_mario_get_pos, 0, LW(4), LW(5), LW(6))
    CALL(evt_party_jump_pos, 0, LW(4), LW(5), LW(6), 250, 0, -1000)
    CALL(evt_party_set_pose, 0, STRING(BL_POSE_SWIM))
    /* Blooey kept under Luigi's feet for the whole ride: he moved on his own (1.6 s against Luigi's
     * 1.8 s or more) and Luigi's arc went a body's height over him, so the two crossed apart */
    CALL(swim_follow_on)
    BEGIN_INLINE_EVENT
        CALL(swim_follow)
    END_INLINE_EVENT
    /* a ripple at the shore he leaves, and one trailing him every so often while he glides */
    CALL(evt_eff, 0, STRING("ripple"), 1, LW(4), LW(5), LW(6), 0, 0, 0, 0, 0, 0, 0, 0)
    BEGIN_INLINE_EVENT
        LOOP(10000)
            CALL(swim_ripple_pos, LW(10), LW(11), LW(12), LW(13))
            IF_INT_EQUAL(LW(13), 0)
                BREAK_LOOP
            END_IF
            CALL(evt_eff, 0, STRING("ripple"), 1, LW(10), LW(11), LW(12), 0, 0, 0, 0, 0, 0, 0, 0)
            WAIT_FRAMES(22)
        END_LOOP
    END_INLINE_EVENT
    /* up onto his back, then the ride: a low glide to the far shore (a walk would sink him to the
     * pool's floor) */
    CALL(evt_snd_sfxon, STRING("SFX_PARTY_BATTLE_JUMP1"), 0)
    CALL(evt_snd_sfxon, STRING("SFX_BOSS_GESSO_ARM_MOVE1"), 0)
    ADD(LW(5), SWIM_RIDE_H)
    CALL(evt_mario_jump_pos, LW(4), LW(5), LW(6), 300, 1, 25)
    CALL(evt_mario_jump_pos, LW(0), LW(1), LW(2), LW(7), 0, 8)
    CALL(swim_follow_off)
    CALL(evt_eff, 0, STRING("ripple"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    /* and up onto the shore beside him */
    CALL(evt_party_jump_pos, 0, LW(0), LW(1), LW(2), 300, 0, -1000)
    CALL(evt_party_set_pose, 0, STRING("S_1"))
    CALL(evt_mario_key_onoff, 1)
    CALL(swim_done)
    CALL(evt_sl_ability_done)
    RETURN
EVT_END()

/* the party's use function in Goombella's slot while Blooey is in it */
static void blooeyUse(PartyEntry* party) {
    portSlFieldUse(party, swim_evt);
}

/* swapped in: nothing of his own (no X glyph near targets: Mario's partners show none; no field Tattle) */
static void blooeySwapped(int on) {
    (void)on;
}

static const char* const kText[] = {
    "sl_name_blooey", "Blooey",
    "sl_bl_torpedo", "Torpedo",
    "sl_bl_torpedo_h", "Winds up and shoots head first\nat one foe, then bounces off.",
    "sl_bl_torpedo_ac", "Hold the Control Stick left to\nwind him up. Let go when the\nstar lights up!",
    "sl_bl_ink", "Ink Squirt",
    "sl_bl_ink_h", "Inks every foe on the ground:\nthey get dizzy and can miss.",
    "sl_bl_ink_ac", "Press <icon PAD_A 0.6 1 2 6> over and over to\nfill the gauge before time\nruns out!",
    "sl_bl_hold", "Tentacle Hold",
    "sl_bl_hold_h", "Wraps one foe up tight: it can't\nmove for a turn (two at Ultra).",
    "sl_bl_hold_ac", "Press <icon PAD_A 0.6 1 2 6> just as his\ntentacles close around\nthe foe!",
    "sl_bl_read", "Ink Read",
    "sl_bl_read_h", "Reads one foe out loud. Its HP\nshows from then on.",
    NULL,
};

/* the rank each sWaza row comes at, as makeMenu offers them (Torpedo, Ink Squirt, Ink Read; Tentacle Hold from Super) */
static const signed char kMenuRanks[4] = {0, 0, 0, 1};

static const PortSlFriend kBlooey = {
    PORT_SL_FRIEND_BLOOEY,
    SLOT,
    "Blooey",
    "c_lp_gesso",
    "A Blooper with a big heart. His\nhometown calls him the White Torpedo.",
    kPoses,
    blooeyUse,
    NULL,
    "S_1",
    blooeyUnit,
    sWaza,
    "art/icons/blooey/blooey_menu.png",
    "art/icons/blooey/blooey_hud.png",
    10,
    1,
    kText,
    blooeySwapped,
    .menuRanks = kMenuRanks,
};

const PortSlFriend* portSlFriendBlooey(void) {
    return &kBlooey;
}
