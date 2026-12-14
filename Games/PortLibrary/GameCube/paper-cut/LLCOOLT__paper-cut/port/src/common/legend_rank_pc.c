/* Legend rank (port/include/port/legend_rank.h, docs/LEGEND_RANK.md): a fourth partner rank after Ultra, from
 * Merlon, with more HP and one new move a partner.
 *
 * The rank is a flag of Paper Cut's own a partner (PORT_GSWF_LEGEND_FIRST + its party id); the game's ranks stay
 * at Ultra, so everything of the game's that counts ranks (the move lists, attack power, Chet Rippo's trades, the
 * menus) sees the partner as it always did, and the setting off or an old save is the game as it was.
 *
 * The moves are the game's own, each a copy of one of the partner's moves (BattleWeapon) with its own name, help,
 * FP and changes, run by the game's script for it (Yoshi's with the copy put in for the move it names), by a small
 * script round it that adds a step after it (Koops, Flurrie, Ms. Mowz), or (Goombella) a script of the game's
 * moves' steps: her Headbonk's jump, press and bounce from one enemy to the next as Mario's Multibounce goes.
 *
 *   1 Goombella  Bonk Parade      Multibonk on every enemy on the ground, one bonk each, a miss ends it  5 FP
 *   2 Koops      Ever Shell       Shell Shield whose shell regrows 1 HP a turn for 5 turns              6 FP
 *   3 Bobbery    Mega Bob-ombast  Bob-ombast through Defense                                            11 FP
 *   4 Yoshi      Dizzy Stampede   Stampede that can make the enemies Dizzy (10 %, 2 turns)               8 FP
 *   5 Flurrie    Kiss of Life     Lip Lock, and Mario regains the HP she drains                          5 FP
 *   6 Vivian     Hex Jinx         Fiery Jinx that also lowers Attack by 1 for 2 turns                     8 FP
 *   7 Ms. Mowz   Sweet Smooch     Smooch that also restores FP, half the HP it heals                    11 FP
 */
#include "port/legend_rank.h"
#include "port/look_hp.h"
#include "port/labs.h"
#include "port/pm64.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/toggles.h"
#include "port/tr.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/postgame_extra.h" /* portGameLayout */
#endif

#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "driver/msgdrv.h"
#include "driver/swdrv.h"
#include "eff/eff_recovery.h"
#include "evt/evt_audience.h"
#include "evt/evt_cmd.h"
#include "driver/itemdrv.h"
#include "evt/evt_eff.h"
#include "evt/evt_item.h"
#include "evt/evt_mario.h"
#include "mario/mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_party.h"
#include "evt/evt_pouch.h"
#include "evt/evt_snd.h"
#include "evt/evt_story.h"
#include "evt/evt_window.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "unit/party/unit_party_chuchurina.h"
#include "unit/party/unit_party_christine.h"
#include "unit/party/unit_party_clauda.h"
#include "unit/party/unit_party_nokotarou.h"
#include "unit/party/unit_party_sanders.h"
#include "unit/party/unit_party_vivian.h"
#include "unit/party/unit_party_yoshi.h"
#include "unit/unit_koura.h"
#include <dolphin/vi.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(PORT_GSWF_LEGEND_LAST - PORT_GSWF_LEGEND_FIRST + 1 >= 8, "a Legend flag for each party id 1-7");

/* the game's scripts the moves run */
extern EvtWord partyNokotarouAttack_KouraGuard[];
extern EvtWord partyClaudaAttack_PredationAttack[];
extern EvtWord partyYoshiAttack_CallGuard[];
extern EvtWord partyVivianAttack_MagicalPowder[];
extern EvtWord partySandersAttack_SuperBombAttack[];
extern EvtWord partyChuchurinaAttack_Kiss[];

/* --- the setting and the rank ------------------------------------------------------------------------------- */

static int* sSetting;

static int setting(void) {
    if (sSetting == NULL) {
        sSetting = portSettingsDeclare("rules_legend_rank", 0, 0, 1);
    }
    return sSetting != NULL && *sSetting != 0;
}

