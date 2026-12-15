/* Sticker Star's Things as battle items (port/include/port/ss_things.h): the items' table entries, their attacks and
 * the Thing drawn on the stage while one lands. Their names, the collector who sells them: ss_things_aurora.c.
 *
 * There's no Sticker Star decomp: each attack is Paper Cut's own, made for TTYD's battles from what the Things are
 * known to do in their game, and sized as a rare one-time move (Thunder Rage's 5 to every foe is the game's own
 * biggest item; these go past it a little, and there is only one of each):
 *
 *   Fan            3 to every foe; Gale Force's blow-away (60%), fliers knocked down
 *   Scissors       6 to every foe, through Defense (a paper cut)
 *   Trumpet        4 to every foe, Dizzy for 2 turns (90%)
 *   Lightbulb      2 to every foe, Dizzy for 3 turns (100%): a blinding flash
 *   Bowling Ball   8 to every foe on the ground; flips shells and bomb-flippable foes
 *   Sponge         Mario and his partner: 15 HP and 10 FP each, then Defense +1 for 3 turns
 *   Baseball Bat   14 to one foe, through Defense; knocks a flier down
 *   Pocket Lighter 5 fire to every foe, Burn for 3 turns (100%)
 *   Shaved Ice     4 ice to every foe, Freeze for 2 turns (80%)
 *   Battery        7 electric to every foe, through Defense
 *   Pocket Watch   every foe Stopped for 4 turns (100%)
 * Statuses follow the foe's own resistances, as every item's do.
 *
 * On the stage: the user holds the Thing up as with any item (it's used up), the camera opens out, and the Thing's
 * own model from the linked game (its /Graphics/robj/ file, made a model of the game's by portSsModelInstall) comes
 * in with a puff of smoke, playing its animation (the first of each Thing's list its model has, else its first)
 * and moving its own way: hovering before the user (Fan, Trumpet), over the foes (Lightbulb, Pocket Lighter, Shaved Ice,
 * Battery, Pocket Watch), sweeping across them (Scissors), rolling along the ground (Bowling Ball), swung at the
 * foe picked (Baseball Bat) or over the user (Sponge). The attack lands at its hit frame and the Thing fades out
 * after. While it's out the battle music gives way to the Thing's own cue from the game (its STRM_BGM_M_ART_*
 * stream, portSsMusicOverride), when it has one. Unlinked (a save that keeps one), the same attack with TTYD's
 * smoke and sounds only. */
#include "port/ss_things.h"

#include "port/battlex.h"
#include "port/costume.h" /* portCosmeticPoolRoom, portCosmeticFindAnim */
#include "port/gameplus.h" /* portBgmName, portBgmCount */
#include "port/music.h"    /* portPsndBgmRestart */
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/sticker_star.h"
#include "port/pm64.h" /* portStickerFromPictureFill */

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_sub.h"
#include "battle/battle_weapon_power.h"
#include "data/item_data.h"
#include "driver/animdrv.h"
#include "driver/dispdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_audience.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "system.h"
#include <dolphin/mtx.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(PORT_SS_THINGS <= PORT_SS_THING_COUNT, "the Things' item ids: port/include/port/battlex.h");
_Static_assert(PORT_GSWF_SS_THINGS_FIRST + PORT_SS_THINGS - 1 <= PORT_GSWF_SS_THINGS_LAST,
               "the Things' bought flags: port/include/port/save_words.h");

/* the item scripts this shares (src/data/battle/battle_item_data.c) */
extern EvtWord _return_home_event[];
extern EvtWord ItemEvent_Support_Sub_UseDeclere[];
extern EvtWord ItemEvent_GetTarget[];
extern EvtWord ItemEvent_Support_Sub_Effect[];
extern EvtWord ItemEvent_Recovery_Core_Effect[];

/* how it moves on the stage */
enum {
    MOVE_FRONT, /* hovers before the user, facing the foes */
    MOVE_OVER,  /* high over the foes' side */
    MOVE_SWEEP, /* across the foes at their middle height */
    MOVE_ROLL,  /* along the ground from the user to past the last foe, turning */
    MOVE_SWING, /* beside the foe picked */
    MOVE_SELF,  /* over the user */
};

typedef struct Thing {
    const char* english;
    const char* description;
    const char* model;  /* its Graphics file in the linked game */
    const char* anims;  /* its animation: the first of these its model has ('|' between), else its first */
    const char* cue;    /* its music cue in the linked game (a sound/stream/ name), or NULL */
    const char* sfx;    /* TTYD's sound as it lands */
    int looks;          /* the TTYD item whose icon it shows */
    int story;          /* sold from this story point */
    int price;
    int move;
    float size;  /* its largest side drawn, in battle units */
    int hitAt;   /* frames out before the attack lands */
} Thing;

