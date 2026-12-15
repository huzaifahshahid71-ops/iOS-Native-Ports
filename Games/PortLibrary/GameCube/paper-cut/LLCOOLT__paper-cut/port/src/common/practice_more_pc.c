/* More of the Practice tab's powers (port/include/port/practice_more.h):
 * badges given and worn in battle (#13), the partners' HP and rank (#3) and a
 * warp to any room (#4). Each change marks the run as practice. */
#include <stdio.h>
#include <string.h>
#include "port/practice_more.h"
#include "port/practice.h"
#include "port/practice_tools.h"
#include "port/members.h"
#include "port/look_hp.h"
#include "port/pm64.h"
#include "port/area_maps.h"
#include "port/online.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/warp_map.h"
#include <dolphin/vi.h>
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "mario/mario.h"        /* (marioGetPtr: a boat room's warp) */
#include "mario/mario_motion.h" /* (marioChgShipMotion) */
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "version.h"
#include "port/special_places.h"
#include "win/win_main.h"

/* --- #13: a badge given and worn --- */

int portPracticeGiveBadgeWorn(int id) {
    BattleWork* wp = _battleWorkPointer;
    if (!portPracticeCanEdit() || id < BADGE_MIN || id >= BADGE_MAX || !portPracticeItemListed(id)) {
        return 0;
    }
    if (!pouchGetItem((ItemType)id)) {
        return 0;
    }
    pouchEquipBadgeID(id);
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    if (seqGetSeq() == SEQ_BATTLE && wp != NULL) {
        /* the battle counts what its units wear at its start: counted again */
        BattleUnit* mario = BattleGetMarioPtr(wp);
        BattleUnit* party = BattleGetPartyPtr(wp);
        if (mario != NULL) {
            BtlUnit_EquipItem(mario, EQUIP_MARIO | EQUIP_RESET, ITEM_NULL);
        }
        if (party != NULL) {
            /* the partner's re-count takes its HP from the pouch (BtlUnit_ReviseHpFp), which a battle
             * only fills at a swap or its end: the unit's HP kept across it, as Mario's is */
            const s16 hp = party->currentHp;
            BtlUnit_EquipItem(party, EQUIP_PARTNER | EQUIP_RESET, ITEM_NULL);
            party->currentHp = hp > party->maxHp ? party->maxHp : hp;
        }
    }
    portPracticeTaint();
    printf("[practice] badge %d given and worn\n", id);
    fflush(stdout);
    return 1;
}

/* --- #3: the partners --- */

/* the battle unit kinds' partner ids (UNIT_GOOMBELLA ... UNIT_MS_MOWZ) */
static const int kUnitPartner[7] = {1, 2, 4, 5, 6, 3, 7};

static BattleUnit* battlePartner(int partner) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u;
    int k;
    if (seqGetSeq() != SEQ_BATTLE || wp == NULL || (u = BattleGetPartyPtr(wp)) == NULL) {
        return NULL;
    }
    k = (int)u->currentKind - TYPE_PARTNER_MIN;
    return k >= 0 && k < 7 && kUnitPartner[k] == partner ? u : NULL;
}

int portPracticeParty(int partner, int field) {
    PouchData* p;
    PouchPartyData* d;
    BattleUnit* u;
    if (!portPracticeInGame() || partner < 1 || partner > 7) {
        return -1;
    }
    p = pouchGetPtr();
    d = &p->partyData[partner];
    if (!(d->flags & POUCH_PARTY_FLAG_JOINED)) {
        return -1;
    }
    u = battlePartner(partner);
    switch (field) {
        case PORT_PARTY_HP: return u != NULL ? u->currentHp : d->currentHP;
        case PORT_PARTY_MAX_HP: return u != NULL ? u->maxHp : d->maximumHP;
        case PORT_PARTY_RANK: return d->attackLevel;
    }
    return -1;
}

