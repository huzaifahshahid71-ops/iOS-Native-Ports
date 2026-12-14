/* Super Paper Mario's bosses in Star Haven (port/include/port/spm_bosses.h).
 *
 * Eight of its cast, each a battle unit of Paper Cut's own drawn from the player's linked Super Paper Mario: its /a/
 * models are TTYD's AnimPose format, handed to the game by portSpmModelInstall (spm_models_pc.c) under names of ours
 * and used as the units', their thrown things' and their field NPCs' models. Their sounds are the disc's own (pixlSfx:
 * its sound archive, a TTYD stand-in without it) and each fight plays its own battle theme from the disc's streams
 * (music_pc.c asks portSpmBossMusicFor).
 *
 * Their Super Paper Mario fights are platforming, so each turn-based fight here is a design of Paper Cut's own, made
 * for TTYD's stage (its guard and Superguard timing, its statuses), from nothing but who the characters are. One
 * more waits after each chapter:
 *
 *   Fracktail (after chapter 1; 75 HP, Attack 3, Defense 0): Chomp (3), Tail Sweep (2, everyone), and every third
 *     turn Ground Pound (2 to everyone on the ground, a chance of Dizzy). Below half its HP: Rampage, two moves a
 *     turn.
 *   O'Chunks (after chapter 2; 80 HP, Attack 3, Defense 0): Chunk Charge (3), Block Heave (4, his block thrown),
 *     every third turn Chunk Bounce (2, everyone on the ground, a chance of Dizzy). Below half his HP: Pump Up every
 *     fourth turn (Charge +3 for his next Chunk Charge).
 *   Francis (after chapter 3; 85 HP, Attack 4, Defense 1): Tongue Lash (4), Chameleo-Bomb (4, his bomb thrown),
 *     from his second turn Camouflage (Dodgy for two turns, every fourth). Below half his HP, once: Nerd Rage
 *     (Attack +2 for three turns).
 *   Mimi (after chapter 4; 95 HP, Attack 3, Defense 0, then 1): Rubee Rain (three rubees thrown at one, 1 each),
 *     Twirl Kick (4), Mimicry (Dodgy for two turns, every fourth from her second). At half her HP her true form
 *     (her spider legs): Leg Flurry (four hits of 1), Head Spin (5) and every third turn Rubee Storm (3, everyone).
 *   Mr. L (after chapter 5; 95 HP, Attack 5, Defense 0, then 2): a mirror match, as TTYD's chapter 4 Doopliss
 *     fights as a dark Mario: his own Super Paper Mario model (mask, neckerchief, scowl), drawn at Luigi's height,
 *     with Mario's moves and Play as Luigi's own hammer swings: Luigi's battle Hammer animations, frame for frame,
 *     played on Mr. L's own model with Luigi's hammer in his front glove, mirrored as he faces Mario (evt_mrl_hammer).
 *     His first turn opens as Doopliss's copy does (unit_boss_rampell.c to_faker_mario): the camera on Mario, the
 *     game's scanning beam over him (effScanningEntry) with Doopliss's three transform sounds, then Mr. L's line.
 *     Then Doopliss's four moves (unit_faker_mario.c: jump, spin jump, hammer, spin hammer), played on Mr. L's model:
 *     Mirror Jump (two stomps of 2, the second on a floatier, later beat), Spin Jump (Doopliss's kururin: a stomp of
 *     2, up again, a whole turn in the air with Doopliss's spin sound, and a dive for 2 more), Hammer (4), Spin Hammer
 *     (5, a long whirling wind-up), and every fourth turn Green Thunder (5, a high jump in green flame, a chance of
 *     Burn). The mirror: the move Mario last used on him is his next one, as Mario used it: a plain Jump his Mirror
 *     Jump, a jump that cost FP (Power Jump, Multibounce, Tornado Jump...) his Spin Jump, a plain Hammer his Hammer,
 *     a hammer move that cost FP his Spin Hammer; so the player picks what comes and knows its timing. A turn nobody
 *     attacked him he mocks Mario instead (Charge +2 for his next move). He
 *     faces Mario through every move ("[spmb] facing" lines, the tests). At half his HP he calls Brobot and fights
 *     in it: Robo Punch (5), Missile Volley (three missiles at anyone, 2 each), and every third turn Brobot Stomp
 *     (3, everyone on the ground).
 *     His rematch, Brobot L-type (after chapter 7, once he's been beaten; his own talk offers it beside his first
 *     fight; 110 HP, Attack 6, Defense 2, then 1): he starts in his rebuilt robot, drawn as Super Paper Mario puts it
 *     together from the disc's own parts (e_lui_robo, armless, over its two big e_lui_robo_foot feet, two big
 *     e_lui_robo_hand fists floating at its shoulders, one each side; the e_lui_robo_hige mustache it throws):
 *     Rocket Punch (6, a fist flies off at one and comes back), Mustache Cutter (3 out and 3 back, the mustache spun
 *     like a boomerang), Missile Volley (three missiles at anyone, 3 each), and every third turn Hand Slam (4,
 *     everyone on the ground). At half its HP the robot breaks and Mr. L jumps out to fight on foot: the mirror
 *     match above, each of his moves one stronger (Defense 1). The first win: Power Plus (GSWF SPM_REMATCH).
 *   Dimentio (after chapter 6; 110 HP, Attack 5, Defense 1): Magic Box (6, a box thrown), Box Barrage (three at
 *     anyone, 3 each), every fourth turn Dimension Snap (2, Stop for two turns at 70%). Below half his HP: Ciao
 *     Bomb, a box over the whole party that bursts on his next turn (5, everyone).
 *   Bonechill (after chapter 7; 95 HP, Attack 6, Defense 2): Frost Breath (3 to everyone, Freeze 30%), Ice Shard (6,
 *     ice thrown), Bone Claw (6). Below half his HP, every fourth turn: Deep Freeze, the cold gathered for a turn,
 *     then a Blizzard (6 to everyone, Freeze 50%).
 *   Count Bleck (after chapter 8; 105 HP, Attack 8, Defense 2): Void Orb (8), Dark Wave (4, everyone), every fourth
 *     turn Curse (1, Attack -2 for three turns at 80%). Below half his HP the void opens: after each of his moves it
 *     pulls at everyone (1), and every third turn he builds up to a Void Burst on his next (8, everyone).
 * Every move can be guarded; the attacks sit with TTYD's bosses of the same chapters. HP and Defense are set for a
 * fight of 3 to 6 minutes for a first playthrough at the boss's point, Mario with the Stage kit of the chapter after
 * (chapters_aurora.c: level, boots, hammer, partner rank): about 10 rounds of 20 to 30 seconds. The rate is the
 * fights' own (the spmb_fight_* rows, the auto battler with every action command made, at that kit: 7.5 to 9 damage
 * a round, rounds of 16 to 24 seconds), taken down 15% for missed commands:
 *   Fracktail   75/0, kit 2: 9 a round there, 7.5 for a player: 10 rounds (Rampage below half: longer ones)
 *   O'Chunks    80/0, kit 3: 7.5 there, 6.5: 12 rounds and his Pump Up turns
 *   Francis     85/1, kit 4: 9 there, 7.5: 11 rounds and his Camouflage
 *   Mimi        95/0-1, kit 5: about 9 to half, less in her true form (Defense 1): 11 rounds and her Mimicry
 *   Mr. L       95/0-2, kit 6: about 9 to half, less in Brobot (Defense 2): 11 rounds
 *   Dimentio   110/1, kit 7: about 10: 11 rounds and his Stops
 *   Bonechill   95/2, kit 8: 9 there, 7.5: 12 rounds and its Deep Freeze
 *   Count Bleck 105/2, kit 8 (partners at Ultra): 8.5 there, 7: 14 rounds, his end-of-story fight
 *   L-type     110/2-1, kit 8: about 8 to half (Defense 2), 9.5 on foot: 13 rounds and his eject
 * (Earlier numbers, 36 to 84 HP, came from a guess at a round's damage and gave fights of under 3 minutes at the
 * auto battler's pace. The tests give Mario the kit, $TTYD_SPMB_TEST below.)
 *
 * Where: Star Haven (pm64_haven_aurora.c's room above the clouds, reached from Rogueport's plaza; with this on and
 * Super Paper Mario linked it opens without a Paper Mario 64 ROM too), each on a spot of its own: its first choice, else the first of the shared
 * spots with a floor that stands clear of every NPC there and of Mario's way in. Talk to one: its challenge, then the
 * fight on Rogueport's underground stage, Mario as he is; a loss is no Game Over (NPC_BATTLE_LOSS_OK), Run Away
 * works. The first win over each gives a badge (GSW SPM_BOSSES b0..b7: once per file), given outright, so the game's
 * own finite supply of badges isn't touched; every win its coins and Star Points.
 * Off online and in replays, and with the setting off (Games and mods > Super Paper Mario, "Super Paper Mario bosses").
 *
 * Animations: each model's own list, read from the disc as it's first used (portSpmModelAnims), and every pose picked
 * from it by rules: a name's code is its last "<letter>_<number><sub>" (S_1, 2D_manera_A_1a, d_luigi_J_1B), and each
 * pose asks for codes in order ("A1b|A1|S1"): the first letter and number the model has wins (its sub-letter, else
 * the nearest one below it, else its first), else its stand. The stand, walk, run, hurt and talk it got are logged as
 * the model is read, and each move's pose the first time it's picked ("[spmb] ..." lines). Sizes too are the model's
 * own: a model taller than 56 (twice Mario: the battle camera shows about three times him over the stage, under the
 * HUD) or wider than 170 is drawn down to fit (Fracktail, Bonechill, Brobot: at 110 and 80 Bonechill's
 * head and Brobot over the HUD, spmb_b), and a fight's hit box,
 * cursor and spacing follow what's drawn.
 *
 * Thrown things are the disc's own models where it has one (O'Chunks's block, Mimi's rubees, Francis's bomb,
 * Brobot's missiles, Dimentio's box, Bonechill's ice), a second part of the unit, hidden until thrown; without one, a
 * TTYD effect flies instead.
 *
 * Tattles: each boss has a unit type of its own, never another feature's: three the game never uses, and five of the
 * epilogue play's actors (Flurrie's stage play: scripted, never tattled), their Tattle entries ours only while the
 * fight is on and put back after it.
 *
 * Tests: $TTYD_SPMB_TEST=<0..7> puts Mario in Star Haven beside that boss once a game runs, its story point reached
 * ($TTYD_SPMB_LTYPE=1 with 5: Mr. L's rematch's, his first fight marked won). */
#include "port/spm_bosses.h"

#include "port/boss_looks.h"
#include "port/boss_tells.h"
#include "port/bossfx_check.h"

#include "port/discover.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/pixl.h"
#include "port/playmodes.h"
#include "port/pm64_media.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/spm_sound.h"
#include "port/statesync.h"
#include "port/tattles_plus.h"
#include "port/gameplus.h"
#include "port/tr.h"
#include "port/who_speaks.h"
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
#include "driver/swdrv.h"
#include "eff/eff_scanning.h"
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

#define HAVEN_MAP "tik_hv"

/* (the order of the save word's bits: the first three are 0.6.x's first version's) */
enum { B_OCHUNKS, B_MIMI, B_DIMENTIO, B_FRACKTAIL, B_FRANCIS, B_MRL, B_BONECHILL, B_BLECK, B_COUNT };

_Static_assert(PORT_GSW_SPM_BOSSES_LAST >= PORT_GSW_SPM_BOSSES_FIRST, "SPM bosses' word: save_words.h");
_Static_assert(B_COUNT <= 8, "one bit each in the SPM bosses' save byte");
_Static_assert(B_COUNT == PORT_SPMB_COUNT && B_OCHUNKS == PORT_SPMB_OCHUNKS && B_MIMI == PORT_SPMB_MIMI &&
                   B_DIMENTIO == PORT_SPMB_DIMENTIO && B_FRACKTAIL == PORT_SPMB_FRACKTAIL &&
                   B_FRANCIS == PORT_SPMB_FRANCIS && B_MRL == PORT_SPMB_MRL && B_BONECHILL == PORT_SPMB_BONECHILL &&
                   B_BLECK == PORT_SPMB_BLECK,
               "the bosses' bits as spm_bosses.h names them (the Pixls they free: spm_pixl_party_pc.c)");

/* --- each boss --- */

typedef struct {
    const char* english;
    const char* key;      /* its Paper Cut Tattle Log entry (tattles_plus.h) */
    const char* model;    /* the disc's /a/ file */
    const char* model2;   /* its second form's (Mimi's true form, Brobot), NULL none */
    const char* prop;     /* what it throws (a second part), NULL none (an effect flies) */
    short story;          /* from this story point (GSW 0) */
    short spot[3];        /* Star Haven: its own spot (x, z, the way it faces); else the shared ones (kSpots) */
    int reward;           /* the first win's badge */
    const char* stream;   /* its battle theme (the disc's stream, by the start of its file's name) */
    const char* speech;   /* its voice under its challenge (an SPM label) */
    int type;             /* its unit type (Tattles: see the top) */
    short hp, level, bonusExp, coins, def, def2;
} SpmBoss;

/* (their own spots: the room's west side, the Sticker Star bosses' the east and Paper Mario 64's the back, each 100
   or more from the next and none hidden behind another from the field's camera (pm64_story_aurora.c's Star Haven
   rows say how): mixed before, Francis, the Goombas, Gooper Blooper and Mizzter Blizzard stood in one pile on the
   west, and Dimentio on Sticker Star's Bowser on the east, place_tik_hv. Then, in a still: the eight in a
   pile on the west, O'Chunks before Count Bleck, the board before Mr. L, four of them in the walkway's lane; now
   each clear of the others by its size as drawn (half widths and 15: pm64_haven_aurora.c's spotCheck), Fracktail
   (170 wide) by the wall, O'Chunks at the back, the small ones in front, out of the lane and 150 or more from the
   west way in: fitted from the room's camera along the front, place_haven_groups) */
static const SpmBoss kBoss[B_COUNT] = {
    {"O'Chunks", "spmb_ochunks", "e_ddtas", NULL, "MOBJ_dodon_block", STORY_STG3_00_WELCOME_TO_GLITZVILLE,
     {-360, -380, 90}, ITEM_POWER_RUSH, "btl_dodontas", "SFX_BS_DDN_POSE_MUSCLE1", UNIT_UNUSED_ULTRA_BOB_OMB, 80, 22,
     4, 12, 0, 0},
    {"Mimi", "spmb_mimi", "e_2D_manera", "e_3D_manera", "e_3D_manera_ruby", STORY_STG5_00_LOGBOOK, {-320, -80, 90},
     ITEM_PRETTY_LUCKY, "btl_manera", "SFX_BS_MONELA_TRANS1", UNIT_UNUSED_TEST, 95, 30, 5, 15, 0, 1},
    {"Dimentio", "spmb_dimentio", "e_dmen", NULL, "MOBJ_dmen_block_b", STORY_STG7_00_START, {-400, -110, 90},
     ITEM_QUICK_CHANGE, "btl_demen1", "SFX_BS_DMN_SNAP_FINGER1", UNIT_UNUSED_RED_BUZZY, 110, 40, 6, 20, 1, 1},
    {"Fracktail", "spmb_fracktail", "e_zun_all", NULL, NULL, STORY_STG2_00_BOGGLY_WOODS, {-450, -220, 90},
     ITEM_CLOSE_CALL, "btl_boss_stg1", "SFX_BS_ZNB_VOICE2", UNIT_EPILOGUE_DOOPLISS_MARIO, 75, 15, 3, 10, 0, 0},
    {"Francis", "spmb_francis", "e_kamere", NULL, "e_kamere_bom", STORY_STG4_00_WELCOME_TO_STAGE_4, {-290, -320, 90},
     ITEM_PEEKABOO, "btl_boss_stg3", "SFX_BS_CMK_KYORO1", UNIT_EPILOGUE_FLURRIE, 85, 26, 4, 14, 1, 1},
    {"Mr. L", "spmb_mrl", "e_dark_luigi", "e_lui_robo", "e_lui_robo_missile", STORY_STG6_00_START, {-270, -150, 90},
     ITEM_JUMPMAN, "btl_boss_stg4", "SFX_BS_LUIGI_JUMP1", UNIT_EPILOGUE_ATOMIC_BOO, 95, 34, 5, 18, 0, 2},
    {"Bonechill", "spmb_bonechill", "e_shinigami", NULL, "e_shinigami_ice", STORY_STG8_00_START, {-550, -130, 90},
     ITEM_ICE_POWER, "btl_boss_stg7", "SFX_BS_SINI_SAKEBI1", UNIT_EPILOGUE_MALE_TOAD, 95, 45, 7, 24, 2, 2},
    {"Count Bleck", "spmb_bleck", "e_jigen", NULL, NULL, STORY_STG9_00_EPILOGUE, {-210, -370, 90},
     ITEM_ALL_OR_NOTHING, "btl_mr_zigen1", "SFX_BS_ZIGEN_MANTLE1", UNIT_EPILOGUE_FEMALE_TOAD, 105, 55, 8, 30, 2, 2},
};

/* the shared spots, in order (x, z, the way it faces: 90 east, 270 west): on the west side too, the group's own part
 * (pm64_haven_aurora.c's spotCheck), so one that can't stand at its own spot still stands with the others. They were
 * in the back row among Paper Mario 64's and one on the east among Sticker Star's. The bosses' own spots and these
 * are on the room's open floor (tools/port/gen_haven_room.py lists and checks each: floor at 0, no wall within 34,
 * each game's in its part, 100 or more from another game's), clear of the partners' arc, the board, the dojo and
 * the west way in. In front of the arc they filled the foreground of every view of the partners
 * (pm64int_haven_tour_169), which is why Francis and Mr. L stand out past the arc's ends, not at (+-170, -30). */
static const short kSpots[][3] = {
    {-200, -90, 90}, {-310, -230, 90},
};
#define SPOT_CLEAR 80.0f       /* from any NPC there, or another boss's spot */
#define ARRIVE_X 490.0f        /* Mario's way in (the east way: pm64_haven_aurora.c) */
#define ARRIVE_Z 30.0f
#define ARRIVE_CLEAR 120.0f
#define FLOOR_MAX 60.0f /* a spot's floor no higher (the room's ground 0, the raised floor before the Door 10: a ray
                           from 400 down at (-440, -200) met a wall's top at 320, and Fracktail stood up there) */

/* --- where things stand --- */

static int* sOn;

static int settingOn(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("spm_bosses", 1, 0, 1); /* (spm_bosses.cpp's row) */
    }
    return sOn != NULL && *sOn != 0;
}

int portSpmBossesOn(void) {
    return settingOn() && portSpmLinked() && !portStateSyncOn() && !portReplayActive();
}

int portSpmBossesHaven(void) {
    return portSpmBossesOn() && gp != NULL && swByteGet(0) >= STORY_STG1_00_PETAL_MEADOWS;
}

static int beaten(int b) {
    return (swByteGet(PORT_GSW_SPM_BOSSES_FIRST) >> b) & 1;
}

static int due(int b) {
    return swByteGet(0) >= kBoss[b].story;
}

static int bossOk(int b) {
    return b >= 0 && b < B_COUNT;
}

/* ================================================================== the models: the disc's, read once a run */

/* (MD_HAND..MD_HIGE: Mr. L's only, Brobot L-type's parts beside its body, his MD_FORM) */
enum { MD_MAIN, MD_FORM, MD_PROP, MD_HAND, MD_FOOT, MD_HIGE, MD_COUNT };
static const char* const kLtypeFile[3] = {"e_lui_robo_hand", "e_lui_robo_foot", "e_lui_robo_hige"};
#define ANIMS_MAX 192
#define ANIM_NAME 48
#define FIT_HEIGHT 56.0f
#define FIT_WIDTH 170.0f
#define PROP_FIT 24.0f
#define MRL_SCALE 0.95f /* Mr. L drawn as tall as Luigi beside Mario */

typedef struct {
    char as[80];  /* the name it's served as ("spm_e_ddtas"), "" not there */
    char* names;  /* its animations (ANIM_NAME each), malloc'd once */
    int count;
    float bb[6];  /* its bounding box */
    float scale;  /* drawn at (the fit) */
    int tried;
} Model;

static Model sModel[B_COUNT][MD_COUNT];

static const char* modelFile(int b, int which) {
    if (which >= MD_HAND) {
        return b == B_MRL ? kLtypeFile[which - MD_HAND] : NULL;
    }
    return which == MD_MAIN ? kBoss[b].model : which == MD_FORM ? kBoss[b].model2 : kBoss[b].prop;
}

/* a name's code: its last "<letter>_<number><sub>" (one letter before the underscore, standing alone); 0 none */
static int codeOf(const char* name, char* letter, int* group, char* sub) {
    const int n = (int)strlen(name);
    int j = n, k;
    while (j > 0 && isalpha((unsigned char)name[j - 1]) && n - j < 2) {
        j--;
    }
    k = j;
    while (k > 0 && isdigit((unsigned char)name[k - 1])) {
        k--;
    }
    if (k == j || k < 2 || name[k - 1] != '_' || !isalpha((unsigned char)name[k - 2]) ||
        (k >= 3 && name[k - 3] != '_')) {
        return 0;
    }
    *letter = (char)toupper((unsigned char)name[k - 2]);
    *group = atoi(name + k);
    *sub = j < n ? (char)tolower((unsigned char)name[j]) : 0;
    return 1;
}

/* the model's name for one code ("A1b": letter, number (0 any), sub-letter or none), NULL if it has none */
static const char* pickOne(const Model* m, char letter, int group, char sub) {
    const char* best = NULL;
    int bestGroup = 1 << 30;
    char bestSub = 0;
    int i;
    for (i = 0; i < m->count; i++) {
        const char* name = m->names + (size_t)i * ANIM_NAME;
        char l, s;
        int g;
        if (!codeOf(name, &l, &g, &s) || l != letter || (group != 0 && g != group)) {
            continue;
        }
        if (group == 0 && g > bestGroup) {
            continue;
        }
        if (group == 0 && g < bestGroup) {
            best = NULL; /* (a lower number: its own subs from here) */
        }
        bestGroup = g;
        if (best == NULL) {
            best = name;
            bestSub = s;
            continue;
        }
        if (sub == 0) {
            /* none asked: the plain one, else the first sub */
            if (bestSub != 0 && (s == 0 || s < bestSub)) {
                best = name;
                bestSub = s;
            }
        } else if (s == sub && bestSub != sub) {
            /* (the first with it: a Super Paper Mario model's "R" copies (J_1BR) come after, its other side) */
            best = name;
            bestSub = s;
        } else if (bestSub != sub && s != 0 && s < sub && (bestSub == 0 || bestSub > sub || s > bestSub)) {
            /* the nearest sub below the one asked for */
            best = name;
            bestSub = s;
        }
    }
    return best;
}

/* its stand: S1, any S, Z1, any Z, its first */
static const char* standOf(const Model* m) {
    const char* p;
    if ((p = pickOne(m, 'S', 1, 0)) != NULL || (p = pickOne(m, 'S', 0, 0)) != NULL ||
        (p = pickOne(m, 'Z', 1, 0)) != NULL || (p = pickOne(m, 'Z', 0, 0)) != NULL) {
        return p;
    }
    return m->count > 0 ? m->names : "S_1";
}