static const Thing kThings[PORT_SS_THINGS] = {
    {"Fan", "A Thing. Its gale hits all foes for 3 and can blow them away.",
     "/Graphics/robj/ROBJ_Fan.bcrez", "A_1|S_2|A_G_loop|A_G|S_1", "STRM_BGM_BTL_ELECTRIC_FAN", "SFX_ITEM_ICE_WIND1",
     ITEM_DIZZY_DIAL, STORY_STG2_00_BOGGLY_WOODS, 25, MOVE_FRONT, 90.0f, 50},
    {"Scissors", "A Thing. Snips all foes for 6, right through Defense.",
     "/Graphics/robj/ROBJ_Scissors01.bcrez", "A_1|A_E|A_G_loop|A_G|S_2|S_1", "STRM_BGM_M_ART_SCISSORS_1",
     "SFX_ITEM_KIRAKIRA_FALL1", ITEM_SHOOTING_STAR, STORY_STG2_00_BOGGLY_WOODS, 30, MOVE_SWEEP, 80.0f, 40},
    {"Trumpet", "A Thing. A blast hits all foes for 4 and makes them dizzy.",
     "/Graphics/robj/ROBJ_Trumpet.bcrez", "A_1|A_2|A_G_loop|A_G|S_2|S_1", "STRM_BGM_M_ART_TRUMPETS", "SFX_ITEM_HORROR1",
     ITEM_FRIGHT_MASK, STORY_STG3_00_WELCOME_TO_GLITZVILLE, 30, MOVE_FRONT, 80.0f, 50},
    {"Lightbulb", "A Thing. A blinding flash: 2 damage, all foes dizzy 3 turns.",
     "/Graphics/robj/ROBJ_Lamp.bcrez", "A_1|A_2|A_G_loop|A_G|S_2|S_1", NULL, "SFX_BTL_THUNDERS_ATTACK3", ITEM_THUNDER_BOLT,
     STORY_STG3_00_WELCOME_TO_GLITZVILLE, 25, MOVE_OVER, 60.0f, 45},
    {"Bowling Ball", "A Thing. Rolls into foes on the ground for 8; flips shells.",
     "/Graphics/robj/ROBJ_Bowling.bcrez", "A_1|A_G_loop|A_G|S_2|S_1", "STRM_BGM_M_ART_BOWLING_1", "SFX_ITEM_QUAKE1",
     ITEM_POW_BLOCK, STORY_STG4_00_WELCOME_TO_STAGE_4, 40, MOVE_ROLL, 40.0f, 35},
    {"Sponge", "A Thing. You and your partner: 15 HP, 10 FP and Defense +1.",
     "/Graphics/robj/ROBJ_Sponge.bcrez", "A_1|A_2|A_G_loop|A_G|S_2|S_1", NULL, "SFX_ITEM_HP_FP_CHANGE1", ITEM_ULTRA_SHROOM,
     STORY_STG4_00_WELCOME_TO_STAGE_4, 35, MOVE_SELF, 50.0f, 40},
    {"Baseball Bat", "A Thing. A home-run swing: 14 damage to one foe, through Defense.",
     "/Graphics/robj/ROBJ_Bat.bcrez", "A_1|A_G_loop|A_G|S_2|S_1", "STRM_BGM_M_ART_BASEBALL", "SFX_MOBJ_POW_BLOCK1",
     ITEM_POWER_PUNCH, STORY_STG5_00_LOGBOOK, 45, MOVE_SWING, 60.0f, 35}, /* (a bat a little taller than Mario) */
    {"Pocket Lighter", "A Thing. 5 fire damage to all foes, and it burns them.",
     "/Graphics/robj/ROBJ_Zippo.bcrez", "A_1|A_G_loop|A_G|S_2|S_1", "STRM_BGM_M_ART_FIRE_LIGHTER_BURN", "SFX_ITEM_FIRE_FLOWER1",
     ITEM_FIRE_FLOWER, STORY_STG6_00_START, 40, MOVE_OVER, 60.0f, 50},
    {"Shaved Ice", "A Thing. 4 ice damage to all foes, and it can freeze them.",
     "/Graphics/robj/ROBJ_Shaved_ice.bcrez", "A_1|A_G_loop|A_G|S_2|S_1", "STRM_BGM_M_ART_ICE", "SFX_ITEM_ICE_THUNDER_FALL1",
     ITEM_ICE_STORM, STORY_STG7_00_START, 40, MOVE_OVER, 70.0f, 50},
    {"Battery", "A Thing. 7 electric damage to all foes, right through Defense.",
     "/Graphics/robj/ROBJ_Battery_1.bcrez", "A_1|A_G_loop|A_G|S_2|S_1", "STRM_BGM_M_ART_BATTERY_1", "SFX_BTL_THUNDERS_ATTACK4",
     ITEM_THUNDER_RAGE, STORY_STG7_00_START, 50, MOVE_OVER, 60.0f, 50},
    {"Pocket Watch", "A Thing. Stops time: no foe can move for 4 turns.",
     "/Graphics/robj/ROBJ_PocketWatch.bcrez", "A_1|A_G_loop|A_G|S_2|S_1", "STRM_BGM_M_ART_CLOCK", "SFX_ITEM_STOP_WATCH1",
     ITEM_STOPWATCH, STORY_STG8_00_START, 60, MOVE_OVER, 60.0f, 50},
};

/* --- the items --- */

int portSsThingIndex(int id) {
    const int i = id - PORT_SS_THING_MIN;
    return i >= 0 && i < PORT_SS_THINGS ? i : -1;
}

int portSsThingIs(int id) {
    return portSsThingIndex(id) >= 0;
}

int portSsThingId(int i) {
    return PORT_SS_THING_MIN + i;
}

static int ok(int i) {
    return i >= 0 && i < PORT_SS_THINGS;
}

const char* portSsThingEnglish(int i) {
    return ok(i) ? kThings[i].english : "";
}

const char* portSsThingDescription(int i) {
    return ok(i) ? kThings[i].description : "";
}

int portSsThingStory(int i) {
    return ok(i) ? kThings[i].story : 0;
}

int portSsThingPrice(int i) {
    return ok(i) ? kThings[i].price : 0;
}

int portSsThingBought(int i) {
    return ok(i) && swGet(PORT_GSWF_SS_THINGS_FIRST + i);
}

void portSsThingSetBought(int i) {
    int k, n = 0;
    if (!ok(i)) {
        return;
    }
    swSet(PORT_GSWF_SS_THINGS_FIRST + i);
    for (k = 0; k < PORT_SS_THINGS; k++) {
        n += portSsThingBought(k);
    }
    printf("[ssthings] bought: %s (%d of %d on this file)\n", kThings[i].english, n, PORT_SS_THINGS);
    fflush(stdout);
}

int portSsThingsOn(void) {
    const int* v = portSettingsDeclare("ss_things", 1, 0, 1);
    return v != NULL && *v != 0 && portSsOn() && !portStateSyncOn() && !portReplayActive();
}

int portSsThingsHaven(void) {
    return portSsThingsOn() && gp != NULL && swByteGet(0) >= STORY_STG1_00_PETAL_MEADOWS;
}

int portSsThingsStock(int* out, int max) {
    int i, n = 0;
    portItemsInit();
    for (i = 0; i < PORT_SS_THINGS && n < max; i++) {
        if (!portSsThingBought(i) && swByteGet(0) >= kThings[i].story) {
            out[n++] = portSsThingId(i);
        }
    }
    return n;
}

int portSsThingsLater(void) {
    int i, n = 0;
    for (i = 0; i < PORT_SS_THINGS; i++) {
        n += !portSsThingBought(i) && swByteGet(0) < kThings[i].story;
    }
    return n;
}

/* --- their attacks --- */

