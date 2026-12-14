#ifndef PORT_LEGEND_RANK_H
#define PORT_LEGEND_RANK_H
/* Legend rank (port/src/common/legend_rank_pc.c, docs/LEGEND_RANK.md): a fourth partner rank after Ultra.
 *
 * - The setting "rules_legend_rank" (Gameplay; off by default, a rule change: Console-accurate turns it off). It
 *   is off online (a shared session plays the partners as the game has them) and the "rules_" prefix makes it the
 *   host's in any case (port/include/port/online_local.h).
 * - Merlon (gor_02) offers it once Bonetail is beaten at the bottom of the Pit of 100 Trials, for every partner
 *   at Ultra rank, when nobody with Mario can be raised to Super or Ultra any more: 6 Shine Sprites each.
 * - Kept in Paper Cut's own save words: one GSWF a partner (port/include/port/save_words.h, LEGEND); the game's
 *   own ranks stay as they are (Ultra), so an old save and a save opened with the setting off are the game's.
 * - A Legend partner has more HP (the last rank's step again: _party_max_hp_table's Ultra minus Super), its rank
 *   stars in the Legend colour in Merlon's list and its third rank icon on the Party screen, and one more move:
 *   a variant of one of its own, with the game's animations, effects and action commands.
 *
 * $TTYD_PARTY_RANK=3 (trace_pc.c): every partner at Ultra and Legend at the start. */
#ifdef __cplusplus
extern "C" {
#endif

struct BattleCommand;
struct BattleWeapon;

/* the price at Merlon, in Shine Sprites */
#define PORT_LEGEND_PRICE 6

/* the setting is on now (not Console-accurate, not online) */
int portLegendOn(void);
/* partner (1-7, the pouch's party ids) is at Legend rank now: the setting on, its flag set, the game's rank Ultra */
int portLegendRank(int party);
/* sets or clears partner's Legend flag (rank: the 0-3 Merlon's scripts count in; 3 Legend) */
void portLegendSetRank(int party, int rank);
/* the Legend move of partner (1-7), or NULL (not a TTYD partner) */
struct BattleWeapon* portLegendWeapon(int party);
/* battle_seq_command.c: the partner's move list (type 6) gets its Legend move after its own */
void portLegendAddWeapons(struct BattleCommand* cmd, int type, int* num);
/* winmgr.c: Merlon's partner list is choosing for Legend rank now (rows: Ultra partners not Legend yet) */
int portLegendPicking(void);
int portLegendCanRaise(int party);
/* the Legend colour (the rank stars and icons drawn with it): a slow shimmer, as an RGBA tint */
void portLegendColor(unsigned char* r, unsigned char* g, unsigned char* b);
/* msgSearch: Legend rank's texts (the moves' names and help, Merlon's lines), or NULL */
const char* portLegendMsg(const char* tag);
/* trace_pc.c: $TTYD_PARTY_RANK=3 (every partner Legend) and the start's "[legend]" lines */
void portLegendTraceStart(int setAll);

#ifdef __cplusplus
}
#endif

/* Merlon's Legend offer (rels/gor/src/gor_02.c): LW(0) 0 none (the game's own talk goes on), 1 talked and done,
 * 2 a partner made Legend (the ceremony is gor_02's: its powerupya_party_lank_rtn, then pc_legend_done) */
#if defined(TARGET_PC) && !defined(__cplusplus)
#include "evt/evt_cmd.h"
extern EvtWord portLegendMerlon[];
/* Bonetail's hoard (rels/jon/src/jon.c): 6 Shine Sprites, each shown as the game's own item get, the first time
 * Bonetail falls and on every later trip that reaches floor 100 (the game's 42 Shine Sprites all go to Ultra ranks,
 * so Merlon's 6 had no other source). Off with Legend rank (its setting, Console-accurate, online). */
extern EvtWord portLegendHoard[];
/* every Pit floor's setup (jon.c enemy_setup): a trip that hasn't reached floor 100 may take the hoard again */
extern EvtWord portLegendPitFloor[];
#endif
#endif