/* the first of prefs ("A1b|J1|S1") the model has, else its stand */
static const char* pick(const Model* m, const char* prefs) {
    const char* s = prefs;
    while (s != NULL && *s != '\0') {
        char letter = (char)toupper((unsigned char)*s), sub = 0;
        int group = 0;
        const char* r;
        s++;
        while (isdigit((unsigned char)*s)) {
            group = group * 10 + (*s - '0');
            s++;
        }
        if (isalpha((unsigned char)*s)) {
            sub = (char)tolower((unsigned char)*s);
            s++;
        }
        if ((r = pickOne(m, letter, group, sub)) != NULL) {
            return r;
        }
        while (*s != '\0' && *s != '|') {
            s++;
        }
        if (*s == '|') {
            s++;
        }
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

/* the standard poses' codes */
#define P_STAND "S1|S0|Z1|Z0"
#define P_WALK "W1|W0|R1|S1"
#define P_RUN "R1|R0|W1|W0|S1"
#define P_HURT "D1|D0|S1"
#define P_TALK "T1|T0|S1"

static int modelRead(int b, int which) {
    Model* m = &sModel[b][which];
    const char* file = modelFile(b, which);
    char why[200];
    if (m->tried) {
        return m->as[0] != '\0';
    }
    m->tried = 1;
    if (file == NULL) {
        return 0;
    }
    if (!portSpmModelInstall(file, m->as, sizeof(m->as), why, sizeof(why))) {
        printf("[spmb] %s: the model a/%s isn't there: %s%s\n", kBoss[b].english, file, why,
               which == MD_FORM   ? " (fought in one form)"
               : which == MD_PROP ? " (an effect flies instead)"
               : which >= MD_HAND ? " (no Brobot L-type: his rematch isn't offered)"
                                  : "");
        m->as[0] = '\0';
        fflush(stdout);
        return 0;
    }
    m->names = (char*)calloc(ANIMS_MAX, ANIM_NAME);
    m->count = m->names != NULL ? portSpmModelAnims(file, m->names, ANIMS_MAX, ANIM_NAME, m->bb) : -1;
    if (m->count < 0) {
        m->count = 0;
        memset(m->bb, 0, sizeof(m->bb));
    }
    if (which == MD_MAIN && b == B_FRANCIS) {
        /* (his file's box is a third of what's drawn: its animations scale him up, and at 1.00 he stood three times
           Mario's height in Star Haven (spmb_tour_169's at_francis); the box made what's drawn, then fitted to his
           size beside Mario in his own game, about one and a half times his height) */
        int i;
        for (i = 0; i < 6; i++) {
            m->bb[i] *= 2.5f;
        }
    }
    m->scale = which == MD_PROP ? fitScale(m->bb, PROP_FIT, PROP_FIT * 2.0f)
                                : fitScale(m->bb, FIT_HEIGHT, FIT_WIDTH);
    if (b == B_MRL && which == MD_MAIN) {
        /* (his file's box (26) is under half what's drawn: at 1.53 he stood 1.8 times Mario; at this, Luigi's
           height beside him, about 1.2 times) */
        m->scale = MRL_SCALE;
    }
    if (getenv("TTYD_SPMB_ANIMS") != NULL) {
        int a;
        printf("[spmb] %s: a/%s's animations:", kBoss[b].english, file);
        for (a = 0; a < m->count; a++) {
            printf(" %s", m->names + (size_t)a * ANIM_NAME);
        }
        printf("\n");
    }
    if (which == MD_PROP && m->bb[4] - m->bb[1] < PROP_FIT * 0.8f && m->bb[4] - m->bb[1] > 1.0f) {
        m->scale = PROP_FIT * 0.8f / (m->bb[4] - m->bb[1]); /* (a small one drawn up to be seen) */
        if (m->scale > 1.6f) {
            m->scale = 1.6f;
        }
    }
    printf("[spmb] %s: a/%s, %d animations, %.0f tall, %.0f wide, drawn at %.2f: stand %s, walk %s, run %s, hurt %s, "
           "talk %s\n",
           kBoss[b].english, file, m->count, m->bb[4] - m->bb[1], m->bb[3] - m->bb[0], m->scale, pick(m, P_STAND),
           pick(m, P_WALK), pick(m, P_RUN), pick(m, P_HURT), pick(m, P_TALK));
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

/* --- Mr. L's rematch, Brobot L-type (the top) --- */

#define LTYPE_STORY STORY_STG8_00_START
#define LTYPE_HP 110
#define LTYPE_LEVEL 48
#define LTYPE_EXP 7
#define LTYPE_COINS 26
#define LTYPE_DEF 2      /* the robot's */
#define LTYPE_DEF_FOOT 1 /* Mr. L's, out of it */
#define LTYPE_REWARD ITEM_POWER_PLUS
#define LTYPE_FIT 72.0f  /* the robot on its feet drawn this tall (Brobot's 56: at 80 its head went over the HUD) */
#define LTYPE_LIFT 65.0f /* its body over its feet, at the disc's own size (its part table's) */
/* its fists and feet drawn this much over their files' size: at their files' own (beside a body of 80 by 101) the
   fists came out a third of its head, small white claws at its waist (spmb_fight_ltype's stills, review 12-10);
   Super Paper Mario's L-type has big separate fists about its head's size and big feet */
#define LTYPE_LIMB 1.6f

/* Brobot L-type's parts (ltypeKindMake): its body, the missile (spmb_throw's part 2), its fists and feet where they
 * sit, and what flies (a fist, the mustache: hidden until thrown) */
enum { LP_BODY = 1, LP_MISSILE, LP_HAND_F, LP_HAND_B, LP_FOOT_F, LP_FOOT_B, LP_FIST, LP_HIGE, LP_COUNT = LP_HIGE };
_Static_assert(PORT_GSWF_SPM_REMATCH_LAST >= PORT_GSWF_SPM_REMATCH_FIRST, "the rematch's flag: save_words.h");

static int sRematch;          /* the fight set (or on) is Mr. L's rematch */
static float sLScale = 0.43f; /* the L-type drawn at (ltypeKindMake) */

static int rematchOn(int b) {
    return b == B_MRL && sRematch;
}

/* the robot's parts all there (read once): else no rematch, never a stand-in */
static int ltypeOk(void) {
    int ok = modelsMade(B_MRL) && hasModel(B_MRL, MD_FORM) && hasModel(B_MRL, MD_PROP), k;
    for (k = MD_HAND; k <= MD_HIGE; k++) {
        ok = modelRead(B_MRL, k) && ok;
    }
    return ok;
}

static int ltypeDue(void) {
    return beaten(B_MRL) && swByteGet(0) >= LTYPE_STORY;
}

/* each move's pose logged the first time it's picked */
static struct {
    signed char b, form;
    const char* prefs;
} sLogged[160];
static int sLoggedCount;

static const char* poseFor(int b, int form, const char* prefs) {
    const Model* m = &sModel[b][form && hasModel(b, MD_FORM) ? MD_FORM : MD_MAIN];
    const char* name = pick(m, prefs);
    int i;
    for (i = 0; i < sLoggedCount; i++) {
        if (sLogged[i].b == b && sLogged[i].form == form && sLogged[i].prefs == prefs) {
            return name;
        }
    }
    if (sLoggedCount < (int)(sizeof(sLogged) / sizeof(sLogged[0]))) {
        sLogged[sLoggedCount].b = (signed char)b;
        sLogged[sLoggedCount].form = (signed char)form;
        sLogged[sLoggedCount].prefs = prefs;
        sLoggedCount++;
        printf("[spmb] %s%s: pose %s for %s\n", kBoss[b].english, form ? " (second form)" : "", name, prefs);
        fflush(stdout);
    }
    return name;
}

/* --- Mr. L's mirror match (the top) --- */

/* (a jump or hammer move that cost FP: a badge's, Power Jump, Quake Hammer...: SEEN_SPECIAL added) */
enum { SEEN_NONE, SEEN_JUMP, SEEN_HAMMER, SEEN_OTHER, SEEN_SPECIAL = 4 };

static int sMarioMove;  /* Mario's last move on him since his turn (SEEN_*) */
static int sAttacked;   /* anyone on Mario's side hit at him since his turn */
static int sMirrorSaid; /* his copy line (1) and his mock line (2), said once a fight */
static int sMoveOn;     /* one of his moves is playing (the facing check, mirrorFacing) */
static int sScanned;    /* his first turn's scan of Mario done (mrl_scan) */
static int sFighting = -1; /* the boss whose fight is set or on (its music asked for), -1 none */

static void mirrorStart(void) {
    sMarioMove = SEEN_NONE;
    sAttacked = 0;
    sMirrorSaid = 0;
    sMoveOn = 0;
    sScanned = 0;
}

/* the model the boss is drawn with now (its form) */
static const Model* drawnModel(int b, int form) {
    return &sModel[b][form && hasModel(b, MD_FORM) ? MD_FORM : MD_MAIN];
}

/* ================================================================== the battle units */

enum { UW_TURN = 0, UW_PHASE = 1, UW_COOL = 2, UW_ARMED = 3, UW_FORM = 4, UW_EXTRA = 5, UW_DRAWN = 6 };

#define SPMB_TARGETS                                                                                                   \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |                     \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS)
#define WEAPON_BASE(power)                                                                                             \
    .baseAccuracy = 100, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 1,                        \
    .bingoSlotChance = 1, .reserved_1B = 1, .hpDamageFn = portBossRefightPower,                                      \
    .hpDamageWork = {power, 0, 0, 0, 0, 0, 0, 0}, .acLevel = 3, .reserved_6F = 2,                                     \
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0}
/* into one, in contact (a Superguard counters it) */
#define MELEE(power)                                                                                                   \
    WEAPON_BASE(power), .superguardsAllowed = 1, .targetClassFlags = SPMB_TARGETS | TARGET_CLASS_SINGLE,              \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE, .element = ELEMENT_NORMAL,                                 \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_SHATTERS_FREEZE, \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_RANDOM
/* thrown at one, anyone (no contact) */
#define THROWN(power)                                                                                                  \
    WEAPON_BASE(power), .superguardsAllowed = 2, .targetClassFlags = SPMB_TARGETS | TARGET_CLASS_SINGLE,              \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE, .element = ELEMENT_NORMAL,                                 \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE,                            \
    .counterResistFlags = COUNTER_RESIST_ALL, .targetWeightFlags = TARGET_WEIGHT_RANDOM
/* everyone (no Superguard) */
#define AREA(power)                                                                                                    \
    WEAPON_BASE(power), .superguardsAllowed = 0, .targetClassFlags = SPMB_TARGETS | TARGET_CLASS_MULTIPLE,            \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE, .element = ELEMENT_NORMAL,                                 \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE,                            \
    .counterResistFlags = COUNTER_RESIST_ALL, .targetWeightFlags = TARGET_WEIGHT_RANDOM
/* everyone on the ground (fliers knocked down) */
#define QUAKE(power)                                                                                                   \
    AREA(power), .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_START_OPPOSING_SIDE,                    \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_GROUNDS_WINGED

/* Fracktail */
static BattleWeapon sChomp = {MELEE(3)};
static BattleWeapon sTailSweep = {AREA(2)};
static BattleWeapon sGroundPound = {QUAKE(2), .dizzyChance = 30, .dizzyTime = 1};
/* O'Chunks */
static BattleWeapon sChunkCharge = {MELEE(3)};
static BattleWeapon sBlockHeave = {THROWN(4)};
static BattleWeapon sChunkBounce = {QUAKE(2), .dizzyChance = 40, .dizzyTime = 1};
/* Francis */
static BattleWeapon sTongueLash = {MELEE(4)};
static BattleWeapon sChameleoBomb = {THROWN(4)};
/* Mimi */
static BattleWeapon sRubeeRain = {THROWN(1)};
static BattleWeapon sTwirlKick = {MELEE(4)};
static BattleWeapon sLegFlurry = {MELEE(1)};
static BattleWeapon sHeadSpin = {MELEE(5)};
static BattleWeapon sRubeeStorm = {AREA(3)};
/* Mr. L and Brobot */
static BattleWeapon sMirrorJump = {MELEE(2), .targetPropertyFlags = TARGET_PROP_JUMPLIKE | TARGET_PROP_START_OPPOSING_SIDE};
static BattleWeapon sMirrorHammer = {MELEE(4),
                                     .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE};
/* (Doopliss's spin jump's, weapon_masao_kururin_jump in unit_faker_mario.c: 2 a hit, jump-like, no ceiling) */
static BattleWeapon sMirrorKJump = {MELEE(2), .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_JUMPLIKE |
                                                                     TARGET_PROP_START_OPPOSING_SIDE};
static BattleWeapon sSpinHammer = {MELEE(5),
                                   .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE};
static BattleWeapon sGreenThunder = {MELEE(5), .targetPropertyFlags = TARGET_PROP_JUMPLIKE |
                                                                     TARGET_PROP_START_OPPOSING_SIDE,
                                     .burnChance = 40, .burnTime = 2};
static BattleWeapon sRoboPunch = {MELEE(5)};
static BattleWeapon sMissile = {THROWN(2)};
static BattleWeapon sBrobotStomp = {QUAKE(3)};
/* Brobot L-type (the disc's L-type throws its fists, its mustache and its missiles) */
static BattleWeapon sRocketPunch = {THROWN(6)};
static BattleWeapon sCutter = {THROWN(3)};
static BattleWeapon sLMissile = {THROWN(3)};
static BattleWeapon sHandSlam = {QUAKE(4)};

/* Mr. L's own moves' power: each one more in his rematch, out of the L-type (set as each fight is) */
static void mirrorPowers(int up) {
    sMirrorJump.hpDamageWork[0] = 2 + up;
    sMirrorKJump.hpDamageWork[0] = 2 + up;
    sMirrorHammer.hpDamageWork[0] = 4 + up;
    sSpinHammer.hpDamageWork[0] = 5 + up;
    sGreenThunder.hpDamageWork[0] = 5 + up;
}
/* Dimentio */
static BattleWeapon sMagicBox = {THROWN(6)};
static BattleWeapon sBoxBarrage = {THROWN(3)};
static BattleWeapon sDimensionSnap = {THROWN(2), .superguardsAllowed = 0, .stopChance = 70, .stopTime = 2};
static BattleWeapon sCiaoBomb = {AREA(5)};
/* Bonechill */
static BattleWeapon sFrostBreath = {AREA(3), .element = ELEMENT_ICE, .freezeChance = 30, .freezeTime = 1};
static BattleWeapon sIceShard = {THROWN(6), .element = ELEMENT_ICE};
static BattleWeapon sBoneClaw = {MELEE(6)};
static BattleWeapon sBlizzard = {AREA(6), .element = ELEMENT_ICE, .freezeChance = 50, .freezeTime = 1};
/* Count Bleck */
static BattleWeapon sVoidOrb = {THROWN(8)};
static BattleWeapon sDarkWave = {AREA(4)};
static BattleWeapon sCurse = {THROWN(1), .superguardsAllowed = 0, .atkChangeChance = 80, .atkChangeTime = 3,
                              .atkChangeStrength = -2};
static BattleWeapon sVoidPull = {AREA(1)};
static BattleWeapon sVoidBurst = {AREA(8)};

/* (percent, 100 normal: sleep, stop, dizzy, poison, confuse, electric, burn, freeze, huge, tiny, attack up,
 * attack down, defence up, defence down, allergic, fright, gale force, fast, slow, dodgy, invisible, OHKO) */
static StatusVulnerability sRegist[B_COUNT] = {
    {60, 50, 60, 80, 60, 100, 100, 70, 100, 70, 100, 90, 100, 100, 100, 0, 0, 100, 70, 100, 100, 0}, /* O'Chunks */
    {70, 60, 80, 80, 50, 100, 100, 70, 100, 80, 100, 90, 100, 100, 100, 0, 0, 100, 70, 100, 100, 0}, /* Mimi */
    {50, 40, 60, 70, 40, 100, 100, 50, 100, 60, 100, 80, 100, 90, 100, 0, 0, 100, 60, 100, 100, 0},  /* Dimentio */
    {70, 60, 70, 90, 70, 100, 100, 80, 100, 80, 100, 100, 100, 100, 100, 0, 0, 100, 80, 100, 100, 0}, /* Fracktail */
    {60, 50, 70, 80, 60, 100, 100, 70, 100, 70, 100, 90, 100, 100, 100, 0, 0, 100, 70, 100, 100, 0}, /* Francis */
    {60, 50, 60, 80, 50, 100, 100, 70, 100, 70, 100, 90, 100, 100, 100, 0, 0, 100, 70, 100, 100, 0}, /* Mr. L */
    {40, 30, 50, 60, 40, 100, 100, 0, 100, 50, 100, 80, 100, 90, 100, 0, 0, 100, 50, 100, 100, 0},   /* Bonechill */
    {30, 20, 40, 50, 30, 100, 100, 40, 100, 40, 100, 70, 100, 80, 100, 0, 0, 100, 40, 100, 100, 0},  /* Count Bleck */
};

static BattleUnitDefense sDef[3] = {{{0, 0, 0, 0, 0}}, {{1, 1, 1, 1, 1}}, {{2, 2, 2, 2, 2}}};
static BattleUnitDefenseAttr sDefAttr = {{0, 0, 0, 0, 0}};

/* pose tables: the statuses and the actions (battle_unit.h BattlePoseType) on each model's own animations, made as a
 * fight is (the stand, hurt, walk, run, talk picked by the rules above), ended by BTL_POSE_MAX */
#define POSE_ROWS 21
static PoseTableEntry sPoses[B_COUNT][2][POSE_ROWS];
static PoseTableEntry sPropPoses[B_COUNT][POSE_ROWS];

static void fillPoses(PoseTableEntry* t, const Model* m) {
    static const signed char kStand[] = {1, 2, 9, 5, 4, 3, BTL_POSE_NORMAL, 31, 50, 51, BTL_POSE_DANGER,
                                         BTL_POSE_STAY_DEFAULT};
    const char *s = pick(m, P_STAND), *d = pick(m, P_HURT), *w = pick(m, P_WALK), *r = pick(m, P_RUN),
               *tk = pick(m, P_TALK);
    int i, n = 0;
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
    const char* s = pick(m, P_STAND);
    t[0].poseType = BTL_POSE_NORMAL, t[0].poseName = s;
    t[1].poseType = BTL_POSE_STAY_DEFAULT, t[1].poseName = s;
    t[2].poseType = BTL_POSE_MAX, t[2].poseName = NULL;
}

static BattleDataEntry sData[] = {
    {48, btldefaultevt_Dummy},
    {0, NULL},
};

/* each boss's parts: 1 itself, 2 what it throws (hidden until thrown); its second form's part 1 */
static BattleUnitKindPart sParts[B_COUNT][2];
static BattleUnitKindPart sFormPart[B_COUNT][1];

/* a part's numbers from what's drawn: its model's box at its scale */
static void partFrom(BattleUnitKindPart* p, int num, const char* partName, const Model* m, int def,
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
    p->defense = &sDef[def < 0 ? 0 : def > 2 ? 2 : def];
    p->defenseAttr = &sDefAttr;
    p->attributes = PART_ATTR_MAIN | PART_ATTR_GUARD_COVER;
    p->poseTable = poses;
}

/* the chapter each boss waits after (defined with the tests' table below) */
static const signed char kAfter[B_COUNT];

/* --- the fight's C side --- */

static BattleUnit* selfUnit(EventEntry* event) {
    const s32 id = BattleTransID(event, BTL_UNIT_SELF);
    return id >= 0 ? BattleGetUnitPtr(_battleWorkPointer, id) : NULL;
}

static int bossOfUnit(const BattleUnit* u) {
    int b;
    for (b = 0; u != NULL && b < B_COUNT; b++) {
        if ((int)u->currentKind == kBoss[b].type) {
            return b;
        }
    }
    return -1;
}

/* its HP as a share of its maximum, in percent (the same whatever a rule made of its numbers) */
static int hpShare(const BattleUnit* u) {
    return u != NULL && u->maxHp > 0 ? u->currentHp * 100 / u->maxHp : 100;
}

/* the moves (the scripts below by these) */
enum {
    M_NONE,
    M_CHARGE, M_BLOCK, M_BOUNCE, M_PUMP,                          /* O'Chunks */
    M_RAIN, M_KICK, M_MIMICRY, M_TRUE, M_FLURRY, M_SPIN, M_STORM, /* Mimi */
    M_BOX, M_BARRAGE, M_SNAP, M_CIAO, M_BURST,                    /* Dimentio */
    M_CHOMP, M_SWEEP, M_POUND,                                    /* Fracktail */
    M_TONGUE, M_CBOMB, M_CAMO, M_RAGE,                            /* Francis */
    M_MJUMP, M_MHAMMER, M_MSPIN, M_GREEN, M_MOCK,                 /* Mr. L */
    M_BROBOT, M_PUNCH, M_MISSILES, M_BSTOMP,                      /* Brobot */
    M_BREATH, M_SHARD, M_CLAW, M_GATHER, M_BLIZZARD,              /* Bonechill */
    M_ORB, M_WAVE, M_CURSE, M_CHAOS, M_VBURST,                    /* Count Bleck */
    M_MKJUMP,                                                     /* Mr. L's Spin Jump (after the rest: their numbers kept) */
    M_EJECT, M_LPUNCH, M_LCUTTER, M_LMISSILES, M_LSLAM,           /* Brobot L-type (his rematch) */
};

/* tests (the move sweep, spmb_sweep_*): $TTYD_SPMB_SWEEP=1 plays each of the boss's moves in turn (kSweep), its
 * second form's after the change, held at 60% of its HP or more (spmbDamagePre) until each has been played; then it
 * fights as it would. With it, three stills of each move: "spmbsheet_<boss>_m<N>_<a wind-up | b release | c hit>"
 * (N its place in kSweep), each logged "[spmb] sheet: <boss> move N <phase> in F" (evt_spmb_ph, timed by each move's
 * own script; tools/port/boss_sheet.py makes the contact sheets). */
#define SWEEP_MAX 10
static const signed char kSweep[B_COUNT][SWEEP_MAX] = {
    {M_CHARGE, M_BLOCK, M_BOUNCE, M_PUMP},
    {M_RAIN, M_KICK, M_MIMICRY, M_TRUE, M_FLURRY, M_SPIN, M_STORM},
    {M_BOX, M_BARRAGE, M_SNAP, M_CIAO, M_BURST},
    {M_CHOMP, M_SWEEP, M_POUND},
    {M_TONGUE, M_CBOMB, M_CAMO, M_RAGE},
    {M_MJUMP, M_MHAMMER, M_MSPIN, M_MKJUMP, M_GREEN, M_MOCK, M_BROBOT, M_PUNCH, M_MISSILES, M_BSTOMP},
    {M_BREATH, M_SHARD, M_CLAW, M_GATHER, M_BLIZZARD},
    {M_ORB, M_WAVE, M_CURSE, M_CHAOS, M_VBURST},
};
/* Mr. L's rematch's: the L-type's, its break, then his own (one more each) */
static const signed char kSweepL[SWEEP_MAX] = {M_LPUNCH, M_LCUTTER, M_LMISSILES, M_LSLAM, M_EJECT,
                                               M_MJUMP,  M_MHAMMER, M_MKJUMP,    M_MSPIN, M_GREEN};
static signed char sSweepAt[B_COUNT];
static int sSheetMove, sSheetBoss = -1;
static unsigned int sSheetDone[B_COUNT][3];

static const signed char* sweepList(int b) {
    return rematchOn(b) ? kSweepL : kSweep[b];
}

static int sweepOn(void) {
    static int sSweep = -1;
    if (sSweep < 0) {
        const char* v = getenv("TTYD_SPMB_SWEEP");
        sSweep = v == NULL ? 0 : v[0] == '1' ? 1 : strcmp(v, "hammer") == 0 ? 2 : 0;
    }
    return sSweep;
}

/* the sweep still holds the boss up (moves of its list not played yet); $TTYD_SPMB_SWEEP=hammer: Mr. L's Hammer and
 * Spin Hammer only (mrl_hammer_film) */
static int sweepHold(int b) {
    if (sweepOn() == 2 && b == B_MRL && !sRematch) {
        if (sSweepAt[b] < 1) {
            sSweepAt[b] = 1;
        }
        return sSweepAt[b] < 3;
    }
    return sweepOn() && bossOk(b) && sSweepAt[b] < SWEEP_MAX && sweepList(b)[sSweepAt[b]] != 0;
}

void portShotRequestIn(const char* name, int frames); /* shot_aurora.c */

/* in: the phase (0 wind-up, 1 release, 2 hit), the frames from now: that still of the move being played (once) */
USER_FUNC(evt_spmb_ph) {
    static const char* const kPhase[] = {"a_windup", "b_release", "c_hit"};
    static const char* const kWho[B_COUNT] = {"ochunks", "mimi", "dimentio", "fracktail",
                                              "francis", "mrl", "bonechill", "bleck"};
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
    if (!sweepOn() || !bossOk(b) || ph < 0 || ph > 2 || sSheetMove <= 0 || sSheetMove > SWEEP_MAX ||
        (sSheetDone[b][ph] & (1u << sSheetMove))) {
        return EVT_RETURN_DONE;
    }
    sSheetDone[b][ph] |= 1u << sSheetMove;
    snprintf(name, sizeof(name), "spmbsheet_%s_m%d_%s", rematchOn(b) ? "ltype" : kWho[b], sSheetMove, kPhase[ph]);
    portShotRequestIn(name, frames < 1 ? 1 : frames);
    printf("[spmb] sheet: %s move %d %s in %d\n", kBoss[b].english, sSheetMove, kPhase[ph], frames);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the move being played (its look, evt_spmb_look) */
static int sLookMove;

/* the look of each move in flight (port/include/port/boss_looks.h): what travels between its wind-up and its hit,
 * where its own script shows nothing there (the sweep's stills: a breath, a wave, a quake, a magic shot with no
 * model of its own) */
static int lookOf(int move) {
    switch (move) {
        case M_BOUNCE: return BOSS_LOOK_QUAKE;
        case M_STORM: return BOSS_LOOK_COINS;
        case M_BURST: return BOSS_LOOK_BLAST;
        case M_SWEEP: return BOSS_LOOK_SWEEP;
        case M_POUND: return BOSS_LOOK_QUAKE;
        case M_BSTOMP: return BOSS_LOOK_QUAKE;
        case M_LSLAM: return BOSS_LOOK_QUAKE;
        case M_GREEN: return BOSS_LOOK_GREEN_FLAME;
        case M_BREATH: return BOSS_LOOK_ICE_BREATH;
        case M_BLIZZARD: return BOSS_LOOK_SNOW;
        case M_ORB: return BOSS_LOOK_DARK_ORB;
        case M_CURSE: return BOSS_LOOK_DARK_ORB;
        case M_WAVE: return BOSS_LOOK_DARK_WAVE;
        case M_VBURST: return BOSS_LOOK_DARK_WAVE;
        default: return BOSS_LOOK_NONE;
    }
}

/* in: the target (-1: everyone), 1 for a throw with no model of its own (its look, else a ball of magic): the move's
 * look as it lets go */
USER_FUNC(evt_spmb_look) {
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

/* Mr. L's own move (before Brobot): every fourth turn Green Thunder; else the move Mario last used on him, as he
 * used it (Doopliss's four, unit_faker_mario.c): a plain jump his Mirror Jump, a jump that cost FP his Spin Jump, a
 * plain hammer his Hammer, a hammer that cost FP his Spin Hammer (the player chooses what comes, and knows its
 * beat); a turn nobody attacked him, his mock (every third turn at most); else one of the four. *line: 2 his copy
 * line first, 3 his mock line (each once a fight, never over another line) */
static int mirrorPick(BattleUnit* u, int turn, int cool, int* line) {
    const int seen = sMarioMove, attacked = sAttacked;
    const int kind = seen & ~SEEN_SPECIAL, special = (seen & SEEN_SPECIAL) != 0;
    int move;
    sMarioMove = SEEN_NONE;
    sAttacked = 0;
    if (turn % 4 == 0) {
        move = M_GREEN;
    } else if (kind == SEEN_JUMP || kind == SEEN_HAMMER) {
        move = kind == SEEN_JUMP ? (special ? M_MKJUMP : M_MJUMP) : (special ? M_MSPIN : M_MHAMMER);
        if (!(sMirrorSaid & 1) && *line == 0) {
            sMirrorSaid |= 1;
            *line = 2;
        }
        printf("[spmb] Mr. L copies Mario's %s%s: his %s\n", kind == SEEN_JUMP ? "jump" : "hammer",
               special ? " (one that cost FP)" : "",
               move == M_MJUMP ? "Mirror Jump" : move == M_MKJUMP ? "Spin Jump" : move == M_MSPIN ? "Spin Hammer"
                                                                                                 : "Hammer");
    } else if (!attacked && turn >= 2 && cool <= 0) {
        move = M_MOCK;
        u->work[UW_COOL] = 3;
        if (!(sMirrorSaid & 2) && *line == 0) {
            sMirrorSaid |= 2;
            *line = 3;
        }
    } else {
        const int r = rand() % 100;
        move = r < 30 ? M_MJUMP : r < 50 ? M_MKJUMP : r < 80 ? M_MHAMMER : M_MSPIN;
    }
    return move;
}

/* Mr. L's rematch: Brobot L-type's moves (UW_FORM 1) until half its HP, then the robot breaks (M_EJECT) and he fights
 * on foot (UW_FORM 2) as in his first fight */
static int ltypePick(BattleUnit* u, int turn, int cool, int half, int* line) {
    int r;
    if (u->work[UW_FORM] == 1 && half) {
        u->work[UW_FORM] = 2;
        *line = 0; /* (its break says its own line: ltype_eject) */
        return M_EJECT;
    }
    if (u->work[UW_FORM] == 2) {
        return mirrorPick(u, turn, cool, line);
    }
    if (turn % 3 == 0) {
        return M_LSLAM;
    }
    r = rand() % 100;
    return r < 35 ? M_LPUNCH : r < 65 ? M_LCUTTER : M_LMISSILES;
}

/* in: the boss; out: its move this turn, 1 when its half-HP line is said first. Its turn counter, cooldown, phase,
 * form and armed move are its unit work (UW_*), kept here. A second move in the same turn (Fracktail's Rampage)
 * isn't a turn of its own. */
USER_FUNC(evt_spmb_pick) {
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
    if (u->work[UW_EXTRA] == 0) {
        u->work[UW_TURN]++;
        if (u->work[UW_COOL] > 0) {
            u->work[UW_COOL]--;
        }
    }
    turn = (int)u->work[UW_TURN];
    cool = (int)u->work[UW_COOL];
    half = hpShare(u) <= 50;
    if (half && u->work[UW_PHASE] == 0) {
        u->work[UW_PHASE] = 1;
        line = 1;
    }
    formOk = hasModel(b, MD_FORM);
    switch (b) {
        case B_OCHUNKS:
            if (u->work[UW_ARMED]) {
                u->work[UW_ARMED] = 0;
                move = M_CHARGE; /* (his Charge spent on it) */
            } else if (half && cool <= 0) {
                move = M_PUMP;
                u->work[UW_COOL] = 4;
                u->work[UW_ARMED] = 1;
            } else if (turn % 3 == 0) {
                move = M_BOUNCE;
            } else {
                move = chance(55) ? M_CHARGE : M_BLOCK;
            }
            break;
        case B_MIMI:
            /* (her true form's moves need its model: without it she keeps her first form's, its line said) */
            if (half && u->work[UW_FORM] == 0) {
                move = M_TRUE;
                u->work[UW_FORM] = 1;
            } else if (u->work[UW_FORM] != 0 && formOk) {
                move = turn % 3 == 0 ? M_STORM : chance(50) ? M_FLURRY : M_SPIN;
            } else if (turn >= 2 && cool <= 0) {
                move = M_MIMICRY;
                u->work[UW_COOL] = 4;
            } else {
                move = chance(50) ? M_RAIN : M_KICK;
            }
            break;
        case B_DIMENTIO:
            if (u->work[UW_ARMED]) {
                u->work[UW_ARMED] = 0;
                move = M_BURST;
            } else if (half && cool <= 0) {
                move = M_CIAO;
                u->work[UW_COOL] = 4;
                u->work[UW_ARMED] = 1;
            } else if (turn % 4 == 0) {
                move = M_SNAP;
            } else {
                move = chance(50) ? M_BOX : M_BARRAGE;
            }
            break;
        case B_FRACKTAIL:
            move = turn % 3 == 0 && u->work[UW_EXTRA] == 0 ? M_POUND : chance(55) ? M_CHOMP : M_SWEEP;
            break;
        case B_FRANCIS:
            if (half && u->work[UW_ARMED] == 0) {
                move = M_RAGE; /* (once) */
                u->work[UW_ARMED] = 1;
            } else if (turn >= 2 && cool <= 0) {
                move = M_CAMO;
                u->work[UW_COOL] = 4;
            } else {
                move = chance(55) ? M_TONGUE : M_CBOMB;
            }
            break;
        case B_MRL:
            if (rematchOn(b)) {
                move = ltypePick(u, turn, cool, half, &line);
            } else if (half && u->work[UW_FORM] == 0) {
                move = M_BROBOT;
                u->work[UW_FORM] = 1;
            } else if (u->work[UW_FORM] != 0 && formOk) {
                move = turn % 3 == 0 ? M_BSTOMP : chance(50) ? M_PUNCH : M_MISSILES;
            } else {
                move = mirrorPick(u, turn, cool, &line);
            }
            break;
        case B_BONECHILL:
            if (u->work[UW_ARMED]) {
                u->work[UW_ARMED] = 0;
                move = M_BLIZZARD;
            } else if (half && cool <= 0) {
                move = M_GATHER;
                u->work[UW_COOL] = 4;
                u->work[UW_ARMED] = 1;
            } else if (turn % 3 == 0) {
                move = M_BREATH;
            } else {
                move = chance(50) ? M_SHARD : M_CLAW;
            }
            break;
        default: /* Count Bleck */
            if (u->work[UW_ARMED]) {
                u->work[UW_ARMED] = 0;
                move = M_VBURST;
            } else if (half && cool <= 0) {
                move = M_CHAOS;
                u->work[UW_COOL] = 3;
                u->work[UW_ARMED] = 1;
            } else if (turn % 4 == 0) {
                move = M_CURSE;
            } else {
                move = chance(50) ? M_ORB : M_WAVE;
            }
            break;
    }
    if (sweepHold(b)) {
        /* (tests: the move sweep's next; a form's change sets its form, an armed move's follow-up comes next) */
        move = sweepList(b)[sSweepAt[b]++];
        u->work[UW_ARMED] = 0;
        if (move == M_TRUE || move == M_BROBOT) {
            u->work[UW_FORM] = 1;
            u->work[UW_PHASE] = 1;
            line = 1; /* (a form's change says its half-HP line: spmb_form's, ssb_form's say) */
        } else if (move == M_EJECT) {
            u->work[UW_FORM] = 2;
            u->work[UW_PHASE] = 1;
        }
        printf("[spmb] sweep: %s plays move %d (%d of the sweep)\n", kBoss[b].english, move, sSweepAt[b]);
    }
    if (sweepOn()) {
        int k;
        sSheetBoss = b;
        for (k = 0; k < SWEEP_MAX && sweepList(b)[k] != move; k++) {
        }
        sSheetMove = k < SWEEP_MAX ? k + 1 : 0;
        if (sSheetMove > 0) {
            portBossFxBegin("spm", kBoss[b].english, sSheetMove, u); /* (tests: its state checks) */
        }
    }
    sLookMove = move;
    printf("[spmb] %s's turn %d%s (HP %d%%): move %d%s\n", kBoss[b].english, turn,
           u->work[UW_EXTRA] ? ", its second move" : "", hpShare(u), move,
           line == 1 ? ", its half-HP line first" : line == 2 ? ", its copy line first" : line == 3 ? ", its mock line first" : "");
    fflush(stdout);
    evtSetValue(event, args[1], move);
    evtSetValue(event, args[2], line);
    return EVT_RETURN_DONE;
}

/* in: the boss; out: what follows its move: 0 nothing, 1 another move (Fracktail's Rampage), 2 the void's pull (Count
 * Bleck's phase) */
USER_FUNC(evt_spmb_again) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    BattleUnit* u = selfUnit(event);
    int next = 0;
    (void)isFirstCall;
    if (u != NULL && u->work[UW_PHASE] != 0 && u->currentHp > 0) {
        if (b == B_FRACKTAIL) {
            next = u->work[UW_EXTRA] == 0;
            u->work[UW_EXTRA] = next;
        } else if (b == B_BLECK) {
            next = 2;
        }
    } else if (u != NULL) {
        u->work[UW_EXTRA] = 0;
    }
    evtSetValue(event, args[1], next);
    return EVT_RETURN_DONE;
}

/* The disc's sounds a move started: some play until stopped (Mimi's steps SFX_BS_MONELA_STEP1 and her roll
 * SFX_BS_MONELA_TRANS_ROLL1 loop; Fracktail's and O'Chunks' sequences idle in a loop) and nothing stopped them.
 * Left on, each move added another: Mimi's fight ran at full scale, clipped, for half
 * a minute (the audio oracle's aoracle_sfx_spm_* rows). A loop asked for again while it plays starts over (one at a
 * time), and every one still going is stopped at the move's end (evt_spmb_sfx_end), a long one-shot faded. */
#define MOVE_SFX 16
static struct {
    const char* label;
    int handle;
    unsigned at; /* the retrace it started on */
} sMoveSfx[MOVE_SFX];

/* in: its SPM sound's label, the TTYD stand-in (either 0) */
USER_FUNC(evt_spmb_sfx) {
    EvtWord* args = event->args;
    const char* spm = (const char*)evtGetValue(event, args[0]);
    const char* ttyd = (const char*)evtGetValue(event, args[1]);
    const unsigned now = gp != NULL ? gp->retraceCount : 0;
    int h, k, slot = -1;
    (void)isFirstCall;
    for (k = 0; k < MOVE_SFX; k++) {
        if (sMoveSfx[k].handle != 0 && !portSpmSfxPlaying(sMoveSfx[k].handle)) {
            sMoveSfx[k].handle = 0; /* (over) */
        }
        /* (not one started this frame or the last: a blow on everyone asks once per target, a frame apart, and
         * the sound library plays those once; stopping it here left the second ask the stopped one: silence) */
        if (sMoveSfx[k].handle != 0 && spm != NULL && sMoveSfx[k].label != NULL &&
            strcmp(sMoveSfx[k].label, spm) == 0 && now - sMoveSfx[k].at > 2 && portSpmSfxLoops(sMoveSfx[k].handle)) {
            portSpmSfxStop(sMoveSfx[k].handle);
            sMoveSfx[k].handle = 0;
        }
        if (sMoveSfx[k].handle == 0 && slot < 0) {
            slot = k;
        }
    }
    h = pixlSfx(spm, ttyd);
    for (k = 0; k < MOVE_SFX && h > 0; k++) {
        if (sMoveSfx[k].handle == h) {
            h = 0; /* (the one already kept: asked again within two frames) */
        }
    }
    if (h > 0 && slot >= 0 && spm != NULL && portSpmSfxPlaying(h)) {
        sMoveSfx[slot].label = spm;
        sMoveSfx[slot].handle = h;
        sMoveSfx[slot].at = now;
    }
    return EVT_RETURN_DONE;
}

/* the move is over: its disc sounds that play until stopped are stopped (a 10 ms fade), and a long one still
 * sounding fades out over SFX_TAIL_MS (Count Bleck's void swallow, SFX_BS_ZIGEN_ANKOKU_SWALLOW1, swells for 4.5 s:
 * its own game ends it with the swallow; here the pull is over in under a second, and the swell went on loud
 * under the next turn's hits) */
#define SFX_TAIL_MS 250
USER_FUNC(evt_spmb_sfx_end) {
    int k, n = 0, m = 0;
    (void)event;
    (void)isFirstCall;
    for (k = 0; k < MOVE_SFX; k++) {
        if (sMoveSfx[k].handle != 0 && portSpmSfxLoops(sMoveSfx[k].handle)) {
            portSpmSfxStop(sMoveSfx[k].handle);
            n++;
        } else if (sMoveSfx[k].handle != 0 && portSpmSfxPlaying(sMoveSfx[k].handle)) {
            portSpmSfxFadeOut(sMoveSfx[k].handle, SFX_TAIL_MS);
            m++;
        }
        sMoveSfx[k].handle = 0;
    }
    if (n + m > 0) {
        printf("[spmb] move over: %d looping sounds stopped, %d still sounding faded\n", n, m);
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* in: a pose's codes ("A1b|A1"); out: the name the boss's model (in the form it's drawn in) has for it */
USER_FUNC(evt_spmb_anim) {
    EvtWord* args = event->args;
    const char* prefs = (const char*)evtGetValue(event, args[0]);
    BattleUnit* u = selfUnit(event);
    const int b = bossOfUnit(u);
    (void)isFirstCall;
    evtSetValue(event, args[1],
                (EvtWord)(bossOk(b) ? poseFor(b, (int)u->work[UW_DRAWN], prefs != NULL ? prefs : P_STAND) : "S_1"));
    return EVT_RETURN_DONE;
}

/* the unit of the script's word (LW(3): its target), NULL none */
static BattleUnit* unitOfWord(EventEntry* event, EvtWord w) {
    const int id = evtGetValue(event, w);
    return id >= 0 && _battleWorkPointer != NULL ? BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, id))
                                                 : NULL;
}

/* the strike being played (evt_spmb_strike): read from its model's joints as drawn (boss_tells.h) */
static BossStrike sStrike;

/* in: the strike's kind (BOSS_STRIKE_*), the most frames it is waited for; LW(3) its target. Its pose already on (its
 * strike's animation from its start), done on the frame the model touches the target (TTYD hits, and judges the
 * guard, on the attacker's touch), else when its animation has played once through or the frames are up */
/* a strike its model's own pose can't carry onto the target (a tongue the game's own code stretched, long legs that
 * stab where it stands): it lunges in with it, its unit carried forward faster each frame (up to DASH_MAX) until it
 * touches, as TTYD's own lunges run their unit into the target */
#define DASH_MAX 110.0f
static int dashes(const BattleWeapon* w) {
    return w == &sTongueLash || w == &sLegFlurry || w == &sHeadSpin;
}

USER_FUNC(evt_spmb_strike) {
    EvtWord* args = event->args;
    BattleUnit* self = selfUnit(event);
    const BattleUnit* target = unitOfWord(event, LW(3));
    const int b = bossOfUnit(self);
    const AnimationPose* pose = self != NULL && self->parts != NULL ? animPoseGetAnimPosePtr(self->parts->poseId)
                                                                     : NULL;
    const int dash = sStrike.kind == BOSS_STRIKE_LUNGE && dashes((const BattleWeapon*)evtGetValue(event, LW(9))) && target != NULL;
    if (!isFirstCall && dash && self != NULL && (int)event->userWork[3] < (int)(DASH_MAX * 10.0f)) {
        /* (its lunge: 3, 5, 7 ... a frame, to 11) */
        const float done = (float)(int)event->userWork[3] / 10.0f;
        float step = 3.0f + 2.0f * (float)sStrike.frames;
        step = step > 11.0f ? 11.0f : step;
        step = done + step > DASH_MAX ? DASH_MAX - done : step;
        self->position.x += sStrike.dir * step;
        event->userWork[3] = (EvtWord)(int)((done + step) * 10.0f);
    }
    if (isFirstCall) {
        event->userWork[3] = 0;
        portBossTellsTrack(self);
        portBossStrikeBegin(&sStrike, self, target, evtGetValue(event, args[0]));
        portBossFxStrike(self, sStrike.kind);
        event->userWork[0] = 0;
        event->userWork[1] = (EvtWord)-1; /* (its frame read from its first drawn frame on) */
        event->userWork[2] = 0;
        return EVT_RETURN_BLOCK;
    }
    if (portBossStrikeContact(&sStrike, self, target)) {
        printf("[spmb] %s: move %d touches on frame %d of its strike\n", bossOk(b) ? kBoss[b].english : "?",
               sLookMove, sStrike.frames);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    {
        const int now = pose != NULL ? (int)(pose->localFrame * 100.0f) : 0;
        const int looped = sStrike.frames > 2 && (int)event->userWork[1] >= 0 && now < (int)event->userWork[1];
        /* (one that doesn't loop: held on its last frame three frames running) */
        event->userWork[2] = (EvtWord)(sStrike.frames > 2 && now == (int)event->userWork[1] ? (int)event->userWork[2] + 1 : 0);
        event->userWork[1] = (EvtWord)now;
        /* (a lunge carried in: to its touch, or its whole way) */
        const int carried = dash && (int)event->userWork[3] < (int)(DASH_MAX * 10.0f);
        if ((!carried && (looped || (int)event->userWork[2] >= 3)) || sStrike.frames >= evtGetValue(event, args[1])) {
            printf("[spmb] %s: move %d: no touch read, hit on frame %d of its strike%s\n",
                   bossOk(b) ? kBoss[b].english : "?", sLookMove, sStrike.frames, looped ? " (its animation's end)" : "");
            fflush(stdout);
            return EVT_RETURN_DONE;
        }
    }
    return EVT_RETURN_BLOCK;
}

/* in: a kind (BOSS_STRIKE_*): the move's strike begins here (tests: bossfx_check.h's tell) */
/* the stage shaken by its move on everyone: what's seen (tests: bossfx_check.h's tell) */
USER_FUNC(evt_spmb_fx_seen) {
    (void)isFirstCall;
    portBossFxSeen(selfUnit(event));
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_spmb_fx_strike) {
    (void)isFirstCall;
    portBossFxStrike(selfUnit(event), evtGetValue(event, event->args[0]));
    return EVT_RETURN_DONE;
}

/* in: the weapon; out: the strike's kind (a jump onto its target: BOSS_STRIKE_STOMP, else BOSS_STRIKE_LUNGE) */
/* Fracktail's Chomp: a bite on its own neck (boss_tells.h's portBossBitePlan) */
#define STRIKE_BITE 7
static float sBiteDeg;

/* in: the weapon, its target; in/out: the strike's kind, STRIKE_BITE if it bites with its neck (a plan that brings its
 * head down onto the target: boss_tells.h), else as it was; out: where it stands for the bite. Its head is read as
 * drawn, so it waits up to a few frames for a draw */
USER_FUNC(evt_spmb_bites) {
    const BattleWeapon* w = (const BattleWeapon*)evtGetValue(event, event->args[0]);
    BattleUnit* self = selfUnit(event);
    const BattleUnit* target = unitOfWord(event, event->args[1]);
    float x = 0.0f, deg = 0.0f;
    if (isFirstCall) {
        event->userWork[0] = 0;
    }
    portBossTellsTrack(self);
    if (w != &sChomp || bossOfUnit(self) != B_FRACKTAIL) {
        return EVT_RETURN_DONE;
    }
    if (portBossBitePlan(self, target, &x, &deg)) {
        sBiteDeg = deg;
        evtSetValue(event, event->args[2], STRIKE_BITE);
        evtSetValue(event, event->args[3], (EvtWord)(int)x);
        return EVT_RETURN_DONE;
    }
    event->userWork[0] = (EvtWord)((int)event->userWork[0] + 1);
    return (int)event->userWork[0] >= 4 ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

/* in: the frames the bite takes at most; LW(3) its target. Its neck bent down, faster as it goes (a strike), done on
 * the frame its head touches the target (TTYD hits on the touch), or at its full bend */
USER_FUNC(evt_spmb_bite) {
    BattleUnit* self = selfUnit(event);
    const BattleUnit* target = unitOfWord(event, LW(3));
    const int frames = evtGetValue(event, event->args[0]);
    const int b = bossOfUnit(self);
    int f;
    if (isFirstCall) {
        portBossTellsTrack(self);
        portBossStrikeBegin(&sStrike, self, target, BOSS_STRIKE_LUNGE);
        portBossFxStrike(self, BOSS_STRIKE_LUNGE);
        event->userWork[0] = 0;
    }
    f = (int)event->userWork[0] + 1;
    event->userWork[0] = (EvtWord)f;
    if (sBiteDeg == 0.0f) {
        return EVT_RETURN_DONE;
    }
    {
        const float t = f >= frames ? 1.0f : (float)f / (float)frames;
        portBossBend(self, sBiteDeg * t * t); /* (eased in: the head gathers speed as it comes down) */
    }
    if (f > 1 && portBossStrikeContact(&sStrike, self, target)) {
        printf("[spmb] %s: its bite touches on frame %d (game frame %u)\n", bossOk(b) ? kBoss[b].english : "?", f,
               (unsigned)gp->retraceCount);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    if (f >= frames + 1) {
        printf("[spmb] %s: its bite at its full bend on frame %d\n", bossOk(b) ? kBoss[b].english : "?", f);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

/* in: frames: its neck back up from where the bite left it */
USER_FUNC(evt_spmb_unbite) {
    BattleUnit* self = selfUnit(event);
    const int frames = evtGetValue(event, event->args[0]);
    int f;
    if (isFirstCall) {
        event->userWork[0] = 0;
        event->userWork[1] = (EvtWord)(int)(portBossBendNow(self) * 100.0f);
        if ((int)event->userWork[1] == 0) {
            return EVT_RETURN_DONE; /* (not bent: not a bite) */
        }
    }
    f = (int)event->userWork[0] + 1;
    event->userWork[0] = (EvtWord)f;
    if (f > 8) {
        /* (after 8 frames on the target: back up, easing out) */
        const float from = (float)(int)event->userWork[1] / 100.0f;
        const float t = f - 8 >= frames ? 1.0f : (float)(f - 8) / (float)frames;
        portBossBend(self, from * (1.0f - t) * (1.0f - t));
    }
    return f >= frames + 8 ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

USER_FUNC(evt_spmb_kind) {
    const BattleWeapon* w = (const BattleWeapon*)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1],
                w != NULL && (w->targetPropertyFlags & TARGET_PROP_JUMPLIKE) ? BOSS_STRIKE_STOMP : BOSS_STRIKE_LUNGE);
    return EVT_RETURN_DONE;
}

/* in: the target; out: x where it stands to lunge at it (boss_tells.h) */
USER_FUNC(evt_spmb_standoff) {
    BattleUnit* self = selfUnit(event);
    (void)isFirstCall;
    portBossTellsTrack(self);
    evtSetValue(event, event->args[1], (EvtWord)(int)portBossStandOff(self, unitOfWord(event, event->args[0])));
    return EVT_RETURN_DONE;
}

/* The camera on the whole stage for a move on everyone or a jump (as TTYD's big bosses: Hooktail's and Bowser's
 * stomps and breaths), in: 2 from further back and higher, for what leaps out of the stage's frame; the target (2:
 * the middle between it and the boss) */
/* out: 1 it reaches above a close two-shot (portBossTall) */
USER_FUNC(evt_spmb_tall) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portBossTall(selfUnit(event)));
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_spmb_cam) {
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
USER_FUNC(evt_spmb_all) {
    (void)isFirstCall;
    sAllHits = evtGetValue(event, event->args[0]);
    sAllJudged = 0;
    portBattleGuardSoundOnce(sAllHits); /* (one clank and Nice for the party, as the one judgement) */
    return EVT_RETURN_DONE;
}

/* btlevtcmd_ResultACDefence on (LW(3), LW(9)), once in an attack on everyone; HP kept for the hit's log line */
static int sHpBefore;
USER_FUNC(evt_spmb_guard) {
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
USER_FUNC(evt_spmb_hit_log) {
    BattleUnit* self = selfUnit(event);
    const BattleUnit* target = unitOfWord(event, event->args[0]);
    const int b = bossOfUnit(self);
    (void)isFirstCall;
    if (target != NULL) {
        printf("[spmb] %s: move %d hits kind %d for %d (HP %d -> %d, guard %d)\n", bossOk(b) ? kBoss[b].english : "?",
               sLookMove, (int)target->currentKind, sHpBefore - target->currentHp, sHpBefore, (int)target->currentHp,
               (int)BattleActionCommandGetDefenceResult());
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* out: the frames from an attack on everyone's strike to its hit (boss_looks.h portBossLookArrival) */
USER_FUNC(evt_spmb_look_land) {
    (void)isFirstCall;
    portBossLookLand(lookOf(sLookMove), selfUnit(event), NULL);
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_spmb_look_wait) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portBossLookArrival(lookOf(sLookMove)));
    return EVT_RETURN_DONE;
}

/* out: 1 if its second form's model is there (else it stays as it is) */
USER_FUNC(evt_spmb_has_form) {
    const int b = bossOfUnit(selfUnit(event));
    (void)isFirstCall;
    evtSetValue(event, event->args[0], hasModel(b, MD_FORM));
    return EVT_RETURN_DONE;
}

/* out: its second form's pose table and part */
USER_FUNC(evt_spmb_form_data) {
    const int b = bossOfUnit(selfUnit(event));
    (void)isFirstCall;
    evtSetValue(event, event->args[0], (EvtWord)(bossOk(b) ? sPoses[b][1] : NULL));
    evtSetValue(event, event->args[1], (EvtWord)(bossOk(b) ? sFormPart[b] : NULL));
    return EVT_RETURN_DONE;
}

/* its second form on its part 1, poses and part: btlevtcmd_AnimeSetPoseTable and btlevtcmd_ReplaceParts read their
 * pointers straight from the script's words (never a variable), so both are handed theirs here */
USER_FUNC(evt_spmb_form_parts) {
    const int b = bossOfUnit(selfUnit(event));
    EvtWord args[4] = {BTL_UNIT_SELF, 1, (EvtWord)(bossOk(b) ? sFormPart[b] : NULL), 1};
    EvtWord* const was = event->args;
    s32 r;
    if (bossOk(b)) {
        BattleUnitPart* const part = BattleGetUnitPartsPtr(BattleTransID(event, BTL_UNIT_SELF), 1);
        if (part != NULL) {
            part->poseTable = sPoses[b][1];
        }
    }
    event->args = args;
    r = btlevtcmd_ReplaceParts(event, isFirstCall);
    event->args = was;
    return r;
}

/* out: 1 if what it throws is drawn (its model there) */
USER_FUNC(evt_spmb_has_prop) {
    const int b = bossOfUnit(selfUnit(event));
    (void)isFirstCall;
    evtSetValue(event, event->args[0], hasModel(b, MD_PROP));
    return EVT_RETURN_DONE;
}

/* in/out: a height, raised to its hand's (two thirds of what's drawn) */
USER_FUNC(evt_spmb_lift) {
    BattleUnit* u = selfUnit(event);
    const int b = bossOfUnit(u);
    float lift = 30.0f;
    (void)isFirstCall;
    if (bossOk(b)) {
        const Model* m = drawnModel(b, (int)u->work[UW_DRAWN]);
        lift = (m->bb[4] - m->bb[1]) * m->scale * 0.66f;
        if (rematchOn(b) && u->work[UW_DRAWN]) {
            lift = (LTYPE_LIFT + (m->bb[4] - m->bb[1]) * 0.66f) * sLScale; /* (the L-type's body on its feet) */
        }
        if (lift < 12.0f) {
            lift = 12.0f;
        }
    }
    evtSetValue(event, event->args[0], evtGetValue(event, event->args[0]) + (int)lift);
    return EVT_RETURN_DONE;
}

/* in: the form drawn (0 its first, 1 its second, its part just replaced; -1 as the fight starts: Mr. L's rematch
 * in Brobot L-type, else its first): its size and its thrown thing's */
USER_FUNC(evt_spmb_setup) {
    int form = evtGetValue(event, event->args[0]);
    BattleUnit* u = selfUnit(event);
    const int b = bossOfUnit(u);
    (void)isFirstCall;
    if (bossOk(b)) {
        const Model* m;
        float scale;
        if (form < 0) {
            form = rematchOn(b);
            u->work[UW_FORM] = form;
        }
        m = drawnModel(b, form);
        scale = form && rematchOn(b) ? sLScale : m->scale;
        u->work[UW_DRAWN] = form && hasModel(b, MD_FORM);
        BtlUnit_SetBaseScale(u, scale, scale, scale);
        if (form && rematchOn(b)) {
            /* (its fists and feet: their own size over the robot's, LTYPE_LIMB) */
            int k;
            for (k = LP_HAND_F; k <= LP_FOOT_B; k++) {
                BattleUnitPart* p = BtlUnit_GetPartsPtr(u, k);
                if (p != NULL && p->kindPartParams->partNum == k) {
                    BtlUnit_SetPartsBaseScale(p, LTYPE_LIMB, LTYPE_LIMB, LTYPE_LIMB);
                }
            }
        }
        if (hasModel(b, MD_PROP)) {
            BattleUnitPart* p = BtlUnit_GetPartsPtr(u, 2);
            const float s = sModel[b][MD_PROP].scale;
            if (p != NULL) {
                BtlUnit_SetPartsBaseScale(p, s, s, s); /* (its own: PART_ATTR_IGNORE_UNIT_SCALE) */
            }
        }
        printf("[spmb] %s drawn %s at %.2f\n", kBoss[b].english,
               u->work[UW_DRAWN] && rematchOn(b) ? "in Brobot L-type"
               : u->work[UW_DRAWN]               ? "in its second form"
                                                 : "as itself",
               scale);
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* Mr. L's hammer: Play as Luigi's own battle Hammer (his M_H_1A@b wound up behind his head, M_H_1B@b held, M_H_1C@b
 * brought down), the very animations, frame for frame, on Mr. L's own model: the pack of ours his model is handed to
 * the game with (spm_models_pc.c, tools/port/mrl_pack.py) puts Luigi's hammer in his front glove and each frame of
 * Luigi's on his parts. He faces Mario, the left, as his model does; Luigi faces right: the swing is Luigi's mirrored.
 * Without the pack (a disc whose model isn't the one it fits) his own nearest poses, no hammer.
 * in: Luigi's animation; out: the pose to play */
USER_FUNC(evt_mrl_hammer) {
    EvtWord* args = event->args;
    const char* anim = (const char*)evtGetValue(event, args[0]);
    BattleUnit* u = selfUnit(event);
    const int b = bossOfUnit(u);
    const int packed = portSpmModelPacked(kBoss[B_MRL].model);
    const char* pose = anim;
    (void)isFirstCall;
    if (!packed || !bossOk(b)) {
        pose = bossOk(b) ? poseFor(b, (int)u->work[UW_DRAWN], strcmp(anim, "M_H_1C@b") == 0 ? "O5|L2|S1" : "P3|S1")
                         : "S_1";
    }
    evtSetValue(event, args[1], (EvtWord)pose);
    if (getenv("TTYD_MRL_HAMMER_SHOTS") != NULL) {
        /* (tests, mrl_hammer_film: each frame of the animation's first play shot, mrlham_<1A|1B|1C>_<frame>, for
           the side-by-side with Luigi's) */
        static unsigned char sShot[3];
        const int which = anim[5] - 'A', len = which == 0 ? 24 : which == 1 ? 6 : 10;
        int f;
        if (which >= 0 && which < 3 && !sShot[which]) {
            sShot[which] = 1;
            for (f = 0; f <= len; f++) {
                char shot[48];
                snprintf(shot, sizeof(shot), "mrlham_1%c_%02d", anim[5], f);
                portShotRequestIn(shot, f);
            }
        }
    }
    printf("[spmb] Mr. L's hammer: Luigi's %s%s\n", anim, packed ? "" : " (not on his model: his own pose)");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the facing check (tests: every frame of each of Mr. L's moves, his body facing Mario's side, the left; logged at the
 * move's end, "[spmb] facing: ...") */
static int sFaceFrames, sFaceAway;
static char sFaceAwayAnim[48];

static void mirrorFacing(void) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (!sMoveOn || sFighting != B_MRL || wp == NULL) {
        return;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u != NULL && u->alliance == 1 && bossOfUnit(u) == B_MRL) {
            const BattleUnitPart* p = BtlUnit_GetPartsPtr(u, 1);
            /* (the unit's own turn left out: the Spin Hammer's whirl spins him round on purpose) */
            float r = p != NULL ? p->rotation.y + p->baseRotation.y + u->baseRotation.y : 0.0f;
            const AnimTableEntry* a = p != NULL && p->poseId >= 0 ? animPoseGetCurrentAnim(p->poseId) : NULL;
            const char* name = a != NULL && a->name != NULL ? a->name : "";
            const size_t n = strlen(name);
            int left = u->faceDirection < 0;
            while (r < 0.0f) {
                r += 360.0f;
            }
            while (r >= 360.0f) {
                r -= 360.0f;
            }
            if (r > 90.0f && r < 270.0f) {
                left = !left;
            }
            if (n > 1 && name[n - 1] == 'R' && isalpha((unsigned char)name[n - 2]) && name[n - 3] != '_') {
                left = !left; /* (a Super Paper Mario "R" animation: his other side, facing right) */
            }
            sFaceFrames++;
            if (!left && sFaceAway++ == 0) {
                snprintf(sFaceAwayAnim, sizeof(sFaceAwayAnim), "%s", name);
            }
            return;
        }
    }
}

/* out: 1 once a fight, on Mr. L's first turn: his scan of Mario is due (mrl_scan) */
USER_FUNC(evt_mrl_scan_due) {
    BattleUnit* u = selfUnit(event);
    const int due = sFighting == B_MRL && !sScanned && u != NULL && bossOfUnit(u) == B_MRL && u->work[UW_FORM] == 0;
    (void)isFirstCall;
    if (due) {
        sScanned = 1;
    }
    evtSetValue(event, event->args[0], due);
    return EVT_RETURN_DONE;
}

/* Doopliss's scanning beam (unit_boss_rampell.c eff_scanning) over Mario, where Doopliss puts it, at his size */
USER_FUNC(evt_mrl_scan) {
    BattleUnit* mario = _battleWorkPointer != NULL
                            ? BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, BTL_UNIT_MARIO))
                            : NULL;
    (void)isFirstCall;
    if (mario != NULL) {
        EffectEntry* eff = effScanningEntry(0, mario->position.x + 3.0f, mario->position.y - 5.0f,
                                            mario->position.z + 5.0f);
        if (eff != NULL && eff->userdata != NULL) {
            ((effScanningData*)eff->userdata)->scale = mario->sizeMultiplier;
        }
        printf("[spmb] Mr. L scans Mario, as Doopliss copies him (the scanning beam: %s)\n",
               eff != NULL ? "on" : "none");
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* in: 1 a move of Mr. L's begins, 0 it's over */
USER_FUNC(evt_mrl_move) {
    const int on = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (sFighting != B_MRL) {
        return EVT_RETURN_DONE;
    }
    if (on) {
        sFaceFrames = sFaceAway = 0;
        sFaceAwayAnim[0] = '\0';
    } else if (sFaceFrames > 0) {
        if (sFaceAway == 0) {
            printf("[spmb] facing: Mr. L move %d faced Mario all %d frames\n", sLookMove, sFaceFrames);
        } else {
            printf("[spmb] facing: Mr. L move %d AWAY %d of %d frames (first in %s)\n", sLookMove, sFaceAway,
                   sFaceFrames, sFaceAwayAnim);
        }
        fflush(stdout);
    }
    sMoveOn = on;
    return EVT_RETURN_DONE;
}


/* the L-type's unit while it's drawn as the robot, NULL none */
static BattleUnit* ltypeUnit(void) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (!sRematch || sFighting != B_MRL || wp == NULL) {
        return NULL;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u != NULL && u->alliance == 1 && bossOfUnit(u) == B_MRL) {
            return u->work[UW_DRAWN] ? u : NULL;
        }
    }
    return NULL;
}

static int hasAnim(const Model* m, const char* name) {
    int i;
    for (i = 0; name != NULL && i < m->count; i++) {
        if (strcmp(m->names + (size_t)i * ANIM_NAME, name) == 0) {
            return 1;
        }
    }
    return 0;
}

/* each frame (frameHook): its fists and feet play what its body plays, by the same name (the disc animates the
 * parts together: A_1B, W_1A, D_1... on each), else their stand */
static void ltypeLimbs(void) {
    BattleUnit* u = ltypeUnit();
    const BattleUnitPart* body = u != NULL ? BtlUnit_GetPartsPtr(u, LP_BODY) : NULL;
    const AnimTableEntry* a = body != NULL && body->poseId >= 0 ? animPoseGetCurrentAnim(body->poseId) : NULL;
    const char* want = a != NULL ? a->name : NULL;
    int p;
    if (body == NULL) {
        return;
    }
    for (p = LP_HAND_F; p <= LP_FOOT_B; p++) {
        BattleUnitPart* limb = BtlUnit_GetPartsPtr(u, p);
        const Model* m = &sModel[B_MRL][p <= LP_HAND_B ? MD_HAND : MD_FOOT];
        const AnimTableEntry* now;
        const char* name;
        if (limb == NULL || limb->kindPartParams->partNum != p || limb->poseId < 0) {
            continue;
        }
        name = hasAnim(m, want) ? want : standOf(m);
        now = animPoseGetCurrentAnim(limb->poseId);
        if (now == NULL || now->name == NULL || strcmp(now->name, name) != 0) {
            BtlUnit_SetAnim(limb, name);
        }
    }
}

/* from its body's place to its face: the front of its head, where the mustache sits */
static void ltypeFace(const BattleUnit* u, f32* x, f32* y, f32* z) {
    *x += 30.0f * sLScale * (u->faceDirection < 0 ? -1.0f : 1.0f);
    *y += 50.0f * sLScale;
    *z += 10.0f;
}

/* in: a part of the L-type; out: where it is on the stage */
USER_FUNC(evt_ltype_part_pos) {
    EvtWord* args = event->args;
    BattleUnit* u = selfUnit(event);
    BattleUnitPart* p = u != NULL ? BtlUnit_GetPartsPtr(u, evtGetValue(event, args[0])) : NULL;
    f32 x = 0.0f, y = 0.0f, z = 0.0f;
    (void)isFirstCall;
    if (p != NULL) {
        BtlUnit_GetPartsWorldPos(p, &x, &y, &z);
        if (p->kindPartParams->partNum == LP_BODY) {
            ltypeFace(u, &x, &y, &z);
        }
    }
    evtSetValue(event, args[1], (EvtWord)(int)x);
    evtSetValue(event, args[2], (EvtWord)(int)y);
    evtSetValue(event, args[3], (EvtWord)(int)z);
    return EVT_RETURN_DONE;
}

/* in: what flies (LP_FIST, LP_HIGE), the part it leaves from (a fist, the body), its pose's codes: it's shown there,
 * at the robot's size, the part it left hidden (a fist) */
USER_FUNC(evt_ltype_launch) {
    EvtWord* args = event->args;
    BattleUnit* u = selfUnit(event);
    const int fly = evtGetValue(event, args[0]), from = evtGetValue(event, args[1]);
    const char* prefs = (const char*)evtGetValue(event, args[2]);
    BattleUnitPart* f = u != NULL ? BtlUnit_GetPartsPtr(u, fly) : NULL;
    BattleUnitPart* s = u != NULL ? BtlUnit_GetPartsPtr(u, from) : NULL;
    f32 x, y, z;
    (void)isFirstCall;
    if (f == NULL || s == NULL || f->kindPartParams->partNum != fly || s->kindPartParams->partNum != from) {
        return EVT_RETURN_DONE;
    }
    BtlUnit_GetPartsWorldPos(s, &x, &y, &z);
    if (from == LP_BODY) {
        ltypeFace(u, &x, &y, &z);
    } else {
        s->attributes |= PART_ATTR_HIDDEN;
    }
    BtlUnit_SetPartsPos(f, x, y, z);
    {
        /* (the fist as big as the one it left; the mustache its file's size, as the body's own) */
        const float k = fly == LP_FIST ? sLScale * LTYPE_LIMB : sLScale;
        BtlUnit_SetPartsBaseScale(f, k, k, k);
    }
    BtlUnit_SetAnim(f, pick(&sModel[B_MRL][fly == LP_FIST ? MD_HAND : MD_HIGE], prefs != NULL ? prefs : P_STAND));
    f->attributes &= ~PART_ATTR_HIDDEN;
    return EVT_RETURN_DONE;
}

/* in: what flew, the part it came back to: hidden, that part shown again */
USER_FUNC(evt_ltype_catch) {
    EvtWord* args = event->args;
    BattleUnit* u = selfUnit(event);
    BattleUnitPart* f = u != NULL ? BtlUnit_GetPartsPtr(u, evtGetValue(event, args[0])) : NULL;
    BattleUnitPart* s = u != NULL ? BtlUnit_GetPartsPtr(u, evtGetValue(event, args[1])) : NULL;
    (void)isFirstCall;
    if (f != NULL && f->kindPartParams->partNum == evtGetValue(event, args[0])) {
        f->attributes |= PART_ATTR_HIDDEN;
    }
    if (s != NULL && s->kindPartParams->partNum == evtGetValue(event, args[1]) && u->work[UW_DRAWN]) {
        s->attributes &= ~PART_ATTR_HIDDEN;
    }
    return EVT_RETURN_DONE;
}

/* out: the robot's top, over its feet (in/out: added to) */
USER_FUNC(evt_ltype_top) {
    const Model* m = &sModel[B_MRL][MD_FORM];
    (void)isFirstCall;
    evtSetValue(event, event->args[0],
                evtGetValue(event, event->args[0]) + (int)((LTYPE_LIFT + m->bb[4]) * sLScale * 0.8f));
    return EVT_RETURN_DONE;
}

static BattleUnitKindPart sLParts[LP_COUNT];
static BattleUnitKind sKind[B_COUNT];

/* the robot breaks: its fists and feet gone, Mr. L's own part in its place (btlevtcmd_ReplaceParts, as
 * evt_spmb_form_parts) on top of where it stood, its name his */
USER_FUNC(evt_ltype_eject_parts) {
    BattleUnit* u = selfUnit(event);
    const int b = bossOfUnit(u);
    EvtWord args[4] = {BTL_UNIT_SELF, 1, (EvtWord)sFormPart[B_MRL], 1};
    EvtWord* const was = event->args;
    s32 r;
    int p;
    if (u == NULL || !rematchOn(b)) {
        return EVT_RETURN_DONE;
    }
    for (p = LP_HAND_F; p <= LP_HIGE; p++) {
        BattleUnitPart* part = BtlUnit_GetPartsPtr(u, p);
        if (part != NULL && part->kindPartParams->partNum == p) {
            part->attributes |= PART_ATTR_HIDDEN;
        }
    }
    {
        BattleUnitPart* const part = BtlUnit_GetPartsPtr(u, LP_BODY);
        if (part != NULL) {
            part->poseTable = sPoses[B_MRL][0];
        }
    }
    event->args = args;
    r = btlevtcmd_ReplaceParts(event, isFirstCall);
    event->args = was;
    sKind[B_MRL].name = "pc_spmb_n5"; /* (the cursor's name: his) */
    u->height = 40;                    /* (his, kindMake's) */
    u->width = 30;
    printf("[spmb] Brobot L-type breaks: Mr. L jumps out (HP %d of %d)\n", (int)u->currentHp, (int)u->maxHp);
    fflush(stdout);
    return r;
}

/* --- the moves' scripts --- */

/* the pose whose codes are LW(n) (or a string), by its model's own names (LW(15) used) */
#define POSE_LW(n)                                                                                                     \
    CALL(evt_spmb_anim, LW(n), LW(15))                                                                                 \
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, LW(15))
#define POSE(codes)                                                                                                    \
    CALL(evt_spmb_anim, STRING(codes), LW(15))                                                                         \
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, LW(15))

/* the hit on LW(3), LW(4) with weapon LW(9): avoided, or the damage with its sound (LW(8) the disc's label, LW(7)
 * the TTYD stand-in) and its look (LW(6): 0 a hit's burst, 1 a blast) */
static EVT_BEGIN(spmb_hit)
    CALL(evt_spmb_ph, 1, 1)
    CALL(evt_spmb_ph, 2, 5)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(9), 256, LW(5))
    SWITCH(LW(5))
        CASE_EQUAL(1)
            CALL(evt_spmb_sfx, LW(8), LW(7))
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            IF_INT_EQUAL(LW(6), 1)
                CALL(evt_eff, 0, STRING("bomb"), 5, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
                CALL(evt_btl_camera_shake_h, 0, 4, 0, 16, 0)
            ELSE
                CALL(evt_eff, 0, STRING("hit"), 0, LW(0), LW(1), LW(2), FLOAT(1.0f), 3, 0, 0, 0, 0, 0, 0)
                CALL(evt_btl_camera_shake_h, 0, 2, 1, 10, 0)
            END_IF
            CALL(evt_spmb_guard, LW(3), LW(9))
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(9), 256, LW(5))
            CALL(evt_spmb_hit_log, LW(3))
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
static EVT_BEGIN(spmb_target)
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(9))
    CALL(btlevtcmd_ChoiceSamplingEnemy, LW(9), LW(3), LW(4))
    RETURN
EVT_END()

/* everyone LW(9) reaches: the first in LW(3), LW(4) (-1 none) */
static EVT_BEGIN(spmb_target_all)
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(9))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    RETURN
EVT_END()

/* the camera on it and LW(3), as TTYD's bosses (unit_boss_koopa.c's bite: the two-unit chase at zoom 200, the
 * speed 2; a jump onto it: the stage from further back, evt_spmb_cam); the attack declared on LW(3), LW(4) and the
 * guard's wait. LW(0) used */
static EVT_BEGIN(spmb_declare)
    CALL(evt_spmb_kind, LW(9), LW(0))
    IF_INT_EQUAL(LW(0), BOSS_STRIKE_STOMP)
        CALL(evt_spmb_cam, 2, LW(3))
    ELSE
        CALL(evt_spmb_tall, LW(0))
        IF_INT_EQUAL(LW(0), 1)
            CALL(evt_spmb_cam, 3, LW(3))
        ELSE
            CALL(evt_btl_camera_set_mode, 0, 8)
            CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
            CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
            CALL(evt_btl_camera_set_zoom, 0, 200)
        END_IF
    END_IF
    CALL(btlevtcmd_WeaponAftereffect, LW(9))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_PayWeaponCost, BTL_UNIT_SELF, LW(9))
    RETURN
EVT_END()

/* everyone: the camera on the whole stage (TTYD's big bosses' breaths and stomps), the attack declared on all */
static EVT_BEGIN(spmb_declare_all)
    CALL(evt_spmb_cam, 1, LW(3))
    CALL(btlevtcmd_WeaponAftereffect, LW(9))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_PayWeaponCost, BTL_UNIT_SELF, LW(9))
    RETURN
EVT_END()

/* each of everyone the weapon LW(9) reaches, one hit (LW(6..8) as spmb_hit's) */
static EVT_BEGIN(spmb_hit_all)
    CALL_CHILD(spmb_target_all)
    CALL(evt_spmb_all, 1)
    LABEL(0)
    IF_INT_NOT_EQUAL(LW(3), -1)
        CALL_CHILD(spmb_hit)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        GOTO(0)
    END_IF
    CALL(evt_spmb_all, 0)
    RETURN
EVT_END()

/* runs up to LW(3) in the pose LW(11) (70 in front of it) */
static EVT_BEGIN(spmb_run_up)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 70)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    POSE_LW(11)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    RETURN
EVT_END()

/* runs in the pose LW(11) up to face LW(3) from where it lunges (evt_spmb_standoff: its front a step short of it) */
static EVT_BEGIN(spmb_run_stand)
    CALL(evt_spmb_standoff, LW(3), LW(0))
    CALL(btlevtcmd_GetPos, LW(3), EVT_NULLPTR, EVT_NULLPTR, LW(2))
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    POSE_LW(11)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    RETURN
EVT_END()

/* back home, walking, then its idle */
static EVT_BEGIN(spmb_home)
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
static EVT_BEGIN(spmb_idle)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

/* a line of its own (LW(10) its tag), the camera on it */
static EVT_BEGIN(spmb_say)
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
static EVT_BEGIN(spmb_self_cam)
    CALL(evt_btl_camera_set_mode, 0, 8)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_zoom, 0, 210)
    RETURN