static BattleWeapon sWeapon[PORT_SS_THINGS];
extern EvtWord ssthing_attack[];

static void weaponOf(int i, BattleWeapon* w) {
    const u32 foes = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |
                     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_MULTIPLE;
    memset(w, 0, sizeof(*w));
    w->itemId = portSsThingId(i);
    w->baseAccuracy = 100;
    w->reserved_14 = 1.0f;
    w->stylishCommandMultiplier = 1;
    w->reserved_19 = 1;
    w->bingoSlotChance = 1;
    w->reserved_1B = 1;
    w->hpDamageFn = weaponGetPowerDefault;
    w->targetClassFlags = foes;
    w->targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE;
    w->element = ELEMENT_NORMAL;
    w->acLevel = 3;
    w->reserved_6F = 2;
    w->special = SPECIAL_USABLE_IF_CONFUSED | SPECIAL_UNGUARDABLE;
    w->counterResistFlags = COUNTER_RESIST_ALL;
    w->targetWeightFlags = TARGET_WEIGHT_RANDOM;
    w->attackEvtScript = ssthing_attack;
    w->stageEffectRates[1] = 100; /* (the stage's own reactions, as the POW Block's: things fall from above) */
    w->stageEffectRates[2] = 100;
    w->stageEffectRates[3] = 100;
    switch (i) {
    case PORT_SS_THING_FAN:
        w->hpDamageWork[0] = 3;
        w->galeForceChance = 60;
        w->special |= SPECIAL_GROUNDS_WINGED;
        break;
    case PORT_SS_THING_SCISSORS:
        w->hpDamageWork[0] = 6;
        w->special |= SPECIAL_PIERCES_DEFENSE;
        break;
    case PORT_SS_THING_TRUMPET:
        w->hpDamageWork[0] = 4;
        w->dizzyChance = 90;
        w->dizzyTime = 2;
        break;
    case PORT_SS_THING_LIGHTBULB:
        w->hpDamageWork[0] = 2;
        w->dizzyChance = 100;
        w->dizzyTime = 3;
        break;
    case PORT_SS_THING_BOWLING_BALL:
        w->hpDamageWork[0] = 8;
        w->targetPropertyFlags |= TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING;
        w->special |= SPECIAL_FLIPS_SHELLED | SPECIAL_FLIPS_BOMB_FLIPPABLE;
        break;
    case PORT_SS_THING_SPONGE:
        /* Mario's side, both at once: the heal (the item's HP and FP) then Defense +1 */
        w->hpDamageFn = NULL;
        w->targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT |
                              TARGET_CLASS_NO_OPPOSING_ALLIANCE | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_MULTIPLE;
        w->targetPropertyFlags = TARGET_PROP_START_OWN_SIDE;
        w->special = SPECIAL_ALWAYS_HITS | SPECIAL_USABLE_IF_CONFUSED | SPECIAL_UNGUARDABLE;
        w->defChangeChance = 100;
        w->defChangeTime = 3;
        w->defChangeStrength = 1;
        memset(w->stageEffectRates, 0, sizeof(w->stageEffectRates));
        w->stageEffectRates[3] = 100;
        break;
    case PORT_SS_THING_BASEBALL_BAT:
        w->hpDamageWork[0] = 14;
        w->targetClassFlags = (foes & ~TARGET_CLASS_MULTIPLE) | TARGET_CLASS_SINGLE;
        w->special |= SPECIAL_PIERCES_DEFENSE | SPECIAL_GROUNDS_WINGED;
        break;
    case PORT_SS_THING_LIGHTER:
        w->hpDamageWork[0] = 5;
        w->element = ELEMENT_FIRE;
        w->burnChance = 100;
        w->burnTime = 3;
        break;
    case PORT_SS_THING_SHAVED_ICE:
        w->hpDamageWork[0] = 4;
        w->element = ELEMENT_ICE;
        w->freezeChance = 80;
        w->freezeTime = 2;
        break;
    case PORT_SS_THING_BATTERY:
        w->hpDamageWork[0] = 7;
        w->element = ELEMENT_ELECTRIC;
        w->special |= SPECIAL_PIERCES_DEFENSE;
        break;
    case PORT_SS_THING_POCKET_WATCH:
        w->hpDamageFn = NULL;
        w->stopChance = 100;
        w->stopTime = 4;
        break;
    }
}

void portSsThingsFill(void) {
    int i;
    for (i = 0; i < PORT_SS_THINGS; i++) {
        ItemData* d = &itemDataTable[portSsThingId(i)];
        const Thing* t = &kThings[i];
        weaponOf(i, &sWeapon[i]);
        d->usable_locations = itemDataTable[ITEM_POW_BLOCK].usable_locations; /* (in battle only) */
        d->type_sort_order = (s16)(itemDataTable[ITEM_POW_BLOCK].type_sort_order + 1 + i);
        d->buy_price = d->discount_price = (u16)t->price;
        d->sell_price = (u16)(t->price / 2);
        d->star_piece_price = 0;
        d->bp_cost = 0;
        d->hp_restored = (u8)(i == PORT_SS_THING_SPONGE ? 15 : 0); /* (the Sponge's heal: ItemEvent_Recovery_Core_Effect) */
        d->fp_restored = (u8)(i == PORT_SS_THING_SPONGE ? 10 : 0);
        d->icon_id = (u16)(PORT_ICON_SS_THING_BASE + i); /* (its own sticker from the linked game, else its
                                                            look-alike's picture: portSsThingIcon) */
        d->battle_params = &sWeapon[i];
    }
}

/* --- the icons: each Thing's own sticker from the linked game ---
 *
 * The UI vet: the Things showed other items' icons (the Fan a Dizzy Dial, the Baseball Bat a Power Punch, the Sponge
 * an Ultra Shroom), in the bag, the battle menu and the collector's shop alike. Each Thing's icon id is its own
 * (PORT_ICON_SS_THING_BASE + i), drawn in its TTYD look-alike's frame (portSsThingIconBin); its picture is made on
 * this device from the linked game's own sticker of it (its /Graphics/ item or sticker file named for it, the
 * picture cut to what isn't clear), with TTYD's sticker edge, as the Star Spirits' icons are made from the ROM. Not
 * linked, or no such file: the look-alike's own picture, as before. */

