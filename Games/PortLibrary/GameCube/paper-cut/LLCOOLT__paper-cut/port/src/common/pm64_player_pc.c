/* Mario's Paper Mario 64 look (port/include/port/pm64_media.h): the player's sprites from the linked ROM's
 * sprite section, and Mario's poses drawn as them while the Wardrobe's "Paper Mario 64" is on.
 *
 * The player's sprites aren't laid out as the NPCs': each is Yay0 in a table of its own (the section
 * header's 0x14), and their rasters are apart from them, shared, in the player raster section (the
 * header's 0x10: its index ranges, one start per sprite, into a table of descriptors, each a raster's size
 * / 16 in its top 12 bits and its offset in the section in its low 20). Each sprite is made here into the
 * NPCs' layout (its rasters' pixels appended, their offsets pointed at them) and parsed by pm64_pc.c
 * (portPm64SpriteAdopt), so it draws and animates as the NPC sprites do. As the decomp's tools/splat_ext/
 * pm_sprites.py documents the section; the code is Paper Cut's own. */
#include "port/costume.h"
#include "port/luigi.h"
#include "port/pm64.h"
#include "port/pm64_media.h"
#include "port/settings.h"
#include "driver/animdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "battle/battle.h"
#include "battle/ac/ac_table.h"
#include "battle/battle_unit.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLAYER_SPRITES 13
#define SPECIAL_RASTER 0x1F880 /* (a descriptor of no raster of its own) */

static uint32_t be32(const uint8_t* p) {
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}

static void put32(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

#define MAX_PLAYER_RASTERS 256 /* (Mario's sprites have under 100: a damaged count can't ask for gigabytes) */

static const Pm64Sprite* sPlayer[PLAYER_SPRITES];
/* the link generation (+ 1) each sprite was made in, or tried and failed in: a cache whose sprite doesn't
   parse isn't decoded again on every draw */
static unsigned sGen[PLAYER_SPRITES];

/* Every offset and size here comes from the cache file (a damaged one too): each is a size_t checked as
   "it fits in what is left" (never a sum that can wrap, on 32-bit targets either), and every table index is
   bounded by the table the section actually holds. */
const Pm64Sprite* portPm64PlayerSprite(int index) {
    size_t size, dsize, total, rasAt, yayAt, rasLen, a, b, start, list, rangesAt, descAt, descCount;
    const uint8_t* spr = portPm64Segment(PM64_SEG_SPRITES, &size);
    const uint8_t *ras, *yay, *ranges, *desc;
    uint8_t* d;
    int count, i;
    if (index < 0 || index >= PLAYER_SPRITES || spr == NULL || size < 0x20) {
        return NULL;
    }
    if (sGen[index] == portPm64Generation() + 1) {
        return sPlayer[index];
    }
    sPlayer[index] = NULL; /* (an older link's: kept, a queued draw may hold its textures) */
    sGen[index] = portPm64Generation() + 1;
    rasAt = (size_t)be32(spr + 0x10) + 0x10;
    yayAt = (size_t)be32(spr + 0x14) + 0x10;
    if (rasAt > size || size - rasAt < 12 || yayAt > size || size - yayAt < 4 * (PLAYER_SPRITES + 1)) {
        return NULL;
    }
    ras = spr + rasAt;
    rasLen = size - rasAt;
    yay = spr + yayAt;
    rangesAt = be32(ras);
    descAt = be32(ras + 4);
    if (rangesAt > rasLen || rasLen - rangesAt < 4 * (PLAYER_SPRITES + 1) || descAt > rasLen) {
        return NULL;
    }
    ranges = ras + rangesAt;
    desc = ras + descAt;
    descCount = (rasLen - descAt) / 4; /* the descriptors the section holds */
    start = be32(ranges + 4 * index);
    a = be32(yay + 4 * index);
    b = be32(yay + 4 * index + 4);
    if (start > descCount || b <= a || b > size - yayAt || (dsize = portPm64Yay0Size(yay + a, b - a)) < 4 ||
        dsize > 1024 * 1024) {
        return NULL;
    }
    /* the sprite, then room for its rasters' pixels (the descriptors give their sizes) */
    {
        uint8_t* tmp = (uint8_t*)malloc(dsize);
        if (tmp == NULL || !portPm64Yay0Decode(yay + a, b - a, tmp, dsize)) {
            free(tmp);
            return NULL;
        }
        list = be32(tmp);
        total = dsize;
        for (count = 0; count < MAX_PLAYER_RASTERS && list <= dsize && (dsize - list) / 4 > (size_t)count &&
                        (size_t)count < descCount - start && be32(tmp + list + 4 * (size_t)count) != 0xFFFFFFFFu;
             count++) {
            const uint32_t di = be32(desc + 4 * (start + (size_t)count));
            if ((di & 0xFFFFF) != SPECIAL_RASTER) {
                total += (size_t)(di >> 20) << 4;
            }
        }
        if ((d = (uint8_t*)realloc(tmp, total)) == NULL) {
            free(tmp);
            return NULL;
        }
    }
    total = dsize;
    for (i = 0; i < count; i++) {
        const size_t meta = be32(d + list + 4 * (size_t)i);
        const uint32_t di = be32(desc + 4 * (start + (size_t)i));
        const size_t from = di & 0xFFFFF, n = (size_t)(di >> 20) << 4; /* (from: in the raster section) */
        if (meta > dsize || dsize - meta < 8) {
            continue;
        }
        if ((di & 0xFFFFF) == SPECIAL_RASTER || from > rasLen || n > rasLen - from) {
            d[meta + 4] = 0; /* (no pixels: drawn as nothing) */
            d[meta + 5] = 0;
            continue;
        }
        memcpy(d + total, ras + from, n);
        put32(d + meta, (uint32_t)total);
        total += n;
    }
    sPlayer[index] = portPm64SpriteAdopt(d, total);
    return sPlayer[index];
}

/* --- Mario drawn as it --- */

int portPm64MarioLookOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("pm64_mario_look", 0, 0, 1);
    }
    return sOn != NULL && *sOn != 0 && portPm64Linked() != PM64_NONE && portPlayAs() == PORT_PLAY_AS_MARIO;
}

void portPm64MarioLookSet(int on) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("pm64_mario_look", 0, 0, 1);
    }
    if (sOn != NULL) {
        *sOn = on != 0;
    }
    portSettingsSave();
}

/* --- every animation of TTYD Mario's, as the look plays it ---
 * The player sprites' animations by name, in each sprite's own order (the decomp's player_sprite_names.yaml): the
 * table below names them, so a wrong number can't creep in. */