EVT_END()

/* what it throws, from its hand to LW(3), LW(4): its model (part 2) on an arc, LW(5) 1 straighter and faster; without
 * the model, a sparkle at its hand and one where it lands. LW(0..2) used. */
static EVT_BEGIN(spmb_throw)
    CALL(evt_spmb_has_prop, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(evt_spmb_lift, LW(1))
        CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(1.0f), 2, 16, 0, 0, 0, 0, 0)
        CALL(evt_spmb_look, LW(3), 1)
        CALL(evt_spmb_ph, 1, 7)
        /* (its ball of magic flies 24 frames, boss_looks_aurora.c: the sparkle and the hit as it gets there) */
        WAIT_FRAMES(24)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(1.2f), 2, 16, 0, 0, 0, 0, 0)
        RETURN
    END_IF
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(0), 12)
    CALL(evt_spmb_lift, LW(1))
    CALL(btlevtcmd_SetPartsPos, BTL_UNIT_SELF, 2, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 2)
    CALL(btlevtcmd_OffPartsAttribute, BTL_UNIT_SELF, 2, PART_ATTR_HIDDEN)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    IF_INT_EQUAL(LW(5), 1)
        CALL(btlevtcmd_JumpPartsSetting, BTL_UNIT_SELF, 2, 0, FLOAT(10.0f), FLOAT(0.08f))
    ELSE
        CALL(btlevtcmd_JumpPartsSetting, BTL_UNIT_SELF, 2, 0, FLOAT(6.0f), FLOAT(0.3f))
    END_IF
    CALL(evt_spmb_ph, 1, 8)
    CALL(btlevtcmd_JumpPartsPosition, BTL_UNIT_SELF, 2, LW(0), LW(1), LW(2), 0, -1)
    CALL(btlevtcmd_OnPartsAttribute, BTL_UNIT_SELF, 2, PART_ATTR_HIDDEN)
    RETURN