#define THING_ICON 64
static unsigned char sIcon[PORT_SS_THINGS][THING_ICON * THING_ICON * 4];
static signed char sIconState[PORT_SS_THINGS]; /* 0 not tried, 1 made, -1 can't be */
static char sIconLink[512];                     /* the link they were made from */

/* the words its sticker's file is named by (any one, '|' between), as a whole word of the name */
static const char* const kArtWords[PORT_SS_THINGS] = {
    "fan",    "scissors|scissor", "trumpet",       "lamp|bulb|lightbulb",   "bowling|bowlingball", "sponge",
    "bat",    "zippo|lighter",    "shaved|kakigori", "battery|denchi", "watch|pocketwatch|clock",
};

static int letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/* the file's name (no folder, no extension) has one of words as a word of its own ("bat", never "battery") */
static int namedFor(const char* path, const char* words) {
    const char* name = strrchr(path, '/');
    const char* dot;
    char low[96];
    size_t n, i;
    name = name != NULL ? name + 1 : path;
    dot = strchr(name, '.');
    n = dot != NULL ? (size_t)(dot - name) : strlen(name);
    if (n == 0 || n >= sizeof(low)) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        low[i] = (char)(name[i] >= 'A' && name[i] <= 'Z' ? name[i] - 'A' + 'a' : name[i]);
    }
    low[n] = 0;
    while (*words != 0) {
        const char* bar = strchr(words, '|');
        const size_t len = bar != NULL ? (size_t)(bar - words) : strlen(words);
        const char* p;
        for (p = low; len > 0 && *p != 0; p++) {
            if (strncmp(p, words, len) == 0 && (p == low || !letter(p[-1])) && !letter(p[len])) {
                return 1;
            }
        }
        words = bar != NULL ? bar + 1 : words + len;
    }
    return 0;
}

/* the linked game's sticker file for Thing i: one under /Graphics/ named for it, an item's or a sticker's (Sticker
   Star's items are its stickers) before any other; the shortest name first. -1 none */
static int stickerFile(int i) {
    const int n = portSsFileCount();
    int k, best = -1, bestRank = 0;
    size_t bestLen = 0;
    for (k = 0; k < n; k++) {
        char path[512]; /* (copied under the link's lock: an unlink frees the link's own) */
        char low[256];
        size_t c, len;
        int rank;
        (void)portSsFilePathCopy(k, path, sizeof(path));
        len = strlen(path);
        if (len < 7 || len >= sizeof(low)) {
            continue;
        }
        for (c = 0; c <= len; c++) {
            low[c] = (char)(path[c] >= 'A' && path[c] <= 'Z' ? path[c] - 'A' + 'a' : path[c]);
        }
        if (strncmp(low, "/graphics/", 10) != 0 || strcmp(low + len - 6, ".bcrez") != 0 ||
            strstr(low, "/robj/") != NULL || !namedFor(path, kArtWords[i])) {
            continue; /* (never its stage model: robj) */
        }
        rank = strstr(low, "/item/") != NULL || strstr(low, "seal") != NULL || strstr(low, "sticker") != NULL ? 2 : 1;
        if (rank > bestRank || (rank == bestRank && len < bestLen)) {
            best = k;
            bestRank = rank;
            bestLen = len;
        }
    }
    return best;
}

/* straight RGBA (top row first) as a GX RGBA8 texture (4x4 tiles: AR then GB) */
static void iconTiled(const unsigned char* rgba, unsigned char* out) {
    int x, y;
    for (y = 0; y < THING_ICON; y++) {
        for (x = 0; x < THING_ICON; x++) {
            const int t = (y & 3) * 4 + (x & 3);
            unsigned char* tile = out + ((size_t)(y >> 2) * (THING_ICON / 4) + (x >> 2)) * 64;
            const unsigned char* p = rgba + ((size_t)y * THING_ICON + x) * 4;
            tile[t * 2] = p[3];
            tile[t * 2 + 1] = p[0];
            tile[32 + t * 2] = p[1];
            tile[32 + t * 2 + 1] = p[2];
        }
    }
}

/* each Thing's own sticker in the linked game's named textures (portSsNamedTextureDecode): the picture its sticker
   shows in the album and the battle menu there */
static const char* const kStickerTex[PORT_SS_THINGS] = {
    "slr_fan", "slr_scissors", "slr_trumpet_s", "slr_lamp",    "slr_bowling",      "slr_sponge",
    "slr_bat", "slr_zippo",    "slr_shaved_ice", "slr_battery_1", "slr_pocket_watch",
};

/* Thing i's sticker made into sIcon[i]: 1, 0 it can't be */
static int iconMake(int i) {
    const int f = stickerFile(i);
    unsigned char* px;
    unsigned char* cut;
    unsigned char sticker[THING_ICON * THING_ICON * 4];
    int w = 0, h = 0, x, y, x0, y0, x1 = -1, y1 = -1, ok = 0, own;
    size_t solid = 0;
    char path[512]; /* (copied under the link's lock: an unlink frees the link's own) */
    px = portSsNamedTextureDecode(kStickerTex[i], &w, &h);
    own = px != NULL;
    if (px != NULL) {
        snprintf(path, sizeof(path), "its sticker %s", kStickerTex[i]);
    } else if (f < 0 || !portSsFilePathCopy(f, path, sizeof(path))) {
        printf("[ssthings] %s: no sticker file of it in the linked game: its look-alike's icon\n", kThings[i].english);
        return 0;
    }
    if (px == NULL) {
        char names[16][48];
        char list[800];
        size_t used = 0;
        const int nt = portSsTextureNames(path, &names[0][0], 16, 48);
        int k;
        list[0] = '\0';
        for (k = 0; k < nt && k < 16 && used + 60 < sizeof(list); k++) {
            used += (size_t)snprintf(list + used, sizeof(list) - used, "%s%s", k > 0 ? ", " : "", names[k]);
        }
        printf("[ssthings] %s: %s's textures: %s\n", kThings[i].english, path, list);
        px = portSsTextureDecode(path, NULL, &w, &h);
    }
    if (px == NULL || w < 16 || h < 16 || w > 1024 || h > 1024) {
        printf("[ssthings] %s: its sticker %s can't be read: its look-alike's icon\n", kThings[i].english,
               path);
        free(px);
        return 0;
    }
    x0 = w;
    y0 = h;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            if (px[((size_t)y * w + x) * 4 + 3] >= 128) {
                solid++;
                x0 = x < x0 ? x : x0;
                y0 = y < y0 ? y : y0;
                x1 = x > x1 ? x : x1;
                y1 = y > y1 ? y : y1;
            }
        }
    }
    /* (a cut-out shape, as the launcher's stickers: not a solid square, a speck or a strip. Its own sticker is one
       whatever its shape: the Bat's, a thin diagonal, fills a twelfth of its box) */
    if (x1 >= x0 && x1 - x0 + 1 >= 12 && y1 - y0 + 1 >= 12 &&
        (float)solid / (float)((x1 - x0 + 1) * (y1 - y0 + 1)) >= (own ? 0.03f : 0.2f) &&
        (cut = (unsigned char*)malloc((size_t)(x1 - x0 + 1) * (y1 - y0 + 1) * 4)) != NULL) {
        const int cw = x1 - x0 + 1, ch = y1 - y0 + 1;
        for (y = 0; y < ch; y++) {
            memcpy(cut + (size_t)y * cw * 4, px + ((size_t)(y0 + y) * w + x0) * 4, (size_t)cw * 4);
        }
        if (portStickerFromPictureFill(cut, cw, ch, THING_ICON, 0.82f, sticker)) {
            iconTiled(sticker, sIcon[i]);
            ok = 1;
        }
        free(cut);
    }
    printf("[ssthings] %s: its icon %s %s\n", kThings[i].english, ok ? "made from" : "not made from (no picture in)",
           path);
    free(px);
    return ok;
}

