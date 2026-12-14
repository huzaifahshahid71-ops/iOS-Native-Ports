/* The Star Spirits' powers as Specials: port/include/port/pm64_spirits.h.
 *
 * Seven Special moves of Paper Cut's own, one per Star Spirit, each learned with a Crystal Star. Their weapons are
 * built at first use from the game's own (the Crystal Star moves' and the battle items' tables, so every field the
 * battle reads is a real one), and one script runs them all: the Specials' opening (sac_common.c's camera and
 * stardust, Mario stepping up to the crowd's cheer), then the effect of the TTYD item nearest the Spirit's power.
 * The Spirit itself flies in on its own animated sprite from the ROM, hovers by Mario, casts, puts on its power's
 * show and leaves (port/pm64_spirits.h PortSpiritShow: this script's spirit_show calls; pm64_spirit_show_aurora.c
 * draws it).
 *
 *   Eldstar   Refresh     1 SP  Mario and his partner +5 HP, Mario +5 FP, their bad statuses end
 *   Mamar     Lullaby     2 SP  every enemy may fall asleep for 3 turns (Sleepy Sheep's flock)
 *   Skolar    Star Storm  3 SP  6 damage to every enemy, through Defense (Shooting Star's stars)
 *   Muskular  Chill Out   2 SP  every enemy's Attack -2 for 3 turns (Ice Storm's wind)
 *   Misstar   Smooch      3 SP  Mario or his partner +20 HP
 *   Klevar    Time Out    2 SP  every enemy may stop for 2 turns (Stopwatch's clock)
 *   Kalmar    Up & Away   3 SP  each enemy may be sent away at once (an instant KO; bosses resist)
 *
 * Balance (ballot 2's risk): each costs about what the Crystal Star move nearest it does, or more, and does less
 * than that move at its best: no action command, so a sure but modest result. Refresh (1) beside Sweet Treat (1);
 * Time Out (2: two turns, 80%) beside Clock Out (2: up to three with a good command); Star Storm (3: a sure 6)
 * beside Earth Tremor (2) and Supernova (6); Up & Away (3: half the chance, bosses resist) beside Showstopper
 * (2); Smooch (3: one ally) below Sweet Feast (5: both, more). */
#include "port/pm64_spirits.h"
#include "port/pm64_sfx.h" /* the Star Beam's hum */
#include "port/brothers.h" /* Refresh heals both brothers */
#include "port/discover.h"
#include "port/pm64.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/versus.h"

#include "battle/battle.h"
#include "battle/battle_mario.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "battle/sac/sac_common.h"
#include "driver/msgdrv.h"
#include "evt/evt_audience.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_msg.h"
#include "evt/evt_snd.h"
#include "icon_ids.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "version.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/tr.h"
#endif

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the game's weapons the moves are made from (battle_mario.c, battle_item_data.c) */
extern BattleWeapon marioWeapon_Genki0, marioWeapon_Suki;
/* and the item scripts' effects (battle_item_data.c: weapon LW(12), they end with the user home and waiting) */
extern EvtWord ItemEvent_Kirakira_Otoshi_Core[];
extern EvtWord ItemEvent_Stop_Watch_Core[];
extern EvtWord ItemEvent_Support_Sub_Effect[];
extern EvtWord _return_home_event[];

enum { REFRESH, LULLABY, STAR_STORM, CHILL_OUT, SMOOCH, TIME_OUT, UP_AND_AWAY };

static const struct {
    const char* spirit;
    const char* move;
    const char* desc; /* the battle list's help line (English, a portTr key) */
    int sp;
} kSpirits[PM64_SPIRITS] = {
    /* (two lines of the help box each, as the game's own Specials' and the Bros. Attacks') */
    {"Eldstar", "Refresh", "Eldstar: 5 HP and 5 FP for\nboth, and bad statuses end.", 1},
    {"Mamar", "Lullaby", "Mamar's lullaby may put all\nenemies to sleep for 3 turns.", 2},
    {"Skolar", "Star Storm", "Skolar's stars: 6 damage to\nevery enemy, past Defense.", 3},
    {"Muskular", "Chill Out", "Muskular's cold wind: every\nenemy's Attack -2, 3 turns.", 2},
    {"Misstar", "Smooch", "Misstar's kiss: 20 HP for\nMario or his partner.", 3},
    {"Klevar", "Time Out", "Klevar may stop every enemy\nfor 2 turns.", 2},
    {"Kalmar", "Up & Away", "Kalmar may send each enemy\naway at once. Bosses resist it.", 3},
};

const char* portPm64SpiritEnglish(int k) {
    return k >= 0 && k < PM64_SPIRITS ? kSpirits[k].spirit : "";
}

const char* portPm64SpiritMoveEnglish(int k) {
    return k >= 0 && k < PM64_SPIRITS ? kSpirits[k].move : "";
}

/* --- who has them --- */

static int* sSetting PORT_HOST_DATA;

int portPm64SpiritsOn(void) {
    if (sSetting == NULL) {
        sSetting = portSettingsDeclare("pm64_spirit_moves", 1, 0, 1);
    }
    return sSetting != NULL && *sSetting && gp != NULL && portPm64Linked() != PM64_NONE && !portStateSyncOn() && !portVersusOn();
}

int portPm64SpiritLearned(int k) {
    const PouchData* pouch;
    if (k < 0 || k >= PM64_SPIRITS || !portPm64SpiritsOn() || (pouch = pouchGetPtr()) == NULL) {
        return 0;
    }
    /* (Star Power bit k + 1: the Diamond Star's Earth Tremor .. the Crystal Star's Supernova; bit 0 is the
       Magical Map's Sweet Treat, before any Spirit) */
    return (pouch->starPowersObtained & (1u << (k + 1))) != 0;
}

int portPm64SpiritsLearned(void) {
    int k, n = 0;
    for (k = 0; k < PM64_SPIRITS; k++) {
        n += portPm64SpiritLearned(k);
    }
    return n;
}

/* --- the weapons --- */

static BattleWeapon sWeapon[PM64_SPIRITS]; /* the move (the list's row, the script's LW(12)) */
static int sBuilt;
static EvtWord* spiritEvent(void); /* (the script, below) */

static void clearStatuses(BattleWeapon* w) {
    memset(&w->sleepChance, 0, (size_t)((u8*)&w->pad_AE - (u8*)&w->sleepChance));
}

#define OWN_SIDE_ALL                                                                                                   \
    (TARGET_CLASS_NO_ENEMY | TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_MAIN_PARTS |  \
     TARGET_CLASS_MULTIPLE)
#define OWN_SIDE_ONE                                                                                                   \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OPPOSING_ALLIANCE |                \
     TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)

static void build(void) {
    int k;
    if (sBuilt) {
        return;
    }
    sBuilt = 1;
    for (k = 0; k < PM64_SPIRITS; k++) {
        static char sTags[PM64_SPIRITS][2][32];
        BattleWeapon* w = &sWeapon[k];
        const int ownSide = k == REFRESH || k == SMOOCH;
        *w = ownSide ? marioWeapon_Genki0 : marioWeapon_Suki;
        snprintf(sTags[k][0], sizeof(sTags[k][0]), "pc_spirit_name_%d", k);
        snprintf(sTags[k][1], sizeof(sTags[k][1]), "pc_spirit_desc_%d", k);
        w->name = sTags[k][0];
        w->description = sTags[k][1];
        w->icon = (u16)(PORT_ICON_PM64_SPIRIT_BASE + k);
        w->itemId = 0;
        w->baseFpCost = 0;
        w->baseSpCost = (u8)kSpirits[k].sp;
        w->acHelpMsg = NULL;
        w->hpDamageFn = NULL;
        memset(w->hpDamageWork, 0, sizeof(w->hpDamageWork));
        w->attackEvtScript = spiritEvent();
        clearStatuses(w);
        w->targetWeightFlags = TARGET_WEIGHT_RANDOM;
        switch (k) {
            case REFRESH:
                w->targetClassFlags = OWN_SIDE_ALL;
                break;
            case SMOOCH:
                w->targetClassFlags = OWN_SIDE_ONE;
                break;
            case LULLABY:
                w->special = SPECIAL_UNGUARDABLE;
                w->sleepChance = 100;
                w->sleepTime = 3;
                break;
            case STAR_STORM:
                w->special = SPECIAL_ALWAYS_HITS | SPECIAL_PIERCES_DEFENSE | SPECIAL_UNGUARDABLE;
                w->hpDamageFn = weaponGetPowerDefault;
                w->hpDamageWork[0] = 6;
                break;
            case CHILL_OUT:
                w->special = SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE;
                w->atkChangeChance = 100;
                w->atkChangeTime = 3;
                w->atkChangeStrength = -2;
                break;
            case TIME_OUT:
                w->special = SPECIAL_UNGUARDABLE;
                w->stopChance = 80;
                w->stopTime = 2;
                break;
            default: /* UP_AND_AWAY */
                w->special = SPECIAL_UNGUARDABLE;
                w->ohkoChance = 50;
                break;
        }
    }
}

