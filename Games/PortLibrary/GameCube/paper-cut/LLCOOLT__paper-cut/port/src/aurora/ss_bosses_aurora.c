/* Sticker Star's bosses in Star Haven (port/include/port/ss_bosses.h).
 *
 * Eight of its cast, each a battle unit of Paper Cut's own drawn from the player's linked Paper Mario: Sticker Star:
 * its CGFX models made into TTYD's own model files by portSsModelInstall (sticker_star.h) under names of ours
 * ("ssb_<file>", so another feature's install of the same file never decides which animations these get), and used
 * as the units', their thrown things' and their field NPCs' models. Each fight plays its own boss theme from the
 * linked game's streams (portSsMusicOverride), its low-HP version from the boss's half-HP line. Their sounds are
 * TTYD's (the game's sound archive isn't read yet).
 *
 * There is no Sticker Star decompilation, and its fights are built on Thing stickers and a battle system of its own,
 * so each turn-based fight here is a design of Paper Cut's own, made for TTYD's stage (its guard and Superguard
 * timing, its statuses), from what the characters are known to do. No Thing sticker is needed. One more waits after
 * each chapter:
 *
 *   Megasparkle Goomba (after chapter 1; 70 HP, Attack 3, Defense 0, then 1): Sparkle Stomp (3), Goomba Rain (three
 *     shiny Goombas thrown at one, 1 each), every third turn Stack Slam (2 to everyone on the ground, a chance of
 *     Dizzy); sixteen Goombas stacked into one big shiny Goomba, its game's own model. At half its HP it crowns
 *     itself: Royal Charge (4), Sparkle Burst (2, everyone), and every third turn Crown Crush (3 to everyone on the
 *     ground, Dizzy more often).
 *   Tower Power Pokey (after chapter 2; 75 HP, Attack 4, Defense 0; spiky on top: a Jump hurts): Spike Slam (4),
 *     Segment Toss (3, a segment thrown), every third turn Pokey Quake (2, everyone on the ground). At half its HP
 *     its body falls apart and the head fights on: Head Bonk (two hits of 2), every third turn Spike Shower (2,
 *     everyone).
 *   Gooper Blooper (after chapter 3; 80 HP, Attack 4, Defense 0, weak to electricity): Tentacle Slap (4), Ink Blast
 *     (3, a chance of Dizzy), every third turn Body Slam (3, everyone on the ground), from its second turn every
 *     fourth Poison Ink (1 to everyone, Poison at 70%). Below half its HP: Tentacle Frenzy (three hits of 2 at
 *     anyone) in place of the Ink Blast.
 *   Petey Piranha (after chapter 4; 85 HP, Attack 5, Defense 1, weak to fire): Chomp (5), Goop Spit (3, Poison at
 *     50%), every third turn Belly Flop (3 to everyone on the ground, a chance of Dizzy). Below half his HP, once:
 *     Rage (Attack +2 for three turns), and every third turn Leaf Storm (3, everyone) in place of the Belly Flop.
 *   Mizzter Blizzard (after chapter 5; 85 HP, Attack 4, Defense 1, weak to fire, ice does nothing): Snowball (4, a
 *     snowball thrown), Snow Slam (4), every third turn Blizzard (2 to everyone, Freeze at 30%). Below half his HP,
 *     once: Fresh Snow (15 HP back); then every fourth turn he gathers the cold for a turn and an Avalanche follows
 *     (5 to everyone, Freeze at 40%).
 *   Kamek (after chapter 6; 90 HP, Attack 5, Defense 1): Magic Blast (5), Triple Spell (three at anyone, 2 each),
 *     every fourth turn Shrink Spell (1, Tiny for three turns at 80%). Below half his HP: Broom Dash (6), Mirror
 *     Magic (Dodgy for two turns, every fourth), and every third turn Spellstorm (3, everyone).
 *   Bowser Jr. (after chapter 7; 95 HP, Attack 5, Defense 2): Shell Spin (5), Jr. Stomp (5), every third turn Junior
 *     Fire (4, Burn at 30%). Below half his HP: Shell Guard (Defense +2 for two turns, every fourth), Shell Barrage
 *     (three hits of 2), and every third turn Junior Pound (3 to everyone on the ground) in place of the fire.
 *   Bowser (after chapter 8; 110 HP, Attack 7, Defense 2, then 3): Claw Swipe (7), Fire Breath (4, everyone, Burn at
 *     30%), every third turn Shell Slam (4 to everyone on the ground), every fourth Roar (1 to everyone, Attack -2
 *     for three turns at 70%). At half his HP he grows to a giant: Giant Stomp (6 to everyone on the ground, a
 *     chance of Dizzy), Mega Fireball (8, a fireball thrown) and every third turn Inferno (5, everyone, Burn at 50%).
 * Every move can be guarded; the attacks sit with TTYD's bosses of the same chapters. HP is set for a fight of about
 * 3 to 4 minutes at the auto battler's pace with the Stage kit of the chapter after the boss's own (the ssb_fight_*
 * rows: about 8 damage a round of about 20 seconds, so 9 to 12 rounds; Defense and the phases make the later ones
 * longer). Approximate until the rows have been run.
 *
 * Where: Star Haven (pm64_haven_aurora.c's room: portPm64HavenMap, so this follows the room wherever it goes; with
 * this on and Sticker Star linked it opens without a Paper Mario 64 ROM too), each on a spot of its own: its first
 * choice, else the first of the shared spots with a floor that stands clear of every NPC there (Super Paper Mario's
 * bosses and the Paper Mario 64 partners among them) and of Mario's way in. The same marioStMain hooks as
 * spm_bosses_aurora.c's place them. Talk to one: its challenge, then the fight on Rogueport's underground stage,
 * Mario as he is; a loss is no Game Over (NPC_BATTLE_LOSS_OK), Run Away works. The first win over each gives a badge
 * (GSW SS_BOSSES b0..b7: once per file), given outright, so the game's own finite supply of badges isn't touched;
 * every win its coins and Star Points. Off online and in replays, and with the setting off (Games and mods >
 * Sticker Star, "Sticker Star bosses").
 *
 * Animations: each model's own list, read from the linked game as it's first used (portSsModelAnims; event-only
 * "E_" ones left out of a model with many), and every pose picked from it by its Sticker Star code ("A_1B", "A2_1",
 * "S_1"): a pose asks for codes in order ("A_1B|A_1A"), and the first the model has wins (its own prefix's name
 * first: "BGS_S_1" before "damage_S_1"), else its stand. The code's letter is what the game uses it for: S stand,
 * W walk, R run, D hurt, K dizzy (its game's "kurakura"), N and T talk, A attacks (A_1A, A_1B, A_1C: one attack's
 * wind-up, hold and end), E events. Each move has four poses (evt_ssb_poses): its wind-up, its run (a melee move's),
 * its strike and its recovery, each a chain of steps played for their frames ("A_1A@78>A_1B": its inhale for 78
 * frames, then the breath held), so its effect (the flames, the throw, the hit) comes on the strike's key frame. A
 * step playing the animation already on goes on with it. Each is logged the first time a move plays it ("[ssb]
 * Bowser: Fire Breath plays KPA_A_1B (strike)"). Picked from what each animation moves on the player's own disc
 * (its bones, its meshes shown), 2026-12-03:
 *
 *   Megasparkle Goomba (16K_; crowned: 16K_ *_3, W_, U_1, A_5): Sparkle Stomp: crouch T_1, the whole stack leaps off
 *     and lands on its target A_4B (hit at 52). Goomba Rain: T_1, the top row tips forward H_1 (each throw at 40).
 *     Stack Slam: T_1, the rows leap off in turn and come down together A_4A (landing at 138: the stack jumps
 *     itself). The crown: every Goomba flips, F_1. Crowned: Royal Charge T_1, hops W_2, leans in H_3; Sparkle Burst
 *     leans back T_1, shakes A_5B; Crown Crush T_2, lands H_3.
 *   Tower Power Pokey (DSB_; its head: DSBH_): Spike Slam: leans A2_1, walks W_1, the tower tips over onto its
 *     target A3_1 (hit at 104), gets back up A3_2. Segment Toss: A2_1, swings A2_2 (thrown at 56), A2_3. Pokey Quake:
 *     A2_1, A2_2's deepest bounce (32). Its body falls apart: D_1. The head: Head Bonk spins A1_2 into each hit;
 *     Spike Shower: hops and opens its flower crown A2_1, the petals fly A2_3 (36).
 *   Gooper Blooper (BGS_): Tentacle Slap: X_1, one tentacle swings down onto its target A_1A (86), lifts back A_1C.
 *     Ink Blast and Poison Ink: rears up with the ink A_8A, holds A_8B, spits A_8C (at 4; its recovery the rest of
 *     it). Body Slam: two tentacles crash down A_3A (85), back up A_3C. Tentacle Frenzy: tentacles up A_4A, a jab
 *     A_4B_a each throw (4).
 *   Petey Piranha (BPK_): Chomp: rears back X_1, runs R_1, the neck lunges A_3 (bite at 14). Goop Spit: X_1, A_3's
 *     lunge with its mouth open (8). Belly Flop: crouches and jumps A_1a, flies A_1b, falls and lands A_1c (landing
 *     at 18: it jumps itself). Rage: stomps on the spot A_1d. Leaf Storm: spins up A_4a, the tornado A_4b.
 *   Mizzter Blizzard (SLM_: ten animations, no slam of his own): Snowball: the arm windmills with the snowball A_1
 *     (let go at 64). Snow Slam: shivers E_1, slides in, leans in X_1. Blizzard: E_1, blows with his mouth wide E_2.
 *     Fresh Snow: X_1. The cold gathered: E_1. Avalanche: A_1's windmill, the big one let go at 64.
 *   Kamek (KMK_): Magic Blast and Spellstorm: raises the wand A_1B, holds A_1C, casts A_1D (24), A_1E, A_1F.
 *     Triple Spell: A_1B, a wand thrust A_2A each (8). Shrink Spell: A_1B, A_1C, thrust A_2B (10). Broom Dash: A_3A,
 *     runs R_2, swings A_3B (14), A_3C. Mirror Magic: spins A_5C.
 *   Bowser Jr. (KPJ_, in his Junior Clown Car): Shell Spin: smirks X_1, R_1, spins the car with his brush A_3F (54).
 *     Jr. Stomp: X_1, R_1, rises and dives P_1A (38), bounces P_1C. Junior Fire: ducks for a bomb A_14A, throws it
 *     A_14C (14). Shell Guard: the car's canopy shuts A_9A. Shell Barrage: a lunge A_4 each hit (24). Junior Pound:
 *     ducks and rises A_6A, comes down A_6C (78: the car flies itself).
 *   Bowser (KPA_; giant: DKP_): Claw Swipe: A_4A, R_1, draws back A_4B, swipes A_4D (12). Fire Breath: inhales, head
 *     back A_1A (78), breathes with his mouth wide A_1B while the flames come out, A_1C. Shell Slam: into his shell,
 *     a jump and a spin A_3A (landing at 68: he jumps himself), out A_3C. Roar: X_1, A_1B's open mouth, A_1C. He
 *     grows: X_1. Giant: Giant Stomp: crouches A_5A, leaps A_5C, A_5D, lands A_5E (10), A_5F, A_5G. Mega Fireball:
 *     head up A_1A, A_1B, lunges with his mouth wide A_1C (6), A_1E. Inferno: the same, the breath swept side to
 *     side A_1D while the flames come out.
 *   Every one: the stand S_ (its lowest), hurt D_, dizzy and confused K_ (else the stand), walk W_, run R_, talk N_
 *     or T_; its defeat is TTYD's own fade on the hurt pose.
 *
 * Not matched: Mizzter Blizzard has no slam (Snow Slam leans in), Gooper Blooper's tentacles can't be cut, giant
 * Bowser's fist slams (DKP_A_2, A_3, A_4) and Bowser's Bob-omb throw (KPA_A_6) go unused.
 *
 * Sizes are the model's own, beside Mario as in its own game (PORT_SS_MODEL_SCALE): one taller than 85 (what the
 * battle camera shows over the stage under the HUD: Petey's 101 reached into it, giant Bowser's 130 past the frame's
 * top) or wider than 170 is drawn down to fit, and a fight's hit box, cursor and spacing follow what's drawn.
 *
 * Thrown things are the game's own models where it has one (Megasparkle Goomba's shiny Goombas, Pokey's segment,
 * Mizzter Blizzard's snowball, giant Bowser's fireball), a second part of the unit, hidden until thrown; without one,
 * a TTYD effect flies instead.
 *
 * Tattles: each boss has a unit type of its own for its fight, the stand-ins spm_bosses_aurora.c uses (three the
 * game never uses, and the epilogue play's actors: scripted, never tattled). Only one of either feature's fights is
 * ever on, and each puts the type's own Tattle entry back after its fight, so the two never meet.
 *
 * Tests: $TTYD_SSB_TEST=<0..7> puts Mario in Star Haven beside that boss once a game runs, its story point reached,
 * with the Stage kit of the chapter after its own ($TTYD_SSB_KIT=0: as the file is). */
#include "port/ss_bosses.h"

#include "port/boss_looks.h"
#include "port/boss_tells.h"
#include "port/bossfx_check.h"

#include "port/costume.h"
#include "port/discover.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/music.h"
#include "port/gameplus.h"
#include "port/platform.h"
#include "port/playmodes.h"
#include "port/pm64_media.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/sticker_star.h"
#include "port/tattles_plus.h"
#include "port/tr.h"
#include "port/who_speaks.h"
#include <dolphin/vi.h> /* VIGetRetraceCount */
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "data/mapdata.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/shadowdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_item.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "system.h"
#include "port/guard_notes.h" /* portBattleGuardSoundOnce */

#include <ctype.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */

enum { B_GOOMBA, B_POKEY, B_BLOOPER, B_PETEY, B_BLIZZARD, B_KAMEK, B_JR, B_BOWSER, B_COUNT };

_Static_assert(B_COUNT == PORT_SS_BOSS_COUNT, "ss_bosses.h's count");
_Static_assert(PORT_GSW_SS_BOSSES_LAST >= PORT_GSW_SS_BOSSES_FIRST, "SS bosses' word: save_words.h");
_Static_assert(B_COUNT <= 8, "one bit each in the SS bosses' save byte");

/* --- each boss --- */

typedef struct {
    const char* english;
    const char* key;      /* its Paper Cut Tattle Log entry (tattles_plus.h) */
    const char* model;    /* the linked game's model (a bare name: portSsFind finds it under /Graphics/) */
    const char* model2;   /* its second form's (the crowned stack, the head alone, giant Bowser), NULL none */
    const char* prop;     /* what it throws (a second part), NULL none (an effect flies) */
    short story;          /* from this story point (GSW 0) */
    short spot[3];        /* Star Haven: its own spot (x, z, the way it faces); else the shared ones (kSpots) */
    int reward;           /* the first win's badge */
    const char* track;    /* its fight's theme (a stream portSsTrackFind knows) */
    const char* pinch;    /* the same at low HP, from its half-HP line (NULL: the theme goes on) */
    int type;             /* its unit type (Tattles: see the top) */
    short hp, level, bonusExp, coins, def, def2;
    short fitH;           /* its second form's height to fit (0: FIT_HEIGHT; Pokey's head 56: its flower crown,
                             hidden at rest, opens half again over it) */
    unsigned counter;     /* its part's counter attributes (PartsCounterAttribute_Flags) */
    short crowd;          /* its first form a crowd: this many more of its model behind it (kCrowd), 0 none */
    const char* only;     /* its first model's animations: only these names' start ("KUR_"), NULL all */
    short keep;           /* its second form drawn as its first (its second model a part of it: not in its place) */
} SsBoss;

/* (their own spots: all eight round the back of the dais, as one group, each game's bosses in their own part of the
   plaza (pm64_haven_aurora.c's spotCheck: Sticker Star the back, Paper Mario 64 the east, Super
   Paper Mario the west), west of x 140 since Paper Mario 64's part took in the corner behind the east side (a
   wide view: the east group piled up at its right); Petey in the middle behind the great star, the
   rest staggered either side, kept off the back's west end (there they stood right behind Super Paper Mario's
   O'Chunks), each clear of the others by its size as drawn (pm64_haven_aurora.c's spotCheck: half widths and 15)
   and no head hidden behind another's from the room's camera (along the front and from the plaza's middle).
   Before that, Mizzter Blizzard in the middle; before that, in a zigzag from the west corner (Pokey) to
   the east (the Megasparkle Goomba). Before, Petey and Bowser Jr. stood on the west among Super Paper
   Mario's, and Mizzter Blizzard's own
   spot, 72 from Gooper Blooper's (80 the least), was never clear: he stood at a shared spot, all of which were west
   or front: "snowman in a different spot". Placed by size as drawn in the room (kFieldScale), so that
   from the room's camera none hides another: as Mario comes in by the east way, as he walks on along the plaza's
   front, and beside each one; Gooper Blooper, the widest, 46 or more from the walls. tools/port/gen_haven_room.py's
   view check holds them to that) */
static const SsBoss kBoss[B_COUNT] = {
    /* (its game's own E_16KURIBO: the sixteen stacked into one big shiny Goomba, its big picture over them, as its
        fight shows it. It was a crowd of sixteen plain Goombas, fifteen standing behind the one in front: on the
        battle's stage a row of small Goombas along the floor, never the big one; bossfx sweep, 2026-12-01) */
    {"Megasparkle Goomba", "ssb_goomba", "E_16KURIBO", "E_16KURIBO_CROWN", "e_kirakuribo", STORY_STG2_00_BOGGLY_WOODS,
     {-140, -570, 90}, ITEM_MULTIBOUNCE, "STRM_BGM_BOSS_BATTLE_NORMAL", "STRM_BGM_BOSS_BATTLE_PINCH",
     UNIT_EPILOGUE_DOOPLISS_MARIO, 70, 15, 3, 10, 0, 1, 0, 0, 0, NULL, 1},
    {"Tower Power Pokey", "ssb_pokey", "e_dekasanbo_all", "e_dekasanbo_head", "e_sanbo_body",
     STORY_STG3_00_WELCOME_TO_GLITZVILLE, {-230, -550, 90}, ITEM_SPIKE_SHIELD, "STRM_BGM_BOSS_BATTLE_2_NORMAL",
     "STRM_BGM_BOSS_BATTLE_2_PINCH", UNIT_EPILOGUE_FLURRIE, 75, 22, 4, 12, 0, 0, 56, COUNTER_ATTR_TOP_SPIKY},
    {"Gooper Blooper", "ssb_blooper", "e_deka_gesso_re", NULL, NULL, STORY_STG4_00_WELCOME_TO_STAGE_4,
     {-280, -480, 90}, ITEM_FEELING_FINE, "STRM_BGM_BOSS_BATTLE_3_NORMAL1", NULL, UNIT_EPILOGUE_BOO, 80, 26, 4, 14,
     0, 0, 0, 0},
    {"Petey Piranha", "ssb_petey", "e_boss_pakkun", NULL, NULL, STORY_STG5_00_LOGBOOK, {-10, -580, 90},
     ITEM_HP_DRAIN_BADGE, "STRM_BGM_BOSS_BATTLE_5_NORMAL", "STRM_BGM_BOSS_BATTLE_5_PINCH",
     UNIT_EPILOGUE_ATOMIC_BOO, 85, 30, 5, 15, 1, 1, 0, 0},
    {"Mizzter Blizzard", "ssb_blizzard", "e_slowman", NULL, "e_slowman_tama", STORY_STG6_00_START,
     {130, -490, 270}, ITEM_ICE_SMASH, "STRM_BGM_BOSS_BATTLE4_NORMAL", "STRM_BGM_BOSS_BATTLE4_PINCH",
     UNIT_EPILOGUE_MALE_TOAD, 85, 34, 5, 18, 1, 1, 0, 0},
    {"Kamek", "ssb_kamek", "e_kamek_b", NULL, NULL, STORY_STG7_00_START, {-150, -480, 90}, ITEM_FLOWER_SAVER,
     "STRM_BGM_MIDDLE_BOSS_BATTLE_NORMAL", "STRM_BGM_MIDDLE_BOSS_BATTLE_PINCH", UNIT_EPILOGUE_FEMALE_TOAD, 90, 40,
     6, 20, 1, 1, 0, 0},
    {"Bowser Jr.", "ssb_jr", "e_koopa_Jr", NULL, NULL, STORY_STG8_00_START, {-70, -520, 90}, ITEM_POWER_PLUS,
     "STRM_BGM_KOOPA_JR_BATTLE", "STRM_BGM_KOOPA_JR_BATTLE_PINCH", UNIT_UNUSED_ULTRA_BOB_OMB, 95, 45, 7, 24, 2, 2, 0,
     0},
    {"Bowser", "ssb_bowser", "e_koopa", "e_dekakoopa01", "e_dekakoopa_tama01", STORY_STG9_00_EPILOGUE,
     {60, -530, 270}, ITEM_FIRE_DRIVE, "STRM_BGM_KOOPA_BATTLE", "STRM_BGM_KOOPA_BATTLE2", UNIT_UNUSED_TEST, 110, 55,
     8, 30, 2, 3, 0, 0},
};

/* the shared spot (x, z, the way it faces: 90 east, 270 west; two before the back's east corner went to Paper Mario
 * 64's: no room for a second clear of every boss): round the back too, so one that can't
 * stand at its own spot still stands with the others (they were west and front, among Super Paper Mario's). The
 * bosses' own spots and these are on Star Haven's open floor, 80 or more from the partners' arc, Rowf, the collector,
 * Mario's ways in and out, and 100 or more from the Super Paper Mario and Paper Mario 64 bosses' spots:
 * tools/port/gen_haven_room.py's SPOTS has them ("ss ..."), and its check says each has a floor, no wall near and its
 * game's part. Each one is still checked against every NPC standing in the room, by size (spotClear). */
static const short kSpots[][3] = {
    {-460, -410, 90},
};
#define SPOT_CLEAR 80.0f       /* from any NPC there, or another boss's spot, at the least */
#define SPOT_MARGIN 15.0f      /* between two as they're drawn (spotClear: their half widths and this) */
#define ARRIVE_X 490.0f        /* Mario's way in (the east way: pm64_haven_aurora.c) */
#define ARRIVE_Z 30.0f
#define ARRIVE_CLEAR 120.0f
#define FLOOR_MAX 60.0f        /* a spot's floor no higher (the room's ground, the raised floor before the Door) */

/* --- where things stand --- */

static int* sOn;

static int settingOn(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("ss_bosses", 1, 0, 1); /* (ss_bosses.cpp's row) */
    }
    return sOn != NULL && *sOn != 0;
}

int portSsBossesOn(void) {
    return settingOn() && portSsOn() && !portStateSyncOn() && !portReplayActive();
}

int portSsBossesHaven(void) {
    return portSsBossesOn() && gp != NULL && swByteGet(0) >= STORY_STG1_00_PETAL_MEADOWS;
}

static int beaten(int b) {
    return (swByteGet(PORT_GSW_SS_BOSSES_FIRST) >> b) & 1;
}

int portSsBossBeaten(int b) {
    return b >= 0 && b < B_COUNT && gp != NULL && beaten(b);
}

static int due(int b) {
    return swByteGet(0) >= kBoss[b].story;
}

