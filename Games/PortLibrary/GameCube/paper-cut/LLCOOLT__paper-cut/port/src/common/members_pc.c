/* Standalone members (port/include/port/members.h): PM64 partners (8..15) and Pixls (16..28)
 * as party members of their own, riding their TTYD engine (1..7) underneath. */
#include "port/members.h"

#include "port/mod_host.h"
#include "port/ap_native.h"
#include "port/gameplus.h"
#include "port/look_hp.h"
#include "port/players.h"
#include "port/pm64.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/spm_bosses.h"
#include "port/superluigi.h"
#include "port/superluigi_lang.h" /* portSlSetMessage (portMemberNameTag without the mod host) */
#include "port/tr.h"
#include "port/statesync.h"

#include <stdio.h>
#include <string.h>

#include "driver/msgdrv.h"
#include "icon_ids.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "battle/battle_unit.h" /* a member's unit kind: its name (portMemberUnitSetup) */
#include "port/registry_full.h"

extern s16 _party_max_hp_table[9][4];

enum {
    GSW_WORN = PORT_GSW_PM64_FIRST + 1,   /* 2012..2018: 0 TTYD, 1..8 PM64 p, 9..21 Pixl v-8, 22..27 Luigi's v-21 */
    GSW_MET_OLD = PORT_GSW_PM64_FIRST,    /* 2011: legacy PM64 told bits */
    GSW_STANDIN = PORT_GSW_PM64_FIRST + 8, /* 2019: b0 Bow told, b7 Mowz-slot stand-in */
    PM64_STANDIN_BIT = 0x80,
    MOWZ_ENGINE = 7,
};

_Static_assert(PORT_GSW_PM64_LAST - PORT_GSW_PM64_FIRST + 1 >= 9, "PM64 GSW range");
/* members 1..28 in the old ranges, Luigi's partners (29..34) in GSWF LUIGI_PARTNERS: the old ranges are full and their
   neighbours taken (7092 PIXL_JOIN_SEEN), so they are never widened (memberJoinedFlag, memberRankFlag) */
enum {
    LUIGI_JOINED = PORT_GSWF_LUIGI_PARTNERS_FIRST,       /* 7241 + f - 1 */
    LUIGI_RANK = PORT_GSWF_LUIGI_PARTNERS_FIRST + 6,     /* 7247 + 2(f - 1): Super, + 1 Ultra */
    LUIGI_OFFERED = PORT_GSWF_LUIGI_PARTNERS_FIRST + 18, /* 7259 + f - 1 */
    LUIGI_READY_TOLD = PORT_GSWF_LUIGI_PARTNERS_FIRST + 24, /* 7265 */
    LUIGI_MEMBERS = PORT_MEMBER_COUNT - PORT_MEMBER_LUIGI_FIRST,
};
_Static_assert(PORT_GSWF_MEMBER_JOINED_LAST - PORT_GSWF_MEMBER_JOINED_FIRST + 1 == PORT_MEMBER_LUIGI_FIRST - 1,
               "MEMBER_JOINED bits: members 1..28");
_Static_assert(PORT_GSWF_MEMBER_RANK_LAST - PORT_GSWF_MEMBER_RANK_FIRST + 1 == (PORT_MEMBER_LUIGI_FIRST - 1) * 2,
               "MEMBER_RANK thermometer bits: members 1..28");
_Static_assert(LUIGI_MEMBERS == PORT_SL_FRIENDS - 1, "one member a Luigi's partner");
_Static_assert(LUIGI_RANK == 7247 && LUIGI_OFFERED == 7259 && LUIGI_READY_TOLD == 7265, "LUIGI_PARTNERS layout");
_Static_assert(LUIGI_READY_TOLD <= PORT_GSWF_LUIGI_PARTNERS_LAST, "LUIGI_PARTNERS range");
_Static_assert(PORT_GSWF_SUPER_BLOCKS_LAST - PORT_GSWF_SUPER_BLOCKS_FIRST + 1 == 16, "SUPER_BLOCKS bits");

static const signed char kPm64Engine[9] = {0, 1, 2, 3, 4, 7, 6, 5, 6};
static const signed char kPixlEngine[14] = {0, 1, 2, 3, 6, 3, 4, 5, 6, 7, 2, 4, 5, 1};
/* Luigi's partners' engines (the host whose field job each does): Blooey 1, Jerry 3, Torque 2, Hayzee 5, Screamy 6,
   Patty 4 */
static const signed char kLuigiEngine[PORT_SL_FRIENDS] = {0, 1, 3, 2, 5, 6, 4};

/* member m's joined flag, -1 none (1..7: the pouch's) */
static int memberJoinedFlag(int m) {
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_LUIGI_FIRST) {
        return PORT_GSWF_MEMBER_JOINED_FIRST + m - 1;
    }
    if (m >= PORT_MEMBER_LUIGI_FIRST && m < PORT_MEMBER_COUNT) {
        return LUIGI_JOINED + m - PORT_MEMBER_LUIGI_FIRST;
    }
    return -1;
}

/* member m's rank thermometer's first flag (Super; + 1 Ultra), -1 none */
static int memberRankFlag(int m) {
    if (m >= 1 && m < PORT_MEMBER_LUIGI_FIRST) {
        return PORT_GSWF_MEMBER_RANK_FIRST + 2 * (m - 1);
    }
    if (m >= PORT_MEMBER_LUIGI_FIRST && m < PORT_MEMBER_COUNT) {
        return LUIGI_RANK + 2 * (m - PORT_MEMBER_LUIGI_FIRST);
    }
    return -1;
}

static const char* const kTtydNames[8] = {
    "", "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian", "Ms. Mowz",
};
static const char* const kTtydMsgKeys[8] = {
    NULL,
    "btl_cmd_pt_christine",
    "btl_cmd_pt_nokotarou",
    "btl_cmd_pt_sanders",
    "btl_cmd_pt_yoshi",
    "btl_cmd_pt_clauda",
    "btl_cmd_pt_vivian",
    "btl_cmd_pt_chuchurina",
};

/* Luigi's partners' names (English; the lang tables carry each language's) */
static const char* const kLuigiNames[PORT_SL_FRIENDS] = {
    "", "Blooey", "Jerry", "Torque", "Hayzee", "Screamy", "Patty",
};

static const char* luigiName(int f) {
    return f >= 1 && f < PORT_SL_FRIENDS ? kLuigiNames[f] : "";
}

static short sMaxHp[PORT_MEMBER_COUNT][3];
static unsigned char sMaxHpSet[PORT_MEMBER_COUNT];
static int sDefense[PORT_MEMBER_COUNT];
static const struct BattleUnitSetup* sUnitSetup[PORT_MEMBER_COUNT];

typedef struct {
    int first;
    int last;
    PortMemberMovesFn fn;
} MovesReg;
static MovesReg sMovesReg[4];
static int sMovesRegN;