void portPracticeSetParty(int partner, int field, int value) {
    PouchPartyData* d;
    BattleUnit* u;
    if (portPracticeParty(partner, field) < 0 || !portPracticeCanEdit()) {
        return;
    }
    d = &pouchGetPtr()->partyData[partner];
    u = battlePartner(partner);
    switch (field) {
        case PORT_PARTY_HP:
            if (value < 0) {
                value = 0;
            }
            if (value > d->maximumHP) {
                value = d->maximumHP;
            }
            d->currentHP = (s16)value;
            if (u != NULL) {
                u->currentHp = (s16)(value > u->maxHp ? u->maxHp : value);
            }
            break;
        case PORT_PARTY_MAX_HP:
            if (value < 1) {
                value = 1;
            }
            if (value > 999) {
                value = 999;
            }
            d->maximumHP = (s16)value;
            d->baseMaxHP = (s16)value;
            if (d->currentHP > value) {
                d->currentHP = (s16)value;
            }
            if (u != NULL) {
                u->maxHp = (s16)value;
                if (u->currentHp > value) {
                    u->currentHp = (s16)value;
                }
            }
            break;
        case PORT_PARTY_RANK:
            if (value < 0) {
                value = 0;
            }
            if (value > 2) {
                value = 2;
            }
            /* as Merlon's rank-up does (evt_win.c unitwin_setpartylank) */
            d->HPLevel = d->attackLevel = d->techLevel = (s16)value;
            pouchRevisePartyParam();
            d->currentHP = d->maximumHP;
            if (u != NULL) {
                u->maxHp = d->maximumHP;
                u->currentHp = d->maximumHP;
            }
            break;
    }
    if (u != NULL) {
        /* the partner in this battle: the HUD shows its unit's HP, and the battle's end writes the unit's back
         * over the pouch (BtlUnit_SetParamToPouch); Danger and Peril as the new HP has them */
        BtlUnit_CheckPinchStatus(u, TRUE);
        d->currentHP = u->currentHp;
    }
    printf("[practice] partner %d %s set to %d%s\n", partner,
           field == PORT_PARTY_HP ? "hp" : field == PORT_PARTY_MAX_HP ? "maxhp" : "rank", value,
           u != NULL ? " (its battle unit too)" : "");
    fflush(stdout);
    portPracticeTaint();
}

const char* portPracticePartyName(int partner, char* out, int size) {
    char tag[16];
    const char* text;
    int n = 0;
    snprintf(tag, sizeof(tag), "name_party%d", partner - 1);
    text = partner >= 1 && partner <= 7 ? msgSearch(tag) : NULL;
    if (text == NULL || PORT_GAME_ID[3] == 'J') {
        static const char* const kNames[8] = {"", "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian", "Ms. Mowz"};
        snprintf(out, (size_t)size, "%s", partner >= 1 && partner <= 7 ? kNames[partner] : "?");
        return out;
    }
    /* the game's text is Latin-1: made UTF-8 for the page */
    for (; *text != '\0' && n < size - 3; text++) {
        const unsigned char c = (unsigned char)*text;
        if (c == '<') {
            while (*text != '\0' && *text != '>') {
                text++;
            }
            if (*text == '\0') {
                break;
            }
            continue;
        }
        if (c < 0x80) {
            out[n++] = (char)c;
        } else {
            out[n++] = (char)(0xC0 | (c >> 6));
            out[n++] = (char)(0x80 | (c & 0x3F));
        }
    }
    out[n] = '\0';
    return out;
}

/* --- Each game's partners on its own tab (playtest, 2026-12-05): the TTYD partners as themselves, the Paper Mario 64
 * partners and the Pixls (port/members.h's 8..28) with what they keep: joined, HP and rank (their max HP is their
 * rank's, HP Plus P's and Legend rank's: shown, not set). The member worn in its place now is the pouch's record,
 * the TTYD partner's row as before; any other is its own kept HP (port/include/port/look_hp.h). --- */

static int memberWornNow(int m) {
    const int engine = portMemberEngine(m);
    return engine >= 1 && engine <= 7 && portMemberWorn(engine) == m;
}

