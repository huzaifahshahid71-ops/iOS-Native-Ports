#ifndef PORT_COOP_BATON_H
#define PORT_COOP_BATON_H

/* The ability baton (Multiplayer > Co-op > Moves for all, "coop_moves"; docs/PLAYERS.md "Their field moves"):
 * a move that carries Mario works only from the partner's place (Yoshi's ride, Vivian's shadow; Paper Mario 64's
 * Parakarry on Yoshi, Sushie and Bow on Vivian, Lakilester on Flurrie with "pm64_field" 0 (Full); a riding Pixl,
 * Carrie or Dashell, on Yoshi). Player 3's or 4's X on such a companion trades places with the partner: the
 * companion's partner comes out as Mario's partner (wearing the seat's look) and that player walks it and plays its
 * move; Mario's partner until then stands in their companion's place, walked by player 2. The trade goes back by
 * itself: the seat's L or R, its X again once the move has run and ended, 600 frames with no move, Mario's partner
 * changed by Mario's player, before any battle, scene, room change or save, and when the seat is left.
 *
 * Never saved: a save always holds the partner, follower and worn looks from before the trade (cardmgr.c ends the
 * trade before a Save Block's save, and its images made while the game goes on take the ids and looks from before
 * it: portCoopBatonSaveId, portCoopBatonSaveWorn). Online the trade is the host's game's; each guest's game maps
 * its seats from the host's word (portCoopBatonSeat, portCoopBatonGuestWord).
 *
 * The state is in the save-state section (CMakeLists.txt), as second_player_pc.c's, whose party slots it changes.
 *
 * Helpers here are second_player_pc.c's: 0 player 2's character, 1 player 3's companion (the follower's slot; in
 * Brothers mode with a partner out, the partner: portCoopPartnerHelper), 2 player 4's (PORT_PARTY_SLOT_COMPANION). */

#ifdef __cplusplus
extern "C" {
#endif

/* one trade (port/src/common/coop_baton_pc.c's state; here for the record of what a trade keeps) */
typedef struct PortBaton {
    int on;                      /* a trade stands */
    int h;                       /* the helper (1, 2) holding the partner's place */
    int partnerBefore;           /* Mario's partner (1-7) before it */
    int formBefore;              /* helper h's companion before it (a follower form) */
    int lookBefore[2];           /* [0] the seat's companion's look, [1] the partner's own place's (port/spm.h looks) */
    unsigned char wornBefore[8]; /* the worn records before it (portMemberWornGet) */
} PortBaton;

/* a trade stands (in a guest's game: the host's word says one does) */
int portCoopBatonOn(void);
/* second_player_pc.c's helperParty, first: 1 while a trade maps helper h, with *slot its party slot now (the
 * partner's for the helper holding the place; for helper 0, player 2, the place the helper gave up), else 0 */
int portCoopBatonHelperSlot(int h, int* slot);
/* X from helper h (1, 2) on a carrying companion (portCoopBatonCarrying): 1 the press was the baton's (traded; or
 * traded back; or refused with the buzzer and a log line: nothing more to do), 0 not the baton's: not a carrying
 * companion, or the traded seat's X that goes to the move under way (the X routing: as player 2's to port 0).
 * The host's game only (a guest's X comes to the host as an action). On a trade the partner's move starts at once:
 * its X goes to Mario's controller the next frame. */
int portCoopBatonStart(int h);
/* the trade back (why: the log's reason): instant 1 now, whatever runs (a save, a battle, a scene, a seat left);
 * else once no move runs and Mario stands on the ground */
void portCoopBatonEnd(const char* why, int instant);
/* cardmgr.c: a save's party ids (slotIndex 0 the partner, 1 the follower), as they were before a trade standing now */
int portCoopBatonSaveId(int slotIndex, int memberId);
/* cardmgr.c, around an image made while the game goes on (quick resume, an autosave, a co-op guest's copy):
 * pre 1 puts the worn record a trade changed back as before it, pre 0 the trade's again. The worn records move
 * HP with them (look_hp_pc.c), so the image's pouch and worn words agree. No change without a trade. */
void portCoopBatonSaveWorn(int pre);
/* second_player_pc.c's fieldRoute, once a frame, FIRST (before its helpers' input): the end rules, the trade's own
 * X sent on, and the controllers' presses that are the baton's taken off before the helpers read them (the traded
 * seat's L, R and trading-back X, player 2's L and R while it walks the place given up) */
void portCoopBatonFrame(void);
/* helper h's (1, 2) companion, in the look it is drawn in, is a Mario-carrying one (the seat holding the partner's
 * place in a trade: 1) */
int portCoopBatonCarrying(int h);

/* second_player_pc.c: the helper whose player walks Mario's partner when no trade stands: 0 player 2, 1 player 3 in
 * Brothers mode (player 2 is Luigi; Mario has a partner out), -1 nobody (Own partners, a lent partner, Brothers mode
 * without player 3). It walks the place given up in a trade; with no trade, helper 1 by this maps to the partner's
 * place (portCoopBatonHelperSlot), as a trade's seat does, so online seat 3 is the partner's in every game. */
int portCoopPartnerHelper(void);

/* online (statesync_coop_pc.inc, the seats' characters message): the host's word, the seat (3, 4) holding the
 * partner's place, 0 none; a guest's game takes it */
int portCoopBatonSeat(void);
void portCoopBatonGuestWord(int seat);

#ifdef __cplusplus
}
#endif

#endif