static int sCanonical;
static int sOwnLooks; /* (portMemberOwnLooks) */
static int sSceneHoldEngine;
static char sSceneHoldRoom[16];

static void ensureUnits(void) {
    static int sDone;
    if (!sDone) {
        sDone = 1;
        portPm64UnitsInit();
        portPixlUnitsInit();
    }
}

int portMemberOfPm64(int p) {
    return (p >= 1 && p <= 8) ? (PORT_MEMBER_PM64_FIRST + p - 1) : PORT_MEMBER_NONE;
}

int portMemberPm64(int m) {
    return (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_PIXL_FIRST) ? (m - PORT_MEMBER_PM64_FIRST + 1) : 0;
}

int portMemberOfPixl(int i) {
    return (i >= 1 && i <= 13) ? (PORT_MEMBER_PIXL_FIRST + i - 1) : PORT_MEMBER_NONE;
}

int portMemberPixl(int m) {
    return (m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST) ? (m - PORT_MEMBER_PIXL_FIRST + 1) : 0;
}

int portMemberOfLuigi(int friendId) {
    return (friendId >= 1 && friendId < PORT_SL_FRIENDS) ? (PORT_MEMBER_LUIGI_FIRST + friendId - 1) : PORT_MEMBER_NONE;
}

int portMemberLuigi(int m) {
    return (m >= PORT_MEMBER_LUIGI_FIRST && m < PORT_MEMBER_COUNT) ? (m - PORT_MEMBER_LUIGI_FIRST + 1) : 0;
}

int portMemberEngine(int m) {
    if (m >= 1 && m <= 7) {
        return m;
    }
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_PIXL_FIRST) {
        return kPm64Engine[m - PORT_MEMBER_PM64_FIRST + 1];
    }
    if (m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST) {
        return kPixlEngine[m - PORT_MEMBER_PIXL_FIRST + 1];
    }
    if (m >= PORT_MEMBER_LUIGI_FIRST && m < PORT_MEMBER_COUNT) {
        return kLuigiEngine[portMemberLuigi(m)];
    }
    return 0;
}

int portMemberStandIn(int engine) {
    if (engine != MOWZ_ENGINE || gp == NULL) {
        return 0;
    }
    return (gp->gsw[GSW_STANDIN] & PM64_STANDIN_BIT) != 0;
}

void portMemberPartyJoined(int engine) {
    if (gp == NULL) {
        return;
    }
    if (engine == MOWZ_ENGINE && portMemberStandIn(MOWZ_ENGINE) && !portPm64JoinHeld()) {
        gp->gsw[GSW_STANDIN] &= (u8)~PM64_STANDIN_BIT;
        printf("[member] Ms. Mowz joined: her slot is hers\n");
        fflush(stdout);
    }
}

int portMemberEngineUsable(int engine) {
    const PouchData* pouch = pouchGetPtr();
    unsigned flags;
    if (engine < 1 || engine > 7 || pouch == NULL) {
        return 0;
    }
    flags = pouch->partyData[engine].flags;
    return (flags & POUCH_PARTY_FLAG_JOINED) != 0 && (flags & POUCH_PARTY_FLAG_AWAY) == 0;
}

int portMemberJoined(int m) {
    const PouchData* pouch = pouchGetPtr();
    if (m <= 0 || m >= PORT_MEMBER_COUNT || gp == NULL) {
        return 0;
    }
    if (m <= 7) {
        if (pouch == NULL) {
            return 0;
        }
        return (pouch->partyData[m].flags & POUCH_PARTY_FLAG_JOINED) != 0 && !portMemberStandIn(m);
    }
    return swGet(memberJoinedFlag(m)) != 0;
}

void portMemberSetJoined(int m) {
    const int flag = memberJoinedFlag(m);
    if (flag >= 0 && gp != NULL) {
        swSet(flag);
    }
}

int portMemberAvailable(int m) {
    int engine;
    if (m <= 0 || m >= PORT_MEMBER_COUNT || gp == NULL || pouchGetPtr() == NULL) {
        return 0;
    }
    engine = portMemberEngine(m);
    if (m >= PORT_MEMBER_LUIGI_FIRST) {
        /* Luigi's partners join regardless of their hosts:
           the engine carries him while the host's own pouch place stays unjoined (mario_party.c
           portLuigiEngineCarried); only a host away for the story keeps him in too */
        if (!portMemberJoined(m) || (pouchGetPtr()->partyData[engine].flags & POUCH_PARTY_FLAG_AWAY)) {
            return 0;
        }
        /* (a Paper Cut Archipelago slot's file that gates them: once the slot finds him) */
        return portLuigiPartnersSetting() > 0 && !portReplayActive() &&
               !portPcApLocked(PORT_PCAP_LUIGI, portMemberLuigi(m));
    }
    if (!portMemberEngineUsable(engine)) {
        return 0;
    }
    if (m <= 7) {
        return !portMemberStandIn(m);
    }
    if (!portMemberJoined(m)) {
        return 0;
    }
    if (m < PORT_MEMBER_PIXL_FIRST) {
        const int p = portMemberPm64(m);
        return portPm64PartnersActive() && !portPcApLocked(PORT_PCAP_PM64, p);
    }
    {
        const int i = portMemberPixl(m);
        return portSpmPixlPartyOn() && !portReplayActive() && !portPcApLocked(PORT_PCAP_PIXL, i);
    }
}

const char* portMemberUnavailableReason(int m) {
    const PouchData* pouch = pouchGetPtr();
    int engine;
    if (m <= 0 || m >= PORT_MEMBER_COUNT || pouch == NULL) {
        return "Not here yet";
    }
    engine = portMemberEngine(m);
    if (pouch->partyData[engine].flags & POUCH_PARTY_FLAG_AWAY) {
        return "Away for now";
    }
    if (m >= PORT_MEMBER_LUIGI_FIRST) {
        return portMemberJoined(m) ? NULL : "Not here yet"; /* (his host needn't have joined: sec. 1.3a) */
    }
    if (!(pouch->partyData[engine].flags & POUCH_PARTY_FLAG_JOINED)) {
        return "Not here yet";
    }
    if (m <= 7 && portMemberStandIn(m)) {
        return "Not here yet";
    }
    return NULL;
}

int portMemberRank(int m) {
    int base;
    if (m <= 0 || m >= PORT_MEMBER_COUNT || gp == NULL) {
        return 0;
    }
    base = memberRankFlag(m);
    if (swGet(base + 1)) {
        return 2;
    }
    if (swGet(base)) {
        return 1;
    }
    if (m <= 7) {
        const PouchData* pouch = pouchGetPtr();
        if (pouch != NULL && (pouch->partyData[m].flags & POUCH_PARTY_FLAG_JOINED) && !portMemberStandIn(m)) {
            int lv = pouch->partyData[m].techLevel;
            return lv < 0 ? 0 : lv > 2 ? 2 : lv;
        }
    }
    return 0;
}