int portPracticeMember(int m, int field) {
    int hp, maxHp;
    if (!portPracticeInGame() || m < 1 || m >= PORT_MEMBER_COUNT) {
        return -1;
    }
    if (m <= 7 && memberWornNow(m)) {
        return portPracticeParty(m, field); /* (the TTYD partner in its own place: the pouch's, the battle unit's) */
    }
    if (!portMemberJoined(m)) {
        return -1;
    }
    if (field == PORT_PARTY_RANK) {
        return portMemberRank(m);
    }
    if (memberWornNow(m)) {
        const int v = portPracticeParty(portMemberEngine(m), field);
        if (v >= 0) {
            return v;
        }
    }
    portMemberHp(m, &hp, &maxHp);
    return field == PORT_PARTY_HP ? hp : field == PORT_PARTY_MAX_HP ? maxHp : -1;
}

int portPracticeMemberMaxHpSettable(int m) {
    return m >= 1 && m <= 7 && memberWornNow(m);
}

void portPracticeSetMember(int m, int field, int value) {
    const int engine = portMemberEngine(m);
    const int worn = memberWornNow(m);
    int hp, maxHp;
    if (portPracticeMember(m, field) < 0 || !portPracticeCanEdit()) {
        return;
    }
    if (m <= 7 && worn) {
        if (field == PORT_PARTY_RANK) {
            portMemberSetRank(m, value); /* (its own rank too: the place's records follow it) */
        }
        portPracticeSetParty(m, field, value);
        return;
    }
    switch (field) {
        case PORT_PARTY_HP:
            if (worn || portLookHpInPouch(m)) {
                portPracticeSetParty(engine, PORT_PARTY_HP, value); /* (worn, or "Shared partner HP": the pouch's) */
                return;
            }
            portMemberHp(m, &hp, &maxHp);
            value = value < 0 ? 0 : value > maxHp ? maxHp : value;
            if (value != hp) {
                portMemberAddHp(m, value - hp);
            }
            break;
        case PORT_PARTY_RANK:
            value = value < 0 ? 0 : value > 2 ? 2 : value;
            portMemberSetRank(m, value);
            if (worn) {
                portPracticeSetParty(engine, PORT_PARTY_RANK, value); /* (its battle unit too) */
                return;
            }
            break;
        default: return; /* (max HP: the rank's) */
    }
    portMemberHp(m, &hp, &maxHp);
    printf("[practice] member %d (%s) %s set to %d: HP %d/%d, rank %d\n", m, portMemberName(m),
           field == PORT_PARTY_HP ? "hp" : "rank", value, hp, maxHp, portMemberRank(m));
    fflush(stdout);
    portPracticeTaint();
}

int portPracticeMemberJoin(int m) {
    if (!portPracticeInGame() || !portPracticeCanEdit() || m < PORT_MEMBER_PM64_FIRST || m >= PORT_MEMBER_COUNT ||
        portMemberJoined(m)) {
        return 0;
    }
    if (m < PORT_MEMBER_PIXL_FIRST) {
        portPm64PartnerSetMet(portMemberPm64(m)); /* (as its joining does: told, so no notice comes after) */
    } else {
        portMemberSetJoined(m); /* (a Pixl, or one of Luigi's partners (29..34): the joined bit only, no scene) */
    }
    printf("[practice] member %d (%s) joined\n", m, portMemberName(m));
    fflush(stdout);
    portPracticeTaint();
    return 1;
}

static int sPartyTabAsked = -1;

void portPracticePartyTabAsk(int tab) {
    sPartyTabAsked = tab;
}

int portPracticePartyTabTake(void) {
    const int t = sPartyTabAsked;
    sPartyTabAsked = -1;
    return t;
}

/* --- #4: a warp to any room --- */

int portRoomWarpCount(void) {
    return portAreaRoomCount;
}

const char* portRoomWarpMap(int i) {
    return i >= 0 && i < portAreaRoomCount ? portAreaRooms[i].map : "";
}

const char* portRoomWarpArea(int i) {
    const char* name;
    if (i < 0 || i >= portAreaRoomCount) {
        return "";
    }
    name = portAreaName(portAreaRooms[i].area);
    return name != NULL ? name : "";
}