int portPm64SpiritOf(const void* weapon) {
    int k;
    for (k = 0; k < PM64_SPIRITS && weapon != NULL; k++) {
        if (weapon == (const void*)&sWeapon[k]) {
            return k;
        }
    }
    return -1;
}

void* portPm64SpiritWeapon(int k) {
    if (k < 0 || k >= PM64_SPIRITS) {
        return NULL;
    }
    build();
    return &sWeapon[k];
}

/* --- the Special list (battle_seq_command.c) --- */

#define WEAPON_SLOTS ((int)(sizeof(((BattleCommand*)0)->weapon) / sizeof(((BattleCommand*)0)->weapon[0])))

/* Spirit k's row, right after the Crystal Star move it comes with (Star Power bit k + 1): the list's own loop calls this
   with each Star Power bit j it has just listed, so the Spirits' moves sit interleaved (Earth Tremor, Refresh, Clock
   Out, Lullaby ...) and only the ones learned appear */
static void addRow(BattleCommand* cmd, int* num, BattleWeapon* w) {
    BattleCommandWeapon* e = &cmd->weapon[*num];
    e->weapon = w;
    e->enabled = 0;
    e->disableReason = 0;
    e->index = -1;
    e->itemId = 0;
    e->icon = w->icon;
    e->name = msgSearch(w->name);
    (*num)++;
}

static BattleWeapon* beamListed(void); /* (the Star Beam, or this battle's Peach Beam: below) */

void portPm64SpiritsAddAfter(BattleCommand* cmd, int type, int* num, int j) {
    BattleWork* wp = _battleWorkPointer;
    const BattleUnit* unit;
    const int k = j - 1;
    if (cmd == NULL || num == NULL || wp == NULL || type != 4 || k < 0 || k >= PM64_SPIRITS ||
        (unit = BattleGetUnitPtr(wp, wp->activeUnitId)) == NULL || unit->currentKind != UNIT_MARIO) {
        return;
    }
    if (*num < WEAPON_SLOTS && portPm64SpiritLearned(k)) {
        build();
        addRow(cmd, num, &sWeapon[k]);
    }
    /* the Star Beam last, after the Crystal Star's Supernova (and Kalmar's Up & Away): the seven Spirits' power
       together */
    if (k == PM64_SPIRITS - 1 && *num < WEAPON_SLOTS && portPm64StarBeamLearned()) {
        addRow(cmd, num, beamListed());
    }
}

/* The finished list: logs its order once per change and checks that every Spirit row follows its Crystal Star's move */
void portPm64SpiritsListDone(BattleCommand* cmd, int type, int num) {
    static char sLast[512];
    char line[512];
    int i, n = 0, ok = 1, len = 0;
    if (cmd == NULL || type != 4) {
        return;
    }
    line[0] = 0;
    for (i = 0; i < num && i < WEAPON_SLOTS; i++) {
        const int k = portPm64SpiritOf(cmd->weapon[i].weapon);
        const char* name = cmd->weapon[i].name != NULL ? cmd->weapon[i].name : "?";
        if (k >= 0) {
            n++;
            /* (the row before is Crystal Star k + 1's move, whose weapon is superActionTable[k + 1]) */
            if (i == 0 || cmd->weapon[i - 1].weapon != superActionTable[k + 1]) {
                ok = 0;
            }
        }
        len += snprintf(line + len, sizeof(line) - len, "%s%s", i ? ", " : "", name);
        if (len >= (int)sizeof(line)) {
            len = (int)sizeof(line) - 1;
        }
    }
    if (n == 0 || strcmp(line, sLast) == 0) {
        return;
    }
    strcpy(sLast, line);
    printf("[spirits] the Special list order: %s\n", line);
    printf("[spirits] the Special list is %s (%d Star Spirit move%s)\n", ok ? "interleaved" : "NOT interleaved", n,
           n == 1 ? "" : "s");
    fflush(stdout);
}

/* --- the messages --- */

static const char* tr(const char* english) {
#ifdef TTYD_BACKEND_AURORA
    return portTrGame(english);
#else
    return english; /* the headless build has no translations */
#endif
}

static const char* beamMsg(const char* tag); /* (the Star Beam's: below) */

const char* portPm64SpiritsMsg(const char* tag) {
    int k;
    if (tag != NULL && strncmp(tag, "pc_starbeam_", 12) == 0) {
        return beamMsg(tag);
    }
    if (tag == NULL || strncmp(tag, "pc_spirit_", 10) != 0) {
        return NULL;
    }
    if (sscanf(tag, "pc_spirit_name_%d", &k) == 1 && k >= 0 && k < PM64_SPIRITS) {
        /* (the translations' key names the Spirit's power, "Star Spirit power: Refresh": the bare word is another
           text's already, the notes' Refresh button; untranslated, the bare English name) */
        static char sKey[48];
        const char* t;
        snprintf(sKey, sizeof(sKey), "Star Spirit power: %s", kSpirits[k].move);
        t = tr(sKey);
        return t == NULL || strcmp(t, sKey) == 0 ? kSpirits[k].move : t;
    }
    if (sscanf(tag, "pc_spirit_desc_%d", &k) == 1 && k >= 0 && k < PM64_SPIRITS) {
        return tr(kSpirits[k].desc);
    }
    return NULL;
}

/* --- the script --- */

/* the Spirit (0..6) of weapon args[0] into args[1]; and the line the tests read */
static USER_FUNC(spirit_which) {
    const int k = portPm64SpiritOf((const void*)evtGetValue(event, event->args[0]));
    (void)isFirstCall;
    evtSetValue(event, event->args[1], k);
    if (k >= 0) {
        printf("[spirits] %s's %s (%d SP)\n", kSpirits[k].spirit, kSpirits[k].move, kSpirits[k].sp);
        fflush(stdout);
        portDiscoverUsed("pm64_spirit_moves"); /* (it leaves Things to try) */
    }
    return EVT_RETURN_DONE;
}

/* Refresh's cure: unit args[0]'s bad statuses end (the good ones, Charge and the rest, stay). (Not Tasty Tonic's
   CheckDamage on Mario himself: that ended the attack's script before the Spirit could leave.) */
static USER_FUNC(spirit_cure) {
    static const StatusEffectType kBad[] = {STATUS_SLEEP,  STATUS_STOP,        STATUS_DIZZY,          STATUS_POISON,
                                            STATUS_CONFUSE, STATUS_BURN,       STATUS_FREEZE,         STATUS_TINY,
                                            STATUS_ATTACK_DOWN, STATUS_DEFENSE_DOWN, STATUS_SLOW, STATUS_ALLERGIC};
    const int id = BattleTransID(event, (s32)evtGetValue(event, event->args[0]));
    BattleUnit* unit = _battleWorkPointer != NULL && id >= 0 ? BattleGetUnitPtr(_battleWorkPointer, id) : NULL;
    size_t i;
    (void)isFirstCall;
    for (i = 0; unit != NULL && i < sizeof(kBad) / sizeof(kBad[0]); i++) {
        BtlUnit_SetStatus(unit, kBad[i], 0, 0);
    }
    return EVT_RETURN_DONE;
}

/* --- the show (port/pm64_spirits.h PortSpiritShow; drawn by pm64_spirit_show_aurora.c) --- */

static PortSpiritShow sShow = {-1};

const PortSpiritShow* portPm64SpiritShowState(void) {
    return &sShow;
}

/* the show's phase args[0] (PM64_SHOW_*), its power on unit args[2] (-1: every one); the arrival names the Spirit
   (args[1]) and takes Mario's home, which the Spirit hovers by */
static USER_FUNC(spirit_show) {
    const int phase = (int)evtGetValue(event, event->args[0]);
    const int k = (int)evtGetValue(event, event->args[1]);
    const int unit = (int)evtGetValue(event, event->args[2]);
    BattleWork* wp = _battleWorkPointer;
    (void)isFirstCall;
    if (phase == PM64_SHOW_ARRIVE) {
        const BattleUnit* mario = wp != NULL ? BattleGetUnitPtr(wp, BattleTransID(event, BTL_UNIT_SELF)) : NULL;
        sShow.serial++;
        sShow.target = -1;
        if (mario != NULL) {
            sShow.home[0] = mario->homePosition.x;
            sShow.home[1] = mario->homePosition.y;
            sShow.home[2] = mario->homePosition.z;
        }
    }
    if (phase == PM64_SHOW_POWER) {
        sShow.target = unit >= 0 ? BattleTransID(event, unit) : -1;
        sShow.powerStart = gp->retraceCount;
    }
    if (phase == PM64_SHOW_ARRIVE || phase == PM64_SHOW_NONE) {
        sShow.spirit = phase == PM64_SHOW_NONE ? -1 : k; /* (the rest keep it: the item scripts may use LW(13)) */
    }
    sShow.phase = phase;
    sShow.start = gp->retraceCount;
    return EVT_RETURN_DONE;
}