static int bossOk(int b) {
    return b >= 0 && b < B_COUNT;
}

/* ================================================================== the models: the linked game's, read once a run */

enum { MD_MAIN, MD_FORM, MD_PROP, MD_COUNT };
#define ANIMS_MAX 192
#define ANIM_NAME 60
#define FIT_HEIGHT 85.0f
#define FIT_WIDTH 170.0f
#define PROP_FIT 24.0f
#define MANY_ANIMS 40 /* a model with more: its event-only "E_" animations left out */

typedef struct {
    char as[80];      /* the name it's served as ("ssb_e_boss_pakkun"), "" not there */
    char* names;      /* its animations (ANIM_NAME each), malloc'd once */
    int count;
    char prefix[16];  /* its animations' own prefix ("BPK"), "" none */
    float bb[6];      /* its bounding box, drawn units */
    float scale;      /* drawn at (the fit) */
    int tried;
} Model;

static Model sModel[B_COUNT][MD_COUNT];

static const char* modelFile(int b, int which) {
    return which == MD_MAIN ? kBoss[b].model : which == MD_FORM ? kBoss[b].model2 : kBoss[b].prop;
}

/* the same letters, case aside (n of them; (size_t)-1: to the end) */
static int sameN(const char* a, const char* b, size_t n) {
    size_t i;
    for (i = 0; i < n; i++) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        if (a[i] == '\0') {
            return 1;
        }
    }
    return 1;
}

static int same(const char* a, const char* b) {
    return sameN(a, b, (size_t)-1);
}

/* name is the code after the model's prefix ("BGS_A_1B" is "A_1B" for the prefix "BGS") */
static int nameIs(const char* name, const char* prefix, const char* code) {
    const size_t pl = strlen(prefix);
    return pl > 0 && sameN(name, prefix, pl) && name[pl] == '_' && same(name + pl + 1, code);
}

static int nameEnds(const char* name, const char* code) {
    const size_t nl = strlen(name), cl = strlen(code);
    return nl > cl && name[nl - cl - 1] == '_' && same(name + nl - cl, code);
}

/* the model's name for one code, NULL if it has none: its own prefix's first, then the code alone, then any
 * name ending in it */
static const char* pickOne(const Model* m, const char* code) {
    int i, pass;
    for (pass = 0; pass < 3; pass++) {
        for (i = 0; i < m->count; i++) {
            const char* name = m->names + (size_t)i * ANIM_NAME;
            if ((pass == 0 && nameIs(name, m->prefix, code)) || (pass == 1 && same(name, code)) ||
                (pass == 2 && nameEnds(name, code))) {
                return name;
            }
        }
    }
    return NULL;
}

/* the lowest-numbered "<letter>_<n>" the model has (its own prefix's), NULL none */
static const char* lowestOf(const Model* m, char letter) {
    char code[8];
    int n;
    const char* p;
    for (n = 1; n <= 9; n++) {
        snprintf(code, sizeof(code), "%c_%d", letter, n);
        if ((p = pickOne(m, code)) != NULL) {
            return p;
        }
    }
    return NULL;
}

/* its stand: S_1 (or its lowest S), else its lowest Z, else its first */
static const char* standOf(const Model* m) {
    const char* p;
    if ((p = lowestOf(m, 'S')) != NULL || (p = lowestOf(m, 'Z')) != NULL) {
        return p;
    }
    return m->count > 0 ? m->names : "S_1";
}

/* a pose chain's step k ("A_1A@38>A_1B|A_1C@20>A_1D": steps between '>', codes between '|', each with the frames it
 * plays after '@', dflt none given): the first of its codes the model has and its frames, else its stand for the
 * first code's frames; 0 if the chain has no step k */
static int chainStep(const Model* m, const char* chain, int k, int dflt, const char** name, int* frames) {
    const char* s = chain;
    int i, first = -1;
    if (s == NULL || *s == '\0') {
        return 0;
    }
    for (i = 0; i < k; i++) {
        if ((s = strchr(s, '>')) == NULL) {
            return 0;
        }
        s++;
    }
    *name = NULL;
    *frames = dflt;
    while (*s != '\0' && *s != '>') {
        char code[24];
        size_t n = 0;
        int f = dflt;
        const char* r;
        while (s[n] != '\0' && s[n] != '|' && s[n] != '>' && s[n] != '@') {
            n++;
        }
        snprintf(code, sizeof(code), "%.*s", (int)(n < sizeof(code) - 1 ? n : sizeof(code) - 1), s);
        s += n;
        if (*s == '@') {
            f = atoi(s + 1);
            for (s++; isdigit((unsigned char)*s); s++) {
            }
        }
        if (first < 0) {
            first = f;
        }
        if (*name == NULL && code[0] != '\0' && (r = pickOne(m, code)) != NULL) {
            *name = r;
            *frames = f;
        }
        if (*s == '|') {
            s++;
        }
    }
    if (*name == NULL) {
        *name = standOf(m);
        *frames = first >= 0 ? first : dflt;
    }
    return 1;
}

static const char* hurtOf(const Model* m) {
    const char* p = lowestOf(m, 'D');
    return p != NULL ? p : standOf(m);
}

static const char* walkOf(const Model* m) {
    const char* p;
    if ((p = lowestOf(m, 'W')) != NULL || (p = lowestOf(m, 'R')) != NULL) {
        return p;
    }
    return standOf(m);
}

static const char* runOf(const Model* m) {
    const char* p;
    if ((p = lowestOf(m, 'R')) != NULL || (p = lowestOf(m, 'W')) != NULL) {
        return p;
    }
    return standOf(m);
}

/* dizzy (its game's K_ "kurakura"), else its stand */
static const char* dizzyOf(const Model* m) {
    const char* p = lowestOf(m, 'K');
    return p != NULL ? p : standOf(m);
}

static const char* talkOf(const Model* m) {
    const char* p;
    if ((p = lowestOf(m, 'N')) != NULL || (p = lowestOf(m, 'T')) != NULL) {
        return p;
    }
    return standOf(m);
}

static float fitScale(const float* bb, float h, float w) {
    const float bh = bb[4] - bb[1], bw = bb[3] - bb[0];
    float s = 1.0f;
    if (bh > h) {
        s = h / bh;
    }
    if (bw > w && w / bw < s) {
        s = w / bw;
    }
    return s > 0.05f ? s : 0.05f;
}

/* an event-only animation ("BPK_E_3a", "test"), left out of a model with many */
static int eventOnly(const char* name) {
    const char* e = strstr(name, "_E_");
    return same(name, "test") || sameN(name, "E_", 2) ||
           (e != NULL && strchr(e + 3, '_') == NULL);
}

/* its animations' prefix: the first word most of its names share */
static void prefixOf(Model* m) {
    int i, j, best = 0;
    m->prefix[0] = '\0';
    for (i = 0; i < m->count; i++) {
        const char* a = m->names + (size_t)i * ANIM_NAME;
        const char* u = strchr(a, '_');
        int n = 0;
        if (u == NULL || u == a || (size_t)(u - a) >= sizeof(m->prefix) || strchr(u + 1, '_') == NULL) {
            continue; /* ("S_1": a code alone, no prefix) */
        }
        for (j = 0; j < m->count; j++) {
            const char* b = m->names + (size_t)j * ANIM_NAME;
            if (strncmp(a, b, (size_t)(u - a + 1)) == 0) {
                n++;
            }
        }
        if (n > best) {
            best = n;
            snprintf(m->prefix, sizeof(m->prefix), "%.*s", (int)(u - a), a);
        }
    }
}

static int modelRead(int b, int which) {
    Model* m = &sModel[b][which];
    const char* file = modelFile(b, which);
    PortSsAnimInfo* info;
    PortSsModelOptions opt;
    char why[200], as[64];
    char* list;
    size_t used = 0;
    int n, i, j;
    if (m->tried) {
        return m->as[0] != '\0';
    }
    m->tried = 1;
    if (file == NULL) {
        return 0;
    }
    info = (PortSsAnimInfo*)calloc(ANIMS_MAX, sizeof(PortSsAnimInfo));
    n = info != NULL ? portSsModelAnims(file, info, ANIMS_MAX) : -1;
    if (n < 0) {
        printf("[ssb] %s: the model %s isn't there%s\n", kBoss[b].english, file,
               which == MD_FORM ? " (fought in one form)" : which == MD_PROP ? " (an effect flies instead)" : "");
        fflush(stdout);
        free(info);
        return 0;
    }
    if (n > ANIMS_MAX) {
        n = ANIMS_MAX;
    }
    m->names = (char*)calloc((size_t)(n > 0 ? n : 1), ANIM_NAME);
    list = (char*)malloc((size_t)(n > 0 ? n : 1) * ANIM_NAME + 1);
    if (m->names == NULL || list == NULL) {
        free(info);
        free(m->names);
        free(list);
        m->names = NULL;
        return 0;
    }
    list[0] = '\0';
    for (i = 0, j = 0; i < n; i++) {
        size_t len = strlen(info[i].name);
        if (len == 0 || len >= ANIM_NAME || (n > MANY_ANIMS && eventOnly(info[i].name)) ||
            (which == MD_MAIN && kBoss[b].only != NULL && !sameN(info[i].name, kBoss[b].only, strlen(kBoss[b].only)))) {
            continue;
        }
        memcpy(m->names + (size_t)j * ANIM_NAME, info[i].name, len + 1);
        j++;
        if (used > 0) {
            list[used++] = ',';
        }
        memcpy(list + used, info[i].name, len + 1);
        used += len;
    }
    m->count = j;
    free(info);
    if (getenv("TTYD_SSB_SWEEP") != NULL) {
        printf("[ssb] %s: %s's animations: %s\n", kBoss[b].english, file, list); /* (tests: the poses to pick from) */
    }
    prefixOf(m);
    memset(&opt, 0, sizeof(opt));
    snprintf(as, sizeof(as), "ssb_%.45s", file);
    opt.as = as;
    opt.anims = j > 0 && j < n ? list : NULL; /* (all of them: NULL) */
    if (!portSsModelInstall(file, &opt, m->as, sizeof(m->as), why, sizeof(why))) {
        printf("[ssb] %s: the model %s wasn't made: %s%s\n", kBoss[b].english, file, why,
               which == MD_FORM ? " (fought in one form)" : which == MD_PROP ? " (an effect flies instead)" : "");
        fflush(stdout);
        m->as[0] = '\0';
        free(list);
        return 0;
    }
    free(list);
    memset(m->bb, 0, sizeof(m->bb));
    /* (as it stands: posed in its stand's first frame, its rest pose not always how it stands) */
    if (portSsModelPoseBounds(file, standOf(m), m->bb) >= 0 && m->bb[4] > m->bb[1]) {
        for (i = 0; i < 6; i++) {
            m->bb[i] *= PORT_SS_MODEL_SCALE; /* (the units it's installed in: the default scale) */
        }
    } else {
        memset(m->bb, 0, sizeof(m->bb));
    }
    if (which == MD_PROP) {
        m->scale = fitScale(m->bb, PROP_FIT, PROP_FIT * 2.0f);
        if (m->bb[4] - m->bb[1] < PROP_FIT * 0.8f && m->bb[4] - m->bb[1] > 1.0f) {
            m->scale = PROP_FIT * 0.8f / (m->bb[4] - m->bb[1]); /* (a small one drawn up to be seen) */
            if (m->scale > 1.6f) {
                m->scale = 1.6f;
            }
        }
    } else if (which == MD_MAIN && kBoss[b].crowd > 0) {
        m->scale = 1.0f; /* (a crowd's one: as tall beside Mario as in its own game) */
    } else {
        const float h = which == MD_FORM && kBoss[b].fitH > 0 ? (float)kBoss[b].fitH : FIT_HEIGHT;
        m->scale = fitScale(m->bb, h, FIT_WIDTH);
    }
    printf("[ssb] %s: %s as %s, %d animations (prefix %s), %.0f tall, %.0f wide, drawn at %.2f: stand %s, walk %s, "
           "run %s, hurt %s, dizzy %s, talk %s\n",
           kBoss[b].english, file, m->as, m->count, m->prefix[0] != '\0' ? m->prefix : "none", m->bb[4] - m->bb[1],
           m->bb[3] - m->bb[0], m->scale, standOf(m), walkOf(m), runOf(m), hurtOf(m), dizzyOf(m), talkOf(m));
    fflush(stdout);
    return 1;
}

static int modelsMade(int b) {
    if (!modelRead(b, MD_MAIN)) {
        return 0;
    }
    modelRead(b, MD_FORM);
    modelRead(b, MD_PROP);
    return 1;
}

static int hasModel(int b, int which) {
    return bossOk(b) && sModel[b][which].as[0] != '\0';
}

/* its second form is its first model still (the Megasparkle Goomba: E_16KURIBO_CROWN is the crown alone, 16 tall and
   drawn dark by the game's lights, and drawn in the stack's place the crowned form was a speck on the floor, the boss
   gone from the stage for the rest of its fight). Its second form's moves play the stack's poses (their chains name
   them after the crown's) */
static int keepsFirst(int b) {
    return bossOk(b) && kBoss[b].keep && hasModel(b, MD_FORM);
}

/* the model its part 1 draws now */
static const Model* drawnModel(int b, int drawn) {
    return &sModel[b][drawn && hasModel(b, MD_FORM) && !keepsFirst(b) ? MD_FORM : MD_MAIN];
}

/* ================================================================== the battle units */

enum { UW_TURN = 0, UW_PHASE = 1, UW_COOL = 2, UW_ARMED = 3, UW_FORM = 4, UW_ONCE = 5, UW_DRAWN = 6 };

#define SSB_TARGETS                                                                                                    \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |                     \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS)
#define WEAPON_BASE(power)                                                                                             \
    .baseAccuracy = 100, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 1,                        \
    .bingoSlotChance = 1, .reserved_1B = 1, .hpDamageFn = portBossRefightPower,                                      \
    .hpDamageWork = {power, 0, 0, 0, 0, 0, 0, 0}, .acLevel = 3, .reserved_6F = 2,                                     \
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0}
/* into one, in contact (a Superguard counters it) */
#define MELEE(power)                                                                                                   \
    WEAPON_BASE(power), .superguardsAllowed = 1, .targetClassFlags = SSB_TARGETS | TARGET_CLASS_SINGLE,               \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE, .element = ELEMENT_NORMAL,                                 \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_SHATTERS_FREEZE, \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_RANDOM
/* thrown at one, anyone (no contact) */
#define THROWN(power)                                                                                                  \
    WEAPON_BASE(power), .superguardsAllowed = 2, .targetClassFlags = SSB_TARGETS | TARGET_CLASS_SINGLE,               \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE, .element = ELEMENT_NORMAL,                                 \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE,                            \
    .counterResistFlags = COUNTER_RESIST_ALL, .targetWeightFlags = TARGET_WEIGHT_RANDOM
/* everyone (no Superguard) */
#define AREA(power)                                                                                                    \
    WEAPON_BASE(power), .superguardsAllowed = 0, .targetClassFlags = SSB_TARGETS | TARGET_CLASS_MULTIPLE,             \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE, .element = ELEMENT_NORMAL,                                 \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE,                            \
    .counterResistFlags = COUNTER_RESIST_ALL, .targetWeightFlags = TARGET_WEIGHT_RANDOM
/* everyone on the ground (fliers knocked down) */
#define QUAKE(power)                                                                                                   \
    AREA(power), .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_START_OPPOSING_SIDE,                    \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_GROUNDS_WINGED
#define JUMPLIKE .targetPropertyFlags = TARGET_PROP_JUMPLIKE | TARGET_PROP_START_OPPOSING_SIDE

/* Megasparkle Goomba */
static BattleWeapon sSparkleStomp = {MELEE(3), JUMPLIKE};
static BattleWeapon sGoombaRain = {THROWN(1)};
static BattleWeapon sStackSlam = {QUAKE(2), .dizzyChance = 30, .dizzyTime = 1};
static BattleWeapon sRoyalCharge = {MELEE(4)};
static BattleWeapon sSparkleBurst = {AREA(2)};
static BattleWeapon sCrownCrush = {QUAKE(3), .dizzyChance = 40, .dizzyTime = 1};
/* Tower Power Pokey */
static BattleWeapon sSpikeSlam = {MELEE(4)};
static BattleWeapon sSegmentToss = {THROWN(3)};
static BattleWeapon sPokeyQuake = {QUAKE(2)};
static BattleWeapon sHeadBonk = {MELEE(2)};
static BattleWeapon sSpikeShower = {AREA(2)};
/* Gooper Blooper */
static BattleWeapon sTentacleSlap = {MELEE(4)};
static BattleWeapon sInkBlast = {THROWN(3), .dizzyChance = 30, .dizzyTime = 1};
static BattleWeapon sBodySlam = {QUAKE(3)};
static BattleWeapon sPoisonInk = {AREA(1), .poisonChance = 70, .poisonTime = 3, .poisonStrength = 1};
static BattleWeapon sFrenzy = {THROWN(2)};
/* Petey Piranha */
static BattleWeapon sPeteyChomp = {MELEE(5)};
static BattleWeapon sGoopSpit = {THROWN(3), .poisonChance = 50, .poisonTime = 2, .poisonStrength = 1};
static BattleWeapon sBellyFlop = {QUAKE(3), .dizzyChance = 30, .dizzyTime = 1};
static BattleWeapon sLeafStorm = {AREA(3)};
/* Mizzter Blizzard */
static BattleWeapon sSnowball = {THROWN(4), .element = ELEMENT_ICE};
static BattleWeapon sSnowSlam = {MELEE(4)};
static BattleWeapon sBlizzard = {AREA(2), .element = ELEMENT_ICE, .freezeChance = 30, .freezeTime = 1};
static BattleWeapon sAvalanche = {AREA(5), .element = ELEMENT_ICE, .freezeChance = 40, .freezeTime = 1};
/* Kamek */
static BattleWeapon sMagicBlast = {THROWN(5)};
static BattleWeapon sTripleSpell = {THROWN(2)};
static BattleWeapon sShrinkSpell = {THROWN(1), .superguardsAllowed = 0, .sizeChangeChance = 80, .sizeChangeTime = 3,
                                    .sizeChangeStrength = -2};
static BattleWeapon sBroomDash = {MELEE(6)};
static BattleWeapon sSpellstorm = {AREA(3)};
/* Bowser Jr. */
static BattleWeapon sShellSpin = {MELEE(5)};
static BattleWeapon sJrStomp = {MELEE(5), JUMPLIKE};
static BattleWeapon sJrFire = {THROWN(4), .element = ELEMENT_FIRE, .burnChance = 30, .burnTime = 2};
static BattleWeapon sShellBarrage = {MELEE(2)};
static BattleWeapon sJrPound = {QUAKE(3)};
/* Bowser */
static BattleWeapon sClaw = {MELEE(7)};
static BattleWeapon sFireBreath = {AREA(4), .element = ELEMENT_FIRE, .burnChance = 30, .burnTime = 2};
static BattleWeapon sShellSlam = {QUAKE(4)};
static BattleWeapon sRoar = {AREA(1), .atkChangeChance = 70, .atkChangeTime = 3, .atkChangeStrength = -2};
static BattleWeapon sGiantStomp = {QUAKE(6), .dizzyChance = 30, .dizzyTime = 1};
static BattleWeapon sMegaFireball = {THROWN(8), .element = ELEMENT_FIRE};
static BattleWeapon sInferno = {AREA(5), .element = ELEMENT_FIRE, .burnChance = 50, .burnTime = 2};

/* (percent, 100 normal: sleep, stop, dizzy, poison, confuse, electric, burn, freeze, huge, tiny, attack up,
 * attack down, defence up, defence down, allergic, fright, gale force, fast, slow, dodgy, invisible, OHKO) */
static StatusVulnerability sRegist[B_COUNT] = {
    {70, 60, 70, 90, 70, 100, 100, 80, 100, 80, 100, 100, 100, 100, 100, 0, 0, 100, 80, 100, 100, 0}, /* Goomba */
    {60, 50, 60, 80, 60, 100, 100, 70, 100, 70, 100, 90, 100, 100, 100, 0, 0, 100, 70, 100, 100, 0},  /* Pokey */
    {60, 50, 70, 0, 60, 100, 100, 70, 100, 70, 100, 90, 100, 100, 100, 0, 0, 100, 70, 100, 100, 0},   /* Blooper */
    {60, 50, 60, 0, 50, 100, 100, 70, 100, 70, 100, 90, 100, 100, 100, 0, 0, 100, 70, 100, 100, 0},   /* Petey */
    {60, 50, 60, 80, 50, 100, 100, 0, 100, 70, 100, 90, 100, 100, 100, 0, 0, 100, 60, 100, 100, 0},   /* Blizzard */
    {50, 40, 60, 70, 40, 100, 100, 50, 100, 60, 100, 80, 100, 90, 100, 0, 0, 100, 60, 100, 100, 0},   /* Kamek */
    {40, 30, 50, 60, 40, 100, 100, 50, 100, 50, 100, 80, 100, 90, 100, 0, 0, 100, 50, 100, 100, 0},   /* Jr. */
    {30, 20, 40, 50, 30, 100, 0, 40, 100, 40, 100, 70, 100, 80, 100, 0, 0, 100, 40, 100, 100, 0},    /* Bowser */
};

static BattleUnitDefense sDef[4] = {{{0, 0, 0, 0, 0}}, {{1, 1, 1, 1, 1}}, {{2, 2, 2, 2, 2}}, {{3, 3, 3, 3, 3}}};
/* (normal, fire, ice, explosion, electric: 0 as is, 1 weak (+1), 2 nothing) */
static BattleUnitDefenseAttr sDefAttr[B_COUNT] = {
    {{0, 0, 0, 0, 0}}, {{0, 0, 0, 0, 0}}, {{0, 0, 0, 0, 1}}, {{0, 1, 0, 0, 0}},
    {{0, 1, 2, 0, 0}}, {{0, 0, 0, 0, 0}}, {{0, 0, 0, 0, 0}}, {{0, 0, 0, 0, 0}},
};

/* pose tables: the statuses and the actions (battle_unit.h BattlePoseType) on each model's own animations, made as a
 * fight is (the stand, hurt, walk, run, talk picked by the rules above), ended by BTL_POSE_MAX */
#define POSE_ROWS 21
static PoseTableEntry sPoses[B_COUNT][2][POSE_ROWS];
static PoseTableEntry sPropPoses[B_COUNT][POSE_ROWS];

static void fillPoses(PoseTableEntry* t, const Model* m) {
    static const signed char kStand[] = {STATUS_SLEEP, STATUS_STOP, STATUS_FREEZE, STATUS_POISON, BTL_POSE_NORMAL,
                                         31, 50, 51, BTL_POSE_DANGER, BTL_POSE_STAY_DEFAULT};
    const char *s = standOf(m), *d = hurtOf(m), *w = walkOf(m), *r = runOf(m), *tk = talkOf(m), *dz = dizzyOf(m);
    int i, n = 0;
    t[n].poseType = STATUS_DIZZY, t[n++].poseName = dz;
    t[n].poseType = STATUS_CONFUSE, t[n++].poseName = dz;
    for (i = 0; i < (int)sizeof(kStand); i++) {
        t[n].poseType = kStand[i];
        t[n++].poseName = s;
    }
    t[n].poseType = 29, t[n++].poseName = d;
    t[n].poseType = 30, t[n++].poseName = d;
    t[n].poseType = BTL_POSE_DAMAGE, t[n++].poseName = d;
    t[n].poseType = BTL_POSE_PERIL, t[n++].poseName = d;
    t[n].poseType = BTL_POSE_RUN, t[n++].poseName = r;
    t[n].poseType = 41, t[n++].poseName = w;
    t[n].poseType = BTL_POSE_WALK, t[n++].poseName = w;
    t[n].poseType = BTL_POSE_TALK, t[n++].poseName = tk;
    t[n].poseType = BTL_POSE_MAX, t[n++].poseName = NULL;
}

