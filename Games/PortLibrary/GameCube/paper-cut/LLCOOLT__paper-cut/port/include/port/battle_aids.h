#ifndef PORT_BATTLE_AIDS_H
#define PORT_BATTLE_AIDS_H

/* Battle aids, each its own setting, off by default and tagged Experimental (the rows:
 * port/settings/features/battle_aids.cpp; the game's side: port/src/common/battle_aids_pc.c, the retry's save
 * state port/src/aurora/battle_retry_aurora.c):
 *
 * - Damage preview ("damage_preview", Accessibility > Ways to play; display only): while Mario or the partner
 *   picks a target, the HP damage one hit of the move would do shows beside the hand over each enemy it aims at,
 *   once that enemy's HP shows (Tattled, See enemy HP, Paper Mario 64's Peekaboo). The game's own sum
 *   (battle_damage.c BattleCalculateDamage) with the move's action command landed: the badges, Charge, the
 *   enemy's Defense for the move's element, its statuses. "up to N" where the result can come out lower or
 *   miss: an action command, All or Nothing, a dodge the enemy may roll (Dodgy, lucky badges, the move's own
 *   accuracy, Dizzy, fog). "heals N" for an element it soaks up, "misses" for a hit that can't land
 *   (intangible, veiled, an evasive part), "hurts back" for one its spikes, fire or ice stop (no damage). Moves
 *   whose damage their minigame decides (outputParams) show nothing.
 * - Retry this battle ("battle_retry", Helpers > Skip and rewind; changes play): a Tactics entry, Retry,
 *   starts the battle again from the moment it began (a save state taken then, the Game Over retry's own
 *   slot): items, coins, HP and Star Power as they were. Press it twice (the first press asks). Not on a
 *   hardcore file, in a mode (a run, a leaderboard's), online or in a replay, nor where save states can't be
 *   made; not listed when Tactics already holds its seven entries.
 * - Calmer camera ("calm_camera", Accessibility > Seeing; changes play: the menu waits for the camera): the
 *   battle camera's swoops and zooms come at most halfway from its usual place over the stage, and its fast
 *   moves glide at the gentle speed; shakes are Less screen shake's. Room transitions' page turns (Display)
 *   become the plain fade.
 * - Audience requests ("audience_requests", Adventure > Twists; changes play): now and then (one battle in
 *   six, once a fight) the crowd calls out a wish; granting it before the battle ends pays fans, and the
 *   harder ones Star Power (coins before Mario has any) as well. Not online, in a replay, versus, or a mode.
 *
 * Tests ($TTYD_RULE_TRACE=1): "[rule] damage_preview on/off: ...", "[rule] battle_retry ...", "[rule]
 * calm_camera ...", "[rule] audience_requests ..."; always: "[preview] <name>: <text>", "[retry] ...",
 * "[crowd] request: <wish>", "[crowd] granted: <wish> (...)", "[crowd] missed: <wish>". $TTYD_CROWD_REQUEST=<n>
 * calls wish n (battle_aids_pc.c kWish's order) in every battle that can have one. */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleUnit;
struct BattleUnitPart;
struct BattleWeapon;

/* battle_damage.c: what one hit of weapon by attacker does to target's part, with no side effects:
 * PORT_PREVIEW_* below, the amount in *amount, *upTo 1 when the real hit may do less */
enum {
    PORT_PREVIEW_NONE = 0, /* nothing to show (no HP damage, its minigame decides it) */
    PORT_PREVIEW_DAMAGE,
    PORT_PREVIEW_HEAL,
    PORT_PREVIEW_MISS,
    PORT_PREVIEW_HURTS_BACK,
};
int portBattleDamagePreview(struct BattleUnit* attacker, struct BattleUnit* target, struct BattleUnitPart* part,
                            struct BattleWeapon* weapon, int* amount, int* upTo);

