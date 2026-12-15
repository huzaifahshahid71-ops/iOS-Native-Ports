/* Brothers mode in battle (port/include/port/brothers.h, docs/BROTHERS.md):
 * Luigi as a second Mario unit on Mario's side, with versus_aurora.c's
 * technique for its second Mario: the unit entered after Mario's
 * (Btl_UnitSetup), the game's "Mario" his while he acts (BattleGetMarioPtr),
 * his HUD drawn under the game's, his HP and FP kept for the next battle
 * (BattleSetMarioParamToFieldBattle). His turn's input and his guards are
 * the second controller's (brothers_pc.c through second_player_pc.c).
 *
 * The battle is lost when both brothers are down (Mario's unit kind is what
 * the player's side needs standing: either one keeps the battle going); a
 * brother who is down skips his turns, as a fallen partner does.
 *
 * Nothing here acts unless the mode is on (and no versus fight is). */
#include "port/brothers.h"
#include "port/luigi.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/versus.h"
#include "port/split_screen.h"
#include "port/hud.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/dispdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "system.h"
#include "port/stats.h" /* portRecapRect: the battle's recap card */
#include "port/coop_partners.h" /* portCoopPartnersUnitOwn: an own partner's FP is its own */
#include "port/battle_notes.h"  /* portBattleLogRecover */

#include <stdio.h>
#include <string.h>

extern BattleUnitSetup entryunit_mario; /* battle.c */

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static BattleUnitSetup sLuigiSetup;

/* (which unit is Luigi's is brothers_pc.c's, in the save states) */
static BattleUnit* luigiUnit(BattleWork* wp) {
    int i;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u != NULL && portBrothersLuigiUnit(u)) {
            return u;
        }
    }
    return NULL;
}

/* Btl_UnitSetup, before it: Luigi as the partner leaves the partner out of a battle that doesn't need it (the
 * field's partner kind read as none: the battle enters no partner, as before the first one joins) */
static int unitSetupPre(BOOL* r, BattleWork** wp) {
    FieldBattleInfo* info = *wp != NULL ? (*wp)->fbatInfo : NULL;
    (void)r;
    portBrothersSetPartnerBattle(0);
    if (info == NULL || info->setup == NULL || info->party == 0 || portVersusOn() ||
        !portBrothersPartnerBattle(info->setup->battleFlags)) {
        return 0;
    }
    printf("[brothers] Luigi fights in the partner's place (partner kind %d stays out)\n", (int)info->party);
    fflush(stdout);
    info->party = (BattleUnitType)0;
    portBrothersSetPartnerBattle(1);
    return 0;
}

/* With a partner too, three stand on the left: Mario a step forward, Luigi 36 behind him and the partner 10
 * behind its place (Mario -100 -> -88, Luigi -124, the partner -140 -> -150), so the partner at the back stays
 * inside the stage and clear of the front-left bush (at -160 the bush hid half of it; at -185 the 4:3 curtain did) */
#define BROS_MARIO_STEP 12.0f
#define BROS_LUIGI_GAP 36.0f
#define BROS_PARTY_BACK 10.0f

/* Btl_UnitSetup: Luigi beside Mario, the partner a step further back; as the partner, where it stands */
static void unitSetupPost(BOOL* r, BattleWork* wp) {
    BattleUnit* mario;
    BattleUnit* party;
    BattleUnit* luigi;
    f32 x, y, z, lx, lz;
    int hp, fp;
    const int asPartner = portBrothersLuigiPartner();
    (void)r;
    portBrothersSetLuigiUnit(-1);
    if (!portBrothersOn() || portVersusOn() || (mario = BattleGetMarioPtr(wp)) == NULL) {
        return;
    }
    BtlUnit_GetHomePos(mario, &x, &y, &z);
    party = BattleGetPartyPtr(wp);
    if (party != NULL) {
        x += BROS_MARIO_STEP;
        BtlUnit_SetHomePos(mario, x, y, z);
        BtlUnit_SetPos(mario, x, y, z);
    }
    /* (as the partner, with no partner in the battle: the partner's own place, behind Mario and a little nearer
       the camera, as Btl_UnitSetup puts it) */
    lx = asPartner && party == NULL ? x - 40.0f : party != NULL ? x - BROS_LUIGI_GAP : x - 42.0f;
    lz = asPartner && party == NULL ? z + 10.0f : z - 14.0f;
    sLuigiSetup = entryunit_mario;
    sLuigiSetup.position.x = lx;
    sLuigiSetup.position.y = y;
    sLuigiSetup.position.z = lz;
    luigi = BtlUnit_Entry(&sLuigiSetup);
    if (luigi == NULL) {
        return;
    }
    BtlUnit_SetHomePos(luigi, lx, y, lz);
    BtlUnit_SetPos(luigi, lx, y, lz);
    /* (as the partner: the partners' badges, the P ones, as a partner wears them) */
    BtlUnit_EquipItem(luigi, (asPartner ? EQUIP_PARTNER : EQUIP_MARIO) | EQUIP_RESET, ITEM_NULL);
    BtlUnit_SetParamFromPouch(luigi);
    if (asPartner) {
        /* a partner's HP (HP Plus P counted), and Mario's FP, as a partner spends it */
        luigi->baseMaxHp = luigi->maxHp = (s16)portBrothersPartnerMaxHp();
        luigi->baseMaxFp = mario->baseMaxFp;
        luigi->maxFp = mario->maxFp;
    }
    portBrothersGetStats(&hp, &fp);
    luigi->currentHp = (s16)(hp > 0 ? (hp < luigi->maxHp ? hp : luigi->maxHp) : 1);
    luigi->currentFp = (s16)(asPartner ? mario->currentFp : fp < luigi->maxFp ? fp : luigi->maxFp);
    portBrothersSetLuigiUnit(luigi->unitId);
    if (party != NULL) {
        f32 px, py, pz;
        BtlUnit_GetHomePos(party, &px, &py, &pz);
        BtlUnit_SetHomePos(party, px - BROS_PARTY_BACK, py, pz);
        BtlUnit_SetPos(party, px - BROS_PARTY_BACK, py, pz);
    }
    printf("[brothers] Luigi in the battle (unit %d, HP %d/%d, FP %d/%d)\n", (int)luigi->unitId, luigi->currentHp,
           luigi->maxHp, luigi->currentFp, luigi->maxFp);
    fflush(stdout);
}

