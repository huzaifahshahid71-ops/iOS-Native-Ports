/* Try a badge before you buy (port/include/port/badge_try.h): one practice battle right at the badge shop's
 * counter, the badge lent, against a training dummy; everything the battle could touch put back after it. */
#include "port/badge_try.h"
#include "port/battlex.h" /* portItemIsBadge: Paper Cut's own badges on the shelves too */
#include "port/discover.h"
#include "port/dojo.h"
#include "port/labs.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/special_places.h"
#include "port/statesync.h"
#include "port/ui_kit.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/mode_lending.h"
#include "port/mode_leave.h"
#include "port/postgame_extra.h" /* portGameLayout */
#endif
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_event_subset.h"
#include "battle/battle_camera.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "data/item_data.h"
#include "data/mapdata.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */
void portStatusWinSnap(void);                                      /* statuswindow.c (port/hud.h) */

#define DUMMY "pc_badge_try_dummy"
#define DUMMY_HP 99

int portBadgeTryOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("badge_try", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0 && portLabOn("badge_try");
}

/* --- the state ------------------------------------------------------------------------------------------------ */

static int sActive;           /* from the battle's set-up to everything put back */
static int sItem;             /* the badge tried */
static PouchData sFilePouch;  /* Mario as he was */
static s32 sFileGsw0;         /* the save's words and flags as they were */
static u32 sFileGswf[0x100];
static u8 sFileGsw[0x800];
static int sAskedOurs;        /* the last choice asked was the try's three */
static int sTalkMode = -1;    /* the field battle state's mode as the fight began (the shop's talk: 2) */

/* a try lasting when nothing of it is in play any more (the title, a file loaded meanwhile): forgotten, the game's
   own state is what loads next */
static void dropIfStale(void) {
    if (sActive && (gp == NULL || seqGetSeq() == SEQ_TITLE || seqGetSeq() == SEQ_LOAD || seqGetSeq() == SEQ_GAME_OVER)) {
        printf("[badge try] dropped: the game left the battle (%d)\n", (int)seqGetSeq());
        fflush(stdout);
        sActive = 0;
        portDojoSetTry(NULL, NULL);
    }
}

int portBadgeTryLending(void) {
    dropIfStale();
    return sActive ? 1 /* PORT_LEND_POUCH */ : 0;
}

/* --- the dummy: a Goomba of the try's own that never falls (dojo_pc.c fills its HP back) --------------------- */

static BattleUnitDefense sDefence = {{0, 0, 0, 0, 0}};
static BattleUnitDefenseAttr sDefenceAttr = {{0, 0, 0, 0, 0}};
/* (the Goomba's: stop 110 %, fright 110 %, instant KO 150 %) */
static StatusVulnerability sRegist = {100, 110, 100, 100, 100, 100, 100, 100, 100, 100, 100,
                                      100, 100, 100, 100, 110, 100, 100, 100, 100, 100, 150};

static PoseTableEntry sPoses[] = {
    {1, "KUR_N_1"},  {2, "KUR_Y_1"},  {9, "KUR_Y_1"},  {5, "KUR_K_1"},  {4, "KUR_I_1"},
    {3, "KUR_I_1"},  {28, "KUR_S_1"}, {29, "KUR_Q_1"}, {30, "KUR_Q_1"}, {31, "KUR_S_1"},
    {39, "KUR_D_1"}, {50, "KUR_A_1"}, {51, "KUR_A_2"}, {42, "KUR_R_1"}, {41, "KUR_R_2"},
    {40, "KUR_W_1"}, {56, "KUR_I_1"}, {57, "KUR_I_1"}, {BTL_POSE_TALK, "KUR_T_1"}, {BTL_POSE_STAY_DEFAULT, "KUR_S_1"},
};

static BattleDataEntry sData[] = {
    {48, btldefaultevt_Dummy},
    {0, NULL},
};

static BattleUnitKindPart sParts[] = {
    {1, "btl_un_kuriboo", "c_kuribo", {0.0f, 0.0f, 0.0f}, {0.0f, 22.0f, 0.0f}, {0.0f, 30.0f, 0.0f}, 20, 30, 255,
     &sDefence, &sDefenceAttr, PART_ATTR_MAIN | PART_ATTR_GUARD_COVER, 0, sPoses},
};

#define DUMMY_TARGETS                                                                                                  \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | TARGET_CLASS_NO_SELF | \
     TARGET_CLASS_MAIN_PARTS)