static void fillPropPoses(PoseTableEntry* t, const Model* m) {
    const char* s = standOf(m);
    t[0].poseType = BTL_POSE_NORMAL, t[0].poseName = s;
    t[1].poseType = BTL_POSE_STAY_DEFAULT, t[1].poseName = s;
    t[2].poseType = BTL_POSE_MAX, t[2].poseName = NULL;
}

static BattleDataEntry sData[] = {
    {48, btldefaultevt_Dummy},
    {0, NULL},
};

/* a crowd (kBoss.crowd): where each of the rest stands from the one in front, in drawn units: how far behind it
 * (away from the way it faces) and how far to its side (+ toward the camera in battle). A loose few rows, no two
 * closer than about a Goomba and a bit; the same in Star Haven and in battle */
#define CROWD_MAX 15
static const short kCrowd[CROWD_MAX][2] = {
    {21, -19}, {24, 18},  {40, -2},  {46, -32}, {50, 27},  {64, -16}, {69, 11},  {83, -35},
    {86, 32},  {90, -3},  {106, -21}, {110, 19}, {120, -40}, {126, 2}, {133, 35},
};
/* the order they leave in as its HP goes (a crowd's index each): back and front, sides mixed */
static const signed char kCrowdLeave[CROWD_MAX] = {14, 7, 11, 3, 12, 0, 9, 5, 13, 2, 8, 4, 10, 1, 6};

static int crowdOf(int b) {
    return bossOk(b) ? (kBoss[b].crowd < CROWD_MAX ? kBoss[b].crowd : CROWD_MAX) : 0;
}

/* each one's own pace and its place in its stand (frames), so no two move together */
static float crowdRate(int i) {
    return 0.88f + 0.06f * (float)(i % 5);
}

static float crowdPhase(int i) {
    return (float)((i * 37) % 60);
}

/* each boss's parts: 1 itself, 2 what it throws (hidden until thrown), 3 on its crowd; its second form's part 1 */
#define CROWD_PART 3
static BattleUnitKindPart sParts[B_COUNT][2 + CROWD_MAX];
static BattleUnitKindPart sFormPart[B_COUNT][1];

/* a part's numbers from what's drawn: its model's box at its scale */
static void partFrom(BattleUnitKindPart* p, int num, const char* partName, const Model* m, int b, int def,
                     PoseTableEntry* poses) {
    const float h = (m->bb[4] - m->bb[1]) * m->scale, w = (m->bb[3] - m->bb[0]) * m->scale;
    const float hh = h > 20.0f ? h : 20.0f, ww = w > 20.0f ? w : 20.0f;
    memset(p, 0, sizeof(*p));
    p->partNum = num;
    p->partName = partName;
    p->modelName = m->as;
    p->hitBaseOffset.y = hh * 0.5f;
    p->hitCursorBaseOffset.y = hh;
    p->shadowSize = (s16)(ww < 120.0f ? ww : 120.0f);
    p->hitHeight = (s16)hh;
    p->baseAlpha = 255;
    p->defense = &sDef[def < 0 ? 0 : def > 3 ? 3 : def];
    p->defenseAttr = &sDefAttr[b];
    p->attributes = PART_ATTR_MAIN | PART_ATTR_GUARD_COVER;
    p->counterAttributes = (PartsCounterAttribute_Flags)kBoss[b].counter;
    p->poseTable = poses;
}

/* --- the fight's C side --- */

static int sFighting = -1; /* the boss whose fight is set or on (its music asked for), -1 none */

static BattleUnit* selfUnit(EventEntry* event) {
    const s32 id = BattleTransID(event, BTL_UNIT_SELF);
    return id >= 0 ? BattleGetUnitPtr(_battleWorkPointer, id) : NULL;
}

/* (the unit types are shared with spm_bosses_aurora.c's: the boss is the one fighting now, if it is this unit) */
static int bossOfUnit(const BattleUnit* u) {
    return u != NULL && bossOk(sFighting) && (int)u->currentKind == kBoss[sFighting].type ? sFighting : -1;
}

/* its HP as a share of its maximum, in percent (the same whatever a rule made of its numbers) */
static int hpShare(const BattleUnit* u) {
    return u != NULL && u->maxHp > 0 ? u->currentHp * 100 / u->maxHp : 100;
}

/* the moves (the scripts below by these) */
enum {
    M_NONE,
    M_STOMP, M_RAIN, M_SLAM, M_CROWN, M_RCHARGE, M_BURST, M_CRUSH,    /* Megasparkle Goomba */
    M_SPIKE, M_TOSS, M_PQUAKE, M_BREAK, M_BONK, M_SHOWER,             /* Tower Power Pokey */
    M_SLAP, M_INK, M_BODY, M_POISON, M_FRENZY,                        /* Gooper Blooper */
    M_CHOMP, M_SPIT, M_FLOP, M_RAGE, M_LEAF,                          /* Petey Piranha */
    M_SNOWBALL, M_SSLAM, M_BLIZZ, M_HEAL, M_GATHER, M_AVALANCHE,      /* Mizzter Blizzard */
    M_BLAST, M_TRIPLE, M_SHRINK, M_DASH, M_MIRROR, M_STORM,           /* Kamek */
    M_SPIN, M_JSTOMP, M_JFIRE, M_GUARD, M_BARRAGE, M_JPOUND,          /* Bowser Jr. */
    M_CLAW, M_BREATH, M_SHELL, M_ROAR, M_GIANT, M_GSTOMP, M_FIREBALL, M_INFERNO, /* Bowser */
};

/* tests (the move sweep, ssb_sweep_*): $TTYD_SSB_SWEEP=1 plays each of the boss's moves in turn (kSweep), its
 * second form's after the change, held at 60% of its HP or more (ssbDamagePre) until each has been played; then it
 * fights as it would. With it, three stills of each move: "ssbsheet_<boss>_m<N>_<a wind-up | b release | c hit>"
 * (N its place in kSweep), each logged "[ssb] sheet: <boss> move N <phase> in F" (evt_ssb_ph, timed by each move's
 * own script; tools/port/boss_sheet.py makes the contact sheets). */
static const signed char kSweep[B_COUNT][8] = {
    {M_STOMP, M_RAIN, M_SLAM, M_CROWN, M_RCHARGE, M_BURST, M_CRUSH},
    {M_SPIKE, M_TOSS, M_PQUAKE, M_BREAK, M_BONK, M_SHOWER},
    {M_SLAP, M_INK, M_BODY, M_POISON, M_FRENZY},
    {M_CHOMP, M_SPIT, M_FLOP, M_RAGE, M_LEAF},
    {M_SNOWBALL, M_SSLAM, M_BLIZZ, M_HEAL, M_GATHER, M_AVALANCHE},
    {M_BLAST, M_TRIPLE, M_SHRINK, M_DASH, M_MIRROR, M_STORM},
    {M_SPIN, M_JSTOMP, M_JFIRE, M_GUARD, M_BARRAGE, M_JPOUND},
    {M_CLAW, M_BREATH, M_SHELL, M_ROAR, M_GIANT, M_GSTOMP, M_FIREBALL, M_INFERNO},
};
static signed char sSweepAt[B_COUNT];
static int sSheetMove, sSheetBoss = -1;
static unsigned int sSheetDone[B_COUNT][3];

static int sweepOn(void) {
    static int sSweep = -1;
    if (sSweep < 0) {
        const char* v = getenv("TTYD_SSB_SWEEP");
        sSweep = v != NULL && v[0] == '1';
    }
    return sSweep;
}

/* the sweep still holds the boss up (moves of its list not played yet) */
static int sweepHold(int b) {
    return sweepOn() && bossOk(b) && sSweepAt[b] < 8 && kSweep[b][sSweepAt[b]] != 0;
}

void portShotRequestIn(const char* name, int frames); /* shot_aurora.c */

/* in: the phase (0 wind-up, 1 release, 2 hit), the frames from now: that still of the move being played (once) */
USER_FUNC(evt_ssb_ph) {
    static const char* const kPhase[] = {"a_windup", "b_release", "c_hit"};
    static const char* const kWho[B_COUNT] = {"goomba", "pokey", "blooper", "petey",
                                              "blizzard", "kamek", "jr", "bowser"};
    EvtWord* args = event->args;
    const int ph = evtGetValue(event, args[0]);
    const int frames = evtGetValue(event, args[1]);
    const int b = sSheetBoss;
    char name[64];
    (void)isFirstCall;
    if (portBossFxCheckOn()) {
        /* (tests: the move's state checks, bossfx_check.h; its target where the script holds one in LW(3)) */
        const BattleUnit* self = selfUnit(event);
        const int id = evtGetValue(event, LW(3));
        portBossFxPhase(self, ph, frames);
        if (id >= 0 && id < BATTLE_UNIT_MAX && _battleWorkPointer != NULL) {
            portBossFxTarget(BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, id)));
        }
    }
    if (!sweepOn() || !bossOk(b) || ph < 0 || ph > 2 || sSheetMove <= 0 || sSheetMove > 8 ||
        (sSheetDone[b][ph] & (1u << sSheetMove))) {
        return EVT_RETURN_DONE;
    }
    sSheetDone[b][ph] |= 1u << sSheetMove;
    snprintf(name, sizeof(name), "ssbsheet_%s_m%d_%s", kWho[b], sSheetMove, kPhase[ph]);
    portShotRequestIn(name, frames < 1 ? 1 : frames);
    printf("[ssb] sheet: %s move %d %s in %d\n", kBoss[b].english, sSheetMove, kPhase[ph], frames);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the move being played (its look, evt_ssb_look) */
static int sLookMove;

/* the look of each move in flight (port/include/port/boss_looks.h): what travels between its wind-up and its hit,
 * where its own script shows nothing there (the sweep's stills: a breath, a wave, a quake, a magic shot with no
 * model of its own) */
static int lookOf(int move) {
    switch (move) {
        case M_SLAM: return BOSS_LOOK_QUAKE;
        case M_BURST: return BOSS_LOOK_SPARKLE;
        case M_CRUSH: return BOSS_LOOK_QUAKE;
        case M_PQUAKE: return BOSS_LOOK_QUAKE;
        case M_SHOWER: return BOSS_LOOK_ROCKS;
        case M_INK: return BOSS_LOOK_INK;
        case M_BODY: return BOSS_LOOK_QUAKE;
        case M_POISON: return BOSS_LOOK_INK;
        case M_FRENZY: return BOSS_LOOK_INK;
        case M_SPIT: return BOSS_LOOK_INK;
        case M_FLOP: return BOSS_LOOK_QUAKE;
        case M_LEAF: return BOSS_LOOK_LEAVES;
        case M_BLIZZ: return BOSS_LOOK_SNOW;
        case M_AVALANCHE: return BOSS_LOOK_SNOW;
        case M_STORM: return BOSS_LOOK_SPELLS;
        case M_JFIRE: return BOSS_LOOK_FIRE;
        case M_JPOUND: return BOSS_LOOK_QUAKE;
        case M_BREATH: return BOSS_LOOK_FIRE;
        case M_SHELL: return BOSS_LOOK_QUAKE;
        case M_ROAR: return BOSS_LOOK_DARK_WAVE;
        case M_GSTOMP: return BOSS_LOOK_QUAKE;
        case M_FIREBALL: return BOSS_LOOK_FIRE;
        case M_INFERNO: return BOSS_LOOK_FIRE_PILLAR;
        default: return BOSS_LOOK_NONE;
    }
}

/* in: the target (-1: everyone), 1 for a throw with no model of its own (its look, else a ball of magic): the move's
 * look as it lets go */
USER_FUNC(evt_ssb_look) {
    EvtWord* args = event->args;
    const int id = evtGetValue(event, args[0]);
    const int thrown = evtGetValue(event, args[1]);
    BattleUnit* self = selfUnit(event);
    const BattleUnit* target = id >= 0 && _battleWorkPointer != NULL
                                   ? BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, id))
                                   : NULL;
    portBossFxTarget(target);
    int look = lookOf(sLookMove);
    (void)isFirstCall;
    if (thrown && look == BOSS_LOOK_NONE) {
        look = BOSS_LOOK_MAGIC;
    }
    portBossLook(look, self, target);
    return EVT_RETURN_DONE;
}

static int chance(int percent) {
    return rand() % 100 < percent;
}

/* The boss's half-HP line: the battle's channel (BGM_CHUBOSS_BATTLE1, its theme in its place) started again, so the
 * override just set (its PINCH stream) plays from here, as Sticker Star's own fight switches */
static void pinchMusic(void) {
    int idx;
    for (idx = 0; idx < 2; idx++) {
        const u32 id = psbgm[idx].listId;
        if (id != 0 && id != 0xFFFFFFFFu && (int)id < portBgmCount() &&
            strcmp(portBgmName((int)id), "BGM_CHUBOSS_BATTLE1") == 0) {
            const int ok = portPsndBgmRestart(idx);
            printf("[ssb] its low-HP theme: BGM channel %d %s\n", idx, ok ? "plays it" : "kept (it couldn't start again)");
            fflush(stdout);
        }
    }
}

/* in: the boss; out: its move this turn, 1 when its half-HP line is said first. Its turn counter, cooldown, phase,
 * form and armed move are its unit work (UW_*), kept here. */
USER_FUNC(evt_ssb_pick) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    BattleUnit* u = selfUnit(event);
    int move = M_NONE, line = 0, turn, half, cool, formOk;
    (void)isFirstCall;
    if (u == NULL || !bossOk(b)) {
        evtSetValue(event, args[1], M_NONE);
        evtSetValue(event, args[2], 0);
        return EVT_RETURN_DONE;
    }
    u->work[UW_TURN]++;
    if (u->work[UW_COOL] > 0) {
        u->work[UW_COOL]--;
    }
    turn = (int)u->work[UW_TURN];
    cool = (int)u->work[UW_COOL];
    half = hpShare(u) <= 50;
    if (half && u->work[UW_PHASE] == 0) {
        u->work[UW_PHASE] = 1;
        line = 1;
        if (kBoss[b].pinch != NULL) {
            portSsMusicOverride(kBoss[b].pinch, 1);
            pinchMusic(); /* (its low-HP theme now: the override alone waited for the next battle) */
        }
    }
    formOk = hasModel(b, MD_FORM);
    switch (b) {
        case B_GOOMBA:
            /* (the crowned stack's moves need its model: without it the first form's go on, its line said) */
            if (half && u->work[UW_FORM] == 0) {
                move = M_CROWN;
                u->work[UW_FORM] = 1;
            } else if (u->work[UW_FORM] != 0 && formOk) {
                move = turn % 3 == 0 ? M_CRUSH : chance(50) ? M_RCHARGE : M_BURST;
            } else {
                move = turn % 3 == 0 ? M_SLAM : chance(55) ? M_STOMP : M_RAIN;
            }
            break;
        case B_POKEY:
            if (half && u->work[UW_FORM] == 0) {
                move = M_BREAK;
                u->work[UW_FORM] = 1;
            } else if (u->work[UW_FORM] != 0 && formOk) {
                move = turn % 3 == 0 ? M_SHOWER : M_BONK;
            } else {
                move = turn % 3 == 0 ? M_PQUAKE : chance(55) ? M_SPIKE : M_TOSS;
            }
            break;
        case B_BLOOPER:
            if (turn >= 2 && cool <= 0) {
                move = M_POISON;
                u->work[UW_COOL] = 4;
            } else if (turn % 3 == 0) {
                move = M_BODY;
            } else if (half) {
                move = chance(50) ? M_FRENZY : M_SLAP;
            } else {
                move = chance(55) ? M_SLAP : M_INK;
            }
            break;
        case B_PETEY:
            if (half && u->work[UW_ONCE] == 0) {
                move = M_RAGE; /* (once) */
                u->work[UW_ONCE] = 1;
            } else if (turn % 3 == 0) {
                move = half ? M_LEAF : M_FLOP;
            } else {
                move = chance(55) ? M_CHOMP : M_SPIT;
            }
            break;
        case B_BLIZZARD:
            if (u->work[UW_ARMED]) {
                u->work[UW_ARMED] = 0;
                move = M_AVALANCHE;
            } else if (half && u->work[UW_ONCE] == 0) {
                move = M_HEAL; /* (once) */
                u->work[UW_ONCE] = 1;
                u->work[UW_COOL] = 2;
            } else if (half && cool <= 0) {
                move = M_GATHER;
                u->work[UW_COOL] = 4;
                u->work[UW_ARMED] = 1;
            } else if (turn % 3 == 0) {
                move = M_BLIZZ;
            } else {
                move = chance(50) ? M_SNOWBALL : M_SSLAM;
            }
            break;
        case B_KAMEK:
            if (turn % 4 == 0) {
                move = M_SHRINK;
            } else if (half && cool <= 0) {
                move = M_MIRROR;
                u->work[UW_COOL] = 4;
            } else if (half && turn % 3 == 0) {
                move = M_STORM;
            } else if (half) {
                move = chance(50) ? M_DASH : M_TRIPLE;
            } else {
                move = chance(55) ? M_BLAST : M_TRIPLE;
            }
            break;
        case B_JR:
            if (half && cool <= 0) {
                move = M_GUARD;
                u->work[UW_COOL] = 4;
            } else if (turn % 3 == 0) {
                move = half ? M_JPOUND : M_JFIRE;
            } else if (half) {
                move = chance(50) ? M_BARRAGE : M_SPIN;
            } else {
                move = chance(50) ? M_SPIN : M_JSTOMP;
            }
            break;
        default: /* Bowser */
            if (half && u->work[UW_FORM] == 0) {
                move = M_GIANT;
                u->work[UW_FORM] = 1;
            } else if (u->work[UW_FORM] != 0 && formOk) {
                move = turn % 3 == 0 ? M_INFERNO : chance(50) ? M_GSTOMP : M_FIREBALL;
            } else if (turn % 4 == 0) {
                move = M_ROAR;
            } else if (turn % 3 == 0) {
                move = M_SHELL;
            } else {
                move = chance(50) ? M_CLAW : M_BREATH;
            }
            break;
    }
    if (sweepHold(b)) {
        /* (tests: the move sweep's next; a form's change sets its form, an armed move's follow-up comes next) */
        move = kSweep[b][sSweepAt[b]++];
        u->work[UW_ARMED] = 0;
        if (move == M_CROWN || move == M_BREAK || move == M_GIANT) {
            u->work[UW_FORM] = 1;
            u->work[UW_PHASE] = 1;
            line = 1; /* (a form's change says its half-HP line: spmb_form's, ssb_form's say) */
        }
        printf("[ssb] sweep: %s plays move %d (%d of the sweep)\n", kBoss[b].english, move, sSweepAt[b]);
    }
    if (sweepOn()) {
        int k;
        sSheetBoss = b;
        for (k = 0; k < 8 && kSweep[b][k] != move; k++) {
        }
        sSheetMove = k < 8 ? k + 1 : 0;
        if (sSheetMove > 0) {
            portBossFxBegin("ss", kBoss[b].english, sSheetMove, u); /* (tests: its state checks) */
        }
    }
    sLookMove = move;
    printf("[ssb] %s's turn %d (HP %d%%): move %d%s\n", kBoss[b].english, turn, hpShare(u), move,
           line ? ", its half-HP line first" : "");
    fflush(stdout);
    evtSetValue(event, args[1], move);
    evtSetValue(event, args[2], line);
    return EVT_RETURN_DONE;
}

/* in: a TTYD sound's name (0 none). The same one again within 4 frames is left out: a move that reaches Mario and
 * his partner at once hit with one sound each, two loud copies 16 ms apart, and the mix clipped (Gooper Blooper's
 * Poison Ink, Bowser's Inferno: the audio oracle's clipped samples) */
/* in: a sound's id (psndSFXOn's) */
USER_FUNC(evt_ssb_sfx_off) {
    (void)isFirstCall;
    psndSFXOff((s32)evtGetValue(event, event->args[0]));
    return EVT_RETURN_DONE;
}

/* LW(0): a sound to stop two seconds on. TTYD's own scripts stop a looping one themselves (Bowser's
   SFX_BOSS_KOOPA_FIRE_BREATH1: unit_boss_koopa.c turns it off 1.5 s in); these play any, so each is stopped: Bowser's
   breath went on to the fight's end, one more each time, and the mix clipped for its last two minutes */
static EVT_BEGIN(ssb_sfx_stop)
    WAIT_FRAMES(120)
    CALL(evt_ssb_sfx_off, LW(0))
    RETURN
EVT_END()

USER_FUNC(evt_ssb_sfx) {
    static const char* sLast;
    static u32 sLastAt;
    const char* name = (const char*)evtGetValue(event, event->args[0]);
    const u32 now = VIGetRetraceCount();
    (void)isFirstCall;
    if (name != NULL && name[0] != '\0') {
        s32 id;
        if (sLast != NULL && strcmp(sLast, name) == 0 && now - sLastAt < 4) {
            return EVT_RETURN_DONE;
        }
        sLast = name;
        sLastAt = now;
        /* a hit lands with Mario's own guard/damage sounds: a little under full so the three never clip (Bowser's
           fire, on everyone, lands on his breath still sounding, the guard's clank and its Nice: ssbaud_bowser's
           clip at 53.7 s once the guard sounded only once, so his breath and its fire both) */
        id = strcmp(name, "SFX_KUPPA_BRED_TACKLE_HIT1") == 0 || strcmp(name, "SFX_BTL_DAMAGE_FIRE1") == 0 ||
                     strcmp(name, "SFX_BOSS_KOOPA_FIRE_BREATH1") == 0
                 ? psndSFXOnVol(name, 0x58)
                 : psndSFXOn(name);
        if (id >= 0) {
            EventEntry* e = evtEntry(ssb_sfx_stop, 10, 0);
            if (e != NULL) {
                e->lwData[0] = (EvtWord)id;
            }
        }
    }
    return EVT_RETURN_DONE;
}

/* --- a move's poses (the top says how they're picked): set as the move starts, each played by its script --- */

enum { R_WIND, R_RUN, R_STRIKE, R_RECOVER, R_COUNT };
static const char* sRole[R_COUNT];

/* the moves' names (the logs: M_* order) */
static const char* const kMoveName[] = {
    "nothing",
    "Sparkle Stomp", "Goomba Rain", "Stack Slam", "the crown", "Royal Charge", "Sparkle Burst", "Crown Crush",
    "Spike Slam", "Segment Toss", "Pokey Quake", "the break", "Head Bonk", "Spike Shower",
    "Tentacle Slap", "Ink Blast", "Body Slam", "Poison Ink", "Tentacle Frenzy",
    "Chomp", "Goop Spit", "Belly Flop", "Rage", "Leaf Storm",
    "Snowball", "Snow Slam", "Blizzard", "Fresh Snow", "the cold gathered", "Avalanche",
    "Magic Blast", "Triple Spell", "Shrink Spell", "Broom Dash", "Mirror Magic", "Spellstorm",
    "Shell Spin", "Jr. Stomp", "Junior Fire", "Shell Guard", "Shell Barrage", "Junior Pound",
    "Claw Swipe", "Fire Breath", "Shell Slam", "Roar", "the giant", "Giant Stomp", "Mega Fireball", "Inferno",
};
_Static_assert(sizeof(kMoveName) / sizeof(kMoveName[0]) == M_INFERNO + 1, "a name for each move");