unsigned portSsThingIconBin(unsigned iconId) {
    const int i = (int)iconId - PORT_ICON_SS_THING_BASE;
    return i >= 0 && i < PORT_SS_THINGS ? (unsigned)itemDataTable[kThings[i].looks].icon_id : iconId;
}

const void* portSsThingIcon(unsigned iconId, int* w, int* h) {
    const int i = (int)iconId - PORT_ICON_SS_THING_BASE;
    const char* link;
    if (i < 0 || i >= PORT_SS_THINGS || !portSsLinked()) {
        return NULL;
    }
    link = portSsSource();
    if (link == NULL) {
        link = "";
    }
    if (strcmp(link, sIconLink) != 0) { /* (another link: made again) */
        snprintf(sIconLink, sizeof(sIconLink), "%s", link);
        memset(sIconState, 0, sizeof(sIconState));
    }
    if (sIconState[i] == 0) {
        sIconState[i] = (signed char)(iconMake(i) ? 1 : -1);
        fflush(stdout);
    }
    if (sIconState[i] != 1) {
        return NULL;
    }
    *w = THING_ICON;
    *h = THING_ICON;
    return sIcon[i];
}

/* --- the Thing on the stage --- */

static struct {
    int on;        /* out now */
    int thing;
    int pose;      /* + 1, 0 none (its model unlinked or not made: the attack goes on without it) */
    int frame;     /* frames out */
    int leaving;   /* frames into its fade, 0 not yet */
    float x0, y0, z0, x1, y1, z1; /* where it moves from and to */
    float x, y, z, dir, scale, turn;
    int cue;       /* its music cue playing */
    unsigned stepped;
} sOut;

/* the override its cue took the place of (a Sticker Star boss's theme), given back as it goes */
static char sCuePrev[64];
static int sCuePrevBattle;

static char sAs[PORT_SS_THINGS][64];   /* its model, as the game loads it ("" not made yet) */
static char sAnim[PORT_SS_THINGS][60]; /* its animation */
static float sFit[PORT_SS_THINGS];     /* its draw scale */
static float sOff[PORT_SS_THINGS][3];  /* its middle moved to its place (the model's units), 0 its origin there */
static int sFailed[PORT_SS_THINGS];

#define FADE_FRAMES 20
#define OUT_MAX 600 /* never out longer (a battle cut short) */

/* Animation a of Thing i's model takes it away by itself: its middle moves off by more than half its size between
 * its first frame and its last, or it's gone (nothing shown) by its end. In its own game such an animation carries the
 * Thing across the screen on its own (the Bowling Ball's rolls it off into the distance); here the attack moves it,
 * so on top of that it went behind the stage's backdrop and was gone before its hit */
static int leaves(int i, const PortSsAnimInfo* a) {
    float b0[6], b1[6], side, dx, dy, dz;
    const float last = a->frames > 1.0f ? a->frames - 1.0f : 0.0f;
    if (last <= 0.0f || portSsModelPoseBoundsAt(kThings[i].model, a->name, 0.0f, b0) <= 0) {
        return 0;
    }
    if (portSsModelPoseBoundsAt(kThings[i].model, a->name, last, b1) <= 0) {
        return 1; /* (hidden by its end) */
    }
    side = fmaxf(b0[3] - b0[0], fmaxf(b0[4] - b0[1], b0[5] - b0[2]));
    dx = (b1[0] + b1[3] - b0[0] - b0[3]) * 0.5f;
    dy = (b1[1] + b1[4] - b0[1] - b0[4]) * 0.5f;
    dz = (b1[2] + b1[5] - b0[2] - b0[5]) * 0.5f;
    return side > 1.0f && sqrtf(dx * dx + dy * dy + dz * dz) > side * 0.5f;
}

/* the first of want's names the model has that keeps the Thing in its place, else its stand (S_1), else its first */
static void pickAnim(int i, const PortSsAnimInfo* a, int n) {
    const char* w = kThings[i].anims;
    int k;
    while (*w != '\0') {
        const char* bar = strchr(w, '|');
        const size_t len = bar != NULL ? (size_t)(bar - w) : strlen(w);
        for (k = 0; k < n; k++) {
            if (strlen(a[k].name) == len && strncmp(a[k].name, w, len) == 0) {
                if (leaves(i, &a[k])) {
                    printf("[ssthings] %s: its animation %s moves it away by itself: not used\n", kThings[i].english,
                           a[k].name);
                    break;
                }
                snprintf(sAnim[i], sizeof(sAnim[i]), "%s", a[k].name);
                return;
            }
        }
        w = bar != NULL ? bar + 1 : w + len;
    }
    for (k = 0; k < n; k++) {
        if (strcmp(a[k].name, "S_1") == 0) {
            snprintf(sAnim[i], sizeof(sAnim[i]), "%s", a[k].name);
            return;
        }
    }
    snprintf(sAnim[i], sizeof(sAnim[i]), "%s", n > 0 ? a[0].name : "");
}