/* its bump: one of the party, 1 damage, guardable and Superguardable (a defence badge has something to do) */
static BattleWeapon sBump = {
    .baseAccuracy = 100,
    .superguardsAllowed = 1,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .bingoSlotChance = 1,
    .reserved_1B = 1,
    .hpDamageFn = weaponGetPowerDefault,
    .hpDamageWork = {1, 0, 0, 0, 0, 0, 0, 0},
    .targetClassFlags = DUMMY_TARGETS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_SHATTERS_FREEZE,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_RANDOM,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

static EVT_BEGIN(dummy_damage)
    SET_VALUE(LW(10), -2)
    SET_VALUE(LW(11), 1)
    CALL_CHILD(btldefaultevt_Damage)
    RETURN
EVT_END()

static EVT_BEGIN(dummy_wait)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

/* the bump: LW(3), LW(4) the target */
static EVT_BEGIN(dummy_bump)
    CALL(evt_btl_camera_set_mode, 0, 8)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_WeaponAftereffect, PTR(&sBump))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_PayWeaponCost, BTL_UNIT_SELF, PTR(&sBump))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 60)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    WAIT_MS(150)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(8.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sBump), 256, LW(5))
    SWITCH(LW(5))
        CASE_EQUAL(3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
            GOTO(90)
        CASE_EQUAL(6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
            GOTO(90)
        CASE_EQUAL(2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
            GOTO(90)
        CASE_EQUAL(1)
            GOTO(91)
        CASE_DEFAULT
            GOTO(90)
    END_SWITCH
    LABEL(91)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_KURI_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_ResultACDefence, LW(3), PTR(&sBump))
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sBump), 256, LW(5))
    LABEL(90)
    WAIT_MS(300)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 0)
    RETURN
EVT_END()