/* BattleGetMarioPtr: Luigi's unit while he acts (his menu, his move, its
 * FP, his action commands) */
static int marioPre(BattleUnit** r, BattleWork** wp) {
    BattleUnit* u;
    if (!portBrothersLuigiActs() || (u = luigiUnit(*wp)) == NULL) {
        return 0;
    }
    *r = u;
    return 1;
}

/* BattleSetMarioParamToFieldBattle: Luigi's HP and FP for the next battle
 * (a brother who fell gets up with 1 HP, as one who won it alone keeps
 * Mario on his feet) */
static void paramPost(BattleWork* wp) {
    BattleUnit* luigi = luigiUnit(wp);
    PouchData* pouch = pouchGetPtr();
    if (luigi == NULL) {
        return;
    }
    if (pouch->currentHP <= 0 && luigi->currentHp > 0) {
        pouch->currentHP = 1;
    }
    portBrothersSetStats(luigi->currentHp > 0 ? luigi->currentHp : 1, luigi->currentFp);
    printf("[brothers] after the battle: Luigi HP %d, FP %d\n", luigi->currentHp, luigi->currentFp);
    fflush(stdout);
}

/* Luigi's HUD, with his face */
static void luigiHud(CameraId camId, void* param) {
    if (portSplitScreenShown() && !gp->inBattle) {
        return; /* (split screen: his own bar in his view, player 2's, statuswindow.c portStatusWinDispSplit) */
    }
    {
        /* (online, his player's screen: the game's bar has him on top already, port/hud.h portCoopViewBar) */
        PortHudSplitBar bar;
        if (portCoopViewBar(&bar) && bar.rowFace != NULL) {
            return;
        }
    }
    portLuigiFaceForce(1);
    portStatusWinDispOther(camId, param);
    portLuigiFaceForce(-1);
}

/* statusWinMain: Luigi's HP and FP (the HUD's two first banners, his face
 * on the HP's), under the game's in the field and at the bottom of the screen
 * in battle, sliding in and out with it (draw-only: the font's numbers take no random numbers) */