/* the hearts (args[1] 0) or flowers (1) of args[2] HP or FP over unit args[0]'s body, as the items' heal shows them */
static EVT_BEGIN(spirit_heal_fx)
    CALL(btlevtcmd_GetBodyId, LW(10), LW(11))
    CALL(btlevtcmd_GetPartsPos, LW(10), LW(11), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetStatusMg, LW(10), LW(3))
    CALL(btlevtcmd_GetHeight, LW(10), LW(4))
    MULTIPLY_FLOAT(LW(3), LW(4))
    ADD(LW(1), LW(3))
    CALL(evt_eff, 0, STRING("recovery"), LW(6), LW(0), LW(1), LW(2), LW(5), 0, 0, 0, 0, 0, 0, 0)
    RETURN
EVT_END()

/* Eldstar's Refresh: hearts over Mario and the partner (5 HP each), then flowers over Mario (5 FP), then the bad
   statuses end with the cleansing sound. Brothers mode: the other brother (LW(8); his FP his own: LW(9)) as the
   caster (port/brothers.h) */
static EVT_BEGIN(spirit_refresh)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_GetUnitId, BTL_UNIT_PARTNER, LW(14))
    IF_INT_NOT_EQUAL(LW(14), -1)
        CALL(btlevtcmd_CheckStatus, LW(14), STATUS_INSTANT_KILL, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            SET_VALUE(LW(14), -1)
        END_IF
    END_IF
    CALL(portEvtBrothersOther, BTL_UNIT_SELF, LW(8), LW(9))
    CALL(spirit_show, PM64_SHOW_POWER, -1, -1)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_REFRESH|SFX_REST_CONDITION1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    SET_VALUE(LW(5), 5)
    SET_VALUE(LW(6), 0)
    SET_VALUE(LW(10), BTL_UNIT_SELF)
    CALL_CHILD(spirit_heal_fx)
    IF_INT_NOT_EQUAL(LW(14), -1)
        SET_VALUE(LW(10), LW(14))
        CALL_CHILD(spirit_heal_fx)
    END_IF
    IF_INT_NOT_EQUAL(LW(8), -1)
        SET_VALUE(LW(10), LW(8))
        CALL_CHILD(spirit_heal_fx)
    END_IF
    WAIT_FRAMES(110)
    CALL(btlevtcmd_GetBodyId, BTL_UNIT_SELF, LW(11))
    CALL(btlevtcmd_RecoverHp, BTL_UNIT_SELF, LW(11), 5)
    IF_INT_NOT_EQUAL(LW(14), -1)
        CALL(btlevtcmd_GetBodyId, LW(14), LW(15))
        CALL(btlevtcmd_RecoverHp, LW(14), LW(15), 5)
    END_IF
    IF_INT_NOT_EQUAL(LW(8), -1)
        CALL(btlevtcmd_GetBodyId, LW(8), LW(15))
        CALL(btlevtcmd_RecoverHp, LW(8), LW(15), 5)
    END_IF
    WAIT_FRAMES(30)
    SET_VALUE(LW(6), 1)
    SET_VALUE(LW(10), BTL_UNIT_SELF)
    CALL_CHILD(spirit_heal_fx)
    IF_INT_NOT_EQUAL(LW(8), -1)
        IF_INT_EQUAL(LW(9), 1)
            SET_VALUE(LW(10), LW(8))
            CALL_CHILD(spirit_heal_fx)
        END_IF
    END_IF
    WAIT_FRAMES(110)
    CALL(btlevtcmd_GetBodyId, BTL_UNIT_SELF, LW(11))
    CALL(btlevtcmd_RecoverFp, BTL_UNIT_SELF, LW(11), 5)
    IF_INT_NOT_EQUAL(LW(8), -1)
        IF_INT_EQUAL(LW(9), 1)
            CALL(btlevtcmd_GetBodyId, LW(8), LW(15))
            CALL(btlevtcmd_RecoverFp, LW(8), LW(15), 5)
        END_IF
    END_IF
    WAIT_FRAMES(20)
    CALL(btlevtcmd_GetHitPos, BTL_UNIT_SELF, LW(11), LW(0), LW(1), LW(2))
    CALL(evt_snd_sfxon_3d, STRING("SFX_REST_CONDITION1"), LW(0), LW(1), LW(2), 0)
    CALL(spirit_cure, BTL_UNIT_SELF)
    IF_INT_NOT_EQUAL(LW(14), -1)
        CALL(spirit_cure, LW(14))
    END_IF
    IF_INT_NOT_EQUAL(LW(8), -1)
        CALL(spirit_cure, LW(8))
    END_IF
    WAIT_FRAMES(60)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Mamar's Lullaby: Sleepy Sheep's flock runs across the stage, then each enemy may fall asleep */
static EVT_BEGIN(spirit_lullaby)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    WAIT_FRAMES(20)
    CALL(spirit_show, PM64_SHOW_POWER, -1, -1)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_LULLABY|SFX_BTL_SAC_START3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_check_battleflag, LW(9), 256)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    IF_INT_EQUAL(LW(9), 0)
        CALL(evt_eff, 0, STRING("sheep"), 0, LW(0), LW(1), 0, 0, 0, 0, 0, 0, 0, 0, 0)
    ELSE
        ADD(LW(2), 15)
        CALL(evt_eff, 0, STRING("sheep"), 0, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    END_IF
    WAIT_FRAMES(300)
    CALL_CHILD(ItemEvent_Support_Sub_Effect)
    WAIT_FRAMES(60)
    CALL_CHILD(_return_home_event)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Muskular's Chill Out: Ice Storm's cold wind over the enemies, then each one's Attack lowered */
static EVT_BEGIN(spirit_chill_out)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    WAIT_FRAMES(20)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(spirit_show, PM64_SHOW_POWER, -1, -1)
    CALL(evt_snd_sfxon_3d, STRING("SOUND_CHILL_OUT|SFX_ITEM_ICE_WIND1"), LW(0), LW(1), LW(2), LW(15))
    CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetFaceDirection, BTL_UNIT_SELF, LW(5))
    ADD(LW(1), 10)
    ADD(LW(2), 20)
    IF_INT_GREATER_OR_EQUAL(LW(5), 0)
        CALL(evt_eff, 0, STRING("ibuki"), 0, LW(0), LW(1), LW(2), 180, 0, 0, 0, 0, 0, 0, 0)
    ELSE
        CALL(evt_eff, 0, STRING("ibuki"), 1, LW(0), LW(1), LW(2), 180, 0, 0, 0, 0, 0, 0, 0)
    END_IF
    WAIT_MS(2500)
    CALL(evt_snd_sfxoff, LW(15))
    CALL_CHILD(ItemEvent_Support_Sub_Effect)
    WAIT_FRAMES(60)
    CALL_CHILD(_return_home_event)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Misstar's Smooch: stardust and hearts over the one chosen, 20 HP */
static EVT_BEGIN(spirit_smooch)
    CALL(btlevtcmd_GetSelectEnemy, LW(10), LW(11))
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(10), BTL_UNIT_NONE)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    WAIT_FRAMES(20)
    CALL(spirit_show, PM64_SHOW_POWER, -1, LW(10))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_SMOOCH|SFX_BTL_SAC_START3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    LOOP(3)
        CALL(btlevtcmd_GetHitPos, LW(10), LW(11), LW(0), LW(1), LW(2))
        CALL(evt_eff, STRING(""), STRING("stardust"), 5, LW(0), LW(1), LW(2), 30, 30, 10, 30, 0, 0, 0, 0)
        WAIT_FRAMES(10)
    END_LOOP
    SET_VALUE(LW(5), 20)
    SET_VALUE(LW(6), 0)
    CALL_CHILD(spirit_heal_fx)
    WAIT_FRAMES(110)
    CALL(btlevtcmd_GetBodyId, LW(10), LW(11))
    CALL(btlevtcmd_RecoverHp, LW(10), LW(11), 20)
    WAIT_FRAMES(50)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Klevar's Time Out: his sound, then Stopwatch's clock over the stage and each enemy may stop */
static EVT_BEGIN(spirit_time_out)
    CALL(spirit_show, PM64_SHOW_POWER, -1, -1)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_TIME_OUT|SFX_BTL_SAC_START3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL_CHILD(ItemEvent_Stop_Watch_Core)
    RETURN
EVT_END()

/* an enemy sent away by Up & Away (unit LW(10)): it turns faster and faster as it rises off the top of the stage,
   slowly at first, then away, fading at the end (its KO then plays out of sight) */