/* its model made and handed to the game, once a run (main thread: the battle's script) */
static int made(int i) {
    PortSsAnimInfo anims[48];
    float bb[6];
    char why[200];
    int n;
    float side;
    if (sAs[i][0] != '\0') {
        return 1;
    }
    if (sFailed[i] || !portSsOn()) {
        return 0;
    }
    if (!portSsModelInstall(kThings[i].model, NULL, sAs[i], sizeof(sAs[i]), why, sizeof(why))) {
        printf("[ssthings] %s: its model %s couldn't be made: %s\n", kThings[i].english, kThings[i].model, why);
        fflush(stdout);
        sAs[i][0] = '\0';
        sFailed[i] = 1;
        return 0;
    }
    n = portSsModelAnims(kThings[i].model, anims, (int)(sizeof(anims) / sizeof(anims[0])));
    {
        char list[600];
        size_t used = 0;
        int k;
        list[0] = '\0';
        for (k = 0; k < n && k < 48 && used + 80 < sizeof(list); k++) {
            used += (size_t)snprintf(list + used, sizeof(list) - used, "%s%s %.0f%s", k > 0 ? ", " : "", anims[k].name,
                                     anims[k].frames, anims[k].loops ? " loops" : "");
        }
        printf("[ssthings] %s: %s's animations: %s\n", kThings[i].english, kThings[i].model, list);
    }
    pickAnim(i, anims, n < 0 ? 0 : n > 48 ? 48 : n);
    side = 0.0f;
    sOff[i][0] = sOff[i][1] = sOff[i][2] = 0.0f;
    /* (its size as it is shown: posed in the animation it plays, over the meshes that shows, as the header says
       for a model whose rest pose isn't how it stands; at rest when that can't be read. The UI vet: the Fan never
       seen on the stage) */
    if (portSsModelPoseBounds(kThings[i].model, sAnim[i][0] != '\0' ? sAnim[i] : NULL, bb) > 0 ||
        portSsModelBounds(kThings[i].model, bb) > 0) {
        side = fmaxf(bb[3] - bb[0], fmaxf(bb[4] - bb[1], bb[5] - bb[2]));
        if (side > 1.0f) {
            /* a model drawn away from its origin (well outside its own box): its middle put where it goes, not its
               origin, so it shows where the attack has it */
            const float slack = side * 0.25f;
            int a;
            for (a = 0; a < 3; a++) {
                if (bb[a] > slack || bb[a + 3] < -slack) {
                    sOff[i][0] = -(bb[0] + bb[3]) * 0.5f * PORT_SS_MODEL_SCALE;
                    sOff[i][1] = -(bb[1] + bb[4]) * 0.5f * PORT_SS_MODEL_SCALE;
                    sOff[i][2] = -(bb[2] + bb[5]) * 0.5f * PORT_SS_MODEL_SCALE;
                    break;
                }
            }
        }
    }
    /* (the bounds are the file's own units; the model is made PORT_SS_MODEL_SCALE times them) */
    sFit[i] = side > 1.0f ? kThings[i].size / (side * PORT_SS_MODEL_SCALE) : 1.0f;
    printf("[ssthings] %s: model a/%s, animation %s (%d in all), drawn at %.3f, its middle moved %.1f %.1f %.1f\n",
           kThings[i].english, sAs[i], sAnim[i][0] != '\0' ? sAnim[i] : "(none)", n, sFit[i], sOff[i][0],
           sOff[i][1], sOff[i][2]);
    fflush(stdout);
    return 1;
}

/* The battle's music channel started again on its track, so an override just set (or given back) is heard now: the
 * override alone waits for the next track asked for, so the Thing's cue was never heard (and a boss's theme it
 * stood in for was lost for the rest of the fight). A fanfare or a field track is left alone. */
static void battleMusicRestart(void) {
    int idx;
    for (idx = 0; idx < 2; idx++) {
        const u32 id = psbgm[idx].listId;
        const char* n;
        if (id == 0 || id == 0xFFFFFFFFu || (int)id >= portBgmCount()) {
            continue;
        }
        n = portBgmName((int)id);
        if (strncmp(n, "BGM_ZAKO_BATTLE", 15) == 0 || strncmp(n, "BGM_KOBOSS_BATTLE", 17) == 0 ||
            strncmp(n, "BGM_CHUBOSS_BATTLE", 18) == 0 || strncmp(n, "BGM_BOSS_", 9) == 0) {
            const int ok = portPsndBgmRestart(idx);
            printf("[ssthings] music: BGM channel %d (%s) %s\n", idx, n, ok ? "plays again" : "kept");
            fflush(stdout);
        }
    }
}

static void release(void) {
    if (sOut.pose > 0) {
        AnimationPose* p = animPoseGetAnimPosePtr(sOut.pose - 1);
        if (p != NULL && (p->flags & ANIM_POSE_FLAG_USED)) {
            animPoseRelease(sOut.pose - 1);
        }
    }
    sOut.pose = 0;
    if (sOut.cue) {
        portSsMusicOverride(sCuePrev[0] != '\0' ? sCuePrev : NULL, sCuePrevBattle);
        sOut.cue = 0;
        if (gp != NULL && gp->inBattle) {
            battleMusicRestart(); /* (the battle's own music again, as it was) */
        }
    }
    sOut.on = 0;
}