/* Ways in only Mario's boat takes: on foot, the entrance walk goes out over the water and he sinks with no
 * control, for good (dou_11's w_bero, the channel from dou_10: Mario at -850 -162 on 'a11_sui01'). Never a
 * warp's entrance; its e_bero and n_bero come up in control (gw11 probe, story 405). */
static int boatOnlyWayIn(const char* map, const char* hit) {
    static const char* const kBoat[][2] = {
        {"dou_11", "w_bero"},
    };
    size_t i;
    if (map == NULL || hit == NULL) {
        return 0;
    }
    for (i = 0; i < sizeof(kBoat) / sizeof(kBoat[0]); i++) {
        if (strcmp(map, kBoat[i][0]) == 0 && strcmp(hit, kBoat[i][1]) == 0) {
            return 1;
        }
    }
    return 0;
}

int portRoomWarpEntrances(const char* map, const char** out, int max) {
    int i, n = 0;
    for (i = 0; i < portAreaExitCount && n < max; i++) {
        const PortAreaExit* e = &portAreaExits[i];
        if (e->room >= 0 && e->room < portAreaRoomCount && strcmp(portAreaRooms[e->room].map, map) == 0 &&
            e->hit != NULL && !boatOnlyWayIn(map, e->hit)) {
            out[n++] = e->hit;
        }
    }
    return n;
}

static char sWarpMap[16], sWarpEntrance[32];
static int sWarping;
static int sWarpWait; /* frames the warp has waited on a raised system level with no window up */
static int sBoatArrive; /* frames since a warp into or out of a boat room was sent (0: none) */
static int sBoatLeft;   /* that warp was sent with Mario as the boat */

/* Rooms with no floor for Mario on foot, only the channel's water (Pirate's Grotto's boat channels): warped in
 * on foot he stood on the water ('a09_sui01', 'a10_sui01') and took its damage over and over, HP 10 down to 4
 * in two warps (gw11's ship row). He comes in as the boat, as by the channel itself. */
static int boatRoom(const char* map) {
    return strcmp(map, "dou_09") == 0 || strcmp(map, "dou_10") == 0;
}

static void boatArriveFrame(void) {
    MarioWork* mario;
    if (sBoatArrive == 0) {
        return;
    }
    if (++sBoatArrive > 1200) {
        sBoatArrive = 0; /* (never came: a battle, the title) */
        return;
    }
    if (seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp == NULL || strcmp(gp->currentMapName, sWarpMap) != 0) {
        return; /* (the map change still running) */
    }
    sBoatArrive = 0;
    mario = marioGetPtr();
    if (boatRoom(sWarpMap)) {
        if (mario->currMotionId != MARIO_MOTION_SHIP) {
            marioChgShipMotion();
            printf("[practice] warp: %s is the boat's: Mario comes in as the boat\n", sWarpMap);
            fflush(stdout);
        }
    } else if (sBoatLeft && mario->currMotionId == MARIO_MOTION_SHIP) {
        /* (warped out of the boat: the motion went along, a boat on dry land in dou_11; on foot again. A room
           that makes its own boat, yuu_01's game, does so itself: sBoatLeft only for a boat taken along) */
        marioChgMot(MARIO_MOTION_STAY);
        printf("[practice] warp: %s on foot again (out of the boat)\n", sWarpMap);
        fflush(stdout);
    }
    sBoatLeft = 0;
}

/* one reason, not "Only in the field, and not online or in a replay." for all three (GitHub #79, #94: refusals
   read as "warp not working") */
const char* portRoomWarpRefusal(void) {
    if (portReplayActive()) {
        return "Not while a replay records or plays.";
    }
    if (portStateSyncOn()) {
        return "Not while playing online.";
    }
    if (!portPracticeInGame() || seqGetSeq() != SEQ_GAME) {
        return "Only in the field.";
    }
    return portPracticeModeRefusal();
}