static EVT_BEGIN(spirit_spin_away)
    CALL(btlevtcmd_GetPos, LW(10), LW(0), LW(1), LW(2))
    SET_VALUE(LW(3), 0)
    SET_VALUE(LW(4), 0)
    SET_VALUE(LW(7), LW(1))
    LOOP(60)
        ADD(LW(4), 1)
        ADD(LW(3), LW(4))
        CALL(btlevtcmd_SetRotate, LW(10), 0, LW(3), 0)
        SET_VALUE(LW(5), LW(4))
        MULTIPLY(LW(5), LW(4))
        DIVIDE(LW(5), 8)
        SET_VALUE(LW(1), LW(7))
        ADD(LW(1), LW(5))
        CALL(btlevtcmd_SetPos, LW(10), LW(0), LW(1), LW(2))
        IF_INT_GREATER(LW(4), 40)
            SET_VALUE(LW(8), 60)
            SUBTRACT(LW(8), LW(4))
            MULTIPLY(LW(8), 255)
            DIVIDE(LW(8), 20)
            CALL(btlevtcmd_SetAlpha, LW(10), LW(11), LW(8))
        END_IF
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_SetAlpha, LW(10), LW(11), 0)
    RETURN
EVT_END()

/* Kalmar's Up & Away: stardust bursts on each enemy, which may be sent away */
static EVT_BEGIN(spirit_up_and_away)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    WAIT_FRAMES(30)
    CALL(spirit_show, PM64_SHOW_POWER, -1, -1)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_UP_AND_AWAY_CAST|SFX_BTL_SAC_START3"), EVT_NULLPTR, 0,
         EVT_NULLPTR)
    WAIT_FRAMES(40)
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(10), LW(11))
    LABEL(10)
    IF_INT_EQUAL(LW(10), -1)
        GOTO(20)
    END_IF
    CALL(btlevtcmd_GetHitPos, LW(10), LW(11), LW(0), LW(1), LW(2))
    CALL(evt_eff, STRING(""), STRING("stardust"), 5, LW(0), LW(1), LW(2), 30, 30, 10, 30, 0, 0, 0, 0)
    CALL(evt_snd_sfxon_3d, STRING("SOUND_UP_AND_AWAY_SEND_AWAY|SFX_BTL_SAC_SUKKIRI4"), LW(0), LW(1), LW(2), 0)
    WAIT_FRAMES(24)
    CALL(btlevtcmd_CheckPartsAttribute, LW(10), LW(11), PART_ATTR_EVASIVE, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(10), LW(11), LW(12), 256, LW(5))
        CALL(btlevtcmd_GetHp, LW(10), LW(0))
        IF_INT_EQUAL(LW(0), 0)
            // sent away: it spins up off the stage, as PM64's do
            SET_VALUE(LW(6), LW(10))
            BEGIN_SIBLING_EVENT
                SET_VALUE(LW(10), LW(6))
                CALL_CHILD(spirit_spin_away)
            END_SIBLING_EVENT
        END_IF
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(10), LW(11))
    GOTO(10)
    LABEL(20)
    /* (the last one sent away spins for 60 frames in a sibling event, which ends with this one: wait it out, or it
       was left hanging over the stage, turned and unfaded) */
    WAIT_FRAMES(64)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Every Spirit move: the Specials' opening, then its own effect (LW(12) the weapon, LW(13) the Spirit) */
static EVT_BEGIN(spirit_event)
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(spirit_which, LW(12), LW(13))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    // Mario declares it and pays its Star Power
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_reset_move_color_lv_all)
    // the Specials' opening: the camera on Mario, who steps up with a shout as the crowd cheers and calls the
    // Spirit in a shower of stardust
    CALL_CHILD(sac_start_camera_evt)
    WAIT_MS(400)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BTL_SAC_START1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_WALK)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(0), 15)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 5, -1, 0)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_VOICE_MARIO_HAPPY1"), EVTDAT_POINTER_MAX, 0, EVTDAT_POINTER_MAX)
    CALL(evt_audience_sound_cheer, 180, 60)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("M_I_Y"))
    BEGIN_SIBLING_EVENT
        CALL_CHILD(sac_start_stardust)
    END_SIBLING_EVENT
    // the Spirit flies in on its own sprite (the ROM's) and hovers by Mario's home
    CALL(spirit_show, PM64_SHOW_ARRIVE, LW(13), -1)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_STAR_SPIRIT_APPEAR_A|SFX_BTL_SAC_START1"), EVT_NULLPTR, 0,
         EVT_NULLPTR)
    WAIT_FRAMES(40)
    CALL_CHILD(sac_mario_back_home)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY_DEFAULT)
    WAIT_FRAMES(30)
    // its casting pose and a burst of light
    CALL(spirit_show, PM64_SHOW_CAST, LW(13), -1)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_STAR_SPIRIT_CAST_A|SFX_BTL_SAC_START2"), EVT_NULLPTR, 0,
         EVT_NULLPTR)
    WAIT_FRAMES(50)
    SWITCH(LW(13))
        CASE_EQUAL(REFRESH)
            CALL_CHILD(spirit_refresh)
        CASE_EQUAL(LULLABY)
            CALL_CHILD(spirit_lullaby)
        CASE_EQUAL(STAR_STORM)
            CALL(spirit_show, PM64_SHOW_POWER, -1, -1)
            CALL_CHILD(ItemEvent_Kirakira_Otoshi_Core)
        CASE_EQUAL(CHILL_OUT)
            CALL_CHILD(spirit_chill_out)
        CASE_EQUAL(SMOOCH)
            CALL_CHILD(spirit_smooch)
        CASE_EQUAL(TIME_OUT)
            CALL_CHILD(spirit_time_out)
        CASE_DEFAULT
            CALL_CHILD(spirit_up_and_away)
    END_SWITCH
    // the Spirit leaves
    CALL(spirit_show, PM64_SHOW_LEAVE, -1, -1)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_STAR_SPIRIT_DEPART_1|SFX_BTL_SAC_START1"), EVT_NULLPTR, 0,
         EVT_NULLPTR)
    WAIT_FRAMES(50)
    CALL(spirit_show, PM64_SHOW_NONE, -1, -1)
    CALL(evt_btl_camera_set_mode, 0, 0)
    RETURN
    LABEL(99)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static EvtWord* spiritEvent(void) {
    return spirit_event;
}

/* ===== The Star Beam (port/pm64_spirits.h) ===================================================================== */

static int* sBeamSetting PORT_HOST_DATA;
static BattleWeapon sBeam[2]; /* [0] the Star Beam, [1] the Peach Beam */
static int sBeamBuilt;
static int sPeach;            /* this battle's Star Beam has become the Peach Beam (Paper Mario's Bowser) */
static const void* sGrodusDown; /* Sir Grodus, his barrier broken by the beam (until he calls new Grodus X's) */
static int sBeamFailed;       /* this use: the Star Beam met Bowser's Star Rod power */
static int sBeamHit, sBeamImmune; /* this use: the enemies it reached, and those beyond it */
static PortBeamShow sBeamShow;

/* Paper Mario's own numbers (the ROM's gMoveTable, MOVE_STAR_BEAM 0x7F and MOVE_PEACH_BEAM 0x80): 0 Star Power,
   flags 0x8002 (every enemy, as Lullaby's), names and help MSG 0x1D001C/0x1D001D, 0x1D0028/0x1D0029 */
#define STAR_BEAM_SP 0
static EvtWord* beamEvent(void); /* (the script, below) */

int portPm64StarBeamOn(void) {
    if (sBeamSetting == NULL) {
        sBeamSetting = portSettingsDeclare("pm64_star_beam", 1, 0, 1);
    }
    return sBeamSetting != NULL && *sBeamSetting && gp != NULL && portPm64Linked() != PM64_NONE && !portVersusOn();
}

int portPm64StarBeamLearned(void) {
    const PouchData* pouch;
    /* (all seven Crystal Stars: Star Power bits 1..7, the Diamond Star's Earth Tremor .. the Crystal Star's
       Supernova; Paper Mario gives the beam once the seventh Spirit is saved, before Bowser's castle) */
    return portPm64StarBeamOn() && (pouch = pouchGetPtr()) != NULL && (pouch->starPowersObtained & 0xFEu) == 0xFEu;
}

static void buildBeam(void) {
    int b;
    if (sBeamBuilt) {
        return;
    }
    sBeamBuilt = 1;
    for (b = 0; b < 2; b++) {
        BattleWeapon* w = &sBeam[b];
        *w = marioWeapon_Suki; /* (a Special at every enemy) */
        w->name = b == 0 ? "pc_starbeam_name_1" : "pc_starbeam_name_2";
        w->description = b == 0 ? "pc_starbeam_desc_1" : "pc_starbeam_desc_2";
        w->icon = (u16)(b == 0 ? PORT_ICON_PM64_STAR_BEAM : PORT_ICON_PM64_PEACH_BEAM);
        w->itemId = 0;
        w->baseFpCost = 0;
        w->baseSpCost = STAR_BEAM_SP;
        w->acHelpMsg = NULL;
        w->hpDamageFn = NULL; /* (no damage: Paper Mario's beam does none) */
        memset(w->hpDamageWork, 0, sizeof(w->hpDamageWork));
        w->attackEvtScript = beamEvent(); /* (one script for both: it tells them by their weapon) */
        clearStatuses(w);
        w->special = SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE;
        w->targetWeightFlags = TARGET_WEIGHT_RANDOM;
    }
}