void portMemberSetRank(int m, int rank) {
    int base, engine;
    PouchData* pouch = pouchGetPtr();
    if (m <= 0 || m >= PORT_MEMBER_COUNT || gp == NULL) {
        return;
    }
    if (rank < 0) {
        rank = 0;
    }
    if (rank > 2) {
        rank = 2;
    }
    base = memberRankFlag(m);
    if (rank >= 1) {
        swSet(base);
    } else {
        swClear(base);
    }
    if (rank >= 2) {
        swSet(base + 1);
    } else {
        swClear(base + 1);
    }
    engine = portMemberEngine(m);
    if (pouch != NULL && engine >= 1 && engine <= 7 && portMemberWorn(engine) == m) {
        pouch->partyData[engine].HPLevel = (s16)rank;
        pouch->partyData[engine].attackLevel = (s16)rank;
        pouch->partyData[engine].techLevel = (s16)rank;
        pouchRevisePartyParam();
        pouch->partyData[engine].currentHP = pouch->partyData[engine].maximumHP;
    } else if (pouch != NULL) {
        /* parked in its look_hp record: topped up to its new max HP */
        portLookHpTopUp(m, portMemberMaxHp(m, rank) + pouchEquipCheckBadge(ITEM_HP_PLUS_P) * 5);
    }
}

/* raise m's rank thermometer to rank, never lower, touching nothing else (the migration: no heal, no pouch write) */
static void raiseRankFlags(int m, int rank) {
    const int base = memberRankFlag(m);
    if (base < 0 || rank <= portMemberRank(m)) {
        return;
    }
    if (rank >= 1) {
        swSet(base);
    }
    if (rank >= 2) {
        swSet(base + 1);
    }
}

void portMemberSceneHold(int engine) {
    if (engine < 1 || engine > 7 || gp == NULL) {
        return;
    }
    sSceneHoldEngine = engine;
    snprintf(sSceneHoldRoom, sizeof(sSceneHoldRoom), "%s", gp->currentMapName);
}

int portMemberSceneHeld(int engine) {
    if (sSceneHoldEngine != 0 && gp != NULL && strcmp(sSceneHoldRoom, gp->currentMapName) != 0 && marioChkCtrl()) {
        sSceneHoldEngine = 0;
    }
    return engine >= 1 && engine <= 7 && sSceneHoldEngine == engine;
}

int portMemberOwnLooks(int on) {
    const int was = sOwnLooks;
    sOwnLooks = on ? 1 : 0;
    return was;
}

int portMemberOwnLooksOn(void) {
    return sOwnLooks;
}

int portMemberWorn(int engine) {
    int v, m;
    if (engine < 1 || engine > 7 || gp == NULL) {
        return 0;
    }
    if (sCanonical || sOwnLooks || portMemberSceneHeld(engine)) {
        return engine;
    }
    v = gp->gsw[GSW_WORN + engine - 1];
    if (v >= 1 && v <= 8) {
        m = portMemberOfPm64(v);
        if (portMemberEngine(m) == engine && portMemberAvailable(m)) {
            return m;
        }
    } else if (v >= 9 && v <= 8 + PORT_SPM_PIXLS) {
        m = portMemberOfPixl(v - 8);
        if (portMemberEngine(m) == engine && portMemberAvailable(m)) {
            return m;
        }
    } else if (v >= PORT_SL_WORN_CODE(1) && v < PORT_SL_WORN_CODE(PORT_SL_FRIENDS)) {
        m = portMemberOfLuigi(v - PORT_SL_WORN_CODE(0));
        if (portMemberEngine(m) == engine && portMemberAvailable(m)) {
            return m;
        }
    }
    if (portMemberStandIn(engine)) {
        if (portMemberAvailable(portMemberOfPm64(PM64_PARTNER_WATT))) {
            return portMemberOfPm64(PM64_PARTNER_WATT);
        }
        if (portMemberAvailable(portMemberOfPixl(9))) { /* Dottie */
            return portMemberOfPixl(9);
        }
    }
    return engine;
}

/* --- a look put on the partner out in the field (a Paper Mario 64 partner or a Pixl on its place, or the partner
 * itself again: the wheel, the quick swap, the Party tab's A, Y and looks row): the game's own switch plays, the
 * partner going in its old look and coming back in the new one (win_main.c 100-102), as a switch between two
 * partners does. Before, only the drawn look changed (playtest 1: "will just swap the sprites"). The worn word is
 * written at once, as ever (the menus show it, the game state stays the wheel's); the old look stays drawn on the
 * partner's party slot until it has gone (portPm64SlotLook, portSpmPixlSlotLook). */
static int sRelookEngine; /* the partner (1..7) to go and come back, 0 none */
static int sRelookOld;    /* the look it had (0 itself, a PM64 partner, PORT_LOOK_PIXL + a Pixl, PORT_LOOK_LUIGI + f) */
static int sRelookSlot = -1;

/* the look the partner's place is drawn in now (the Party tab's own-looks page aside) */
static int relookLook(int engine) {
    const int own = sOwnLooks;
    int m;
    sOwnLooks = 0;
    m = portMemberWorn(engine);
    sOwnLooks = own;
    return m >= PORT_MEMBER_LUIGI_FIRST  ? PORT_LOOK_LUIGI + portMemberLuigi(m)
           : m >= PORT_MEMBER_PIXL_FIRST ? PORT_LOOK_PIXL + portMemberPixl(m)
           : m >= PORT_MEMBER_PM64_FIRST ? portMemberPm64(m)
                                         : 0;
}

/* the partner out with Mario in the field, as engine: its party slot, else -1 */
static int relookOut(int engine) {
    const PartyEntry* party;
    int worn;
    if (engine < 1 || engine > 7 || gp == NULL || gp->inBattle || seqGetSeq() != SEQ_GAME || marioBgmodeChk() ||
        marioGetPtr()->characterId != 0 || portStateSyncCoopHostWorn(engine, &worn) ||
        (party = partyGetPtr(marioGetPartyId())) == NULL || party->currentMemberId != engine) {
        return -1;
    }
    return marioGetPartyId();
}

static void relookSlot(int slot, int look, int on) {
    if (slot < 0 || slot >= PORT_PARTY_SLOTS) {
        return;
    }
    portPm64SlotLook(slot, !on ? 0 : look > 0 && look < PORT_LOOK_PIXL ? look : -1);
    portSpmPixlSlotLook(slot, !on ? 0 : look > PORT_LOOK_PIXL && look < PORT_LOOK_LUIGI ? look - PORT_LOOK_PIXL : -1);
    portLuigiSlotLook(slot, !on ? 0 : look > PORT_LOOK_LUIGI ? look - PORT_LOOK_LUIGI : -1);
}

