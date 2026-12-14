#ifndef PORT_COOP_EXTRAS_H
#define PORT_COOP_EXTRAS_H

/* Players 3 and 4 in battle: their own fighters (Multiplayer > Brothers and teams > Four fighters, "four_fighters",
 * on by default; docs/PLAYERS.md "Players 3 and 4 in battle").
 *
 * Player 3's and player 4's companions fight beside Mario and his partner as units of their own: an extra is a
 * partner-kind unit on Mario's side that the game never takes for "the partner" (UNIT_FLAG_NOT_ACTIVE_PARTNER, which
 * BattleGetPartyPtr skips), except while it acts, when BattleGetPartyPtr gives it (its menu, its moves' scripts, its
 * partner change, its FP costs and action commands then see it as the partner, as Brothers mode's Luigi is "Mario"
 * while he acts). Turns, enemy targeting, pinch checks and Life Shrooms are kind-based in the game and need nothing.
 *   - which battles: every one except those that keep the party as the story has it (no partner change, no player
 *     entry, may be lost), a tutorial's, a versus fight, and a few scripted bosses (by enemy kind). Raids and the Pit
 *     have them. The dungeon master's seat has none.
 *   - each is its seat's companion's partner (1-7), joined, not Mario's partner nor the other extra's, with HP left,
 *     as the party's worn member of that partner (a Paper Mario 64 partner or a Pixl in its place fights as one).
 *   - its HP at the end goes to that partner's own HP (BtlUnit_SetParamToPouch), as a partner swapped out's does;
 *     its FP is Mario's (with Own partners: its player's own). Nothing of the extra units is saved.
 *   - each extra standing makes every enemy 35 % tougher (max HP, rounded up); not in raids (their HP counts players).
 *   - Vivian's Veil and Koops' Shell Shield are Mario's partner's alone; duo moves and Bros. Attacks too.
 *   - Sweet Treat and Sweet Feast heal them, Power Lift raises them, as the partner.
 *   - an extra's Change Partner works (Quick Change makes it free); its seat's companion is the partner it ended
 *     with after the battle.
 *   - with extras in a battle the partner relay stands down: the partner is player 2's (second_player_pc.c).
 *   - every ally is a player's: in Brothers mode (player 2 is Luigi) player 3 plays Mario's partner, in the field and
 *     in battle, and brings no fighter; only player 4's stands: Mario, Luigi, the partner and player 4's, four at
 *     most (three players: no extra).
 * The table describes the battle under way only (rebuilt at each Btl_UnitSetup); its state is in the save-state
 * section. The game hooks are port/src/aurora/coop_extras_aurora.c (none in a build without code mods: no extras). */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_EXTRAS_MAX 2 /* players 3 and 4 */
/* a greyed-out move's reason in an extra's list (battle_seq_command.c: its message pc_duo_extras_only) */
#define PORT_EXTRAS_REASON 0x53

typedef struct PortExtra {
    int seat;   /* 3 or 4 (co-op seat), 0 empty */
    int unitId; /* battle unit id, -1 none */
    int member; /* party member (1-7, the engine) it stands as */
    int worn;   /* portMemberWorn(member) at entry (8..28 a PM64 partner / Pixl member, else = member) */
} PortExtra;

/* the setting "four_fighters" on (online: the host's session rule), and no versus fight */
int portCoopExtrasOn(void);
/* extras in this battle (0-2) */
int portCoopExtrasStanding(void);
/* extras entered this battle, standing or not, the table already written back at its end included (the partner
   relay stands down for the whole battle): 0 outside a battle */
int portCoopExtrasStoodThisBattle(void);
/* row i (0..1), NULL none */
const PortExtra* portCoopExtraAt(int i);
/* row i's unit (a BattleUnit*), NULL none */
void* portCoopExtraUnitPtr(int i);
/* 3 or 4: the seat whose extra this unit (a BattleUnit*) is, else 0 */
int portCoopExtraUnit(const void* unit);
/* the acting extra's BattleUnit*, else NULL (its act in the player phase, not the battle's end) */
void* portCoopExtraActing(void);
/* that seat (3, 4) has a unit standing in this battle, KO'd or not (the crowd: not idle) */
int portCoopExtraSeatHas(int seat);
/* statuswindow.c and the crowd: the main partner (the game's, never an acting extra) for party (BattleGetPartyPtr's
   answer; wp a BattleWork*); party NULL: the main partner found */
void* portCoopExtrasHudParty(void* wp, void* party);
/* Change Partner's list: another unit of Mario's side than the one changing stands as this engine (1-7) */
int portCoopExtrasEngineTaken(int engine);
/* D5: the weapon (a BattleWeapon*) may be used by this unit (a BattleUnit*): 0 for an extra's Veil or Shell Shield
   (and their copies: a Legend move, a Paper Mario 64 partner's on those engines that guards Mario) */