/* in: the move's wind-up, run, strike and recovery chains ("" none) */
USER_FUNC(evt_ssb_poses) {
    int i;
    (void)isFirstCall;
    for (i = 0; i < R_COUNT; i++) {
        sRole[i] = (const char*)evtGetValue(event, event->args[i]);
    }
    return EVT_RETURN_DONE;
}

/* each move's animation logged the first time it plays it */
static struct {
    signed char move, role;
    const char* name;
} sPlayed[256];
static int sPlayedCount;

static void logPlayed(int b, int role, const char* name) {
    static const char* const kRole[R_COUNT] = {"wind-up", "run", "strike", "recovery"};
    const int move = sLookMove > M_NONE && sLookMove <= M_INFERNO ? sLookMove : M_NONE;
    int i;
    for (i = 0; i < sPlayedCount; i++) {
        if (sPlayed[i].move == move && sPlayed[i].role == role && strcmp(sPlayed[i].name, name) == 0) {
            return;
        }
    }
    if (sPlayedCount < (int)(sizeof(sPlayed) / sizeof(sPlayed[0]))) {
        sPlayed[sPlayedCount].move = (signed char)move;
        sPlayed[sPlayedCount].role = (signed char)role;
        sPlayed[sPlayedCount].name = name;
        sPlayedCount++;
    }
    printf("[ssb] %s: %s plays %s (%s)\n", kBoss[b].english, kMoveName[move], name, kRole[role]);
    fflush(stdout);
}

/* the step k of the role's chain on the boss's part 1 (an animation already on goes on, unless restart and k is 0);
 * its frames into userWork[1]. 0: no step k */
static int playStep(EventEntry* event, int role, int k, int restart, int dflt) {
    BattleUnit* u = selfUnit(event);
    const int b = bossOfUnit(u);
    const Model* m;
    BattleUnitPart* part;
    const char* name;
    int frames;
    if (!bossOk(b) || role < 0 || role >= R_COUNT) {
        return 0;
    }
    m = drawnModel(b, u->work[UW_DRAWN]);
    if (!chainStep(m, sRole[role], k, dflt, &name, &frames)) {
        return 0;
    }
    part = BattleGetUnitPartsPtr(BattleTransID(event, BTL_UNIT_SELF), 1);
    if (part != NULL && ((restart && k == 0) || strcmp(part->poseName, name) != 0)) {
        BtlUnit_SetAnim(part, name);
    }
    logPlayed(b, role, name);
    event->userWork[1] = (EvtWord)(frames > 0 ? frames : 0);
    return 1;
}

/* in: a role (R_*), 1 to start it over if it's on (a strike played again), the frames of a step with none given:
 * the move's chain for that role played, each step for its frames (done after the last's) */
USER_FUNC(evt_ssb_play) {
    EvtWord* args = event->args;
    const int role = evtGetValue(event, args[0]);
    if (isFirstCall) {
        event->userWork[0] = 0; /* (the step) */
        if (!playStep(event, role, 0, evtGetValue(event, args[1]), evtGetValue(event, args[2]))) {
            return EVT_RETURN_DONE;
        }
    }
    for (;;) {
        if (event->userWork[1] > 0) {
            event->userWork[1]--;
            return EVT_RETURN_BLOCK;
        }
        event->userWork[0]++;
        if (!playStep(event, role, (int)event->userWork[0], 0, evtGetValue(event, args[2]))) {
            return EVT_RETURN_DONE;
        }
    }
}

/* the unit of the script's word (LW(3): its target), NULL none */
static BattleUnit* unitOfWord(EventEntry* event, EvtWord w) {
    const int id = evtGetValue(event, w);
    return id >= 0 && _battleWorkPointer != NULL ? BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, id))
                                                 : NULL;
}

/* the strike being played (evt_ssb_strike): read from its model's joints as drawn (boss_tells.h) */
static BossStrike sStrike;
static int sStrikeChainOver;

/* in: a role (R_STRIKE), 1 to start it over, the frames of a step with none given, the strike's kind
 * (BOSS_STRIKE_*); LW(3) its target. The role's chain played as evt_ssb_play's, done on the frame the model
 * touches the target (TTYD hits, and judges the guard, on the attacker's touch); a strike whose touch isn't read
 * by its chain's end gets 24 frames more, then is done there */
USER_FUNC(evt_ssb_strike) {
    EvtWord* args = event->args;
    const int role = evtGetValue(event, args[0]);
    BattleUnit* self = selfUnit(event);
    const BattleUnit* target = unitOfWord(event, LW(3));
    const int b = bossOfUnit(self);
    if (isFirstCall) {
        event->userWork[0] = 0;
        sStrikeChainOver = 0;
        portBossTellsTrack(self);
        portBossStrikeBegin(&sStrike, self, target, evtGetValue(event, args[3]));
        portBossFxStrike(self, sStrike.kind);
        if (!playStep(event, role, 0, evtGetValue(event, args[1]), evtGetValue(event, args[2]))) {
            sStrikeChainOver = 1;
            event->userWork[1] = sStrike.kind == BOSS_STRIKE_AREA ? 2 : 24; /* (on everyone: its chain's end) */
        }
        return EVT_RETURN_BLOCK;
    }
    if (portBossStrikeContact(&sStrike, self, target)) {
        printf("[ssb] %s: %s touches on frame %d of its strike%s\n", bossOk(b) ? kBoss[b].english : "?",
               kMoveName[sLookMove > M_NONE && sLookMove <= M_INFERNO ? sLookMove : M_NONE], sStrike.frames,
               sStrikeChainOver ? " (past its chain)" : "");
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    for (;;) {
        if (event->userWork[1] > 0) {
            event->userWork[1]--;
            return EVT_RETURN_BLOCK;
        }
        if (sStrikeChainOver) {
            printf("[ssb] %s: %s: no touch read, hit on frame %d of its strike\n", bossOk(b) ? kBoss[b].english : "?",
                   kMoveName[sLookMove > M_NONE && sLookMove <= M_INFERNO ? sLookMove : M_NONE], sStrike.frames);
            fflush(stdout);
            return EVT_RETURN_DONE;
        }
        event->userWork[0]++;
        if (!playStep(event, role, (int)event->userWork[0], 0, evtGetValue(event, args[2]))) {
            sStrikeChainOver = 1;
            event->userWork[1] = sStrike.kind == BOSS_STRIKE_AREA ? 2 : 24; /* (on everyone: its chain's end) */
        }
    }
}

/* in: a kind (BOSS_STRIKE_*, BOSS_STRIKE_AREA): the move's strike begins here (tests: bossfx_check.h's tell) */
/* the stage shaken by its move on everyone: what's seen (tests: bossfx_check.h's tell) */
USER_FUNC(evt_ssb_fx_seen) {
    (void)isFirstCall;
    portBossFxSeen(selfUnit(event));
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_ssb_fx_strike) {
    (void)isFirstCall;
    portBossFxStrike(selfUnit(event), evtGetValue(event, event->args[0]));
    return EVT_RETURN_DONE;
}

/* in: a role: its chain's first step put on, not waited for */
USER_FUNC(evt_ssb_pose_first) {
    (void)isFirstCall;
    playStep(event, evtGetValue(event, event->args[0]), 0, 1, 0);
    return EVT_RETURN_DONE;
}

/* in: the weapon; out: the strike's kind (a jump onto its target: BOSS_STRIKE_STOMP, else BOSS_STRIKE_LUNGE) */
USER_FUNC(evt_ssb_kind) {
    const BattleWeapon* w = (const BattleWeapon*)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1],
                w != NULL && (w->targetPropertyFlags & TARGET_PROP_JUMPLIKE) ? BOSS_STRIKE_STOMP : BOSS_STRIKE_LUNGE);
    return EVT_RETURN_DONE;
}

/* in: the target; out: x where it stands to lunge at it (boss_tells.h) */
USER_FUNC(evt_ssb_standoff) {
    BattleUnit* self = selfUnit(event);
    (void)isFirstCall;
    portBossTellsTrack(self);
    evtSetValue(event, event->args[1], (EvtWord)(int)portBossStandOff(self, unitOfWord(event, event->args[0])));
    return EVT_RETURN_DONE;
}

/* The camera for a move on the stage (as TTYD's bosses; ssb_cam): in: the kind (1 the whole stage, as Hooktail's
 * and Bowser's stomps and breaths; 2 the stage seen from further back and higher, for what leaps out of the stage's
 * frame), the target (2: the middle between it and the boss) */
/* out: 1 it reaches above a close two-shot (portBossTall) */
/* in: its target; done once its ball of magic is in the target's box, or 28 frames on (its other looks, ink, fire,
 * a stream: in the box 29 or 30 frames on) */
USER_FUNC(evt_ssb_magic_wait) {
    const BattleUnit* target = unitOfWord(event, event->args[0]);
    if (isFirstCall) {
        event->userWork[0] = 0;
    }
    event->userWork[0] = (EvtWord)((int)event->userWork[0] + 1);
    return (int)event->userWork[0] >= 28 || ((int)event->userWork[0] >= 12 && portBossMagicIn(target))
               ? EVT_RETURN_DONE
               : EVT_RETURN_BLOCK;
}

USER_FUNC(evt_ssb_tall) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portBossTall(selfUnit(event)));
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_ssb_cam) {
    EvtWord* args = event->args;
    const int kind = evtGetValue(event, args[0]);
    BattleUnit* self = selfUnit(event);
    const BattleUnit* target = unitOfWord(event, args[1]);
    (void)isFirstCall;
    portBossShot(self, target, kind == 2 ? 1 : kind == 3 ? 2 : 0); /* (1 the stage, 2 with its leap's room, 3 with its
                                                                       highest yet) */
    return EVT_RETURN_DONE;
}

/* In an attack on everyone the guard is judged once (unit_boss_gonbaba.c's breath: one press for the party); a
 * second judgement on the same frame would read a pad the first has cleared. in: 1 a hit on everyone begins, 0 it
 * ends */
static int sAllHits, sAllJudged;
USER_FUNC(evt_ssb_all) {
    (void)isFirstCall;
    sAllHits = evtGetValue(event, event->args[0]);
    sAllJudged = 0;
    portBattleGuardSoundOnce(sAllHits); /* (one clank and Nice for the party, as the one judgement) */
    return EVT_RETURN_DONE;
}

/* btlevtcmd_ResultACDefence on (LW(3), LW(9)), once in an attack on everyone; HP kept for the hit's log line */
static int sHpBefore;
USER_FUNC(evt_ssb_guard) {
    BattleUnit* self = selfUnit(event);
    BattleUnit* target = unitOfWord(event, event->args[0]);
    sHpBefore = target != NULL ? target->currentHp : 0;
    if (isFirstCall) {
        portBossFxGuard(self, target);
    }
    if (sAllHits && sAllJudged) {
        return EVT_RETURN_DONE;
    }
    if (btlevtcmd_ResultACDefence(event, isFirstCall) == EVT_RETURN_BLOCK) {
        return EVT_RETURN_BLOCK;
    }
    sAllJudged = 1;
    return EVT_RETURN_DONE;
}

/* after the damage: the hit's line (tests: what it took, guarded or not) */
USER_FUNC(evt_ssb_hit_log) {
    BattleUnit* self = selfUnit(event);
    const BattleUnit* target = unitOfWord(event, event->args[0]);
    const int b = bossOfUnit(self);
    (void)isFirstCall;
    if (target != NULL) {
        printf("[ssb] %s: %s hits kind %d for %d (HP %d -> %d, guard %d)\n", bossOk(b) ? kBoss[b].english : "?",
               kMoveName[sLookMove > M_NONE && sLookMove <= M_INFERNO ? sLookMove : M_NONE], (int)target->currentKind,
               sHpBefore - target->currentHp, sHpBefore, (int)target->currentHp,
               (int)BattleActionCommandGetDefenceResult());
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* out: the frames from an attack on everyone's strike to its hit (boss_looks.h portBossLookArrival) */
USER_FUNC(evt_ssb_look_land) {
    (void)isFirstCall;
    portBossLookLand(lookOf(sLookMove), selfUnit(event), NULL);
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_ssb_look_wait) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portBossLookArrival(lookOf(sLookMove)));
    return EVT_RETURN_DONE;
}

/* out: 1 if its second form's model is there (else it stays as it is) */
USER_FUNC(evt_ssb_has_form) {
    const int b = bossOfUnit(selfUnit(event));
    (void)isFirstCall;
    evtSetValue(event, event->args[0], hasModel(b, MD_FORM));
    return EVT_RETURN_DONE;
}

/* its second form on its part 1, poses and part: btlevtcmd_ReplaceParts reads its pointer straight from the
 * script's words (never a variable), so it's handed its own here */
USER_FUNC(evt_ssb_form_parts) {
    const int b = bossOfUnit(selfUnit(event));
    EvtWord args[4] = {BTL_UNIT_SELF, 1, (EvtWord)(bossOk(b) ? sFormPart[b] : NULL), 1};
    EvtWord* const was = event->args;
    s32 r;
    if (!bossOk(b)) {
        return EVT_RETURN_DONE;
    }
    {
        BattleUnitPart* const part = BattleGetUnitPartsPtr(BattleTransID(event, BTL_UNIT_SELF), 1);
        if (part != NULL) {
            part->poseTable = sPoses[b][keepsFirst(b) ? 0 : 1];
        }
    }
    event->args = args;
    r = btlevtcmd_ReplaceParts(event, isFirstCall);
    event->args = was;
    return r;
}

/* out: 1 if what it throws is drawn (its model there) */
USER_FUNC(evt_ssb_has_prop) {
    const int b = bossOfUnit(selfUnit(event));
    (void)isFirstCall;
    evtSetValue(event, event->args[0], hasModel(b, MD_PROP));
    return EVT_RETURN_DONE;
}

/* in/out: a height, raised to its hand's (two thirds of what's drawn) */
USER_FUNC(evt_ssb_lift) {
    BattleUnit* u = selfUnit(event);
    const int b = bossOfUnit(u);
    float lift = 30.0f;
    (void)isFirstCall;
    if (bossOk(b)) {
        const Model* m = drawnModel(b, u->work[UW_DRAWN]);
        lift = (m->bb[4] - m->bb[1]) * m->scale * 0.66f;
        if (lift < 12.0f) {
            lift = 12.0f;
        }
    }
    evtSetValue(event, event->args[0], evtGetValue(event, event->args[0]) + (int)lift);
    return EVT_RETURN_DONE;
}

/* a crowd's one, as it's drawn (part->dispCallback, before): its own pace and its place in its stand; as its HP goes,
 * the ones kCrowdLeave names first hop up and fade out, then are gone. Part work: 0 the animation its place was set
 * in, 1 the frames it has been leaving */
#define LEAVE_FRAMES 24
enum { CW_ANIM = 0, CW_LEAVING = 1 };

static void crowdDisp(BattleUnitPart* part, s32 after) {
    BattleUnit* u = part->owner;
    const int i = part->kindPartParams->partNum - CROWD_PART;
    const int b = bossOfUnit(u);
    const AnimationPose* pose;
    int n, gone, k;
    if (after || portInterpInBetween() || !bossOk(b) || i < 0 || i >= crowdOf(b) || part->poseId < 0) {
        return;
    }
    n = crowdOf(b);
    pose = animPoseGetAnimPosePtr(part->poseId);
    if (part->work[CW_ANIM] != (EvtWord)(pose->animId + 1)) {
        part->work[CW_ANIM] = (EvtWord)(pose->animId + 1);
        part->animSpeed2 = crowdRate(i);
        if (strcmp(animPoseGetCurrentAnim(part->poseId)->name, standOf(&sModel[b][MD_MAIN])) == 0) {
            animPoseSetLocalTime(part->poseId, crowdPhase(i)); /* (its stand: the rest from their start) */
        }
    }
    gone = u->maxHp > 0 && u->currentHp < u->maxHp ? n - (n * u->currentHp + u->maxHp - 1) / u->maxHp : 0;
    for (k = 0; k < gone && kCrowdLeave[k] != i; k++) {
    }
    if (k < gone || part->work[CW_LEAVING] > 0) {
        const int t = (int)++part->work[CW_LEAVING];
        const float f = (float)t / LEAVE_FRAMES;
        part->displayOffset.y = 40.0f * f * (1.0f - f) * 2.0f;
        part->color.a = (u8)(255.0f * (1.0f - f));
        if (t >= LEAVE_FRAMES) {
            part->attributes |= PART_ATTR_HIDDEN | PART_ATTR_NO_SHADOW;
            printf("[ssb] %s: one of the crowd leaves (HP %d/%d)\n", kBoss[b].english, u->currentHp, u->maxHp);
            fflush(stdout);
        }
    }
}

/* in: the form drawn (0 its first, 1 its second, its part just replaced): its size and its thrown thing's */
USER_FUNC(evt_ssb_setup) {
    const int form = evtGetValue(event, event->args[0]);
    BattleUnit* u = selfUnit(event);
    const int b = bossOfUnit(u);
    (void)isFirstCall;
    if (bossOk(b)) {
        const Model* m = drawnModel(b, form);
        u->work[UW_DRAWN] = form && hasModel(b, MD_FORM);
        BtlUnit_SetBaseScale(u, m->scale, m->scale, m->scale);
        if (hasModel(b, MD_PROP)) {
            BattleUnitPart* p = BtlUnit_GetPartsPtr(u, 2);
            const float s = sModel[b][MD_PROP].scale;
            if (p != NULL) {
                BtlUnit_SetPartsBaseScale(p, s, s, s); /* (its own: PART_ATTR_IGNORE_UNIT_SCALE) */
            }
        }
        if (!form) {
            int i;
            for (i = 0; i < crowdOf(b); i++) {
                BattleUnitPart* p = BtlUnit_GetPartsPtr(u, CROWD_PART + i);
                if (p != NULL) {
                    p->dispCallback = crowdDisp;
                }
            }
        }
        printf("[ssb] %s drawn %s at %.2f\n", kBoss[b].english, u->work[UW_DRAWN] ? "in its second form" : "as itself",
               m->scale);
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* --- the moves' scripts --- */

/* the move's pose chain for a role (evt_ssb_play), a step with no frames of its own playing dflt */
#define PLAY(role, dflt) CALL(evt_ssb_play, role, 0, dflt)
#define PLAY_AGAIN(role, dflt) CALL(evt_ssb_play, role, 1, dflt)

/* the hit on LW(3), LW(4) with weapon LW(9): avoided, or the damage with its sound (LW(7)) and its look (LW(6): 0 a
 * hit's burst, 1 a blast, 2 a splash of sparkles) */
static EVT_BEGIN(ssb_hit)
    CALL(evt_ssb_ph, 1, 1)
    CALL(evt_ssb_ph, 2, 5)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(9), 256, LW(5))
    SWITCH(LW(5))
        CASE_EQUAL(1)
            CALL(evt_ssb_sfx, LW(7))
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            SWITCH(LW(6))
                CASE_EQUAL(1)
                    CALL(evt_eff, 0, STRING("bomb"), 5, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
                    CALL(evt_btl_camera_shake_h, 0, 4, 0, 16, 0)
                CASE_EQUAL(2)
                    CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(1.2f), 2, 16, 0, 0, 0, 0, 0)
                    CALL(evt_btl_camera_shake_h, 0, 2, 1, 10, 0)
                CASE_DEFAULT
                    CALL(evt_eff, 0, STRING("hit"), 0, LW(0), LW(1), LW(2), FLOAT(1.0f), 3, 0, 0, 0, 0, 0, 0)
                    CALL(evt_btl_camera_shake_h, 0, 2, 1, 10, 0)
            END_SWITCH
            CALL(evt_ssb_guard, LW(3), LW(9))
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(9), 256, LW(5))
            CALL(evt_ssb_hit_log, LW(3))
        CASE_EQUAL(3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        CASE_EQUAL(6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        CASE_EQUAL(2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
    END_SWITCH
    RETURN
EVT_END()

/* LW(9)'s target, picked as the weapon prefers: LW(3), LW(4) (-1 none) */
static EVT_BEGIN(ssb_target)
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(9))
    CALL(btlevtcmd_ChoiceSamplingEnemy, LW(9), LW(3), LW(4))
    RETURN
EVT_END()

/* everyone LW(9) reaches: the first in LW(3), LW(4) (-1 none) */
static EVT_BEGIN(ssb_target_all)
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(9))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    RETURN
EVT_END()

/* the move's camera, as TTYD's bosses: LW(12) 0 on it and its target LW(3) (unit_boss_koopa.c's bite: the
 * two-unit chase at zoom 200, the speed 2), 1 the whole stage (Hooktail's and Bowser's stomps and breaths: big ones
 * stay in the frame), 2 the stage from further back (evt_ssb_cam: what leaps above the stage's frame) */
static EVT_BEGIN(ssb_cam)
    IF_INT_EQUAL(LW(12), 0)
        CALL(evt_ssb_tall, LW(0))
        IF_INT_EQUAL(LW(0), 1)
            CALL(evt_ssb_cam, 3, LW(3))
        ELSE
            CALL(evt_btl_camera_set_mode, 0, 8)
            CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
            CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
            CALL(evt_btl_camera_set_zoom, 0, 200)
        END_IF
    ELSE
        CALL(evt_ssb_cam, LW(12), LW(3))
    END_IF
    RETURN
EVT_END()

/* the camera on it and LW(3) (a jump onto it: the stage's, from further back); the attack declared on LW(3), LW(4)
 * and the guard's wait. LW(12) the strike's kind after (evt_ssb_kind) */
static EVT_BEGIN(ssb_declare)
    CALL(evt_ssb_kind, LW(9), LW(12))
    IF_INT_EQUAL(LW(12), BOSS_STRIKE_STOMP)
        SET_VALUE(LW(12), 2)
    ELSE
        SET_VALUE(LW(12), 0)
    END_IF
    CALL_CHILD(ssb_cam)
    CALL(evt_ssb_kind, LW(9), LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(9))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_PayWeaponCost, BTL_UNIT_SELF, LW(9))
    RETURN
EVT_END()

/* everyone: the camera on the whole stage (LW(12) 2: from further back, for a move that leaps above it), the
 * attack declared on all */
static EVT_BEGIN(ssb_declare_all)
    IF_INT_NOT_EQUAL(LW(12), 2)
        SET_VALUE(LW(12), 1)
    END_IF
    CALL_CHILD(ssb_cam)
    CALL(btlevtcmd_WeaponAftereffect, LW(9))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_PayWeaponCost, BTL_UNIT_SELF, LW(9))
    RETURN
EVT_END()