static void relookClear(const char* why) {
    if (sRelookEngine == 0) {
        return;
    }
    printf("[pswap] partner %d: %s\n", sRelookEngine, why);
    fflush(stdout);
    relookSlot(sRelookSlot, 0, 0);
    sRelookEngine = 0;
    sRelookSlot = -1;
}

int portMemberRelookBefore(int engine) {
    return relookOut(engine) >= 0 ? relookLook(engine) : -1;
}

void portMemberRelookAfter(int engine, int before) {
    const int slot = before >= 0 ? relookOut(engine) : -1;
    int now;
    if (slot < 0) {
        return;
    }
    now = relookLook(engine);
    if (sRelookEngine == engine) {
        if (now == sRelookOld) {
            relookClear("its old look again before it went: it stays"); /* (the Party tab's Y round to it) */
        }
        return;
    }
    if (now == before) {
        return;
    }
    if (sRelookEngine != 0) {
        relookClear("another partner's look changed first");
    }
    sRelookEngine = engine;
    sRelookOld = before;
    sRelookSlot = slot;
    relookSlot(slot, before, 1);
    printf("[pswap] partner %d's look %d -> %d while out: it goes in the old and comes back in the new\n",
           engine, before, now);
    fflush(stdout);
}

int portMemberRelookWanted(int current) {
    if (sRelookEngine != 0 && relookOut(sRelookEngine) < 0) {
        relookClear("not out any more: no switch");
    }
    return sRelookEngine != 0 && sRelookEngine == current;
}

int portMemberRelookHeld(int* slot) {
    if (sRelookEngine != 0 && relookOut(sRelookEngine) != sRelookSlot) {
        relookClear("gone (or a battle, a scene): the hold ends");
    }
    if (sRelookEngine == 0) {
        return 0;
    }
    *slot = sRelookSlot;
    return sRelookOld > 0 ? sRelookOld : -1;
}

void portMemberRelookDone(void) {
    relookClear("comes back in its new look");
}

void portMemberWear(int m) {
    int engine, before;
    u8 code = 0;
    if (m <= 0 || m >= PORT_MEMBER_COUNT || gp == NULL) {
        return;
    }
    engine = portMemberEngine(m);
    if (engine < 1 || engine > 7) {
        return;
    }
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_PIXL_FIRST) {
        code = (u8)portMemberPm64(m);
    } else if (m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST) {
        code = (u8)(8 + portMemberPixl(m));
    } else if (m >= PORT_MEMBER_LUIGI_FIRST) {
        code = (u8)PORT_SL_WORN_CODE(portMemberLuigi(m));
    }
    before = portMemberRelookBefore(engine);
    gp->gsw[GSW_WORN + engine - 1] = code;
    portMemberRelookAfter(engine, before);
    portLookHpSync(gp->inBattle ? 1 : 0);
    pouchRevisePartyParam();
}

int portMemberOut(void) {
    const PartyEntry* p = partyGetPtr(marioGetPartyId());
    if (p == NULL || p->currentMemberId < 1 || p->currentMemberId > 7) {
        return PORT_MEMBER_NONE;
    }
    return portMemberWorn(p->currentMemberId);
}

void portMemberWornGet(unsigned char out[8]) {
    int i;
    for (i = 0; i < 8; i++) {
        out[i] = (gp != NULL && i < 7) ? gp->gsw[GSW_WORN + i] : 0;
    }
}

void portMemberWornSet(const unsigned char in[8]) {
    int i;
    if (gp == NULL) {
        return;
    }
    for (i = 0; i < 7; i++) {
        gp->gsw[GSW_WORN + i] = in[i];
    }
    portLookHpSync(gp->inBattle ? 1 : 0);
    pouchRevisePartyParam();
}

void portMemberRegisterStats(int m, const short hp[3], int defense) {
    if (m <= 0 || m >= PORT_MEMBER_COUNT) {
        return;
    }
    sMaxHp[m][0] = hp[0];
    sMaxHp[m][1] = hp[1];
    sMaxHp[m][2] = hp[2];
    sMaxHpSet[m] = 1;
    sDefense[m] = defense;
}

int portMemberMaxHp(int m, int rank) {
    ensureUnits();
    if (rank < 0) {
        rank = 0;
    }
    if (rank > 2) {
        rank = 2;
    }
    if (m >= 1 && m < PORT_MEMBER_COUNT && sMaxHpSet[m]) {
        return sMaxHp[m][rank];
    }
    {
        const int engine = portMemberEngine(m);
        if (engine >= 1 && engine <= 7) {
            return _party_max_hp_table[engine][rank];
        }
    }
    return 10;
}

int portMemberDefense(int m) {
    if (m >= 1 && m < PORT_MEMBER_COUNT) {
        return sDefense[m];
    }
    return 0;
}

void portMemberRegisterUnit(int m, const struct BattleUnitSetup* setup) {
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_COUNT) {
        sUnitSetup[m] = setup;
    }
}

const char* portMemberNameTag(int m) {
    static char sTag[PORT_MEMBER_COUNT][24];
    if (m < PORT_MEMBER_PM64_FIRST || m >= PORT_MEMBER_COUNT) {
        return "";
    }
#ifdef PORT_MODS
    if (sTag[m][0] == 0) {
        snprintf(sTag[m], sizeof(sTag[m]), "pc_member_name_%d", m);
    }
    portModsSetMessage(sTag[m], portMemberName(m)); /* (the linked game's name, its language now) */
    return sTag[m];
#else
    /* (no mod host: the name under its tag in the friends' table, which msgSearch also reads; the name itself
       looked up as a tag read "No messages." in the battle log: lp_audience_x_jerry_hei01 on headless) */
    if (sTag[m][0] == 0) {
        snprintf(sTag[m], sizeof(sTag[m]), "pc_member_name_%d", m);
    }
    portSlSetMessage(sTag[m], portMemberName(m));
    return sTag[m];
#endif
}

int portMemberOfUnit(int host, const void* kindParams) {
    int m;
    const int worn = portMemberWorn(host);
    ensureUnits();
    if (kindParams != NULL) {
        for (m = PORT_MEMBER_PM64_FIRST; m < PORT_MEMBER_COUNT; m++) {
            if (sUnitSetup[m] != NULL && (const void*)sUnitSetup[m]->unitKindParams == kindParams) {
                return m;
            }
        }
    }
    if (worn > 7 && worn < PORT_MEMBER_COUNT && sUnitSetup[worn] != NULL) {
        return host;
    }
    return worn;
}

const struct BattleUnitSetup* portMemberUnitSetup(int m) {
    ensureUnits();
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_COUNT) {
        if (sUnitSetup[m] != NULL && sUnitSetup[m]->unitKindParams != NULL) {
            /* (a battle starting with it: the name as the linked game has it now, in the language now; its kind's
               name set again, not only at the units' setup: a relink or a language change since) */
            sUnitSetup[m]->unitKindParams->name = portMemberNameTag(m);
        }
        return sUnitSetup[m];
    }
    return NULL;
}