enum {
    M1_Still, M1_TiredStill, M1_Idle, M1_TiredIdle, M1_Walk, M1_Run, M1_BeforeJump, M1_Jump, M1_Fall, M1_Land,
    M1_Sit, M1_SpinJump, M1_SpinFall, M1_SpinLand, M1_Frozen, M1_Fallen, M1_Spin, M1_SpeedySpin, M1_SpinAttack,
    M1_SitUnused, M1_Crouch, M1_CrouchBurnt, M1_Throw, M1_Hurt, M1_FallDown, M1_TouchedFire, M1_HurtFoot,
    M1_PanicRun, M1_Eat, M1_StickOutTongue, M1_PlantFireFlower, M1_UsePower, M1_FightingStance, M1_Thinking,
    M1_Dizzy, M1_VacantStare, M1_GetItem, M1_Drink, M1_Squish, M1_ThinkingRun, M1_Question, M1_NodYes, M1_LookUp,
    M1_Flail, M1_Pray, M1_Chuckle, M1_FallBack, M1_Burnt, M1_GetUp, M1_DustOff, M1_ThumbsUp, M1_TossItem
};
enum {
    B1_Stomp, B1_Trip, B1_Dying, B1_SleepStill, B1_Sleep, B1_SickStill, B1_Sick, B1_ReadyToDrink, B1_ApplyCream,
    B1_AdjustCap, B1_FingerWag, B1_JumpForJoy, B1_Leeching
};
enum { B3_Hustled, B3_Petrified, B3_StoneBurnt, B3_BurnHurt };
enum {
    W1_CarryWalk, W1_CarryAbove, W1_CarryRun, W1_CarryAboveRun, W1_PushToward, W1_TakeItem, W1_PlaceItem,
    W1_CarryIdle, W1_TakeItemSquashed, W1_JumpWatt, W1_FallWatt, W1_LandWatt, W1_Lift, W1_Lift_Back, W1_Toss,
    W1_Toss_Back
};
enum {
    W2_Carried, W2_FallenPivotable, W2_TouchedLava, W2_Collapse, W2_PraiseTheSun, W2_HangSwingingLegs, W2_Hang,
    W2_SpeakUp, W2_IdleYawning, W2_LayingDown, W2_Shocked, W2_PleaseComeBack, W2_LookClosely, W2_HoldOnto,
    W2_RideLaki, W2_RideSushie, W2_DiveSushie, W2_TouchNose, W2_PanicHoverStill, W2_PanicHover, W2_Jump,
    W2_JumpHitHead, W2_Surprise, W2_Flail, W2_PanicStill, W2_Panic, W2_Thrown, W2_DeepExhale, W2_NodYesTwice,
    W2_SleepStanding, W2_JoltAwake, W2_FlailArms, W2_PushSide, W2_LookUpWalk, W2_LookAround, W2_SitStill,
    W2_SitIdle, W2_SitNodYes, W2_HoldLetter, W2_ReadLetter
};

#define M1 PM64_PLAYER_MARIO1
#define B1 PM64_PLAYER_MARIOB1
#define B2 PM64_PLAYER_MARIOB2
#define B3 PM64_PLAYER_MARIOB3
#define W1 PM64_PLAYER_MARIOW1
#define W2 PM64_PLAYER_MARIOW2

/* how an entry plays */
enum {
    LK_PLAIN,     /* the sprite's animation, as it is */
    LK_HAMMER,    /* the hammer's moves: hammerLook (PM64's own swings, steps and timing) */
    LK_SPIN_JUMP, /* the Spin Jump: Mario1's SpinJump up, SpinFall down (A_1A / A_1B) */
    LK_YOSHI,     /* on Yoshi's back: MarioW2's RideLaki, seated */
    LK_CELEBRATE, /* the victory: PM64's own pick of a celebration (ChoosePlayerCelebrationAnim's rule) */
    LK_COMMAND,   /* battle's command wait: PM64's Thinking at the menu, else the fists-up stance */
    LK_HOP,       /* the animation with a little eased hop (jumping in surprise) */
    LK_STY_FLIP,  /* the Stylishes, which PM64 never had: his own, composed from his sprites (lookMove) */
    LK_STY_TWIRL,
    LK_STY_LAYOUT,
    LK_STY_POSE,
    LK_STY_ROLL,
    LK_JUMP,      /* battle's jump: his Jump, PM64's SpinJump while the move turns him round (the Tornado Jump, the Spin
                     Jump's somersault) */
    LK_STATUS,    /* battle's status poses as PM64's for the status he has (statusLook): dizzy, stopped, frozen, burnt */
    LK_GUARD,     /* battle's M_B_1: a guarded hit's pose (PM64's guard, his Crouch); set by name, the Stylish roll */
    LK_KNOCKED    /* battle's M_D_2: a tumble (PM64's Trip); at 0 HP his death, PM64's Dying (deathLook) */
};
#define AT_F 1 /* field (and the menus' figures) */
#define AT_B 2 /* battle */
#define AT_FB 3

typedef struct LookEntry {
    const char* ttyd;
    unsigned char where, kind;
    signed char sprite;
    unsigned char anim;
} LookEntry;

/* Each of TTYD Mario's animations (tools/port/anim_parity.py's set: a_mario, a_mario_r, e_mario's own and b_mario)
 * in the field and in battle, as PM64's Mario plays it. `anim_parity.py check` fails on any name of Mario's missing
 * here (the PM64 look column of its report). The R names are Mario from behind: a _Back row where PM64 has one
 * (the lift, the toss, the swings), else his front (the ROM's back sprites aren't read). */