/* each of everyone the weapon LW(9) reaches, one hit (LW(6), LW(7) as ssb_hit's) */
static EVT_BEGIN(ssb_hit_all)
    CALL_CHILD(ssb_target_all)
    CALL(evt_ssb_all, 1)
    LABEL(0)
    IF_INT_NOT_EQUAL(LW(3), -1)
        CALL_CHILD(ssb_hit)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        GOTO(0)
    END_IF
    CALL(evt_ssb_all, 0)
    RETURN
EVT_END()

/* runs up to LW(3) in its run's pose (70 in front of it) */
static EVT_BEGIN(ssb_run_up)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 70)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    PLAY(R_RUN, 0)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    RETURN
EVT_END()

/* runs up to face LW(3) from where it lunges (evt_ssb_standoff: its front a step short of it) */
static EVT_BEGIN(ssb_run_stand)
    CALL(evt_ssb_standoff, LW(3), LW(0))
    CALL(btlevtcmd_GetPos, LW(3), EVT_NULLPTR, EVT_NULLPTR, LW(2))
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    PLAY(R_RUN, 0)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    RETURN
EVT_END()

/* back home, walking, then its idle */
static EVT_BEGIN(ssb_home)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_WALK)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 0)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

/* back to its idle where it stands */
static EVT_BEGIN(ssb_idle)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

/* a line of its own (LW(10) its tag), the camera on it */
static EVT_BEGIN(ssb_say)
    CALL(evt_btl_camera_set_mode, 0, 8)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_zoom, 0, 220)
    WAIT_FRAMES(20)
    CALL(btlevtcmd_StatusWindowOnOff, 0)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_TALK)
    CALL(evt_msg_print, 2, LW(10), 0, BTL_UNIT_SELF)
    CALL(btlevtcmd_StatusWindowOnOff, 1)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    CALL(evt_btl_camera_set_mode, 0, 0)
    RETURN
EVT_END()

/* the camera on itself */
static EVT_BEGIN(ssb_self_cam)
    CALL(evt_btl_camera_set_mode, 0, 8)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_zoom, 0, 210)
    RETURN
EVT_END()

/* what it throws, from its hand to LW(3), LW(4): its model (part 2) on an arc, LW(5) 1 straighter and faster; without
 * the model, a sparkle at its hand and one where it lands. LW(0..2) used. */
static EVT_BEGIN(ssb_throw)
    CALL(evt_ssb_has_prop, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(evt_ssb_lift, LW(1))
        CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(1.0f), 2, 16, 0, 0, 0, 0, 0)
        CALL(evt_ssb_look, LW(3), 1)
        CALL(evt_ssb_ph, 1, 7)
        /* (its ball of magic flies 24 frames, boss_looks_aurora.c: the sparkle and the hit as it gets into its
           target's box, 24 to 30 frames on by where it is sent from) */
        CALL(evt_ssb_magic_wait, LW(3))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(1.2f), 2, 16, 0, 0, 0, 0, 0)
        RETURN
    END_IF
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(0), 12)
    CALL(evt_ssb_lift, LW(1))
    CALL(btlevtcmd_SetPartsPos, BTL_UNIT_SELF, 2, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 2)
    CALL(btlevtcmd_OffPartsAttribute, BTL_UNIT_SELF, 2, PART_ATTR_HIDDEN)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    IF_INT_EQUAL(LW(5), 1)
        CALL(btlevtcmd_JumpPartsSetting, BTL_UNIT_SELF, 2, 0, FLOAT(10.0f), FLOAT(0.08f))
    ELSE
        CALL(btlevtcmd_JumpPartsSetting, BTL_UNIT_SELF, 2, 0, FLOAT(6.0f), FLOAT(0.3f))
    END_IF
    CALL(evt_ssb_ph, 1, 8)
    CALL(btlevtcmd_JumpPartsPosition, BTL_UNIT_SELF, 2, LW(0), LW(1), LW(2), 0, -1)
    CALL(btlevtcmd_OnPartsAttribute, BTL_UNIT_SELF, 2, PART_ATTR_HIDDEN)
    RETURN
EVT_END()

/* a melee move (its poses: evt_ssb_poses): LW(9) the weapon, LW(10) its wind-up sound, LW(6), LW(7) the hit's. The
 * hit on its strike's key frame (the strike's last step's end) */
#define TELL_BEAT 16 /* (frames of the wind-up held where it strikes from: a readable tell) */

static EVT_BEGIN(ssb_melee)
    CALL_CHILD(ssb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(ssb_declare)
    CALL(evt_ssb_ph, 0, 11)
    CALL(evt_ssb_sfx, LW(10))
    PLAY(R_WIND, 22)
    IF_INT_EQUAL(LW(12), BOSS_STRIKE_STOMP)
        /* (a jump onto it: from on top of it, its animation's leap comes down on it) */
        CALL_CHILD(ssb_run_up)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(12.0f))
        CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    ELSE
        CALL_CHILD(ssb_run_stand)
    END_IF
    /* (the tell: its wind-up again where it strikes from, the camera settled, a beat before the strike, as TTYD's
       bosses stop and wind up in front of their target: unit_boss_koopa.c's bite) */
    PLAY(R_WIND, TELL_BEAT)
    CALL(evt_ssb_strike, R_STRIKE, 0, 6, LW(12))
    CALL(evt_ssb_ph, 1, 1)
    CALL_CHILD(ssb_hit)
    PLAY(R_RECOVER, 24)
    CALL_CHILD(ssb_home)
    RETURN
EVT_END()

/* LW(8) hits of the melee weapon LW(9) on one, after a run up to it (Head Bonk, Shell Barrage), its strike played
 * again for each; LW(7) the hit's sound */
static EVT_BEGIN(ssb_multi)
    CALL_CHILD(ssb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(ssb_declare)
    CALL(evt_ssb_ph, 0, 8)
    CALL_CHILD(ssb_run_stand)
    PLAY(R_WIND, TELL_BEAT) /* (the tell: ssb_melee's) */
    LABEL(0)
    CALL(evt_ssb_strike, R_STRIKE, 1, 8, BOSS_STRIKE_LUNGE)
    CALL(evt_ssb_ph, 1, 1)
    SET_VALUE(LW(6), 0)
    CALL_CHILD(ssb_hit)
    SUBTRACT(LW(8), 1)
    CALL(btlevtcmd_GetHp, LW(3), LW(0))
    IF_INT_GREATER(LW(8), 0)
        IF_INT_GREATER(LW(0), 0)
            WAIT_FRAMES(4)
            GOTO(0)
        END_IF
    END_IF
    PLAY(R_RECOVER, 20)
    CALL_CHILD(ssb_home)
    RETURN
EVT_END()

/* a thrown move: LW(9) the weapon, LW(10) the throw's sound, LW(5) the throw's way (ssb_throw), LW(6), LW(7) the
 * hit's; LW(8) how many throws (each at anyone, each its own guard, its throw's pose again); let go on the throw's
 * key frame. LW(11) used */
static EVT_BEGIN(ssb_toss)
    CALL_CHILD(ssb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(ssb_declare)
    IF_INT_GREATER(LW(8), 1)
        /* (throws at anyone: the whole stage) */
        CALL(evt_ssb_cam, 1, LW(3))
    END_IF
    CALL(evt_ssb_ph, 0, 12)
    PLAY(R_WIND, 24)
    SET_VALUE(LW(11), 0)
    LABEL(0)
    CALL(evt_ssb_play, R_STRIKE, LW(11), 0)
    SET_VALUE(LW(11), 1)
    CALL(evt_ssb_sfx, LW(10))
    CALL(evt_ssb_ph, 1, 1)
    CALL(evt_ssb_fx_strike, BOSS_STRIKE_THROW)
    CALL_CHILD(ssb_throw)
    CALL_CHILD(ssb_hit)
    SUBTRACT(LW(8), 1)
    IF_INT_GREATER(LW(8), 0)
        WAIT_FRAMES(10)
        CALL_CHILD(ssb_target)
        IF_INT_NOT_EQUAL(LW(3), -1)
            GOTO(0)
        END_IF
    END_IF
    WAIT_FRAMES(10)
    PLAY(R_RECOVER, 20)
    CALL_CHILD(ssb_idle)
    RETURN
EVT_END()

/* a move on everyone: LW(9) the weapon, LW(10) its sound (on the strike's key frame, its look from there), LW(6),
 * LW(7) the hits', LW(11) 1 for a big shake */
static EVT_BEGIN(ssb_area)
    CALL_CHILD(ssb_target_all)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    SET_VALUE(LW(12), 1)
    CALL_CHILD(ssb_declare_all)
    CALL(evt_ssb_ph, 0, 14)
    PLAY(R_WIND, 28)
    /* (what flies: the strike played, then the hit as its look reaches them; else the strike itself, the hit on the
       frame its body reaches the front one or lands, its chain's end at the latest: boss_tells.h) */
    CALL(evt_ssb_look_wait, LW(0))
    IF_INT_GREATER(LW(0), 4)
        PLAY(R_STRIKE, 0)
        CALL(evt_ssb_fx_strike, BOSS_STRIKE_AREA)
    ELSE
        CALL(evt_ssb_strike, R_STRIKE, 0, 0, BOSS_STRIKE_AREA)
    END_IF
    CALL(evt_ssb_sfx, LW(10))
    CALL(evt_ssb_look, -1, 0)
    CALL(evt_ssb_ph, 1, 6)
    CALL(evt_ssb_look_wait, LW(0))
    IF_INT_GREATER(LW(0), 4)
        WAIT_FRAMES(LW(0))
    END_IF
    /* (the stage shaken as it lands on them: what falls, at its arrival) */
    IF_INT_EQUAL(LW(11), 1)
        CALL(evt_btl_camera_shake_h, 0, 8, 0, 30, 0)
        CALL(evt_ssb_fx_seen)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.5f), 0, 0, 0, 0, 0, 0, 0)
    END_IF
    CALL(evt_ssb_look_land)
    CALL_CHILD(ssb_hit_all)
    WAIT_FRAMES(24)
    PLAY(R_RECOVER, 12)
    CALL_CHILD(ssb_idle)
    RETURN
EVT_END()

/* up and down on the stage: everyone on the ground. LW(9) the weapon, LW(10) the jump's sound, LW(7) the hits'; LW(8)
 * 1 the unit jumps between its wind-up and its strike, 0 its animation does (the strike's key frame its landing) */
static EVT_BEGIN(ssb_quake_jump)
    CALL_CHILD(ssb_target_all)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    /* (a leap, its own or its animation's: the stage from further back, so it stays in the frame) */
    SET_VALUE(LW(12), 2)
    CALL_CHILD(ssb_declare_all)
    CALL(evt_ssb_ph, 0, 8)
    PLAY(R_WIND, 16)
    CALL(evt_ssb_sfx, LW(10))
    IF_INT_EQUAL(LW(8), 1)
        /* (the unit jumps: the hit on its landing, its strike's pose from there) */
        CALL(evt_ssb_fx_strike, BOSS_STRIKE_LAND)
        CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 30, FLOAT(0.0f), FLOAT(0.7f))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 50, -1)
        CALL(evt_ssb_pose_first, R_STRIKE)
    ELSE
        /* (its animation jumps: the hit on the frame it lands, read from its joints) */
        CALL(evt_ssb_strike, R_STRIKE, 0, 0, BOSS_STRIKE_LAND)
    END_IF
    CALL(evt_ssb_ph, 1, 1)
    CALL(evt_ssb_look, -1, 0)
    CALL(evt_ssb_sfx, STRING("SFX_ENM_WAN_LANDING1"))
    CALL(evt_btl_camera_shake_h, 0, 8, 0, 30, 0)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.5f), 0, 0, 0, 0, 0, 0, 0)
    SET_VALUE(LW(6), 0)
    CALL_CHILD(ssb_hit_all)
    IF_INT_EQUAL(LW(8), 1)
        PLAY(R_STRIKE, 0)
    END_IF
    WAIT_FRAMES(20)
    PLAY(R_RECOVER, 20)
    CALL_CHILD(ssb_idle)
    RETURN
EVT_END()

/* a turn spent on itself: its wind-up's pose, LW(10) its sound; a sparkle over it */
static EVT_BEGIN(ssb_buff)
    CALL_CHILD(ssb_self_cam)
    CALL(evt_ssb_ph, 0, 15)
    CALL(evt_ssb_sfx, LW(10))
    PLAY(R_WIND, 30)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_ssb_lift, LW(1))
    CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(1.4f), 2, 30, 0, 0, 0, 0, 0)
    CALL(evt_ssb_ph, 1, 8)
    CALL(evt_ssb_ph, 2, 40)
    WAIT_FRAMES(30)
    RETURN
EVT_END()

/* its second form (the crowned stack, the head alone, giant Bowser): its line (LW(10)), its wind-up the change's
 * pose; a puff, the second model in its place */