EVT_END()

/* a melee move: LW(9) the weapon, LW(12) its wind-up's pose, LW(11) its run's, LW(13) its strike's; LW(10) its wind-up
 * sound (the disc's), LW(6..8) the hit's */
static EVT_BEGIN(spmb_melee)
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE_LW(12)
    CALL(evt_spmb_ph, 0, 11)
    CALL(evt_spmb_sfx, LW(10), STRING("SFX_ENM_PATA_ATTACK1"))
    WAIT_FRAMES(22)
    CALL(evt_spmb_kind, LW(9), LW(5))
    CALL(evt_spmb_bites, LW(9), LW(3), LW(5), LW(0))
    IF_INT_EQUAL(LW(5), STRIKE_BITE)
        /* (a bite on its own neck: it stands with its head over the target) */
        CALL(btlevtcmd_GetPos, LW(3), EVT_NULLPTR, EVT_NULLPTR, LW(2))
        POSE_LW(11)
        CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))
        CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
        CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
        CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    ELSE
    IF_INT_EQUAL(LW(5), BOSS_STRIKE_STOMP)
        /* (a jump onto it: from on top of it, its animation's leap comes down on it) */
        CALL_CHILD(spmb_run_up)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(12.0f))
        CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    ELSE
        CALL_CHILD(spmb_run_stand)
    END_IF
    END_IF
    /* (the tell: its wind-up again where it strikes from, the camera settled, a beat before the strike, as TTYD's
       bosses stop and wind up in front of their target: unit_boss_koopa.c's bite) */
    POSE_LW(12)
    WAIT_FRAMES(16)
    CALL(evt_spmb_ph, 1, 3)
    POSE_LW(13)
    IF_INT_EQUAL(LW(5), STRIKE_BITE)
        CALL(evt_spmb_bite, 14) /* (its head down onto the target: the hit on its touch) */
    ELSE
        /* (the hit on the frame it touches, read from its joints: boss_tells.h) */
        CALL(evt_spmb_strike, LW(5), 90)
    END_IF
    CALL_CHILD(spmb_hit)
    CALL(evt_spmb_unbite, 16) /* (a bite's neck back up, after a beat on the target; nothing for any other strike) */
    WAIT_FRAMES(24)
    CALL_CHILD(spmb_home)
    RETURN
EVT_END()

/* a thrown move: LW(9) the weapon, LW(12) its wind-up's pose, LW(13) its throw's; LW(10) the throw's sound (the
 * disc's), LW(5) the throw's way (spmb_throw), LW(6..8) the hit's */
static EVT_BEGIN(spmb_toss)
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE_LW(12)
    CALL(evt_spmb_ph, 0, 12)
    WAIT_FRAMES(24)
    POSE_LW(13)
    CALL(evt_spmb_sfx, LW(10), STRING("SFX_ENM_PATA_ATTACK1"))
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_THROW)
    CALL_CHILD(spmb_throw)
    CALL_CHILD(spmb_hit)
    WAIT_FRAMES(30)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* a move on everyone: LW(9) the weapon, LW(12) its wind-up's pose, LW(13) its strike's; LW(10) its sound, LW(6..8)
 * the hits', LW(11) 1 for a big shake */
static EVT_BEGIN(spmb_area)
    CALL_CHILD(spmb_target_all)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare_all)
    POSE_LW(12)
    CALL(evt_spmb_ph, 0, 14)
    CALL(evt_spmb_sfx, LW(10), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(28)
    POSE_LW(13)
    /* (what flies: the hit as its look reaches them; else the hit on the frame its body reaches the front one or
       lands, its strike's animation once through at the latest: boss_tells.h) */
    CALL(evt_spmb_look_wait, LW(0))
    IF_INT_GREATER(LW(0), 4)
        CALL(evt_spmb_fx_strike, BOSS_STRIKE_AREA)
    ELSE
        CALL(evt_spmb_strike, BOSS_STRIKE_AREA, 20)
    END_IF
    CALL(evt_spmb_look, -1, 0)
    CALL(evt_spmb_ph, 1, 6)
    CALL(evt_spmb_look_wait, LW(0))
    IF_INT_GREATER(LW(0), 4)
        WAIT_FRAMES(LW(0))
    END_IF
    /* (the stage shaken as it lands on them: what falls, at its arrival) */
    IF_INT_EQUAL(LW(11), 1)
        CALL(evt_btl_camera_shake_h, 0, 8, 0, 30, 0)
        CALL(evt_spmb_fx_seen)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.5f), 0, 0, 0, 0, 0, 0, 0)
    END_IF
    CALL(evt_spmb_look_land)
    CALL_CHILD(spmb_hit_all)
    WAIT_FRAMES(36)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* a turn spent on itself: LW(12) its pose, LW(10) its sound; a sparkle over it */