int portLegendOn(void) {
    static int sWas = -1;
    const int on = setting() && portLabOn("legend_rank") && !portConsoleAccurate() && !portStateSyncOn();
    if (on != sWas) {
        /* turned on or off in play (its row, Console-accurate, a session joined): a Legend partner's max HP
           follows at once, not at the next level-up or badge change (pouchRevisePartyParam asks again: sWas
           set first) */
        const int first = sWas < 0;
        sWas = on;
        if (!first && gp != NULL && pouchGetPtr() != NULL) {
            pouchRevisePartyParam();
            printf("[legend] Legend rank %s: the partners' max HP revised\n", on ? "on" : "off");
            fflush(stdout);
        }
    }
    return on;
}

static int flagOf(int party) {
    return PORT_GSWF_LEGEND_FIRST + party;
}

int portLegendRank(int party) {
    PouchData* pouch;
    if (party < 1 || party > 7 || gp == NULL || !portLegendOn()) {
        return 0;
    }
    pouch = pouchGetPtr();
    if (pouch == NULL || pouch->partyData[party].techLevel < 2) {
        return 0;
    }
    return swGet(flagOf(party)) ? 1 : 0;
}

void portLegendSetRank(int party, int rank) {
    if (party < 1 || party > 7) {
        return;
    }
    if (rank >= 3) {
        swSet(flagOf(party));
    } else {
        swClear(flagOf(party));
    }
}

/* --- texts -------------------------------------------------------------------------------------------------- */

/* in the player's language, in the game's encoding (English online, as every game of a session reads alike) */
static const char* tr(const char* english) {
#ifdef TTYD_BACKEND_AURORA
    if (portStateSyncOn()) {
        return english;
    }
    return portTrGame(english);
#else
    return english;
#endif
}

/* Merlon's speech: laid out for the game's message window (3 lines of 30), ending as given (<k> or <o>) */
static const char* speech(char* out, size_t size, const char* english, const char* end) {
    const char* text = tr(english);
#ifdef TTYD_BACKEND_AURORA
    if (PORT_GAME_ID[3] != 'J') {
        text = portGameLayout(text, 30, 3);
    }
#endif
    snprintf(out, size, "%s%s", text, end);
    return out;
}

static const struct {
    const char* name;
    const char* desc;
} kMoveText[8] = {
    {NULL, NULL},
    {"Bonk Parade", "Headbonk every enemy on the ground in a row. Press {A} as you land on each one: a miss ends the "
                    "parade."},
    {"Ever Shell", "Shell Shield whose shell regrows 1 HP at the start of each turn, for 5 turns."},
    {"Mega Bob-ombast", "Bob-ombast with a blast that goes through every enemy's Defense."},
    {"Dizzy Stampede", "Stampede that can leave the enemies it tramples dizzy."},
    {"Kiss of Life", "Lip Lock that shares the HP Flurrie drains with Mario."},
    {"Hex Jinx", "Fiery Jinx whose shadows also lower every enemy's Attack by 1 for 2 turns."},
    {"Sweet Smooch", "Smooch that also restores FP: half the HP it heals."},
};

#define LEGEND_OFFER                                                                                                 \
    "Ho ho! Your friends have grown so strong... I sense a power sleeping beyond Ultra rank: the power of Legend! " \
    "For 6 Shine Sprites, I can awaken it in one of your partners."
#define LEGEND_SHORT "Alas, you need 6 Shine Sprites. Come back when you have them!"
#define LEGEND_BYE "Very well. Come back whenever you wish!"
#define LEGEND_DONE "It is done! Your partner has reached Legend rank. A new move awaits in battle!"