static const LookEntry kLook[] = {
    /* standing, walking, running, jumping */
    {"M_Z_1", AT_F, LK_PLAIN, M1, M1_Still},
    {"M_Z_1", AT_B, LK_JUMP, M1, M1_Still}, /* (the hammer's hop home flips him head over heels: curled) */
    {"M_S_1", AT_FB, LK_PLAIN, M1, M1_Idle},
    {"M_S_3", AT_FB, LK_PLAIN, M1, M1_TiredIdle},
    {"M_S_4", AT_F, LK_PLAIN, W2, W2_Hang}, /* (hanging from a spring hook, mot_jabara.c) */
    {"M_S_5", AT_F, LK_PLAIN, W2, W2_SitIdle},
    {"M_W_1", AT_FB, LK_PLAIN, M1, M1_Walk},
    {"M_R_1", AT_FB, LK_PLAIN, M1, M1_Run},
    {"M_W_4A", AT_F, LK_PLAIN, M1, M1_Walk},
    {"M_W_4B", AT_F, LK_PLAIN, M1, M1_Throw},
    {"M_W_4C", AT_F, LK_PLAIN, M1, M1_Idle},
    {"M_W_5", AT_F, LK_PLAIN, W1, W1_CarryWalk},
    {"M_W_6", AT_F, LK_PLAIN, W2, W2_HangSwingingLegs}, /* (moving along it) */
    {"M_W_7", AT_F, LK_PLAIN, W1, W1_CarryAbove},
    {"M_N_H", AT_F, LK_PLAIN, W2, W2_Shocked}, /* (shielding his eyes, dazzled: the Black Chest's flashes) */
    {"M_F_2", AT_F, LK_PLAIN, M1, M1_Walk},
    {"M_J_1A", AT_F, LK_PLAIN, M1, M1_Jump},
    {"M_J_1B", AT_F, LK_PLAIN, M1, M1_Jump},
    {"M_J_1B", AT_B, LK_JUMP, M1, M1_Jump},
    {"M_J_1C", AT_FB, LK_PLAIN, M1, M1_Fall},
    {"M_J_1D", AT_B, LK_PLAIN, B1, B1_Stomp}, /* (the stomp itself: PM64's jumps land on a foe as MarioB1's Stomp) */
    {"M_J_5A", AT_F, LK_PLAIN, M1, M1_Jump},
    {"M_J_5B", AT_F, LK_PLAIN, W2, W2_Jump},
    {"M_P_1", AT_FB, LK_PLAIN, M1, M1_BeforeJump},
    {"M_P_2", AT_FB, LK_PLAIN, M1, M1_GetItem}, /* (a Crystal Star or the Magical Map held high: PM64's GetItem) */
    {"M_A_1A", AT_FB, LK_SPIN_JUMP, M1, M1_SpinJump},
    {"M_A_1B", AT_FB, LK_SPIN_JUMP, M1, M1_SpinFall},
    /* from behind */
    {"M_Z_1R", AT_F, LK_PLAIN, M1, M1_Still},
    {"M_S_1R", AT_F, LK_PLAIN, M1, M1_Idle},
    {"M_W_1R", AT_F, LK_PLAIN, M1, M1_Walk},
    {"M_R_1R", AT_F, LK_PLAIN, M1, M1_Run},
    {"M_J_1BR", AT_F, LK_PLAIN, M1, M1_Jump},
    {"M_J_1CR", AT_F, LK_PLAIN, M1, M1_Fall},
    {"M_I_2R", AT_F, LK_PLAIN, M1, M1_Question}, /* (talking from behind: as from the front) */
    {"M_I_3R", AT_F, LK_PLAIN, M1, M1_Question},
    {"M_O_2R", AT_F, LK_PLAIN, W1, W1_PushToward},
    {"M_U_2R", AT_F, LK_PLAIN, W1, W1_Lift_Back},
    {"M_C_1R", AT_F, LK_PLAIN, W1, W1_Toss_Back},
    {"M_H_1R", AT_F, LK_HAMMER, W1, 0},
    {"M_H_2R", AT_F, LK_HAMMER, W1, 0},
    {"M_H_4R", AT_F, LK_HAMMER, W1, 0},
    {"M_H_5R", AT_F, LK_HAMMER, W1, 0},
    {"M_H_7R", AT_F, LK_HAMMER, W1, 0},
    {"M_H_8R", AT_F, LK_HAMMER, W1, 0},
    /* the hammer, field and battle (hammerLook) */
    {"M_H_1", AT_F, LK_HAMMER, W1, 0},
    {"M_H_1A", AT_B, LK_HAMMER, B1, 0},
    {"M_H_1B", AT_B, LK_HAMMER, B1, 0},
    {"M_H_1C", AT_B, LK_HAMMER, B1, 0},
    {"M_H_2", AT_FB, LK_HAMMER, W1, 0},
    {"M_H_2A", AT_B, LK_HAMMER, B2, 0},
    {"M_H_2B", AT_B, LK_HAMMER, B2, 0},
    {"M_H_3", AT_FB, LK_HAMMER, B2, 0},
    {"M_H_3A", AT_F, LK_HAMMER, B2, 0},
    {"M_H_3B", AT_F, LK_HAMMER, B2, 0},
    {"M_H_4", AT_FB, LK_HAMMER, W1, 0},
    {"M_H_5", AT_F, LK_HAMMER, W1, 0},
    {"M_H_5A", AT_B, LK_HAMMER, B1, 0},
    {"M_H_5B", AT_B, LK_HAMMER, B1, 0},
    {"M_H_5C", AT_B, LK_HAMMER, B1, 0},
    {"M_H_6", AT_FB, LK_HAMMER, B2, 0},
    {"M_H_6A", AT_FB, LK_HAMMER, B2, 0},
    {"M_H_6B", AT_FB, LK_HAMMER, B2, 0},
    {"M_H_7", AT_FB, LK_HAMMER, W1, 0},
    {"M_H_8", AT_FB, LK_HAMMER, W1, 0},
    {"M_H_9", AT_F, LK_HAMMER, B2, 0},
    {"M_H_9A", AT_FB, LK_HAMMER, B2, 0},
    {"M_H_9B", AT_FB, LK_HAMMER, B2, 0},
    {"M_H_9C", AT_B, LK_HAMMER, B1, 0},
    {"M_H_10", AT_B, LK_HAMMER, B2, 0},
    {"M_H_10A", AT_B, LK_HAMMER, B2, 0},
    {"M_H_10B", AT_B, LK_HAMMER, B2, 0},
    {"M_H_11", AT_B, LK_HAMMER, B2, 0},
    {"M_H_12", AT_B, LK_HAMMER, B2, 0},
    {"M_H_13", AT_B, LK_HAMMER, B1, 0},
    {"M_H_14", AT_B, LK_HAMMER, B1, 0},
    {"M_H_15", AT_B, LK_HAMMER, B1, 0},
    {"M_H_16", AT_B, LK_HAMMER, B1, 0},
    {"M_H_17A", AT_B, LK_HAMMER, B1, 0},
    {"M_H_17B", AT_B, LK_HAMMER, B1, 0},
    {"M_H_17C", AT_B, LK_HAMMER, B1, 0},
    {"M_H_18A", AT_B, LK_HAMMER, B1, 0},
    {"M_H_18B", AT_B, LK_HAMMER, B1, 0},
    {"M_H_18C", AT_B, LK_HAMMER, B1, 0},
    {"M_H_19A", AT_B, LK_HAMMER, B1, 0},
    {"M_H_19B", AT_B, LK_HAMMER, B1, 0},
    {"M_H_19C", AT_B, LK_HAMMER, B1, 0},
    /* hurt, knocked down, getting up, statuses */
    {"M_D_1", AT_F, LK_PLAIN, M1, M1_Hurt},
    {"M_D_1", AT_B, LK_STATUS, M1, M1_Hurt}, /* (burnt: MarioB3's BurnHurt) */
    {"M_D_2", AT_F, LK_PLAIN, M1, M1_FallDown},
    {"M_D_2", AT_B, LK_KNOCKED, B1, B1_Trip},
    {"M_D_6", AT_FB, LK_PLAIN, W2, W2_Panic},
    {"M_D_7", AT_FB, LK_PLAIN, M1, M1_Fallen},
    {"M_D_7B", AT_F, LK_PLAIN, M1, M1_GetUp},
    {"M_D_8", AT_F, LK_PLAIN, W2, W2_Collapse},
    {"M_U_3", AT_FB, LK_PLAIN, M1, M1_GetUp},
    {"M_I_S", AT_FB, LK_PLAIN, M1, M1_TiredIdle},
    {"M_N_5", AT_B, LK_PLAIN, B1, B1_Sleep},
    {"M_Z_10", AT_B, LK_STATUS, M1, M1_Still}, /* (stopped: PM64's Still; frozen: its Frozen) */
    {"M_Z_11", AT_B, LK_PLAIN, M1, M1_FallDown},
    {"M_I_6", AT_F, LK_PLAIN, W2, W2_LayingDown},
    {"M_I_O", AT_F, LK_PLAIN, W2, W2_Panic},
    {"M_I_O", AT_B, LK_PLAIN, W2, W2_PanicHover}, /* (zero gravity: floating) */
    /* thinking, talking, the story's poses */
    {"M_X_1", AT_F, LK_PLAIN, M1, M1_Thinking},
    {"M_X_1", AT_B, LK_STATUS, M1, M1_Thinking}, /* (dizzy or confused: PM64's Dizzy) */
    {"M_I_5", AT_F, LK_PLAIN, W2, W2_IdleYawning}, /* (standing still a long while: the yawn before he dozes) */
    {"M_I_2", AT_FB, LK_PLAIN, M1, M1_Question},
    {"M_I_3", AT_F, LK_PLAIN, M1, M1_Question},
    {"M_N_1", AT_F, LK_PLAIN, M1, M1_LookUp},
    {"M_N_3", AT_F, LK_PLAIN, M1, M1_LookUp},
    {"M_N_2", AT_FB, LK_PLAIN, W2, W2_NodYesTwice},
    {"M_N_B", AT_F, LK_PLAIN, W2, W2_SpeakUp},
    {"M_N_C", AT_FB, LK_PLAIN, W2, W2_SpeakUp},
    {"M_I_N", AT_F, LK_PLAIN, M1, M1_Idle},
    {"M_I_Z", AT_F, LK_PLAIN, W2, W2_DeepExhale},
    {"M_N_10", AT_F, LK_PLAIN, M1, M1_Chuckle},
    {"M_I_G", AT_F, LK_PLAIN, M1, M1_FightingStance},
    {"M_N_9", AT_F, LK_PLAIN, M1, M1_FightingStance},
    {"M_I_Y", AT_FB, LK_PLAIN, W2, W2_Surprise},
    {"M_N_5A", AT_F, LK_PLAIN, W2, W2_SleepStanding}, /* (asleep on his feet, as PM64's Mario dozes) */
    {"M_N_5B", AT_F, LK_HOP, W2, W2_JoltAwake},
    {"M_N_7", AT_FB, LK_PLAIN, W2, W2_Shocked}, /* (startled, stepping back) */
    {"M_N_11", AT_F, LK_PLAIN, W2, W2_SitNodYes},
    {"M_Z_9", AT_F, LK_PLAIN, W2, W2_LookAround},
    {"M_B_1", AT_F, LK_PLAIN, W2, W2_TouchNose},
    {"M_B_2", AT_F, LK_PLAIN, M1, M1_Pray},
    {"M_B_2", AT_B, LK_PLAIN, M1, M1_Crouch}, /* (Defend: PM64's guard) */
    {"M_B_3", AT_FB, LK_PLAIN, M1, M1_Pray},
    {"M_I_7", AT_F, LK_PLAIN, M1, M1_Idle},
    {"M_I_M", AT_F, LK_PLAIN, M1, M1_Still},
    {"M_L_1", AT_F, LK_PLAIN, W2, W2_SpeakUp},
    {"M_L_2", AT_F, LK_PLAIN, M1, M1_Eat},
    {"M_L_3", AT_F, LK_PLAIN, M1, M1_Eat},
    {"M_L_4", AT_F, LK_PLAIN, M1, M1_Eat},
    {"M_F_1", AT_F, LK_PLAIN, B1, B1_JumpForJoy},
    {"M_C_2", AT_FB, LK_PLAIN, M1, M1_ThumbsUp},
    {"M_C_3", AT_F, LK_PLAIN, M1, M1_FightingStance},
    {"M_C_3", AT_B, LK_COMMAND, M1, M1_FightingStance},
    /* items, carrying, pushing, throwing */
    {"M_I_1", AT_F, LK_PLAIN, M1, M1_GetItem},
    {"M_I_1", AT_B, LK_PLAIN, M1, M1_UsePower},
    {"M_I_U", AT_F, LK_PLAIN, M1, M1_GetItem},
    {"M_C_4", AT_B, LK_PLAIN, M1, M1_UsePower}, /* (PM64 holds up the item it uses) */
    {"M_C_1", AT_FB, LK_PLAIN, M1, M1_Throw},
    {"M_U_2", AT_FB, LK_PLAIN, W1, W1_Lift},
    {"M_O_1", AT_F, LK_PLAIN, W2, W2_PushSide},
    {"M_O_2", AT_F, LK_PLAIN, W1, W1_PushToward},
    /* riding: Yoshi, Flurrie */
    {"M_Y_1", AT_F, LK_YOSHI, W2, W2_RideLaki},
    {"M_Y_2", AT_F, LK_YOSHI, W2, W2_RideLaki},
    {"M_Y_3", AT_F, LK_YOSHI, W2, W2_RideLaki},
    {"M_A_2A", AT_F, LK_PLAIN, W2, W2_HoldOnto},
    {"M_A_2B", AT_F, LK_PLAIN, W2, W2_HoldOnto},
    {"M_A_2C", AT_F, LK_PLAIN, W2, W2_HoldOnto},
    /* the crowd, special moves, the victory */
    {"M_N_8", AT_B, LK_PLAIN, B1, B1_JumpForJoy},
    {"M_C_2A", AT_B, LK_PLAIN, M1, M1_UsePower},
    {"M_C_2B", AT_B, LK_PLAIN, M1, M1_UsePower},
    {"M_C_2C", AT_B, LK_PLAIN, M1, M1_ThumbsUp},
    {"M_V_2", AT_F, LK_PLAIN, M1, M1_ThumbsUp},
    {"M_V_2", AT_B, LK_CELEBRATE, M1, M1_ThumbsUp},
    {"M_V_1", AT_B, LK_PLAIN, W2, W2_DeepExhale}, /* (relief: got away, came round) */
    /* the Stylishes */
    {"M_A_3A", AT_B, LK_JUMP, M1, M1_Jump},
    {"M_A_3B", AT_B, LK_STY_POSE, M1, M1_ThumbsUp},
    {"M_A_4", AT_B, LK_STY_FLIP, M1, M1_Spin},
    {"M_A_5", AT_B, LK_STY_TWIRL, M1, M1_SpeedySpin},
    {"M_A_6", AT_B, LK_STY_LAYOUT, B1, B1_FingerWag},
    {"M_B_1", AT_B, LK_GUARD, M1, M1_Fall}, /* (by name the Stylish's roll; as the guarded pose, PM64's guard) */
};