static EVT_BEGIN(spmb_buff)
    CALL_CHILD(spmb_self_cam)
    POSE_LW(12)
    CALL(evt_spmb_ph, 0, 15)
    CALL(evt_spmb_sfx, LW(10), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(30)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_spmb_lift, LW(1))
    CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(1.4f), 2, 30, 0, 0, 0, 0, 0)
    CALL(evt_spmb_ph, 1, 8)
    CALL(evt_spmb_ph, 2, 40)
    WAIT_FRAMES(30)
    RETURN
EVT_END()

/* its second form (Mimi's true one, Mr. L's Brobot): its line (LW(10)), LW(12) its change's pose, LW(7) the disc's
 * sound; a puff, the second model in its place */
static EVT_BEGIN(spmb_form)
    CALL_CHILD(spmb_self_cam)
    CALL_CHILD(spmb_say)
    CALL_CHILD(spmb_self_cam)
    POSE_LW(12)
    CALL(evt_spmb_ph, 0, 15)
    CALL(evt_spmb_sfx, LW(7), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(30)
    CALL(evt_spmb_has_form, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 0, LW(0), LW(1), LW(2), FLOAT(1.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(evt_spmb_ph, 1, 6)
        CALL(evt_spmb_ph, 2, 45)
        CALL(evt_spmb_sfx, LW(8), STRING("SFX_ENM_CHARGE1"))
        CALL(evt_spmb_form_data, LW(5), LW(6))
        CALL(evt_spmb_form_parts)
        CALL(evt_spmb_setup, 1)
        CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
        WAIT_FRAMES(50)
    END_IF
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* sets LW(6..8): the hit's look and sounds */
#define HIT(fx, ttyd, spm)                                                                                             \
    SET_VALUE(LW(6), fx)                                                                                               \
    SET_VALUE(LW(7), PTR(ttyd))                                                                                        \
    SET_VALUE(LW(8), PTR(spm))
#define MOVE_MELEE(n, weapon, wind, run, strike, sound, fx, ttyd, spm)                                                 \
    static EVT_BEGIN(n)                                                                                                \
        SET_VALUE(LW(9), PTR(&weapon))                                                                                 \
        SET_VALUE(LW(12), PTR(wind))                                                                                   \
        SET_VALUE(LW(11), PTR(run))                                                                                    \
        SET_VALUE(LW(13), PTR(strike))                                                                                 \
        SET_VALUE(LW(10), PTR(sound))                                                                                  \
        HIT(fx, ttyd, spm)                                                                                             \
        CALL_CHILD(spmb_melee)                                                                                         \
        RETURN                                                                                                         \
    EVT_END()
#define MOVE_TOSS(n, weapon, wind, throw, sound, way, fx, ttyd, spm)                                                   \
    static EVT_BEGIN(n)                                                                                                \
        SET_VALUE(LW(9), PTR(&weapon))                                                                                 \
        SET_VALUE(LW(12), PTR(wind))                                                                                   \
        SET_VALUE(LW(13), PTR(throw))                                                                                  \
        SET_VALUE(LW(10), PTR(sound))                                                                                  \
        SET_VALUE(LW(5), way)                                                                                          \
        HIT(fx, ttyd, spm)                                                                                             \
        CALL_CHILD(spmb_toss)                                                                                          \
        RETURN                                                                                                         \
    EVT_END()
#define MOVE_AREA(n, weapon, wind, strike, sound, shake, fx, ttyd, spm)                                                \
    static EVT_BEGIN(n)                                                                                                \
        SET_VALUE(LW(9), PTR(&weapon))                                                                                 \
        SET_VALUE(LW(12), PTR(wind))                                                                                   \
        SET_VALUE(LW(13), PTR(strike))                                                                                 \
        SET_VALUE(LW(10), PTR(sound))                                                                                  \
        SET_VALUE(LW(11), shake)                                                                                       \
        HIT(fx, ttyd, spm)                                                                                             \
        CALL_CHILD(spmb_area)                                                                                          \
        RETURN                                                                                                         \
    EVT_END()

/* ---- O'Chunks ---- */

/* Chunk Charge: a wind-up, the run, the ram (with Pump Up's Charge on it, its big one) */
MOVE_MELEE(chunks_charge, sChunkCharge, "A1a|A1", "A1b|R1", "A1c|A1", "SFX_BS_DDN_POSE_BAKA1", 0,
           "SFX_ENM_PATA_ATTACK1", "SFX_BS_DDN_CLASH1")
/* Block Heave: his block lifted over his head, thrown at anyone */
MOVE_TOSS(chunks_block, sBlockHeave, "A2a|A2b|A2", "A2c|A2", "SFX_BS_DDN_BLOCK_THROW1", 0, 0, "SFX_ENM_PATA_ATTACK1",
          "SFX_BS_DDN_BLOCK_BREAK1")

/* Chunk Bounce: up, and down on the stage: everyone on the ground */
static EVT_BEGIN(chunks_bounce)
    SET_VALUE(LW(9), PTR(&sChunkBounce))
    CALL_CHILD(spmb_target_all)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare_all)
    CALL(evt_spmb_cam, 2, LW(3)) /* (his jump goes above the stage's frame: from further back) */
    POSE("J1|J0")
    CALL(evt_spmb_ph, 0, 8)
    WAIT_FRAMES(16)
    POSE("J2|J0")
    CALL(evt_spmb_ph, 1, 22)
    CALL(evt_spmb_sfx, STRING("SFX_BS_DDN_JUMP1"), STRING("SFX_ENM_KURI_JUMP1"))
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_LAND)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 30, FLOAT(0.0f), FLOAT(0.7f))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 50, -1)
    POSE("J4|J3|J0")
    CALL(evt_spmb_look, -1, 0)
    CALL(evt_spmb_sfx, STRING("SFX_BS_DDN_CRASH_LANDING1"), STRING("SFX_ENM_WAN_LANDING1"))
    CALL(evt_btl_camera_shake_h, 0, 8, 0, 30, 0)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.5f), 0, 0, 0, 0, 0, 0, 0)
    HIT(0, 0, 0)
    CALL_CHILD(spmb_hit_all)
    WAIT_FRAMES(40)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Pump Up: he beats his chest; Charge +3 for his next Chunk Charge (said in the Tattle) */
static EVT_BEGIN(chunks_pump)
    SET_VALUE(LW(12), PTR("A3a|A3"))
    SET_VALUE(LW(10), PTR("SFX_BS_DDN_POSE_DRUMING1"))
    CALL_CHILD(spmb_buff)
    CALL(evt_spmb_sfx, STRING("SFX_BS_DDN_STIFFEN1"), STRING("SFX_ENM_CHARGE1"))
    CALL(btlevtcmd_OnOffStatus, BTL_UNIT_SELF, STATUS_CHARGE, 1, 3, 1)
    WAIT_FRAMES(30)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* ---- Mimi ---- */

/* Rubee Rain: three rubees at one, each thrown, each its own guard */
static EVT_BEGIN(mimi_rain)
    SET_VALUE(LW(9), PTR(&sRubeeRain))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE("A1|A0")
    CALL(evt_spmb_ph, 0, 12)
    CALL(evt_spmb_sfx, STRING("SFX_BS_MONELA_MONEY_BORN1"), STRING("SFX_ENM_PATA_ATTACK1"))
    WAIT_FRAMES(24)
    SET_VALUE(LW(12), 3)
    LABEL(0)
    POSE("A2|A1")
    CALL(evt_spmb_sfx, STRING("SFX_BS_MONELA_MONEY_THROW1"), 0)
    SET_VALUE(LW(5), 0)
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_THROW)
    CALL_CHILD(spmb_throw)
    HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_MONELA_MONEY_LANDING1")
    CALL_CHILD(spmb_hit)
    SUBTRACT(LW(12), 1)
    CALL(btlevtcmd_GetHp, LW(3), LW(0))
    IF_INT_GREATER(LW(12), 0)
        IF_INT_GREATER(LW(0), 0)
            WAIT_FRAMES(6)
            GOTO(0)
        END_IF
    END_IF
    WAIT_FRAMES(24)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Twirl Kick: she spins in and kicks */
MOVE_MELEE(mimi_kick, sTwirlKick, "R1|S1", "R1|W1", "A3|A1", "SFX_BS_MONELA_ROLL_START1", 0, "SFX_ENM_PATA_ATTACK1",
           "SFX_BS_MONELA_STEP1")

/* Mimicry: her looks flicker; Dodgy for two turns */
static EVT_BEGIN(mimi_mimicry)
    SET_VALUE(LW(12), PTR("B1|B0"))
    SET_VALUE(LW(10), PTR("SFX_BS_MONELA_TRANS1"))
    CALL_CHILD(spmb_buff)
    CALL(evt_spmb_sfx, STRING("SFX_BS_MONELA_TRANS_ROLL1"), STRING("SFX_ENM_CHARGE1"))
    CALL(btlevtcmd_OnOffStatus, BTL_UNIT_SELF, STATUS_DODGY, 2, 0, 1)
    WAIT_FRAMES(30)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* her true form (spmb_form) */
static EVT_BEGIN(mimi_true)
    SET_VALUE(LW(12), PTR("B2|B1|B0"))
    SET_VALUE(LW(7), PTR("SFX_BS_MONELA_TRANS_ROLL1"))
    SET_VALUE(LW(8), PTR("SFX_BS_MONELA_FOOT_LOST1"))
    CALL_CHILD(spmb_form)
    RETURN
EVT_END()

/* Leg Flurry: four quick hits on one */
static EVT_BEGIN(mimi_flurry)
    SET_VALUE(LW(9), PTR(&sLegFlurry))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    CALL(evt_spmb_sfx, STRING("SFX_BS_MONELA_STEP1"), 0)
    CALL(evt_spmb_ph, 0, 6)
    SET_VALUE(LW(11), PTR("W2|W1|R1"))
    CALL_CHILD(spmb_run_stand)
    SET_VALUE(LW(12), 4)
    LABEL(0)
    POSE("A1|A0")
    CALL(evt_spmb_ph, 1, 4)
    CALL(evt_spmb_strike, BOSS_STRIKE_LUNGE, 30)
    HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_MONELA_STEP1")
    CALL_CHILD(spmb_hit)
    SUBTRACT(LW(12), 1)
    CALL(btlevtcmd_GetHp, LW(3), LW(0))
    IF_INT_GREATER(LW(12), 0)
        IF_INT_GREATER(LW(0), 0)
            WAIT_FRAMES(6)
            GOTO(0)
        END_IF
    END_IF
    WAIT_FRAMES(20)
    CALL_CHILD(spmb_home)
    RETURN
EVT_END()

/* Head Spin: one big hit */
MOVE_MELEE(mimi_spin, sHeadSpin, "A3a|A3", "A3b|W2|R1", "A3c|A3", "SFX_BS_MONELA_ROLL_START1", 0,
           "SFX_ENM_PATA_ATTACK1", "SFX_BS_MONELA_BATABATA1")
/* Rubee Storm: rubees over everyone */
MOVE_AREA(mimi_storm, sRubeeStorm, "A2|A0", "A2|A4|A0", "SFX_BS_MONELA_MONEY_WAVE1", 0, 0, "SFX_ENM_PATA_ATTACK1",
          "SFX_BS_MONELA_MONEY_LANDING2")

/* ---- Dimentio ---- */

/* Magic Box: one box, one big burst */
MOVE_TOSS(dimentio_box, sMagicBox, "A1a|A1", "A1c|A1b|A1", "SFX_BS_DMN_MAGIC_THROW1", 0, 1, "SFX_ENM_BOMB_ATTACK2",
          "SFX_BS_DMN_FLAME_BOMB1")

/* Box Barrage: three boxes, each at anyone */
static EVT_BEGIN(dimentio_barrage)
    SET_VALUE(LW(9), PTR(&sBoxBarrage))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    CALL(evt_spmb_cam, 1, LW(3)) /* (throws at anyone: the whole stage) */
    POSE("A2a|A2")
    CALL(evt_spmb_ph, 0, 13)
    CALL(evt_spmb_sfx, STRING("SFX_BS_DMN_MAGIC_HAND_UP1"), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(26)
    SET_VALUE(LW(13), 3)
    LABEL(0)
    POSE("A2b|A2")
    CALL(evt_spmb_sfx, STRING("SFX_BS_DMN_MAGIC_THROW1"), STRING("SFX_ENM_PATA_ATTACK1"))
    SET_VALUE(LW(5), 0)
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_THROW)
    CALL_CHILD(spmb_throw)
    HIT(1, "SFX_ENM_BOMB_ATTACK2", "SFX_BS_DMN_FLAME_BOMB1")
    CALL_CHILD(spmb_hit)
    SUBTRACT(LW(13), 1)
    IF_INT_GREATER(LW(13), 0)
        WAIT_FRAMES(10)
        CALL_CHILD(spmb_target)
        IF_INT_NOT_EQUAL(LW(3), -1)
            GOTO(0)
        END_IF
    END_IF
    POSE("A2c|A2")
    WAIT_FRAMES(30)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Dimension Snap: a snap of his fingers at one: Stop (its own guard keeps it off) */
static EVT_BEGIN(dimentio_snap)
    SET_VALUE(LW(9), PTR(&sDimensionSnap))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE("A3a|A3")
    CALL(evt_spmb_ph, 0, 12)
    WAIT_FRAMES(24)
    POSE("A3b|A3")
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_CAST)
    CALL(evt_spmb_ph, 1, 2)
    HIT(0, "SFX_ENM_CHARGE1", "SFX_BS_DMN_SNAP_FINGER1")
    CALL_CHILD(spmb_hit)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(evt_eff, STRING(""), STRING("toge_flush"), 0, LW(0), LW(1), LW(2), 60, 0, 0, 0, 0, 0, 0, 0)
    WAIT_FRAMES(30)
    POSE("A3c|A3")
    WAIT_FRAMES(20)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Ciao Bomb, set: a box over the party (no hit yet: it bursts on his next turn) */
static EVT_BEGIN(dimentio_ciao)
    CALL(evt_spmb_cam, 1, BTL_UNIT_MARIO) /* (over the party: the whole stage) */
    POSE("A4a|A4")
    CALL(evt_spmb_ph, 0, 15)
    CALL(evt_spmb_sfx, STRING("SFX_BS_DMN_MAGIC_EFFECT1"), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(30)
    POSE("A4b|A4")
    CALL(evt_spmb_sfx, STRING("SFX_BS_DMN_APPEAR1"), STRING("SFX_ENM_CHARGE1"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_MARIO, LW(0), LW(1), LW(2))
    ADD(LW(1), 70)
    CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(2.0f), 2, 30, 0, 0, 0, 0, 0)
    CALL(evt_spmb_ph, 1, 10)
    CALL(evt_spmb_ph, 2, 40)
    WAIT_FRAMES(50)
    POSE("A4c|A4")
    WAIT_FRAMES(20)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Ciao Bomb, the burst: everyone */
MOVE_AREA(dimentio_burst, sCiaoBomb, "A3a|A3", "A3b|A3", "SFX_BS_DMN_SNAP_FINGER1", 1, 1, "SFX_ENM_BOMB_ATTACK2",
          "SFX_BS_DMN_FLAME_BOMB1")

/* ---- Fracktail ---- */

MOVE_MELEE(frack_chomp, sChomp, "S4a|S2|T1", "W1|S1b|S1", "S4d|S4b|M1", "SFX_BS_ZNB_VOICE2", 0,
           "SFX_ENM_PATA_ATTACK1", "SFX_BS_ZNB_BITE1")
MOVE_AREA(frack_sweep, sTailSweep, "S3|S2b|S2", "S4c|S2|S1b", "SFX_BS_ZNB_LR_ATTACK1", 0, 0, "SFX_ENM_PATA_ATTACK1",
          "SFX_BS_ZNB_LR_LOWER1")
MOVE_AREA(frack_pound, sGroundPound, "I1|S2|S1b", "M1|H1|S1b", "SFX_BS_ZNB_RIZE1", 1, 0, "SFX_ENM_WAN_LANDING1",
          "SFX_BS_ZNB_FRONT_ATTACK1")

/* ---- Francis ---- */

MOVE_MELEE(francis_tongue, sTongueLash, "A1a|A1", "W1|R1", "A1b|A1c|A1", "SFX_BS_CMK_TONGUE_GO1", 0,
           "SFX_ENM_PATA_ATTACK1", "SFX_BS_CMK_PAKU1")
MOVE_TOSS(francis_bomb, sChameleoBomb, "P1a|P1|A1", "P1b|P1c|P1|A1", "SFX_BS_CMK_HAKIDASU1", 0, 1, "SFX_ENM_BOMB_ATTACK2", 0)

/* Camouflage: he blends in; Dodgy for two turns */
static EVT_BEGIN(francis_camo)
    SET_VALUE(LW(12), PTR("C1|C0"))
    SET_VALUE(LW(10), PTR("SFX_BS_CMK_DISAPPEAR1"))
    CALL_CHILD(spmb_buff)
    CALL(btlevtcmd_OnOffStatus, BTL_UNIT_SELF, STATUS_DODGY, 2, 0, 1)
    CALL(evt_spmb_sfx, STRING("SFX_BS_CMK_APPEAR1"), 0)
    WAIT_FRAMES(20)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Nerd Rage: Attack +2 for three turns */
static EVT_BEGIN(francis_rage)
    SET_VALUE(LW(12), PTR("F1a|E1|F1"))
    SET_VALUE(LW(10), PTR("SFX_BS_CMK_DAMAGE1"))
    CALL_CHILD(spmb_buff)
    CALL(btlevtcmd_OnOffStatus, BTL_UNIT_SELF, STATUS_ATTACK_UP, 3, 2, 1)
    WAIT_FRAMES(20)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* ---- Mr. L and Brobot ---- */

/* (his poses: his own model's, by their codes: MRL_* below, fitted to its animations' names) */
#define MRL_RUN "R1|W1"
#define MRL_CROUCH "J1a|J1|S1"
#define MRL_RISE "J1a|J1"
#define MRL_AIR "J1b|J1"
#define MRL_LAND "J1c|J1b|J1"
#define MRL_MOCK "T1|S1"
#define MRL_CALL "U1|Y1|T1"

/* onto LW(3)'s head from where he is, LW(0) the frames, the jump's gravity set before; LW(0..2), LW(5..6) used */
static EVT_BEGIN(mrl_onto_head)
    SET_VALUE(LW(5), LW(0))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(6))
    ADD(LW(1), LW(6))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(5), -1)
    RETURN
EVT_END()

/* off the head to the floor in front of it (still facing it), then home */
static EVT_BEGIN(mrl_hop_home)
    POSE(MRL_AIR)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 60)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.7f))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 20, -1)
    POSE("S1")
    WAIT_FRAMES(16)
    CALL_CHILD(spmb_home)
    RETURN
EVT_END()

/* Mirror Jump: Mario's jump, run up and two stomps; the second floats down later than Mario's would (Luigi's jump:
 * its own beat), each its own guard */
static EVT_BEGIN(mrl_jump)
    SET_VALUE(LW(9), PTR(&sMirrorJump))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE(MRL_CROUCH)
    CALL(evt_spmb_ph, 0, 8)
    WAIT_FRAMES(16)
    SET_VALUE(LW(11), PTR(MRL_RUN))
    CALL_CHILD(spmb_run_up)
    POSE(MRL_RISE)
    CALL(evt_spmb_sfx, STRING("SFX_BS_LUIGI_JUMP1"), STRING("SFX_FLD_NPC_LUIGI_JUMP1"))
    WAIT_FRAMES(4)
    POSE(MRL_AIR)
    CALL(evt_spmb_ph, 1, 12)
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_STOMP)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 24, FLOAT(0.0f), FLOAT(0.7f))
    SET_VALUE(LW(0), 24)
    CALL_CHILD(mrl_onto_head)
    POSE(MRL_LAND)
    HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_LUIGI_LAND1")
    CALL_CHILD(spmb_hit)
    CALL(btlevtcmd_GetHp, LW(3), LW(0))
    IF_INT_GREATER(LW(0), 0)
        POSE(MRL_AIR)
        CALL(evt_spmb_sfx, STRING("SFX_BS_LUIGI_JUMP1"), STRING("SFX_FLD_NPC_LUIGI_JUMP1"))
        CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 34, FLOAT(0.0f), FLOAT(0.42f))
        SET_VALUE(LW(0), 34)
        CALL_CHILD(mrl_onto_head)
        POSE(MRL_LAND)
        HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_LUIGI_LAND1")
        CALL_CHILD(spmb_hit)
    END_IF
    CALL_CHILD(mrl_hop_home)
    RETURN
EVT_END()

/* his hammer, as Mario's Hammer is timed (battle_mario.c): run up; Luigi's hammer wound up behind his head (LW(12),
 * 30 frames, Mario's wait before the command), held (LW(10), LW(13) frames: the command's time), brought down
 * (LW(11)), the blow LW(14) frames into it; then held there and put away */
static EVT_BEGIN(mrl_swing)
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    CALL(evt_spmb_ph, 0, 6)
    SET_VALUE(LW(5), LW(11))
    SET_VALUE(LW(11), PTR(MRL_RUN))
    CALL_CHILD(spmb_run_up)
    SET_VALUE(LW(11), LW(5))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    IF_INT_EQUAL(LW(8), 1)
        /* (the whirl's room: the hammer's reach round him clear of the one he'll hit) */
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 72)
    ELSE
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 36)
    END_IF
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    CALL(evt_mrl_hammer, LW(12), LW(15))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, LW(15))
    CALL(evt_spmb_sfx, 0, STRING("SFX_MARIO_HAMMER_HOLD1"))
    WAIT_FRAMES(30)
    CALL(evt_mrl_hammer, LW(10), LW(15))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, LW(15))
    IF_INT_EQUAL(LW(8), 1)
        /* (the whirl: he spun round with the hammer held up behind his head, as Mario's Spin Hammer charges) */
        CALL(evt_spmb_sfx, 0, STRING("SFX_MARIO_HAMMER_KAITEN1"))
        SET_VALUE(LW(0), 0)
        LABEL(1)
        SET_VALUE(LW(1), LW(0))
        MULTIPLY(LW(1), 30)
        CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, LW(1), 0)
        WAIT_FRAMES(1)
        ADD(LW(0), 1)
        IF_INT_LESS(LW(0), LW(13))
            GOTO(1)
        END_IF
        CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
        /* (in to the swing's place, the hammer held behind) */
        CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 36)
        CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
        CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    ELSE
        WAIT_FRAMES(LW(13))
    END_IF
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_LUNGE)
    CALL(evt_mrl_hammer, LW(11), LW(15))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, LW(15))
    CALL(evt_spmb_sfx, 0, STRING("SFX_MARIO_HAMMER_SWING1"))
    CALL(evt_spmb_ph, 1, 3)
    WAIT_FRAMES(LW(14))
    HIT(0, "SFX_MARIO_HAMMER_HIT_GROUND1", 0)
    CALL_CHILD(spmb_hit)
    WAIT_FRAMES(24)
    CALL_CHILD(spmb_home)
    RETURN
EVT_END()

/* Hammer: Luigi's M_H_1A/1B/1C, Mario's Hammer's timing (the blow 7 frames into the swing) */
static EVT_BEGIN(mrl_hammer)
    SET_VALUE(LW(9), PTR(&sMirrorHammer))
    SET_VALUE(LW(12), PTR("M_H_1A@b"))
    SET_VALUE(LW(10), PTR("M_H_1B@b"))
    SET_VALUE(LW(11), PTR("M_H_1C@b"))
    SET_VALUE(LW(13), 26)
    SET_VALUE(LW(14), 7)
    SET_VALUE(LW(8), 0)
    CALL_CHILD(mrl_swing)
    RETURN
EVT_END()

/* Spin Hammer: Luigi's hammer has no spin of its own (his M_H_2A/2B@b are poses for the paper spin, which draws the
 * hammer itself): his Hammer with the whirl, spun round 36 frames (Mario's Spin Hammer's charge, 28 and the command's
 * start) with it held behind his head, then brought down */
static EVT_BEGIN(mrl_spin)
    SET_VALUE(LW(9), PTR(&sSpinHammer))
    SET_VALUE(LW(12), PTR("M_H_1A@b"))
    SET_VALUE(LW(10), PTR("M_H_1B@b"))
    SET_VALUE(LW(11), PTR("M_H_1C@b"))
    SET_VALUE(LW(13), 36)
    SET_VALUE(LW(14), 7)
    SET_VALUE(LW(8), 1)
    CALL_CHILD(mrl_swing)
    RETURN
EVT_END()

/* Spin Jump: Doopliss's spin jump (unit_faker_mario.c marioAttackEvent_KururinJump) on Mr. L's model: run up, a
 * stomp; then up off the head to over it in 15 frames, a whole turn in the air over 12 (about his middle, Doopliss's
 * spin sound), a hang, and a dive onto it for the second; each its own guard */