const char* portLegendMsg(const char* tag) {
    static char sSpeech[4][768];
    static char sChoice[160];
    int p;
    if (tag == NULL || strncmp(tag, "pc_legend_", 10) != 0) {
        return NULL;
    }
    tag += 10;
    if (strncmp(tag, "name_", 5) == 0 || strncmp(tag, "desc_", 5) == 0) {
        p = atoi(tag + 5);
        if (p < 1 || p > 7) {
            return NULL;
        }
        return tr(tag[0] == 'n' ? kMoveText[p].name : kMoveText[p].desc);
    }
    if (strcmp(tag, "offer") == 0) {
        return speech(sSpeech[0], sizeof(sSpeech[0]), LEGEND_OFFER, "<o>");
    }
    if (strcmp(tag, "short") == 0) {
        return speech(sSpeech[1], sizeof(sSpeech[1]), LEGEND_SHORT, "<k>");
    }
    if (strcmp(tag, "bye") == 0) {
        return speech(sSpeech[2], sizeof(sSpeech[2]), LEGEND_BYE, "<k>");
    }
    if (strcmp(tag, "done") == 0) {
        return speech(sSpeech[3], sizeof(sSpeech[3]), LEGEND_DONE, "<k>");
    }
    if (strcmp(tag, "ask") == 0) {
        /* "<select default cancel width height>" and a row a line, the last one the cancel (B) */
        const char* yes = tr("Awaken it");
        const char* no = tr("Not now");
        const int widest = (int)(strlen(yes) > strlen(no) ? strlen(yes) : strlen(no));
        snprintf(sChoice, sizeof(sChoice), "<select 0 1 %d 70>\n%s\n%s", 60 + widest * 13 > 400 ? 400 : 60 + widest * 13,
                 yes, no);
        return sChoice;
    }
    if (strcmp(tag, "help") == 0) {
        return tr("Awaken this partner's Legend rank: more HP and a new move.");
    }
    if (strcmp(tag, "helperr") == 0) {
        return tr("Only a partner at Ultra rank can reach Legend rank, and only once.");
    }
    return NULL;
}

/* --- the shimmer --------------------------------------------------------------------------------------------- */

void portLegendColor(unsigned char* r, unsigned char* g, unsigned char* b) {
    /* between a warm gold and a rose violet, about two seconds a swing (a tint on the game's own star) */
    const int t = (int)(VIGetRetraceCount() % 120u);
    const int k = t < 60 ? t : 120 - t; /* 0..60 */
    *r = 255;
    *g = (unsigned char)(200 - k * 90 / 60);
    *b = (unsigned char)(64 + k * 176 / 60);
}

/* --- Merlon ---------------------------------------------------------------------------------------------------- */

static int sPicking;

int portLegendPicking(void) {
    return sPicking;
}

int portLegendCanRaise(int party) {
    PouchData* pouch = pouchGetPtr();
    return party >= 1 && party <= 7 && pouch != NULL && partyChkJoin((PartyId)party) &&
           pouch->partyData[party].techLevel >= 2 && !portLegendRank(party);
}

/* out LW: 1 Merlon offers Legend rank now. On: the setting, Bonetail beaten in the Pit, nobody with Mario who can
 * still go to Super or Ultra (the game's own offer comes first), and a partner at Ultra who isn't Legend yet. */
static USER_FUNC(evt_legend_offer) {
    PouchData* pouch = pouchGetPtr();
    int p, raisable = 0, below = 0, offer = 0;
    (void)isFirstCall;
    if (portLegendOn() && swGet(GSWF_JON_BONETAIL_DEFEATED) && pouch != NULL) {
        for (p = 1; p <= 7; p++) {
            if (!partyChkJoin((PartyId)p)) {
                continue;
            }
            if (pouch->partyData[p].techLevel < 2) {
                below = 1;
            } else if (!portLegendRank(p)) {
                raisable++;
            }
        }
        offer = !below && raisable > 0;
    }
    printf("[legend] Merlon: %s (%d at Ultra to raise)\n", offer ? "offers Legend rank" : "no Legend offer", raisable);
    fflush(stdout);
    evtSetValue(event, event->args[0], offer);
    return EVT_RETURN_DONE;
}

static USER_FUNC(evt_legend_pick_mode) {
    (void)isFirstCall;
    sPicking = evtGetValue(event, event->args[0]) != 0;
    return EVT_RETURN_DONE;
}