void portMemberRegisterMoves(int firstMember, int lastMember, PortMemberMovesFn fn) {
    int i;
    for (i = 0; i < sMovesRegN; i++) {
        if (sMovesReg[i].first == firstMember && sMovesReg[i].last == lastMember) {
            sMovesReg[i].fn = fn;
            return;
        }
    }
    if (sMovesRegN < (int)(sizeof(sMovesReg) / sizeof(sMovesReg[0]))) {
        sMovesReg[sMovesRegN].first = firstMember;
        sMovesReg[sMovesRegN].last = lastMember;
        sMovesReg[sMovesRegN].fn = fn;
        sMovesRegN++;
    } else {
        portRegistryFull("members' move lists", (int)(sizeof(sMovesReg) / sizeof(sMovesReg[0])));
    }
}

/* names[] are what the menus print: a callback that gives a weapon's message tag (a Pixl's "pixl_tippi_tattle", a
 * PM64 move whose text isn't made yet) has it looked up here, once for every caller (the battle's partner list
 * printed the raw tags) */
int portMemberMoves(int m, int rank, struct BattleWeapon** out, const char** names, int max) {
    int i, k, n;
    ensureUnits();
    for (i = 0; i < sMovesRegN; i++) {
        if (m >= sMovesReg[i].first && m <= sMovesReg[i].last && sMovesReg[i].fn != NULL) {
            n = sMovesReg[i].fn(m, rank, out, names, max);
            for (k = 0; names != NULL && k < n; k++) {
                if (names[k] != NULL && names[k][0] != '\0' && portMsgHas(names[k])) {
                    names[k] = msgSearch(names[k]);
                }
            }
            return n;
        }
    }
    return 0;
}

const char* portMemberName(int m) {
    if (m >= 1 && m <= 7) {
        if (m == 4) {
            const PouchData* pouch = pouchGetPtr();
            if (pouch != NULL && pouch->yoshiName[0] != '\0') {
                return pouch->yoshiName;
            }
        }
        return kTtydNames[m];
    }
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_PIXL_FIRST) {
        return portPm64PartnerName(portMemberPm64(m));
    }
    if (m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST) {
        return portSpmPixlName(portMemberPixl(m));
    }
    if (m >= PORT_MEMBER_LUIGI_FIRST && m < PORT_MEMBER_COUNT) {
        return luigiName(portMemberLuigi(m));
    }
    return "";
}

const char* portMemberGameName(int m) {
    if (m >= 1 && m <= 7) {
        if (m == 4) {
            const PouchData* pouch = pouchGetPtr();
            if (pouch != NULL && pouch->yoshiName[0] != '\0') {
                return pouch->yoshiName;
            }
        }
        return msgSearch(kTtydMsgKeys[m]);
    }
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_PIXL_FIRST) {
        const char* s = portPm64PartnerNameGame(portMemberPm64(m));
        return s != NULL && s[0] != '\0' ? s : portPm64PartnerName(portMemberPm64(m));
    }
    if (m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST) {
        const char* s = portSpmPixlMenuNameByIndex(portMemberPixl(m));
        return s != NULL && s[0] != '\0' ? s : portSpmPixlName(portMemberPixl(m));
    }
    if (m >= PORT_MEMBER_LUIGI_FIRST && m < PORT_MEMBER_COUNT) {
        return portTrGameNoPlayAs(luigiName(portMemberLuigi(m))); /* (the game has no name of its own for them) */
    }
    return "";
}

int portMemberHookMaxHp(int engine, int* outBaseMaxHp) {
    const PouchData* pouch = pouchGetPtr();
    int m, rank;
    if (engine < 1 || engine > 7 || pouch == NULL || gp == NULL) {
        return 0;
    }
    m = portMemberWorn(engine);
    if (m <= 7) {
        return 0;
    }
    rank = pouch->partyData[engine].HPLevel;
    *outBaseMaxHp = portMemberMaxHp(m, rank);
    return 1;
}

void portMemberCanonical(int ttydRecords) {
    PouchData* pouch = pouchGetPtr();
    int h;
    if (gp == NULL || pouch == NULL) {
        sCanonical = ttydRecords ? 1 : 0;
        return;
    }
    if (ttydRecords) {
        if (!sCanonical) {
            sCanonical = 1;
            portLookHpSync(gp->inBattle ? 1 : 0);
            pouchRevisePartyParam();
        }
    } else {
        if (sCanonical) {
            for (h = 1; h <= 7; h++) {
                if ((pouch->partyData[h].flags & POUCH_PARTY_FLAG_JOINED) && !portMemberStandIn(h)) {
                    int lv = pouch->partyData[h].techLevel;
                    if (lv < 0) {
                        lv = 0;
                    }
                    if (lv > 2) {
                        lv = 2;
                    }
                    portMemberSetRank(h, lv);
                }
            }
            sCanonical = 0;
            portLookHpSync(gp->inBattle ? 1 : 0);
            pouchRevisePartyParam();
        }
    }
}

int portMemberSuperBlockUsed(int idx) {
    if (idx < 0 || idx >= 16 || gp == NULL) {
        return 0;
    }
    return swGet(PORT_GSWF_SUPER_BLOCKS_FIRST + idx) != 0;
}

void portMemberSetSuperBlockUsed(int idx) {
    if (idx >= 0 && idx < 16 && gp != NULL) {
        swSet(PORT_GSWF_SUPER_BLOCKS_FIRST + idx);
    }
}

/* One Ultra Stone for every partner (playtest 12-05, "ultra rank 64 partner don't work"): PM64's, picked up in
 * Keelhaul Key's camp (rank_blocks_aurora.c), or the game's own, once Merlon has made it from the stone found in
 * Hooktail Castle (gor_02's GSWF_MERLON_FIRST_UPGRADE_DONE: the Thousand-Year Door partners' Ultra rank open). A
 * player shown the Ultra Stone in chapter 1 had his PM64 partners stuck at Super until chapter 5's second one,
 * which nothing pointed to; the Super Blocks still pace the ranks through the story (16 for 8 partners' 16). */
int portMemberUltraStoneFound(void) {
    return gp != NULL && (swGet(PORT_GSWF_ULTRA_STONE_FIRST) != 0 || swGet(GSWF_MERLON_FIRST_UPGRADE_DONE) != 0);
}

void portMemberSetUltraStoneFound(void) {
    if (gp != NULL) {
        swSet(PORT_GSWF_ULTRA_STONE_FIRST);
    }
}

int portMemberUltraStoneWanted(void) {
    int p;
    if (gp == NULL || portMemberUltraStoneFound()) {
        return 0;
    }
    for (p = 1; p <= 8; p++) {
        const int m = portMemberOfPm64(p);
        if (portMemberJoined(m) && portMemberRank(m) == 1) {
            return 1;
        }
    }
    return 0;
}