static void disp(CameraId camId, void* param) {
    Mtx m, t;
    int xlu;
    (void)camId;
    (void)param;
    if (!sOut.on || sOut.pose == 0) {
        return;
    }
    PSMTXScale(m, sOut.scale * sOut.dir, sOut.scale, sOut.scale);
    {
        const float* off = sOff[sOut.thing];
        if (off[0] != 0.0f || off[1] != 0.0f || off[2] != 0.0f) {
            Mtx o;
            PSMTXTrans(o, off[0], off[1], off[2]);
            PSMTXConcat(m, o, m); /* (its middle at its place: made, then scaled) */
        }
    }
    if (sOut.turn != 0.0f) {
        Mtx r;
        PSMTXRotRad(r, 'z', sOut.turn);
        PSMTXConcat(r, m, m);
    }
    PSMTXTrans(t, sOut.x, sOut.y, sOut.z);
    PSMTXConcat(t, m, m);
    {
        const int a = sOut.leaving > 0 ? 255 * (FADE_FRAMES - sOut.leaving) / FADE_FRAMES : 255;
        const GXColor c = {255, 255, 255, (u8)(a < 0 ? 0 : a)};
        animPoseSetMaterialEvtColor(sOut.pose - 1, c);
        animPoseSetMaterialFlagOn(sOut.pose - 1, ANIM_MATERIAL_FLAG_EVT_COLOR);
    }
    for (xlu = 1; xlu <= 3; xlu++) {
        animPoseDrawMtx(sOut.pose - 1, m, xlu, 0.0f, 1.0f);
    }
}

static float ease(float k) {
    return k <= 0.0f ? 0.0f : k >= 1.0f ? 1.0f : k * k * (3.0f - 2.0f * k);
}

/* one frame of it: moved, posed, drawn */
static void step(void) {
    const Thing* t = &kThings[sOut.thing];
    float k;
    sOut.frame++;
    if (sOut.leaving > 0) {
        sOut.leaving++;
    }
    switch (t->move) {
    case MOVE_ROLL:
        k = (float)sOut.frame / (float)(t->hitAt + 25);
        sOut.x = sOut.x0 + (sOut.x1 - sOut.x0) * (k > 1.0f ? 1.0f : k);
        sOut.y = sOut.y0;
        sOut.turn -= 0.18f * sOut.dir; /* (rolling the way it goes) */
        break;
    case MOVE_SWEEP:
        k = ease((float)sOut.frame / (float)(t->hitAt + 20));
        sOut.x = sOut.x0 + (sOut.x1 - sOut.x0) * k;
        sOut.y = sOut.y0 + 6.0f * sinf((float)sOut.frame * 0.25f);
        break;
    case MOVE_SWING:
        k = ease((float)sOut.frame / (float)t->hitAt);
        sOut.x = sOut.x0 + (sOut.x1 - sOut.x0) * k;
        sOut.y = sOut.y0 + (sOut.y1 - sOut.y0) * k;
        sOut.turn = sOut.frame < t->hitAt ? 0.6f * sOut.dir * k : 0.6f * sOut.dir - 2.2f * sOut.dir *
                    ease((float)(sOut.frame - t->hitAt) / 8.0f); /* (drawn back, then the swing) */
        break;
    default:
        /* in from a little above, then a slow hover */
        k = ease((float)sOut.frame / 20.0f);
        sOut.x = sOut.x0;
        sOut.y = sOut.y0 + 30.0f * (1.0f - k) + 4.0f * sinf((float)sOut.frame * 0.08f);
        break;
    }
    sOut.z = sOut.z0;
    if (sOut.pose > 0) {
        if (sOut.stepped != gp->retraceCount) {
            animPoseMain(sOut.pose - 1);
            sOut.stepped = gp->retraceCount;
        }
        Vec at = {sOut.x, sOut.y, sOut.z};
        dispEntry(CAMERA_3D, dispCalcZ(&at), 1, disp, NULL);
    }
}

/* in: the Thing, the user's place (x, y, z), the foe picked's (x, y, z; any for an attack on all); out: where it
 * comes in (x, y, z: the smoke's) */
USER_FUNC(evt_ssthing_start) {
    EvtWord* args = event->args;
    const int i = evtGetValue(event, args[0]);
    const float sx = (float)evtGetValue(event, args[1]), sy = (float)evtGetValue(event, args[2]),
                sz = (float)evtGetValue(event, args[3]);
    const float tx = (float)evtGetValue(event, args[4]), ty = (float)evtGetValue(event, args[5]),
                tz = (float)evtGetValue(event, args[6]);
    const Thing* t;
    (void)isFirstCall;
    if (sOut.on) {
        release();
    }
    if (!ok(i)) {
        return EVT_RETURN_DONE;
    }
    t = &kThings[i];
    memset(&sOut, 0, sizeof(sOut));
    sOut.thing = i;
    sOut.on = 1;
    sOut.dir = tx >= sx || t->move != MOVE_SWING ? 1.0f : -1.0f;
    switch (t->move) {
    case MOVE_FRONT:
        sOut.x0 = sx + 55.0f;
        sOut.y0 = sy + 45.0f;
        sOut.z0 = sz + 10.0f;
        break;
    case MOVE_OVER:
        sOut.x0 = 90.0f;
        sOut.y0 = 50.0f; /* (its base: at 95 the Thing's top was off the top of the battle camera's frame) */
        sOut.z0 = 10.0f;
        break;
    case MOVE_SWEEP:
        sOut.x0 = sx + 50.0f;
        sOut.x1 = 260.0f;
        sOut.y0 = sy + 35.0f;
        sOut.z0 = sz + 15.0f;
        break;
    case MOVE_ROLL:
        sOut.x0 = sx + 40.0f;
        sOut.x1 = 320.0f;
        sOut.y0 = sy + t->size * 0.5f;
        sOut.z0 = sz + 15.0f;
        break;
    case MOVE_SWING:
        sOut.x0 = sx + 40.0f * sOut.dir;
        sOut.y0 = sy + 40.0f;
        sOut.x1 = tx - 45.0f * sOut.dir;
        sOut.y1 = ty + 25.0f;
        sOut.z0 = tz + 15.0f;
        break;
    default: /* MOVE_SELF */
        sOut.x0 = sx;
        sOut.y0 = sy + 75.0f;
        sOut.z0 = sz + 10.0f;
        break;
    }
    sOut.x = sOut.x0;
    sOut.y = sOut.y0;
    sOut.z = sOut.z0;
    if (made(i) && portCosmeticPoolRoom()) {
        const int id = animPoseEntry(sAs[i], 1); /* (a battle pose: let go with the battle's if it's cut short) */
        if (id >= 0) {
            sOut.pose = id + 1;
            sOut.scale = sFit[i];
            if (sAnim[i][0] != '\0') {
                animPoseSetAnim(id, sAnim[i], TRUE);
            }
        }
    }
    if (t->cue != NULL && portSsOn() && portSsTrackFind(t->cue) >= 0) {
        const char* prev = portSsMusicOverrideTrack(&sCuePrevBattle);
        snprintf(sCuePrev, sizeof(sCuePrev), "%s", prev != NULL ? prev : "");
        portSsMusicOverride(t->cue, 1);
        sOut.cue = 1;
        battleMusicRestart();
    }
    printf("[ssthings] %s out on the stage (%s%s)\n", t->english, sOut.pose > 0 ? "its model" : "no model",
           sOut.cue ? ", its cue" : "");
    fflush(stdout);
    evtSetValue(event, args[7], (EvtWord)(int)sOut.x0);
    evtSetValue(event, args[8], (EvtWord)(int)sOut.y0);
    evtSetValue(event, args[9], (EvtWord)(int)sOut.z0);
    return EVT_RETURN_DONE;
}