static EVT_BEGIN(ssb_form)
    CALL_CHILD(ssb_self_cam)
    CALL_CHILD(ssb_say)
    CALL_CHILD(ssb_self_cam)
    CALL(evt_ssb_ph, 0, 15)
    CALL(evt_ssb_sfx, STRING("SFX_ENM_CHARGE1"))
    PLAY(R_WIND, 30)
    CALL(evt_ssb_has_form, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 0, LW(0), LW(1), LW(2), FLOAT(1.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(evt_ssb_ph, 1, 6)
        CALL(evt_ssb_ph, 2, 45)
        CALL(evt_ssb_sfx, STRING("SFX_BTL_STAGE_SMOKE1"))
        CALL(evt_ssb_form_parts)
        CALL(evt_ssb_setup, 1)
        CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
        WAIT_FRAMES(50)
    END_IF
    CALL_CHILD(ssb_idle)
    RETURN
EVT_END()

/* sets LW(6), LW(7): the hit's look and sound */
#define HIT(fx, sound)                                                                                                 \
    SET_VALUE(LW(6), fx)                                                                                               \
    SET_VALUE(LW(7), PTR(sound))
/* the move's poses (the top's chains, "" none): its wind-up, its run (a melee move's), its strike, its recovery */
#define POSES(wind, run, strike, rec) CALL(evt_ssb_poses, PTR(wind), PTR(run), PTR(strike), PTR(rec))
#define MOVE_MELEE(n, weapon, wind, run, strike, rec, sound, fx, hitSound)                                             \
    static EVT_BEGIN(n)                                                                                                \
        POSES(wind, run, strike, rec)                                                                                  \
        SET_VALUE(LW(9), PTR(&weapon))                                                                                 \
        SET_VALUE(LW(10), PTR(sound))                                                                                  \
        HIT(fx, hitSound)                                                                                              \
        CALL_CHILD(ssb_melee)                                                                                          \
        RETURN                                                                                                         \
    EVT_END()
#define MOVE_MULTI(n, weapon, run, strike, rec, hits, hitSound)                                                        \
    static EVT_BEGIN(n)                                                                                                \
        POSES("", run, strike, rec)                                                                                    \
        SET_VALUE(LW(9), PTR(&weapon))                                                                                 \
        SET_VALUE(LW(8), hits)                                                                                         \
        HIT(0, hitSound)                                                                                               \
        CALL_CHILD(ssb_multi)                                                                                          \
        RETURN                                                                                                         \
    EVT_END()
#define MOVE_TOSS(n, weapon, wind, throw, rec, sound, way, count, fx, hitSound)                                        \
    static EVT_BEGIN(n)                                                                                                \
        POSES(wind, "", throw, rec)                                                                                    \
        SET_VALUE(LW(9), PTR(&weapon))                                                                                 \
        SET_VALUE(LW(10), PTR(sound))                                                                                  \
        SET_VALUE(LW(5), way)                                                                                          \
        SET_VALUE(LW(8), count)                                                                                        \
        HIT(fx, hitSound)                                                                                              \
        CALL_CHILD(ssb_toss)                                                                                           \
        RETURN                                                                                                         \
    EVT_END()
#define MOVE_AREA(n, weapon, wind, strike, rec, sound, shake, fx, hitSound)                                            \
    static EVT_BEGIN(n)                                                                                                \
        POSES(wind, "", strike, rec)                                                                                   \
        SET_VALUE(LW(9), PTR(&weapon))                                                                                 \
        SET_VALUE(LW(10), PTR(sound))                                                                                  \
        SET_VALUE(LW(11), shake)                                                                                       \
        HIT(fx, hitSound)                                                                                              \
        CALL_CHILD(ssb_area)                                                                                           \
        RETURN                                                                                                         \
    EVT_END()
/* (jumps: 1 the unit jumps between its wind-up and its strike, 0 its strike's animation jumps, landing on its key
   frame) */
#define MOVE_QUAKE(n, weapon, up, down, rec, jumps, sound, hitSound)                                                   \
    static EVT_BEGIN(n)                                                                                                \
        POSES(up, "", down, rec)                                                                                       \
        SET_VALUE(LW(9), PTR(&weapon))                                                                                 \
        SET_VALUE(LW(8), jumps)                                                                                        \
        SET_VALUE(LW(10), PTR(sound))                                                                                  \
        SET_VALUE(LW(7), PTR(hitSound))                                                                                \
        CALL_CHILD(ssb_quake_jump)                                                                                     \
        RETURN                                                                                                         \
    EVT_END()
/* a turn on itself: its pose, its sound, then status for turns at strength (a status of 0: none) */
#define MOVE_BUFF(n, pose, sound, status, turns, strength)                                                             \
    static EVT_BEGIN(n)                                                                                                \
        POSES(pose, "", "", "")                                                                                        \
        SET_VALUE(LW(10), PTR(sound))                                                                                  \
        CALL_CHILD(ssb_buff)                                                                                           \
        CALL(btlevtcmd_OnOffStatus, BTL_UNIT_SELF, status, turns, strength, 1)                                         \
        WAIT_FRAMES(24)                                                                                                \
        CALL_CHILD(ssb_idle)                                                                                           \
        RETURN                                                                                                         \
    EVT_END()
/* its second form, its line LW(10) set by the turn */
#define MOVE_FORM(n, pose)                                                                                             \
    static EVT_BEGIN(n)                                                                                                \
        POSES(pose, "", "", "")                                                                                        \
        CALL_CHILD(ssb_form)                                                                                           \
        RETURN                                                                                                         \
    EVT_END()

/* (each a name in the game's own sound list, pmario_sound.c: a name not in it plays nothing. S_HIT, S_CHARGE, S_BOMB
   and S_JUMP were names TTYD hasn't got, so every hit, wind-up, jump and spell of these fights was silent: the
   playtest's "audio bugs") */
#define S_HIT "SFX_KUPPA_BRED_TACKLE_HIT1"
#define S_CHARGE "SFX_ENM_CHARGE1"
#define S_BOMB "SFX_ENM_MAHO_ATTACK2"
#define S_JUMP "SFX_ENM_KURI_JUMP1"
/* each boss's own, where TTYD has one of its kind (Goombas, Pokeys, Bloopers, Piranha Plants, Magikoopas, Bowser) */
#define S_KURI_LAND "SFX_ENM_KURI_LANDING1"
#define S_SAMBO "SFX_ENM_SAMBO_ATTACK1"
#define S_GESSO "SFX_BOSS_GESSO_ATTACK1"
#define S_GESSO_INK "SFX_BOSS_GESSO_SUMI1"
#define S_PAKKUN "SFX_ENM_PAKKUN_ATTACK1"
#define S_PAKKUN_SPIT "SFX_ENM_PAKKUN_POISON1"
#define S_MAHO_CHARGE "SFX_ENM_MAHO_CHARGE1"
#define S_MAHO_MAGIC "SFX_ENM_MAHO_MAGIC1"
#define S_KOOPA_JUMP "SFX_BOSS_KOOPA_JUMP1"
#define S_KOOPA_ROAR "SFX_VOICE_KOOPA_ANGRY2_1" /* (SFX_BOSS_KOOPA_ROAR1 is in the list with no sound: silent) */
#define S_KOOPA_FIRE "SFX_BOSS_KOOPA_FIRE_BREATH1"
#define S_KOOPA_BITE "SFX_BOSS_KOOPA_BITE1"
#define S_ICE "SFX_BTL_DAMAGE_ICE1"
#define S_FIRE "SFX_BTL_DAMAGE_FIRE1"
#define S_BREATH "SFX_BTL_CLAUD_BREATH3"
#define S_FLAME "SFX_BTL_STAGE_FIRE1"

/* ---- Megasparkle Goomba (its stack: 16K_*_1, _2; crowned: 16K_*_3, _4, W_, U_1, A_5*) ---- */

MOVE_MELEE(goomba_stomp, sSparkleStomp, "T_1@20", "T_1", "A_4B@52", "A_4B@30", S_JUMP, 2, S_KURI_LAND)
MOVE_TOSS(goomba_rain, sGoombaRain, "T_1@20", "H_1@40", "", S_HIT, 0, 3, 2, S_HIT)
MOVE_QUAKE(goomba_slam, sStackSlam, "T_1@16", "A_4A@138", "A_4A@30", 0, S_JUMP, S_KURI_LAND)
MOVE_FORM(goomba_crown, "F_1@50")
MOVE_MELEE(goomba_charge, sRoyalCharge, "T_1@20", "W_2|W_1|S_2", "H_3@20|A_4B@20", "", S_CHARGE, 2, S_HIT)
MOVE_AREA(goomba_burst, sSparkleBurst, "T_1@12", "A_5B|A_5A|A_4A@40", "", S_CHARGE, 0, 2, S_HIT)
MOVE_QUAKE(goomba_crush, sCrownCrush, "T_2@12|T_1@12", "H_3@8|A_4A@30", "", 1, S_JUMP, S_HIT)

/* ---- Tower Power Pokey (DSB_*; its head alone: DSBH_*) ---- */

MOVE_MELEE(pokey_spike, sSpikeSlam, "A2_1@10", "W_1|R_1", "A3_1@104", "A3_2@70", S_CHARGE, 0, S_SAMBO)
MOVE_TOSS(pokey_toss, sSegmentToss, "A2_1@10", "A2_2@56", "A2_3@10", S_SAMBO, 0, 1, 0, S_HIT)
MOVE_AREA(pokey_quake, sPokeyQuake, "A2_1@10", "A2_2@32", "A2_3@10", "SFX_ENM_WAN_LANDING1", 1, 0, S_HIT)
MOVE_FORM(pokey_break, "D_1@30")
MOVE_MULTI(pokey_bonk, sHeadBonk, "S_1", "A1_2@10", "", 2, S_SAMBO)
MOVE_AREA(pokey_shower, sSpikeShower, "A2_1@40", "A2_3@36", "", S_CHARGE, 0, 0, S_HIT)

/* ---- Gooper Blooper (BGS_*) ---- */

MOVE_MELEE(blooper_slap, sTentacleSlap, "X_1@20", "S_1", "A_1A@86", "A_1C@90", S_GESSO, 0, S_HIT)
MOVE_TOSS(blooper_ink, sInkBlast, "A_8A@90>A_8B@20", "A_8C@4", "A_8C@100", S_GESSO_INK, 1, 1, 0, S_HIT)
MOVE_AREA(blooper_body, sBodySlam, "A_3A@40", "A_3A@45", "A_3C@120", S_JUMP, 1, 0, "SFX_ENM_WAN_LANDING1")
MOVE_AREA(blooper_poison, sPoisonInk, "A_8A@90>A_8B@20", "A_8C@4", "A_8C@100", S_GESSO_INK, 0, 2, S_HIT)
MOVE_TOSS(blooper_frenzy, sFrenzy, "A_4A@60", "A_4B_a@4", "", S_GESSO, 1, 3, 0, S_HIT)

/* ---- Petey Piranha (BPK_*) ---- */

MOVE_MELEE(petey_chomp, sPeteyChomp, "X_1@28", "R_1|W_1", "A_3@14", "A_3@20", S_PAKKUN, 0, S_HIT)
MOVE_TOSS(petey_spit, sGoopSpit, "X_1@28", "A_3@8", "A_3@24", S_PAKKUN_SPIT, 0, 1, 0, S_HIT)
MOVE_QUAKE(petey_flop, sBellyFlop, "A_1a@20", "A_1b@12>A_1c@18", "A_1c@40", 0, S_JUMP, S_HIT)
MOVE_BUFF(petey_rage, "A_1d@40", S_CHARGE, STATUS_ATTACK_UP, 3, 2)
MOVE_AREA(petey_leaf, sLeafStorm, "A_4a@50", "A_4b@4", "", S_BREATH, 0, 0, S_HIT)

/* ---- Mizzter Blizzard (SLM_*) ---- */

MOVE_TOSS(blizzard_snowball, sSnowball, "A_1@60", "A_1@4", "A_1@30", S_HIT, 0, 1, 0, S_ICE)
MOVE_MELEE(blizzard_slam, sSnowSlam, "E_1@20", "S_1", "X_1@30", "", S_CHARGE, 0, S_HIT)
MOVE_AREA(blizzard_blizz, sBlizzard, "E_1@30", "E_2@4", "", S_BREATH, 0, 0, S_ICE)

/* Fresh Snow: he packs himself up again, 15 HP back (once, below half) */
static EVT_BEGIN(blizzard_heal)
    POSES("X_1@30", "", "", "")
    CALL_CHILD(ssb_self_cam)
    CALL(evt_ssb_ph, 0, 15)
    CALL(evt_ssb_sfx, STRING(S_CHARGE))
    PLAY(R_WIND, 30)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_ssb_lift, LW(1))
    CALL(evt_eff, STRING(""), STRING("recovery"), 4, LW(0), LW(1), LW(2), 15, 0, 0, 0, 0, 0, 0, 0)
    CALL(evt_ssb_ph, 1, 8)
    CALL(evt_ssb_ph, 2, 30)
    CALL(btlevtcmd_RecoverHp, BTL_UNIT_SELF, 1, 15)
    WAIT_FRAMES(40)
    CALL_CHILD(ssb_idle)
    RETURN
EVT_END()

/* the cold gathered (no hit yet: the Avalanche is his next turn) */
static EVT_BEGIN(blizzard_gather)
    POSES("E_1@40", "", "", "")
    SET_VALUE(LW(10), PTR(S_BREATH))
    CALL_CHILD(ssb_buff)
    CALL(evt_btl_camera_shake_h, 0, 3, 0, 40, 0)
    WAIT_FRAMES(40)
    CALL_CHILD(ssb_idle)
    RETURN
EVT_END()

MOVE_AREA(blizzard_avalanche, sAvalanche, "A_1@60", "A_1@4", "A_1@30", S_JUMP, 1, 0, S_ICE)

/* ---- Kamek (KMK_*) ---- */

MOVE_TOSS(kamek_blast, sMagicBlast, "A_1B@26>A_1C@10", "A_1D@24", "A_1E@10>A_1F@40", S_MAHO_MAGIC, 1, 1, 2, S_BOMB)
MOVE_TOSS(kamek_triple, sTripleSpell, "A_1B@26", "A_2A@8", "A_2C@12", S_MAHO_MAGIC, 1, 3, 2, S_BOMB)
MOVE_TOSS(kamek_shrink, sShrinkSpell, "A_1B@26>A_1C@20", "A_2B@10", "A_2C@12", S_MAHO_MAGIC, 1, 1, 2, S_BOMB)
MOVE_MELEE(kamek_dash, sBroomDash, "A_3A@20", "R_2|R_1", "A_3B@14", "A_3C@12", S_CHARGE, 0, S_HIT)
MOVE_BUFF(kamek_mirror, "A_5C@36", S_MAHO_CHARGE, STATUS_DODGY, 2, 0)
MOVE_AREA(kamek_storm, sSpellstorm, "A_1B@26>A_1C@20", "A_1D@24", "A_1E@10>A_1F@40", S_MAHO_MAGIC, 0, 2, S_BOMB)

/* ---- Bowser Jr. (KPJ_*, in his Junior Clown Car) ---- */

MOVE_MELEE(jr_spin, sShellSpin, "X_1@30", "R_1|W_1", "A_3F@54", "A_3F@30", S_CHARGE, 0, S_HIT)
MOVE_MELEE(jr_stomp, sJrStomp, "X_1@20", "R_1|W_1", "P_1A@38", "P_1C@50", S_JUMP, 0, S_HIT)
MOVE_TOSS(jr_fire, sJrFire, "A_14A@72", "A_14C@14", "A_14C@30", S_FLAME, 1, 1, 1, S_FIRE)
MOVE_BUFF(jr_guard, "A_9A@20|A_8A@20", S_CHARGE, STATUS_DEFENSE_UP, 2, 2)
MOVE_MULTI(jr_barrage, sShellBarrage, "R_1|W_1", "A_4@24", "A_5@30", 3, S_HIT)
MOVE_QUAKE(jr_pound, sJrPound, "A_6A@96", "A_6C@78", "", 0, S_JUMP, S_HIT)

/* ---- Bowser (KPA_*; giant: DKP_*) ---- */

MOVE_MELEE(bowser_claw, sClaw, "A_4A@20", "R_1|W_1", "A_4B@14>A_4D@12", "A_4D@14", S_KOOPA_BITE, 0, S_HIT)
MOVE_AREA(bowser_breath, sFireBreath, "A_1A@78", "A_1B@0", "A_1C@40", S_KOOPA_FIRE, 0, 1, S_FIRE)
MOVE_QUAKE(bowser_shell, sShellSlam, "", "A_3A@68", "A_3C@74", 0, S_KOOPA_JUMP, S_HIT)
MOVE_AREA(bowser_roar, sRoar, "X_1@60", "A_1B@0", "A_1C@40", S_KOOPA_ROAR, 1, 0, S_HIT)
MOVE_FORM(bowser_giant, "X_1@60")
MOVE_QUAKE(bowser_gstomp, sGiantStomp, "A_5A@40", "A_5C@30>A_5D@20>A_5E@10", "A_5F@20>A_5G@20", 0, S_KOOPA_JUMP, S_HIT)
MOVE_TOSS(bowser_fireball, sMegaFireball, "A_1A@38>A_1B@20", "A_1C@6", "A_1E@30", S_KOOPA_FIRE, 1, 1, 1, S_FIRE)
MOVE_AREA(bowser_inferno, sInferno, "A_1A@38>A_1B@20", "A_1C@6>A_1D@0", "A_1E@30", S_KOOPA_FIRE, 1, 1, S_FIRE)

/* --- the turn --- */

/* in: the boss; out: its half-HP line's tag */
USER_FUNC(evt_ssb_line_tag) {
    static const char* const kLine[B_COUNT] = {"pc_ssb_ph0", "pc_ssb_ph1", "pc_ssb_ph2", "pc_ssb_ph3",
                                               "pc_ssb_ph4", "pc_ssb_ph5", "pc_ssb_ph6", "pc_ssb_ph7"};
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    (void)isFirstCall;
    evtSetValue(event, args[1], (EvtWord)kLine[bossOk(b) ? b : 0]);
    return EVT_RETURN_DONE;
}

/* LW(14): the boss (no move's script writes it) */
static EVT_BEGIN(ssb_attack)
    CALL(evt_ssb_pick, LW(14), LW(13), LW(12))
    IF_INT_EQUAL(LW(12), 1)
        CALL(evt_ssb_line_tag, LW(14), LW(10))
        /* (a form change says its line itself) */
        IF_INT_NOT_EQUAL(LW(13), M_CROWN)
            IF_INT_NOT_EQUAL(LW(13), M_BREAK)
                IF_INT_NOT_EQUAL(LW(13), M_GIANT)
                    CALL_CHILD(ssb_say)
                END_IF
            END_IF
        END_IF
    END_IF
    SWITCH(LW(13))
        CASE_EQUAL(M_STOMP)
            CALL_CHILD(goomba_stomp)
        CASE_EQUAL(M_RAIN)
            CALL_CHILD(goomba_rain)
        CASE_EQUAL(M_SLAM)
            CALL_CHILD(goomba_slam)
        CASE_EQUAL(M_CROWN)
            CALL_CHILD(goomba_crown)
        CASE_EQUAL(M_RCHARGE)
            CALL_CHILD(goomba_charge)
        CASE_EQUAL(M_BURST)
            CALL_CHILD(goomba_burst)
        CASE_EQUAL(M_CRUSH)
            CALL_CHILD(goomba_crush)
        CASE_EQUAL(M_SPIKE)
            CALL_CHILD(pokey_spike)
        CASE_EQUAL(M_TOSS)
            CALL_CHILD(pokey_toss)
        CASE_EQUAL(M_PQUAKE)
            CALL_CHILD(pokey_quake)
        CASE_EQUAL(M_BREAK)
            CALL_CHILD(pokey_break)
        CASE_EQUAL(M_BONK)
            CALL_CHILD(pokey_bonk)
        CASE_EQUAL(M_SHOWER)
            CALL_CHILD(pokey_shower)
        CASE_EQUAL(M_SLAP)
            CALL_CHILD(blooper_slap)
        CASE_EQUAL(M_INK)
            CALL_CHILD(blooper_ink)
        CASE_EQUAL(M_BODY)
            CALL_CHILD(blooper_body)
        CASE_EQUAL(M_POISON)
            CALL_CHILD(blooper_poison)
        CASE_EQUAL(M_FRENZY)
            CALL_CHILD(blooper_frenzy)
        CASE_EQUAL(M_CHOMP)
            CALL_CHILD(petey_chomp)
        CASE_EQUAL(M_SPIT)
            CALL_CHILD(petey_spit)
        CASE_EQUAL(M_FLOP)
            CALL_CHILD(petey_flop)
        CASE_EQUAL(M_RAGE)
            CALL_CHILD(petey_rage)
        CASE_EQUAL(M_LEAF)
            CALL_CHILD(petey_leaf)
        CASE_EQUAL(M_SNOWBALL)
            CALL_CHILD(blizzard_snowball)
        CASE_EQUAL(M_SSLAM)
            CALL_CHILD(blizzard_slam)
        CASE_EQUAL(M_BLIZZ)
            CALL_CHILD(blizzard_blizz)
        CASE_EQUAL(M_HEAL)
            CALL_CHILD(blizzard_heal)
        CASE_EQUAL(M_GATHER)
            CALL_CHILD(blizzard_gather)
        CASE_EQUAL(M_AVALANCHE)
            CALL_CHILD(blizzard_avalanche)
        CASE_EQUAL(M_BLAST)
            CALL_CHILD(kamek_blast)
        CASE_EQUAL(M_TRIPLE)
            CALL_CHILD(kamek_triple)
        CASE_EQUAL(M_SHRINK)
            CALL_CHILD(kamek_shrink)
        CASE_EQUAL(M_DASH)
            CALL_CHILD(kamek_dash)
        CASE_EQUAL(M_MIRROR)
            CALL_CHILD(kamek_mirror)
        CASE_EQUAL(M_STORM)
            CALL_CHILD(kamek_storm)
        CASE_EQUAL(M_SPIN)
            CALL_CHILD(jr_spin)
        CASE_EQUAL(M_JSTOMP)
            CALL_CHILD(jr_stomp)
        CASE_EQUAL(M_JFIRE)
            CALL_CHILD(jr_fire)
        CASE_EQUAL(M_GUARD)
            CALL_CHILD(jr_guard)
        CASE_EQUAL(M_BARRAGE)
            CALL_CHILD(jr_barrage)
        CASE_EQUAL(M_JPOUND)
            CALL_CHILD(jr_pound)
        CASE_EQUAL(M_CLAW)
            CALL_CHILD(bowser_claw)
        CASE_EQUAL(M_BREATH)
            CALL_CHILD(bowser_breath)
        CASE_EQUAL(M_SHELL)
            CALL_CHILD(bowser_shell)
        CASE_EQUAL(M_ROAR)
            CALL_CHILD(bowser_roar)
        CASE_EQUAL(M_GIANT)
            CALL_CHILD(bowser_giant)
        CASE_EQUAL(M_GSTOMP)
            CALL_CHILD(bowser_gstomp)
        CASE_EQUAL(M_FIREBALL)
            CALL_CHILD(bowser_fireball)
        CASE_EQUAL(M_INFERNO)
            CALL_CHILD(bowser_inferno)
    END_SWITCH
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

#define ATTACK(n, b)                                                                                                   \
    static EVT_BEGIN(n)                                                                                                \
        SET_VALUE(LW(14), b)                                                                                           \
        CALL_CHILD(ssb_attack)                                                                                         \
        RETURN                                                                                                         \
    EVT_END()
ATTACK(ssb_attack_0, B_GOOMBA)
ATTACK(ssb_attack_1, B_POKEY)
ATTACK(ssb_attack_2, B_BLOOPER)
ATTACK(ssb_attack_3, B_PETEY)
ATTACK(ssb_attack_4, B_BLIZZARD)
ATTACK(ssb_attack_5, B_KAMEK)
ATTACK(ssb_attack_6, B_JR)
ATTACK(ssb_attack_7, B_BOWSER)
#undef ATTACK

static EVT_BEGIN(ssb_wait)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(ssb_damage)
    SET_VALUE(LW(10), -2)
    SET_VALUE(LW(11), 1)
    CALL_CHILD(btldefaultevt_Damage)
    RETURN
EVT_END()

#define INIT(n, attack)                                                                                                \
    static EVT_BEGIN(n)                                                                                                \
        CALL(btlevtcmd_SetEventWait, BTL_UNIT_SELF, PTR(ssb_wait))                                                     \
        CALL(btlevtcmd_SetEventAttack, BTL_UNIT_SELF, PTR(attack))                                                     \
        CALL(btlevtcmd_SetEventDamage, BTL_UNIT_SELF, PTR(ssb_damage))                                                 \
        CALL(btlevtcmd_SetEventConfusion, BTL_UNIT_SELF, PTR(btldefaultevt_Confuse))                                   \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_TURN, 0)                                                         \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_PHASE, 0)                                                        \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_COOL, 0)                                                         \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_ARMED, 0)                                                        \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_FORM, 0)                                                         \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_ONCE, 0)                                                         \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_DRAWN, 0)                                                        \
        CALL(evt_ssb_setup, 0)                                                                                         \
        CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                                  \
        RETURN                                                                                                         \
    EVT_END()
INIT(ssb_init_0, ssb_attack_0)
INIT(ssb_init_1, ssb_attack_1)
INIT(ssb_init_2, ssb_attack_2)
INIT(ssb_init_3, ssb_attack_3)
INIT(ssb_init_4, ssb_attack_4)
INIT(ssb_init_5, ssb_attack_5)
INIT(ssb_init_6, ssb_attack_6)
INIT(ssb_init_7, ssb_attack_7)
#undef INIT
static EvtWord* const kInit[B_COUNT] = {ssb_init_0, ssb_init_1, ssb_init_2, ssb_init_3,
                                        ssb_init_4, ssb_init_5, ssb_init_6, ssb_init_7};

static BattleUnitKind sKind[B_COUNT];

static const char* const kName[B_COUNT] = {"pc_ssb_n0", "pc_ssb_n1", "pc_ssb_n2", "pc_ssb_n3",
                                           "pc_ssb_n4", "pc_ssb_n5", "pc_ssb_n6", "pc_ssb_n7"};
static const char* const kTattle[B_COUNT] = {"pc_ssb_t0", "pc_ssb_t1", "pc_ssb_t2", "pc_ssb_t3",
                                             "pc_ssb_t4", "pc_ssb_t5", "pc_ssb_t6", "pc_ssb_t7"};
static const char* const kNpc[B_COUNT] = {"pc_ssb_0", "pc_ssb_1", "pc_ssb_2", "pc_ssb_3",
                                          "pc_ssb_4", "pc_ssb_5", "pc_ssb_6", "pc_ssb_7"};

/* the speaker tag's name for a boss's NPC (who_speaks.h), NULL another NPC */
static const char* speakerName(const char* npc) {
    int b;
    for (b = 0; b < B_COUNT; b++) {
        if (strcmp(npc, kNpc[b]) == 0) {
            return portTrGame(kBoss[b].english);
        }
    }
    return NULL;
}

/* the boss's unit, its parts and its poses, from its models as they're drawn */
static void kindMake(int b) {
    BattleUnitKind* k = &sKind[b];
    int i;
    const Model* m = &sModel[b][MD_MAIN];
    const float h0 = (m->bb[4] - m->bb[1]) * m->scale, w0 = (m->bb[3] - m->bb[0]) * m->scale;
    const float h = h0 < 20.0f ? 20.0f : h0 > 130.0f ? 130.0f : h0, w = w0 < 24.0f ? 24.0f : w0 > 110.0f ? 110.0f : w0;
    fillPoses(sPoses[b][0], m);
    partFrom(&sParts[b][0], 1, kName[b], m, b, kBoss[b].def, sPoses[b][0]);
    if (keepsFirst(b)) {
        /* (its part 1 stays itself, with its second Defense) */
        memcpy(sPoses[b][1], sPoses[b][0], sizeof(sPoses[b][0]));
        sFormPart[b][0] = sParts[b][0];
        sFormPart[b][0].defense = &sDef[kBoss[b].def2];
    } else if (hasModel(b, MD_FORM)) {
        fillPoses(sPoses[b][1], &sModel[b][MD_FORM]);
        partFrom(&sFormPart[b][0], 1, kName[b], &sModel[b][MD_FORM], b, kBoss[b].def2, sPoses[b][1]);
    } else {
        memcpy(sPoses[b][1], sPoses[b][0], sizeof(sPoses[b][0]));
        sFormPart[b][0] = sParts[b][0];
        sFormPart[b][0].defense = &sDef[kBoss[b].def2];
    }
    if (hasModel(b, MD_PROP)) {
        fillPropPoses(sPropPoses[b], &sModel[b][MD_PROP]);
        partFrom(&sParts[b][1], 2, kName[b], &sModel[b][MD_PROP], b, 0, sPropPoses[b]);
        sParts[b][1].hitBaseOffset.y = 0.0f;
        sParts[b][1].hitCursorBaseOffset.y = 0.0f;
        sParts[b][1].counterAttributes = (PartsCounterAttribute_Flags)0;
        sParts[b][1].attributes = PART_ATTR_NO_TRANSLUCENT_POSE | PART_ATTR_NOT_TARGETABLE | PART_ATTR_UNTATTLEABLE |
                                  PART_ATTR_HIDDEN | PART_ATTR_NO_SHADOW | PART_ATTR_WORLD_POSITION |
                                  PART_ATTR_IGNORE_UNIT_SCALE | PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS;
    }
    memset(k, 0, sizeof(*k));
    k->unitType = (BattleUnitType)kBoss[b].type;
    k->name = kName[b];
    k->maxHp = kBoss[b].hp;
    k->level = kBoss[b].level;
    k->bonusExp = kBoss[b].bonusExp;
    k->baseCoin = kBoss[b].coins;
    k->pbSoftCap = 9999;
    k->itemStealParam = 30;
    k->width = (s16)w;
    k->height = (s16)h;
    k->hitOffset[0] = 6;
    k->hitOffset[1] = (s16)h;
    k->centerOffset.y = h * 0.5f;
    k->talkTogeBaseOffset.y = h;
    k->heldItemBaseOffset.x = -w * 0.5f;
    k->heldItemBaseOffset.y = h * 0.5f;
    k->burnFlameOffset.y = h * 0.55f;
    k->bintaHitOffset.y = h * 0.55f;
    k->kissHitOffset.y = h * 0.55f;
    k->cutBaseOffset.y = h * 0.5f;
    k->cutWidth = w;
    k->cutHeight = h;
    k->damageSfxName = "SFX_BTL_DAMAGED_PLIABLE1";
    k->fireDamageSfxName = "SFX_BTL_DAMAGE_FIRE1";
    k->iceDamageSfxName = "SFX_BTL_DAMAGE_ICE1";
    k->explosionDamageSfxName = "SFX_BTL_DAMAGE_BIRIBIRI1";
    k->statusVulnerability = &sRegist[b];
    k->numParts = hasModel(b, MD_PROP) ? 2 : 1;
    /* its crowd: the same model, standing behind it, no part to hit (its HP is the one in front's) */
    for (i = 0; i < crowdOf(b); i++) {
        BattleUnitKindPart* p = &sParts[b][k->numParts++];
        partFrom(p, CROWD_PART + i, kName[b], m, b, kBoss[b].def, sPoses[b][0]);
        p->positionOffset.x = -(float)kCrowd[i][0]; /* (times the way it faces, -1: behind it) */
        p->positionOffset.z = (float)kCrowd[i][1];
        p->counterAttributes = (PartsCounterAttribute_Flags)0;
        p->attributes = PART_ATTR_NOT_TARGETABLE | PART_ATTR_UNTATTLEABLE | PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS;
    }
    k->parts = sParts[b];
    k->initEventCode = kInit[b];
    k->dataTable = sData;
}

/* ================================================================== the fight */

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;
static BattleUnitSetup sUnit;
static PointDropData sNoDrops[1];
static TattleEntry sTattleKept; /* the unit type's own Tattle entry while the fight has it */
static int sTattleType = -1;

/* Rogueport's underground's stage: the area's (tik) first fight's */
static const NpcSetupBattleInfo* stageInfo(void) {
    AreaData* ad = areaDataPtr("tik");
    const NpcSetupBattleInfo* tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    int i;
    for (i = 0; tbl != NULL && tbl[i].name != NULL; i++) {
        if (tbl[i].select != NULL && tbl[i].select[0].weight != 0 && tbl[i].select[0].stageData != NULL) {
            return &tbl[i];
        }
    }
    return NULL;
}

static void tattleGiveBack(void) {
    if (sTattleType >= 0) {
        TattleEntry* t = battleGetUnitMonosiriPtr(sTattleType);
        if (t != NULL) {
            *t = sTattleKept;
        }
        sTattleType = -1;
    }
}

