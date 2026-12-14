#ifndef PORT_BROTHERS_H
#define PORT_BROTHERS_H

/* Brothers mode (setting "brothers_mode", off by default; docs/BROTHERS.md):
 * Luigi joins Mario as a second hero, played by the second controller.
 *
 * In the field (port/src/common/brothers_pc.c) Luigi is a walker of the
 * game's own party code in a party slot of the port's own (party.c's
 * partyPtrTbl[PORT_PARTY_SLOT_LUIGI], port/include/port/players.h), so he walks, falls and lands with the partners' collision;
 * no script, save or menu ever sees that slot. His model is Play as Luigi's
 * (c_luigi_pc, with his hammer). The second player's stick walks him, A jumps
 * (a hit from below works a block), B swings his hammer (blocks, switches);
 * left alone he follows Mario's steps, hopping where Mario jumped, and he is
 * brought back to Mario's side when he falls, gets stuck or is left far
 * behind. He steps out of sight for pipes, paper forms, Yoshi rides and the
 * like, and comes back beside Mario after them and after every room change.
 * The camera keeps both brothers in view.
 *
 * In battle (port/src/aurora/brothers_aurora.c) Luigi is a second Mario unit
 * on Mario's side, as a versus fight's Luigi is on the other side: Mario's
 * moves, badges and items (the brothers share the pouch, the badges and Star
 * Power), his own HP and FP (as high as Mario's; kept between battles, healed
 * in the field with Mario), his own turn with the second controller, his own
 * guards. The battle is lost when both brothers are down. While Luigi acts,
 * the game's "Mario" is Luigi.
 *
 * Everything follows from the settings online already sends and from the
 * second controller's input, so online lockstep stays deterministic.
 * Off, every hook returns at once and the game is as it was. */

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct PartyEntry;
struct NpcEntry;

/* The mode is on and Luigi can be there: the setting, Mario himself (not
 * Peach or Bowser), no versus fight. */
int portBrothersOn(void);
/* The setting alone (Play as Luigi stays out of Brothers mode: luigi_pc.c). */
int portBrothersSetting(void);

/* --- Luigi as the partner ("brothers_luigi_partner", off by default; docs/BROTHERS.md) ---
 * With Brothers mode on (online too: the host's setting), Luigi takes the partner's place: the partner
 * walks unseen, Luigi behind Mario, and in battle Luigi stands where the partner would with a partner's
 * strength (HP of his own, the P badges, Mario's FP, a jump and hammer set). The partner comes out
 * whenever it is needed (its field move used, a scene that moves it, picked in the wheel or the Start
 * menu) and goes back a few seconds after; the partner swap control sends it back at once. Story battles
 * that can't be fled (bosses and scripted fights) keep the partner beside the brothers. */
int portBrothersLuigiPartner(void);
/* in the field, the partner walks unseen for Luigi now (Luigi as the partner, the partner not out): online, the
 * word this game sends says so, and no other game draws it (statesync_pc.c) */
int portBrothersPartnerUnseen(void);
/* gameplus_pc.c's quick swap, its control pressed: 1 when the partner was out and went back (Luigi again;
 * the press is taken), 0 else */
int portBrothersPartnerBack(void);
/* unit (a BattleUnit*) is Luigi standing in the partner's place this battle */
int portBrothersPartnerUnit(const void* unit);
/* battle_seq_command.c's Jump and Hammer lists: how many of badge (a jump or hammer badge) count for the
 * acting unit: the pouch's worn count (n), or for Luigi as the partner his own moves' */
int portBrothersWeaponBadge(const void* unit, int badge, int n);
/* brothers_aurora.c, Btl_UnitSetup before it: this battle's partner left out for Luigi (1), or kept (0) */
int portBrothersPartnerBattle(int battleFlags);
/* Luigi's HP as the partner (10, and 5 more for each boots and hammer upgrade; HP Plus P's 5 more each) */
int portBrothersPartnerMaxHp(void);
/* this battle left the partner out for Luigi (brothers_aurora.c's) */
void portBrothersSetPartnerBattle(int on);
/* ... and whether it did (battle_seq_end.c: the field's partner is kept, not put away, after it) */
int portBrothersPartnerLeftOut(void);
/* brothers_aurora.c, each battle frame (battleMain): as a partner's, the brothers' FP is one (Mario's) */
void portBrothersBattleFrame(void);