int portPm64BeamOf(const void* weapon) {
    return weapon == NULL ? PM64_BEAM_NONE
           : weapon == (const void*)&sBeam[0] ? PM64_BEAM_STAR
           : weapon == (const void*)&sBeam[1] ? PM64_BEAM_PEACH
                                              : PM64_BEAM_NONE;
}

void* portPm64BeamWeapon(int beam) {
    if (beam != PM64_BEAM_STAR && beam != PM64_BEAM_PEACH) {
        return NULL;
    }
    buildBeam();
    return &sBeam[beam - 1];
}

int portPm64PeachBeamNow(void) {
    return sPeach;
}

static BattleWeapon* beamListed(void) {
    buildBeam();
    return &sBeam[sPeach ? 1 : 0];
}

void portPm64StarBeamBattleStart(void) {
    sPeach = 0;
    sGrodusDown = NULL;
}

int portPm64StarBeamBarrierDown(const void* grodus, int full) {
    if (grodus == NULL || grodus != sGrodusDown) {
        return 0;
    }
    if (!full) {
        sGrodusDown = NULL; /* (a Grodus X is gone: once he calls four again, it goes up again) */
        return 0;
    }
    return 1;
}

const PortBeamShow* portPm64BeamShowState(void) {
    return &sBeamShow;
}

static const char* beamMsg(const char* tag) {
    static const char* const kName[2] = {"Star Beam", "Peach Beam"};
    static const char* const kDesc[2] = {
        "The Star Spirits' beam: every\nenemy's boosts and barriers end.",
        "Peach's wish powers it up: it\nbreaks Bowser's Star Rod power.",
    };
    int b;
    if (sscanf(tag, "pc_starbeam_name_%d", &b) == 1 && b >= 1 && b <= 2) {
        static char sKey[48];
        const char* t;
        snprintf(sKey, sizeof(sKey), "Star Spirit power: %s", kName[b - 1]);
        t = tr(sKey);
        return t == NULL || strcmp(t, sKey) == 0 ? kName[b - 1] : t;
    }
    if (sscanf(tag, "pc_starbeam_desc_%d", &b) == 1 && b >= 1 && b <= 2) {
        return tr(kDesc[b - 1]);
    }
    if (strcmp(tag, "pc_starbeam_peach") == 0) {
        /* (a message box's line: it waits for the button) */
        static char sLine[160];
        snprintf(sLine, sizeof(sLine), "%s<k>", tr("The Star Beam became the Peach Beam!"));
        return sLine;
    }
    return NULL;
}

/* which beam weapon args[0] is, into args[1] (PM64_BEAM_*); and the line the tests read */
static USER_FUNC(beam_which) {
    const int b = portPm64BeamOf((const void*)evtGetValue(event, event->args[0]));
    (void)isFirstCall;
    evtSetValue(event, event->args[1], b);
    sBeamFailed = 0;
    sBeamHit = 0;
    sBeamImmune = 0;
    if (b != PM64_BEAM_NONE) {
        printf("[starbeam] the %s (%d SP)\n", b == PM64_BEAM_PEACH ? "Peach Beam" : "Star Beam", STAR_BEAM_SP);
        fflush(stdout);
        portDiscoverUsed("pm64_star_beam"); /* (it leaves Things to try) */
    }
    return EVT_RETURN_DONE;
}

/* the show's phase args[0] (PM64_BEAM_SHOW_*), the beam args[1]; the ring's start takes Mario's home and where the
   beam comes down: the one enemy's head, or the enemies' middle and how far they stand from it */
static USER_FUNC(beam_show) {
    const int phase = (int)evtGetValue(event, event->args[0]);
    BattleWork* wp = _battleWorkPointer;
    (void)isFirstCall;
    if (phase == PM64_BEAM_SHOW_APPEAR && wp != NULL) {
        const BattleUnit* mario = BattleGetUnitPtr(wp, BattleTransID(event, BTL_UNIT_SELF));
        float lo = 1e9f, hi = -1e9f, top = 0.0f, z = 0.0f;
        int i, n = 0;
        sBeamShow.serial++;
        sBeamShow.beam = (int)evtGetValue(event, event->args[1]);
        if (mario != NULL) {
            sBeamShow.home[0] = mario->homePosition.x;
            sBeamShow.home[1] = mario->homePosition.y + (float)(mario->height > 0 ? mario->height : 30);
            sBeamShow.home[2] = mario->homePosition.z;
        }
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            const BattleUnit* u = wp->units[i];
            if (u == NULL || u->alliance != 1 || u->currentHp <= 0 || u->currentKind == UNIT_SYSTEM) {
                continue;
            }
            {
                /* (each one's whole width: a big boss in the beam too) */
                const float half = (float)(u->width > 0 ? u->width : 24) * 0.5f;
                lo = u->position.x - half < lo ? u->position.x - half : lo;
                hi = u->position.x + half > hi ? u->position.x + half : hi;
            }
            top += u->position.y + (float)(u->height > 0 ? u->height : 30);
            z += u->position.z;
            n++;
        }
        if (n > 0) {
            sBeamShow.target[0] = (lo + hi) / 2.0f;
            sBeamShow.target[1] = top / (float)n;
            sBeamShow.target[2] = z / (float)n;
            sBeamShow.spread = (hi - lo) / 2.0f; /* (their span, widths and all) */
        } else {
            sBeamShow.target[0] = 80.0f;
            sBeamShow.target[1] = 40.0f;
            sBeamShow.target[2] = 0.0f;
            sBeamShow.spread = 0.0f;
        }
    }
    if (phase == PM64_BEAM_SHOW_FIRE) {
        sBeamShow.fireStart = gp->retraceCount;
    }
    sBeamShow.phase = phase;
    sBeamShow.start = gp->retraceCount;
    return EVT_RETURN_DONE;
}

/* the boosts the beam ends (Paper Mario's DAMAGE_TYPE_REMOVE_BUFFS: attackBoost, defenseBoost, static, transparent,
   the charge; TTYD's own boosts beside them) */
static const struct {
    StatusEffectType status;
    const char* name;
} kBoosts[] = {
    {STATUS_ATTACK_UP, "Attack Up"}, {STATUS_DEFENSE_UP, "Defense Up"}, {STATUS_CHARGE, "Charge"},
    {STATUS_DODGY, "Dodgy"},         {STATUS_ELECTRIC, "Electric"},     {STATUS_INVISIBLE, "Invisible"},
    {STATUS_FAST, "Fast"},           {STATUS_HUGE, "Huge"},             {STATUS_PAYBACK, "Payback"},
    {STATUS_HOLD_FAST, "Hold Fast"}, {STATUS_HP_REGEN, "HP Regen"},     {STATUS_FP_REGEN, "FP Regen"},
};

/* a unit the story keeps unhurt the beam can't reach either (as Bowser's Star Rod power in Paper Mario): the Shadow
   Queen while she's invincible, and her hands with her (every element's attribute "immune") */
static int storyInvincible(BattleUnit* u) {
    BattleUnitPart* body;
    int i;
    if (u->currentKind != UNIT_SHADOW_QUEEN_INVINCIBLE && u->currentKind != UNIT_SHADOW_QUEEN_PEACH &&
        u->currentKind != UNIT_SHADOW_QUEEN_LEFT_RIGHT_HAND) {
        return 0;
    }
    if (u->currentKind == UNIT_SHADOW_QUEEN_INVINCIBLE) {
        return 1;
    }
    if ((body = BtlUnit_GetPartsPtr(u, BtlUnit_GetBodyPartsId(u))) == NULL || body->defenseAttr == NULL) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (body->defenseAttr->defenseAttrs[i] != 2) {
            return 0;
        }
    }
    return 1;
}

/* the beam on unit args[0] (part args[1]), beam args[2]: into args[3] 0 nothing to end, 1 its boosts ended, 2 beyond
   it, 3 its barrier broken, 4 a Paper Mario boss (the script's hit on it shows its barrier hold or break:
   pm64_bosses_aurora.c) */