static const LookEntry* lookEntry(const char* ttyd, int battle) {
    const int want = battle ? AT_B : AT_F;
    size_t i;
    if (ttyd == NULL) {
        return NULL;
    }
    for (i = 0; i < sizeof(kLook) / sizeof(kLook[0]); i++) {
        if ((kLook[i].where & want) != 0 && strcmp(kLook[i].ttyd, ttyd) == 0) {
            return &kLook[i];
        }
    }
    return NULL;
}

/* TTYD Mario's animation as Mario1's (his standing height's measure, and the look's last resort): its own row of
 * Mario1's, else his Idle */
int portPm64MarioAnim(const char* ttyd) {
    const LookEntry* e = lookEntry(ttyd, 0);
    return e != NULL && e->kind == LK_PLAIN && e->sprite == M1 ? e->anim : M1_Idle;
}

/* Tests (TTYD_PM64_LOG): once the ROM is linked, every entry's animation checked against the sprite the ROM
 * really has ("[pm64] mario look table: 197 entries, every animation in the ROM's sprites"; else each one that
 * isn't, by name) */
void portPm64MarioLookTableCheck(void) {
    static unsigned sGenDone;
    size_t i;
    int bad = 0;
    const char* log = getenv("TTYD_PM64_LOG");
    if (log == NULL || log[0] == '\0' || log[0] == '0' || portPm64Linked() == PM64_NONE ||
        sGenDone == portPm64Generation() + 1) {
        return;
    }
    sGenDone = portPm64Generation() + 1;
    for (i = 0; i < sizeof(kLook) / sizeof(kLook[0]); i++) {
        const Pm64Sprite* s = portPm64PlayerSprite(kLook[i].sprite);
        if (kLook[i].kind == LK_HAMMER) {
            continue; /* (hammerLook's own rows, checked by pm64_mario_look_*) */
        }
        if (s == NULL || kLook[i].anim >= portPm64SpriteAnimCount(s)) {
            printf("[pm64] mario look table: %s (%s) wants player sprite %d anim %d, which the ROM hasn't\n",
                   kLook[i].ttyd, kLook[i].where == AT_B ? "battle" : "field", kLook[i].sprite, kLook[i].anim);
            bad++;
        }
    }
    /* (the animations the look picks beyond the table's own: statusLook, knockedLook, LK_GUARD, battleEffectLook,
       battleJump, celebrate, the paper looks) */
    {
        static const struct {
            signed char sprite;
            unsigned char anim;
            const char* what;
        } kAlt[] = {
            {M1, M1_Frozen, "frozen"},        {B1, B1_Sick, "dizzy"},        {B3, B3_BurnHurt, "burnt"},
            {B1, B1_Dying, "death"},          {M1, M1_Crouch, "guard"},      {B1, B1_AdjustCap, "lucky"},
            {M1, M1_SpinJump, "spin jump"},   {M1, M1_Still, "pipe"},        {B1, B1_FingerWag, "victory"},
            {M1, M1_DustOff, "victory"},      {M1, M1_Chuckle, "victory"},   {B1, B1_JumpForJoy, "victory"},
            {W2, W2_HangSwingingLegs, "hook"}, {M1, M1_FallDown, "fallback"},
        };
        for (i = 0; i < sizeof(kAlt) / sizeof(kAlt[0]); i++) {
            const Pm64Sprite* s = portPm64PlayerSprite(kAlt[i].sprite);
            if (s == NULL || kAlt[i].anim >= portPm64SpriteAnimCount(s)) {
                printf("[pm64] mario look table: %s wants player sprite %d anim %d, which the ROM hasn't\n",
                       kAlt[i].what, kAlt[i].sprite, kAlt[i].anim);
                bad++;
            }
        }
    }
    printf("[pm64] mario look table: %d entries, %s\n", (int)(sizeof(kLook) / sizeof(kLook[0])),
           bad ? "some animations missing from the ROM's sprites" : "every animation in the ROM's sprites");
    fflush(stdout);
}