static EVT_BEGIN(mrl_kjump)
    SET_VALUE(LW(9), PTR(&sMirrorKJump))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE(MRL_CROUCH)
    CALL(evt_spmb_ph, 0, 8)
    WAIT_FRAMES(16)
    SET_VALUE(LW(11), PTR(MRL_RUN))
    CALL_CHILD(spmb_run_up)
    POSE(MRL_RISE)
    CALL(evt_spmb_sfx, STRING("SFX_BS_LUIGI_JUMP1"), STRING("SFX_FLD_NPC_LUIGI_JUMP1"))
    WAIT_FRAMES(4)
    POSE(MRL_AIR)
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_STOMP)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 24, FLOAT(0.0f), FLOAT(0.7f))
    SET_VALUE(LW(0), 24)
    CALL_CHILD(mrl_onto_head)
    POSE(MRL_LAND)
    HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_LUIGI_LAND1")
    CALL_CHILD(spmb_hit)
    CALL(btlevtcmd_GetHp, LW(3), LW(0))
    IF_INT_GREATER(LW(0), 0)
        /* (up off the head to 36 over it) */
        POSE(MRL_AIR)
        CALL(evt_spmb_sfx, STRING("SFX_BS_LUIGI_JUMP1"), STRING("SFX_FLD_NPC_LUIGI_JUMP1"))
        CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHeight, LW(3), LW(6))
        ADD(LW(1), LW(6))
        ADD(LW(1), 36)
        CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 15, FLOAT(0.0f), FLOAT(0.5f))
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 15, -1)
        /* (the turn: Doopliss's 30 degrees a frame, the way he faces) */
        CALL(btlevtcmd_GetFaceDirection, BTL_UNIT_SELF, LW(5))
        MULTIPLY(LW(5), -30)
        CALL(btlevtcmd_SetRotateOffset, BTL_UNIT_SELF, 0, 18, 0)
        CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BOSS_NM_JUMP_KURURIN1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        LOOP(12)
            CALL(btlevtcmd_AddRotate, BTL_UNIT_SELF, 0, 0, LW(5))
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, BTL_UNIT_SELF, 0, 0, 0)
        WAIT_FRAMES(10)
        /* (the dive, Doopliss's: straight down onto the head in 4 frames) */
        POSE(MRL_LAND)
        CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHeight, LW(3), LW(6))
        ADD(LW(1), LW(6))
        CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 4, 0, 0, 0, -1)
        HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_LUIGI_LAND1")
        CALL_CHILD(spmb_hit)
    END_IF
    CALL_CHILD(mrl_hop_home)
    RETURN
EVT_END()

/* his first turn: Doopliss's copy of Mario (unit_boss_rampell.c to_faker_mario), the camera on Mario, the scanning
 * beam over him and Doopliss's three transform sounds on its beat; then the camera back and Mr. L's line */
static EVT_BEGIN(mrl_scan)
    CALL(btlevtcmd_StatusWindowOnOff, 0)
    POSE("T1|S1")
    CALL(btlevtcmd_GetPos, BTL_UNIT_MARIO, LW(0), LW(1), LW(2))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveto, 0, LW(0), 65, 332, LW(0), 30, -340, 30, 11)
    WAIT_FRAMES(37)
    CALL(evt_mrl_scan)
    CALL(btlevtcmd_snd_se, BTL_UNIT_MARIO, STRING("SFX_BOSS_RNPL_TRANSFORM2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_MS(200)
    CALL(btlevtcmd_snd_se, BTL_UNIT_MARIO, STRING("SFX_BOSS_RNPL_TRANSFORM1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_MS(1300)
    CALL(btlevtcmd_snd_se, BTL_UNIT_MARIO, STRING("SFX_BOSS_RNPL_TRANSFORM3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_MS(500)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_StatusWindowOnOff, 1)
    SET_VALUE(LW(10), PTR("pc_spmb_sc5"))
    CALL_CHILD(spmb_say)
    RETURN
EVT_END()

/* Green Thunder: a crouch, a high jump in green flame, onto one (its own long beat; a chance of Burn) */
static EVT_BEGIN(mrl_green)
    SET_VALUE(LW(9), PTR(&sGreenThunder))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE(MRL_CROUCH)
    CALL(evt_spmb_ph, 0, 10)
    CALL(evt_spmb_sfx, STRING("SFX_BS_LUIGI_ITEM_USE1"), STRING("SFX_ENM_CHARGE1"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
    WAIT_FRAMES(26)
    POSE(MRL_RISE)
    CALL(evt_spmb_sfx, STRING("SFX_BS_LUIGI_JUMP1"), STRING("SFX_FLD_NPC_LUIGI_JUMP1"))
    WAIT_FRAMES(4)
    POSE(MRL_AIR)
    CALL(evt_spmb_look, LW(3), 0)
    CALL(evt_spmb_ph, 1, 22)
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_STOMP)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 48, FLOAT(0.0f), FLOAT(0.45f))
    SET_VALUE(LW(0), 48)
    CALL_CHILD(mrl_onto_head)
    POSE(MRL_LAND)
    CALL(evt_btl_camera_shake_h, 0, 6, 0, 20, 0)
    HIT(1, "SFX_BTL_DAMAGE_FIRE1", "SFX_BS_LUIGI_LAND1")
    CALL_CHILD(spmb_hit)
    CALL_CHILD(mrl_hop_home)
    RETURN
EVT_END()

/* his mock: Mario's own stance thrown back at him; Charge +2 for his next move */
static EVT_BEGIN(mrl_mock)
    SET_VALUE(LW(12), PTR(MRL_MOCK))
    SET_VALUE(LW(10), PTR("SFX_BS_LUIGI_ITEM_USE1"))
    CALL_CHILD(spmb_buff)
    CALL(btlevtcmd_OnOffStatus, BTL_UNIT_SELF, STATUS_CHARGE, 1, 2, 1)
    WAIT_FRAMES(20)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Brobot (spmb_form) */
static EVT_BEGIN(mrl_brobot)
    SET_VALUE(LW(12), PTR(MRL_CALL))
    SET_VALUE(LW(7), PTR("SFX_BS_LUIGI_ITEM_USE1"))
    SET_VALUE(LW(8), PTR("SFX_BS_LRB_MOVE_START1"))
    CALL_CHILD(spmb_form)
    RETURN
EVT_END()

MOVE_MELEE(brobot_punch, sRoboPunch, "A1a|A1", "W1a|W1", "A1c|A1b|A1", "SFX_BS_LRB_ATTACK1", 0,
           "SFX_ENM_PATA_ATTACK1", "SFX_BS_LRB_OSITUBUSI1")
MOVE_AREA(brobot_stomp, sBrobotStomp, "A3a|A3", "A3c|A3b|A3", "SFX_BS_LRB_MOVE_START1", 1, 0, "SFX_ENM_WAN_LANDING1",
          "SFX_BS_LRB_OSITUBUSI1")

/* the volley: LW(13) missiles of weapon LW(9), each at anyone, each its own guard */
static EVT_BEGIN(brobot_volley)
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    CALL(evt_spmb_cam, 1, LW(3)) /* (throws at anyone: the whole stage) */
    POSE("A2a|A2")
    CALL(evt_spmb_ph, 0, 12)
    CALL(evt_spmb_sfx, STRING("SFX_BS_LRB_NOSE_OPEN1"), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(24)
    LABEL(0)
    POSE("A2c|A2b|A2")
    CALL(evt_spmb_sfx, STRING("SFX_BS_LRB_NOSE_MISILE1"), STRING("SFX_ENM_PATA_ATTACK1"))
    SET_VALUE(LW(5), 1)
    CALL(evt_spmb_fx_strike, BOSS_STRIKE_THROW)
    CALL_CHILD(spmb_throw)
    HIT(1, "SFX_ENM_BOMB_ATTACK2", "SFX_BS_LRB_MISILE_BOMB1")
    CALL_CHILD(spmb_hit)
    SUBTRACT(LW(13), 1)
    IF_INT_GREATER(LW(13), 0)
        WAIT_FRAMES(10)
        CALL_CHILD(spmb_target)
        IF_INT_NOT_EQUAL(LW(3), -1)
            GOTO(0)
        END_IF
    END_IF
    CALL(evt_spmb_sfx, STRING("SFX_BS_LRB_NOSE_CLOSE1"), 0)
    WAIT_FRAMES(30)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Missile Volley: three missiles of 2 */
static EVT_BEGIN(brobot_missiles)
    SET_VALUE(LW(9), PTR(&sMissile))
    SET_VALUE(LW(13), 3)
    CALL_CHILD(brobot_volley)
    RETURN
EVT_END()

/* ---- Brobot L-type (Mr. L's rematch) ---- */

/* (its body's poses: the disc's L-type animates its body, fists and feet together by these names; ltypeLimbs) */
#define LT_PUNCH_WIND "A5a|A5|A1a|A1"
#define LT_PUNCH_GO "A5b|A5|A1b|A1"
#define LT_CUT_WIND "A6a|A6|A2a|A2"
#define LT_CUT_GO "A6b|A6|A2b|A2"

/* Missile Volley, the L-type's: three missiles of 3 */
static EVT_BEGIN(ltype_missiles)
    SET_VALUE(LW(9), PTR(&sLMissile))
    SET_VALUE(LW(13), 3)
    CALL_CHILD(brobot_volley)
    RETURN
EVT_END()

/* LW(6) the part that flies (LP_FIST, LP_HIGE) on to LW(0..2), straight and fast */
static EVT_BEGIN(ltype_fly)
    CALL(btlevtcmd_JumpPartsSetting, BTL_UNIT_SELF, LW(6), 0, FLOAT(10.0f), FLOAT(0.08f))
    CALL(btlevtcmd_JumpPartsPosition, BTL_UNIT_SELF, LW(6), LW(0), LW(1), LW(2), 0, -1)
    RETURN
EVT_END()

/* Rocket Punch: its front fist flies off at one and back to its place */
static EVT_BEGIN(ltype_punch)
    SET_VALUE(LW(9), PTR(&sRocketPunch))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE(LT_PUNCH_WIND)
    CALL(evt_spmb_ph, 0, 12)
    CALL(evt_spmb_sfx, STRING("SFX_BS_SLRB_HAND_MOVE1"), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(26)
    POSE(LT_PUNCH_GO)
    CALL(evt_ltype_launch, LP_FIST, LP_HAND_F, STRING("A1c|A1b|S1"))
    CALL(evt_spmb_sfx, STRING("SFX_BS_SLRB_HAND_FRY1"), STRING("SFX_ENM_PATA_ATTACK1"))
    CALL(evt_spmb_look, LW(3), 0)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    SET_VALUE(LW(6), LP_FIST)
    CALL(evt_spmb_ph, 1, 6)
    CALL_CHILD(ltype_fly)
    HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_SLRB_HAND_ATTACK1")
    CALL_CHILD(spmb_hit)
    WAIT_FRAMES(8)
    CALL(evt_ltype_part_pos, LP_HAND_F, LW(0), LW(1), LW(2))
    SET_VALUE(LW(6), LP_FIST)
    CALL_CHILD(ltype_fly)
    CALL(evt_ltype_catch, LP_FIST, LP_HAND_F)
    CALL(evt_spmb_sfx, STRING("SFX_BS_SLRB_HAND_GET1"), 0)
    WAIT_FRAMES(24)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Mustache Cutter: its mustache spun out through one, on past, and back through on its way home; two hits, each its
 * own guard */
static EVT_BEGIN(ltype_cutter)
    SET_VALUE(LW(9), PTR(&sCutter))
    CALL_CHILD(spmb_target)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare)
    POSE(LT_CUT_WIND)
    CALL(evt_spmb_ph, 0, 12)
    CALL(evt_spmb_sfx, STRING("SFX_BS_SLRB_H_CUTTER1"), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(24)
    POSE(LT_CUT_GO)
    CALL(evt_ltype_launch, LP_HIGE, LP_BODY, STRING("A1|Z1"))
    CALL(evt_spmb_sfx, STRING("SFX_BS_SLRB_H_CUTTER_FLY1"), STRING("SFX_ENM_PATA_ATTACK1"))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    SET_VALUE(LW(6), LP_HIGE)
    CALL(evt_spmb_ph, 1, 6)
    CALL_CHILD(ltype_fly)
    HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_SLRB_H_CUTTER_RETURN1")
    CALL_CHILD(spmb_hit)
    /* (on past it, then back) */
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetFaceDirection, BTL_UNIT_SELF, LW(5))
    MULTIPLY(LW(5), 70)
    ADD(LW(0), LW(5))
    SET_VALUE(LW(6), LP_HIGE)
    CALL_CHILD(ltype_fly)
    WAIT_FRAMES(6)
    CALL(evt_spmb_sfx, STRING("SFX_BS_SLRB_H_CUTTER_RETURN1"), 0)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    SET_VALUE(LW(6), LP_HIGE)
    CALL_CHILD(ltype_fly)
    CALL(btlevtcmd_GetHp, LW(3), LW(0))
    IF_INT_GREATER(LW(0), 0)
        HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_SLRB_H_CUTTER_RETURN1")
        CALL_CHILD(spmb_hit)
    END_IF
    CALL(evt_ltype_part_pos, LP_BODY, LW(0), LW(1), LW(2))
    SET_VALUE(LW(6), LP_HIGE)
    CALL_CHILD(ltype_fly)
    CALL(evt_ltype_catch, LP_HIGE, 0)
    CALL(evt_spmb_sfx, STRING("SFX_BS_SLRB_H_CUTTER_RETURN2"), 0)
    WAIT_FRAMES(24)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* Hand Slam: both fists up and down; everyone on the ground */
MOVE_AREA(ltype_slam, sHandSlam, "A3a|A3", "A3c|A3b|A3", "SFX_BS_SLRB_HAND_ATTACK2", 1, 0, "SFX_ENM_WAN_LANDING1",
          "SFX_BS_LRB_OSITUBUSI1")

/* the robot breaks at half its HP: a shudder, a blast, and Mr. L jumps out from where its head was to his place */
static EVT_BEGIN(ltype_eject)
    CALL_CHILD(spmb_self_cam)
    POSE("D4a|D4|D1")
    CALL(evt_spmb_ph, 0, 15)
    CALL(evt_spmb_sfx, STRING("SFX_BS_LRB_DAMAGE1"), STRING("SFX_ENM_CHARGE1"))
    CALL(evt_btl_camera_shake_h, 0, 3, 0, 30, 0)
    WAIT_FRAMES(30)
    CALL(evt_ltype_part_pos, LP_BODY, LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("bomb"), 5, LW(0), LW(1), LW(2), FLOAT(1.5f), 0, 0, 0, 0, 0, 0, 0)
    CALL(evt_spmb_sfx, STRING("SFX_BS_SLRB_DEATH1"), STRING("SFX_ENM_BOMB_ATTACK2"))
    CALL(evt_btl_camera_shake_h, 0, 8, 0, 24, 0)
    CALL(evt_spmb_ph, 1, 4)
    WAIT_FRAMES(4)
    CALL(evt_ltype_eject_parts)
    CALL(evt_spmb_setup, 0)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_ltype_top, LW(1))
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    POSE(MRL_AIR)
    CALL(evt_spmb_sfx, STRING("SFX_BS_LUIGI_JUMP1"), STRING("SFX_FLD_NPC_LUIGI_JUMP1"))
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 24, FLOAT(0.0f), FLOAT(0.7f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 24, -1)
    POSE(MRL_LAND)
    CALL(evt_spmb_sfx, STRING("SFX_BS_LUIGI_LAND1"), 0)
    CALL(evt_spmb_ph, 2, 1)
    WAIT_FRAMES(12)
    SET_VALUE(LW(10), PTR("pc_spmb_ph5l"))
    CALL_CHILD(spmb_say)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* ---- Bonechill ---- */

MOVE_AREA(bone_breath, sFrostBreath, "A1a|A1", "A1b|A1c|A1", "SFX_BS_SINI_COLD_BREATH1", 0, 0, "SFX_BTL_DAMAGE_ICE1",
          "SFX_BS_SINI_HAGARE1")
MOVE_TOSS(bone_shard, sIceShard, "A2a|A2", "A2b|A2c|A2", "SFX_BS_SINI_ICE_CANON1", 1, 0, "SFX_BTL_DAMAGE_ICE1",
          "SFX_BS_SINI_TURARA_BREAK1")
MOVE_MELEE(bone_claw, sBoneClaw, "A3a|A3", "W1|R1", "A3b|A3", "SFX_BS_SINI_SAKEBI1", 0, "SFX_ENM_PATA_ATTACK1",
           "SFX_BS_SINI_WALL_HIT1")

/* Deep Freeze, gathered: the cold drawn in (no hit yet: the Blizzard is his next turn) */
static EVT_BEGIN(bone_gather)
    SET_VALUE(LW(12), PTR("A4a|A4"))
    SET_VALUE(LW(10), PTR("SFX_BS_SINI_HAGARE2"))
    CALL_CHILD(spmb_buff)
    CALL(evt_spmb_sfx, STRING("SFX_BS_SINI_TURARA_SHAKE1"), 0)
    CALL(evt_btl_camera_shake_h, 0, 3, 0, 40, 0)
    WAIT_FRAMES(40)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

MOVE_AREA(bone_blizzard, sBlizzard, "A4b|A4", "A4c|A4d|A4e|A4", "SFX_BS_SINI_ICE_CANON2", 1, 0,
          "SFX_BTL_DAMAGE_ICE1", "SFX_BS_SINI_TURARA_BREAK2")

/* ---- Count Bleck ---- */

MOVE_TOSS(bleck_orb, sVoidOrb, "A1a|A1", "A1b|A1c|A1", "SFX_BS_ZIGEN_MINIANKOKU_THROW1", 0, 1, "SFX_ENM_BOMB_ATTACK2",
          "SFX_BS_ZIGEN_ANKOKU_BOMB1")
MOVE_AREA(bleck_wave, sDarkWave, "A2a|A2", "A2b|A2c|A2", "SFX_BS_ZIGEN_ANKOKU_SHOOT1", 0, 0, "SFX_ENM_PATA_ATTACK1",
          "SFX_BS_ZIGEN_ANKOKU_ATTACK1")
MOVE_TOSS(bleck_curse, sCurse, "A3a|A3", "A3b|A3c|A3", "SFX_BS_ZIGEN_MINIANKOKU_THROW1", 1, 0, "SFX_ENM_CHARGE1",
          "SFX_BS_ZIGEN_SLOW_EFFECT1")

/* Chaos, gathered: the void drawn together over the party (its Burst on his next turn) */
static EVT_BEGIN(bleck_chaos)
    CALL(evt_spmb_cam, 1, BTL_UNIT_MARIO) /* (over the party: the whole stage) */
    POSE("A4a|A4")
    CALL(evt_spmb_ph, 0, 15)
    CALL(evt_spmb_sfx, STRING("SFX_BS_ZIGEN_MINIANKOKU_MAKE1"), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(30)
    CALL(btlevtcmd_GetPos, BTL_UNIT_MARIO, LW(0), LW(1), LW(2))
    ADD(LW(1), 70)
    CALL(evt_eff, STRING(""), STRING("mahorn"), 0, LW(0), LW(1), LW(2), FLOAT(2.2f), 2, 30, 0, 0, 0, 0, 0)
    CALL(evt_spmb_ph, 1, 10)
    CALL(evt_spmb_ph, 2, 40)
    CALL(evt_spmb_sfx, STRING("SFX_BS_ZIGEN_KASOKU_EFFECT1"), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(50)
    POSE("A4b|A4")
    WAIT_FRAMES(20)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

MOVE_AREA(bleck_burst, sVoidBurst, "A4c|A4d|A4", "A4e|A4f|A4g|A4", "SFX_BS_ZIGEN_HOLE1", 1, 1, "SFX_ENM_BOMB_ATTACK2",
          "SFX_BS_ZIGEN_ANKOKU_BOMB1")

/* the void's pull, after each of his moves in his phase: a quick 1 to everyone */
static EVT_BEGIN(bleck_pull)
    SET_VALUE(LW(9), PTR(&sVoidPull))
    CALL_CHILD(spmb_target_all)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL_CHILD(spmb_declare_all)
    CALL(evt_spmb_sfx, STRING("SFX_BS_ZIGEN_ANKOKU_SWALLOW1"), STRING("SFX_ENM_CHARGE1"))
    WAIT_FRAMES(20)
    HIT(0, "SFX_ENM_PATA_ATTACK1", "SFX_BS_ZIGEN_MINIANKOKU_SWALLOW1")
    CALL_CHILD(spmb_hit_all)
    WAIT_FRAMES(24)
    CALL_CHILD(spmb_idle)
    RETURN
EVT_END()

/* --- the turn --- */

/* in: the boss; out: its half-HP line's tag */
USER_FUNC(evt_spmb_line_tag) {
    static const char* const kLine[B_COUNT] = {"pc_spmb_ph0", "pc_spmb_ph1", "pc_spmb_ph2", "pc_spmb_ph3",
                                               "pc_spmb_ph4", "pc_spmb_ph5", "pc_spmb_ph6", "pc_spmb_ph7"};
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    (void)isFirstCall;
    evtSetValue(event, args[1], (EvtWord)kLine[bossOk(b) ? b : 0]);
    return EVT_RETURN_DONE;
}

/* LW(14): the boss (no move's script writes it) */
static EVT_BEGIN(spmb_attack)
    LABEL(5)
    CALL(evt_spmb_pick, LW(14), LW(13), LW(12))
    CALL(evt_mrl_scan_due, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        /* (Mr. L's first turn: his scan of Mario, its line saying what his copy line would) */
        CALL_CHILD(mrl_scan)
        IF_INT_EQUAL(LW(12), 2)
            SET_VALUE(LW(12), 0)
        END_IF
    END_IF
    IF_INT_EQUAL(LW(12), 1)
        CALL(evt_spmb_line_tag, LW(14), LW(10))
        IF_INT_NOT_EQUAL(LW(13), M_TRUE)
            IF_INT_NOT_EQUAL(LW(13), M_BROBOT)
                CALL_CHILD(spmb_say)
            END_IF
        END_IF
    END_IF
    IF_INT_GREATER(LW(12), 1)
        /* (Mr. L's copy or mock line, once each) */
        IF_INT_EQUAL(LW(12), 2)
            SET_VALUE(LW(10), PTR("pc_spmb_cp5"))
        ELSE
            SET_VALUE(LW(10), PTR("pc_spmb_mk5"))
        END_IF
        CALL_CHILD(spmb_say)
    END_IF
    CALL(evt_mrl_move, 1)
    SWITCH(LW(13))
        CASE_EQUAL(M_CHARGE)
            CALL_CHILD(chunks_charge)
        CASE_EQUAL(M_BLOCK)
            CALL_CHILD(chunks_block)
        CASE_EQUAL(M_BOUNCE)
            CALL_CHILD(chunks_bounce)
        CASE_EQUAL(M_PUMP)
            CALL_CHILD(chunks_pump)
        CASE_EQUAL(M_RAIN)
            CALL_CHILD(mimi_rain)
        CASE_EQUAL(M_KICK)
            CALL_CHILD(mimi_kick)
        CASE_EQUAL(M_MIMICRY)
            CALL_CHILD(mimi_mimicry)
        CASE_EQUAL(M_TRUE)
            CALL_CHILD(mimi_true)
        CASE_EQUAL(M_FLURRY)
            CALL_CHILD(mimi_flurry)
        CASE_EQUAL(M_SPIN)
            CALL_CHILD(mimi_spin)
        CASE_EQUAL(M_STORM)
            CALL_CHILD(mimi_storm)
        CASE_EQUAL(M_BOX)
            CALL_CHILD(dimentio_box)
        CASE_EQUAL(M_BARRAGE)
            CALL_CHILD(dimentio_barrage)
        CASE_EQUAL(M_SNAP)
            CALL_CHILD(dimentio_snap)
        CASE_EQUAL(M_CIAO)
            CALL_CHILD(dimentio_ciao)
        CASE_EQUAL(M_BURST)
            CALL_CHILD(dimentio_burst)
        CASE_EQUAL(M_CHOMP)
            CALL_CHILD(frack_chomp)
        CASE_EQUAL(M_SWEEP)
            CALL_CHILD(frack_sweep)
        CASE_EQUAL(M_POUND)
            CALL_CHILD(frack_pound)
        CASE_EQUAL(M_TONGUE)
            CALL_CHILD(francis_tongue)
        CASE_EQUAL(M_CBOMB)
            CALL_CHILD(francis_bomb)
        CASE_EQUAL(M_CAMO)
            CALL_CHILD(francis_camo)
        CASE_EQUAL(M_RAGE)
            CALL_CHILD(francis_rage)
        CASE_EQUAL(M_MJUMP)
            CALL_CHILD(mrl_jump)
        CASE_EQUAL(M_MHAMMER)
            CALL_CHILD(mrl_hammer)
        CASE_EQUAL(M_MSPIN)
            CALL_CHILD(mrl_spin)
        CASE_EQUAL(M_MKJUMP)
            CALL_CHILD(mrl_kjump)
        CASE_EQUAL(M_GREEN)
            CALL_CHILD(mrl_green)
        CASE_EQUAL(M_MOCK)
            CALL_CHILD(mrl_mock)
        CASE_EQUAL(M_BROBOT)
            CALL_CHILD(mrl_brobot)
        CASE_EQUAL(M_PUNCH)
            CALL_CHILD(brobot_punch)
        CASE_EQUAL(M_MISSILES)
            CALL_CHILD(brobot_missiles)
        CASE_EQUAL(M_BSTOMP)
            CALL_CHILD(brobot_stomp)
        CASE_EQUAL(M_EJECT)
            CALL_CHILD(ltype_eject)
        CASE_EQUAL(M_LPUNCH)
            CALL_CHILD(ltype_punch)
        CASE_EQUAL(M_LCUTTER)
            CALL_CHILD(ltype_cutter)
        CASE_EQUAL(M_LMISSILES)
            CALL_CHILD(ltype_missiles)
        CASE_EQUAL(M_LSLAM)
            CALL_CHILD(ltype_slam)
        CASE_EQUAL(M_BREATH)
            CALL_CHILD(bone_breath)
        CASE_EQUAL(M_SHARD)
            CALL_CHILD(bone_shard)
        CASE_EQUAL(M_CLAW)
            CALL_CHILD(bone_claw)
        CASE_EQUAL(M_GATHER)
            CALL_CHILD(bone_gather)
        CASE_EQUAL(M_BLIZZARD)
            CALL_CHILD(bone_blizzard)
        CASE_EQUAL(M_ORB)
            CALL_CHILD(bleck_orb)
        CASE_EQUAL(M_WAVE)
            CALL_CHILD(bleck_wave)
        CASE_EQUAL(M_CURSE)
            CALL_CHILD(bleck_curse)
        CASE_EQUAL(M_CHAOS)
            CALL_CHILD(bleck_chaos)
        CASE_EQUAL(M_VBURST)
            CALL_CHILD(bleck_burst)
    END_SWITCH
    CALL(evt_spmb_sfx_end)
    CALL(evt_mrl_move, 0)
    CALL(evt_spmb_again, LW(14), LW(0))
    IF_INT_EQUAL(LW(0), 1)
        WAIT_FRAMES(10)
        GOTO(5)
    END_IF
    IF_INT_EQUAL(LW(0), 2)
        WAIT_FRAMES(10)
        CALL_CHILD(bleck_pull)
        CALL(evt_spmb_sfx_end)
    END_IF
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

#define ATTACK(n, b)                                                                                                   \
    static EVT_BEGIN(n)                                                                                                \
        SET_VALUE(LW(14), b)                                                                                           \
        CALL_CHILD(spmb_attack)                                                                                        \
        RETURN                                                                                                         \
    EVT_END()
ATTACK(spmb_attack_0, B_OCHUNKS)
ATTACK(spmb_attack_1, B_MIMI)
ATTACK(spmb_attack_2, B_DIMENTIO)
ATTACK(spmb_attack_3, B_FRACKTAIL)
ATTACK(spmb_attack_4, B_FRANCIS)
ATTACK(spmb_attack_5, B_MRL)
ATTACK(spmb_attack_6, B_BONECHILL)
ATTACK(spmb_attack_7, B_BLECK)
#undef ATTACK

static EVT_BEGIN(spmb_wait)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(spmb_damage)
    SET_VALUE(LW(10), -2)
    SET_VALUE(LW(11), 1)
    CALL_CHILD(btldefaultevt_Damage)
    RETURN
EVT_END()

#define INIT(n, attack)                                                                                                \
    static EVT_BEGIN(n)                                                                                                \
        CALL(btlevtcmd_SetEventWait, BTL_UNIT_SELF, PTR(spmb_wait))                                                    \
        CALL(btlevtcmd_SetEventAttack, BTL_UNIT_SELF, PTR(attack))                                                     \
        CALL(btlevtcmd_SetEventDamage, BTL_UNIT_SELF, PTR(spmb_damage))                                                \
        CALL(btlevtcmd_SetEventConfusion, BTL_UNIT_SELF, PTR(btldefaultevt_Confuse))                                   \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_TURN, 0)                                                         \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_PHASE, 0)                                                        \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_COOL, 0)                                                         \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_ARMED, 0)                                                        \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_FORM, 0)                                                         \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_EXTRA, 0)                                                        \
        CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_DRAWN, 0)                                                        \
        CALL(evt_spmb_setup, -1)                                                                                       \
        CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                                  \
        RETURN                                                                                                         \
    EVT_END()
INIT(spmb_init_0, spmb_attack_0)
INIT(spmb_init_1, spmb_attack_1)
INIT(spmb_init_2, spmb_attack_2)
INIT(spmb_init_3, spmb_attack_3)
INIT(spmb_init_4, spmb_attack_4)
INIT(spmb_init_5, spmb_attack_5)
INIT(spmb_init_6, spmb_attack_6)
INIT(spmb_init_7, spmb_attack_7)
#undef INIT
static EvtWord* const kInit[B_COUNT] = {spmb_init_0, spmb_init_1, spmb_init_2, spmb_init_3,
                                        spmb_init_4, spmb_init_5, spmb_init_6, spmb_init_7};

static const char* const kName[B_COUNT] = {"pc_spmb_n0", "pc_spmb_n1", "pc_spmb_n2", "pc_spmb_n3",
                                           "pc_spmb_n4", "pc_spmb_n5", "pc_spmb_n6", "pc_spmb_n7"};
static const char* const kTattle[B_COUNT] = {"pc_spmb_t0", "pc_spmb_t1", "pc_spmb_t2", "pc_spmb_t3",
                                             "pc_spmb_t4", "pc_spmb_t5", "pc_spmb_t6", "pc_spmb_t7"};
static const char* const kNpc[B_COUNT] = {"pc_spmb_0", "pc_spmb_1", "pc_spmb_2", "pc_spmb_3",
                                          "pc_spmb_4", "pc_spmb_5", "pc_spmb_6", "pc_spmb_7"};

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

static PoseTableEntry sLimbPoses[2][POSE_ROWS];   /* a fist's, a foot's */
static PoseTableEntry sLFlyPoses[2][POSE_ROWS];   /* the flying fist's, the mustache's */

/* a fist or foot where it sits beside the body: (x ahead of it, y up, z towards the camera) at the disc's own size */
static void ltypeLimb(BattleUnitKindPart* p, int num, const Model* m, PoseTableEntry* poses, float x, float y,
                      float z) {
    partFrom(p, num, kName[B_MRL], m, LTYPE_DEF, poses);
    p->positionOffset.x = x * sLScale;
    p->positionOffset.y = y * sLScale;
    p->positionOffset.z = z * sLScale;
    p->attributes = PART_ATTR_NO_TRANSLUCENT_POSE | PART_ATTR_NOT_TARGETABLE | PART_ATTR_UNTATTLEABLE |
                    PART_ATTR_NO_SHADOW | PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS;
}

/* what flies (a fist, the mustache): at the stage's own place, its own size (evt_ltype_launch), hidden until then */
static void ltypeFlier(BattleUnitKindPart* p, int num, const Model* m, PoseTableEntry* poses) {
    fillPropPoses(poses, m);
    partFrom(p, num, kName[B_MRL], m, 0, poses);
    p->hitBaseOffset.y = 0.0f;
    p->hitCursorBaseOffset.y = 0.0f;
    p->attributes = PART_ATTR_NO_TRANSLUCENT_POSE | PART_ATTR_NOT_TARGETABLE | PART_ATTR_UNTATTLEABLE |
                    PART_ATTR_HIDDEN | PART_ATTR_NO_SHADOW | PART_ATTR_WORLD_POSITION | PART_ATTR_IGNORE_UNIT_SCALE |
                    PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS;
}

/* Mr. L's rematch's unit: Brobot L-type from the disc's parts (its body 65 over its feet, as its part table has it;
 * its fists and feet drawn LTYPE_LIMB over their files' size, the fists at its shoulders: below), its front the
 * model's -x (here x is ahead of it), all drawn down to LTYPE_FIT; and his own part, for when he jumps out
 * (evt_ltype_eject_parts) */
#define LT_FIST_LEN (48.0f * LTYPE_LIMB)          /* a fist drawn, wrist to knuckles */
#define LT_FIST_WRIST_F 52.0f                       /* the front fist's wrist, ahead of the body's middle */
#define LT_FIST_WRIST_B (40.0f + LT_FIST_LEN)       /* the back fist's, behind it (its knuckles clear of its back) */
#define LT_FIST_AHEAD (LT_FIST_WRIST_F + LT_FIST_LEN)
#define LT_FIST_BEHIND LT_FIST_WRIST_B
static void ltypeKindMake(void) {
    const int b = B_MRL;
    BattleUnitKind* k = &sKind[b];
    const Model *body = &sModel[b][MD_FORM], *mrl = &sModel[b][MD_MAIN];
    const Model *hand = &sModel[b][MD_HAND], *foot = &sModel[b][MD_FOOT], *hige = &sModel[b][MD_HIGE];
    const float tall = LTYPE_LIFT + body->bb[4];
    float bh, h, w;
    BattleUnitKindPart* p;
    sLScale = tall > 1.0f ? LTYPE_FIT / tall : 0.43f;
    bh = (body->bb[4] - body->bb[1]) * sLScale;
    h = tall * sLScale;
    w = (LT_FIST_AHEAD + LT_FIST_BEHIND) * sLScale; /* (from the front fist's knuckles to the back fist's wrist) */
    mirrorPowers(1);
    /* his own, on foot */
    fillPoses(sPoses[b][0], mrl);
    partFrom(&sFormPart[b][0], 1, kName[b], mrl, LTYPE_DEF_FOOT, sPoses[b][0]);
    /* the robot */
    fillPoses(sPoses[b][1], body);
    p = &sLParts[LP_BODY - 1];
    partFrom(p, LP_BODY, "pc_spmb_n5l", body, LTYPE_DEF, sPoses[b][1]);
    p->positionOffset.y = LTYPE_LIFT * sLScale;
    p->hitBaseOffset.y = bh * 0.5f;
    p->hitCursorBaseOffset.y = bh;
    p->hitHeight = (s16)bh;
    p->shadowSize = (s16)(w < 120.0f ? w : 120.0f);
    fillPropPoses(sPropPoses[b], &sModel[b][MD_PROP]);
    p = &sLParts[LP_MISSILE - 1];
    partFrom(p, LP_MISSILE, kName[b], &sModel[b][MD_PROP], 0, sPropPoses[b]);
    p->hitBaseOffset.y = 0.0f;
    p->hitCursorBaseOffset.y = 0.0f;
    p->attributes = PART_ATTR_NO_TRANSLUCENT_POSE | PART_ATTR_NOT_TARGETABLE | PART_ATTR_UNTATTLEABLE |
                    PART_ATTR_HIDDEN | PART_ATTR_NO_SHADOW | PART_ATTR_WORLD_POSITION | PART_ATTR_IGNORE_UNIT_SCALE |
                    PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS;
    fillPoses(sLimbPoses[0], hand);
    fillPoses(sLimbPoses[1], foot);
    /* the fists at its shoulders, one each side of it and clear of it: each file's fist reaches ahead of its wrist
       (its box -49.5..-1.5), so the front one's wrist sits just past the body's front (its box -45.9: ahead) and
       the back one's a fist's length behind its back (33.7); a little apart in depth, both in sight. (The disc's
       own table puts them at its base, (-50, 70, -100) and (85, 80, 100), moved there by the game's own scripts:
       drawn there, they sat over its waist.) The feet under it, apart, at their disc places nearer in depth */
    ltypeLimb(&sLParts[LP_HAND_F - 1], LP_HAND_F, hand, sLimbPoses[0], LT_FIST_WRIST_F, LTYPE_LIFT + 38.0f, -15.0f);
    ltypeLimb(&sLParts[LP_HAND_B - 1], LP_HAND_B, hand, sLimbPoses[0], -LT_FIST_WRIST_B, LTYPE_LIFT + 44.0f, 15.0f);
    ltypeLimb(&sLParts[LP_FOOT_F - 1], LP_FOOT_F, foot, sLimbPoses[1], -30.0f, 0.0f, -25.0f);
    ltypeLimb(&sLParts[LP_FOOT_B - 1], LP_FOOT_B, foot, sLimbPoses[1], 30.0f, 0.0f, 25.0f);
    ltypeFlier(&sLParts[LP_FIST - 1], LP_FIST, hand, sLFlyPoses[0]);
    ltypeFlier(&sLParts[LP_HIGE - 1], LP_HIGE, hige, sLFlyPoses[1]);
    memset(k, 0, sizeof(*k));
    k->unitType = (BattleUnitType)kBoss[b].type;
    k->name = "pc_spmb_n5l";
    k->maxHp = LTYPE_HP;
    k->level = LTYPE_LEVEL;
    k->bonusExp = LTYPE_EXP;
    k->baseCoin = LTYPE_COINS;
    k->pbSoftCap = 9999;
    k->itemStealParam = 30;
    k->width = (s16)(w > 110.0f ? 110.0f : w);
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
    k->numParts = LP_COUNT;
    k->parts = sLParts;
    k->initEventCode = kInit[b];
    k->dataTable = sData;
    printf("[spmb] Brobot L-type: a/%s on a/%s, a/%s, a/%s, drawn at %.2f (%.0f tall), %d HP\n", body->as[0] ? kBoss[b].model2 : "?",
           kLtypeFile[1], kLtypeFile[0], kLtypeFile[2], sLScale, h, LTYPE_HP);
    fflush(stdout);
}

/* the boss's unit, its parts and its poses, from its models as they're drawn */
static void kindMake(int b) {
    BattleUnitKind* k = &sKind[b];
    const Model* m;
    float h0, w0, h, w;
    if (b == B_MRL) {
        mirrorStart();
        mirrorPowers(0);
        if (sRematch) {
            ltypeKindMake();
            return;
        }
    }
    m = drawnModel(b, 0);
    h0 = (m->bb[4] - m->bb[1]) * m->scale, w0 = (m->bb[3] - m->bb[0]) * m->scale;
    h = h0 < 20.0f ? 20.0f : h0 > 130.0f ? 130.0f : h0, w = w0 < 24.0f ? 24.0f : w0 > 110.0f ? 110.0f : w0;
    if (b == B_MRL) {
        h = 40.0f; /* (his box reads under half what's drawn: as tall as Luigi, MRL_SCALE) */
    }
    fillPoses(sPoses[b][0], m);
    partFrom(&sParts[b][0], 1, kName[b], m, kBoss[b].def, sPoses[b][0]);
    if (hasModel(b, MD_FORM)) {
        fillPoses(sPoses[b][1], &sModel[b][MD_FORM]);
        partFrom(&sFormPart[b][0], 1, kName[b], &sModel[b][MD_FORM], kBoss[b].def2, sPoses[b][1]);
    } else {
        memcpy(sPoses[b][1], sPoses[b][0], sizeof(sPoses[b][0]));
        sFormPart[b][0] = sParts[b][0];
        sFormPart[b][0].defense = &sDef[kBoss[b].def2];
    }
    if (hasModel(b, MD_PROP)) {
        fillPropPoses(sPropPoses[b], &sModel[b][MD_PROP]);
        partFrom(&sParts[b][1], 2, kName[b], &sModel[b][MD_PROP], 0, sPropPoses[b]);
        sParts[b][1].hitBaseOffset.y = 0.0f;
        sParts[b][1].hitCursorBaseOffset.y = 0.0f;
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
USER_FUNC(evt_spmb_battle) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    NpcEntry* npc = bossOk(b) ? npcNameToPtr_NoAssert(kNpc[b]) : NULL;
    const NpcSetupBattleInfo* stage = stageInfo();
    TattleEntry* tattle;
    (void)isFirstCall;
    evtSetValue(event, args[1], 0);
    if (b == B_MRL && sRematch && !ltypeOk()) {
        sRematch = 0; /* (its parts not all there: his first fight) */
    }
    if (npc == NULL || stage == NULL || !portSpmBossesOn() || !modelsMade(b)) {
        printf("[spmb] %s: no fight (%s)\n", bossOk(b) ? kBoss[b].english : "?",
               npc == NULL ? "no NPC" : stage == NULL ? "no stage" : !portSpmBossesOn() ? "off" : "no model");
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    kindMake(b);
    portBossRefightSet(kBoss[b].english, rematchOn(b) ? 7 : kAfter[b]); /* (Mr. L's rematch: after chapter 7) */
    /* its name and Tattle: its own unit type's entry, ours while it fights (tattleGiveBack after) */
    tattleGiveBack();
    tattle = battleGetUnitMonosiriPtr(kBoss[b].type);
    if (tattle != NULL) {
        sTattleKept = *tattle;
        sTattleType = kBoss[b].type;
        const int shown = rematchOn(b) ? MD_FORM : MD_MAIN;
        tattle->enemyTag = rematchOn(b) ? "pc_spmb_n5l" : kName[b];
        tattle->tattleBtlTag = rematchOn(b) ? "pc_spmb_t5l" : kTattle[b];
        tattle->modelName = sModel[b][shown].as;
        tattle->poseName = pick(&sModel[b][shown], P_STAND);
        /* (the card's place line: the stand-in type's own entry has none, "No messages." on the card) */
        tattle->locationTag = "pc_spmb_loc";
    }
    portTattlesPlusFoe(kBoss[b].type, rematchOn(b) ? "spmb_ltype" : kBoss[b].key);
    memset(&sUnit, 0, sizeof(sUnit));
    sUnit.unitKindParams = &sKind[b];
    sUnit.alliance = 1;
    sUnit.attackPhase = BATTLE_PHASE_ENEMY;
    /* (where the game's first enemy stands, its width clear of the middle: at 90, where its own bosses stand,
       Mario's Jump camera, homing on him and a boss this small, framed him half off the left at 4:3) */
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
    sInfo.bgmName = "BGM_CHUBOSS_BATTLE1";  /* (the disc's theme in its place: portSpmBossMusicFor) */
    npcSetupBattleInfo(npc, &sInfo);
    sFighting = b;
    portDiscoverUsed("spm_bosses");
    printf("[spmb] %s: the fight is set (model %s%s%s%s%s, unit type %d, %dx%d, stage %s)\n", kBoss[b].english,
           sModel[b][MD_MAIN].as, hasModel(b, MD_FORM) ? ", its second form " : "",
           hasModel(b, MD_FORM) ? sModel[b][MD_FORM].as : "", hasModel(b, MD_PROP) ? ", throws " : "",
           hasModel(b, MD_PROP) ? sModel[b][MD_PROP].as : "", kBoss[b].type, sKind[b].width, sKind[b].height,
           stage->name != NULL ? stage->name : "?");
    if (rematchOn(b)) {
        printf("[spmb] Mr. L: his rematch, in Brobot L-type (%d HP, Attack 6)\n", LTYPE_HP);
    }
    fflush(stdout);
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

int portSpmBossTattleCardIs(int kind) {
    return sTattleType >= 0 && kind == sTattleType;
}

/* in: the boss, the result (1 won); out: 1 its first win on this file (its badge given) */
USER_FUNC(evt_spmb_end) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    const int result = evtGetValue(event, args[1]);
    int first = 0;
    (void)isFirstCall;
    sFighting = -1;
    tattleGiveBack();
    if (rematchOn(b) && result == 1) {
        first = !swGet(PORT_GSWF_SPM_REMATCH_FIRST);
        swSet(PORT_GSWF_SPM_REMATCH_FIRST);
    } else if (bossOk(b) && result == 1) {
        first = !beaten(b);
        swByteSet(PORT_GSW_SPM_BOSSES_FIRST, swByteGet(PORT_GSW_SPM_BOSSES_FIRST) | (1 << b));
    }
    printf("[spmb] %s: %s%s (battle result %d)\n", rematchOn(b) ? "Brobot L-type" : bossOk(b) ? kBoss[b].english : "?",
           result == 1 ? "won" : result == 3 ? "lost" : "left", first ? ", the first win: its badge" : "", result);
    fflush(stdout);
    evtSetValue(event, args[2], first);
    return EVT_RETURN_DONE;
}

/* in: the boss; out: its badge, where it drops (by its NPC) */
USER_FUNC(evt_spmb_reward) {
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
    evtSetValue(event, args[1], rematchOn(b) ? LTYPE_REWARD : kBoss[bossOk(b) ? b : 0].reward);
    evtSetValue(event, args[2], (EvtWord)(int)x);
    evtSetValue(event, args[3], (EvtWord)(int)(y + 30.0f));
    evtSetValue(event, args[4], (EvtWord)(int)z);
    return EVT_RETURN_DONE;
}

/* in: the boss; out: its challenge, its "not now", its win line (tags), its NPC's name */
USER_FUNC(evt_spmb_tags) {
    static const char* const kAsk[B_COUNT] = {"pc_spmb_ask0", "pc_spmb_ask1", "pc_spmb_ask2", "pc_spmb_ask3",
                                              "pc_spmb_ask4", "pc_spmb_ask5", "pc_spmb_ask6", "pc_spmb_ask7"};
    static const char* const kNo[B_COUNT] = {"pc_spmb_no0", "pc_spmb_no1", "pc_spmb_no2", "pc_spmb_no3",
                                             "pc_spmb_no4", "pc_spmb_no5", "pc_spmb_no6", "pc_spmb_no7"};
    static const char* const kWin[B_COUNT] = {"pc_spmb_win0", "pc_spmb_win1", "pc_spmb_win2", "pc_spmb_win3",
                                              "pc_spmb_win4", "pc_spmb_win5", "pc_spmb_win6", "pc_spmb_win7"};
    EvtWord* args = event->args;
    int b = evtGetValue(event, args[0]);
    (void)isFirstCall;
    b = bossOk(b) ? b : 0;
    evtSetValue(event, args[1], (EvtWord)kAsk[b]);
    evtSetValue(event, args[2], (EvtWord)kNo[b]);
    evtSetValue(event, args[3], (EvtWord)(rematchOn(b) ? "pc_spmb_win5l" : kWin[b]));
    evtSetValue(event, args[4], (EvtWord)kNpc[b]);
    return EVT_RETURN_DONE;
}

/* in: the boss: its voice under its challenge (the disc's) */
USER_FUNC(evt_spmb_voice) {
    const int b = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (bossOk(b)) {
        pixlSfx(kBoss[b].speech, NULL);
    }
    return EVT_RETURN_DONE;
}

/* in: the boss; out: its dropped badge's item name (the item entry's, any unique word) */
USER_FUNC(evt_spmb_item_name) {
    static const char* const kItemName[B_COUNT] = {"pc_spmb_item0", "pc_spmb_item1", "pc_spmb_item2",
                                                   "pc_spmb_item3", "pc_spmb_item4", "pc_spmb_item5",
                                                   "pc_spmb_item6", "pc_spmb_item7"};
    const int b = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], (EvtWord)(rematchOn(b) ? "pc_spmb_item5l" : kItemName[bossOk(b) ? b : 0]));
    return EVT_RETURN_DONE;
}

/* in: 1 Mr. L's rematch is the fight asked for, 0 his first (any other boss: 0) */
USER_FUNC(evt_mrl_rematch_set) {
    sRematch = evtGetValue(event, event->args[0]) != 0;
    (void)isFirstCall;
    return EVT_RETURN_DONE;
}

/* out: 1 when Mr. L's rematch is offered (beaten once, after chapter 7, Brobot L-type's parts on the disc) */
USER_FUNC(evt_mrl_rematch_due) {
    const int due = ltypeDue() && ltypeOk();
    static int sSaid = -1;
    (void)isFirstCall;
    if (sSaid != due) {
        sSaid = due;
        printf("[spmb] Mr. L's rematch, Brobot L-type: %s\n", due ? "offered" : "not yet");
        fflush(stdout);
    }
    evtSetValue(event, event->args[0], due);
    return EVT_RETURN_DONE;
}

/* LW(14): the boss, LW(10..13) its tags (evt_spmb_tags): its fight, then its win and first win's badge */
static EVT_BEGIN(spmb_talk_fight)
    CALL(evt_spmb_battle, LW(14), LW(1))
    IF_INT_EQUAL(LW(1), 0)
        RETURN
    END_IF
    CALL(evt_npc_battle_start, LW(13))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_spmb_end, LW(14), LW(0), LW(1))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_msg_print, 0, LW(12), 0, LW(13))
        IF_INT_EQUAL(LW(1), 1)
            CALL(evt_spmb_reward, LW(14), LW(5), LW(6), LW(7), LW(8))
            CALL(evt_spmb_item_name, LW(14), LW(9))
            /* (handed to Mario at once: the win's bit is already saved, so a badge left on the floor would be lost)
               */
            CALL(evt_item_entry, LW(9), LW(5), LW(6), LW(7), LW(8), ITEM_ENTRY_FIXED, -1, 0)
            CALL(evt_item_flag_on, LW(9), ITEM_FLAG_NO_TOUCH)
            CALL(evt_item_get_item, LW(9))
        END_IF
    END_IF
    RETURN