void portMemberPackWornRecords(unsigned char out[21]) {
    const PouchData* pouch = pouchGetPtr();
    int h;
    memset(out, 0, 21);
    if (pouch == NULL) {
        return;
    }
    for (h = 1; h <= 7; h++) {
        int m = portMemberWorn(h);
        int rank = portMemberRank(m);
        int hp = pouch->partyData[h].currentHP;
        int maxHp = pouch->partyData[h].maximumHP;
        if (hp < 0) hp = 0;
        if (hp > 255) hp = 255;
        if (maxHp < 0) maxHp = 0;
        if (maxHp > 255) maxHp = 255;
        out[(h - 1) * 3 + 0] = (unsigned char)rank;
        out[(h - 1) * 3 + 1] = (unsigned char)hp;
        out[(h - 1) * 3 + 2] = (unsigned char)maxHp;
    }
}

void portMemberApplyWornRecords(const unsigned char in[21]) {
    PouchData* pouch = pouchGetPtr();
    int h;
    if (pouch == NULL) {
        return;
    }
    for (h = 1; h <= 7; h++) {
        int rank = in[(h - 1) * 3 + 0];
        int hp = in[(h - 1) * 3 + 1];
        int maxHp = in[(h - 1) * 3 + 2];
        if (rank > 2) rank = 2;
        if (maxHp > 0) {
            pouch->partyData[h].HPLevel = (s16)rank;
            pouch->partyData[h].attackLevel = (s16)rank;
            pouch->partyData[h].techLevel = (s16)rank;
            pouch->partyData[h].currentHP = (s16)hp;
            pouch->partyData[h].maximumHP = (s16)maxHp;
        }
    }
}

/* --- stand-in in Ms. Mowz's slot (Watt or Dottie after chapter 4 when Ms. Mowz hasn't joined) */
static void standInFrame(void) {
    PouchData* pouch = pouchGetPtr();
    PouchPartyData* slot;
    int wattAvail, dottieAvail, anyAvail;
    if (gp == NULL || pouch == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return;
    }
    slot = &pouch->partyData[MOWZ_ENGINE];
    wattAvail = portPm64PartnersActive() &&
                swStoryPeek() >= STORY_STG4_31_FRANKLYS_HOUSE &&
                !(slot->flags & POUCH_PARTY_FLAG_AWAY) &&
                !portPcApLocked(PORT_PCAP_PM64, PM64_PARTNER_WATT) &&
                (!portPm64JoinByBoss() || portMemberJoined(portMemberOfPm64(PM64_PARTNER_WATT)) ||
                 portPm64BossBeaten(portPm64BossOf(PM64_PARTNER_WATT)));
    dottieAvail = portSpmPixlPartyOn() && !portReplayActive() &&
                  swStoryPeek() >= STORY_STG4_31_FRANKLYS_HOUSE &&
                  !(slot->flags & POUCH_PARTY_FLAG_AWAY) &&
                  !portPcApLocked(PORT_PCAP_PIXL, 9) &&
                  (!portSpmPixlJoinByBoss() || portMemberJoined(portMemberOfPixl(9)) ||
                   portSpmBossBeaten(portSpmPixlBoss(9)));
    anyAvail = wattAvail || dottieAvail;

    if (!anyAvail) {
        if (portMemberStandIn(MOWZ_ENGINE) && (slot->flags & POUCH_PARTY_FLAG_JOINED) && !portPm64JoinHeld()) {
            const PartyEntry* out = partyGetPtr(marioGetPartyId());
            if (out != NULL && out->currentMemberId == MOWZ_ENGINE) {
                int i, other = -1;
                if (!marioChkCtrl()) {
                    return;
                }
                for (i = 1; i < MOWZ_ENGINE && other < 0; i++) {
                    if ((pouch->partyData[i].flags & POUCH_PARTY_FLAG_JOINED) &&
                        !(pouch->partyData[i].flags & POUCH_PARTY_FLAG_AWAY)) {
                        other = i;
                    }
                }
                portPartySwapPartner(other);
            }
            slot->flags &= (u16)~POUCH_PARTY_FLAG_JOINED;
            printf("[member] Mowz slot put away: Ms. Mowz not recruited\n");
            fflush(stdout);
        }
        return;
    }

    if (!portMemberStandIn(MOWZ_ENGINE)) {
        if (!(slot->flags & POUCH_PARTY_FLAG_JOINED) && !portPm64JoinHeld()) {
            gp->gsw[GSW_STANDIN] |= PM64_STANDIN_BIT;
            slot->flags |= POUCH_PARTY_FLAG_JOINED;
            if (wattAvail) {
                /* (his joining itself is portPm64JoinFrame's, right after this: marked there, with its log and,
                   by her boss or without "from the start", its "Watt joined too!"; marked here first, it was
                   never told) */
                gp->gsw[GSW_WORN + MOWZ_ENGINE - 1] = PM64_PARTNER_WATT;
            } else {
                gp->gsw[GSW_WORN + MOWZ_ENGINE - 1] = 8 + 9; /* Dottie */
                /* (her joining told first, as Watt's: spm_pixl_party_pc.c. A Pixl's joined mark is her member's
                   joined flag, so marking the member first left it already met, never told) */
                portSpmPixlStandInJoin(9);
                portMemberSetJoined(portMemberOfPixl(9));
            }
            printf("[member] Mowz slot held by %s\n", wattAvail ? "Watt" : "Dottie");
            fflush(stdout);
        }
        return;
    }

    if (!(slot->flags & POUCH_PARTY_FLAG_JOINED) && !portPm64JoinHeld() &&
        swStoryPeek() >= STORY_STG4_31_FRANKLYS_HOUSE) {
        slot->flags |= POUCH_PARTY_FLAG_JOINED;
    }
    if (dottieAvail) {
        portSpmPixlStandInJoin(9);
        portMemberSetJoined(portMemberOfPixl(9));
    }
    if (gp->gsw[GSW_WORN + MOWZ_ENGINE - 1] == 0) {
        gp->gsw[GSW_WORN + MOWZ_ENGINE - 1] = wattAvail ? PM64_PARTNER_WATT : (8 + 9);
    }
}

/* a save loaded from a file (the file select, a save warp: portMemberFileLoaded), for the next migration */
static int sFileLoaded;

void portMemberFileLoaded(void) {
    sFileLoaded = 1;
}

/* the Pixl 0.6.0 showed on host's place, 0 none: spm_pixl_on_<host>'s pick as 0.6.0's portSpmPixlOnHost read it.
 * The player's own (a settings.txt line: 0.6.0 wrote only changed ones, and a partner's join wrote 0) as it is; the
 * default, the first Pixl, only on a save loaded from a file with the Pixl party on and Super Paper Mario linked
 * (0.6.0 showed it only so; a new game has no joined partner to wear one) */