/* The hammer. TTYD's is a part of Mario's model, shown in his hammer animations (M_H_<n><step>); PM64 has no
 * hammer of its own to draw beside him: its swings are animations of the player sprites with the hammer in Mario's
 * hands (the decomp's player_sprite_names.yaml), so those are what the look plays, PM64's own steps at PM64's own
 * timing (its battle scripts, HammerSupport.inc.c: a Wait(n) is 2n of our frames, as the sprites' own clock).
 * TTYD's animation says which part of the move it is; how long it has played (frames) says where PM64 would be.
 *   field (mot_hammer.c): a swing M_H_1 / 4 / 7 by level, M_H_2 / 5 / 8 when it strikes something (R: from the
 *     back): MarioW1's Smash<L>_Miss / Smash<L>_Hit (_Back); the Spin Hammer M_H_3 / 6 / 9 raised, A charging,
 *     B released and spinning: PM64 has no field Spin Hammer, so its Spin Smash's (MarioB2 SpinSmash<L>: raised,
 *     held, Hold2 charged, the pre-swing and the swing around)
 *   battle (battle_mario.c): A raised (30 frames), B held for the command, C swung (13 / 14 / 15 Piercing Blow's,
 *     Quake's; 16 Piercing Blow's after): MarioB1's Smash<L>: Begin (the hammer on the ground, 20 frames: the
 *     raise delay with the stick let go), PullBack (Wait 4), Hold1, Hold2 once the command's gauge is full, then
 *     PreSwing (Wait 3) and Swing; for the Hammer, its badges (Power and Mega Smash, Head Rattle, Ice Smash,
 *     Piercing Blow), Quake Hammer and Fire Drive (17 / 18 / 19: TTYD's own, PM64's swing); the Spin Hammer 2 / 6
 *     / 10 (A raised and held, B spun): MarioB2's SpinSmash<L> (Raise, Hold1 / Hold2, PreSwing, Swing); Hammer
 *     Throw 3 / 7 / 11 (raised and held as the Hammer: MarioB2's HammerThrow raise and hold are the same frames):
 *     Throw at once (TTYD lets go of the hammer 4 frames in: PM64's PreThrow first would show it in his hands and
 *     in the air together for 10 frames; the Throw's own swing still holds it 8); the thrown hammer, a part of its own (4 / 8 / 12): MarioB2's Hammer<L>, the sprite
 *     PM64 throws, turned as TTYD turns the part */
#define B1_SMASH(l) (13 + 7 * ((l) - 1)) /* Begin; + 1 PullBack, 2 Hold1, 3 Hold2, 4 PreSwing, 5 Swing */
#define B2_SPIN(l) (6 * ((l) - 1))       /* SpinSmash Begin; + 1 Raise, 2 Hold1, 3 Hold2, 4 PreSwing, 5 Swing */
#define B2_HAMMER(l) (18 + (l) - 1)      /* the thrown hammer */
#define B2_THROW(l) (22 + 6 * ((l) - 1)) /* HammerThrow Begin; + 4 PreThrow, 5 Throw */
#define W1_SMASH(l) (16 + 4 * ((l) - 1)) /* Miss; + 1 Miss_Back, 2 Hit, 3 Hit_Back */
#define PM64_WAIT(n) (2 * (n))           /* (a PM64 script's Wait in our frames) */

/* the hammer's action command (TTYD's stick held left, ac_stick_keep_left.c) held with its gauge full: PM64's
 * Hold2 (HammerSupport: once the action's progress is set) */
static int hammerCharged(int t) {
    static unsigned sFullFrom; /* (the animation it was full in: from then on Hold2, as PM64 never goes back) */
    BattleWork* wp = _battleWorkPointer;
    const unsigned from = gp != NULL ? gp->retraceCount - (unsigned)t + 1u : 0u;
    if (wp != NULL && wp->actionCommands.maincb == battleAcMain_StickKeepLeft && wp->actionCommands.acState == 1001 &&
        wp->actionCommands.params[4] != 0) {
        sFullFrom = from;
    }
    return from != 0u && sFullFrom == from;
}

static int hammerLook(int n, const char* step, int battle, int t, int* sprite) {
    int level;
    const char s = step[0];
    if (!battle) {
        if (n < 1 || n > 9) {
            return -1;
        }
        level = (n + 2) / 3;
        if (n % 3 == 0) {
            *sprite = PM64_PLAYER_MARIOB2;
            if (s == 'B') {
                return B2_SPIN(level) + (t < PM64_WAIT(3) ? 4 : 5);
            }
            /* (raised as the stick is turned, A from the first charge on: one Raise played on, then held; Hold2
               once fully charged, mot_hammer's charge 3) */
            return B2_SPIN(level) + (marioGetPtr()->hammerChargeLv >= 3 ? 3 : s == 'A' && t >= 24 ? 2 : 1);
        }
        *sprite = PM64_PLAYER_MARIOW1;
        return W1_SMASH(level) + (n % 3 == 2 ? 2 : 0) + (s == 'R' ? 1 : 0);
    }
    switch (n) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 13:
    case 16:
    case 17:
        level = 1;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 14:
    case 18:
        level = 2;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 15:
    case 19:
        level = 3;
        break;
    default:
        return -1;
    }
    if (n == 4 || n == 8 || n == 12) {
        *sprite = PM64_PLAYER_MARIOB2;
        return B2_HAMMER(level);
    }
    if (n == 3 || n == 7 || n == 11) {
        *sprite = PM64_PLAYER_MARIOB2;
        return B2_THROW(level) + 5;
    }
    if (n == 2 || n == 6 || n == 10) {
        *sprite = PM64_PLAYER_MARIOB2;
        if (s == 'B') {
            return B2_SPIN(level) + (t < PM64_WAIT(3) ? 4 : 5);
        }
        return B2_SPIN(level) + (t < 24 ? 1 : hammerCharged(t) ? 3 : 2);
    }
    *sprite = PM64_PLAYER_MARIOB1;
    if (n == 16) {
        return B1_SMASH(level) + 5; /* (Piercing Blow's after: the swing's end, played on) */
    }
    if (s == 'A' && n >= 17) {
        /* (Fire Drive's raise is 20 frames: PM64's raise delay shortened, as with the stick held early) */
        return B1_SMASH(level) + (t < PM64_WAIT(6) ? 0 : t < PM64_WAIT(10) ? 1 : 2);
    }
    if (s == 'A') {
        return B1_SMASH(level) + (t < PM64_WAIT(10) ? 0 : t < PM64_WAIT(14) ? 1 : hammerCharged(t) ? 3 : 2);
    }
    if (s == 'B') {
        return B1_SMASH(level) + (hammerCharged(t) ? 3 : 2);
    }
    return B1_SMASH(level) + (t < PM64_WAIT(3) ? 4 : 5);
}

/* --- PM64's own choices and Mario's own Stylishes --- */

static float easeInOut(float x) {
    x = x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x;
    return x * x * (3.0f - 2.0f * x);
}

static float easeOut(float x) {
    x = x < 0.0f ? 0.0f : x > 1.0f ? 1.0f : x;
    x = 1.0f - x;
    return 1.0f - x * x * x;
}