static USER_FUNC(beam_hit) {
    const int id = BattleTransID(event, (s32)evtGetValue(event, event->args[0]));
    const int beam = (int)evtGetValue(event, event->args[2]);
    BattleUnit* u = _battleWorkPointer != NULL && id >= 0 ? BattleGetUnitPtr(_battleWorkPointer, id) : NULL;
    char ended[160];
    size_t i, len = 0;
    int result = 0;
    (void)isFirstCall;
    ended[0] = '\0';
    if (u == NULL || u->currentHp <= 0) {
        evtSetValue(event, event->args[3], 0);
        return EVT_RETURN_DONE;
    }
    sBeamHit++;
    if (storyInvincible(u)) {
        sBeamImmune++;
        printf("[starbeam] unit %d (kind %d): beyond the beam (invincible)\n", id, (int)u->currentKind);
        fflush(stdout);
        evtSetValue(event, event->args[3], 2);
        return EVT_RETURN_DONE;
    }
    for (i = 0; i < sizeof(kBoosts) / sizeof(kBoosts[0]); i++) {
        if (!BtlUnit_CheckStatus(u, kBoosts[i].status)) {
            continue;
        }
        if (kBoosts[i].status == STATUS_CHARGE) {
            BtlUnit_SetStatus(u, STATUS_CHARGE, 1, -99);
        } else {
            BtlUnit_SetStatus(u, kBoosts[i].status, 0, 0);
        }
        len += (size_t)snprintf(ended + len, sizeof(ended) - len, "%s%s", len ? ", " : "", kBoosts[i].name);
        if (len >= sizeof(ended)) {
            len = sizeof(ended) - 1;
        }
        result = 1;
    }
    if (u->currentKind == UNIT_GRODUS) {
        /* Sir Grodus's barrier (his four Grodus X's: unit_boss_batten_leader.c check_satellite) shatters, and stays
           down until he calls new ones */
        BattleUnitPart* body = BtlUnit_GetPartsPtr(u, BtlUnit_GetBodyPartsId(u));
        if (body != NULL && (body->attributes & PART_ATTR_IMMUNE_TO_MOST_STATUS)) {
            sGrodusDown = u;
            printf("[starbeam] unit %d: Sir Grodus's barrier breaks\n", id);
            fflush(stdout);
            result = 3;
        }
    }
#ifdef TTYD_BACKEND_AURORA
    if (portPm64BossIs(u)) {
        if (portPm64BossBeamBarrier(u)) {
            /* Bowser's Star Rod power: only the Peach Beam breaks it (PM64 dmg_item.c: the Star Beam on
               ACTOR_EVENT_FLAG_STAR_ROD_ENCHANTED dispatches EVENT_INVUNERABLE_TAUNT) */
            if (beam != PM64_BEAM_PEACH) {
                sBeamFailed = 1;
                sBeamImmune++;
            }
            printf("[starbeam] unit %d: a Paper Mario boss's Star Rod barrier: the %s %s\n", id,
                   beam == PM64_BEAM_PEACH ? "Peach Beam" : "Star Beam",
                   beam == PM64_BEAM_PEACH ? "breaks it" : "can't (its taunt)");
            fflush(stdout);
        }
        result = 4;
    }
#endif
    if (len > 0) {
        printf("[starbeam] unit %d (kind %d): %s ended\n", id, (int)u->currentKind, ended);
        fflush(stdout);
    } else if (result == 0) {
        printf("[starbeam] unit %d (kind %d): nothing to end\n", id, (int)u->currentKind);
        fflush(stdout);
    }
    evtSetValue(event, event->args[3], result);
    return EVT_RETURN_DONE;
}

/* after the beam: args[0] 1 when every enemy it reached was beyond it (the Spirits scatter), args[1] 1 when the
   Star Beam met Bowser's Star Rod power (the Peach Beam's scene follows) */
static USER_FUNC(beam_after) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], sBeamHit > 0 && sBeamImmune >= sBeamHit ? 1 : 0);
    evtSetValue(event, event->args[1], sBeamFailed);
    return EVT_RETURN_DONE;
}

/* Paper Mario's lines when the Star Beam fails on Bowser (MSG_CH8_0086..008D, each partner's; MSG_CH8_00A4, the
   Spirits'): args[0] 0 the partner's (its tag into args[1], the unit saying it into args[2]: none, 0), 1 the
   Spirits' (args[1]). The headless build has none. */
static USER_FUNC(beam_line) {
    const int which = (int)evtGetValue(event, event->args[0]);
    const char* tag = NULL;
    int unitId = -1;
    (void)isFirstCall;
#ifdef TTYD_BACKEND_AURORA
    if (which == 0) {
        BattleWork* wp = _battleWorkPointer;
        const BattleUnit* p = wp != NULL ? BattleGetPartyPtr(wp) : NULL;
        if (p != NULL && p->currentHp > 0 && p->currentKind >= TYPE_PARTNER_MIN && p->currentKind < TYPE_PARTNER_MAX) {
            /* (the Paper Mario partner whose line it is: Goombario, Kooper, Bombette, Parakarry, Bow, Watt, Sushie,
               Lakilester, in the ROM's order; a TTYD partner says the one nearest them, a Paper Mario partner worn in
               its place its own) */
            static const int kByTtyd[7] = {0 /* Goombella */, 1 /* Koops */, 7 /* Yoshi */, 4 /* Flurrie */,
                                           5 /* Vivian */, 2 /* Bobbery */, 6 /* Ms. Mowz */};
            static const int kMember[7] = {1, 2, 4, 5, 6, 3, 7}; /* (their party member ids) */
            static const int kByPm64[PM64_PARTNER_COUNT] = {0, 0, 1, 2, 3, 5, 6, 7, 4};
            const int t = (int)p->currentKind - TYPE_PARTNER_MIN;
            const int worn = portPm64PartnerOn(kMember[t]);
            tag = portPm64BeamLine(worn > 0 && worn < PM64_PARTNER_COUNT ? kByPm64[worn] : kByTtyd[t]);
            unitId = tag != NULL ? p->unitId : -1;
        }
    } else {
        tag = portPm64BeamLine(8);
    }
#else
    (void)which;
#endif
    evtSetValue(event, event->args[1], (EvtWord)(intptr_t)tag);
    if (which == 0) {
        evtSetValue(event, event->args[2], unitId);
    }
    return EVT_RETURN_DONE;
}

/* the Spirits power the Star Beam up: the Peach Beam for the rest of this battle */
static USER_FUNC(beam_peach) {
    (void)event, (void)isFirstCall;
    sPeach = 1;
    printf("[starbeam] the Star Beam becomes the Peach Beam for this battle\n");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* args[0]: Paper Mario's sounds play (a ROM linked and "pm64_sfx" on: its looping hum has a stand-in to ride) */
static USER_FUNC(beam_pm64_sfx) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portPm64SfxActive());
    return EVT_RETURN_DONE;
}

/* The Star Beam and the Peach Beam: the Specials' opening, then StarBeamSupport.inc.c's beam in TTYD's slower, eased
   time (each Paper Mario frame two here): the Spirits come down in a ring over Mario (40 + 20), it draws in (15),
   they fly one by one over the enemies (30 each, 5 apart), the beam comes down (15, then 45 at full), each enemy's
   boosts end, it fades (15 + 10) and they fly away (20 + 35); on one beyond it they scatter instead */