static int pick060(int host, int fromFile) {
    PouchData* pouch = pouchGetPtr();
    char key[24];
    int k = 1, which;
    if (pouch == NULL || !(pouch->partyData[host].flags & POUCH_PARTY_FLAG_JOINED) ||
        (pouch->partyData[host].flags & POUCH_PARTY_FLAG_AWAY)) {
        return 0;
    }
    snprintf(key, sizeof(key), "spm_pixl_on_%d", host);
    if (portSettingsExtraWasSet(key)) {
        if (!portSettingsExtraRaw(key, &k)) {
            k = 0;
        }
    } else if (!fromFile || !portSpmPixlPartyOn()) {
        k = 0;
    }
    which = k > 0 ? portSpmPixlNthOn(host, k) : 0;
    return which > 0 && portMemberEngine(portMemberOfPixl(which)) == host ? which : 0;
}

/* The members layout (GSW MEMBERS): 0 a file from before, 1 the first migration (it missed 0.5.0's "all met" bit,
 * PM64 partners worn but never told, and the Pixl picks while the Pixls were off), 2 the second, 3 now: each game's
 * partners on its own page only, so no Thousand-Year Door place is left wearing another game's partner (an older
 * build's Party tab looks, "Vivian - Bow", or the second layout's Pixl per place from the settings). Steps 1 and 3
 * only add (a joined mark, a rank never lowered), so a file at 1 or 2 runs them again safely; step 2 gives each
 * TTYD place its own partner back, the one worn there kept joined on its own page (nobody lost), and runs only on a
 * file before 3 (on a file at 3 it would take off the PM64 partners and Pixls its own pages put on since).
 * 4: Luigi's partners as members of their own (29..34), off the retired GSW LUIGI_PARTNERS bitmask (step 4: only
 * adds). */
#define MEMBERS_LAYOUT 4

/* --- Luigi's partners' own save words (superluigi.h; GSWF LUIGI_PARTNERS) */
int portLuigiJoined(int friendId) {
    return portMemberJoined(portMemberOfLuigi(friendId));
}

int portLuigiOffered(int friendId) {
    return gp != NULL && friendId >= 1 && friendId < PORT_SL_FRIENDS && swGet(LUIGI_OFFERED + friendId - 1) != 0;
}

void portLuigiSetOffered(int friendId) {
    if (gp != NULL && friendId >= 1 && friendId < PORT_SL_FRIENDS) {
        swSet(LUIGI_OFFERED + friendId - 1);
    }
}

int portLuigiReadyTold(void) {
    return gp != NULL && swGet(LUIGI_READY_TOLD) != 0;
}

void portLuigiSetReadyTold(void) {
    if (gp != NULL) {
        swSet(LUIGI_READY_TOLD);
    }
}

int portLuigiCanJoin(int friendId) {
    const int m = portMemberOfLuigi(friendId);
    /* (join regardless: no host-joined condition; until the host joins, his field job opens no story
       gate: portLuigiHostJobAllowed, luigi_join_pc.c) */
    if (m == PORT_MEMBER_NONE || gp == NULL || portLuigiPartnersSetting() <= 0 || portMemberJoined(m) ||
        portPm64JoinHeld() || portReplayActive() ||
        (portStateSyncOn() && !portStateSyncCoopHost())) { /* (an online guest: the host's world decides) */
        return 0;
    }
    if (portPcApLocked(PORT_PCAP_LUIGI, friendId)) {
        return 0; /* (a Paper Cut Archipelago slot's file: not until the slot finds him; his NPC says not yet) */
    }
    return 1;
}

static int sLuigiLegacy = -1;

void portLuigiPartnersLegacySet(int value) {
    sLuigiLegacy = value;
}

int portLuigiPartnersLegacy(void) {
    int v = 0;
    if (sLuigiLegacy >= 0) {
        return sLuigiLegacy;
    }
    if (!portSettingsExtraRaw("luigi_partners", &v)) {
        v = portGameplus("luigi_partners");
    }
    return v;
}

/* 4. Luigi's partners (0.7.0 playtest files): before, a friend was a global rewrite of his host's place, on the wheel
      ("Selectable", luigi_partners 1) once the host had joined, worn by the GSW LUIGI_PARTNERS bitmask (bit f), or all
      five forced on ("Luigi & his partners", 2). Each whose host has joined is now a member: joined if he was on the
      wheel or worn (an upgrade never takes away what the player had), worn on his engine if he was worn there (or
      forced) and the engine wears nobody else (forced: whoever), his rank the host's (he shared it: never lowered), his
      own HP starting at the host's (look_hp's first-seen rule). That word is then zeroed and kept reserved. Only adds:
      safe to run again. */
static int migrateLuigi(void) {
    const PouchData* pouch = pouchGetPtr();
    const int old = portLuigiPartnersLegacy();
    const int mask = gp->gsw[PORT_GSW_LUIGI_PARTNERS_FIRST];
    int f, n = 0;
    if (pouch == NULL) {
        return 0;
    }
    for (f = 1; f <= PORT_SL_FRIEND_SCREAMY; f++) { /* (Patty is new: nobody had him) */
        const int m = portMemberOfLuigi(f);
        const int engine = portMemberEngine(m);
        const int bit = (mask & PORT_SL_BIT(f)) != 0;
        const int was = gp->gsw[GSW_WORN + engine - 1];
        int worn = 0;
        if (!(pouch->partyData[engine].flags & POUCH_PARTY_FLAG_JOINED) || portMemberStandIn(engine) ||
            !(old == 1 || old == 2 || bit)) {
            continue;
        }
        portMemberSetJoined(m);
        n++;
        portLookHpSeed(m); /* (before he is worn: the pouch's HP is still his host's) */
        if ((old == 2 || bit) && (was == 0 || old == 2)) {
            gp->gsw[GSW_WORN + engine - 1] = (u8)PORT_SL_WORN_CODE(f);
            worn = 1;
        }
        raiseRankFlags(m, portMemberRank(engine));
        printf("[member] migrated: Luigi's partner %s joined%s rank %d\n", luigiName(f), worn ? "/worn" : "",
               portMemberRank(m));
    }
    if (mask != 0) {
        printf("[member] migrated: GSW %d (Luigi's partners' old bitmask 0x%02x) retired\n",
               PORT_GSW_LUIGI_PARTNERS_FIRST, mask);
    }
    gp->gsw[PORT_GSW_LUIGI_PARTNERS_FIRST] = 0;
    fflush(stdout);
    return n;
}