/* a small number from a start frame (the pick made once per playing of the animation, the same every frame) */
static unsigned pickOf(unsigned start, unsigned salt) {
    unsigned h = start * 2654435761u ^ salt * 0x9E3779B9u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    return h;
}

/* The victory (battle_seq_end.c's M_V_2) as PM64 picks its celebration (the decomp's ChoosePlayerCelebrationAnim:
 * one time in ten a pick among JumpForJoy and Chuckle, else by how much HP Mario has left: a quarter or less
 * DustOff, half or less ThumbsUp, three quarters or less FingerWag, more FingerWag four times in five, else
 * JumpForJoy). Made once each time the victory starts. */
static int celebrate(int frames, int* sprite) {
    BattleWork* wp = _battleWorkPointer;
    const BattleUnit* m = wp != NULL ? BattleGetMarioPtr(wp) : NULL;
    const unsigned start = gp != NULL ? gp->retraceCount - (unsigned)frames : 0u;
    const unsigned r = pickOf(start, 1u) % 100u, r2 = pickOf(start, 2u) % 100u;
    float hp = 1.0f;
    if (m != NULL && m->maxHp > 0) {
        hp = (float)m->currentHp / (float)m->maxHp;
    }
    if (r < 10u) {
        *sprite = r2 < 50u ? PM64_PLAYER_MARIOB1 : PM64_PLAYER_MARIO1;
        return r2 < 50u ? B1_JumpForJoy : M1_Chuckle;
    }
    if (hp <= 0.25f) {
        *sprite = PM64_PLAYER_MARIO1;
        return M1_DustOff;
    }
    if (hp <= 0.5f) {
        *sprite = PM64_PLAYER_MARIO1;
        return M1_ThumbsUp;
    }
    *sprite = PM64_PLAYER_MARIOB1;
    return hp > 0.75f && r2 >= 80u ? B1_JumpForJoy : B1_FingerWag;
}

/* battle's command wait (M_C_3): at the command menu (BtlUnit_SetCommandAnimPose's PART_ANIM_COMMAND_WAIT) PM64's
 * Mario thinks it over (bMarioIdleAnims' THINKING: Mario1's Thinking); elsewhere (a move's mid-air pose) his
 * fists-up stance */
static int commandWait(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* m = wp != NULL ? BattleGetMarioPtr(wp) : NULL;
    const BattleUnitPart* part = m != NULL ? BtlUnit_GetPartsPtr(m, BtlUnit_GetBodyPartsId(m)) : NULL;
    return part != NULL && (part->animFlags & PART_ANIM_COMMAND_WAIT) != 0;
}

/* The Stylishes. PM64 has none; its Mario does his own, made of his PM64 sprites (the poses a tester picked from
 * them, #suggestions 2026-12-07): a turn of his paper through the air on an eased curve (slow in, quick through,
 * slow out: never a pose frozen mid-air), then a pose of PM64's he holds to the landing. t: frames the TTYD
 * animation has played (60 a second).
 *   tuck   PM64's crouched spin: MarioB2's Hammer Throw follow-through (curled, gloves tucked under him), from
 *          after the hammer has left his hands (its 6th frame: TUCK_FROM)
 *   flip   (M_A_4) a backflip: tucked, turned once round backwards over 18 frames, then his mid-step leap (Spin)
 *   twirl  (M_A_5) a pirouette: his mid-step leap, spun once round on the spot (easing out over 16), then both
 *          arms out (SpeedySpin)
 *   layout (M_A_6) a front flip: tucked, turned once forwards over 18, then a finger wag
 *   pose   (M_A_3B) a spin and a thumbs up: his mid-step leap, one turn on the spot (easing out over 14)
 *   roll   (M_B_1, the Stylish on the way down) a roll: tucked, turned once backwards over 12
 * roll: degrees about his middle (+ backwards, his head toward his back); spin: about his up axis */
#define TUCK_ANIM (B2_THROW(1) + 5) /* MarioB2's HammerThrow1 Throw */
#define TUCK_FROM 6        /* (its frames 6 on: curled, the hammer gone) */
static int stylish(int kind, const LookEntry* e, int t, int* sprite, Pm64LookMove* mv) {
    int during, len, tuck = 0;
    float turn;
    switch (kind) {
    case LK_STY_FLIP:
        len = 18;
        tuck = 1;
        break;
    case LK_STY_TWIRL:
        len = 16;
        break;
    case LK_STY_LAYOUT:
        len = 18;
        tuck = 1;
        break;
    case LK_STY_POSE:
        len = 14;
        break;
    default:
        len = 12;
        tuck = 1;
        break;
    }
    if (t >= len) {
        *sprite = e->sprite;
        return e->anim;
    }
    if (tuck && portPm64PlayerSprite(PM64_PLAYER_MARIOB2) != NULL) {
        *sprite = PM64_PLAYER_MARIOB2;
        during = TUCK_ANIM;
        if (mv != NULL) {
            mv->from = TUCK_FROM;
        }
    } else {
        *sprite = PM64_PLAYER_MARIO1;
        during = tuck ? M1_SpinJump : M1_Spin;
    }
    if (mv != NULL) {
        turn = kind == LK_STY_TWIRL || kind == LK_STY_POSE ? easeOut((float)t / (float)len)
                                                           : easeInOut((float)t / (float)len);
        switch (kind) {
        case LK_STY_TWIRL:
        case LK_STY_POSE:
            mv->spin = 360.0f * turn;
            break;
        case LK_STY_LAYOUT:
            mv->roll = -360.0f * turn;
            break;
        default:
            mv->roll = 360.0f * turn;
            break;
        }
        /* (gathered up for the turn and opening out: a little squash at its start, a stretch through its middle) */
        mv->sy = t < 4 ? 0.9f + 0.025f * (float)t : 1.0f + 0.05f * sinf(3.1415927f * (float)t / (float)len);
        mv->sx = 2.0f - mv->sy;
    }
    return during;
}

/* battle's jump (M_J_1B; the Stylish hop M_A_3A, the hop home M_Z_1): the entry's own (his Jump, Still); while the
 * move turns him about his up axis (the Tornado Jump's spin, btlevtcmd_AddRotate) or head over heels (the Spin Jump,
 * the hammer's hop home) PM64's SpinJump, curled as its Super and Ultra Jumps spin */
static int battleJump(const LookEntry* e) {
    BattleWork* wp = _battleWorkPointer;
    const BattleUnit* m = wp != NULL ? BattleGetMarioPtr(wp) : NULL;
    float r;
    if (m == NULL) {
        return e->anim;
    }
    r = fmodf(fabsf(m->rotation.y), 360.0f);
    if (e->anim != M1_Still && r > 1.0f && r < 359.0f) {
        return M1_SpinJump; /* (standing, a turn about his up axis is a scene's facing, never a spin) */
    }
    /* (the Spin Jump's first leap and somersault turn him head over heels: PM64's Super Jump curls up too) */
    r = fmodf(fabsf(m->rotation.z), 360.0f);
    return r > 1.0f && r < 359.0f ? M1_SpinJump : e->anim;
}

static BattleUnit* battleMario(void) {
    BattleWork* wp = _battleWorkPointer;
    return wp != NULL ? BattleGetMarioPtr(wp) : NULL;
}

static const BattleUnitPart* battleMarioBody(void) {
    BattleUnit* m = battleMario();
    return m != NULL ? BtlUnit_GetPartsPtr(m, BtlUnit_GetBodyPartsId(m)) : NULL;
}

/* the palette the look draws his sprite in (-1: the sprite's own): MarioB3's Burnt while he is burnt (statusLook) */
static int sLookPalette = -1;
#define B3_PAL_BURNT 24 /* (MarioB3's palettes: Default .. Red_Shocked, then Burnt; player_sprite_names.yaml) */