int portCoopExtrasWeaponAllowed(const void* unit, const void* weapon);
/* each standing extra's unit (a BattleUnit*), KO'd ones too */
void portCoopExtrasEach(void (*fn)(void* unit, void* ctx), void* ctx);
/* battle_seq_end.c, the victory's end of statuses (beside the partner's): each extra's cleared, Koops' flip undone */
void portCoopExtrasEndStatuses(void);
/* battle_seq_end.c, beside portBrothersLevelUp: each extra full with the new maximums */
void portCoopExtrasLevelUp(void);
/* battle_seq_end.c, the victory's data event 0x40 (the Star Points' cheer) of each extra standing (the event ids go
   in their attackEventId, as the partner's) */
void portCoopExtrasVictoryEvents(void);
/* battle_seq_end.c, the level-up's sparkle and the victory's end pose (0x2A) on each extra standing */
void portCoopExtrasLevelUpEffects(void);
void portCoopExtrasVictoryPose(void);

/* Script helper (sac_genki.c, sac_muki.c): CALL(portEvtCoopExtraNext, LW(i), LW(u)): from row LW(i) on, the next
   extra standing (not KO'd): its unit id in LW(u) and LW(i) past it; LW(u) -1 when there are no more */
struct EventEntry;
int portEvtCoopExtraNext(struct EventEntry* event, int isFirstCall);
/* sac_genki.c's recover_cmd_disable: Bowser's command blocks off each extra too */
void portCoopExtrasCommandBlocksOff(void);

/* The battle's decision (coop_extras_aurora.c's Btl_UnitSetup, before it): fbatInfo a FieldBattleInfo*.
 * Plan: which seats would bring an extra (bit 0 seat 3, bit 1 seat 4) and as which partner and worn member, from this
 * game's own field (no table touched). Begin: the table built for this battle; in an online battle from player 1's
 * game's word (portStateSyncBattleExtras: who could stand, in every game alike), the battle's own rules applied to
 * it here; 1 when an extra will stand. */
int portCoopExtrasPlan(const void* fbatInfo, int member[PORT_EXTRAS_MAX], int worn[PORT_EXTRAS_MAX]);
int portCoopExtrasBegin(void* wp);
/* the battle's entries (coop_extras_aurora.c, Btl_UnitSetup after it): row i's unit entered (-1 none: the row
   dropped), and the strike that began it (seat 3, 4, 0 none: portCoopFirstStrikeSeat, read as the battle is set up) */
void portCoopExtrasSetUnit(int i, int unitId);
void portCoopExtrasSetStrike(int seat);
int portCoopExtrasStrike(void);
/* a partner change by the acting extra (BattleChangeParty): row i's unit is now unitId as member (1-7) */
void portCoopExtrasChanged(int i, int unitId, int member, int worn);
/* the row (0, 1) of this unit (a BattleUnit*), -1 none */
int portCoopExtrasRow(const void* unit);
/* the partner (1-7) row i stood as when the battle began, 0 none */
int portCoopExtrasStartMember(int i);
/* the battle is over (its stats written back): the table empty */
void portCoopExtrasClear(void);
/* the enemy HP scaling for this battle: x100 (100 none; 135 one extra, 170 two) */
int portCoopExtrasEnemyHpPercent(void);
/* each battle frame (battleMain, after it): a unit a script took away leaves the table; Own partners' Star Points for
   an extra's player; whose turn it is, in the log */
void portCoopExtrasBattleFrame(void);
/* the battle's end (BattleSetMarioParamToFieldBattle, after it): each extra's HP to its partner's own, a seat's
   companion the partner it ended with (D7); then the table empty */
void portCoopExtrasWriteBack(void);

/* mods.cpp, after portBrothersRegister and portCoopPartnersRegister (coop_extras_aurora.c) */
void portCoopExtrasRegister(void);
/* mods.cpp, after portCoopExtrasRegister: the extras' HP bars (coop_extras_hud_aurora.c) */
void portCoopExtrasHudRegister(void);

/* Tests (src/battle/battle.c; the input script's "extra_sleep N", "extra_confuse N", "extra_hp N"): player 3's extra
   (else player 4's) asleep or confused for N turns, or at N HP (1 to its maximum); 1 if set */
int portExtraSleepTest(int turns);
int portExtraConfuseTest(int turns);
int portExtraHpTest(int hp);

/* implemented in second_player_pc.c: */
/* the partner (1-7) seat 3/4 brings to a battle, 0 none */
int portCoopExtraSeatMember(int seat);
/* D7: the seat's field companion becomes member (1-7) after the battle */
void portCoopCompanionAfterBattle(int seat, int member);
/* the battle starting began with player 3's or 4's first strike in the field (B on an enemy): their seat (3, 4),
   else 0 */
int portCoopFirstStrikeSeat(void);

#ifdef __cplusplus
}
#endif

#endif