EVT_END()

/* LW(14): the boss talked to */
static EVT_BEGIN(spmb_talk_common)
    CALL(evt_mrl_rematch_set, 0)
    CALL(evt_spmb_tags, LW(14), LW(10), LW(11), LW(12), LW(13))
    CALL(evt_spmb_voice, LW(14))
    CALL(evt_msg_print, 0, LW(10), 0, LW(13))
    CALL(evt_msg_select, 0, STRING("pc_spmb_rows"))
    CALL(evt_msg_continue)
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(evt_msg_print, 0, LW(11), 0, LW(13))
        RETURN
    END_IF
    CALL_CHILD(spmb_talk_fight)
    RETURN
EVT_END()

/* Mr. L: once his rematch is due, his challenge offers it first, his first fight second */
static EVT_BEGIN(mrl_talk)
    SET_VALUE(LW(14), B_MRL)
    CALL(evt_mrl_rematch_due, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        CALL_CHILD(spmb_talk_common)
        RETURN
    END_IF
    CALL(evt_mrl_rematch_set, 0)
    CALL(evt_spmb_tags, LW(14), LW(10), LW(11), LW(12), LW(13))
    CALL(evt_spmb_voice, LW(14))
    CALL(evt_msg_print, 0, STRING("pc_spmb_ask5l"), 0, LW(13))
    CALL(evt_msg_select, 0, STRING("pc_spmb_rows5l"))
    CALL(evt_msg_continue)
    IF_INT_EQUAL(LW(0), 2)
        CALL(evt_msg_print, 0, LW(11), 0, LW(13))
        RETURN
    END_IF
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_mrl_rematch_set, 1)
        CALL(evt_spmb_tags, LW(14), LW(10), LW(11), LW(12), LW(13))
    END_IF
    CALL_CHILD(spmb_talk_fight)
    RETURN
EVT_END()

#define TALK(n, b)                                                                                                     \
    static EVT_BEGIN(n)                                                                                                \
        SET_VALUE(LW(14), b)                                                                                           \
        CALL_CHILD(spmb_talk_common)                                                                                   \
        RETURN                                                                                                         \
    EVT_END()
TALK(spmb_talk_0, B_OCHUNKS)
TALK(spmb_talk_1, B_MIMI)
TALK(spmb_talk_2, B_DIMENTIO)
TALK(spmb_talk_3, B_FRACKTAIL)
TALK(spmb_talk_4, B_FRANCIS)
TALK(spmb_talk_6, B_BONECHILL)
TALK(spmb_talk_7, B_BLECK)
#undef TALK
static EvtWord* const kTalk[B_COUNT] = {spmb_talk_0, spmb_talk_1, spmb_talk_2, spmb_talk_3,
                                        spmb_talk_4, mrl_talk,    spmb_talk_6, spmb_talk_7};

/* the disc's boss theme while its fight starts (music_pc.c): the battle track the fight asked for */
int portSpmBossMusicFor(int id, char* path, size_t pathSize, char* name, size_t nameSize) {
    const char* bgm;
    const SpmBoss* b;
    int i, n;
    if (sFighting < 0 || sFighting >= B_COUNT || !portSpmLinked() || (bgm = portBgmName(id)) == NULL ||
        strcmp(bgm, "BGM_CHUBOSS_BATTLE1") != 0) {
        return 0;
    }
    b = &kBoss[sFighting];
    n = portSpmFileCount();
    for (i = 0; i < n; i++) {
        const char* p = portSpmFilePath(i);
        const char* base = strrchr(p, '/');
        const size_t len = strlen(p);
        base = base != NULL ? base + 1 : p;
        if (strncmp(base, b->stream, strlen(b->stream)) == 0 && len > 6 && strcmp(p + len - 6, ".brstm") == 0) {
            snprintf(path, pathSize, "spm:%s", p); /* (spm_pc.c's music path: portSpmIsMusicPath) */
            snprintf(name, nameSize, "%.*s", (int)(strlen(base) - 6), base);
            return 1;
        }
    }
    return 0;
}