/* in: the partner (party id). Pays the price and makes it Legend (the HP refilled to the new most). */
static USER_FUNC(evt_legend_grant) {
    const int party = evtGetValue(event, event->args[0]);
    PouchData* pouch = pouchGetPtr();
    (void)isFirstCall;
    if (pouch != NULL && portLegendCanRaise(party) && pouchGetSuperCoin() >= PORT_LEGEND_PRICE) {
        pouchSetSuperCoin((s16)(pouchGetSuperCoin() - PORT_LEGEND_PRICE));
        portLegendSetRank(party, 3);
        pouchRevisePartyParam();
        pouch->partyData[party].currentHP = pouch->partyData[party].maximumHP;
        portLookHpHeal(party); /* (the place's other looks too: port/look_hp.h) */
        printf("[legend] Merlon: partner %d made Legend rank, max HP %d, Shine Sprites left %d\n", party,
               (int)pouch->partyData[party].maximumHP, (int)pouchGetSuperCoin());
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* (from Merlon's talk, rels/gor/src/gor_02.c: LW(0) as port/include/port/legend_rank.h says) */
EVT_BEGIN(portLegendMerlon)
    CALL(evt_legend_offer, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_msg_print, 0, STRING("pc_legend_offer"), 0, STRING("me"))
    CALL(evt_pouch_get_supercoin, LW(2))
    IF_INT_LESS(LW(2), PORT_LEGEND_PRICE)
        CALL(evt_msg_print_add, 0, STRING("pc_legend_short"))
        SET_VALUE(LW(0), 1)
        RETURN
    END_IF
    CALL(evt_msg_select, 0, STRING("pc_legend_ask"))
    CALL(evt_msg_continue)
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(evt_msg_print, 0, STRING("pc_legend_bye"), 0, STRING("me"))
        SET_VALUE(LW(0), 1)
        RETURN
    END_IF
    // Merlon's partner list, its rows the partners at Ultra who aren't Legend yet (winmgr.c)
    CALL(evt_party_set_dir_pos, 0, -362, -200)
    CALL(evt_legend_pick_mode, 1)
    CALL(evt_win_other_select, 6)
    CALL(evt_legend_pick_mode, 0)
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_msg_print, 0, STRING("pc_legend_bye"), 0, STRING("me"))
        SET_VALUE(LW(0), 1)
        RETURN
    END_IF
    // the one picked comes out, as for the game's rank-up
    CALL(evt_mario_get_party, LW(8))
    IF_INT_NOT_EQUAL(LW(1), LW(8))
        CALL(evt_mario_goodbye_party, 0)
        CALL(evt_mario_hello_party, 0, LW(1))
        CALL(evt_party_stop, 0)
    END_IF
    CALL(evt_legend_grant, LW(1))
    SET_VALUE(LW(0), 2)
    RETURN
EVT_END()

/* --- Bonetail's hoard ------------------------------------------------------------------------------------------- */

/* The game has 42 Shine Sprites and its Super and Ultra ranks cost exactly 42, so by Merlon's Legend offer none
 * are left for his price: Bonetail's first fall gives PORT_LEGEND_PRICE, and so does every
 * later trip down the Pit that reaches floor 100. The flag PORT_GSWF_LEGEND_FIRST (party id 0's, unused by the
 * ranks): this trip's hoard taken, cleared by any floor below 100 (a new trip). */
#define HOARD_TAKEN PORT_GSWF_LEGEND_FIRST

/* out LW: 1 the hoard is given now (marked taken first: a reload on floor 100 doesn't give it twice) */
static USER_FUNC(evt_legend_hoard_check) {
    const int give = portLegendOn() && !swGet(HOARD_TAKEN);
    (void)isFirstCall;
    if (give) {
        swSet(HOARD_TAKEN);
    }
    printf("[legend] Bonetail's hoard: %s (Shine Sprites %d)\n",
           give ? "given" : portLegendOn() ? "already taken this trip" : "Legend rank off", (int)pouchGetSuperCoin());
    fflush(stdout);
    evtSetValue(event, event->args[0], give);
    return EVT_RETURN_DONE;
}

/* blocks until Mario is the player's again (a later trip: he is still dropping into the room) */
static USER_FUNC(evt_legend_hoard_wait) {
    (void)event;
    (void)isFirstCall;
    return marioChkKey() ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

static USER_FUNC(evt_legend_hoard_done) {
    (void)event;
    (void)isFirstCall;
    printf("[legend] Bonetail's hoard: Shine Sprites now %d\n", (int)pouchGetSuperCoin());
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the floor's setup; a floor below 100 starts a new trip */
static USER_FUNC(evt_legend_pit_floor) {
    (void)event;
    (void)isFirstCall;
    if (swByteGet(GSW_JON_FLOOR) + 1 < 100 && swGet(HOARD_TAKEN)) {
        swClear(HOARD_TAKEN);
    }
    return EVT_RETURN_DONE;
}

EVT_BEGIN(portLegendPitFloor)
    CALL(evt_legend_pit_floor)
    RETURN
EVT_END()

/* each Shine Sprite the game's own item get (held up, "You got a Shine Sprite!", counted by its pickup) */
EVT_BEGIN(portLegendHoard)
    CALL(evt_legend_hoard_wait)
    CALL(evt_legend_hoard_check, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_mario_key_onoff, 0)
    LOOP(PORT_LEGEND_PRICE)
        CALL(evt_item_entry, STRING("legend_hoard"), ITEM_SHINE_SPRITE, 0, -1000, 0, ITEM_ENTRY_FIXED_NO_TOUCH, -1, 0)
        CALL(evt_item_get_item, STRING("legend_hoard"))
    END_LOOP
    CALL(evt_legend_hoard_done)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* --- the moves ------------------------------------------------------------------------------------------------- */

static BattleWeapon sMove[8];
static char sName[8][24], sDesc[8][24];
static int sBuilt[8];

/* Yoshi's Stampede names its weapon itself (SET_VALUE(LW(12), PTR(&partyWeapon_YoshiCallGuard))): a copy of the
 * script with the Legend move's weapon in its place */
#define SCRIPT_WORDS 4096
static EvtWord sYoshiScript[SCRIPT_WORDS];

static EvtWord* retarget(EvtWord* script, EvtWord* out, int outWords, const void* from, const void* to) {
    int i = 0, j;
    for (;;) {
        const EvtWord w = script[i];
        const int op = (int)(w & 0xFFFF);
        const int argc = (int)((w >> 16) & 0xFFFF);
        if (i + 1 + argc > outWords) {
            return script; /* (too long: the game's own, on its own weapon) */
        }
        out[i] = w;
        for (j = 1; j <= argc; j++) {
            out[i + j] = script[i + j] == (EvtWord)from ? (EvtWord)to : script[i + j];
        }
        i += 1 + argc;
        if (op == OPCODE_END_SCRIPT) {
            return out;
        }
    }
}

extern EvtWord legend_goombella_event[];
extern EvtWord legend_koops_event[];
extern EvtWord legend_flurrie_event[];
extern EvtWord legend_mowz_event[];

static BattleWeapon* build(int party) {
    BattleWeapon* w = &sMove[party];
    if (sBuilt[party]) {
        return w;
    }
    switch (party) {
        case 1: /* Goombella: Multibonk on every enemy (no ceiling), each bonk its full power */
            *w = partyWeapon_ChristineRenzokuAttack;
            w->targetClassFlags = (w->targetClassFlags & ~TARGET_CLASS_SINGLE) | TARGET_CLASS_MAIN_PARTS |
                                  TARGET_CLASS_MULTIPLE;
            w->special &= ~SPECIAL_DIMINISHING_BY_HIT;
            w->baseFpCost = 5;
            w->attackEvtScript = legend_goombella_event;
            break;
        case 2: /* Koops: Shell Shield, the shell regrowing */
            *w = partyWeapon_NokotarouKouraGuard;
            w->baseFpCost = 6;
            w->attackEvtScript = legend_koops_event;
            break;
        case 3: /* Bobbery: Bob-ombast through Defense */
            *w = partyWeapon_SandersSuperBombAttack;
            w->special |= SPECIAL_PIERCES_DEFENSE;
            w->baseFpCost = 11;
            break;
        case 4: /* Yoshi: Stampede with Dizzy */
            *w = partyWeapon_YoshiCallGuard;
            w->dizzyChance = 10;
            w->dizzyTime = 2;
            w->baseFpCost = 8;
            w->attackEvtScript = retarget(partyYoshiAttack_CallGuard, sYoshiScript, SCRIPT_WORDS,
                                          &partyWeapon_YoshiCallGuard, w);
            break;
        case 5: /* Flurrie: Lip Lock, Mario regains the drain */
            *w = partyWeapon_ClaudaPredationAttack;
            w->baseFpCost = 5;
            w->attackEvtScript = legend_flurrie_event;
            break;
        case 6: /* Vivian: Fiery Jinx with Attack down */
            *w = partyWeapon_VivianMagicalPowder;
            w->atkChangeChance = 100;
            w->atkChangeTime = 2;
            w->atkChangeStrength = -1;
            w->baseFpCost = 8;
            break;
        case 7: /* Ms. Mowz: Smooch with FP */
            *w = partyWeapon_ChuchurinaKiss;
            w->baseFpCost = 11;
            w->attackEvtScript = legend_mowz_event;
            break;
        default:
            return NULL;
    }
    snprintf(sName[party], sizeof(sName[party]), "pc_legend_name_%d", party);
    snprintf(sDesc[party], sizeof(sDesc[party]), "pc_legend_desc_%d", party);
    w->name = sName[party];
    w->description = sDesc[party];
    sBuilt[party] = 1;
    return w;
}

BattleWeapon* portLegendWeapon(int party) {
    return party >= 1 && party <= 7 ? build(party) : NULL;
}

#define WEAPON_SLOTS ((int)(sizeof(((BattleCommand*)0)->weapon) / sizeof(((BattleCommand*)0)->weapon[0])))

void portLegendAddWeapons(BattleCommand* cmd, int type, int* num) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor;
    BattleCommandWeapon* e;
    BattleWeapon* w;
    int party;
    if (cmd == NULL || num == NULL || wp == NULL || type != 6 || *num >= WEAPON_SLOTS) {
        return;
    }
    actor = BattleGetUnitPtr(wp, wp->activeUnitId);
    if (actor == NULL || actor->currentKind < TYPE_PARTNER_MIN || actor->currentKind >= TYPE_PARTNER_MAX) {
        return;
    }
    party = BattleTransPartyId(actor->currentKind);
    /* (a Paper Mario 64 partner in that partner's place has moves of its own) */
    if (!portLegendRank(party) || portPm64PartnerOn(party) != 0 || (w = portLegendWeapon(party)) == NULL) {
        return;
    }
    e = &cmd->weapon[*num];
    e->weapon = w;
    e->enabled = 0;
    e->disableReason = 0;
    e->index = -1;
    e->itemId = 0;
    e->icon = w->icon;
    e->name = msgSearch(w->name);
    (*num)++;
}

/* --- the moves' steps ------------------------------------------------------------------------------------------ */

/* heals unit by n with the game's recovery display (fp: FP, the flowers; else HP, the hearts) */
static void heal(BattleUnit* unit, int n, int fp) {
    f32 x, y, z;
    if (unit == NULL || n <= 0) {
        return;
    }
    if (fp) {
        BtlUnit_RecoverFp(unit, n);
    } else if (!(unit->attributeFlags & UNIT_ATTR_HP_LOCKED)) {
        unit->hpGauge.prevHp = unit->currentHp;
        BtlUnit_RecoverHp(unit, n);
        unit->hpGauge.targetHp = unit->currentHp;
        unit->hpGauge.drainTimer = unit->hpGauge.drainLength;
        unit->hpGauge.visibleTimer = unit->hpGauge.visibleLength;
        unit->hpGauge.flags |= HP_GAUGE_FADE_OUT;
    }
    BtlUnit_GetPartsWorldPos(BtlUnit_GetPartsPtr(unit, BtlUnit_GetBodyPartsId(unit)), &x, &y, &z);
    y += unit->sizeMultiplier * (BtlUnit_GetHeight(unit) + 5);
    effRecoveryEntry(fp ? 1 : 0, n, x, y, z);
}

/* Koops: the shell over Mario regrows (the game's HP Regen status on it: 1 HP at each turn's start, 5 turns) */
static USER_FUNC(legend_shell_regrow) {
    BattleWork* wp = _battleWorkPointer;
    int i, n = 0;
    (void)isFirstCall;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        if (u != NULL && u->kindParams == &unit_koura && u->currentHp > 0) {
            BtlUnit_SetStatus(u, STATUS_HP_REGEN, 5, 1);
            n++;
        }
    }
    printf("[legend] Ever Shell: %d shell%s regrowing\n", n, n == 1 ? "" : "s");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* Flurrie: in, the target (LW(3), its unit index); after Lip Lock, Mario regains the HP it lost */
static USER_FUNC(legend_share_drain) {
    BattleWork* wp = _battleWorkPointer;
    const int idx = evtGetValue(event, event->args[0]);
    BattleUnit* target = wp != NULL && idx >= 0 && idx < BATTLE_UNIT_MAX ? wp->units[idx] : NULL;
    BattleUnit* mario = wp != NULL ? BattleGetMarioPtr(wp) : NULL;
    const int n = target != NULL ? target->hpDamageTaken : 0;
    (void)isFirstCall;
    if (mario != NULL && mario->currentHp > 0) {
        heal(mario, n, 0);
    }
    printf("[legend] Kiss of Life: Mario regains %d HP\n", n > 0 ? n : 0);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* Ms. Mowz: after Smooch, Mario's FP up by half the HP it healed (the command's gauge level, at least 1) */
static USER_FUNC(legend_smooch_fp) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* mario = wp != NULL ? BattleGetMarioPtr(wp) : NULL;
    const int hp = wp != NULL ? wp->actionCommands.outputParams[2] : 0;
    const int n = hp > 0 ? (hp + 1) / 2 : 0;
    (void)isFirstCall;
    if (mario != NULL && mario->currentHp > 0) {
        heal(mario, n, 1);
    }
    printf("[legend] Sweet Smooch: %d FP\n", n);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

EVT_BEGIN(legend_koops_event)
    CALL_CHILD(partyNokotarouAttack_KouraGuard)
    CALL(legend_shell_regrow)
    RETURN
EVT_END()

EVT_BEGIN(legend_flurrie_event)
    // (the target: Lip Lock's LW(3) too, whether or not a child's words come back)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    CALL_CHILD(partyClaudaAttack_PredationAttack)
    CALL(legend_share_drain, LW(3))
    RETURN
EVT_END()

EVT_BEGIN(legend_mowz_event)
    CALL_CHILD(partyChuchurinaAttack_Kiss)
    CALL(legend_smooch_fp)
    RETURN
EVT_END()

/* Goombella's Bonk Parade: her Multibonk's run-up, jump and press, then on from one enemy to the next as Mario's
 * Multibounce goes; each bonk hits at full power, a missed press is the last one */
EVT_BEGIN(legend_goombella_event)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.69921875f))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(evt_btl_camera_off_posoffset_manual, 0)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    CALL(btlevtcmd_ac_timing_flag_onoff, 1, 2)
    // the run-up and her crouch
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(3.0f))
    CALL(btlevtcmd_GetTakeoffPosition, BTL_UNIT_SELF, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("PKR_A_2B"))
    WAIT_FRAMES(10)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_StartAC, 1)
    SET_VALUE(LW(10), 0)
    // each bonk: can this enemy be jumped on?
    LABEL(10)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    SWITCH(LW(5))
        CASE_OR_EQUAL(2)
        CASE_OR_EQUAL(3)
        CASE_OR_EQUAL(6)
        CASE_OR_EQUAL(4)
        CASE_END
        CASE_EQUAL(1)
        CASE_DEFAULT
        WAIT_MS(1000)
    END_SWITCH
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("PKR_J_1A"))
    BEGIN_INLINE_EVENT
        WAIT_FRAMES(15)
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BTL_KURI_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    END_INLINE_EVENT
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 5)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    SET_VALUE(LW(8), 36)
    CALL(btlevtcmd_MarioJumpParam, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(8))
    CALL(btlevtcmd_MarioJumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(8), 0, 0)
    // she can't hit it: its dodge, she bounces off behind it and runs home
    IF_INT_NOT_EQUAL(LW(5), 1)
        IF_INT_EQUAL(LW(5), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(5), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(5), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        CALL(btlevtcmd_StopAC)
        CALL(btlevtcmd_JumpContinue, BTL_UNIT_SELF)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("PKR_S_1"))
        CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.69921875f))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_MoveDirectionAdd, BTL_UNIT_SELF, LW(0), 30)
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 20, -1)
        CALL(btlevtcmd_MoveDirectionAdd, BTL_UNIT_SELF, LW(0), 20)
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 10, -1)
        WAIT_MS(500)
        GOTO(95)
    END_IF
    // the press as she lands
    CALL(btlevtcmd_ac_timing_flag_onoff, 1, 1)
    CALL(btlevtcmd_ac_timing_get_success_frame, LW(0))
    DIVIDE(LW(0), 2)
    WAIT_FRAMES(LW(0))
    CALL(btlevtcmd_ac_timing_flag_onoff, 0, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_CLEAR(LW(6), 2)
        // missed: this bonk is the last
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
        IF_INT_EQUAL(LW(10), 0)
            CALL(btlevtcmd_AudienceDeclareACResult, LW(0), -1)
        ELSE
            SET_VALUE(LW(6), LW(10))
            SUBTRACT(LW(6), 1)
            CALL(btlevtcmd_GetResultPrizeLv, LW(3), LW(6), LW(6))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(0), LW(6))
        END_IF
        GOTO(90)
    END_IF
    // in time: the bonk with the rating, then on to the next enemy
    CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    CALL(btlevtcmd_GetResultPrizeLv, LW(3), LW(10), LW(6))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        BEGIN_INLINE_EVENT
            CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
            CALL(evt_btl_camera_set_zoom, 0, 200)
            WAIT_FRAMES(10)
            CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
            CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
            CALL(evt_btl_camera_set_zoom, 0, 250)
        END_INLINE_EVENT
        ADD(LW(10), 1)
        CALL(btlevtcmd_StartAC, 0)
        GOTO(10)
    END_IF
    // every enemy bonked
    CALL(btlevtcmd_GetResultPrizeLv, LW(3), LW(10), LW(6))
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AudienceDeclareACResult, LW(0), LW(6))
    // she straightens out and bounces back down in three hops
    LABEL(90)
    CALL(btlevtcmd_StopAC)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.69921875f))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 60)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, -1)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5996094f))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 20)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 12, -1)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 8)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 8, -1)
    // the audience's AP; she runs back to her place
    LABEL(95)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_WALK)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* --- tests ----------------------------------------------------------------------------------------------------- */

void portLegendTraceStart(int setAll) {
    PouchData* pouch = pouchGetPtr();
    const char* log = getenv("TTYD_LEGEND_LOG");
    int p;
    if (pouch == NULL || (!setAll && (log == NULL || log[0] == '0'))) {
        return;
    }
    for (p = 1; p <= 7 && setAll; p++) {
        portLegendSetRank(p, 3);
    }
    pouchRevisePartyParam();
    for (p = 1; p <= 7; p++) {
        if (setAll) {
            pouch->partyData[p].currentHP = pouch->partyData[p].maximumHP;
            portLookHpHeal(p);
        }
        printf("[legend] partner %d: rank %d, Legend %d (flag %d), max HP %d\n", p, (int)pouch->partyData[p].techLevel,
               portLegendRank(p), swGet(flagOf(p)) ? 1 : 0, (int)pouch->partyData[p].maximumHP);
    }
    printf("[legend] setting %d, on %d\n", setting(), portLegendOn());
    fflush(stdout);
}