/* --- the field (party.c, party_move.c, mario_cam.c) --- */

/* partyMain, once a field frame before the partners move: Luigi made, put
 * back or taken away as the mode and the scene say; the second player's
 * buttons read. */
void portBrothersFieldFrame(void);
/* partyWalkMain: Luigi's walk for this frame (party is his entry): 1 done
 * (the game's footmark walk is not run for him), 0 for any other entry. */
int portBrothersWalk(struct PartyEntry* party);
/* marioUpdateCam, after it set the camera's target from Mario: moved toward
 * Luigi (eased, at most half-way) so both stay in view. */
void portBrothersCamera(float* x, float* z);
/* party is Luigi's entry */
int portBrothersIsLuigi(const struct PartyEntry* party);
/* Luigi's entry, or NULL (the co-op tag over him) */
struct PartyEntry* portBrothersFieldLuigi(void);
/* the second player is walking him now (else he follows Mario) */
int portBrothersDriven(void);
/* his player's walk took him somewhere no step takes him (coop_camera.h portCoopSolidStep): back beside Mario */
void portBrothersPutBack(void);
/* Luigi is in the field (shown, or out of sight for a pipe and the like):
 * his HP and FP on the HUD (brothers_aurora.c) */
int portBrothersInField(void);
/* fbatHitCheck's post hook (brothers_aurora.c registers it): when the
 * game's own checks hit nothing, Luigi's hammer coming down on an NPC is a
 * hit as Mario's (an enemy: the first strike and the battle). */
void portBrothersFbatHitPost(struct NpcEntry** r, uint32_t flags, void* result);
/* --- the story's own Luigi (docs/BROTHERS.md): never two Luigis at once ---
 * Between chapters in Rogueport (gor_00 to gor_04) the story's Luigi NPC is out of sight (hidden, intangible) and
 * stands where Luigi does; Mario facing his brother with A gets the story's Luigi's talk and stories. Elsewhere
 * (Mario's house, the scenes he plays a part in) the story's Luigi stays and ours waits out of sight.
 * npc is that NPC out of sight (fbatEncountCheck's talk check passes it over) */
int portBrothersStandIn(const struct NpcEntry* npc);
/* fbatEncountCheck, no NPC of the game's in reach: that NPC when Mario faces his brother near enough (his talk
 * target), else NULL */
struct NpcEntry* portBrothersStandInTalk(void);
/* --- Luigi's own first strikes (GitHub #127): his jump, hammer or spin on an enemy opens the battle with his jump
 * or hammer, done by his unit (the first strike's own weapon and timing; his action command his controller's) ---
 * fbatEncountCheck (npcdrv.c), after portCoopFieldTouch: his touch coming down on the enemy (falling, as the game
 * takes Mario's stomp) is a jump's first strike (kind: the hit's u32, changed), not a plain contact */
struct NpcEntry* portBrothersStompHit(struct NpcEntry* found, void* kind);
/* pm64_spin_pc.c: his spin's Spin Attack reached npc (its first strike his) */
void portBrothersSpinStrike(struct NpcEntry* npc);
/* fbatEncountCheck, the battle with npc started (kind its hit): the first strike his or not, kept for the battle;
 * 1 when it is his jump's (Mario's bounce off the enemy is then his) */
int portBrothersStrikeTaken(struct NpcEntry* npc, uint32_t kind);
/* brothers_aurora.c, btlseqFirstAct's first step (wp a BattleWork*): this battle opens with his strike (1) */
int portBrothersFirstStrike(void* wp);
/* ... BattleGetFirstAttackUnit: *a his unit while it does (1), else 0 and *a as the game had it */
int portBrothersFirstStriker(void* wp, void** a);