/* in: the boss; out: 1 when its battle is set on its NPC */
USER_FUNC(evt_ssb_battle) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    NpcEntry* npc = bossOk(b) ? npcNameToPtr_NoAssert(kNpc[b]) : NULL;
    const NpcSetupBattleInfo* stage = stageInfo();
    TattleEntry* tattle;
    (void)isFirstCall;
    evtSetValue(event, args[1], 0);
    if (npc == NULL || stage == NULL || !portSsBossesOn() || !modelsMade(b)) {
        printf("[ssb] %s: no fight (%s)\n", bossOk(b) ? kBoss[b].english : "?",
               npc == NULL ? "no NPC" : stage == NULL ? "no stage" : !portSsBossesOn() ? "off" : "no model");
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    sFighting = b;
    kindMake(b);
    portBossRefightSet(kBoss[b].english, b + 1); /* (one waits after each chapter, in order: kAfter) */
    /* its name and Tattle: its own unit type's entry, ours while it fights (tattleGiveBack after) */
    tattleGiveBack();
    tattle = battleGetUnitMonosiriPtr(kBoss[b].type);
    if (tattle != NULL) {
        sTattleKept = *tattle;
        sTattleType = kBoss[b].type;
        tattle->enemyTag = kName[b];
        tattle->tattleBtlTag = kTattle[b];
        tattle->modelName = sModel[b][MD_MAIN].as;
        tattle->poseName = standOf(&sModel[b][MD_MAIN]);
        tattle->locationTag = "pc_ssb_loc"; /* (the card's place line: the stand-in type's own has none) */
    }
    portTattlesPlusFoe(kBoss[b].type, kBoss[b].key);
    memset(&sUnit, 0, sizeof(sUnit));
    sUnit.unitKindParams = &sKind[b];
    sUnit.alliance = 1;
    sUnit.attackPhase = BATTLE_PHASE_ENEMY;
    /* (where the game's first enemy stands, its width clear of the middle: spm_bosses_aurora.c found 90 framed
       Mario half off the left at 4:3 in his Jump's camera) */
    sUnit.position.x = 40.0f + sKind[b].width * 0.5f;
    if (sUnit.position.x < 60.0f) {
        sUnit.position.x = 60.0f;
    }
    memset(&sGroup, 0, sizeof(sGroup));
    sGroup.numEnemies = 1;
    sGroup.enemyData = &sUnit;
    sGroup.noItemWeight = 1;
    sGroup.hpDropTable = sNoDrops;
    sGroup.fpDropTable = sNoDrops;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sGroup;
    sSelect[0].stageData = stage->select[0].stageData;
    sInfo = *stage;
    sInfo.name = kNpc[b];
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.select = sSelect;
    sInfo.battleFlags = NPC_BATTLE_LOSS_OK; /* (a refight: no Game Over; Run Away works) */
    sInfo.bgmName = "BGM_CHUBOSS_BATTLE1";  /* (its own theme in its place: portSsMusicOverride) */
    npcSetupBattleInfo(npc, &sInfo);
    portSsMusicOverride(kBoss[b].track, 1);
    portDiscoverUsed("ss_bosses");
    printf("[ssb] %s: the fight is set (model %s%s%s%s%s, unit type %d, %dx%d, stage %s, theme %s)\n",
           kBoss[b].english, sModel[b][MD_MAIN].as, hasModel(b, MD_FORM) ? ", its second form " : "",
           hasModel(b, MD_FORM) ? sModel[b][MD_FORM].as : "", hasModel(b, MD_PROP) ? ", throws " : "",
           hasModel(b, MD_PROP) ? sModel[b][MD_PROP].as : "", kBoss[b].type, sKind[b].width, sKind[b].height,
           stage->name != NULL ? stage->name : "?", kBoss[b].track);
    fflush(stdout);
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

int portSsBossTattleCardIs(int kind) {
    return sTattleType >= 0 && kind == sTattleType;
}

/* in: the boss, the result (1 won); out: 1 its first win on this file (its badge given) */
USER_FUNC(evt_ssb_end) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    const int result = evtGetValue(event, args[1]);
    int first = 0;
    (void)isFirstCall;
    sFighting = -1;
    tattleGiveBack();
    portSsMusicOverride(NULL, 0);
    if (bossOk(b) && result == 1) {
        first = !beaten(b);
        swByteSet(PORT_GSW_SS_BOSSES_FIRST, swByteGet(PORT_GSW_SS_BOSSES_FIRST) | (1 << b));
    }
    printf("[ssb] %s: %s%s (battle result %d)\n", bossOk(b) ? kBoss[b].english : "?",
           result == 1 ? "won" : result == 3 ? "lost" : "left", first ? ", the first win: its badge" : "", result);
    fflush(stdout);
    evtSetValue(event, args[2], first);
    return EVT_RETURN_DONE;
}

/* in: the boss; out: its badge, where it drops (by its NPC) */
USER_FUNC(evt_ssb_reward) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    NpcEntry* npc = bossOk(b) ? npcNameToPtr_NoAssert(kNpc[b]) : NULL;
    MarioWork* mario = marioGetPtr();
    float x = mario != NULL ? mario->position.x : 0.0f, z = mario != NULL ? mario->position.z : 0.0f;
    float y = mario != NULL ? mario->position.y : 0.0f;
    (void)isFirstCall;
    if (npc != NULL && mario != NULL) {
        /* (between it and Mario, so it lands on his side) */
        x = (npc->position.x + mario->position.x) * 0.5f;
        z = (npc->position.z + mario->position.z) * 0.5f;
        y = mario->position.y;
    }
    evtSetValue(event, args[1], kBoss[bossOk(b) ? b : 0].reward);
    evtSetValue(event, args[2], (EvtWord)(int)x);
    evtSetValue(event, args[3], (EvtWord)(int)(y + 30.0f));
    evtSetValue(event, args[4], (EvtWord)(int)z);
    return EVT_RETURN_DONE;
}

/* in: the boss; out: its challenge, its "not now", its win line (tags), its NPC's name */
USER_FUNC(evt_ssb_tags) {
    static const char* const kAsk[B_COUNT] = {"pc_ssb_ask0", "pc_ssb_ask1", "pc_ssb_ask2", "pc_ssb_ask3",
                                              "pc_ssb_ask4", "pc_ssb_ask5", "pc_ssb_ask6", "pc_ssb_ask7"};
    static const char* const kNo[B_COUNT] = {"pc_ssb_no0", "pc_ssb_no1", "pc_ssb_no2", "pc_ssb_no3",
                                             "pc_ssb_no4", "pc_ssb_no5", "pc_ssb_no6", "pc_ssb_no7"};
    static const char* const kWin[B_COUNT] = {"pc_ssb_win0", "pc_ssb_win1", "pc_ssb_win2", "pc_ssb_win3",
                                              "pc_ssb_win4", "pc_ssb_win5", "pc_ssb_win6", "pc_ssb_win7"};
    EvtWord* args = event->args;
    int b = evtGetValue(event, args[0]);
    (void)isFirstCall;
    b = bossOk(b) ? b : 0;
    evtSetValue(event, args[1], (EvtWord)kAsk[b]);
    evtSetValue(event, args[2], (EvtWord)kNo[b]);
    evtSetValue(event, args[3], (EvtWord)kWin[b]);
    evtSetValue(event, args[4], (EvtWord)kNpc[b]);
    return EVT_RETURN_DONE;
}

/* in: the boss: a sound under its challenge (TTYD's) */
USER_FUNC(evt_ssb_voice) {
    static const char* const kVoice[B_COUNT] = {S_JUMP, S_SAMBO, "SFX_BOSS_GESSO_APPEAR1", "SFX_ENM_PAKKUN_MOUTH1",
                                                "SFX_BTL_CLAUD_BREATH3", S_MAHO_CHARGE, S_JUMP, S_KOOPA_ROAR};
    const int b = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (bossOk(b)) {
        psndSFXOn(kVoice[b]);
    }
    return EVT_RETURN_DONE;
}

/* in: the boss; out: its dropped badge's item name (the item entry's, any unique word) */
USER_FUNC(evt_ssb_item_name) {
    static const char* const kItemName[B_COUNT] = {"pc_ssb_item0", "pc_ssb_item1", "pc_ssb_item2", "pc_ssb_item3",
                                                   "pc_ssb_item4", "pc_ssb_item5", "pc_ssb_item6", "pc_ssb_item7"};
    const int b = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], (EvtWord)kItemName[bossOk(b) ? b : 0]);
    return EVT_RETURN_DONE;
}

/* LW(14): the boss talked to */
static EVT_BEGIN(ssb_talk_common)
    CALL(evt_ssb_tags, LW(14), LW(10), LW(11), LW(12), LW(13))
    CALL(evt_ssb_voice, LW(14))
    CALL(evt_msg_print, 0, LW(10), 0, LW(13))
    CALL(evt_msg_select, 0, STRING("pc_ssb_rows"))
    CALL(evt_msg_continue)
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(evt_msg_print, 0, LW(11), 0, LW(13))
        RETURN
    END_IF
    CALL(evt_ssb_battle, LW(14), LW(1))
    IF_INT_EQUAL(LW(1), 0)
        RETURN
    END_IF
    CALL(evt_npc_battle_start, LW(13))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_ssb_end, LW(14), LW(0), LW(1))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_msg_print, 0, LW(12), 0, LW(13))
        IF_INT_EQUAL(LW(1), 1)
            CALL(evt_ssb_reward, LW(14), LW(5), LW(6), LW(7), LW(8))
            CALL(evt_ssb_item_name, LW(14), LW(9))
            /* (handed to Mario at once: the win's bit is already saved, so a badge left on the floor would be lost)
               */
            CALL(evt_item_entry, LW(9), LW(5), LW(6), LW(7), LW(8), ITEM_ENTRY_FIXED, -1, 0)
            CALL(evt_item_flag_on, LW(9), ITEM_FLAG_NO_TOUCH)
            CALL(evt_item_get_item, LW(9))
        END_IF
    END_IF
    RETURN
EVT_END()

#define TALK(n, b)                                                                                                     \
    static EVT_BEGIN(n)                                                                                                \
        SET_VALUE(LW(14), b)                                                                                           \
        CALL_CHILD(ssb_talk_common)                                                                                    \
        RETURN                                                                                                         \
    EVT_END()
TALK(ssb_talk_0, B_GOOMBA)
TALK(ssb_talk_1, B_POKEY)
TALK(ssb_talk_2, B_BLOOPER)
TALK(ssb_talk_3, B_PETEY)
TALK(ssb_talk_4, B_BLIZZARD)
TALK(ssb_talk_5, B_KAMEK)
TALK(ssb_talk_6, B_JR)
TALK(ssb_talk_7, B_BOWSER)
#undef TALK
static EvtWord* const kTalk[B_COUNT] = {ssb_talk_0, ssb_talk_1, ssb_talk_2, ssb_talk_3,
                                        ssb_talk_4, ssb_talk_5, ssb_talk_6, ssb_talk_7};

/* ================================================================== in Star Haven */

static NpcSetupInfo sSetup[B_COUNT];
static NpcTribeInfo sTribe[B_COUNT];
static int sAsked[B_COUNT];      /* this visit's spawn asked for */
static float sClaim[B_COUNT][2]; /* this visit's spots taken (x, z) */
static int sClaimed[B_COUNT];

/* the room it waits in (pm64_haven_aurora.c's Star Haven, "tik_hv": portPm64HavenMap) */
static int inHaven(void) {
    return gp != NULL && portPm64HavenOn() && strcmp(gp->currentMapName, portPm64HavenMap()) == 0;
}

/* a spot's floor (straight down from high over it: the room's ground, or the raised floor before the Door) */
static int floorAt(float x, float z, float* y) {
    float hx, hy, hz, nx, ny, nz, dist = 1000.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, 400.0f, z, 0.0f, -1.0f, 0.0f) == NULL) {
        return 0;
    }
    *y = hy;
    return 1;
}

/* its scale in Star Haven: the giants drawn smaller in the field than in battle (as TTYD's own bosses stand in its
 * rooms), so eight fit on the floor beside the other games' bosses and none hides another; battle keeps m->scale */
static const float kFieldScale[B_COUNT] = {
    0.6f, /* Megasparkle Goomba (its small Goombas round it) */
    0.6f, /* Tower Power Pokey */
    0.6f, /* Gooper Blooper */
    0.6f, /* Petey Piranha */
    1.0f, /* Mizzter Blizzard */
    1.0f, /* Kamek */
    1.0f, /* Bowser Jr. */
    0.6f, /* Bowser */
};

static float fieldScale(int b) {
    return sModel[b][MD_MAIN].scale * kFieldScale[b];
}

/* half its width as it's drawn in the room: what it takes of the floor (its model's box at its field scale) */
static float fieldHalf(int b) {
    const Model* m = &sModel[b][MD_MAIN];
    const float h = (m->bb[3] - m->bb[0]) * fieldScale(b) * 0.5f;
    return h > 15.0f ? h : 15.0f;
}

/* 1 if (x, z) stands clear of every NPC in the room (but b's own), the other bosses' spots and Mario's way in: by
 * size, each one's half width as drawn and SPOT_MARGIN between, never under SPOT_CLEAR */
static int spotClear(int b, float x, float z) {
    NpcWork* nw = npcGetWorkPtr();
    int i;
    if (hypotf(x - ARRIVE_X, z - ARRIVE_Z) < ARRIVE_CLEAR) {
        return 0;
    }
    for (i = 0; i < B_COUNT; i++) {
        const float need = fieldHalf(b) + fieldHalf(i) + SPOT_MARGIN;
        if (i != b && sClaimed[i] &&
            hypotf(x - sClaim[i][0], z - sClaim[i][1]) < (need > SPOT_CLEAR ? need : SPOT_CLEAR)) {
            return 0;
        }
    }
    for (i = 0; nw != NULL && i < nw->total; i++) {
        const NpcEntry* n = &nw->entries[i];
        const float need = fieldHalf(b) + n->width * 0.5f + SPOT_MARGIN;
        if ((n->flags & NPC_FLAG_USED) && strcmp(n->description, kNpc[b]) != 0 &&
            hypotf(x - n->position.x, z - n->position.z) < (need > SPOT_CLEAR ? need : SPOT_CLEAR)) {
            return 0;
        }
    }
    return 1;
}

/* 1 if b standing at (x, z) and another boss already standing there would be one behind the other from the room's
 * camera (it looks along -z): the one in front less than 300 nearer and the two overlapping side to side. Only for
 * the shared spots: the bosses' own are held clear of that by tools/port/gen_haven_room.py's view check. (Mizzter
 * Blizzard, his own spot too near Gooper Blooper's, stood at the first shared spot right behind Petey Piranha, and
 * after his fight he spoke from behind Petey, never seen) */
static int spotHidden(int b, float x, float z) {
    int i;
    for (i = 0; i < B_COUNT; i++) {
        const float dz = sClaim[i][1] - z, dx = sClaim[i][0] - x;
        if (i != b && sClaimed[i] && fabsf(dz) < 300.0f && fabsf(dx) < fieldHalf(b) + fieldHalf(i)) {
            return 1;
        }
    }
    return 0;
}

/* the boss's NPC on a townsperson's tribe (as the Haven's partners: a Toad's), its animations its model's own, its
 * size what's drawn */
USER_FUNC(evt_ssb_set_tribe) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    NpcEntry* npc = bossOk(b) ? npcNameToPtr_NoAssert(kNpc[b]) : NULL;
    NpcTribeInfo* tribe = npcGetTribe("\x83\x4C\x83\x6D\x83\x73\x83\x49");
    const Model* m = bossOk(b) ? &sModel[b][MD_MAIN] : NULL;
    const char *stand, *talk;
    (void)isFirstCall;
    if (npc == NULL || tribe == NULL || m == NULL) {
        return EVT_RETURN_DONE;
    }
    stand = standOf(m);
    talk = talkOf(m);
    sTribe[b] = *tribe;
    sTribe[b].initialAnim = stand;
    sTribe[b].stopAnimation = stand;
    sTribe[b].stayAnim = stand;
    sTribe[b].talkAnim = talk;
    sTribe[b].walkAnimation = stand;
    sTribe[b].runAnimation = stand;
    npc->tribe = &sTribe[b];
    npc->scale.x = npc->scale.y = npc->scale.z = fieldScale(b);
    npc->width = (m->bb[3] - m->bb[0]) * fieldScale(b) * 0.8f;
    npc->height = (m->bb[4] - m->bb[1]) * fieldScale(b);
    if (npc->width < 20.0f) {
        npc->width = 20.0f;
    }
    if (npc->height < 20.0f) {
        npc->height = 20.0f;
    }
    snprintf(npc->stayAnim, sizeof(npc->stayAnim), "%s", stand);
    snprintf(npc->talkAnim, sizeof(npc->talkAnim), "%s", talk);
    snprintf(npc->currentAnim, sizeof(npc->currentAnim), "%s", stand);
    animPoseSetAnim(npc->poseId, npc->currentAnim, TRUE);
    return EVT_RETURN_DONE;
}

/* after evt_npc_setup (which puts the tribe's animations back): its own stand and talk, the way it faces */
USER_FUNC(evt_ssb_pose) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    const float ry = (float)evtGetValue(event, args[1]);
    NpcEntry* npc = bossOk(b) ? npcNameToPtr_NoAssert(kNpc[b]) : NULL;
    (void)isFirstCall;
    if (npc != NULL) {
        const Model* m = &sModel[b][MD_MAIN];
        snprintf(npc->stayAnim, sizeof(npc->stayAnim), "%s", standOf(m));
        snprintf(npc->talkAnim, sizeof(npc->talkAnim), "%s", talkOf(m));
        snprintf(npc->currentAnim, sizeof(npc->currentAnim), "%s", standOf(m));
        animPoseSetAnim(npc->poseId, npc->currentAnim, TRUE);
        npc->scale.x = npc->scale.y = npc->scale.z = fieldScale(b);
        npc->direction = ry;
    }
    return EVT_RETURN_DONE;
}

/* LW(0) the boss, LW(1) its NPC's name, LW(2) its model, LW(3..5) where, LW(6) the way it faces, LW(7) its setup */
static EVT_BEGIN(ssb_spawn)
    CALL(evt_npc_entry, LW(1), LW(2))
    CALL(evt_ssb_set_tribe, LW(0))
    CALL(evt_npc_set_position, LW(1), LW(3), LW(4), LW(5))
    CALL(evt_npc_set_ry, LW(1), LW(6))
    CALL(evt_npc_setup, LW(7))
    CALL(evt_ssb_pose, LW(0), LW(6))
    RETURN
EVT_END()

static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

static int wanted(int b) {
    return portSsBossesHaven() && inHaven() && due(b) && marioGetPtr() != NULL && marioGetPtr()->characterId == 0;
}

/* --- a crowd in Star Haven (kBoss.crowd): drawn beside its NPC, not NPCs (the room's 36 are mostly taken) --- */

#define CROWD_MAGIC 0x44575243u /* "CRWD": our pose (a state put back or a new room can give its slot away) */

static struct {
    int boss;                  /* whose, -1 none */
    float x[CROWD_MAX], y[CROWD_MAX], z[CROWD_MAX];
    signed char on[CROWD_MAX]; /* stands there (a floor level with the front one's, no NPC on it) */
    int pose1[CROWD_MAX];      /* its pose + 1, 0 none */
} sCrowdField = {-1};

static int crowdPoseOurs(int i) {
    AnimationPose* p;
    unsigned magic;
    if (sCrowdField.pose1[i] == 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(sCrowdField.pose1[i] - 1);
    memcpy(&magic, p->pad_16C, sizeof(magic));
    return (p->flags & ANIM_POSE_FLAG_USED) && magic == CROWD_MAGIC + (unsigned)i;
}

static void crowdFieldRelease(void) {
    int i;
    for (i = 0; i < CROWD_MAX; i++) {
        if (crowdPoseOurs(i)) {
            AnimationPose* p = animPoseGetAnimPosePtr(sCrowdField.pose1[i] - 1);
            memset(p->pad_16C, 0, sizeof(p->pad_16C));
            animPoseRelease(sCrowdField.pose1[i] - 1);
        }
        sCrowdField.pose1[i] = 0;
    }
}

/* where each stands, from the front one's spot: on the room's floor, level with its, clear of every NPC there and
 * of Mario's way in. Never between the camera and the room (the camera looks north, down -z): the crowd straight
 * back from its front one, else (a wall or the rail there) back and away from the way it faces, whichever has more
 * room */
/* (the field's camera looks down the room's depth, flattening it: the crowd spread a little more than in battle) */
#define FIELD_SPREAD 1.3f
#define FIELD_SIDE 52.0f /* (FIELD_SPREAD times kCrowd's widest side, 40: the crowd's front edge level with its one) */

static int crowdFieldTry(int b, float x, float y, float z, float back, int way) {
    NpcWork* nw = npcGetWorkPtr();
    int i, j, n = 0;
    for (i = 0; i < crowdOf(b); i++) {
        const float d = FIELD_SPREAD * (float)kCrowd[i][0], s = FIELD_SPREAD * (float)kCrowd[i][1];
        float fy = y;
        int clear = 1;
        sCrowdField.x[i] = x + (way == 0 ? s : back * d);
        sCrowdField.z[i] = z + (way == 0 ? -d : s - FIELD_SIDE);
        for (j = 0; nw != NULL && j < nw->total; j++) {
            const NpcEntry* e = &nw->entries[j];
            if ((e->flags & NPC_FLAG_USED) && strcmp(e->description, kNpc[b]) != 0 &&
                hypotf(sCrowdField.x[i] - e->position.x, sCrowdField.z[i] - e->position.z) < 24.0f) {
                clear = 0;
            }
        }
        sCrowdField.on[i] = clear && floorAt(sCrowdField.x[i], sCrowdField.z[i], &fy) && fabsf(fy - y) < 4.0f &&
                            hypotf(sCrowdField.x[i] - ARRIVE_X, sCrowdField.z[i] - ARRIVE_Z) >= ARRIVE_CLEAR;
        sCrowdField.y[i] = sCrowdField.on[i] ? fy : y;
        n += sCrowdField.on[i];
    }
    return n;
}

/* how many of the crowd stand at a spot, the way they'd stand (straight back if all fit, else the way most fit) */
static int crowdFieldFit(int b, float x, float y, float z, float ry, int* best) {
    const float back = reviseAngle(ry) < 180.0f ? -1.0f : 1.0f; /* (facing east, 90: behind it is west) */
    int way, n, bestN = -1;
    *best = 0;
    for (way = 0; way < 2 && bestN < crowdOf(b); way++) {
        if ((n = crowdFieldTry(b, x, y, z, back, way)) > bestN) {
            *best = way;
            bestN = n;
        }
    }
    return bestN;
}

static void crowdFieldPlace(int b, float x, float y, float z, float ry) {
    int best, bestN;
    crowdFieldRelease();
    sCrowdField.boss = b;
    bestN = crowdFieldFit(b, x, y, z, ry, &best);
    crowdFieldTry(b, x, y, z, reviseAngle(ry) < 180.0f ? -1.0f : 1.0f, best);
    printf("[ssb] %s: %d of its crowd of %d stand with it (%s)\n", kBoss[b].english, bestN, crowdOf(b),
           best == 0 ? "behind it" : "behind it, to one side");
    fflush(stdout);
}

static void crowdFieldDisp(CameraId camId, void* param) {
    const int i = (int)(intptr_t)param;
    const NpcEntry* lead = bossOk(sCrowdField.boss) ? npcNameToPtr_NoAssert(kNpc[sCrowdField.boss]) : NULL;
    const s32 id = sCrowdField.pose1[i] - 1;
    CameraEntry* cam;
    float face = 0.0f, ry;
    Mtx m, t;
    int xlu;
    (void)camId;
    if (lead == NULL || !crowdPoseOurs(i)) {
        return;
    }
    /* (as npcdrv.c's mtx_setup draws its NPC: its scale, its turn, toward the camera, mirrored when turned back) */
    cam = camGetCurPtr();
    if (!(lead->flags & NPC_FLAG_NO_BILLBOARD)) {
        face = reviseAngle(angleABf(cam->cameraPos.x, cam->cameraPos.z, cam->cameraAt.x, cam->cameraAt.z) -
                           angleABf(cam->cameraPos.x, cam->cameraPos.z, sCrowdField.x[i], sCrowdField.z[i]));
    }
    ry = reviseAngle(lead->rotation.y);
    PSMTXScale(m, lead->scale.x, lead->scale.y, lead->scale.z * (ry >= 90.0f && ry <= 270.0f ? -1.0f : 1.0f));
    PSMTXRotRad(t, 'y', (lead->rotation.y + face) * 0.017453292f);
    PSMTXConcat(t, m, m);
    PSMTXTrans(t, sCrowdField.x[i], sCrowdField.y[i], sCrowdField.z[i]);
    PSMTXConcat(t, m, m);
    if (lead->poseId >= 0) {
        /* (turned as the front one is now, its paper turn and all: Sticker Star's Goombas are paper-thin, and turned
           any other way they stand edge-on to the camera, unseen) */
        const AnimationPose* from = animPoseGetAnimPosePtr(lead->poseId);
        AnimationPose* to = animPoseGetAnimPosePtr(id);
        to->flags = (to->flags & ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN)) |
                    (from->flags & (ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN));
        to->peraRotY = from->peraRotY;
        to->rotationY = from->rotationY;
        to->peraTargetRotY = from->peraTargetRotY;
        to->scaleZFlip = from->scaleZFlip;
    }
    /* (stepped as it's drawn, as npcDisp steps its NPC: its vertices can be in the shared scratch, which the next
       pose stepped writes over) */
    animPoseMain(id);
    for (xlu = 1; xlu <= 3; xlu++) {
        animPoseDrawMtx(id, m, xlu, reviseAngle(-lead->direction), 2.0f);
    }
}