int portPm64MarioLookPalette(void) {
    return sLookPalette;
}

/* battle's status poses as PM64 plays them (the decomp's bMarioIdleAnims, actors.c, picked by eye from the ROM's
 * sprites): TTYD's hand to the chin (M_X_1) while he is dizzy or confused is PM64's dizzy idle, MarioB1's Sick (its
 * sway, hand to his head; Mario1's "Dizzy" is a flinch); TTYD's stopped and frozen M_Z_10 is PM64's STOP, Mario1's
 * Still, and its FROZEN, Mario1's Frozen (his flinch, held); TTYD's hurt (M_D_1) blackened by a fire or explosion
 * hit (pose 29) is MarioB3's BurnHurt in its Burnt palette. Else the entry's own. */
static int statusLook(const LookEntry* e, int* sprite) {
    BattleUnit* m = battleMario();
    const BattleUnitPart* part = battleMarioBody();
    if (m != NULL && strcmp(e->ttyd, "M_X_1") == 0 &&
        (BtlUnit_CheckStatus(m, STATUS_DIZZY) || BtlUnit_CheckStatus(m, STATUS_CONFUSE)) &&
        portPm64PlayerSprite(PM64_PLAYER_MARIOB1) != NULL) {
        *sprite = PM64_PLAYER_MARIOB1;
        return B1_Sick;
    }
    if (m != NULL && strcmp(e->ttyd, "M_Z_10") == 0 && BtlUnit_CheckStatus(m, STATUS_FREEZE)) {
        *sprite = PM64_PLAYER_MARIO1;
        return M1_Frozen;
    }
    if (part != NULL && strcmp(e->ttyd, "M_D_1") == 0 &&
        (part->animFlags & (PART_ANIM_BLACKEN | PART_ANIM_BLACKEN_EVT)) != 0 &&
        portPm64PlayerSprite(PM64_PLAYER_MARIOB3) != NULL) {
        *sprite = PM64_PLAYER_MARIOB3;
        sLookPalette = B3_PAL_BURNT;
        return B3_BurnHurt;
    }
    *sprite = e->sprite;
    return e->anim;
}

/* battle's M_B_1: set by a move's script by name, the Stylish's roll on the way down (LK_STY_ROLL); picked from the
 * pose table (a guarded hit, pose 31: not PART_ANIM_MANUAL_POSE) PM64's guard, his Crouch (player_events.c) */
static int guardIsPose(void) {
    const BattleUnitPart* part = battleMarioBody();
    return part != NULL && (part->animFlags & PART_ANIM_MANUAL_POSE) == 0;
}

/* battle's M_D_2 at 0 HP: Mario's death (unit_mario.c mario_dead_event: TTYD's collapse for 2 seconds, then the
 * unit is gone) as PM64's (EVS_PlayerDies): MarioB1's Dying spun round fast (60 degrees a PM64 frame for 30, then
 * 36 for 10: 30 and 18 a frame of ours), a pause, then tipped over backwards onto the floor, the tip speeding up
 * as PM64's (1, 3, 5... degrees a PM64 frame to 90). Else a tumble: PM64's Trip. */
static int knockedLook(const LookEntry* e, int t, int* sprite, Pm64LookMove* mv) {
    BattleUnit* m = battleMario();
    if (m == NULL || m->currentHp > 0 || portPm64PlayerSprite(PM64_PLAYER_MARIOB1) == NULL) {
        *sprite = e->sprite;
        return e->anim;
    }
    *sprite = PM64_PLAYER_MARIOB1;
    if (mv != NULL) {
        if (t < 60) {
            mv->spin = 30.0f * (float)t;
        } else if (t < 80) {
            mv->spin = 1800.0f + 18.0f * (float)(t - 60);
        }
        if (t >= 96) {
            const float k = (float)(t - 96) / 2.0f; /* (PM64 frames into the tip: k * k degrees) */
            mv->tip = k * k > 90.0f ? 90.0f : k * k;
        }
    }
    return B1_Dying;
}

/* --- the Spring Jump (p_jyabara), which TTYD draws as his model on a paper accordion: PM64's own sprites ---
 * PM64 has no spring; its Mario coils into his BeforeJump crouch and is squashed down on an eased curve as each
 * charge level is reached (TTYD's PM_J_<n>A coiling to level n, PM_J_<n>B held there, a tremble at the top level),
 * shoots up stretched (PM_J_1C: his Jump, easing back to his shape; in battle, turned round by the move, PM64's
 * SpinJump), falls (PM_J_1D), is squashed against a ceiling and recovers (PM_J_1F / 1G), and wobbles to a stop on
 * landing (PM_J_1H: a sway easing out). Grabbing a spring hook in the field (M_J_5A with no paper, the motion
 * still the spring's): PM64's hang, swinging his legs (MarioW2 HangSwingingLegs). */
/* the paper effects over Mario's pose, not a fold of his own (the "p_" files the look draws as his pose's look):
 * battle's p_b_st, and p_bibi, the shimmer of Vivian's Veil as he sinks into her shadow (party_vivian.c) */
int portPm64MarioPaperOver(const char* paperFile) {
    return paperFile != NULL && (strcmp(paperFile, "p_b_st") == 0 || strcmp(paperFile, "p_bibi") == 0);
}

/* battle's paper effects on Mario (the effect file p_b_st: battle_event_default.c's miss, battle_disp.c's status
 * flickers), which TTYD plays by folding his model's paper over his pose. PM64 has no paper to fold; its Mario:
 *   a miss (TTYD's paper dodge, PM_Y_2A/2B; PM_F_3A/3B with Defense Down): PM64's Lucky (player_events.c
 *     EVENT_LUCKY), MarioB1's AdjustCap
 *   the flickers (Dodgy's PM_Y_1B, the see-through PM_Y_1A, the statuses' PM_C_* and PM_F_1* / PM_F_2): his own
 *     pose's look, as PM64 draws a status over the sprite and never folds it
 * frames: how long poseAnim (his pose underneath) has played. */
static int battleEffectLook(const char* paperAnim, const char* poseAnim, int battle, int frames, int* sprite,
                            Pm64LookMove* mv) {
    const size_t n = strlen(paperAnim);
    if (n >= 7 && battle && ((paperAnim[3] == 'Y' && paperAnim[5] == '2') || (paperAnim[3] == 'F' && paperAnim[5] == '3')) &&
        portPm64PlayerSprite(PM64_PLAYER_MARIOB1) != NULL) {
        *sprite = PM64_PLAYER_MARIOB1;
        if (mv != NULL) {
            mv->roll = mv->spin = mv->lift = 0.0f;
            mv->sx = mv->sy = 1.0f;
            mv->from = 0;
        }
        return B1_AdjustCap;
    }
    return portPm64MarioLookAnimMove(poseAnim, battle, frames, sprite, mv);
}

static const float kCoil[4] = {0.96f, 0.9f, 0.83f, 0.76f}; /* (his height at each charge level, 0 the spring out) */

/* the field's paper animation as Mario's motion set it (marioChgPaper: the Spring Jump's coil levels change it, which
   the paper pose's own animation doesn't show); NULL with no paper form on */
const char* portPm64MarioFieldPaper(void) {
    const MarioWork* mw = marioGetPtr();
    return mw != NULL && (mw->dispFlags & MARIO_DISP_FLAG_PAPER_ON) != 0 ? mw->paperAnimName : NULL;
}

