#ifndef PORT_COOP_PARTNERS_H
#define PORT_COOP_PARTNERS_H

/* Co-op players' own partners and levels (Multiplayer > Co-op > Own partners, "coop_own_partners", off by default;
 * docs/PLAYERS.md "Own partners"). In co-op on one screen:
 *   - player 2 walks a partner of their own (the port's lent slot, port/include/port/players.h), never Mario's
 *     current one, picked as players 3 and 4 pick their companions (second_player_pc.c); Mario's partner follows
 *     Mario. In Brothers mode player 2 stays Luigi.
 *   - players 2-4 each have a level, Star Points, HP, FP and BP of their own (coop_partners_pc.c): level 1 is
 *     10 HP, 5 FP, 3 BP; each 100 Star Points a level, HP +5, FP +5 and BP +3 in turn.
 *   - in battle a player's partner fights in the partner's slot (port/src/aurora/coop_partners_aurora.c) with their
 *     HP and FP in place of its rank's HP and Mario's FP, and their own badge set paid from their own BP
 *     (port/include/port/gameplus.h's co-op badges). Player 2's own partner is the battle's partner when the battle
 *     lets partners change; after it, Mario's own partner is his again.
 *   - every defeated enemy is worth Star Points to each player by the game's formula against their own level; a
 *     player gets them when their partner fought.
 * Kept in the save file's Paper Cut block ("coop.p2=..." lines, port/include/port/cardsave_pc.h): old saves load
 * at level 1, older builds ignore the lines. Off online and in replays. The state is in the save-state section. */

#ifdef __cplusplus
extern "C" {
#endif

/* the switch on, co-op on one screen (not online, not a replay, no versus fight) */
int portCoopOwnPartnersOn(void);

/* player (2-4)'s stats now; 0 when player is out of range */
typedef struct PortCoopStats {
    int level, starPoints;
    int hp, maxHp, fp, maxFp, bp;
} PortCoopStats;
int portCoopPartnersStats(int player, PortCoopStats* out);
/* player (2-4)'s own BP while the switch is on, -1 otherwise (the co-op badges' BP then Mario's free BP) */
int portCoopPartnersBp(int player);

/* The save file's Paper Cut block (save_files.cpp): the lines for a save (out, at most cap bytes with the NUL: whole
 * lines only; its length), a block loaded (its lines read, every player back to level 1 first), a new game. */
int portCoopPartnersSaveLines(char* out, int cap);
void portCoopPartnersLoadBlock(const char* text);
void portCoopPartnersNewFile(void);

/* Battle (coop_partners_aurora.c and battle code): */
/* Btl_UnitSetup, before it: this battle's state cleared */
void portCoopPartnersBattleBegin(void);
/* the partner unit (by its unit id, 0..BATTLE_UNIT_MAX-1) is player (2-4)'s with their own stats, 0 not */
void portCoopPartnersSetUnitPlayer(int unitId, int player);
int portCoopPartnersUnitPlayer(int unitId);
/* the unit (a BattleUnit*) is a partner fighting with a player's own stats: that player (2-4), else 0 */
int portCoopPartnersUnitOwn(const void* unit);
/* a player's partner fought this frame (standing): their Star Points are theirs at the end */
void portCoopPartnersJoined(int player);
/* btlevtcmd_GetExp: an enemy (a BattleUnit*) defeated; each player's Star Points for it by their own level */
void portCoopPartnersEnemyExp(const void* unit);
/* the battle won (battle_seq_end.c, as Mario's Star Points are counted): each player who fought gets theirs */
void portCoopPartnersBattleWon(void);
/* a player's HP and FP after a battle or a partner swap (BtlUnit_SetParamToPouch) */
void portCoopPartnersStore(int player, int hp, int fp);
/* the battle's end (battle_seq_end.c, before marioPartyEntry): the partner the field gets. Mario's own partner
 * (member 1-7, 0 none) when player 2's own partner took the battle's slot, else -1 (the game's own: the last one
 * that fought). Remembered by coop_partners_aurora.c's setup. */
int portCoopPartnersFieldPartner(void);
void portCoopPartnersSetMarioPartner(int member);

/* each frame (second_player_pc.c's route): level-up notices in the field, HP and FP filled when Mario's are */
void portCoopPartnersFrame(void);

/* mods.cpp: the battle's hooks (coop_partners_aurora.c) */
void portCoopPartnersRegister(void);
/* mods.cpp: the partner relay's free switch on player 3's or 4's turn (partner_relay_aurora.c) */
void portCoopRelayRegister(void);

/* second_player_pc.c: player 2's own partner (a partner member 1-7 Mario has, not his own partner), 0 none */
int portCoopOwnPartnerOf(int player);

#ifdef __cplusplus
}
#endif

#endif