/* A heal for both heroes (sac_genki.c's Sweet Treat and Sweet Feast, the audience's BINGO!, Paper Mario 64's
 * Refresh): CALL(portEvtBrothersOther, who, LW(u), LW(f)): the other brother of who (a unit id, or BTL_UNIT_SELF,
 * BTL_UNIT_MARIO...: Luigi for Mario, Mario for Luigi) in u (-1: none, or down), and f 1 when his FP is his own
 * (0: Luigi as the partner, the brothers' FP one, Mario's) */
struct EventEntry;
int portEvtBrothersOther(struct EventEntry* event, int isFirstCall);

/* seq_load.c, a file started or loaded (after its party is cleared): Luigi
 * comes in again with the next field frame, his HP and FP full. */
void portBrothersReset(void);
/* warp_pc.c, Continue of a quick resume save: Luigi's HP and FP as the snapshot had them (its sidecar's
 * "luigi=" line), taken by the next portBrothersReset of that file slot instead of full */
void portBrothersResumeStats(int slot, int hp, int fp);

/* --- battle --- */

/* unit (a BattleUnit*) is Luigi's unit in this battle */
int portBrothersLuigiUnit(const void* unit);
/* this battle's brothers: Mario's unit id and Luigi's (whoever acts); 1 when both are here, else 0 (-1s) */
int portBrothersBattleIds(int* mario, int* luigi);
/* a second player plays Luigi (the second controller is there): Bros. Attacks' beats each on their own
 * controller's A; 0: one player, A Mario's and B Luigi's (bros_attacks_pc.c) */
int portBrothersTwoPlayers(void);
/* brothers_aurora.c: the unit made for Luigi in this battle (-1 none) */
void portBrothersSetLuigiUnit(int unitId);
/* Luigi has the turn now (choosing, aiming, his action commands) */
int portBrothersLuigiActs(void);
/* Luigi's HP and FP between battles (max: Mario's) */
void portBrothersGetStats(int* hp, int* fp);
void portBrothersSetStats(int hp, int fp);
/* The field's heals are his too (docs/BROTHERS.md). A rest or a heal that fills Mario (a Heart Block, an
 * inn's or a bed's rest, Chet Rippo's, evt_pouch_mario_recovery): Luigi full too, whether or not Mario was
 * (why: for the log). */
void portBrothersHealFull(const char* why);
/* pouchSetHP / pouchSetFP between battles: what Mario was given (the number asked for over what he had, before
 * his maximum cut it: an item on a Mario who is full still heals Luigi), Luigi gets too. */
void portBrothersHealMario(int hp, int fp);
/* battle_seq_end.c, a level-up's: Luigi's unit's maximums the new ones and full, as Mario's */
void portBrothersLevelUp(void);
/* statuswindow.c, the battle HUD's "Mario": Mario's own unit, also while Luigi acts (the game's Mario is his
 * then; his numbers have their own HUD, brothers_aurora.c); wp a BattleWork*, mario what the game named */
void* portBrothersHudMario(void* wp, void* mario);

/* second_player_pc.c's makeKey hook, while the mode is on: the second
 * controller read as the first for Luigi's turn in battle. 1 while Luigi
 * has the turn (co-op's routing stays out of it); 0 else (co-op's routing:
 * players 3 and 4's turns with their companions' partners). */
int portBrothersRoute(int secondPad);
/* second_player_pc.c's makeKey hook, each frame before any routing (versus
 * fights too): duo moves' Bros. moves (port/include/port/duo.h: the other
 * hero, Luigi's controller), and who plays the halves: two players with the
 * second controller there, else one (A Mario, B Luigi); duo's own rule with
 * the mode off. */
void portBrothersDuoFrame(int secondPad);
/* The defender's guard pad record (a BattleWorkPad*) for a hit on unit:
 * Luigi's guards are the second controller's; *handled is 1 for Luigi's
 * unit while the mode is on (else co-op's rule: the partner's guards are
 * player 1's, or player 3's or 4's with their companion's partner). */
void* portBrothersGuardPad(const void* unit, int secondPad, int* handled);

/* mods.cpp: the battle's hooks (Luigi's unit, the game's "Mario" while he
 * acts, his HUD), registered once. */
void portBrothersRegister(void);

#ifdef __cplusplus
}
#endif

#endif