static EVT_BEGIN(beam_event)
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(beam_which, LW(12), LW(13))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
        RETURN
    END_IF
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_reset_move_color_lv_all)
    CALL_CHILD(sac_start_camera_evt)
    WAIT_MS(400)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BTL_SAC_START1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_WALK)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(0), 15)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 5, -1, 0)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_VOICE_MARIO_HAPPY1"), EVTDAT_POINTER_MAX, 0, EVTDAT_POINTER_MAX)
    CALL(evt_audience_sound_cheer, 180, 60)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("M_I_Y"))
    // the Spirits come down in a ring over Mario, with the beam's hum (Paper Mario's SOUND_LOOP_USE_STAR_BEAM)
    CALL(beam_show, PM64_BEAM_SHOW_APPEAR, LW(13))
    CALL(beam_pm64_sfx, LW(14))
    SET_VALUE(LW(15), -1)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    IF_INT_EQUAL(LW(14), 1)
        IF_INT_EQUAL(LW(13), PM64_BEAM_PEACH)
            CALL(evt_snd_sfxon_3d, STRING("SOUND_LOOP_USE_PEACH_BEAM|SFX_ITEM_ICE_WIND1"), LW(0), LW(1), LW(2), LW(15))
        ELSE
            CALL(evt_snd_sfxon_3d, STRING("SOUND_LOOP_USE_STAR_BEAM|SFX_ITEM_ICE_WIND1"), LW(0), LW(1), LW(2), LW(15))
        END_IF
    ELSE
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BTL_SAC_START2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    END_IF
    BEGIN_SIBLING_EVENT
        CALL_CHILD(sac_start_stardust)
    END_SIBLING_EVENT
    WAIT_FRAMES(80)
    CALL_CHILD(sac_mario_back_home)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY_DEFAULT)
    // the camera out to the stage (BTL_CAM_DEFAULT), the ring draws in
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    WAIT_FRAMES(40)
    CALL(beam_show, PM64_BEAM_SHOW_SHRINK, LW(13))
    WAIT_FRAMES(30)
    // one by one they fly over the enemies
    CALL(beam_show, PM64_BEAM_SHOW_FLY, LW(13))
    IF_INT_EQUAL(LW(13), PM64_BEAM_PEACH)
        WAIT_FRAMES(140)
    ELSE
        WAIT_FRAMES(130)
    END_IF
    // the beam comes down: its shimmer and the fire (SOUND_STAR_BEAM_FIRE)
    WAIT_FRAMES(30)
    CALL(beam_show, PM64_BEAM_SHOW_FIRE, LW(13))
    IF_INT_NOT_EQUAL(LW(15), -1)
        CALL(evt_snd_sfxoff, LW(15))
    END_IF
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_STAR_BEAM_FIRE|SFX_BTL_SAC_SUKKIRI4"), EVT_NULLPTR, 0,
         EVT_NULLPTR)
    WAIT_FRAMES(90)
    // its power on every enemy
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(10), LW(11))
    LABEL(10)
    IF_INT_EQUAL(LW(10), -1)
        GOTO(20)
    END_IF
    CALL(beam_hit, LW(10), LW(11), LW(13), LW(5))
    CALL(btlevtcmd_GetHitPos, LW(10), LW(11), LW(0), LW(1), LW(2))
    IF_INT_EQUAL(LW(5), 1)
        CALL(evt_eff, STRING(""), STRING("stardust"), 5, LW(0), LW(1), LW(2), 30, 30, 10, 30, 0, 0, 0, 0)
        CALL(evt_snd_sfxon_3d, STRING("SFX_REST_CONDITION1"), LW(0), LW(1), LW(2), 0)
    END_IF
    IF_INT_EQUAL(LW(5), 3)
        CALL(evt_eff, STRING(""), STRING("stardust"), 2, LW(0), LW(1), LW(2), 80, 80, 80, 100, 0, 0, 0, 0)
    END_IF
    IF_INT_EQUAL(LW(5), 4)
        // a Paper Mario boss: the hit shows its Star Rod barrier hold (his taunt) or break
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(10), LW(11), LW(12), 256, LW(6))
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(10), LW(11))
    GOTO(10)
    LABEL(20)
    CALL(beam_after, LW(7), LW(8))
    IF_INT_EQUAL(LW(7), 1)
        // beyond it: the beam goes out and the Spirits scatter (PEACH_STAR_BEAM_IMMUNE)
        CALL(beam_show, PM64_BEAM_SHOW_SCATTER, LW(13))
        WAIT_FRAMES(90)
    ELSE
        WAIT_FRAMES(30)
        CALL(beam_show, PM64_BEAM_SHOW_FADE, LW(13))
        WAIT_FRAMES(40)
        CALL(beam_show, PM64_BEAM_SHOW_LEAVE, LW(13))
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_STAR_SPIRIT_DEPART_1|SFX_BTL_SAC_START1"), EVT_NULLPTR, 0,
             EVT_NULLPTR)
        WAIT_FRAMES(110)
    END_IF
    CALL(beam_show, PM64_BEAM_SHOW_NONE, LW(13))
    IF_INT_EQUAL(LW(8), 1)
        // the Star Beam failed on Bowser's Star Rod power: his partner's line, then the Spirits power it up
        // (MSG_CH8_00A4): from now on in this battle, the Peach Beam
        WAIT_FRAMES(30)
        CALL(beam_line, 0, LW(0), LW(1))
        IF_INT_NOT_EQUAL(LW(0), 0)
            CALL(evt_btl_camera_set_mode, 0, 7)
            CALL(evt_btl_camera_set_homing_unit, 0, LW(1), BTL_UNIT_NONE)
            CALL(evt_btl_camera_set_zoom, 0, 100)
            WAIT_FRAMES(30)
            CALL(evt_msg_print, MSG_PRINT_BATTLE_UNIT, LW(0), 0, LW(1))
            CALL(evt_btl_camera_set_mode, 0, 0)
        END_IF
        CALL(beam_line, 1, LW(0), LW(1))
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_STAR_SPIRIT_APPEAR_A|SFX_BTL_SAC_START1"), EVT_NULLPTR, 0,
             EVT_NULLPTR)
        IF_INT_NOT_EQUAL(LW(0), 0)
            CALL(evt_msg_print, 0, LW(0), 0, 0)
        END_IF
        CALL(beam_peach)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 40)
        CALL(evt_eff, STRING(""), STRING("stardust"), 2, LW(0), LW(1), LW(2), 80, 80, 80, 100, 0, 0, 0, 0)
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_STAR_SPIRIT_CAST_A|SFX_BTL_SAC_START2"), EVT_NULLPTR, 0,
             EVT_NULLPTR)
        CALL(evt_msg_print, 0, STRING("pc_starbeam_peach"), 0, 0)
    END_IF
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static EvtWord* beamEvent(void) {
    return beam_event;
}

/* --- the icons: each Spirit's face from its battle sprite, as a sticker in TTYD's style --- */

#define ICON_SIZE 64
#define ICONS (PM64_SPIRITS + 2) /* (the Spirits', then the Star Beam's and the Peach Beam's) */
/* made from the linked ROM once a link (kept outside the save states' sections, PORT_HOST_DATA: made from the linked game, not game state; the second screen's menu puts this file's statics back after each of its frames, and a save state or rewind would too, so a cache in them was made again and its last allocation lost) */
static unsigned char (*sIcon)[ICON_SIZE * ICON_SIZE * 4] PORT_HOST_DATA; /* [ICONS], malloc'd once */
static unsigned sIconGen[ICONS] PORT_HOST_DATA;
static int sIconOk[ICONS] PORT_HOST_DATA;

/* the NPC sprite archive's battle Star Spirits (Eldstar 24 .. Kalmar 30), each one's Idle row */
#define SPIRIT_SPRITE(k) (24 + (k))
#define SPIRIT_IDLE 1

unsigned portPm64SpiritIconBin(unsigned iconId) {
    return iconId >= PORT_ICON_PM64_SPIRIT_BASE && iconId < PORT_ICON_PM64_SPIRIT_BASE + ICONS
               ? (unsigned)ICON_131 /* (Sweet Treat's frame: a Special's icon) */
               : iconId;
}

/* Spirit k's Idle row's first frame drawn (its parts at their places), cut to its face; straight RGBA, top row first */
static int spiritPicture(int k, unsigned char** out, int* outW, int* outH) {
    static Pm64Anim a;
    const Pm64Sprite* s = portPm64NpcSprite(SPIRIT_SPRITE(k));
    int i, x0 = 1 << 20, x1 = -(1 << 20), y0 = 1 << 20, y1 = -(1 << 20), cw, ch;
    unsigned char* canvas;
    if (s == NULL || portPm64SpriteAnimCount(s) <= SPIRIT_IDLE) {
        return 0;
    }
    portPm64AnimStart(&a, s, SPIRIT_IDLE);
    for (i = 0; i < a.count; i++) {
        int w, h, l, b;
        if (a.part[i].raster < 0 || !portPm64SpriteRaster(s, a.part[i].raster, &w, &h, NULL) || w <= 0 || h <= 0) {
            continue;
        }
        l = (int)(a.part[i].x + (a.part[i].x < 0 ? -0.5f : 0.5f)) - w / 2;
        b = (int)(a.part[i].y + (a.part[i].y < 0 ? -0.5f : 0.5f));
        x0 = l < x0 ? l : x0;
        x1 = l + w > x1 ? l + w : x1;
        y0 = b < y0 ? b : y0;
        y1 = b + h > y1 ? b + h : y1;
    }
    cw = x1 - x0;
    ch = y1 - y0;
    if (cw <= 0 || ch <= 0 || cw > 256 || ch > 256 || (canvas = (unsigned char*)calloc((size_t)cw * ch, 4)) == NULL) {
        return 0;
    }
    for (i = 0; i < a.count; i++) {
        int w, h, l, b, x, y;
        unsigned char* px;
        if (a.part[i].raster < 0 || !portPm64SpriteRaster(s, a.part[i].raster, &w, &h, NULL) || w <= 0 || h <= 0 ||
            (px = (unsigned char*)malloc((size_t)w * h * 4)) == NULL) {
            continue;
        }
        if (portPm64SpriteRGBA(s, a.part[i].raster, a.part[i].palette, px)) {
            l = (int)(a.part[i].x + (a.part[i].x < 0 ? -0.5f : 0.5f)) - w / 2 - x0;
            b = (int)(a.part[i].y + (a.part[i].y < 0 ? -0.5f : 0.5f));
            for (y = 0; y < h; y++) {
                const int cy = (y1 - (b + h)) + y; /* (the canvas's rows from its top; the part's y is up) */
                for (x = 0; x < w; x++) {
                    const unsigned char* p = px + ((size_t)y * w + x) * 4;
                    if (p[3] >= 128 && cy >= 0 && cy < ch && l + x >= 0 && l + x < cw) {
                        memcpy(canvas + ((size_t)cy * cw + l + x) * 4, p, 4);
                    }
                }
            }
        }
        free(px);
    }
    {
        /* cut to the face: the drawn pixels' box (the parts' rasters have empty room round them, Mamar's most),
           then its middle square, so the face fills the list's icon slot as the Crystal Stars' icons do (the
           whole sprite read small there) */
        int bx0 = cw, bx1 = -1, by0 = ch, by1 = -1, x, y, side, sx, sy;
        unsigned char* face;
        for (y = 0; y < ch; y++) {
            for (x = 0; x < cw; x++) {
                if (canvas[((size_t)y * cw + x) * 4 + 3] != 0) {
                    bx0 = x < bx0 ? x : bx0;
                    bx1 = x > bx1 ? x : bx1;
                    by0 = y < by0 ? y : by0;
                    by1 = y > by1 ? y : by1;
                }
            }
        }
        if (bx1 < bx0 || by1 < by0) {
            free(canvas);
            return 0;
        }
        side = bx1 - bx0 + 1 < by1 - by0 + 1 ? bx1 - bx0 + 1 : by1 - by0 + 1;
        sx = bx0 + (bx1 - bx0 + 1 - side) / 2;
        sy = by0 + (by1 - by0 + 1 - side) / 2;
        if ((face = (unsigned char*)malloc((size_t)side * side * 4)) == NULL) {
            free(canvas);
            return 0;
        }
        for (y = 0; y < side; y++) {
            memcpy(face + (size_t)y * side * 4, canvas + ((size_t)(sy + y) * cw + sx) * 4, (size_t)side * 4);
        }
        free(canvas);
        canvas = face;
        cw = ch = side;
    }
    *out = canvas;
    *outW = cw;
    *outH = ch;
    return 1;
}

