/* Paper Mario 64: the dojo in Toad Town (pm64_bosses.h; its place in the world: pm64_dojo_aurora.c).
 *
 * PM64 src/battle/area/mac/actor: chan.c, lee.c (with lee_<partner>.inc.c, his copies), master1.c, master2.c and
 * master3.c, fought in that order at the dojo (Formations 00..04). Five fights, each its own: Chan, Lee, then The
 * Master's three rounds, each stronger. Names (0x29) Master 0x68, Chan 0x69, Lee 0x6A; Tattles (0x1C) Master
 * 0x74..0x76 by round, Chan 0x77, Lee 0x78; lines MSG_MAC_Gate_* (section 0x02). Music: SONG_NORMAL_BATTLE for Chan
 * and Lee, SONG_MASTER_BATTLE for The Master.
 *
 * Sprites (npc_sprite_names): Chan (162): 0 Still, 1 Idle, 2 Toppled, 3 Walk, 4 Run, 5 ShellSpin, 6 Hurt,
 * 12 EnterShell, 13 ExitShell. Lee (163): 2 Idle, 3 Walk, 4 Run, 6 Talk, 8 Crouch, 9 Midair, 10 Land, 11 Hurt.
 * TheMaster (161): 2 Idle, 3 AscIdle, 7 Run, 8 AscRun, 9 Talk, 10 AscTalk, 14 AscPunch, 15 AscKick,
 * 16 WindupLoop, 17 WindupStill, 18 DownwardStrike, 19 AscPalmStance, 20 AscUppercut, 22 AscHurt, 23 Hurt.
 * The partners' battle sprites (BattleGoombario 8 .. BattleLakilester 15) for Lee's copies. */
#include "pm64_boss.h"

/* chan.c: SOUND_FALL_QUICK as he jumps (SetActorSounds ACTOR_SOUND_JUMP), SOUND_SHELL_SPIN as he spins up,
   SOUND_SHELL_TOSS as he lets go (EVS_Attack_ShellToss) */
static const Pm64BossSounds kChanSfx = {.jump = "SOUND_FALL_QUICK", .hurt = "SOUND_ACTOR_HURT",
                                        .death = "SOUND_ACTOR_DEATH"};
/* lee.c: SOUND_DUPLIGHOST_STEP / _LEAP (actors.yaml), SOUND_GHOST_TRANSFORM as he takes a shape
   (EVS_Move_CopyPartner), SOUND_SMOKE_BURST as he loses it (EVS_Lee_LoseDisguise) */
static const Pm64BossSounds kLeeSfx = {.step = {"SOUND_DUPLIGHOST_STEP", "SOUND_DUPLIGHOST_STEP"},
                                       .jump = "SOUND_DUPLIGHOST_LEAP", .hurt = "SOUND_ACTOR_HURT",
                                       .death = "SOUND_ACTOR_DEATH", .power = "SOUND_GHOST_TRANSFORM",
                                       .exit = "SOUND_SMOKE_BURST"};
static const Pm64BossSounds kCopySfx = {.hurt = "SOUND_ACTOR_HURT", .exit = "SOUND_SMOKE_BURST"};
/* master1..3.c: SOUND_MASTER_FLUTTER as he runs, SOUND_MASTER_STANCE_CHANGE before the blow, SOUND_MASTER_SMACK
   as it lands */
static const Pm64BossSounds kMasterSfx = {.step = {"SOUND_MASTER_FLUTTER", "SOUND_MASTER_FLUTTER"}, .stepDist = 60,
                                          .jump = "SOUND_MASTER_LEAP", .hurt = "SOUND_ACTOR_HURT",
                                          .death = "SOUND_ACTOR_DEATH"};

/* Lee's copies' power by the copied partner's rank (lee_<partner>.inc.c, PARTNER_RANK_NORMAL / SUPER / ULTRA) */
static const signed char kHeadbonk[] = {1, 2, 3};
static const signed char kTwoThreeFive[] = {2, 3, 5};
static const signed char kThreeFourFive[] = {3, 4, 5};
static const signed char kSlap[] = {1, 1, 1};

