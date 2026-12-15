#ifndef PORT_COOP_ABILITIES_H
#define PORT_COOP_ABILITIES_H

/* Players 3 and 4's field moves (Multiplayer > Co-op > "Moves for all", docs/PLAYERS.md "Their field moves"):
 * X on their companion runs that partner's own move from where the companion stands, Mario left free. Goombella
 * tattles (second_player_pc.c), Ms. Mowz sniffs out what's near her, Flurrie blows (Gale Force while X is held),
 * Bobbery lights his fuse and walks to his blast, Koops spins while X is held and slides on its release. Watt worn
 * on Ms. Mowz lights her up, a Pixl worn on a companion runs its own move (port/pixl.h), and the partners whose move
 * carries Mario (Yoshi, Vivian and their Paper Mario 64 looks) trade places with the partner (port/coop_baton.h).
 *
 * One field move at a time in the whole party: a companion's X while the partner's (or another companion's) move
 * runs gets the buzzer, and so does the partner's while a companion's runs.
 *
 * The game's world queries answer for Mario's partner (marioGetPartyId). Where a companion's move asks one, the
 * party id it answers for is the companion's for that call alone (portCoopAbilityScope around it: never across
 * frames, never in Mario's code or the follow AI); everything else is the companion's own state, read by pre-hooks
 * on the queries (Flurrie's rays and breath) or done here (Bobbery's blast, Koops's hits).
 *
 * Online, a guest in seat 3 or 4 presses X in its own game; the host's game runs the move (portCoopGuestAbilityAt)
 * and the world follows by the sync. State in the save-state section (coop_abilities_pc.c). */

#ifdef __cplusplus
extern "C" {
#endif

struct PartyEntry;
struct EventEntry;
struct NpcEntry;

int portCoopAbilitiesOn(void);                  /* setting "coop_moves" (the host's session rule online) */
int portCoopAbilityPress(int h, int down);      /* helper h (1 P3, 2 P4): X down/up; 1 taken, 0 the buzzer */
void portCoopAbilityFrame(void);                /* second_player_pc.c's fieldRoute, each frame: the one running */
int portCoopAbilityRunning(void);               /* a companion's move runs (or a companion's Pixl move) */
int portCoopAbilitySlot(void);                  /* its party slot (1, PORT_PARTY_SLOT_COMPANION), -1 none */
int portCoopAbilityRunningFor(int h);           /* helper h's (1 P3, 2 P4) own move (or its Pixl's) runs now */
int portPartyIdOverride(void);                  /* mario_party.c: marioGetPartyId's answer while >= 0 */
void portCoopAbilityStop(const char* why);      /* room change, battle, scene, seat left, look changed */
void portCoopAbilitiesRegister(void);           /* mods.cpp: the queries' hooks */

/* helper h's companion has a move of its own now (X does something: its tip, the guest's pose), 0 none */
int portCoopAbilityHas(int h);
/* party_move.c through portCoopPartnerWalk: the companion whose move runs is moved by it this frame (1) */
int portCoopAbilityWalk(struct PartyEntry* party);
/* party_*.c's companion wrappers: the override set (on 1) for the companion whose move runs, returning its slot
   (-1: none runs, nothing set), and cleared again (on 0) */
int portCoopAbilityScope(int on);

/* the partner files' companion halves (TARGET_PC blocks there) */
struct EventEntry* portChuchuCompanionSniff(struct PartyEntry* party, int inFollowerSlot); /* party_chuchu.c */
void portChuchuCompanionGone(void);
void portCloudBlowFrame(struct PartyEntry* party, float dir, int blowing); /* party_cloud.c */
void portCloudBlowEnd(struct PartyEntry* party);
int portBomheiExplodeAt(struct PartyEntry* party); /* party_bomhei.c: 1 something gave way */

/* second_player_pc.c's side */
struct PartyEntry* portCoopHelperEntry(int h); /* the character helper h's player walks (helperParty) */
int portCoopHelperRemote(int h);               /* helper h is an online guest's (its X comes as actions) */
int portCoopFieldFree(void);                   /* the field is the players' (fieldControl) */
int portCoopPartnerMoveRunning(void);          /* the partner's own field move runs (abilityRunning) */
int portCoopHelperTattle(int h, int look);     /* helper h's Goombella tattles, drawn as PM64 look (0 hers) (1 begun) */
int portCoopHelperText(int h, struct EventEntry* e); /* a move's text box, read on by helper h's player (1) */
struct NpcEntry* portCoopStrikeFind(float x, float y, float z, float reach); /* an enemy a strike reaches */
int portCoopCompanionStrike(int h, struct NpcEntry* npc); /* a move reached an enemy: helper h's first strike */
int portCoopGuestAbilityAt(int h, int down);   /* the host: seat h + 2's guest's X down/up (1 taken, 0 refused) */
int portCoopFirstStrikeSeat(void);             /* the battle starting is seat 3's or 4's companion's strike, else 0 */

#ifdef __cplusplus
}
#endif

#endif