int portPm64MarioPaperLook(const char* paperFile, const char* paperAnim, const char* poseAnim, int battle,
                           int frames, int* sprite, Pm64LookMove* mv) {
    const float t = (float)frames;
    float sy = 1.0f, roll = 0.0f;
    int anim, level;
    char c;
    if (mv != NULL) {
        mv->tip = 0.0f;
    }
    if (paperFile != NULL && paperAnim != NULL && portPm64MarioPaperOver(paperFile)) {
        return battleEffectLook(paperAnim, poseAnim, battle, frames, sprite, mv);
    }
    if (paperFile != NULL && strncmp(paperFile, "p_dokan_", 8) == 0) {
        /* a pipe (mot_dokan.c, evt_mario.c): TTYD rolls his paper up to slip in (PM_D_1A) and out (PM_D_1B); PM64's
           Mario goes down and up a pipe standing (Still), into and out of a side pipe walking (Walk) */
        *sprite = PM64_PLAYER_MARIO1;
        if (mv != NULL) {
            mv->roll = mv->spin = mv->lift = 0.0f;
            mv->sx = mv->sy = 1.0f;
            mv->from = 0;
        }
        return paperFile[8] == 'x' ? M1_Walk : M1_Still;
    }
    if (paperFile == NULL || paperAnim == NULL) {
        MarioWork* mw = battle ? NULL : marioGetPtr();
        if (mw == NULL || mw->currMotionId != MARIO_MOTION_JABARA || poseAnim == NULL ||
            strcmp(poseAnim, "M_J_5A") != 0 || (mw->dispFlags & MARIO_DISP_FLAG_PAPER_ON) != 0 ||
            portPm64PlayerSprite(PM64_PLAYER_MARIOW2) == NULL) {
            return -1;
        }
        *sprite = PM64_PLAYER_MARIOW2;
        return W2_HangSwingingLegs;
    }
    if (strcmp(paperFile, "p_jyabara") != 0 || strncmp(paperAnim, "PM_J_", 5) != 0 || paperAnim[5] < '1' ||
        paperAnim[5] > '3' || (c = paperAnim[6]) == '\0') {
        return -1;
    }
    level = paperAnim[5] - '0';
    *sprite = PM64_PLAYER_MARIO1;
    switch (c) {
    case 'A': /* coiling to the level */
        anim = M1_BeforeJump;
        sy = kCoil[level - 1] + (kCoil[level] - kCoil[level - 1]) * easeOut(t / 10.0f);
        break;
    case 'B': /* held at it (level 1's B is also the field's first coil, from his standing height) */
        anim = M1_BeforeJump;
        sy = level == 1 ? 1.0f + (kCoil[1] - 1.0f) * easeOut(t / 8.0f) : kCoil[level];
        if (level == 3) {
            sy += 0.01f * sinf(t * 1.9f);
        }
        break;
    case 'C': /* the launch */
        anim = battle ? M1_SpinJump : M1_Jump;
        sy = 1.0f + 0.2f * (1.0f - easeOut(t / 16.0f));
        break;
    case 'D':
        anim = M1_Fall;
        break;
    case 'E': /* the spring coming out under him */
        anim = M1_BeforeJump;
        sy = 1.0f + (kCoil[0] - 1.0f) * easeOut(t / 8.0f);
        break;
    case 'F': /* squashed against the ceiling */
        anim = M1_Land;
        sy = 1.0f - 0.22f * easeOut(t / 8.0f);
        break;
    case 'G': /* opening out again */
        anim = M1_Land;
        sy = 0.78f + 0.22f * easeOut(t / 12.0f);
        break;
    case 'H': /* the wobble to a stop */
        anim = M1_Idle;
        roll = t < 60.0f ? 9.0f * sinf(t * 0.35f) * (1.0f - easeOut(t / 60.0f)) : 0.0f;
        sy = t < 12.0f ? 0.9f + 0.1f * easeOut(t / 12.0f) : 1.0f;
        break;
    default:
        return -1;
    }
    if (mv != NULL) {
        mv->roll = roll;
        mv->spin = mv->lift = 0.0f;
        mv->from = 0;
        mv->sy = sy;
        mv->sx = 1.0f + 0.6f * (1.0f - sy); /* (wider as he is squashed, narrower stretched) */
    }
    return anim;
}

int portPm64MarioLookAnimMove(const char* ttyd, int battle, int frames, int* sprite, Pm64LookMove* mv) {
    const LookEntry* e = lookEntry(ttyd, battle);
    int anim;
    *sprite = PM64_PLAYER_MARIO1;
    sLookPalette = -1;
    if (mv != NULL) {
        mv->roll = mv->spin = mv->lift = mv->tip = 0.0f;
        mv->sx = mv->sy = 1.0f;
        mv->from = 0;
    }
    if (e == NULL) {
        return M1_Idle; /* (a name of Mario's no table has: anim_parity.py check fails on it) */
    }
    switch (e->kind) {
    case LK_HAMMER: {
        const char* p = ttyd + 4;
        int n = 0, spr = PM64_PLAYER_MARIO1;
        while (*p >= '0' && *p <= '9' && n < 100) {
            n = n * 10 + (*p++ - '0');
        }
        if ((anim = hammerLook(n, p, battle, frames, &spr)) >= 0 && portPm64PlayerSprite(spr) != NULL) {
            *sprite = spr;
            return anim;
        }
        return M1_Idle;
    }
    case LK_SPIN_JUMP:
        return e->anim; /* (mot_hip.c: A_1A up and turning, A_1B the drop) */
    case LK_YOSHI:
        if (portPm64PlayerSprite(PM64_PLAYER_MARIOW2) == NULL) {
            return M1_Sit;
        }
        *sprite = PM64_PLAYER_MARIOW2;
        return e->anim;
    case LK_CELEBRATE:
        anim = celebrate(frames, sprite);
        if (portPm64PlayerSprite(*sprite) == NULL) {
            *sprite = PM64_PLAYER_MARIO1; /* (a cache without MarioB1: his thumbs up, never nothing) */
            return M1_ThumbsUp;
        }
        return anim;
    case LK_COMMAND:
        return commandWait() ? M1_Thinking : e->anim;
    case LK_JUMP:
        return battle ? battleJump(e) : e->anim;
    case LK_STATUS:
        return statusLook(e, sprite);
    case LK_KNOCKED:
        anim = knockedLook(e, frames, sprite, mv);
        if (portPm64PlayerSprite(*sprite) == NULL) {
            *sprite = PM64_PLAYER_MARIO1;
            return M1_FallDown;
        }
        return anim;
    case LK_GUARD:
        if (guardIsPose()) {
            return M1_Crouch; /* (PM64's guard) */
        }
        anim = stylish(LK_STY_ROLL, e, frames, sprite, mv);
        if (portPm64PlayerSprite(*sprite) == NULL) {
            *sprite = PM64_PLAYER_MARIO1;
            return M1_Jump;
        }
        return anim;
    case LK_HOP:
        /* (a hop up and back down on an eased arc: 16 frames, his height's eighth at its top) */
        if (mv != NULL && frames < 16) {
            mv->lift = 0.125f * portPm64MarioHeightPx() * sinf(3.1415927f * (float)frames / 16.0f);
        }
        break;
    case LK_STY_FLIP:
    case LK_STY_TWIRL:
    case LK_STY_LAYOUT:
    case LK_STY_POSE:
    case LK_STY_ROLL:
        anim = stylish(e->kind, e, frames, sprite, mv);
        if (portPm64PlayerSprite(*sprite) == NULL) {
            *sprite = PM64_PLAYER_MARIO1;
            return M1_Jump;
        }
        return anim;
    default:
        break;
    }
    if (portPm64PlayerSprite(e->sprite) == NULL) {
        return M1_Idle; /* (a ROM whose cache lacks the sprite: his Idle, never nothing) */
    }
    *sprite = e->sprite;
    return e->anim;
}

int portPm64MarioLookAnim(const char* ttyd, int battle, int frames, int* sprite) {
    return portPm64MarioLookAnimMove(ttyd, battle, frames, sprite, NULL);
}