/* out on the stage until it's gone (an inline event of the attack's): stepped and drawn each frame */
USER_FUNC(evt_ssthing_show) {
    (void)event;
    (void)isFirstCall;
    if (!sOut.on) {
        return EVT_RETURN_DONE;
    }
    if (gp == NULL || !gp->inBattle || sOut.frame > OUT_MAX || sOut.leaving > FADE_FRAMES) {
        release();
        return EVT_RETURN_DONE;
    }
    step();
    return EVT_RETURN_BLOCK;
}

/* until its attack lands */
USER_FUNC(evt_ssthing_wait_hit) {
    (void)event;
    (void)isFirstCall;
    return !sOut.on || sOut.frame >= kThings[sOut.thing].hitAt ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

/* it fades out; done when it's gone */
USER_FUNC(evt_ssthing_leave) {
    (void)event;
    if (isFirstCall && sOut.on && sOut.leaving == 0) {
        sOut.leaving = 1;
    }
    return sOut.on ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

/* in: the weapon; out: its Thing (-1 not one) and how it lands (MOVE_*) */
USER_FUNC(evt_ssthing_of) {
    EvtWord* args = event->args;
    const BattleWeapon* w = (const BattleWeapon*)evtGetValue(event, args[0]);
    const int i = w != NULL ? portSsThingIndex(w->itemId) : -1;
    (void)isFirstCall;
    evtSetValue(event, args[1], i);
    evtSetValue(event, args[2], i >= 0 ? kThings[i].move : -1);
    return EVT_RETURN_DONE;
}

/* in: the Thing and where it lands: its landing sound played there (evt_snd_sfxon_3d takes its name as written,
   never from a variable, so the sound is started here) */
USER_FUNC(evt_ssthing_sfx) {
    EvtWord* args = event->args;
    const int i = evtGetValue(event, args[0]);
    Vec pos;
    (void)isFirstCall;
    pos.x = evtGetFloat(event, args[1]);
    pos.y = evtGetFloat(event, args[2]);
    pos.z = evtGetFloat(event, args[3]);
    psndSFXOn_3D(ok(i) ? kThings[i].sfx : "SFX_ITEM_POW_APPEAR1", &pos);
    return EVT_RETURN_DONE;
}

/* Every Thing's attack (its weapon's attackEvtScript). LW(12) the weapon, LW(13) the Thing, LW(14) how it lands */
EVT_BEGIN(ssthing_attack)
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(evt_ssthing_of, LW(12), LW(13), LW(14))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    /* held up and used up, as any item */
    CALL_CHILD(ItemEvent_Support_Sub_UseDeclere)
    /* the foe picked (the Bat's): its place; else the user's own */
    CALL_CHILD(ItemEvent_GetTarget)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    SET_VALUE(LW(3), LW(0))
    SET_VALUE(LW(4), LW(1))
    SET_VALUE(LW(5), LW(2))
    IF_INT_NOT_EQUAL(LW(10), -1)
        CALL(btlevtcmd_GetPos, LW(10), LW(3), LW(4), LW(5))
    END_IF
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    WAIT_FRAMES(10)
    /* out it comes, in a puff of smoke */
    CALL(evt_ssthing_start, LW(13), LW(0), LW(1), LW(2), LW(3), LW(4), LW(5), LW(6), LW(7), LW(8))
    CALL(evt_eff, STRING(""), STRING("kemuri_test"), 2, LW(6), LW(7), LW(8), FLOAT(1.5f), 0, 0, 0, 0, 0, 0, 0)
    CALL(evt_snd_sfxon_3d, STRING("SFX_ITEM_POW_APPEAR1"), LW(6), LW(7), LW(8), 0)
    BEGIN_INLINE_EVENT
        CALL(evt_ssthing_show)
    END_INLINE_EVENT
    CALL(evt_ssthing_wait_hit)
    /* it lands */
    CALL(evt_ssthing_sfx, LW(13), LW(6), LW(7), LW(8))
    IF_INT_EQUAL(LW(14), MOVE_ROLL) /* (the stage shakes as it rolls) */
        CALL(evt_btl_camera_shake_h, 0, 6, 0, 10, 13)
    END_IF
    IF_INT_EQUAL(LW(14), MOVE_SWING)
        CALL(evt_btl_camera_shake_h, 0, 8, 0, 8, 13)
    END_IF
    CALL(evt_audience_reflesh_natural_all, 100)
    IF_INT_EQUAL(LW(14), MOVE_SELF) /* (the Sponge: each of Mario's side healed, then its Defense up) */
        CALL_CHILD(ItemEvent_GetTarget)
        LABEL(20)
        IF_INT_EQUAL(LW(10), -1)
            GOTO(29)
        END_IF
        /* (the heal reads the item's HP and FP from LW(9); it uses LW(12..14) itself) */
        SET_VALUE(LW(9), PORT_SS_THING_MIN + PORT_SS_THING_SPONGE)
        CALL_CHILD(ItemEvent_Recovery_Core_Effect)
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(10), LW(11), LW(12), 256, LW(5))
        CALL(btlevtcmd_GetSelectNextEnemy, LW(10), LW(11))
        GOTO(20)
        LABEL(29)
    ELSE
        CALL_CHILD(ItemEvent_Support_Sub_Effect)
    END_IF
    WAIT_FRAMES(40)
    CALL(evt_ssthing_leave)
    CALL(evt_audience_ap_recovery)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    WAIT_FRAMES(40)
    CALL_CHILD(_return_home_event)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()