int portRoomWarpRequest(const char* map, const char* entrance) {
    if (!portPracticeCanEdit() || seqGetSeq() != SEQ_GAME || map == NULL || map[0] == '\0') {
        printf("[practice] warp refused: %s\n", portRoomWarpRefusal() != NULL ? portRoomWarpRefusal() : "no room");
        fflush(stdout);
        return 0;
    }
    if (portPracticeModeRefusal() != NULL) {
        /* (a mode's own rooms: a Tower climb or the Pit in co-op would end on the new room, a lent pouch
           left behind; the mode is left first, from the Start menu) */
        printf("[practice] warp refused: a mode runs\n");
        fflush(stdout);
        return 0;
    }
    /* a room the area maps keep by six letters whose map has a part letter: the part the game would load now
       (rsh_03 is rsh_03_a, _b or _c by the Excess Express's day and hour; port/include/port/area_maps.h) */
    if (portAreaRoomMapName(map, sWarpMap, sizeof(sWarpMap))[0] == '\0') {
        snprintf(sWarpMap, sizeof(sWarpMap), "%s", map); /* (no map by that name: as asked, as before) */
    }
    /* the safe spawn: the room's first way in, where the game itself puts Mario
     * (the map's origin, with no entrance, is inside the Glitzville ticket booth
     * or over Petal Meadows' void); the origin only for a room with none */
    if (entrance != NULL && boatOnlyWayIn(map, entrance)) {
        printf("[practice] warp: %s %s is the boat's way in: the room's first way in on foot instead\n", map, entrance);
        fflush(stdout);
        entrance = NULL;
    }
    if (entrance == NULL) {
        const char* ways[1];
        if (portRoomWarpEntrances(map, ways, 1) > 0) {
            entrance = ways[0];
        }
    }
    snprintf(sWarpEntrance, sizeof(sWarpEntrance), "%s", entrance != NULL ? entrance : "");
    sWarping = 1;
    return 1;
}

void portRoomWarpFrame(void) {
    boatArriveFrame();
    if (!sWarping) {
        return;
    }
    if (seqGetSeq() != SEQ_GAME) {
        sWarping = 0; /* a battle or the title: dropped */
        return;
    }
    if (seqCheckSeq()) {
        return; /* a scene changing the map: wait for it */
    }
    if (marioStGetSystemLevel() != 0) {
        /* a scene or a menu: wait for it, but not for good: a level nothing will lower (its event or block gone,
           the field left with doors, blocks and the Start menu shut) is dropped once no game window is up for
           two seconds, as the map change then leaves no event of the room to lower it (glacial_turks' ch7 report) */
        if (winCheck() || ++sWarpWait < 120) {
            if (winCheck()) {
                sWarpWait = 0;
            }
            return;
        }
        printf("[practice] warp: the system level %u held for 2 s with no window up: lowered\n",
               (unsigned)marioStGetSystemLevel());
        marioStSystemLevel(0);
    }
    sWarpWait = 0;
    sWarping = 0;
    portPracticeTaint();
    portSpecialLeaving(); /* (from a special place: this warp, not the way back) */
    printf("[practice] warp: %s %s\n", sWarpMap, sWarpEntrance[0] != '\0' ? sWarpEntrance : "(safe spawn)");
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sWarpMap, sWarpEntrance[0] != '\0' ? sWarpEntrance : NULL);
    sBoatLeft = marioGetPtr()->currMotionId == MARIO_MOTION_SHIP;
    sBoatArrive = boatRoom(sWarpMap) || sBoatLeft ? 1 : 0;
}

/* the full settings page's Map (port/include/port/warp_map.h): the Start menu opens on the map
 * once the page is closed; a request nobody took in ten seconds is dropped */
static int sMapAsked;
static u32 sMapAskedAt;

void portWarpMapRequest(void) {
    sMapAsked = 1;
    sMapAskedAt = VIGetRetraceCount();
}

int portWarpMapRequested(void) {
    const int asked = sMapAsked && VIGetRetraceCount() - sMapAskedAt < 600;
    sMapAsked = 0;
    return asked;
}