/* ================================================================== in Star Haven */

static NpcSetupInfo sSetup[B_COUNT];
static NpcTribeInfo sTribe[B_COUNT];
static int sAsked[B_COUNT];   /* this visit's spawn asked for */
static float sClaim[B_COUNT][2]; /* this visit's spots taken (x, z) */
static int sClaimed[B_COUNT];

/* a spot's floor (straight down from high over it: the room's ground, or the raised floor before the Door) */
static int floorAt(float x, float z, float* y) {
    float hx, hy, hz, nx, ny, nz, dist = 1000.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, 400.0f, z, 0.0f, -1.0f, 0.0f) == NULL) {
        return 0;
    }
    *y = hy;
    return 1;
}

/* 1 if (x, z) stands clear of every NPC in the room (but b's own), the other bosses' spots and Mario's way in */
static int spotClear(int b, float x, float z) {
    NpcWork* nw = npcGetWorkPtr();
    int i;
    if (hypotf(x - ARRIVE_X, z - ARRIVE_Z) < ARRIVE_CLEAR) {
        return 0;
    }
    for (i = 0; i < B_COUNT; i++) {
        if (i != b && sClaimed[i] && hypotf(x - sClaim[i][0], z - sClaim[i][1]) < SPOT_CLEAR) {
            return 0;
        }
    }
    for (i = 0; nw != NULL && i < nw->total; i++) {
        const NpcEntry* n = &nw->entries[i];
        if ((n->flags & NPC_FLAG_USED) && strcmp(n->description, kNpc[b]) != 0 &&
            hypotf(x - n->position.x, z - n->position.z) < SPOT_CLEAR) {
            return 0;
        }
    }
    return 1;
}

/* the boss's NPC on a townsperson's tribe (as the Haven's partners: a Toad's), its animations its model's own, its
 * size what's drawn */
USER_FUNC(evt_spmb_set_tribe) {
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
    stand = pick(m, P_STAND);
    talk = pick(m, P_TALK);
    sTribe[b] = *tribe;
    sTribe[b].initialAnim = stand;
    sTribe[b].stopAnimation = stand;
    sTribe[b].stayAnim = stand;
    sTribe[b].talkAnim = talk;
    sTribe[b].walkAnimation = stand;
    sTribe[b].runAnimation = stand;
    npc->tribe = &sTribe[b];
    npc->scale.x = npc->scale.y = npc->scale.z = m->scale;
    npc->width = (m->bb[3] - m->bb[0]) * m->scale * 0.8f;
    npc->height = (m->bb[4] - m->bb[1]) * m->scale;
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
USER_FUNC(evt_spmb_pose) {
    EvtWord* args = event->args;
    const int b = evtGetValue(event, args[0]);
    const float ry = (float)evtGetValue(event, args[1]);
    NpcEntry* npc = bossOk(b) ? npcNameToPtr_NoAssert(kNpc[b]) : NULL;
    (void)isFirstCall;
    if (npc != NULL) {
        const Model* m = &sModel[b][MD_MAIN];
        snprintf(npc->stayAnim, sizeof(npc->stayAnim), "%s", pick(m, P_STAND));
        snprintf(npc->talkAnim, sizeof(npc->talkAnim), "%s", pick(m, P_TALK));
        snprintf(npc->currentAnim, sizeof(npc->currentAnim), "%s", pick(m, P_STAND));
        animPoseSetAnim(npc->poseId, npc->currentAnim, TRUE);
        npc->scale.x = npc->scale.y = npc->scale.z = m->scale;
        npc->direction = ry;
    }
    return EVT_RETURN_DONE;
}

/* LW(0) the boss, LW(1) its NPC's name, LW(2) its model, LW(3..5) where, LW(6) the way it faces, LW(7) its setup */
static EVT_BEGIN(spmb_spawn)
    CALL(evt_npc_entry, LW(1), LW(2))
    CALL(evt_spmb_set_tribe, LW(0))
    CALL(evt_npc_set_position, LW(1), LW(3), LW(4), LW(5))
    CALL(evt_npc_set_ry, LW(1), LW(6))
    CALL(evt_npc_setup, LW(7))
    CALL(evt_spmb_pose, LW(0), LW(6))
    RETURN
EVT_END()

static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

static int wanted(int b) {
    return portSpmBossesHaven() && strcmp(gp->currentMapName, HAVEN_MAP) == 0 && due(b) &&
           marioGetPtr() != NULL && marioGetPtr()->characterId == 0;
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
        found = spotClear(b, x, z) && floorAt(x, z, &y) && y < FLOOR_MAX;
    }
    if (!found) {
        printf("[spmb] %s: no clear spot with a floor in %s: stays away\n", kBoss[b].english, HAVEN_MAP);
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
    e = evtEntry(spmb_spawn, 10, 0);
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
    printf("[spmb] %s waits in Star Haven at %.0f %.0f %.0f (%s)%s\n", kBoss[b].english, x, y, z,
           k == 1 ? "its own spot" : "a shared spot", beaten(b) ? ", beaten on this file" : "");
    fflush(stdout);
    portDiscoverReady("spm_bosses");
}

/* Before the frame (marioStMain's pre hook): one no longer wanted (the setting off, the disc unlinked) gone;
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

/* tests ($TTYD_SPMB_TEST=<boss>): once a game runs, the story at the boss's point if it's short of it, and Mario in
 * Star Haven, set down beside the boss once it stands */

/* the chapter each boss waits after (the top's table) */
static const signed char kAfter[B_COUNT] = {2, 4, 6, 1, 3, 5, 7, 8};

/* Mario as a first playthrough has him at the boss's point: the Stage kit of the chapter after its own (chapters
 * kit 8 for Count Bleck), unless the file is further on; $TTYD_SPMB_KIT=0: as the file is. A story jump leaves him
 * at level 1, 1 a stomp: the first recorded fight took 41 hits */
static int testLtype(int b) {
    const char* e = getenv("TTYD_SPMB_LTYPE");
    return b == B_MRL && e != NULL && atoi(e) != 0;
}

static void testKit(int b) {
    const char* e = getenv("TTYD_SPMB_KIT");
    const int after = testLtype(b) ? 7 : kAfter[b]; /* (Mr. L's rematch: after chapter 7) */
    const int chapter = after + 1 > PORT_CHAPTERS ? PORT_CHAPTERS : after + 1;
    const PouchData* p = pouchGetPtr();
    int level;
    if ((e != NULL && atoi(e) == 0) || p == NULL || p->level >= 6 + 2 * after) {
        return;
    }
    level = portChapterStageKitFor(chapter);
    printf("[spmb] test: Mario with chapter %d's kit (level %d, boots %d, hammer %d)\n", chapter, level,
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

static void testFrame(void) {
    static int sAskedRoom, sPlaced, sCtrl;
    const char* e = getenv("TTYD_SPMB_TEST");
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
        if (testLtype(b)) {
            /* (his rematch: after chapter 7, his first fight won) */
            if (swByteGet(0) < LTYPE_STORY) {
                swByteSet(0, LTYPE_STORY);
            }
            swByteSet(PORT_GSW_SPM_BOSSES_FIRST, swByteGet(PORT_GSW_SPM_BOSSES_FIRST) | (1 << B_MRL));
            printf("[spmb] test: Mr. L's rematch (his first fight marked won)\n");
        }
        printf("[spmb] test: to Star Haven for %s\n", kBoss[b].english);
        testKit(b);
        fflush(stdout);
        if (strcmp(gp->currentMapName, HAVEN_MAP) != 0) {
            marioStSystemLevel(0);
            seqSetSeq(SEQ_MAP_CHANGE, HAVEN_MAP, "e_bero");
            return;
        }
    }
    /* (once Mario has had the controls a second: the first frame he had them was mid walk-in, which then carried
       him back to the east door, and every "boss" still showed the doorway's wall) */
    sCtrl = strcmp(gp->currentMapName, HAVEN_MAP) == 0 && marioChkCtrl() ? sCtrl + 1 : 0;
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
            printf("[spmb] test: Mario beside %s (%.0f, %.0f)\n", kBoss[b].english, x, z);
            fflush(stdout);
        }
    } else if (sPlaced > 0 && sPlaced++ == 240) {
        /* (where the room's camera looks once it has settled on him: the rows' "boss" stills) */
        const CameraEntry* cam = camGetPtr(CAMERA_3D);
        const NpcEntry* npc = npcNameToPtr_NoAssert(kNpc[b]);
        if (cam != NULL && npc != NULL && marioGetPtr() != NULL) {
            printf("[spmb] test: the camera at %.0f %.0f %.0f looks at %.0f %.0f %.0f; Mario %.0f %.0f, %s %.0f %.0f\n",
                   cam->cameraPos.x, cam->cameraPos.y, cam->cameraPos.z, cam->cameraAt.x, cam->cameraAt.y,
                   cam->cameraAt.z, marioGetPtr()->position.x, marioGetPtr()->position.z, kBoss[b].english,
                   npc->position.x, npc->position.z);
            fflush(stdout);
        }
    }
}

/* --- the Pixls each boss frees (spm.h portSpmPixlJoinByBoss): while one waits on it, its face over the boss's head,
 * as a Paper Mario 64 boss wears its partner's (pm64_story_aurora.c's badge, portBossBadgeDraw); two take turns */
#define BADGE_FADE 10
#define BADGE_TURN 150 /* frames each of two faces */
static int sBadgeFade[B_COUNT], sBadgeWho[B_COUNT], sBadgeLift[B_COUNT];
static unsigned sBadgeTick;

static void badgeDisp(CameraId camId, void* param) {
    const int b = (int)(intptr_t)param;
    const NpcEntry* npc = bossOk(b) ? npcNameToPtr_NoAssert(kNpc[b]) : NULL;
    const void* face;
    float top[3];
    int size = 0;
    const AnimationPose* pose;
    const AnimationPoseData* data;
    float lift;
    if (npc == NULL || sBadgeWho[b] <= 0 || (face = portSpmPixlFace(sBadgeWho[b], &size)) == NULL) {
        return;
    }
    /* over its head as its animation draws it: the animation's own box's top (the file's box can be far off what's
       drawn: Fracktail coils up to many times it), else the NPC's height */
    lift = npc->height;
    pose = npc->poseId >= 0 ? animPoseGetAnimPosePtr(npc->poseId) : NULL;
    data = pose != NULL ? animPoseGetAnimBaseDataPtr(npc->poseId) : NULL;
    if (data != NULL && data->anims != NULL && pose->animId >= 0 && data->anims[pose->animId].data != NULL) {
        const float top = data->anims[pose->animId].data->bboxMax.y * npc->scale.y;
        if (top > lift && top < 300.0f) {
            lift = top;
        }
    }
    if (b == B_FRACKTAIL) {
        lift += 40.0f; /* (its head reared over its coils, above its animation's box: the badge sat on its neck) */
    }
    if (sBadgeLift[b] != (int)lift) {
        sBadgeLift[b] = (int)lift;
        printf("[spmb] %s's badge: %d over its feet\n", kBoss[b].english, (int)lift);
        fflush(stdout);
    }
    top[0] = npc->position.x;
    top[1] = npc->position.y + lift;
    top[2] = npc->position.z;
    portBossBadgeDraw(camId, top, face, size, (float)sBadgeFade[b] / (float)BADGE_FADE,
                      sinf((float)sBadgeTick * 0.07f + (float)b * 1.3f) * 1.5f + 1.5f);
}

static void badgesFrame(void) {
    static int sLogged[B_COUNT];
    const int shown = portBossBadgesShown();
    int b;
    sBadgeTick++;
    for (b = 0; b < B_COUNT; b++) {
        NpcEntry* npc = npcNameToPtr_NoAssert(kNpc[b]);
        int who[2], n = npc != NULL ? portSpmBossBrings(b, who) : 0, want, now;
        now = n == 2 && (sBadgeTick / BADGE_TURN) % 2 != 0 ? who[1] : who[0];
        want = shown && n > 0 && !(npc->flags & NPC_FLAG_HIDDEN);
        if (n > 0 && sBadgeWho[b] != now && sBadgeFade[b] > 0) {
            want = 0; /* (the next face once this one has gone) */
        } else if (n > 0) {
            sBadgeWho[b] = now;
        }
        sBadgeFade[b] = want ? (sBadgeFade[b] < BADGE_FADE ? sBadgeFade[b] + 1 : BADGE_FADE)
                             : (sBadgeFade[b] > 0 ? sBadgeFade[b] - 1 : 0);
        if (npc != NULL && sLogged[b] != (n > 0 ? 1 + n : 1)) { /* (the tests' record: each time it changes) */
            sLogged[b] = n > 0 ? 1 + n : 1;
            printf("[spmb] %s's badge: %s%s%s\n", kBoss[b].english, n > 0 ? portSpmPixlName(who[0]) : "none",
                   n > 1 ? " and " : "", n > 1 ? portSpmPixlName(who[1]) : "");
            fflush(stdout);
        } else if (npc == NULL) {
            sLogged[b] = 0;
        }
        if (npc != NULL && sBadgeFade[b] > 0) {
            dispEntry(CAMERA_3D, dispCalcZ(&npc->position), 2, badgeDisp, (void*)(intptr_t)b);
        }
    }
}

static void frameHook(void) {
    int b;
    const int seq = seqGetSeq();
    testFrame();
    mirrorFacing();
    ltypeLimbs();
    if (seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_GAME_OVER || seq == SEQ_MAP_CHANGE) {
        memset(sAsked, 0, sizeof(sAsked));
        memset(sClaimed, 0, sizeof(sClaimed));
        memset(sBadgeFade, 0, sizeof(sBadgeFade));
        if (seq != SEQ_MAP_CHANGE) {
            sFighting = -1;
            sRematch = 0;
            tattleGiveBack();
        }
    }
    if (!inField()) {
        return;
    }
    if (strcmp(gp->currentMapName, HAVEN_MAP) != 0) {
        memset(sAsked, 0, sizeof(sAsked));
        memset(sClaimed, 0, sizeof(sClaimed));
        memset(sBadgeFade, 0, sizeof(sBadgeFade));
        return;
    }
    badgesFrame();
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
    {"pc_spmb_n0", "O'Chunks", 0},
    {"pc_spmb_n1", "Mimi", 0},
    {"pc_spmb_n2", "Dimentio", 0},
    {"pc_spmb_n3", "Fracktail", 0},
    {"pc_spmb_n4", "Francis", 0},
    {"pc_spmb_n5", "Mr. L", 0},
    {"pc_spmb_n6", "Bonechill", 0},
    {"pc_spmb_n7", "Count Bleck", 0},
    {"pc_spmb_rows", "Let's fight!|Not now", 2},
    {"pc_spmb_loc", "Star Haven", 0},
    {"pc_spmb_ask0",
     "Oi! The name's O'Chunks, and I've come a long way to find a proper scrap!<p>Have ye got the chunks for it, "
     "Mario?<o>",
     1},
    {"pc_spmb_no0", "Bah! Come back when ye've had yer porridge!<k>", 1},
    {"pc_spmb_win0", "Och... ye've got real chunks, ye have! Here, take this. I'll be needin' a lie-down.<k>", 1},
    {"pc_spmb_ph0", "Now I'm proper cross! Brace yerself for a CHUNKING!<k>", 1},
    {"pc_spmb_t0",
     "That's O'Chunks, a big bruiser who works for Count Bleck.<p>Max HP is 80, Attack is 3, and Defense is 0.<p>He "
     "rams, throws blocks, and every third turn he bounces and shakes the whole stage.<p>When he beats his chest, "
     "his next charge hits hard. Guard it, Mario!<k>",
     1},
    {"pc_spmb_ask1",
     "Mimi saw you come in! Mimi is SO bored down here.<p>Wanna play with Mimi? Mimi plays rough!<o>",
     1},
    {"pc_spmb_no1", "Hmph! Mimi will wait. Mimi is great at pretending to be patient.<k>", 1},
    {"pc_spmb_win1", "Ugh! Not fair! Fine, take this shiny thing. Mimi has LOTS of shiny things.<k>", 1},
    {"pc_spmb_ph1", "That's it! Mimi is done being cute! Look at the REAL Mimi!<k>", 1},
    {"pc_spmb_t1",
     "That's Mimi. She can look like anyone, and she loves rubees.<p>Max HP is 95, Attack is 3, and Defense is 0."
     "<p>She throws rubees, kicks, and plays tricks that make her hard to hit.<p>At half her HP she shows her true "
     "form: Defense 1, and a whole lot of legs. Ew!<k>",
     1},
    {"pc_spmb_ask2",
     "Ah, a visitor! Welcome to my little show, Mario.<p>Shall we play a game? The prize is... your pride!<o>",
     1},
    {"pc_spmb_no2", "Another time, then. I'll keep the stage warm. Ciao!<k>", 1},
    {"pc_spmb_win2",
     "Bravo! A fine performance. Do take this little souvenir... and keep looking over your shoulder. Ciao!<k>", 1},
    {"pc_spmb_ph2", "Enough of the warm-up! Let's make the next act... explosive!<k>", 1},
    {"pc_spmb_t2",
     "That's Dimentio, a jester who plays with whole dimensions.<p>Max HP is 110, Attack is 5, and Defense is 1."
     "<p>His magic boxes burst, and his snap can stop you cold.<p>Below half his HP he hangs a box over all of us "
     "that bursts on his next turn. Defend or heal first!<k>",
     1},
    {"pc_spmb_ask3", "INTRUDER FOUND. GUARD MODE: ON.<p>The old dragon's eyes glow red. Fight it?<o>", 1},
    {"pc_spmb_no3", "GUARD MODE: STANDBY.<k>", 1},
    {"pc_spmb_win3", "SYSTEM... RESTORED. GOOD HERO. TAKE THIS.<k>", 1},
    {"pc_spmb_ph3", "WARNING: DAMAGE HIGH. RAMPAGE MODE: ON!<k>", 1},
    {"pc_spmb_t3",
     "That's Fracktail, a huge old dragon built to guard a faraway land.<p>Max HP is 75, Attack is 3, and Defense "
     "is 0.<p>It bites, sweeps its tail over everyone, and pounds the ground so fliers fall.<p>Below half its HP it "
     "goes on a rampage and acts twice a turn. Keep your HP up!<k>",
     1},
    {"pc_spmb_ask4",
     "No way. Is that... MARIO?! This is going straight into my collection!<p>Battle me! I've studied all your "
     "moves!<o>",
     1},
    {"pc_spmb_no4", "Fine. I'll just add you to my list for later.<k>", 1},
    {"pc_spmb_win4", "Ugh, that was SO unfair! Whatever. Here, it's a rare one. Don't tell anyone.<k>", 1},
    {"pc_spmb_ph4", "Now you've done it! Nerd rage, ON!<k>", 1},
    {"pc_spmb_t4",
     "That's Francis, a chameleon who collects everything and loves to show off.<p>Max HP is 85, Attack is 4, and "
     "Defense is 1.<p>He lashes with his tongue, throws little bombs, and blends in so he's hard to hit.<p>Below "
     "half his HP he flies into a rage, and his attacks get stronger for a while.<k>",
     1},
    {"pc_spmb_ask5",
     "Well, well, Mario. Anything you can do, the Green Thunder does better.<p>Jump, hammer, the works. Wanna see?<o>",
     1},
    {"pc_spmb_no5", "Scared, huh? The Green Thunder can wait.<k>", 1},
    {"pc_spmb_win5", "Not bad... not bad at all. Take this, and remember the name: Mr. L!<k>", 1},
    {"pc_spmb_ph5", "Time for plan B! Brobot, come to me!<k>", 1},
    {"pc_spmb_cp5", "Ooh, nice move. Mine now! Watch how it's really done.<k>", 1},
    {"pc_spmb_sc5", "Hold still, Mario... Scanning... Got it!<p>Every move you make, Mr. L makes better. Go on, show me one!<k>", 1},
    {"pc_spmb_mk5", "What, too scared to swing? Fine. Mr. L will just stand here looking great.<k>", 1},
    {"pc_spmb_t5",
     "That's Mr. L, the Green Thunder. He fights like a dark copy of you, Mario!<p>Max HP is 95, Attack is 5, and "
     "Defense is 0.<p>He scans you, then copies the last move you used on him. A plain jump or hammer gets one back, "
     "and a move that cost FP gets his spin version. Every fourth turn "
     "he does a big green flame jump that can burn.<p>If nobody attacks him, he shows off and powers up. At half his "
     "HP he jumps into his robot, Brobot: Defense 2.<k>",
     1},
    {"pc_spmb_n5l", "Brobot L-type", 0},
    {"pc_spmb_rows5l", "Brobot L-type!|Just Mr. L|Not now", 2},
    {"pc_spmb_ask5l",
     "Back for more, Mario? Good timing. Mr. L's been busy.<p>Say hello to Brobot L-type: new fists, new missiles, "
     "new mustache! Or do you want the Green Thunder on his own?<o>",
     1},
    {"pc_spmb_win5l", "My beautiful robot... Fine, you win this one. Take this, and don't get used to it!<k>", 1},
    {"pc_spmb_ph5l", "Argh, my robot! Fine! The Green Thunder will beat you himself!<k>", 1},
    {"pc_spmb_t5l",
     "That's Brobot L-type, Mr. L's rebuilt robot, with Mr. L inside!<p>Max HP is 110, Attack is 6, and Defense is "
     "2.<p>Its fists fly off to punch, its mustache spins out and back like a boomerang, and it fires missiles. Every "
     "third turn it slams its fists down on everyone on the ground.<p>At half its HP the robot breaks and Mr. L "
     "jumps out: Defense 1, and his copied moves hit a bit harder than last time.<k>",
     1},
    {"pc_spmb_ask6",
     "Who walks so far below the world...? A living hero. How warm. How rare.<p>Let us see how long that warmth "
     "lasts.<o>",
     1},
    {"pc_spmb_no6", "Then go. The cold will wait for you.<k>", 1},
    {"pc_spmb_win6", "So... the warmth wins. Take this, little hero, and leave me to the frost.<k>", 1},
    {"pc_spmb_ph6", "Enough! Feel the deep freeze!<k>", 1},
    {"pc_spmb_t6",
     "That's Bonechill, a giant beast of bone and ice from the deep below.<p>Max HP is 95, Attack is 6, and "
     "Defense is 2.<p>Its icy breath hits everyone and can freeze you. It also throws ice and swipes with its claws."
     "<p>Below half its HP it gathers the cold for a turn, then a blizzard hits everyone. Defend!<k>",
     1},
    {"pc_spmb_ask7", "So the hero comes before Count Bleck at last!<p>Will you face the void, Mario?<o>", 1},
    {"pc_spmb_no7", "The void is patient. As is Count Bleck.<k>", 1},
    {"pc_spmb_win7", "Count Bleck... is beaten. Take this, hero, and live well.<k>", 1},
    {"pc_spmb_ph7", "Count Bleck has played with you long enough! Behold the void!<k>", 1},
    {"pc_spmb_t7",
     "That's Count Bleck, a sorcerer who once wanted to erase every world.<p>Max HP is 105, Attack is 8, and "
     "Defense is 2.<p>He throws void orbs, sends dark waves at everyone, and curses you to lower your Attack.<p>Below "
     "half his HP the void opens: it pulls at everyone after each of his moves, and he builds up to a big blast.<k>",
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
static int spmbDamagePre(s32* unitId, BattleUnit** target, BattleUnitPart** part, s32* damage, s32* fpDamage,
                         u32* result, u32* pattern, s32* flag) {
    BattleUnit* t = *target;
    (void)unitId, (void)part, (void)fpDamage, (void)result, (void)pattern, (void)flag;
    if (t != NULL && *damage > 0 && sweepHold(bossOfUnit(t))) {
        const int floor = t->maxHp * 6 / 10 > 1 ? t->maxHp * 6 / 10 : 1;
        *damage = t->currentHp - *damage >= floor ? *damage : t->currentHp > floor ? t->currentHp - floor : 0;
    }
    return 0;
}

/* BattleCheckDamage, before: what hit Mr. L (his mirror: the move Mario last used on him is his next) */
static int mirrorDamagePre(s32* r, BattleUnit** attacker, BattleUnit** target, BattleUnitPart** part,
                           BattleWeapon** weapon, s32* flags) {
    const BattleUnit *a = *attacker, *t = *target;
    const BattleWeapon* w = *weapon;
    (void)r, (void)part, (void)flags;
    if (a != NULL && t != NULL && w != NULL && a->alliance == 0 && t->alliance == 1 && bossOfUnit(t) == B_MRL) {
        sAttacked = 1;
        if (a->currentKind == UNIT_MARIO) {
            sMarioMove = (w->targetPropertyFlags & TARGET_PROP_JUMPLIKE)     ? SEEN_JUMP
                         : (w->targetPropertyFlags & TARGET_PROP_HAMMERLIKE) ? SEEN_HAMMER
                                                                             : SEEN_OTHER;
            if (sMarioMove != SEEN_OTHER && w->baseFpCost > 0) {
                sMarioMove |= SEEN_SPECIAL; /* (a badge's move: Power Jump, Quake Hammer...) */
            }
        }
    }
    return 0;
}

void portSpmBossesInit(void) {
    int b;
    portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
    portBossFxCheckRegister(); /* (tests: the boss moves' state checks) */
    portWhoSpeaksAddNamer(speakerName);
    for (b = 0; b < B_COUNT; b++) {
        portTattlesPlusAddEntry(kBoss[b].key, kBoss[b].english, textOf(kTattle[b]), NULL);
    }
    portTattlesPlusAddEntry("spmb_ltype", "Brobot L-type", textOf("pc_spmb_t5l"), NULL);
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_marioStMain, (void*)preHook);
    portModHostAddHook(0, kSlot_BattleCheckDamage, (void*)mirrorDamagePre);
    if (sweepOn()) {
        portModHostAddHook(0, kSlot_BattleDamageDirect, (void*)spmbDamagePre);
    }
}