/* battle_seq_command.c's read-aloud words for a target: the preview's (the game's encoding, as its others) into out; 0 none */
int portDamagePreviewWords(struct BattleUnit* unit, struct BattleUnitPart* part, char* out, unsigned size);

/* each game frame (gameplus_pc.c portGameplusFrame): the preview's drawing, the crowd's requests */
void portBattleAidsFrame(void);

/* 1 in a battle while the game has its HUD down: the HP, FP and Star Power window closed (an attack, its action
 * command), or the battle's end under way (Star Points, the results). A notice of the battle's own over the top
 * (a puzzle's or the battle maker's goal) waits meanwhile, as the HUD does. 0 out of a battle. */
int portBattleHudDown(void);

/* --- Retry this battle --- */
/* seq_battle.c, as a battle begins (its first turn not yet played): the retry point */
void portBattleRetryStart(void);
/* battle_seq_command.c _btlcmd_MakeOperationTable: 1 when Tactics lists Retry now */
int portBattleRetryOffered(void);
/* the entry chosen: 1 once the retry is under way (the second press), 0 while it asks */
int portBattleRetryChosen(void);
/* savestate_aurora.c: the retry slot put back (this battle's, Game Over's, Bowser's stage): the per-battle notes
   kept outside the state start over (battle_aids_pc.c) */
void portBattleRetryLoaded(void);
/* its Tactics entry's name and help (msgSearch tags, below) */
#define PORT_OPERATION_RETRY 0x51
#define PORT_RETRY_NAME_TAG "pc_btlaid_retry"
#define PORT_RETRY_HELP_TAG "pc_btlaid_retry_help"
/* msgdrv.c msgSearch: these texts (pc_btlaid_*), or NULL */
const char* portBattleAidsMsg(const char* tag);

/* --- Status odds, Badges in battle, Easier First Strikes, Danger lines (port/src/common/battle_aids_pc.c; the
 *     badges' list port/src/common/battle_badges_pc.c) ---
 *
 * - Status odds ("status_odds", Accessibility > Ways to play; display only, on by default): while Mario or the
 *   partner picks a target whose HP shows, each status the move can give it (Sleepy Stomp's sleep, Dizzy Dial's,
 *   Fright Mask's fright...) shows beside the hand with its chance: sure, likely (half or more), unlikely, or
 *   immune, with the percent. The game's own sum (battle_damage.c BattleSetStatusDamage): the move's chance, the
 *   enemy's vulnerability, its immunities (its parts', Allergic, Feeling Fine), the level difference for Gale Force.
 *   With Damage preview on, under its number.
 * - Badges in battle ("battle_badges", Accessibility > Ways to play; 0 off, 1 see them, 2 change them; 1 by
 *   default): Tactics gets Badges, a list of the badges worn (Mario's, and the P badges the partner's) with each
 *   one's description. On "Change them", on Mario's turn, every badge Mario has is listed and A puts one on or
 *   takes it off as on the Start menu (its BP); leaving the list with a change made uses Mario's turn. HP Plus and
 *   FP Plus taken off bring HP and FP down to the new most; put on, they never heal. Changing is not offered online,
 *   in a replay or versus, in a tutorial's battle, or in a mode with badges of its own (a run, Pit of 1000's).
 * - Easier First Strikes ("easy_first_strike", Adventure > Style and hero; changes play, off by default): every
 *   enemy's reach for Mario's and the partner's field hits a step wider (the hammer's head, a shell, a bomb: 8
 *   units; a stomp: 8 across), as the remake does for Piders and Arantulas (whose own +20 stays). An enemy touching
 *   Mario is not widened: its own First Strike is as ever.
 * - Danger lines ("danger_lines", Accessibility > Ways to play; display only, on by default): with a badge worn that
 *   works in Danger or Peril (Power Rush, Mega Rush, Close Call, Last Stand, their P forms, the port's badges that
 *   count as them), a slim bar under that HP banner shows HP, with marks where Danger (5 HP) and Peril (1) begin.
 *
 * Tests ($TTYD_RULE_TRACE=1): "[rule] status_odds ...", "[rule] easy_first_strike ...", "[rule] danger_lines ...";
 * always: "[odds] <move> (kind 0x..): <words>", "[badges] ...", "[danger] ...". */