void portMemberMigrate(void) {
    PouchData* pouch = pouchGetPtr();
    int p, h, i, joinedCount = 0, from, fromFile;
    if (gp == NULL || pouch == NULL) {
        return;
    }
    fromFile = sFileLoaded;
    sFileLoaded = 0; /* (this file's first frame in the game: its migration, or none, now) */
    if (gp->gsw[PORT_GSW_MEMBERS_FIRST] >= MEMBERS_LAYOUT) {
        return;
    }
    from = gp->gsw[PORT_GSW_MEMBERS_FIRST];
    /* 1. PM64 told bits -> MEMBER_JOINED (2011 bit 0: all of them, 0.5.0's first builds' one greeter) */
    for (p = 1; p <= 8; p++) {
        int told = (gp->gsw[GSW_MET_OLD] & 1) != 0 ||
                   ((p < 8) ? ((gp->gsw[GSW_MET_OLD] & (1 << p)) != 0) : ((gp->gsw[GSW_STANDIN] & 1) != 0));
        if (told) {
            portMemberSetJoined(portMemberOfPm64(p));
        }
    }
    /* ... and a PM64 partner worn in its place (2012..2018: 1..8) though its joining was never told */
    for (h = 1; h <= 7; h++) {
        const int v = gp->gsw[GSW_WORN + h - 1];
        if (v >= 1 && v <= 8 && portMemberEngine(portMemberOfPm64(v)) == h) {
            portMemberSetJoined(portMemberOfPm64(v));
        }
    }
    for (p = 1; p <= 8; p++) {
        if (portMemberJoined(portMemberOfPm64(p))) {
            joinedCount++;
        }
    }
    /* 2. Each TTYD place its own partner again: a PM64 partner (1..8) or a Pixl (9..) worn on one stays joined on
          its own page, the place worn as itself. Ms. Mowz's place held by Watt or Dottie while she isn't recruited
          (the stand-in) keeps them: there is no her to show there yet.
          A file from 0.6.0 (layout 0) keeps what it showed instead: an upgrade never changes what the player had.
          Its PM64 partner worn on its own partner's place (Bow on Vivian's) stays worn: layout 3's reset was for
          the Party tab's Thousand-Year Door page showing "Vivian - Bow", which that page's own looks
          (portMemberOwnLooks) settle now, and wearing her there is the PM64 page's own pick: nothing conflicts.
          Its Pixl: 0.6.0 read each place's from the setting spm_pixl_on_<host> (0 the partner itself, k its k-th
          Pixl, 1 by default), never from the save, and showed it with the Pixl party on and Super Paper Mario
          linked, the partner joined, and no PM64 partner worn there while the PM64 partners were on (pick060). */
    for (h = 1; h <= 7 && from < 3; h++) {
        const int v = gp->gsw[GSW_WORN + h - 1];
        int m = PORT_MEMBER_NONE, which = 0;
        if (portMemberStandIn(h)) {
            continue;
        }
        if (v >= 1 && v <= 8) {
            m = portMemberOfPm64(v);
        } else if (v >= 9 && v <= 8 + PORT_SPM_PIXLS) {
            m = portMemberOfPixl(v - 8);
        }
        if (from == 0) {
            which = pick060(h, fromFile);
            if (m != PORT_MEMBER_NONE && m < PORT_MEMBER_PIXL_FIRST && portMemberEngine(m) == h &&
                (portPm64PartnersActive() || which == 0)) {
                portMemberSetJoined(m);
                printf("[member] migrated: partner %d's place keeps %s (worn on 0.6.0)\n", h, portMemberName(m));
                continue;
            }
            if (which > 0) {
                gp->gsw[GSW_WORN + h - 1] = (u8)(8 + which);
                portMemberSetJoined(portMemberOfPixl(which));
                printf("[member] migrated: partner %d's place wears %s (0.6.0's Pixl pick)\n", h,
                       portMemberName(portMemberOfPixl(which)));
                continue;
            }
        }
        if (v == 0) {
            continue;
        }
        if (m != PORT_MEMBER_NONE && portMemberEngine(m) == h) {
            portMemberSetJoined(m);
        }
        portMemberWear(h);
        printf("[member] migrated: partner %d's place worn as itself (was %s)\n", h,
               m != PORT_MEMBER_NONE ? portMemberName(m) : "an unknown look");
    }
    for (i = 1; i <= PORT_SPM_PIXLS; i++) {
        int m = portMemberOfPixl(i);
        if (portMemberJoined(m)) {
            joinedCount++;
        }
    }
    /* 3. Ranks: never lower. Mirror TTYD ranks and seed joined members from engine techLevel */
    for (h = 1; h <= 7; h++) {
        if ((pouch->partyData[h].flags & POUCH_PARTY_FLAG_JOINED) && !portMemberStandIn(h)) {
            int lv = pouch->partyData[h].techLevel;
            if (lv > portMemberRank(h)) {
                portMemberSetRank(h, lv);
            }
        }
    }
    for (i = PORT_MEMBER_PM64_FIRST; i < PORT_MEMBER_COUNT; i++) {
        if (portMemberJoined(i)) {
            int eng = portMemberEngine(i);
            if (pouch->partyData[eng].flags & POUCH_PARTY_FLAG_JOINED) {
                int lv = pouch->partyData[eng].techLevel;
                if (lv > portMemberRank(i)) {
                    int base = memberRankFlag(i);
                    if (lv >= 1) swSet(base);
                    if (lv >= 2) swSet(base + 1);
                    printf("[member] migrated: %s rank %d (from engine %d)\n", portMemberName(i), lv, eng);
                }
            }
        }
    }
    /* (step 4 only for a file a 0.7.0 playtest build kept, layout 1..3: a new game or a 0.6.0 file never had Luigi's
       partners, and the setting's On now reads as the old "Selectable": nobody joins without his talk) */
    if (from >= 1) {
        joinedCount += migrateLuigi();
    }
    gp->gsw[PORT_GSW_MEMBERS_FIRST] = MEMBERS_LAYOUT;
    printf("[member] migrated: %d members joined, layout %d\n", joinedCount, MEMBERS_LAYOUT);
    fflush(stdout);
}

void portMemberFrame(void) {
    if (gp == NULL) {
        return;
    }
    if (seqGetSeq() == SEQ_GAME) {
        portMemberMigrate();
        standInFrame();
    }
}

/* --- a named partner's own face (port/include/port/members.h PORT_ICON_OWN_FACE_BASE) --- */
unsigned portIconOwnFace(unsigned gameIcon) {
    return gameIcon >= ICON_155 && gameIcon <= ICON_1B0 && gameIcon - ICON_155 < PORT_ICON_OWN_FACE_COUNT
               ? PORT_ICON_OWN_FACE_BASE + (gameIcon - ICON_155)
               : gameIcon;
}

unsigned portIconOwnFaceGame(unsigned iconId) {
    return iconId >= PORT_ICON_OWN_FACE_BASE && iconId < PORT_ICON_OWN_FACE_BASE + PORT_ICON_OWN_FACE_COUNT
               ? ICON_155 + (iconId - PORT_ICON_OWN_FACE_BASE)
               : iconId;
}