static void statusWinPost(void) {
    BattleUnit* luigi;
    StatusValue v;
    if (gp == NULL || portVersusOn() || !portBrothersOn()) {
        return;
    }
    memset(&v, 0, sizeof(v));
    if (gp->inBattle) {
        if ((luigi = luigiUnit(_battleWorkPointer)) == NULL) {
            return;
        }
        {
            /* his own turn, once as it begins (tests: the HUD line below says it only when a number changes, and
               a turn that hurts no one changes none) */
            static int sActs;
            const int acts = portBrothersLuigiActs();
            if (acts && !sActs) {
                printf("[brothers] Luigi's turn: he acts (HP %d/%d, FP %d/%d)\n", luigi->currentHp, luigi->maxHp,
                       luigi->currentFp, luigi->maxFp);
                fflush(stdout);
            }
            sActs = acts;
        }
        v.hp = luigi->currentHp;
        v.maxHp = luigi->maxHp;
        v.fp = luigi->currentFp;
        v.maxFp = luigi->maxFp;
        {
            /* each change, in the log (the test pass's brothers_hp_* scenarios): his HUD's, and the game's
               (Mario's own unit's: statuswindow.c's portBrothersHudMario) */
            static int sSaid[4] = {-1, -1, -1, -1};
            BattleUnit* mario = (BattleUnit*)portBrothersHudMario(_battleWorkPointer, luigi);
            const int now[4] = {luigi->currentHp, luigi->currentFp, mario->currentHp, mario->currentFp};
            if (memcmp(now, sSaid, sizeof(now)) != 0) {
                memcpy(sSaid, now, sizeof(now));
                printf("[brothers] battle HUD: Luigi HP %d/%d FP %d/%d, Mario HP %d/%d FP %d/%d (%s acts)\n",
                       luigi->currentHp, luigi->maxHp, luigi->currentFp, luigi->maxFp, mario->currentHp, mario->maxHp,
                       mario->currentFp, mario->maxFp, portBrothersLuigiActs() ? "Luigi" : "not Luigi");
                fflush(stdout);
            }
        }
    } else {
        int hp, fp;
        if (!portBrothersInField()) {
            return;
        }
        portBrothersGetStats(&hp, &fp);
        v.hp = (s16)hp;
        v.maxHp = (s16)(portBrothersLuigiPartner() ? portBrothersPartnerMaxHp() : pouchGetPtr()->maximumHP);
        v.fp = (s16)fp;
        v.maxFp = (s16)pouchGetPtr()->maximumFP;
    }
    /* in the field under the game's rows; in battle at the bottom of the screen (as versus' other side): the
       command ring stands over the acting brother's head, where a third row at the top was (the multiplayer
       walkthrough: Luigi's ring over his own HP) */
    portStatusWinSetOther(&v, gp->inBattle ? -176.0f : 100.0f);
    portStatusWinSetOtherHpFpOnly();
    {
        /* (not under the battle's recap card: it rests over the bottom left, and his bar's "[L] 10/" stuck out
           at its left edge, r55's luigi_partner clip) */
        float rx, ry, rw, rh;
        if (gp->inBattle && portRecapRect(&rx, &ry, &rw, &rh)) {
            return;
        }
    }
    dispEntry(CAMERA_2D, 500.0f, 0, luigiHud, NULL);
}

/* btlseqFirstAct, before its first step: a first strike of Luigi's in the field (his jump, his hammer) is his in the
 * battle (GitHub #127) */
static int firstActPre(BattleWork** wpp) {
    if (*wpp != NULL && BattleGetSeq(*wpp, SEQ_FIRST_ACT) == 0x2000000) {
        portBrothersFirstStrike(*wpp);
    }
    return 0;
}

/* BattleGetFirstAttackUnit: ... his unit the opening's attacker, with the game's jump or hammer script */
static void firstAttackPost(BattleWork* wp, BattleUnit** a, BattleUnit** b) {
    void* l;
    (void)b;
    if (a != NULL && portBrothersFirstStriker(wp, &l)) {
        *a = (BattleUnit*)l;
    }
}

/* BtlUnit_RecoverFp, before it: the partner's FP is Mario's (BattleGetMarioPtr's), and while Luigi acts that names
 * Luigi; an item or a move that gives the partner FP on Luigi's turn gives it to Mario's own (GitHub #127) */
static int recoverFpPre(BattleUnit** unit, s32* value) {
    BattleUnit* u = *unit;
    BattleUnit* m;
    int mario, luigi, max, room;
    if (u == NULL || u->currentKind < TYPE_PARTNER_MIN || u->currentKind >= TYPE_PARTNER_MAX ||
        portCoopPartnersUnitOwn(u) || !portBrothersLuigiActs() || !portBrothersBattleIds(&mario, &luigi) ||
        (m = BattleGetUnitPtr(_battleWorkPointer, mario)) == NULL) {
        return 0;
    }
    max = BtlUnit_GetMaxFp(m);
    room = max - m->currentFp;
    portBattleLogRecover(u, 0, *value < room ? *value : room); /* (as the game's own logs it) */
    m->currentFp = (s16)(m->currentFp + *value > max ? max : m->currentFp + *value);
    return 1;
}

/* battleMain: Luigi as the partner, the brothers' one FP */
static void battleMainPost(void) {
    portBrothersBattleFrame();
}

void portBrothersRegister(void) {
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
    portModHostAddHook(1, kSlot_Btl_UnitSetup, (void*)unitSetupPost);
    portModHostAddHook(1, kSlot_battleMain, (void*)battleMainPost);
    portModHostAddHook(0, kSlot_BattleGetMarioPtr, (void*)marioPre);
    portModHostAddHook(1, kSlot_BattleSetMarioParamToFieldBattle, (void*)paramPost);
    portModHostAddHook(1, kSlot_statusWinMain, (void*)statusWinPost);
    portModHostAddHook(1, kSlot_fbatHitCheck, (void*)portBrothersFbatHitPost);
    portModHostAddHook(0, kSlot_btlseqFirstAct, (void*)firstActPre);
    portModHostAddHook(1, kSlot_BattleGetFirstAttackUnit, (void*)firstAttackPost);
    portModHostAddHook(0, kSlot_BtlUnit_RecoverFp, (void*)recoverFpPre);
}