static EVT_BEGIN(dummy_attack)
    CALL(btlevtcmd_check_battleflag, LW(0), 2)
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(btlevtcmd_GetFirstAttackTarget, LW(3), LW(4))
    ELSE
        CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), PTR(&sBump))
        CALL(btlevtcmd_ChoiceSamplingEnemy, PTR(&sBump), LW(3), LW(4))
    END_IF
    IF_INT_EQUAL(LW(3), -1)
        CALL(btlevtcmd_CheckToken, BTL_UNIT_SELF, TOKEN_FLAG_CONFUSED_ACTION, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            CALL_CHILD(subsetevt_confuse_flustered)
            RETURN
        END_IF
        GOTO(99)
    END_IF
    CALL_CHILD(dummy_bump)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static EVT_BEGIN(dummy_init)
    CALL(btlevtcmd_SetEventWait, BTL_UNIT_SELF, PTR(dummy_wait))
    CALL(btlevtcmd_SetEventAttack, BTL_UNIT_SELF, PTR(dummy_attack))
    CALL(btlevtcmd_SetEventDamage, BTL_UNIT_SELF, PTR(dummy_damage))
    CALL(btlevtcmd_SetEventConfusion, BTL_UNIT_SELF, PTR(dummy_attack))
    CALL(btlevtcmd_SetRunSound, BTL_UNIT_SELF, STRING("SFX_ENM_KURI_MOVE1"), STRING("SFX_ENM_KURI_MOVE2"), 0, 6, 6)
    CALL(btlevtcmd_SetWalkSound, BTL_UNIT_SELF, STRING("SFX_ENM_KURI_MOVE1"), STRING("SFX_ENM_KURI_MOVE2"), 0, 6, 6)
    CALL(btlevtcmd_SetJumpSound, BTL_UNIT_SELF, STRING("SFX_ENM_KURI_JUMP1"), STRING("SFX_ENM_KURI_LANDING1"))
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* (a Goomba to the Tattle and the Journal; no Star Points, coins or items: level 0, nothing to drop) */
static BattleUnitKind sKind = {
    .unitType = UNIT_GOOMBA,
    .name = "btl_un_kuriboo",
    .maxHp = DUMMY_HP,
    .dangerHP = 1,
    .perilHP = 1,
    .level = 0,
    .bonusExp = 0,
    .bonusCoin = 0,
    .bonusCoinRate = 0,
    .baseCoin = 0,
    .runRate = 100,
    .pbSoftCap = 9999,
    .width = 23,
    .height = 25,
    .hitOffset = {5, 25},
    .centerOffset = {0.0f, 12.0f, 0.0f},
    .heldItemBaseOffset = {12.0f, 0.0f, -10.0f},
    .bintaHitOffset = {11.5f, 0.0f, 0.0f},
    .kissHitOffset = {11.5f, 18.0f, 0.0f},
    .cutBaseOffset = {0.0f, 12.0f, 0.0f},
    .cutWidth = 23.0f,
    .cutHeight = 25.0f,
    .swallowAttributes = 2,
    .hammerKnockbackChance = 100,
    .itemStealParam = 20,
    .damageSfxName = "SFX_ENM_KURI_DAMAGED1",
    .fireDamageSfxName = "SFX_BTL_DAMAGE_FIRE1",
    .iceDamageSfxName = "SFX_BTL_DAMAGE_ICE1",
    .explosionDamageSfxName = "SFX_BTL_DAMAGE_BIRIBIRI1",
    .attributeFlags = UNIT_ATTR_REQUIRED_FOR_CLEAR,
    .statusVulnerability = &sRegist,
    .numParts = 1,
    .parts = sParts,
    .initEventCode = dummy_init,
    .dataTable = sData,
};

/* --- the texts ----------------------------------------------------------------------------------------------- */

/* the clerk's line about the try, for the game's message window, ending with <k> */
static const char* goLine(void) {
    static char sLine[640];
    const char* name = msgSearch(itemDataTable[sItem].name);
    const char* text;
    char filled[512];
    snprintf(filled, sizeof(filled),
             portUiGameText("Go ahead, try the %s on! One practice fight against a dummy, and BP doesn't count. "
                            "Run away when you're done, and it comes back off."),
             name != NULL ? name : "");
    text = filled;
#ifdef TTYD_BACKEND_AURORA
    if (PORT_GAME_ID[3] != 'J') {
        text = portGameLayout(filled, 30, 3);
    }
#endif
    snprintf(sLine, sizeof(sLine), "%s<k>", text);
    return sLine;
}

/* --- the shop's calls ---------------------------------------------------------------------------------------- */

static int isBadge(int item) {
    return (item >= BADGE_MIN && item < BADGE_MAX) || portItemIsBadge(item);
}

/* a try of item can be offered now */
static int offered(int item) {
    PouchData* pouch = pouchGetPtr();
    int i, room = 0;
    if (!portBadgeTryOn() || gp == NULL || pouch == NULL || !isBadge(item)) {
        return 0;
    }
    if (portStateSyncOn() || portReplayActive() || portSpecialLending() || sActive) {
        return 0; /* (online, a replay, a special place's visit: a fight of its own there would break it) */
    }
#ifdef TTYD_BACKEND_AURORA
    if (portModeLending() != 0 || portModeLeaveName() != NULL) {
        return 0; /* (a mode's run or loadout: the try's put-back would undo the mode's own) */
    }
#endif
    for (i = 0; i < MAX_BADGES; i++) {
        room += pouch->badges[i] == 0 && pouch->equippedBadges[i] == 0; /* (a free slot of both lists: the lent one's) */
    }
    return room > 0;
}

int portEvtBadgeTryAsk(struct EventEntry* event, int isFirstCall) {
    static char sAskSelect[256];
    EvtWord* args = event->args;
    const int item = (int)evtGetValue(event, args[0]);
    size_t n;
    (void)isFirstCall;
    sAskedOurs = offered(item);
    if (!sAskedOurs) {
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    /* "<select default cancel width height>" and a row a line; B is No, as on the shop's own */
    n = 0;
    {
        const char* const items[] = {"<select 0 2 260 999>\n%s", "\n%s", "\n%s"};
        const char* const strs[] = {portUiGameText("Yes"), portUiGameText("Try it first"), portUiGameText("No")};
        int i;
        for (i = 0; i < 3 && n < sizeof(sAskSelect); i++) {
            const int w = snprintf(sAskSelect + n, sizeof(sAskSelect) - n, items[i], strs[i]);
            if (w > 0) {
                n = (size_t)w >= sizeof(sAskSelect) - n ? sizeof(sAskSelect) - 1 : n + (size_t)w;
            }
        }
    }
    evtSetValue(event, args[1], (EvtWord)sAskSelect);
    return EVT_RETURN_DONE;
}

int portEvtBadgeTryPick(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int choice = (int)evtGetValue(event, args[0]);
    int shop = choice;
    (void)isFirstCall;
    if (sAskedOurs) {
        shop = choice == 0 ? 0 : choice == 1 ? 2 : 1;
    }
    if (shop == 2) {
        printf("[badge try] Try it first chosen\n");
        fflush(stdout);
    }
    evtSetValue(event, args[0], shop);
    return EVT_RETURN_DONE;
}

/* in: the badge; out: the clerk's line (MSG_PRINT_DIRECT) */
static USER_FUNC(evt_badge_try_begin) {
    EvtWord* args = event->args;
    (void)isFirstCall;
    sItem = (int)evtGetValue(event, args[0]);
    if (!isBadge(sItem)) {
        sItem = BADGE_MIN;
    }
    evtSetValue(event, args[1], (EvtWord)goLine());
    return EVT_RETURN_DONE;
}

/* a stage of the area Mario is in (its battle table's first entry with one): the try is fought where he stands */
static const NpcSetupBattleInfo* areaStage(void) {
    AreaData* ad = gp != NULL ? areaDataPtr(gp->currentAreaName) : NULL;
    const NpcSetupBattleInfo* tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    int i;
    for (i = 0; tbl != NULL && i < 256 && tbl[i].name != NULL; i++) {
        if (tbl[i].select != NULL && tbl[i].select[0].stageData != NULL) {
            return &tbl[i];
        }
    }
    return NULL;
}

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;
static BattleUnitSetup sUnit;
static PointDropData sNoDrops[1];

/* the try's check line: what a player keeps, then a hash of the whole pouch and one of the save's words and
   flags ("[badge try] before: ..." and "after: ...", the same text when everything was put back) */
static unsigned hashBytes(unsigned h, const void* data, size_t size) {
    const unsigned char* b = (const unsigned char*)data;
    size_t i;
    for (i = 0; i < size; i++) {
        h = (h ^ b[i]) * 16777619u;
    }
    return h;
}

static void logState(const char* when) {
    const PouchData* pouch = pouchGetPtr();
    unsigned save = 2166136261u;
    int owned = 0, worn = 0, i;
    if (pouch == NULL || gp == NULL) {
        return;
    }
    for (i = 0; i < MAX_BADGES; i++) {
        owned += pouch->badges[i] != 0;
        worn += pouch->equippedBadges[i] != 0;
    }
    save = hashBytes(save, &gp->gsw0, sizeof(gp->gsw0));
    save = hashBytes(save, gp->gswf, sizeof(gp->gswf));
    save = hashBytes(save, gp->gsw, sizeof(gp->gsw));
    printf("[badge try] %s: coins %d, star pieces %d, shines %d, HP %d/%d, FP %d/%d, SP %d, star points %d, level %d, "
           "badges %d (%d on), BP %d, pouch %08x, flags %08x\n",
           when, pouch->coins, pouch->starPieceCount, pouch->shineSpriteCount, pouch->currentHP, pouch->maximumHP,
           pouch->currentFP, pouch->maximumFP, pouch->currentSP, pouch->starPoints, pouch->level, owned, worn,
           pouch->availableBP, hashBytes(2166136261u, pouch, sizeof(*pouch)), save);
    fflush(stdout);
}

/* in: the stand-in's name; out: 1 when the battle is set up (Mario lent the badge), 0 when it can't be here */
static USER_FUNC(evt_badge_try_battle) {
    EvtWord* args = event->args;
    NpcEntry* npc = npcNameToPtr_NoAssert((const char*)evtGetValue(event, args[0]));
    const NpcSetupBattleInfo* at = areaStage();
    PouchData* pouch = pouchGetPtr();
    char hint[320];
    int i;
    (void)isFirstCall;
    if (npc == NULL || at == NULL || pouch == NULL || sActive) {
        printf("[badge try] can't be fought here (%s)\n", npc == NULL ? "no stand-in" : at == NULL ? "no stage" : "busy");
        fflush(stdout);
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    /* everything the battle could change, as it is */
    logState("before");
    sFilePouch = *pouch;
    sFileGsw0 = gp->gsw0;
    memcpy(sFileGswf, gp->gswf, sizeof(sFileGswf));
    memcpy(sFileGsw, gp->gsw, sizeof(sFileGsw));
    /* the badge lent: worn on top of Mario's own. equippedBadges pairs with the badge list slot for slot
       (pouchEquipBadgeIndex), so it goes in a free slot of both, never an owned badge's; its BP lent with it (max BP
       raised by its cost, Mario's own BP left as it was). The whole pouch is put back at the try's end. */
    for (i = 0; i < MAX_BADGES && (pouch->badges[i] != 0 || pouch->equippedBadges[i] != 0); i++) {
    }
    if (i >= MAX_BADGES) {
        printf("[badge try] can't be fought here (no free badge slot)\n");
        fflush(stdout);
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    sActive = 1;
    pouch->badges[i] = (s16)sItem;
    pouch->equippedBadges[i] = (s16)sItem;
    pouch->maximumBP = (s16)(pouch->maximumBP + itemDataTable[sItem].bp_cost);
    pouchReviseMarioParam();

    memset(&sUnit, 0, sizeof(sUnit));
    sUnit.unitKindParams = &sKind;
    sUnit.alliance = 1;
    sUnit.attackPhase = BATTLE_PHASE_ENEMY;
    sUnit.position.x = 90.0f;
    memset(&sGroup, 0, sizeof(sGroup));
    sGroup.numEnemies = 1;
    sGroup.enemyData = &sUnit;
    sGroup.noItemWeight = 1;
    sGroup.hpDropTable = sNoDrops;
    sGroup.fpDropTable = sNoDrops;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sGroup;
    sSelect[0].stageData = at->select[0].stageData;
    sInfo = *at; /* (its stage's audience rolls and music) */
    sInfo.name = "pc_badge_try";
    sInfo.mapName = NULL;
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.select = sSelect;
    sInfo.battleFlags =
        NPC_BATTLE_LOSS_OK | NPC_BATTLE_NO_COINS | NPC_BATTLE_NO_HEARTS | NPC_BATTLE_NO_FLOWERS | NPC_BATTLE_NO_ITEM;
    if (sInfo.bgmName == NULL) {
        sInfo.bgmName = "BGM_ZAKO_BATTLE1";
    }
    npcSetupBattleInfo(npc, &sInfo);

    snprintf(hint, sizeof(hint), portUiGameText("Trying the %s. Run Away to end the try."),
             msgSearch(itemDataTable[sItem].name));
    portDojoSetTry(&sKind, hint);
    sTalkMode = gp->fbatData != NULL ? gp->fbatData->mode : -1;
    printf("[badge try] fight: badge %d (%s) on, in %s on %s's stage\n", sItem, itemDataTable[sItem].name,
           gp->currentMapName, at->name != NULL ? at->name : "?");
    fflush(stdout);
    portDiscoverUsed("badge_try");
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

/* in: the battle's result (1 the dummy fell after all, 3 lost, 4 ran away; -1 none fought) */
static USER_FUNC(evt_badge_try_end) {
    const int result = (int)evtGetValue(event, event->args[0]);
    PouchData* pouch = pouchGetPtr();
    (void)isFirstCall;
    portDojoSetTry(NULL, NULL);
    if (sActive && pouch != NULL && gp != NULL) {
        logState("in the try");
        *pouch = sFilePouch;
        gp->gsw0 = sFileGsw0;
        memcpy(gp->gswf, sFileGswf, sizeof(sFileGswf));
        memcpy(gp->gsw, sFileGsw, sizeof(sFileGsw));
        portStatusWinSnap(); /* (the pouch shown as it is, never counted back up from the fight's and blinked) */
        printf("[badge try] ended (result %d): badge %d off, Mario as he was\n", result, sItem);
        fflush(stdout);
        logState("after");
        /* the shop's talk goes on (its own end gives Mario his keys back, as after Gus's fight in gor_02) */
        printf("[badge try] back at the counter: field mode %d (at the fight %d), keys off %d\n",
               gp->fbatData != NULL ? (int)gp->fbatData->mode : -1, sTalkMode, (int)marioKeyOffChk());
        fflush(stdout);
    }
    sActive = 0;
    return EVT_RETURN_DONE;
}

EVT_BEGIN(portBadgeTryEvt)
    CALL(evt_badge_try_begin, LW(0), LW(0))
    CALL(evt_msg_print_add, 1, LW(0))
    /* (the window closed before the fight: left open it outlived the talk, the menu layer on and Mario keyed off
       after the shop's farewell) */
    CALL(evt_msg_continue)
    CALL(evt_npc_entry, STRING(DUMMY), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING(DUMMY), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING(DUMMY), 0, -1000, 0)
    CALL(evt_badge_try_battle, STRING(DUMMY), LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_npc_battle_start, STRING(DUMMY))
        CALL(evt_npc_wait_battle_end)
        CALL(evt_npc_get_battle_result, LW(0))
    ELSE
        SET_VALUE(LW(0), -1)
    END_IF
    CALL(evt_badge_try_end, LW(0))
    CALL(evt_npc_delete, STRING(DUMMY))
    RETURN
EVT_END()