struct NpcEntry;
/* battle_damage.c: the statuses weapon could give target's part when the hit lands: their types (the game's
   order: 1 sleep ... 27 KO) and chances (percent) in types[] and chances[], at most max; returns how many */
int portBattleStatusOdds(struct BattleUnit* attacker, struct BattleUnit* target, struct BattleUnitPart* part,
                         struct BattleWeapon* weapon, int* types, int* chances, int max);
/* npcdrv.c _npcHitCheckSphere: the reach r of Mario's or the partner's hit on this field NPC (the hammer's head,
   a shell, a bomb), wider for an enemy */
float portEasyFirstStrikeReach(struct NpcEntry* npc, float r);
/* npcdrv.c fbatHitCheck: how much farther across a stomp lands on an enemy (0: off) */
float portEasyFirstStrikeStomp(void);
/* statuswindow.c: the danger bar under an HP banner (partner 0: Mario's row, 1: the partner's), the banner's
   middle at (cx, cy) in the 2D camera's units */
void portDangerLinesDraw(int partner, float cx, float cy, int hp, int maxHp);
/* Tactics extras ("tactics_extras", Helpers > Battle; on by default): one switch over Paper Cut's added Tactics
   entries, Badges, Battle log and The crowd. Off: Tactics lists the game's own entries only (each entry's own
   setting is kept as it is, and Battle log's key still opens it). "[rule] tactics_extras ..." */
int portTacticsExtrasOn(void);
/* The 2D camera's order for a window over the battle (the Badges list, the crowd's card): in its opaque modes a
   lower order draws later, so this one draws over the whole battle HUD (the units' status icons 901, the enemies'
   HP 902 and 501, the menus and the status bar 500, the audience 499, the game's message windows 390) */
#define PORT_BATTLE_WINDOW_ORDER 40.0f
/* Badges in battle: Tactics lists it now (the setting, the battle); its entry's type, name and help tags */
int portBattleBadgesOffered(void);
#define PORT_OPERATION_BADGES 0x52 /* (0x50 Tattle, 0x51 Retry, 0x53 Battle log, 0x54 The crowd: battle_notes.h) */
#define PORT_BADGES_NAME_TAG "pc_btlaid_badges"
#define PORT_BADGES_HELP_TAG "pc_btlaid_badges_help"
#define PORT_BADGES_HELP_CHANGE_TAG "pc_btlaid_badges_help2"
/* changing is offered now ("Change them", Mario's turn, not online): the entry's help says so */
int portBattleBadgesCanChange(void);
/* chosen from Tactics: the list opens */
void portBattleBadgesOpen(void);
/* the list is up (Tactics reads nothing of its own meanwhile) */
int portBattleBadgesUp(void);
/* each frame it is up, from Tactics' input: 0 still up, 1 closed with nothing changed, 2 closed with a change
   made (the turn is used) */
int portBattleBadgesMain(void);
/* each game frame (portBattleAidsFrame): the list's window drawn while it is up and as it closes */
void portBattleBadgesFrame(void);

/* --- Calmer camera --- */
/* battle_camera.c, page_turn_pc.c: the setting is on (not online's other players': the host's, as play's) */
int portCalmCamera(void);

/* --- Audience requests --- */
/* battle_damage.c: a Superguard landed */
void portAudienceRequestSuperguard(void);
/* battle_seq_end.c, the battle won: a request kept to the end judged, its fans and Star Power given; the coins it
   pays (before Mario has Star Power), for the battle's own coin count */
int portAudienceRequestBattleWon(void);

#ifdef __cplusplus
}
#endif

#endif