/* straight RGBA (top row first) as a GX RGBA8 texture (4x4 tiles: AR then GB) */
static void tiled(const unsigned char* rgba, unsigned char* out) {
    int x, y;
    for (y = 0; y < ICON_SIZE; y++) {
        for (x = 0; x < ICON_SIZE; x++) {
            const int t = (y & 3) * 4 + (x & 3);
            unsigned char* tile = out + ((size_t)(y >> 2) * (ICON_SIZE / 4) + (x >> 2)) * 64;
            const unsigned char* p = rgba + ((size_t)y * ICON_SIZE + x) * 4;
            tile[t * 2] = p[3];
            tile[t * 2 + 1] = p[0];
            tile[32 + t * 2] = p[1];
            tile[32 + t * 2 + 1] = p[2];
        }
    }
}

/* --- the Star Beam's pictures: EFFECT_PEACH_STAR_BEAM's graphics (pm64.h PM64_SEG_FX_STAR_BEAM, the N64's
   0x09000000): the beam's IA4 32 x 32 at 0x3E8; Twink's CI4 32 x 32 at 0x5E8 (its palette 0x7E8); the seven Spirits'
   CI4 64 x 64 at 0x9E8 + 0xA00 each (their palettes 0x800 on), as the effect's display lists load them --- */

static void rgba5551(const uint8_t* p, unsigned char out[4]) {
    const unsigned v = (unsigned)p[0] << 8 | p[1];
    out[0] = (unsigned char)(((v >> 11) & 31) * 255 / 31);
    out[1] = (unsigned char)(((v >> 6) & 31) * 255 / 31);
    out[2] = (unsigned char)(((v >> 1) & 31) * 255 / 31);
    out[3] = (v & 1) ? 255 : 0;
}

int portPm64StarBeamPicture(int which, unsigned char* rgba, int* w, int* h) {
    size_t size = 0;
    const uint8_t* g = portPm64Segment(PM64_SEG_FX_STAR_BEAM, &size);
    size_t img, pal;
    int side, i;
    if (g == NULL || size < 0x55B0 || which < 0 || which > 8 || rgba == NULL) {
        return 0;
    }
    if (which == 8) {
        /* the beam: IA4 (3 bits of intensity, 1 of alpha): white, the intensity its alpha */
        for (i = 0; i < 32 * 32; i++) {
            const unsigned v = (i & 1) ? (g[0x3E8 + i / 2] & 15u) : (unsigned)(g[0x3E8 + i / 2] >> 4);
            const unsigned in = (v >> 1) * 255u / 7u;
            rgba[i * 4] = rgba[i * 4 + 1] = rgba[i * 4 + 2] = 255;
            rgba[i * 4 + 3] = (unsigned char)((v & 1) ? in : in / 2);
        }
        *w = *h = 32;
        return 1;
    }
    if (which == 7) {
        img = 0x5E8, pal = 0x7E8, side = 32;
    } else {
        img = 0x9E8 + (size_t)which * 0xA00, pal = 0x11E8 + (size_t)which * 0xA00, side = 64;
    }
    for (i = 0; i < side * side; i++) {
        const unsigned v = (i & 1) ? (g[img + i / 2] & 15u) : (unsigned)(g[img + i / 2] >> 4);
        rgba5551(g + pal + v * 2, rgba + i * 4);
    }
    *w = *h = side;
    return 1;
}

/* the beams' icons: the seven Spirits in a ring (Twink in its middle for the Peach Beam), from the effect's own
   pictures; without them (a cache linked before 0.7.0), Eldstar's face */
static int beamIconPicture(int peach, unsigned char** out, int* outW, int* outH) {
    enum { C = 128 };
    unsigned char* canvas;
    unsigned char px[64 * 64 * 4];
    int k, pw, ph, x, y;
    if (!portPm64StarBeamPicture(0, px, &pw, &ph) || (canvas = (unsigned char*)calloc((size_t)C * C, 4)) == NULL) {
        return 0;
    }
    for (k = 0; k <= PM64_SPIRITS; k++) {
        /* each Spirit at 44 pixels round a circle of 40 from the top, clockwise; Twink (k 7) in the middle */
        const int twink = k == PM64_SPIRITS;
        const int size = twink ? 40 : 44;
        const float a = (float)k * 2.0f * 3.14159265f / PM64_SPIRITS - 3.14159265f / 2.0f;
        const int cx = twink ? C / 2 : C / 2 + (int)(cosf(a) * 40.0f);
        const int cy = twink ? C / 2 : C / 2 + (int)(sinf(a) * 40.0f);
        if ((twink && !peach) || !portPm64StarBeamPicture(k, px, &pw, &ph)) {
            continue;
        }
        for (y = 0; y < size; y++) {
            for (x = 0; x < size; x++) {
                const unsigned char* s = px + ((size_t)(y * ph / size) * pw + (size_t)(x * pw / size)) * 4;
                const int dx = cx - size / 2 + x, dy = cy - size / 2 + y;
                if (s[3] >= 128 && dx >= 0 && dx < C && dy >= 0 && dy < C) {
                    memcpy(canvas + ((size_t)dy * C + dx) * 4, s, 4);
                }
            }
        }
    }
    *out = canvas;
    *outW = *outH = C;
    return 1;
}

const void* portPm64SpiritIcon(unsigned iconId, int* w, int* h) {
    const int k = (int)iconId - PORT_ICON_PM64_SPIRIT_BASE;
    if (k < 0 || k >= ICONS || portPm64Linked() == PM64_NONE) {
        return NULL;
    }
    if (sIcon == NULL && (sIcon = (unsigned char(*)[ICON_SIZE * ICON_SIZE * 4])calloc(ICONS, sizeof(*sIcon))) == NULL) {
        return NULL;
    }
    if (sIconGen[k] != portPm64Generation() + 1) {
        unsigned char* picture = NULL;
        unsigned char sticker[ICON_SIZE * ICON_SIZE * 4];
        int pw, ph;
        sIconOk[k] = 0;
        if (portPm64FaceEnter()) {
            const int made = k >= PM64_SPIRITS ? (beamIconPicture(k == PM64_SPIRITS + 1, &picture, &pw, &ph) ||
                                                  spiritPicture(0, &picture, &pw, &ph))
                                               : spiritPicture(k, &picture, &pw, &ph);
            if (made &&
                portStickerFromPictureFill(picture, pw, ph, ICON_SIZE, k >= PM64_SPIRITS ? 0.95f : 0.82f, sticker)) {
                tiled(sticker, sIcon[k]);
                sIconOk[k] = 1;
            }
            portPm64FaceLeave();
        }
        free(picture);
        sIconGen[k] = portPm64Generation() + 1;
        printf("[spirits] %s's icon %s\n",
               k == PM64_SPIRITS ? "the Star Beam" : k > PM64_SPIRITS ? "the Peach Beam" : kSpirits[k].spirit,
               sIconOk[k] ? "made from the ROM" : "can't be made");
        fflush(stdout);
    }
    if (!sIconOk[k]) {
        return NULL;
    }
    *w = ICON_SIZE;
    *h = ICON_SIZE;
    return sIcon[k];
}
