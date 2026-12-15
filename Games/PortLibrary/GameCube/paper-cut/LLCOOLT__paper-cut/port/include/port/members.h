#pragma once
/* Standalone members (PM64 partners and Pixls as party members of their own).
 *
 * Member IDs (a port namespace, not PartyId):
 *   0       PORT_MEMBER_NONE
 *   1..7    TTYD partners (same as PartyId)
 *   8..15   Paper Mario 64 partners (1..8 -> 8..15)
 *   16..28  Super Paper Mario Pixls (1..13 -> 16..28)
 *   29..34  Luigi's partners (port/superluigi.h's PORT_SL_FRIEND_* 1..6 -> 29..34: Blooey, Jerry, Torque, Hayzee,
 *           Screamy, Patty), on engines 1, 3, 2, 5, 6, 4
 *
 * The worn word per engine (GSW PM64 2012..2018): 0 the engine itself, 1..8 a PM64 partner, 9..21 a Pixl (8 + i),
 * 22..27 a Luigi's partner (21 + friend).
 *
 * Every member runs on its TTYD engine (PartyId 1..7) underneath so story scripts
 * and partner gates work by construction, while keeping its own joined bit, rank,
 * HP/maxHP record, battle unit setup, move list, and menu identity. */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleUnitSetup;
struct BattleWeapon;

enum {
    PORT_MEMBER_NONE = 0,
    PORT_MEMBER_PM64_FIRST = 8,
    PORT_MEMBER_PIXL_FIRST = 16,
    PORT_MEMBER_LUIGI_FIRST = 29, /* (also the Pixls' end: loop Pixls to < PORT_MEMBER_LUIGI_FIRST) */
    PORT_MEMBER_COUNT = 35,
};

int portMemberOfPm64(int p);
int portMemberPm64(int m);
int portMemberOfPixl(int i);
int portMemberPixl(int m);
int portMemberOfLuigi(int friendId); /* 1..6 -> 29..34, else 0 */
int portMemberLuigi(int m);          /* 29..34 -> 1..6, else 0 */
int portMemberEngine(int m);

int portMemberJoined(int m);
void portMemberSetJoined(int m);
int portMemberAvailable(int m);
int portMemberEngineUsable(int engine);
int portMemberStandIn(int engine);
void portMemberPartyJoined(int engine);
const char* portMemberUnavailableReason(int m);

int portMemberRank(int m);
void portMemberSetRank(int m, int rank);

int portMemberWorn(int engine);
/* Each game's partners on its own page only: while on (the Start menu's Party tab, its Thousand-Year Door page), every
 * TTYD place reads as its own partner (portMemberWorn: the engine; no Paper Mario 64 partner or Pixl worn there),
 * whoever is out in the field. Returns the state before (callers put it back). */
int portMemberOwnLooks(int on);
int portMemberOwnLooksOn(void);
void portMemberWear(int m);
/* a look put on the partner out in the field: it goes and comes back in it (members_pc.c). Before/After around a
 * worn word's write (portMemberWear, portPm64PartnerWear); Wanted: the switch asked for on current (gameplus_pc.c's
 * portQuickSwapPoll); Held: its old look's party slot and look (-1 itself) while it goes (second_player_pc.c's
 * lookFrame), 0 none; Done: it comes back (win_main.c 102) */
int portMemberRelookBefore(int engine);
void portMemberRelookAfter(int engine, int before);
int portMemberRelookWanted(int current);
int portMemberRelookHeld(int* slot);
void portMemberRelookDone(void);
int portMemberOut(void);
void portMemberWornGet(unsigned char out[8]);
void portMemberWornSet(const unsigned char in[8]);

int portMemberMaxHp(int m, int rank);
void portMemberHp(int m, int* hp, int* maxHp);
int portMemberDefense(int m);
void portMemberRegisterStats(int m, const short hp[3], int defense);
void portMemberRegisterUnit(int m, const struct BattleUnitSetup* setup);
const struct BattleUnitSetup* portMemberUnitSetup(int m);
/* the member a battle unit in host's place is (kindParams: the unit's own, BattleUnit.kindParams): a member whose own
 * unit it was spawned from, else the host when the member worn there now has a unit of its own and this is not it
 * (worn since the unit came on: its moves are still its own kind's), else portMemberWorn(host) (a Pixl, on the host's
 * own unit). The battle's menu and the auto battle's computer list the moves of this one: by portMemberWorn alone,
 * Goombario's unit was given Goombella's TTYD moves (Rally Wink) when the two disagreed */
int portMemberOfUnit(int host, const void* kindParams);

typedef int (*PortMemberMovesFn)(int m, int rank, struct BattleWeapon** out, const char** names, int max);
void portMemberRegisterMoves(int firstMember, int lastMember, PortMemberMovesFn fn);
int portMemberMoves(int m, int rank, struct BattleWeapon** out, const char** names, int max);

const char* portMemberName(int m);
/* m's name (8..28) as a message tag its battle unit carries (the game prints a unit's name through msgSearch), its
 * text set to portMemberName(m) again on each call (headless: the name itself) */
const char* portMemberNameTag(int m);
const char* portMemberGameName(int m);

void portMemberCanonical(int ttydRecords);
void portMemberSceneHold(int engine);
int portMemberSceneHeld(int engine);
void portMemberFrame(void);
void portMemberMigrate(void);
/* a save loaded from a file (portPracticeFileLoaded): its migration from 0.6.0 may keep the default Pixls it showed */
void portMemberFileLoaded(void);

/* mario_pouch.c hook: returns 1 if engine currently holds a non-TTYD member and writes its baseMaxHP */
int portMemberHookMaxHp(int engine, int* outBaseMaxHp);

/* Super Blocks (0..15) and Ultra Stone flags */
int portMemberSuperBlockUsed(int idx);
void portMemberSetSuperBlockUsed(int idx);
int portMemberUltraStoneFound(void);
void portMemberSetUltraStoneFound(void);
/* 1: no Ultra Stone yet and a joined PM64 partner waits at Super for one (the Party page says so) */
int portMemberUltraStoneWanted(void);

/* Online shared battle: pack/apply 7 engines' worn member records (rank, hp, max: 21 bytes) */
void portMemberPackWornRecords(unsigned char out[21]);
void portMemberApplyWornRecords(const unsigned char in[21]);

/* A NAMED partner's own face: a partner picture (ICON_155 .. ICON_1B0, the lists' and the HUD's) drawn as that
 * partner's own, never the Paper Mario 64 partner, Pixl or Luigi's partner worn in her place (a chat's speaker, a
 * recap's cast, a sticker). The id is the port's (PORT_ICON_OWN_FACE_BASE ..): icondrv.c draws it in the game icon's
 * frame, portIconTexOverride with every worn look's override off. Other ids come back as they are. */
#define PORT_ICON_OWN_FACE_BASE 0x7900
#define PORT_ICON_OWN_FACE_COUNT 0x60
unsigned portIconOwnFace(unsigned gameIcon);
/* the game's icon an own-face id draws (the id itself when it is none) */
unsigned portIconOwnFaceGame(unsigned iconId);

#ifdef __cplusplus
}
#endif