static const Pm64Boss kUnits[] = {
    /* 1: Chan (chan.c, a Buzzy Beetle: 15 HP, defence 2, 0 on his back). EVS_TakeTurn: the Shell Toss every turn
       (DMG_SHELL_TOSS 2): runs up, EnterShell, spins (SOUND_SHELL_SPIN) and shoots into Mario (SOUND_SHELL_TOSS),
       ExitShell, home. A jump on him flips him (EVENT_FLIP_TRIGGER, AVAR_ToppleTurns 1): his next turn he gets up
       and doesn't attack. Lines: MSG_MAC_Gate_001F his battle cry, 0021 at half his HP. His ceiling drop
       (DMG_CEILING_DROP) is the cave formation's, not the dojo's. */
    {"Chan", 0x69, 0x77, 162, -1, 1.0f, UNIT_UNUSED_FIGHTER, 15, 2, 22, 18, 1, 4, 0, 6,
     {{MV_RUSH, 2, 12, 1, 0, NULL, .release = 5, .windup = 30, .post = 13, .wind = "SOUND_SHELL_SPIN",
       .go = "SOUND_SHELL_TOSS"},
      {-1}},
     0, 0, 0, 0, {0}, .downRow = 2, .startMsg = PM64_MSG(0x02, 0x1F), .lowAt = 50, .lowMsg = PM64_MSG(0x02, 0x21),
     .sounds = &kChanSfx, .song = 0x02 /* SONG_NORMAL_BATTLE */, .flips = 1},
    /* 2: Lee (lee.c: 20 HP, defence 0). His turn: he takes the shape of Mario's partner (EVS_Move_CopyPartner,
       MSG_MAC_Gate_0027, SOUND_GHOST_TRANSFORM, the partner's sprite: RegisterPartnerToCopy's pick). The copy acts
       once (AVAR_FormDuration 1), then loses the disguise in a puff (SOUND_SMOKE_BURST) and Lee's Flying Tackle
       follows at once (EVS_Attack_FlyingTackle, DMG_FLYING_LEAP 5: Crouch, a leap (SOUND_DUPLIGHOST_LEAP),
       Midair into Mario, Land). His line at half HP: 0028. */
    {"Lee", 0x6A, 0x78, 163, -1, 1.0f, UNIT_UNUSED_ANTI_GUY, 20, 0, 36, 36, 2, 4, 8, 11,
     {{MV_COPY, 0, 6, 1, 0, NULL, .unit1 = 6, .msg = PM64_MSG(0x02, 0x27)},
      {MV_RUSH, 5, 8, 0, 3, NULL, .release = 9, .windup = 10, .post = 10, .go = "SOUND_DUPLIGHOST_LEAP"},
      {-1}},
     0, 0, 0, 0, {0}, .lowAt = 50, .lowMsg = PM64_MSG(0x02, 0x28), .talkRow = 6, .sounds = &kLeeSfx,
     .song = 0x02 /* SONG_NORMAL_BATTLE */},
    /* 3: The Master, first round (master1.c: 50 HP, defence 0). EVS_TakeTurn: the Strike every turn (DMG_STRIKE 6):
       runs up (SOUND_MASTER_FLUTTER), WindupLoop, WindupStill, DownwardStrike (SOUND_MASTER_SMACK), home. Lines:
       MSG_MAC_Gate_002E "To battle!" at his first turn, 0031 at half his HP. */
    {"The Master", 0x68, 0x74, 161, -1, 1.0f, UNIT_UNUSED_MASTER, 50, 0, 30, 35, 2, 7, 17, 23,
     {{MV_POUND, 6, 16, 1, 0, NULL, .wind = "SOUND_MASTER_STANCE_CHANGE", .go = "SOUND_MASTER_SMACK"}, {-1}},
     0, 0, 0, 0, {0}, .startMsg = PM64_MSG(0x02, 0x2E), .lowAt = 50, .lowMsg = PM64_MSG(0x02, 0x31), .talkRow = 9,
     .sounds = &kMasterSfx, .song = 0x2C /* SONG_MASTER_BATTLE */},
    /* 4: The Master, second round (master2.c: 75 HP, defence 0, Ascended from the start). EVS_TakeTurn: RandInt(100)
       < 20 Strike Twice (DMG_STRIKE_TWICE 5, then 6), else Strike Once (DMG_STRIKE_ONCE 8): runs up (AscRun),
       SOUND_MASTER_STANCE_CHANGE, AscPunch, AscKick (SOUND_MASTER_KICK), SOUND_MASTER_SMACK as it lands. Lines:
       0033 his battle cry, 0036 at half his HP. */
    {"The Master", 0x68, 0x75, 161, -1, 1.0f, UNIT_UNUSED_REPORTER, 75, 0, 30, 35, 3, 8, 32, 22,
     {{MV_RUSH, 5, 14, 20, 0, NULL, .release = 15, .windup = 20, .hits = 2, .rise = 1,
       .wind = "SOUND_MASTER_STANCE_CHANGE", .go = "SOUND_MASTER_KICK"},
      {MV_RUSH, 8, 14, 80, 0, NULL, .release = 15, .windup = 20, .wind = "SOUND_MASTER_STANCE_CHANGE",
       .go = "SOUND_MASTER_SMACK"},
      {-1}},
     0, 0, 0, 0, {0}, .startMsg = PM64_MSG(0x02, 0x33), .lowAt = 50, .lowMsg = PM64_MSG(0x02, 0x36), .talkRow = 10,
     .sounds = &kMasterSfx, .song = 0x2C /* SONG_MASTER_BATTLE */},
    /* 5: The Master, third round (master3.c: 99 HP, defence 1). EVS_TakeTurn: while Mario has more than 20 HP,
       RandInt(100) < 30 Strike Thrice (5, 6, 7; MSG_MAC_Gate_003C before it the first time), < 50 Strike Twice (6, 7),
       else Strike Once (10); at 20 or less, Twice or Once, 50/50. Here "more than 20" is Mario's HP above 40% (20 of
       a late PM64 Mario's 50: C_MARIO_HIGH), and Thrice falls to Twice below it (30 + 20 against Once's 50). The
       Ultra palm (AscPalmStance) and AscUppercut for the single blow. Lines: 0038 his battle cry, 003B at half. */
    {"The Master", 0x68, 0x76, 161, -1, 1.0f, UNIT_UNUSED_MINI_BZZAP, 99, 1, 30, 35, 3, 8, 32, 22,
     {{MV_RUSH, 5, 14, 30, 0, NULL, .release = 15, .windup = 20, .hits = 3, .rise = 1, .cond = C_MARIO_HIGH,
       .else1 = 2, .msg = PM64_MSG(0x02, 0x3C), .wind = "SOUND_MASTER_STANCE_CHANGE", .go = "SOUND_MASTER_KICK"},
      {MV_RUSH, 6, 14, 20, 0, NULL, .release = 15, .windup = 20, .hits = 2, .rise = 1,
       .wind = "SOUND_MASTER_STANCE_CHANGE", .go = "SOUND_MASTER_KICK"},
      {MV_RUSH, 10, 19, 50, 0, NULL, .release = 20, .windup = 24, .wind = "SOUND_MASTER_STANCE_CHANGE",
       .go = "SOUND_MASTER_SMACK"},
      {-1}},
     0, 0, 0, 0, {0}, .startMsg = PM64_MSG(0x02, 0x38), .lowAt = 50, .lowMsg = PM64_MSG(0x02, 0x3B), .talkRow = 10,
     .sounds = &kMasterSfx, .song = 0x2C /* SONG_MASTER_BATTLE */},

    /* 6..13: Lee's copies (lee_<partner>.inc.c), in port/pm64.h's partner order (Goombario first: Lee's MV_COPY
       unit1). Each plays on Lee's HP for one turn (copyTurns), then Lee falls back and tackles. Each its
       own Tattle from the ROM (0x1C 0x8A Watt, 0x8B Kooper, 0x8C Goombario, 0x8D Sushie, 0x8E Lakilester,
       0x8F Parakarry, 0x90 Bombette, 0x91 Bow: MSG_EnemyTattle_Lee<partner>), said while Lee holds that shape
       (pm64_bosses_aurora.c formTattle); one Lee in the Tattle Log (a copy's Tattle marks his). */
    /* 6: Goombario (lee_goombario.inc.c): the Headbonk, two hits of 1 / 2 / 3 by rank. (His Tattle turn, 40%, is
       left out: TTYD has no Tattle for an enemy to use.) */
    {"Lee (Goombario)", 0x6A, 0x8C, 8, -1, 1.0f, UNIT_UNUSED_TEST, 20, 0, 24, 24, 1, 3, 4, 10,
     {{MV_JUMP, 1, 6, 1, 0, NULL, .ranks = kHeadbonk, .hits = 2, .go = "SOUND_GOOMBARIO_HEADBONK"}, {-1}},
     0, 0, 0, 0, {0}, .talkRow = 15, .sounds = &kCopySfx, .copyTurns = 1},
    /* 7: Kooper (lee_kooper.inc.c: defence 1): the Shell Toss, 2 / 3 / 5 */
    {"Lee (Kooper)", 0x6A, 0x8B, 9, -1, 1.0f, UNIT_UNUSED_HYPER_BOB_OMB, 20, 1, 26, 30, 4, 6, 14, 17,
     {{MV_RUSH, 2, 14, 1, 0, NULL, .release = 13, .windup = 20, .post = 15, .ranks = kTwoThreeFive,
       .wind = "SOUND_KOOPER_SHELL_SPINUP", .go = "SOUND_KOOPER_SHELL_KICK"},
      {-1}},
     0, 0, 0, 0, {0}, .sounds = &kCopySfx, .copyTurns = 1},
    /* 8: Bombette (lee_bombette.inc.c): the Body Slam, 2 / 3 / 5 */
    {"Lee (Bombette)", 0x6A, 0x90, 10, -1, 1.0f, UNIT_UNUSED_ULTRA_BOB_OMB, 20, 0, 26, 24, 4, 8, 10, 18,
     {{MV_RUSH, 2, 15, 1, 0, NULL, .release = 16, .windup = 20, .ranks = kTwoThreeFive,
       .go = "SOUND_BOMBETTE_BODY_SLAM"},
      {-1}},
     0, 0, 0, 0, {0}, .sounds = &kCopySfx, .copyTurns = 1},
    /* 9: Parakarry (lee_parakarry.inc.c: flying, defence 1): the Sky Dive, 2 / 3 / 5 */
    {"Lee (Parakarry)", 0x6A, 0x8F, 11, -1, 1.0f, UNIT_UNUSED_HOTDOG_MASTER, 20, 1, 34, 34, 1, 3, 4, 14,
     {{MV_RUSH, 2, 4, 1, 0, NULL, .release = 5, .windup = 16, .post = 6, .ranks = kTwoThreeFive,
       .wind = "SOUND_PARAKARRY_PREDIVE", .go = "SOUND_PARAKARRY_DIVE"},
      {-1}},
     0, 0, 0, 0, {0}, .fly = 30, .sounds = &kCopySfx, .copyTurns = 1},
    /* 10: Watt (lee_watt.inc.c: flying, electrified, shock-proof): the Electro Dash, shock 3 / 4 / 5 through
       defence (DAMAGE_TYPE_SHOCK | DAMAGE_TYPE_IGNORE_DEFENSE) */
    {"Lee (Watt)", 0x6A, 0x8A, 13, -1, 1.0f, UNIT_UNUSED_RED_BUZZY, 20, 0, 24, 24, 1, 3, 5, 12,
     {{MV_RUSH, 3, 5, 1, 0, NULL, .release = 7, .windup = 30, .element = EL_SHOCK, .ranks = kThreeFourFive,
       .pierce = 1, .wind = "SOUND_WATT_CHARGE", .go = "SOUND_WATT_WHOOSH_SHOCK"},
      {-1}},
     0, 0, 0, 0, {0}, .immune = IM_SHOCK, .hazard = HZ_SHOCK, .fly = 30, .sounds = &kCopySfx, .copyTurns = 1},
    /* 11: Sushie (lee_sushie.inc.c): the Belly Flop, 3 / 4 / 5 */
    {"Lee (Sushie)", 0x6A, 0x8D, 14, -1, 1.0f, UNIT_UNUSED_RED_PARABUZZY, 20, 0, 34, 24, 1, 3, 5, 13,
     {{MV_JUMP, 3, 6, 1, 0, NULL, .post = 7, .ranks = kThreeFourFive, .go = "SOUND_SUSHIE_BELLY_FLOP"}, {-1}},
     0, 0, 0, 0, {0}, .sounds = &kCopySfx, .copyTurns = 1},
    /* 12: Lakilester (lee_lakilester.inc.c: flying): the Spiny Flip, 3 / 4 / 5 */
    {"Lee (Lakilester)", 0x6A, 0x8E, 15, -1, 1.0f, UNIT_UNUSED_RED_SPIKY_PARABUZZY, 20, 0, 36, 38, 1, 3, 1, 10,
     {{MV_SHOT, 3, 15, 1, 0, NULL, .release = 18, .windup = 20, .ranks = kThreeFourFive,
       .go = "SOUND_LAKILESTER_THROW_SPINY_A"},
      {-1}},
     0, 0, 0, 0, {0}, .fly = 30, .sounds = &kCopySfx, .copyTurns = 1},
    /* 13: Bow (lee_bow.inc.c: flying): the Smack, 1 a slap, 4 / 5 / 6 slaps by rank */
    {"Lee (Bow)", 0x6A, 0x91, 12, -1, 1.0f, UNIT_UNUSED_ZESS_T, 20, 0, 28, 30, 1, 3, 5, 21,
     {{MV_RUSH, 1, 5, 1, 0, NULL, .release = 6, .windup = 10, .ranks = kSlap, .rankHits = 4, .go = "SOUND_BOW_SMACK"},
      {-1}},
     0, 0, 0, 0, {0}, .fly = 30, .sounds = &kCopySfx, .copyTurns = 1},
};

const Pm64BossSet kPm64Boss_dojo = {"dojo", kUnits, (int)(sizeof(kUnits) / sizeof(kUnits[0])), 5};