/* each frame (marioStMain's after hook): the crowd posed, stepped and drawn while its NPC is shown in the field */
static void crowdFieldFrame(void) {
    const int b = sCrowdField.boss;
    const NpcEntry* lead = bossOk(b) && inField() && inHaven() ? npcNameToPtr_NoAssert(kNpc[b]) : NULL;
    int i;
    if (lead == NULL || (lead->flags & NPC_FLAG_HIDDEN)) {
        crowdFieldRelease();
        if (inField() && !inHaven()) {
            sCrowdField.boss = -1; /* (out of the room: placed again on its NPC's next spawn) */
        }
        return;
    }
    for (i = 0; i < crowdOf(b); i++) {
        Vec v;
        if (!sCrowdField.on[i]) {
            continue;
        }
        if (!crowdPoseOurs(i)) {
            s32 id;
            sCrowdField.pose1[i] = 0;
            if (!portCosmeticPoolRoom() || (id = animPoseEntry(sModel[b][MD_MAIN].as, 2)) < 0) {
                continue; /* (no room now: tried again next frame) */
            }
            {
                const unsigned magic = CROWD_MAGIC + (unsigned)i;
                memcpy(animPoseGetAnimPosePtr(id)->pad_16C, &magic, sizeof(magic));
            }
            sCrowdField.pose1[i] = id + 1;
            animPoseSetAnim(id, standOf(&sModel[b][MD_MAIN]), TRUE);
            animPoseSetLocalTimeRate(id, crowdRate(i));
            animPoseSetLocalTime(id, crowdPhase(i));
        }
        v.x = sCrowdField.x[i];
        v.y = sCrowdField.y[i];
        v.z = sCrowdField.z[i];
        dispEntry((CameraId)lead->cameraId, dispCalcZ(&v), 1, crowdFieldDisp, (void*)(intptr_t)i); /* (its NPC's camera) */
        shadowSetCollision(shadowEntry(v.x, v.y, v.z, 1.33f * (lead->width / 3.0f * lead->scale.x)), 0);
    }
}

static void spawn(int b) {
    static NpcSetupInfo sOne[B_COUNT][2];
    EventEntry* e;
    float x = 0.0f, y = 0.0f, z = 0.0f, ry = 90.0f;
    int k, found = 0;
    const int spots = 1 + (int)(sizeof(kSpots) / sizeof(kSpots[0]));
    if (!modelsMade(b)) {
        return;
    }
    for (k = 0; k < spots && !found; k++) {
        const short* s = k == 0 ? kBoss[b].spot : kSpots[k - 1];
        x = s[0];
        z = s[1];
        ry = s[2];
        found = spotClear(b, x, z) && floorAt(x, z, &y) && y < FLOOR_MAX && (k == 0 || !spotHidden(b, x, z));
    }
    if (found && crowdOf(b) > 0) {
        /* a crowd: the first spot it all stands at behind its front one, else the one most of it fits */
        int fit, way, bestFit = -1;
        float bx = x, by = y, bz = z, bry = ry;
        for (k = 0; k < spots && bestFit < crowdOf(b) * 4; k++) {
            const short* s = k == 0 ? kBoss[b].spot : kSpots[k - 1];
            float sy;
            if (!spotClear(b, s[0], s[1]) || !floorAt(s[0], s[1], &sy) || sy >= FLOOR_MAX) {
                continue;
            }
            fit = crowdFieldFit(b, s[0], sy, s[1], s[2], &way) * 4 + (way == 0 ? 3 : 0);
            if (fit > bestFit) {
                bestFit = fit;
                bx = s[0], by = sy, bz = s[1], bry = s[2];
            }
        }
        x = bx, y = by, z = bz, ry = bry;
    }
    if (!found) {
        printf("[ssb] %s: no clear spot with a floor in %s: stays away\n", kBoss[b].english, gp->currentMapName);
        fflush(stdout);
        return;
    }
    sClaim[b][0] = x;
    sClaim[b][1] = z;
    sClaimed[b] = 1;
    memset(&sSetup[b], 0, sizeof(sSetup[b]));
    sSetup[b].name = kNpc[b];
    sSetup[b].flags = NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM;
    sSetup[b].talkEvent = kTalk[b];
    e = evtEntry(ssb_spawn, 10, 0);
    if (e == NULL) {
        return;
    }
    /* (its own setup list: one NPC and the end, so the others' setups aren't run again) */
    sOne[b][0] = sSetup[b];
    memset(&sOne[b][1], 0, sizeof(sOne[b][1]));
    e->lwData[7] = (EvtWord)sOne[b];
    e->lwData[0] = b;
    e->lwData[1] = (EvtWord)kNpc[b];
    e->lwData[2] = (EvtWord)sModel[b][MD_MAIN].as;
    e->lwData[3] = (EvtWord)(int)x;
    e->lwData[4] = (EvtWord)(int)y;
    e->lwData[5] = (EvtWord)(int)z;
    e->lwData[6] = (EvtWord)(int)ry;
    printf("[ssb] %s waits in Star Haven at %.0f %.0f %.0f (%s, drawn at %.2f, %.0f wide)%s\n", kBoss[b].english, x,
           y, z, x == kBoss[b].spot[0] && z == kBoss[b].spot[1] ? "its own spot" : "a shared spot", fieldScale(b),
           fieldHalf(b) * 2.0f, beaten(b) ? ", beaten on this file" : "");
    fflush(stdout);
    if (crowdOf(b) > 0) {
        crowdFieldPlace(b, x, y, z, ry);
    }
    portDiscoverReady("ss_bosses");
}

/* Before the frame (marioStMain's pre hook): one no longer wanted (the setting off, the game unlinked) gone;
 * hidden while Mario isn't free, deleted once he is (not after npcMain: its draw is queued by then) */
static int preHook(void) {
    int b;
    if (!inField()) {
        return 0;
    }
    for (b = 0; b < B_COUNT; b++) {
        NpcEntry* npc = npcNameToPtr_NoAssert(kNpc[b]);
        if (npc == NULL || wanted(b)) {
            continue;
        }
        if (marioChkCtrl()) {
            npcDeleteGroup(npc);
            sAsked[b] = 0;
            sClaimed[b] = 0;
        } else {
            npc->flags |= NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW;
        }
    }
    return 0; /* (a pre hook: nonzero would skip marioStMain) */
}

/* --- tests ($TTYD_SSB_TEST=<boss>) --- */

/* the chapter each boss waits after (the top's table) */
static const signed char kAfter[B_COUNT] = {1, 2, 3, 4, 5, 6, 7, 8};

/* (chapters_aurora.c's, where the branch that adds it is in; without it the tests fight with Mario as he is) */
__attribute__((weak)) int portChapterStageKitFor(int chapter) {
    (void)chapter;
    return 0;
}

/* Mario as a first playthrough has him at the boss's point: the Stage kit of the chapter after its own (chapter 8's
 * for Bowser), unless the file is further on; $TTYD_SSB_KIT=0: as the file is */
static void testKit(int b) {
    const char* e = getenv("TTYD_SSB_KIT");
    const int chapter = kAfter[b] + 1 > PORT_CHAPTERS ? PORT_CHAPTERS : kAfter[b] + 1;
    const PouchData* p = pouchGetPtr();
    int level;
    if ((e != NULL && atoi(e) == 0) || p == NULL || p->level >= 6 + 2 * kAfter[b]) {
        return;
    }
    level = portChapterStageKitFor(chapter);
    printf("[ssb] test: Mario with chapter %d's kit (level %d, boots %d, hammer %d)\n", chapter, level,
           (int)pouchGetPtr()->jumpLevel, (int)pouchGetPtr()->hammerLevel);
}

/* where the test sets Mario down: beside the boss as the room's camera sees it (across its view, the side nearer
 * the room's middle first, a little towards the camera), else in front of it; on its floor */
static void testSpot(const NpcEntry* npc, float* x, float* y, float* z) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    const float gap = 30.0f + npc->width * 0.5f;
    float fx = 0.0f, fz = -1.0f, len, sx, sz, fy;
    int k;
    if (cam != NULL) {
        fx = cam->cameraAt.x - cam->cameraPos.x;
        fz = cam->cameraAt.z - cam->cameraPos.z;
    }
    len = sqrtf(fx * fx + fz * fz);
    if (len < 1.0f) {
        fx = 0.0f, fz = -1.0f, len = 1.0f;
    }
    fx /= len;
    fz /= len;
    sx = -fz; /* (across the view) */
    sz = fx;
    if (sx * (0.0f - npc->position.x) + sz * (-250.0f - npc->position.z) < 0.0f) {
        sx = -sx, sz = -sz; /* (towards the pedestal's side first) */
    }
    for (k = 0; k < 3; k++) {
        const float ax = k == 2 ? -fx : k == 0 ? sx : -sx, az = k == 2 ? -fz : k == 0 ? sz : -sz;
        *x = npc->position.x + ax * gap - fx * 15.0f;
        *z = npc->position.z + az * gap - fz * 15.0f;
        if (floorAt(*x, *z, &fy) && fabsf(fy - npc->position.y) < 15.0f) {
            *y = fy;
            return;
        }
    }
    *x = npc->position.x + sx * gap;
    *z = npc->position.z + sz * gap;
    *y = npc->position.y;
}

/* once a game runs, the story at the boss's point if it's short of it, and Mario in Star Haven, set down beside the
 * boss once it stands */
static void testFrame(void) {
    static int sAskedRoom, sPlaced, sCtrl;
    const char* e = getenv("TTYD_SSB_TEST");
    int b;
    if (e == NULL || !inField()) {
        return;
    }
    b = atoi(e);
    if (!bossOk(b)) {
        return;
    }
    if (!sAskedRoom && !seqCheckSeq() && marioStGetSystemLevel() == 0) {
        sAskedRoom = 1;
        if (swByteGet(0) < kBoss[b].story) {
            swByteSet(0, kBoss[b].story);
        }
        printf("[ssb] test: to Star Haven for %s\n", kBoss[b].english);
        testKit(b);
        fflush(stdout);
        if (!inHaven() && portPm64HavenOn()) {
            marioStSystemLevel(0);
            seqSetSeq(SEQ_MAP_CHANGE, portPm64HavenMap(), "e_bero");
            return;
        }
    }
    /* (once Mario has had the controls a second: the first frame he has them is mid walk-in) */
    sCtrl = inHaven() && marioChkCtrl() ? sCtrl + 1 : 0;
    if (!sPlaced && sCtrl >= 60) {
        NpcEntry* npc = npcNameToPtr_NoAssert(kNpc[b]);
        MarioWork* mp = marioGetPtr();
        if (npc != NULL && mp != NULL) {
            float x, y, z;
            sPlaced = 1;
            testSpot(npc, &x, &y, &z);
            mp->position.x = x;
            mp->position.y = y;
            mp->position.z = z;
            printf("[ssb] test: Mario beside %s (%.0f, %.0f)\n", kBoss[b].english, x, z);
            fflush(stdout);
        }
    }
}

static void frameHook(void) {
    int b;
    const int seq = seqGetSeq();
    testFrame();
    crowdFieldFrame();
    if (seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_GAME_OVER || seq == SEQ_MAP_CHANGE) {
        memset(sAsked, 0, sizeof(sAsked));
        memset(sClaimed, 0, sizeof(sClaimed));
        if (seq != SEQ_MAP_CHANGE) {
            sFighting = -1;
            tattleGiveBack();
            portSsMusicOverride(NULL, 0);
        }
    }
    if (!inField()) {
        return;
    }
    if (!inHaven()) {
        memset(sAsked, 0, sizeof(sAsked));
        memset(sClaimed, 0, sizeof(sClaimed));
        return;
    }
    if (seqCheckSeq() || marioStGetSystemLevel() != 0) {
        return;
    }
    for (b = 0; b < B_COUNT; b++) {
        if (!sAsked[b] && wanted(b) && npcNameToPtr_NoAssert(kNpc[b]) == NULL) {
            sAsked[b] = 1;
            spawn(b);
        }
    }
}

/* --- texts (Paper Cut's own words: the characters as they are, nothing of their game's lines) --- */

static const PortPgText kTexts[] = {
    {"pc_ssb_n0", "Megasparkle Goomba", 0},
    {"pc_ssb_n1", "Tower Power Pokey", 0},
    {"pc_ssb_n2", "Gooper Blooper", 0},
    {"pc_ssb_n3", "Petey Piranha", 0},
    {"pc_ssb_n4", "Mizzter Blizzard", 0},
    {"pc_ssb_n5", "Kamek", 0},
    {"pc_ssb_n6", "Bowser Jr.", 0},
    {"pc_ssb_n7", "Bowser", 0},
    {"pc_ssb_rows", "Bring it on!|Not now", 2},
    {"pc_ssb_loc", "Star Haven", 0},
    /* Megasparkle Goomba */
    {"pc_ssb_ask0",
     "We are sixteen Goombas, and together we are SHINY!<p>Want to see what sixteen times the Goomba can do, "
     "Mario?<o>",
     1},
    {"pc_ssb_no0", "Sixteen of us can wait. We're very good at standing still.<k>", 1},
    {"pc_ssb_win0", "Ow, ow, ow... that's sixteen headaches! Here, take this. We're going to sit down. Separately.<k>",
     1},
    {"pc_ssb_ph0", "Enough! Time to put on the crown and get serious!<k>", 1},
    {"pc_ssb_t0",
     "That's Megasparkle Goomba: sixteen Goombas stacked into one big, shiny show-off.<p>Max HP is 70, Attack is 3, "
     "and Defense is 0.<p>It stomps, throws shiny Goombas, and every third turn it slams down and shakes the "
     "stage.<p>At half its HP it crowns itself and gets a Defense of "
     "1. Keep your guard up!<k>",
     1},
    /* Tower Power Pokey */
    {"pc_ssb_ask1",
     "Look up, little plumber. Higher. HIGHER. Yes, it's all me.<p>Think you can cut the tallest Pokey down to size?"
     "<o>",
     1},
    {"pc_ssb_no1", "Hah! The tower stands. Come back when you've grown a bit.<k>", 1},
    {"pc_ssb_win1", "Timber... I feel so short now. Take this, and don't tell the desert.<k>", 1},
    {"pc_ssb_ph1", "My body! Fine, a head is all a Pokey needs!<k>", 1},
    {"pc_ssb_t1",
     "That's Tower Power Pokey, the tallest Pokey of them all.<p>Max HP is 75, Attack is 4, and Defense is 0.<p>It's "
     "covered in spikes, so don't jump on it! Use your hammer.<p>It slams down, throws its own segments, and shakes "
     "the stage. At half its HP its body falls apart and the head keeps fighting.<k>",
     1},
    /* Gooper Blooper */
    {"pc_ssb_ask2", "The giant Blooper rises from the deep and waves its tentacles.<p>Blooooop!<p>Fight it?<o>", 1},
    {"pc_ssb_no2", "Bloop... blub.<k>", 1},
    {"pc_ssb_win2", "Bloop! Blubblub!<p>It coughs up a badge and sinks away, a little less gooey.<k>", 1},
    {"pc_ssb_ph2", "BLOOOOOP!<p>The giant Blooper thrashes all its tentacles at once!<k>", 1},
    {"pc_ssb_t2",
     "That's Gooper Blooper, a giant Blooper full of nasty ink.<p>Max HP is 80, Attack is 4, and Defense is 0. It "
     "really hates electricity.<p>It slaps with its tentacles, sprays ink that makes you dizzy, and every so often "
     "its poison ink hits all of us.<p>Below half its HP its tentacles go wild. Have something for poison ready!<k>",
     1},
    /* Petey Piranha */
    {"pc_ssb_ask3", "GRAAAAH!<p>Petey Piranha stomps his feet and flaps his leaves. He wants a fight!<o>", 1},
    {"pc_ssb_no3", "Grrr... GRAH.<k>", 1},
    {"pc_ssb_win3", "Graaah... gah.<p>Petey spits out a badge, then flops over for a nap.<k>", 1},
    {"pc_ssb_ph3", "GRAAAAAAAAH!!<p>Petey's really mad now!<k>", 1},
    {"pc_ssb_t3",
     "That's Petey Piranha, a huge Piranha Plant with a huge appetite.<p>Max HP is 85, Attack is 5, and Defense is "
     "1. Fire works well on him.<p>He chomps, spits poison goop, and every third turn belly-flops onto the stage."
     "<p>Below half his HP he gets angry, his Attack goes up, and he whips up storms of leaves.<k>",
     1},
    /* Mizzter Blizzard */
    {"pc_ssb_ask4",
     "Well, well. A visitor, all the way down here? How cool.<p>Care for a frosty duel, Mario? I promise to be "
     "chilling.<o>",
     1},
    {"pc_ssb_no4", "No? Then I'll just chill here. It's what I do best.<k>", 1},
    {"pc_ssb_win4", "I'm... melting a little. Take this, and keep your cool, Mario.<k>", 1},
    {"pc_ssb_ph4", "You're making me sweat! Time for a cold snap!<k>", 1},
    {"pc_ssb_t4",
     "That's Mizzter Blizzard, a snowman with style and a royal crown.<p>Max HP is 85, Attack is 4, and Defense is "
     "1. Fire hurts him more, and ice does nothing.<p>He throws snowballs, slams, and every third turn a blizzard "
     "can freeze us.<p>Below half his HP he packs on fresh snow once, then gathers the cold for an avalanche."
     "<k>",
     1},
    /* Kamek */
    {"pc_ssb_ask5",
     "Mario! I knew you'd come snooping. His Royal Koopaness isn't here, but I am.<p>Shall I teach you some real "
     "magic?<o>",
     1},
    {"pc_ssb_no5", "Run along, then. My spells will keep.<k>", 1},
    {"pc_ssb_win5", "Grr! My magic... Take this, and don't you dare tell Lord Bowser!<k>", 1},
    {"pc_ssb_ph5", "Enough games! Now you face my strongest spells!<k>", 1},
    {"pc_ssb_t5",
     "That's Kamek, the Magikoopa who's looked after Bowser since he was little.<p>Max HP is 90, Attack is 5, and "
     "Defense is 1.<p>He blasts magic, casts three spells at once, and every fourth turn he tries to shrink you."
     "<p>Below half his HP he flies at you on his broom, hides behind mirror magic, and casts a spell storm.<k>",
     1},
    /* Bowser Jr. */
    {"pc_ssb_ask6", "You! You're the one who keeps beating my papa!<p>I'm gonna beat you myself! Ready or not!<o>", 1},
    {"pc_ssb_no6", "Chicken! Fine, I'll wait. But not for long!<k>", 1},
    {"pc_ssb_win6", "No fair! You cheated! ...Fine, take this. I'm telling Papa!<k>", 1},
    {"pc_ssb_ph6", "Grrr! Now I'm really mad! Shell power!<k>", 1},
    {"pc_ssb_t6",
     "That's Bowser Jr., Bowser's son. He's a real brat, and pretty tough.<p>Max HP is 95, Attack is 5, and Defense "
     "is 2.<p>He spins in his shell, stomps, and throws fire that can burn.<p>Below half his HP he hides in his "
     "shell to raise his Defense, hits many times, and pounds the stage.<k>",
     1},
    /* Bowser */
    {"pc_ssb_ask7", "GWAHAHA! Mario! Did you think you'd find peace and quiet down here?<p>Face the King of the "
     "Koopas!<o>",
     1},
    {"pc_ssb_no7", "Running away? Typical! I'll be right here, getting stronger!<k>", 1},
    {"pc_ssb_win7", "Grrraaagh! Not again! Take it, take your prize! This isn't over!<k>", 1},
    {"pc_ssb_ph7", "Enough! Time to show you how BIG a king can get!<k>", 1},
    {"pc_ssb_t7",
     "That's Bowser, the King of the Koopas himself!<p>Max HP is 110, Attack is 7, and Defense is 2.<p>He swipes "
     "with his claws, breathes fire that burns, slams his shell, and his roar lowers our Attack.<p>At half his HP "
     "he grows into a giant with a Defense of 3. Giant stomps, huge fireballs... be careful, Mario!<k>",
     1},
};

static const char* textOf(const char* tag) {
    size_t i;
    for (i = 0; i < sizeof(kTexts) / sizeof(kTexts[0]); i++) {
        if (strcmp(kTexts[i].tag, tag) == 0) {
            return kTexts[i].english;
        }
    }
    return "";
}

/* BattleDamageDirect, before (tests, the move sweep): the boss held at 60% of its HP or more while its sweep lasts */
static int ssbDamagePre(s32* unitId, BattleUnit** target, BattleUnitPart** part, s32* damage, s32* fpDamage,
                        u32* result, u32* pattern, s32* flag) {
    BattleUnit* t = *target;
    (void)unitId, (void)part, (void)fpDamage, (void)result, (void)pattern, (void)flag;
    if (t != NULL && *damage > 0 && sweepHold(bossOfUnit(t))) {
        const int floor = t->maxHp * 6 / 10 > 1 ? t->maxHp * 6 / 10 : 1;
        *damage = t->currentHp - *damage >= floor ? *damage : t->currentHp > floor ? t->currentHp - floor : 0;
    }
    return 0;
}

void portSsBossesInit(void) {
    int b;
    portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
    portBossFxCheckRegister(); /* (tests: the boss moves' state checks) */
    portWhoSpeaksAddNamer(speakerName);
    for (b = 0; b < B_COUNT; b++) {
        portTattlesPlusAddEntry(kBoss[b].key, kBoss[b].english, textOf(kTattle[b]), NULL);
    }
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_marioStMain, (void*)preHook);
    if (sweepOn()) {
        portModHostAddHook(0, kSlot_BattleDamageDirect, (void*)ssbDamagePre);
    }
}
