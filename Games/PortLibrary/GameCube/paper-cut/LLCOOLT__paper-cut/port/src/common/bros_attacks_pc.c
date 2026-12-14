/* Bros. Attacks (port/include/port/bros_attacks.h, docs/BROTHERS.md "Bros. Attacks"): Mario & Luigi style
 * team attacks for the two brothers, from a "Bros." entry in either one's command ring.
 *
 * Seven attacks, each with one job in TTYD's battle system and its own kind of command (the design,
 * in short): Leapfrog Stomp (a cheap chain that speeds up), Catapult Hammer (fliers and the
 * ceiling; a charge, then a landing), Pinwheel Line (pierces Defense along the line), Ember Fan (fire on every
 * ground enemy; a mash), Fault Line (flips shells; slams in turn, then both at once), Piggyback Smash (spiked foes,
 * from above; a hoist, then a charge) and Spotlight Encore (Star Power: Stylish beats for the audience).
 *
 * The moves are scripts (bros_attack_event and its children below) made of the game's own pieces: Mario's stomps
 * and Spin Jump spins (any unit of Mario's kind plays his poses: Luigi's model has every one of them, and the
 * Play-as picks get them through the parity layer), his Stylish poses and appeal, hammer swings and the Quake
 * Hammer's slam, the Fire Flower's fire and its sparks, the game's "Nice".."Excellent" ratings, the stage light,
 * its sounds and camera shakes. The motion is the series' kind: a squash on every landing and a stretch on every
 * take-off (baSquash, on the unit's scale), the next brother taking off as the last one lands, a stagger on a
 * miss, and the camera punching in on the finisher (ba_punch).
 *
 * Each attack is a run of beats, one brother's each (or both: a mash, a "together" press): the script arms the
 * beat (baArm*, the frames to its moment), plays the move toward it and waits for it to be judged
 * (baWaitJudged); a good beat adds power and keeps the combo going, a miss lands that hit without its bonus and
 * ends the combo.
 *
 * A ticker (baTick, a sibling event of the attack) judges the armed beats each frame and draws each brother's
 * cue over his head: one player presses A on Mario's beats and B on Luigi's (a charge: hold it, or the stick
 * left for Mario and right for Luigi; a mash: A and B); two players each their own A (or stick) on their own
 * controller (portBrothersTwoPlayers). Accessibility's "Action commands: attacks" (wider windows, automatic),
 * the Simplifier and an Auto Command badge count as for duo moves (duo_pc.c). Every judged beat is a dojo verdict
 * of the "Team attacks" kind (portDojoTeamJudged).
 *
 * The hits are BattleWeapons copied from the game's own (the Jump, the Hammer, Multibounce, the Quake Hammer, the
 * Fire Flower: their targets, counters, elements and specials) with the attack's job added and this file's power
 * (baDamage): what the script set for the hit (baPower), from the boots or hammer and the beats. */
#include "port/bros_attacks.h"
#include "port/achievements.h"
#include "port/coop_extras.h" /* players 3 and 4's own fighters: no Bros. list */
#include "team_beats.h"
#include "port/font_ext.h" /* portTextLead */
#include <math.h>
#include "port/labs.h"
#include "port/brothers.h"
#include "port/players.h"

#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_audience.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_detect.h"
#include "battle/battle_disp.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_item_data.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "eff/eff_damage_star.h"
#include "eff/eff_hibashira.h"
#include "eff/eff_nice.h"
#include "evt/evt_audience.h"
#include "evt/evt_batstage.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "port/ac_cue.h"
#include "port/assist.h"
#include "port/battle_speed.h"
#include "port/dojo.h"
#include "port/duo.h"
#include "port/gameplus.h"
#include "port/platform.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/ui_kit.h"
#include "port/versus.h"
#include "port/toggles.h"
#include "port/text_scale.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/tr.h"
#endif
#include "system.h"
#include "version.h"
#include "wide_x.h"
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

/* the game's moves the hits are copied from */
extern BattleWeapon marioDefaultWeapon_Jump;
extern BattleWeapon marioDefaultWeapon_Hammer;

/* --- The moves --- */

enum { BA_LEAPFROG, BA_CATAPULT, BA_PINWHEEL, BA_EMBER, BA_FAULT, BA_PIGGYBACK, BA_ENCORE, BA_COUNT };
/* the hits (baPower's kind) */
enum {
    HIT_LEAP,      /* a Leapfrog stomp */
    HIT_CATAPULT,  /* the flung brother's drop */
    HIT_PINWHEEL,  /* a Pinwheel spin */
    HIT_EMBER,     /* the fire on every ground enemy */
    HIT_FAULT,     /* the quake */
    HIT_PIGGYBACK, /* the rider's hammer */
    HIT_ENCORE,    /* the Encore's closing stomp */
    HIT_PINWHEEL2, /* a Pinwheel's second spin on the same enemy */
    HIT_PIGJUMP,   /* Piggyback: the rider's hammer at the top of his brother's first jump */
    HIT_PIGTOP,    /* Piggyback: at the top of the second, higher jump (the finisher) */
};
/* what a brother's part needs: nothing, his boots (a stomp) or his hammer */
enum { NEED_NONE, NEED_JUMP, NEED_HAMMER };

#define BEATS_LEAP 5     /* stomps at most (6 ran 7.9 s, r62_ta2c) */
#define BEATS_PINWHEEL 6 /* spins at most (the line's enemies; 8 at 30 frames ran 6.6 s, r62_ta2c) */
#define BEATS_FAULT 4    /* slams before the quake (6 ran 6.5 s, r62_ta2c) */
#define FAULT_LEAP 34    /* Fault Line: the together leap's frames (its press as they land) */
#define PIG_RIDER 150   /* Piggyback: the rider's spot before the hoist, the carrier's, and where he runs in to */
#define PIG_HOIST 118
#define PIG_UNDER 44
#define PIG_JUMP 26     /* the carrier's spring with his brother up there; the second, higher one */
#define PIG_JUMP2 31     /* (34 touched the top of the frame, r62_ta2g2) */
#define FAULT_STRIDE 64  /* Fault Line: how far forward of home the brothers step in */
#define BEATS_ENCORE 4   /* poses at most (6 ran 6 s, r62_ta2b) */

typedef struct Move {
    const char* key;  /* its message tags: pc_bros_name_<key>, pc_bros_desc_<key> */
    const char* name; /* the English (translated at drawing, portTrGame) */
    const char* desc;
    int fp;
    int stars;   /* the Crystal Stars it needs ("Through the story") */
    int need[2]; /* the one who picks it, the other: NEED_* */
} Move;

static const Move kMoves[BA_COUNT] = {
    {"leapfrog", "Leapfrog Stomp", "The brothers stomp in turn, faster\nand faster. Cheap; keep the chain going!", 2,
     0, {NEED_JUMP, NEED_JUMP}},
    {"catapult", "Catapult Hammer", "One hammer flings the other high.\nGrounds fliers; reaches the ceiling.", 4, 1,
     {NEED_JUMP, NEED_HAMMER}},
    {"pinwheel", "Pinwheel Line", "Spin from enemy to enemy down the\nline. Pierces Defense.", 5, 2,
     {NEED_JUMP, NEED_JUMP}},
    {"ember", "Ember Fan", "Mash to fan the Fire Flower's\nflames onto every enemy. Burns!", 5, 3,
     {NEED_NONE, NEED_NONE}},
    {"fault", "Fault Line", "Slam in turn, then together: a\nquake that flips shells.", 6, 4,
     {NEED_HAMMER, NEED_HAMMER}},
    {"piggyback", "Piggyback Smash", "Ride your brother's shoulders and\nhammer from above. Safe from spikes.", 4,
     5, {NEED_HAMMER, NEED_NONE}},
    {"encore", "Spotlight Encore", "Strike Stylish poses in turn. Each\none wins the crowd's Star Power.", 3, 6,
     {NEED_NONE, NEED_NONE}},
};

/* The timed press's window (frames either side of the mark), as duo moves'. These are the quicker pace's, with
 * Accessibility's "Faster action commands" (ac_fast_timing) on; off (the default) each beat keeps a pace made for
 * people (fair*, below): a streamer found the Bros. and team attacks too fast for inputs on 0.6.0, the cue showing
 * 12-14 frames before the mark and the window shut 5 after it, so a press made in answer to the cue (a person's
 * reaction is 12-15 frames at best) came in late, and one a little early was locked out as early */
#define WINDOW 5
#define PERFECT 1
#define FAIR_WINDOW 6   /* the fair pace: frames before the mark a timed press is good, and the least after it */
#define FAIR_STYLISH 4  /* a Stylish beat's */
#define FAIR_REACH 22   /* and a timed beat is good up to this many frames after it was armed (its cue showed):
                         * a beat armed 12 frames before its mark stays good 10 after it */
#define FAIR_REACH_STYLISH 18
#define FAIR_LEAD_MIN 18 /* the combos' quickest beat (baLead, baLeadFault): 18 frames from cue to mark, not 14 */
#define MASH_FAST 80     /* Ember Fan's mash: the quicker pace's frames; the fair pace's (one player's A and B, about */
#define MASH_FAIR 100    /* 9 presses a second, makes "good" with time to spare) */
#define EARLY 12  /* a press this many frames before the window is a miss; earlier ones aren't counted */
#define ARM_GRACE 5 /* nor ones this soon after the beat is armed (the last beat's press) */
#define SHOW 30   /* frames before the mark the button shows */
#define STYLISH_WINDOW 3
#define HOLD_LATE 10 /* a charge let go up to this many frames after the mark (the lights full) is good */
#define MASH_GOOD 12 /* a mash's presses over its frames for good and just right (both players' together) */
#define MASH_PERFECT 20

static int* sSetting PORT_HOST_DATA;

static int setting(void) {
    if (sSetting == NULL) {
        sSetting = portSettingsDeclare("bros_attacks", 1, 0, 2); /* 0 off, 1 through the story, 2 all at once */
    }
    return portLabOn("bros_attacks") ? *sSetting : 0; /* (a Lab: port/include/port/labs.h) */
}

int portBrosAttacksCount(void) {
    return BA_COUNT;
}

const char* portBrosAttacksKey(int i) {
    return i >= 0 && i < BA_COUNT ? kMoves[i].key : NULL;
}

/* the Crystal Stars: the Star Powers past Sweet Treat (the Magical Map's) */
static int crystalStars(void) {
    const u16 got = (u16)(pouchGetPtr()->starPowersObtained & 0xFE);
    int n = 0, b;
    for (b = 1; b < 8; b++) {
        n += (got >> b) & 1;
    }
    return n;
}

int portBrosAttacksUnlocked(int i) {
    if (i < 0 || i >= BA_COUNT || setting() == 0) {
        return 0;
    }
    /* all at once, or the story's Crystal Stars */
    return setting() == 2 || crystalStars() >= kMoves[i].stars;
}

/* this battle's brothers (unit ids), 1 when Bros. Attacks are on in it */
static int brothers(int* mario, int* luigi) {
    if (setting() == 0 || portVersusOn()) {
        *mario = *luigi = -1;
        return 0; /* (versus: each side is one hero. Online they're on (0.7.0): each brother's beats are judged on
                     his own player's screen and sent, onlineSlots; they were off online in 0.6.0) */
    }
    return portBrothersBattleIds(mario, luigi);
}

/* a shared online battle (statesync_battle_pc.c): whose screen judges each slot's beats (slot 0 Mario, 1 Luigi or a
 * duo move's partner). remote: another game's (its player's presses are read and judged there, its result taken
 * here, judge); shared: this game's, read from this game's player's controller (pad: ssBattleApplyPad's place) and
 * sent (baTick). 0, all of them 0: no shared battle (the game's own controllers, as ever) */
static int onlineSlots(int mario, int luigi, int remote[2], int shared[2], int pad[2]) {
    BattleWork* wp = _battleWorkPointer;
    int s, on = 0;
    for (s = 0; s < 2; s++) {
        BattleUnit* u = wp != NULL ? BattleGetUnitPtr(wp, s ? luigi : mario) : NULL;
        const int mine = u != NULL ? portStateSyncBattleDuoMine(u) : -1;
        remote[s] = mine == -2;
        shared[s] = mine >= 0;
        pad[s] = mine >= 0 ? mine : 0;
        on |= mine != -1;
    }
    return on;
}

/* one player plays both brothers here (A Mario's beats, B Luigi's): offline, no second controller for Luigi; online,
 * this game's player has both (a dropped player's taken over), else each player presses their own A on their own
 * screen */
static int onePlayer(void) {
    int m, l, remote[2], shared[2], pad[2];
    if (brothers(&m, &l) && onlineSlots(m, l, remote, shared, pad)) {
        return shared[0] && shared[1];
    }
    return !portBrothersTwoPlayers();
}

int portBrosAttacksOn(void) {
    int m, l;
    return brothers(&m, &l);
}

/* --- Who can join in --- */

static int lectureOn(const BattleWork* wp) {
    return (wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_JUMP | BATTLE_FLAG_LECTURE_HAMMER |
                         BATTLE_FLAG_LECTURE_SPECIAL | BATTLE_FLAG_LECTURE_MENU | BATTLE_FLAG_LECTURE_STEP2)) != 0;
}

static int canAct(BattleUnit* u) {
    return u != NULL && u->currentHp > 0 && !BtlUnit_CheckStatus(u, STATUS_INSTANT_KILL) && BtlUnit_CanActStatus(u) &&
           !(u->attributeFlags & UNIT_ATTR_VEILED);
}

/* a brother can play his part (duo_pc.c's heroCan) */
static int partCan(BattleWork* wp, BattleUnit* u, int need) {
    const PouchData* pouch = pouchGetPtr();
    const NpcBattleInfo* info = wp->fbatInfo != NULL ? wp->fbatInfo->setup : NULL;
    if (need == NEED_HAMMER) {
        return pouch->hammerLevel >= 1 && !u->badgesEquipped.Jumpman && wp->commandDisabled[1] <= 0 &&
               (info == NULL || !(info->battleFlags & NPC_BATTLE_NO_HAMMER));
    }
    if (need == NEED_JUMP) {
        return pouch->jumpLevel >= 1 && !u->badgesEquipped.Hammerman && wp->commandDisabled[0] <= 0 &&
               (info == NULL || !(info->battleFlags & NPC_BATTLE_NO_JUMP));
    }
    return 1;
}

/* the actor's other brother, or NULL (the actor is neither) */
static BattleUnit* otherOf(BattleWork* wp, BattleUnit* actor) {
    int m, l;
    if (actor == NULL || !brothers(&m, &l)) {
        return NULL;
    }
    if (actor->unitId == m) {
        return BattleGetUnitPtr(wp, l);
    }
    if (actor->unitId == l) {
        return BattleGetUnitPtr(wp, m);
    }
    return NULL;
}

/* both brothers can still spend this turn's move on one */
static int bothFree(BattleUnit* actor, BattleUnit* other) {
    return actor->moveState == 0 && canAct(actor) && canAct(other) && other->movesRemaining > 0 &&
           other->moveState != 10;
}

static int anyUnlocked(void) {
    int i;
    for (i = 0; i < BA_COUNT; i++) {
        if (portBrosAttacksUnlocked(i)) {
            return 1;
        }
    }
    return 0;
}

static int scriptsSound(void); /* (the guard, after the scripts) */

int portBrosAttacksAct(BattleWork* wp, BattleUnit* unit, int* enabled, int* reason) {
    BattleUnit* other;
    *enabled = 0;
    *reason = 0;
    if (wp == NULL || unit == NULL || lectureOn(wp) || !anyUnlocked() || (other = otherOf(wp, unit)) == NULL ||
        !scriptsSound()) {
        return 0;
    }
    *enabled = bothFree(unit, other);
    *reason = *enabled ? 0 : PORT_BROS_REASON;
    return 1;
}

/* --- The weapons --- */

static s32 baDamage(BattleUnit* attacker, BattleWeapon* weapon, BattleUnit* target, BattleUnitPart* part);
extern EvtWord bros_attack_event[];

static BattleWeapon sHeader[BA_COUNT]; /* the one the list shows (targets, FP, help) */
static BattleWeapon sHit[BA_COUNT];    /* the hits */
static BattleWeapon sHit2[BA_COUNT];   /* Ember Fan's fire that burns (a full meter) */
static int sBuilt[BA_COUNT];
#define TAG_SIZE 48
static char sTags[BA_COUNT][2][TAG_SIZE];

#define REACH_FLAGS                                                                                                    \
    (TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING | TARGET_PROP_NO_FLOATING_2 | TARGET_PROP_FRONTMOST)
#define SPIKE_SAFE (COUNTER_RESIST_TOP_SPIKY | COUNTER_RESIST_PREEMPTIVE_SPIKY | COUNTER_RESIST_FRONT_SPIKY)

static void clearStatuses(BattleWeapon* w) {
    memset(&w->sleepChance, 0, (size_t)((u8*)&w->pad_AE - (u8*)&w->sleepChance));
}

/* a hit's weapon from the game's: its own power (baDamage), no script, no item, no cost */
static void hitFrom(BattleWeapon* w, const BattleWeapon* src) {
    *w = *src;
    w->hpDamageFn = baDamage;
    w->attackEvtScript = NULL;
    w->baseFpCost = 0;
    w->itemId = 0;
}

static const BattleWeapon* badgeWeapon(int item, const BattleWeapon* fallback) {
    const BattleWeapon* w = itemDataTable[item].battle_params;
    return w != NULL ? w : fallback;
}

static void build(int i) {
    const BattleWeapon* src;
    if (i < 0 || i >= BA_COUNT || sBuilt[i]) {
        return;
    }
    sBuilt[i] = 1;
    snprintf(sTags[i][0], TAG_SIZE, "pc_bros_name_%s", kMoves[i].key);
    snprintf(sTags[i][1], TAG_SIZE, "pc_bros_desc_%s", kMoves[i].key);
    switch (i) {
        case BA_CATAPULT:
            /* (the drop comes from high above: floating and ceiling foes too; a winged one is knocked down) */
            src = &marioDefaultWeapon_Jump;
            hitFrom(&sHit[i], src);
            sHit[i].targetPropertyFlags &= ~(u32)REACH_FLAGS;
            sHit[i].special |= SPECIAL_GROUNDS_WINGED;
            break;
        case BA_PINWHEEL:
            src = badgeWeapon(ITEM_MULTIBOUNCE, &marioDefaultWeapon_Jump); /* (every enemy a stomp can reach) */
            hitFrom(&sHit[i], src);
            sHit[i].special |= SPECIAL_PIERCES_DEFENSE;
            break;
        case BA_EMBER:
            src = &ItemWeaponData_Fire_Flower;
            hitFrom(&sHit[i], src);
            clearStatuses(&sHit[i]);
            sHit2[i] = sHit[i];
            sHit2[i].burnChance = 100; /* (a full meter: it burns) */
            sHit2[i].burnTime = 2;
            break;
        case BA_FAULT:
            src = badgeWeapon(ITEM_QUAKE_HAMMER, &marioDefaultWeapon_Hammer); /* (ground and ceiling; flips shells) */
            hitFrom(&sHit[i], src);
            sHit[i].special |= SPECIAL_FLIPS_SHELLED;
            break;
        case BA_PIGGYBACK:
            /* (the hammer from above: top- and front-spiked foes without the spikes, floating ones in reach) */
            src = &marioDefaultWeapon_Hammer;
            hitFrom(&sHit[i], src);
            sHit[i].targetPropertyFlags &= ~(u32)(TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_FLOATING_2);
            sHit[i].counterResistFlags |= SPIKE_SAFE;
            break;
        case BA_ENCORE:
            src = &marioDefaultWeapon_Jump;
            hitFrom(&sHit[i], src);
            break;
        default: /* BA_LEAPFROG */
            src = &marioDefaultWeapon_Jump;
            hitFrom(&sHit[i], src);
            break;
    }
    if (i != BA_EMBER) {
        sHit2[i] = sHit[i];
    }
    sHeader[i] = *src;
    sHeader[i].name = sTags[i][0];
    sHeader[i].description = sTags[i][1];
    sHeader[i].acHelpMsg = "pc_bros_ac";
    sHeader[i].itemId = 0;
    sHeader[i].icon = src->icon != 0 ? src->icon : marioDefaultWeapon_Jump.icon;
    sHeader[i].baseFpCost = (s8)kMoves[i].fp;
    sHeader[i].baseSpCost = 0;
    sHeader[i].hpDamageFn = baDamage;
    sHeader[i].attackEvtScript = bros_attack_event;
    sHeader[i].targetPropertyFlags = sHit[i].targetPropertyFlags; /* (the list's targets: the hit's reach) */
    sHeader[i].counterResistFlags = sHit[i].counterResistFlags;   /* (what it is safe from: Piggyback's spikes) */
    if (i == BA_ENCORE) {
        sHeader[i].stylishCommandMultiplier = 2; /* (each Stylish beat: the crowd's Star Power, baStylish) */
    }
    sHeader[i].special &= ~SPECIAL_USABLE_IF_CONFUSED;
    clearStatuses(&sHeader[i]);
}

/* which move's weapon w is (-1 none) */
static int moveOf(const BattleWeapon* w) {
    int i;
    for (i = 0; i < BA_COUNT; i++) {
        if (w == &sHeader[i] || w == &sHit[i] || w == &sHit2[i]) {
            return i;
        }
    }
    return -1;
}

static int wouldCounter(BattleUnit* attacker, BattleUnit* target, int partNo, BattleWeapon* weapon);

/* Pinwheel Line's line has a foe the actor's spin lands on: one its hit reaches that wouldn't counter it. The script
 * hops over every foe that would (spikes, fire, ice, a shock), so a line of nothing else ran no spin at all, after
 * the FP was paid: "it takes my FP, but the attack doesn't happen" (0.6.0, a #support report). Sampled as the
 * script samples (btlevtcmd_SamplingEnemy), on a list of its own: the menu's targets stay as they are. */
static int lineHasFoe(BattleWork* wp, BattleUnit* actor) {
    static BattleWorkWeaponTargets t; /* (2.7 KB: off the stack) */
    s8 belong;
    int i;
    if (wp == NULL || actor == NULL) {
        return 0;
    }
    build(BA_PINWHEEL);
    belong = (s8)BtlUnit_GetEnemyBelong(actor);
    memset(&t, 0, sizeof(t));
    BattleSamplingEnemy(&t, &sHeader[BA_PINWHEEL], actor->unitId, belong, sHeader[BA_PINWHEEL].targetClassFlags,
                        sHeader[BA_PINWHEEL].targetPropertyFlags, (s8)-wp->alliances[belong].attackDirection);
    for (i = 0; i < t.numTargets; i++) {
        const BattleWorkTarget* e = &t.targets[t.targetIndices[i]];
        if (!wouldCounter(actor, BattleGetUnitPtr(wp, e->unitIdx), e->partIdx, &sHit[BA_PINWHEEL])) {
            return 1;
        }
    }
    return 0;
}

/* --- The "Bros." list (battle_seq_command.c) --- */

#define WEAPON_SLOTS ((int)(sizeof(((BattleCommand*)0)->weapon) / sizeof(((BattleCommand*)0)->weapon[0])))

void portBrosAttacksAddWeapons(BattleCommand* cmd, int type, int* num) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (cmd == NULL || num == NULL || wp == NULL || type != PORT_BROS_ACT_TYPE ||
        otherOf(wp, BattleGetUnitPtr(wp, wp->activeUnitId)) == NULL ||
        portCoopExtraUnit(BattleGetUnitPtr(wp, wp->activeUnitId)) != 0) {
        return; /* (player 3's or 4's own fighter: the Bros. are Mario's and Luigi's) */
    }
    for (i = 0; i < BA_COUNT && *num < WEAPON_SLOTS; i++) {
        BattleCommandWeapon* e;
        if (!portBrosAttacksUnlocked(i)) {
            continue;
        }
        build(i);
        e = &cmd->weapon[*num];
        e->weapon = &sHeader[i];
        e->enabled = 0;
        e->disableReason = 0;
        e->index = -1;
        e->itemId = 0;
        e->icon = sHeader[i].icon;
        e->name = msgSearch(sHeader[i].name);
        (*num)++;
    }
}

void portBrosAttacksCheckWeapons(BattleCommand* cmd, int type, int count) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor;
    BattleUnit* other;
    int i, m;
    if (cmd == NULL || wp == NULL || type != PORT_BROS_ACT_TYPE) {
        return;
    }
    actor = BattleGetUnitPtr(wp, wp->activeUnitId);
    other = otherOf(wp, actor);
    for (i = 0; i < count && i < WEAPON_SLOTS; i++) {
        if (cmd->weapon[i].weapon == NULL || (m = moveOf(cmd->weapon[i].weapon)) < 0) {
            continue;
        }
        if (other == NULL || !bothFree(actor, other) || !partCan(wp, actor, kMoves[m].need[0]) ||
            !partCan(wp, other, kMoves[m].need[1])) {
            cmd->weapon[i].enabled = 0;
            cmd->weapon[i].disableReason = PORT_BROS_REASON;
        } else if (m == BA_PINWHEEL && !lineHasFoe(wp, actor)) {
            /* (every foe in reach would counter the spin: greyed out as the game's Jump with nothing to land on,
             * its own message, btl_msg_cmderror_no_jump_target) */
            cmd->weapon[i].enabled = 0;
            cmd->weapon[i].disableReason = 4;
        }
    }
}

/* --- The messages --- */

static const char* tr(const char* english) {
#ifdef TTYD_BACKEND_AURORA
    return portTrGame(english);
#else
    return english; /* the headless build has no translations */
#endif
}

/* An action command's help (the box above the stage): each A and B standing alone as the button's picture,
 * which the controller's button prompts redraw (duo_pc.c's withIcons; Shift-JIS skipped on the JP release) */
static const char* withIcons(const char* text) {
    static char out[512];
    const unsigned char* s = (const unsigned char*)text;
    size_t n = 0;
    int prev = ' ';
    while (*s != 0 && n + 32 < sizeof(out)) {
        const int next = s[1];
        if (portTextLead(*s)) { /* (a Shift-JIS letter, or one of Paper Cut's own: its 'A' or 'B' second byte) */
            out[n++] = (char)*s++;
            if (*s != 0) {
                out[n++] = (char)*s++;
            }
            prev = 0x80;
            continue;
        }
        if ((*s == 'A' || *s == 'B') && !(prev < 0x80 && (isalnum(prev) || prev == '<')) &&
            !(next < 0x80 && isalnum(next))) {
            n += (size_t)snprintf(out + n, sizeof(out) - n, "<icon %s 0.6 1 2 6>", *s == 'A' ? "PAD_A" : "PAD_B");
        } else {
            out[n++] = (char)*s;
        }
        prev = *s++;
    }
    out[n] = 0;
    return out;
}

#define TAG_HEAD ((int)sizeof("pc_bros_name_") - 1)

/* each move's command help (BattleWeapon.acHelpMsg is pc_bros_ac; the running move says which) */
enum { HELP_TIMED, HELP_HOLD, HELP_MASH, HELP_TOGETHER, HELP_STYLISH };
static const int kHelp[BA_COUNT] = {HELP_TIMED, HELP_HOLD, HELP_TIMED, HELP_MASH, HELP_TOGETHER, HELP_HOLD,
                                    HELP_STYLISH};
static const char* const kHelpText[5][2] = {
    {"Press {A} on Mario's turns and {B} on Luigi's!", "Each player presses {A} as their brother's turn comes!"},
    {"{A} is Mario's, {B} Luigi's: press as he lands, or hold and let go as the meter fills!",
     "Your own {A}: press as your brother lands, or hold and let go as the meter fills!"},
    {"Mash {A} and {B} to fan the flames!", "Both players mash {A} to fan the flames!"},
    {"{A} on Mario's slams, {B} on Luigi's, then both at once!",
     "Press {A} on your brother's slams, then both together!"},
    {"Press {A} as Mario's pose peaks and {B} as Luigi's!", "Press {A} as your brother's pose peaks!"},
};
static int sHelpMove; /* the move whose help shows (the list's cursor; the running move) */

const char* portBrosAttacksMsg(const char* tag) {
    int i;
    if (tag == NULL || strncmp(tag, "pc_bros_", 8) != 0) {
        return NULL;
    }
    if (strcmp(tag, "pc_bros_act") == 0) {
        return tr("Bros.");
    }
    if (strcmp(tag, "pc_bros_busy") == 0) {
        return tr("A Bros. Attack needs both brothers\nstill to have their move.");
    }
    if (strcmp(tag, "pc_bros_ac") == 0) {
        const int h = sHelpMove >= 0 && sHelpMove < BA_COUNT ? kHelp[sHelpMove] : HELP_TIMED;
        return withIcons(tr(kHelpText[h][onePlayer() ? 0 : 1]));
    }
    if ((int)strlen(tag) <= TAG_HEAD) {
        return NULL;
    }
    for (i = 0; i < BA_COUNT; i++) {
        if (strcmp(tag + TAG_HEAD, kMoves[i].key) != 0) {
            continue;
        }
        if (strncmp(tag + 8, "name_", 5) == 0) {
            return tr(kMoves[i].name);
        }
        if (strncmp(tag + 8, "desc_", 5) == 0) {
            return tr(kMoves[i].desc);
        }
    }
    return NULL;
}

/* --- The running move --- */

enum { BEAT_TIMED, BEAT_STYLISH, BEAT_HOLD, BEAT_MASH };
/* (baSquash's shapes, SQ_*: team_beats.h) */

typedef struct Beat {
    int armed;
    int kind;      /* BEAT_* */
    int mark;      /* the frame its hit lands (a charge: the meter full; a mash: its end) */
    int start;     /* the frame it was armed */
    int window, perfect;
    int late;      /* frames after the mark a timed or Stylish press is still good (window: before it); a charge's window */
    int judged;
    int result;    /* 0 missed, 1 good, 2 just right */
    int pressedAt; /* -1 none */
    int heldFrom;  /* a charge: the frame the hold began (-1 not held) */
    int presses;   /* a mash: presses so far */
    int shownTill; /* the frame its cue goes away after it was judged */
    int automatic;
    int pad;       /* two players: the controller it's read from */
    int k;         /* a duo move's beat's number in the move (a shared online battle's result key) */
    int sent;      /* ... its result sent to the others */
    int k2;        /* a mash: the second slot's presses' key (k is the first's: each game sends its own player's) */
    int final;     /* online, this game's own beat: player 1's game's verdict on it in (settled) */
} Beat;

typedef struct {
    int slot;     /* a slot's sign: re-placed in the live picture each frame at nx across */
    f32 nx;
    int born;     /* the frame it came up */
    f32 dodge;    /* stepped aside this far for a brother passing (signsTick) */
    f32 dodgeY;   /* (and up or down: the way that clears him inside the picture) */
    int out;      /* bowing out: frames into its shrink, 0 not */
    f32 outScale; /* its size as the shrink began */
} SignState;
/* the next word, waiting for the one up to finish coming in and bow out (signsTick): one word at a time, never one
 * pushed under another onto the brothers and their cues (Encore's, Fault's, Piggyback's and Pinwheel's second words,
 * r67_ta2bros3; the duo moves' second half's word on Mario and the partner, r67_ta2b7) */
typedef struct {
    int on, type, slot, waited;
    f32 scale, nx;
    Vec pos;
} SignPend;

static struct {
    int active;
    int actor, other; /* unit ids */
    int mario, luigi;
    int move;
    int one;      /* one player plays both (A Mario, B Luigi) */
    int frame;    /* frames since the move began */
    Beat beat[2]; /* Mario's (0) and Luigi's (1); a mash is slot 0's, both players' presses */
    int last;     /* the last judged beat's result */
    int goods;    /* good beats so far */
    int rated;    /* ratings shown so far (baRating: the ramp) */
    int perfects; /* just-right beats so far */
    int beats;    /* beats judged so far */
    int first;    /* Catapult's launch, Piggyback's hoist: the first beat's result */
    int launch;   /* Catapult: the last charge's (hold beat's) result */
    int power;    /* the next hit's (baPower) */
    int busy[2];  /* a brother is moving in a sibling event */
    int pump[2];  /* a mash: presses each brother hasn't pumped for yet (Ember Fan: each press, a hop) */
    int doneUnit; /* the other one, dimmed at the act's end (id + 1; 0 none) */
    Vec scale0[2];  /* each brother's scale as the move began (baSquash eases back to it) */
    int squashAt[2]; /* the frame a squash was set (-1 none) */
    f32 squashX[2], squashY[2];
    int script;   /* the move's script (the actor's attackEventId as the move began) */
    int after;    /* a counter's tidy-up event (bros_attack_counter_after; 0 none) */
    int countered; /* the brother a counter hurt (id + 1; 0 none) */
    int flower;   /* Ember Fan: the Fire Flower shown in both brothers' raised hands (baFlower) */
    int ratingSide; /* ba_strike's rating beside the enemy, away from the brothers (baRatingSide; Pinwheel) */
    int ratingDir;  /* baRatingSpot/baPrizeSpot's side for the next baRating: its near edge there, not its middle */
    int rampSlow;   /* baRampSlow: the ratings climb a step every two (Pinwheel's two spins a foe) */
    int frameX, frameZ; /* the last ba_frame_cam's middle and distance (baFrameNote: baRatingSide 3's slot) */
    int camNoted;       /* baCamNote: the slot through the live camera's eye and aim (camEye/camAt), not the frame's */
    Vec camEye, camAt;
    f32 camFov;
    int finale;     /* baFinale: 1 the move's last rating is its own (the others stop at WONDERFUL), 2 this one */
    int keep;       /* baKeep: the foe the camera keeps in the picture (id + 1; 0 none) */
    int slotNext;   /* slotSpot: the next baRating is a slot's, at slotNx across */
    f32 slotNx;
    SignState sign[2]; /* the two rating signs (kSignNames) */
    SignPend pend;
    int duo;                    /* a duo move's choreography (duo_team_pc.c): slot 0 Mario, slot 1 the partner */
    const char* duoKey;         /* its key (the logs) */
    const PortTeamPoses* poses; /* the partner's poses by role (baPose) */
    /* a shared online battle (statesync_battle_pc.c): a slot whose unit is another game's player's has its beats
     * judged on that player's screen, this game taking the result (remote); one of this game's player's is judged
     * here from their controller (pad) and sent (shared) */
    int remote[2], shared[2], sharedPad[2];
    int armSeq; /* the beats armed so far (each one's key) */
    int mashOwn[2]; /* a shared online battle's mash: each slot's presses (this game's counted, another's taken) */
    int mashIn[2];  /* ... that slot's count final (player 1's game's verdict on this game's, another's here) */
    int mashSent[2]; /* ... this game's count sent (the mash over here) */
} sBA;
/* the duo moves' signs (kDuoNames), laid out the same way */
static SignState sDuoSign[2];
static SignPend sDuoPend;

static int slotOf(int unitId) {
    return unitId == sBA.luigi ? 1 : 0;
}

/* the running move's key and a slot's name, for the logs (a duo move: Mario and the partner) */
static const char* moveKey(void) {
    return sBA.duo ? sBA.duoKey : sBA.move >= 0 && sBA.move < BA_COUNT ? kMoves[sBA.move].key : "?";
}

static const char* slotName(int s) {
    return s == 0 ? "Mario" : sBA.duo ? "the partner" : "Luigi";
}

/* a duo move's attacker under the boards (Vivian's shadow glide, Mario carried down with her): hidden there, whatever
 * the stage's floor is (the remake's maps draw no boards over the spot), shown again once he is back up (each frame,
 * baTick; all: shown now, the move's end) */
static int sUnder[2];

static void underFrame(int all) {
    BattleWork* wp = _battleWorkPointer;
    int s;
    for (s = 0; s < 2 && wp != NULL; s++) {
        BattleUnit* u = BattleGetUnitPtr(wp, s ? sBA.luigi : sBA.mario);
        BattleUnitPart* part = u != NULL ? BtlUnit_GetPartsPtr(u, 1) : NULL;
        f32 x, y, z, hx, hy, hz;
        if (part == NULL) {
            sUnder[s] = 0;
            continue;
        }
        BtlUnit_GetPos(u, &x, &y, &z);
        BtlUnit_GetHomePos(u, &hx, &hy, &hz);
        if (!all && sBA.duo && y < hy - 4.0f) {
            part->color.a = 0;
            sUnder[s] = 1;
        } else if (sUnder[s]) {
            part->color.a = 0xFF;
            sUnder[s] = 0;
        }
    }
}

static void restoreScales(void) {
    BattleWork* wp = _battleWorkPointer;
    int s;
    underFrame(1);
    for (s = 0; s < 2 && wp != NULL; s++) {
        BattleUnit* u = BattleGetUnitPtr(wp, s ? sBA.luigi : sBA.mario);
        if (u != NULL && sBA.squashAt[s] >= 0) {
            u->scale = sBA.scale0[s];
        }
        sBA.squashAt[s] = -1;
    }
}

#define COUNTER_TAIL 180 /* frames the camera keep runs on after a counter (portBrosAttacksCameraKeep) */
static int sCounterTail;

int portBrosAttacksActive(void) {
    BattleWork* wp = _battleWorkPointer;
    if (!sBA.active) {
        return 0;
    }
    if (gp == NULL || !gp->inBattle || wp == NULL || wp->activeUnitId != sBA.actor ||
        (wp->flags & BATTLE_FLAG_COMMAND_INPUT)) {
        restoreScales();
        sBA.active = 0; /* the battle went on without the script's end (a counter stopped it) */
        return 0;
    }
    return 1;
}

static int assist(void) {
    return portGameplus("ac_attack_assist"); /* 0 off, 1 wider windows, 2 automatic */
}

/* Accessibility's "Faster action commands": the beats at their quicker pace (WINDOW above); off, the fair one */
static int fastTiming(void) {
    return portGameplus("ac_fast_timing");
}

static int levelOf(int need) {
    int lv = need == NEED_HAMMER ? pouchGetPtr()->hammerLevel : pouchGetPtr()->jumpLevel;
    return lv < 1 ? 1 : lv > 3 ? 3 : lv;
}

/* the power of a kind of hit with result r (0 missed, 1 good, 2 just right) */
static int powerOf(int kind, int r, BattleUnit* attacker) {
    const int good = r >= 1;
    int p;
    switch (kind) {
        case HIT_LEAP:
            /* (cheap: the boots' level, +1 a good stomp; the last stomp (the fifth) landed just right: +2) */
            p = levelOf(NEED_JUMP) + good + (sBA.beats >= BEATS_LEAP && r >= 2 ? 2 : 0);
            break;
        case HIT_CATAPULT: {
            /* (one fling since the 4-5 s bar: twice the boots' level, +1 a good launch, +1 just right, +1 a
             * good drop) */
            const int launch = sBA.active ? sBA.launch : 1; /* (outside a move, a preview: a good launch) */
            p = 2 * levelOf(NEED_JUMP) + (launch >= 1 ? 1 : 0) + (launch >= 2 ? 1 : 0) + good;
            break;
        }
        case HIT_PIGJUMP:
            /* (the ride's jumps, only after a good smash: 1 + good, then the hammer's level + good; a whole run
             * 3H+5 for 4 FP, the smash alone as before) */
            p = 1 + good;
            break;
        case HIT_PIGTOP:
            p = levelOf(NEED_HAMMER) + good;
            break;
        case HIT_PINWHEEL:
            p = levelOf(NEED_JUMP) + good;
            break;
        case HIT_PINWHEEL2:
            /* (5 FP for up to 8 hits through Defense: the follow-up spin is the boots' level alone, so an enemy
             * takes at most 3/5/7, Fault Line's quake at most) */
            p = levelOf(NEED_JUMP);
            break;
        case HIT_EMBER:
            p = 2 + r; /* (the meter: 2, 3, 4) */
            break;
        case HIT_FAULT:
            /* (the goods counted up to five: four slams and the together beat's two make six) */
            p = levelOf(NEED_HAMMER) + (sBA.goods > 5 ? 5 : sBA.goods) / 2 + (r >= 2 ? 2 : good);
            break;
        case HIT_PIGGYBACK:
            p = 2 * levelOf(NEED_HAMMER) + (sBA.first >= 1 ? 1 : 0) + good;
            break;
        default: /* HIT_ENCORE */
            p = 1 + (sBA.goods >= BEATS_ENCORE ? 1 : 0);
            break;
    }
    if (attacker != NULL && (kind == HIT_LEAP || kind == HIT_CATAPULT || kind == HIT_PINWHEEL ||
                             kind == HIT_PINWHEEL2 || kind == HIT_ENCORE)) {
        p += attacker->badgesEquipped.Jumpman;
    }
    if (attacker != NULL &&
        (kind == HIT_FAULT || kind == HIT_PIGGYBACK || kind == HIT_PIGJUMP || kind == HIT_PIGTOP)) {
        p += attacker->badgesEquipped.Hammerman;
    }
    return p;
}

/* BattleWeapon.hpDamageFn: the hit's power the script set; outside a move (a preview), its good hit's */
static s32 baDamage(BattleUnit* attacker, BattleWeapon* weapon, BattleUnit* target, BattleUnitPart* part) {
    static const int kFirst[BA_COUNT] = {HIT_LEAP,  HIT_CATAPULT,  HIT_PINWHEEL, HIT_EMBER,
                                         HIT_FAULT, HIT_PIGGYBACK, HIT_ENCORE};
    const int m = moveOf(weapon);
    (void)target;
    (void)part;
    if (sBA.active && m == sBA.move) {
        printf("[bros] hit: power %d\n", sBA.power);
        fflush(stdout);
        return sBA.power;
    }
    return m >= 0 ? powerOf(kFirst[m], 1, attacker) : 0;
}

static BattleUnit* unitOf(EventEntry* event, EvtWord arg) {
    return BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, arg)));
}

/* baBegin(header, out actor, out other, out move): the move is on, the other's move this turn goes with it;
 * move -1: none (the actor isn't a brother this battle) */
USER_FUNC(baBegin) {
    BattleWork* wp = _battleWorkPointer;
    EvtWord* args = event->args;
    BattleWeapon* header = (BattleWeapon*)evtGetValue(event, args[0]);
    BattleUnit* actor = BattleGetUnitPtr(wp, BattleTransID(event, BTL_UNIT_SELF));
    BattleUnit* other = otherOf(wp, actor);
    const int move = moveOf(header);
    int m, l, s;
    (void)isFirstCall;
    memset(&sBA, 0, sizeof(sBA));
    sBA.squashAt[0] = sBA.squashAt[1] = -1;
    if (move < 0 || header != &sHeader[move] || other == NULL || !brothers(&m, &l) || !scriptsSound()) {
        evtSetValue(event, args[3], -1);
        return EVT_RETURN_DONE;
    }
    if (move == BA_PINWHEEL && !lineHasFoe(wp, actor)) {
        /* (the list greys it out then; a pick that came another way, the auto battle's, an online partner's, costs
         * nothing and does nothing, as a move with no target) */
        printf("[bros] pinwheel: no foe it can land on, not run (no FP)\n");
        fflush(stdout);
        evtSetValue(event, args[3], -1);
        return EVT_RETURN_DONE;
    }
    sBA.active = 1;
    sBA.move = move;
    sHelpMove = move;
    sBA.actor = actor->unitId;
    sBA.other = other->unitId;
    sBA.mario = m;
    sBA.luigi = l;
    sBA.one = !portBrothersTwoPlayers();
    sBA.script = actor->attackEventId;
    for (s = 0; s < 2; s++) {
        BattleUnit* u = BattleGetUnitPtr(wp, s ? l : m);
        if (u != NULL) {
            sBA.scale0[s] = u->scale;
        }
    }
    if (onlineSlots(m, l, sBA.remote, sBA.shared, sBA.sharedPad)) {
        /* a shared online battle: each brother's beats on his own player's screen, from their own controller (A or
         * the stick, as two players offline); this game's player both brothers (a dropped player's taken over): A
         * Mario's, B Luigi's, as one player offline. The others' results come over (judge), never a press */
        sBA.one = sBA.shared[0] && sBA.shared[1];
        printf("[bros] online: Mario's beats %s, Luigi's %s\n", sBA.remote[0] ? "another player's" : "this game's",
               sBA.remote[1] ? "another player's" : "this game's");
        fflush(stdout);
    }
    if (BtlUnit_CheckStatusFlag(other, STATUS_FLAG_EXTRA_MOVE)) {
        BtlUnit_OffStatusFlag(other, STATUS_FLAG_EXTRA_MOVE);
    } else if (other->movesRemaining > 0) {
        other->movesRemaining--;
    }
    if (other->movesRemaining <= 0) {
        other->moveState = 10;
        sBA.doneUnit = other->unitId + 1; /* (not dimmed now: it acts too) */
    }
    evtSetValue(event, args[1], actor->unitId);
    evtSetValue(event, args[2], other->unitId);
    evtSetValue(event, args[3], move);
    portAchievementCounterBit("bros_attacks", move); /* (Bros. Moves, Every Bros. Attack: bit = the move) */
    printf("[bros] %s (%s's turn, %s)\n", kMoves[move].key, actor->unitId == l ? "Luigi" : "Mario",
           sBA.one ? "one player" : "two players");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* A duo move's choreography starts (duo_team_pc.c): the engine's state as baBegin sets it for the brothers, slot 0
 * Mario, slot 1 the partner; one: one player (A Mario's beats, B the partner's), else Mario's on controller 1 and the
 * partner's on 2. The other's move this turn is duo_pc.c's to take (portDuoTeamStart). */
int portTeamBeatsBeginDuo(int marioId, int partnerId, int actorId, int one, const char* key,
                          const PortTeamPoses* partnerPoses) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor = wp != NULL ? BattleGetUnitPtr(wp, actorId) : NULL;
    int s;
    memset(&sBA, 0, sizeof(sBA));
    sBA.squashAt[0] = sBA.squashAt[1] = -1;
    if (actor == NULL || BattleGetUnitPtr(wp, marioId) == NULL || BattleGetUnitPtr(wp, partnerId) == NULL ||
        !scriptsSound()) {
        return 0;
    }
    sBA.active = 1;
    sBA.duo = 1;
    sBA.duoKey = key;
    sBA.poses = partnerPoses;
    sBA.move = BA_COUNT; /* (none of the Bros. Attacks: their switches take their defaults) */
    sBA.actor = actorId;
    sBA.other = actorId == marioId ? partnerId : marioId;
    sBA.mario = marioId;
    sBA.luigi = partnerId;
    sBA.one = one;
    sBA.script = actor->attackEventId;
    for (s = 0; s < 2; s++) {
        BattleUnit* u = BattleGetUnitPtr(wp, s ? partnerId : marioId);
        if (u != NULL) {
            const int mine = portStateSyncBattleDuoMine(u);
            sBA.scale0[s] = u->scale;
            sBA.remote[s] = mine == -2;
            sBA.shared[s] = mine >= 0;
            sBA.sharedPad[s] = mine >= 0 ? mine : 0;
        }
    }
    if (sBA.remote[0] || sBA.remote[1] || sBA.shared[0] || sBA.shared[1]) {
        printf("[duo] online: Mario's beats %s, the partner's %s\n", sBA.remote[0] ? "another player's" : "this game's",
               sBA.remote[1] ? "another player's" : "this game's");
        fflush(stdout);
    }
    return 1;
}

/* baPose(unit, role): that unit's pose for a role (TP_*, team_beats.h): Mario's kind his own (M_*), a duo move's
 * partner the move's table's, else the stage pose its kind has (standing, the appeal, a hurt) */
USER_FUNC(baPose) {
    static const char* const kMario[TP_ROLE_COUNT] = {"M_I_Y", "M_J_1B", "M_J_1D", "M_N_7", "M_D_2",
                                                      "M_U_3", "M_V_1",  "M_V_2",  "M_S_1"};
    BattleUnit* u = unitOf(event, event->args[0]);
    int role = (int)evtGetValue(event, event->args[1]);
    BattleUnitPart* part;
    const char* name = NULL;
    (void)isFirstCall;
    if (u == NULL || (part = BtlUnit_GetPartsPtr(u, 1)) == NULL) {
        return EVT_RETURN_DONE;
    }
    role = role < 0 ? 0 : role >= TP_ROLE_COUNT ? TP_ROLE_COUNT - 1 : role;
    if (u->currentKind == UNIT_MARIO) {
        name = kMario[role];
    } else if (sBA.duo && sBA.poses != NULL && u->unitId == sBA.luigi) {
        name = sBA.poses->pose[role];
    }
    if (name != NULL) {
        BtlUnit_SetAnim(part, name);
    } else {
        const int type = role == TP_VICTORY || role == TP_FIST ? BTL_POSE_APPEAL
                         : role == TP_HURT                     ? BTL_POSE_DAMAGE
                                                               : BTL_POSE_STAY;
        BtlUnit_GetPoseNameFromType(part, type);
        BtlUnit_SetAnimType(part, type);
    }
    return EVT_RETURN_DONE;
}

/* Bros. Attacks ended this run (the harness's wait_bros: a clip cut at the attack's end) */
static int sEnded PORT_HOST_DATA;

int portBrosAttacksEnded(void) {
    return sEnded;
}

/* "Stylish!"'s exit (baTick, a frame a call): the game's flattens each letter wide then stretches it tall and thin
 * (eff_nice.c's states 7-8), which read as vertical pink stripes, a glitch (Catapult r62_ta2d2). Once a letter
 * starts it, every letter is taken over (a state the effect leaves alone, 10) and the word shrinks whole, about its
 * middle, to nothing over 8 frames, then is done (9: the effect deletes itself once every letter is). (Each letter
 * shrinking about its own middle spread the word into spaced letters and then dots, r64_ta2bros.) all: every letter
 * out now (the move's end). */
static EffectEntry* sOutEff; /* the word shrinking away, its size and middle as it began, frames so far */
static f32 sOutScale, sOutMid;
static int sOutT;

static void stylishExit(int all) {
    EffectEntry* eff = effNameToPtr("ba_stylish");
    NiceEffectWork* w;
    int i, out = 0;
    f32 k;
    if (eff == NULL) {
        sOutEff = NULL;
        return;
    }
    w = (NiceEffectWork*)eff->userdata;
    for (i = 1; i < eff->count; i++) {
        if (w[i].state >= 7 && w[i].state != 9) {
            out = 1;
        }
    }
    if (all) {
        for (i = 1; i < eff->count; i++) {
            w[i].state = 9;
            w[i].scaleX = w[i].scaleY = w[i].scaleZ = 0.0f;
        }
        sOutEff = NULL;
        return;
    }
    if (!out) {
        if (sOutEff == eff) {
            sOutEff = NULL; /* (popped in again: a new Stylish on the same word) */
        }
        return;
    }
    if (sOutEff != eff) {
        sOutEff = eff;
        sOutScale = w->overallScale;
        sOutMid = w->position.x + 6.0f * (f32)eff->count * sOutScale; /* (letter i spans 12 i +-10) */
        sOutT = 0;
        for (i = 1; i < eff->count; i++) {
            w[i].state = 10;
            w[i].timer = 0;
            w[i].position.x = (f32)(i * 12);
            w[i].scaleX = w[i].scaleY = w[i].scaleZ = 1.0f;
        }
    }
    sOutT++;
    k = 1.0f - (f32)sOutT / 8.0f;
    if (k <= 0.0f) {
        for (i = 1; i < eff->count; i++) {
            w[i].state = 9;
            w[i].scaleX = w[i].scaleY = w[i].scaleZ = 0.0f;
        }
        sOutEff = NULL;
        return;
    }
    w->overallScale = sOutScale * k;
    w->position.x = sOutMid - 6.0f * (f32)eff->count * sOutScale * k;
}

USER_FUNC(baEnd) {
    (void)event;
    (void)isFirstCall;
    stylishExit(1); /* (none left mid-exit once baTick stops) */
    if (sBA.active) {
        printf("[bros] %s ends: %d of %d beats good\n", moveKey(), sBA.goods, sBA.beats);
        fflush(stdout);
        restoreScales();
        if (sBA.duo) {
            portDuoTeamFinish();
        } else {
            sEnded++;
        }
    }
    sBA.active = 0;
    return EVT_RETURN_DONE;
}

/* baPaid(unit, before, out): the move's FP, logged once paid (the rows: FP only once the move is sure to run).
 * before -1: out takes the unit's FP now; else the FP paid since before is logged */
USER_FUNC(baPaid) {
    BattleUnit* u = unitOf(event, event->args[0]);
    const int before = (int)evtGetValue(event, event->args[1]);
    const int fp = u != NULL ? (int)BtlUnit_GetFp(u) : 0;
    (void)isFirstCall;
    if (before < 0) {
        evtSetValue(event, event->args[2], fp);
        return EVT_RETURN_DONE;
    }
    printf("[bros] %s: paid %d FP\n", moveKey(), before - fp);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* baHitNote(target, result): a hit's outcome on that foe (PreCheckDamage's result: 1 a hit, its damage) */
USER_FUNC(baHitNote) {
    BattleUnit* t = unitOf(event, event->args[0]);
    const int r = (int)evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    if (t != NULL && r == 1) {
        printf("[bros] %s hit kind %d: %d damage\n", moveKey(), (int)t->currentKind, (int)t->hpDamageTaken);
    } else {
        printf("[bros] %s missed kind %d (%d)\n", moveKey(), t != NULL ? (int)t->currentKind : -1, r);
    }
    fflush(stdout);
    return EVT_RETURN_DONE;
}

void portBrosAttacksActEnd(BattleWork* wp, BattleUnit* actor, int phaseGoesOn) {
    BattleUnit* other;
    if (sBA.doneUnit <= 0 || wp == NULL || actor == NULL || sBA.active || actor->unitId != sBA.actor) {
        return;
    }
    other = BattleGetUnitPtr(wp, sBA.doneUnit - 1);
    sBA.doneUnit = 0;
    if (other != NULL && other->moveState == 10 && !BtlUnit_GetBelong(other) &&
        other->attackPhase == BATTLE_PHASE_PLAYER && phaseGoesOn && !(wp->flags & BATTLE_FLAG_RESET_TURN)) {
        other->moveColorLv = 0x60;
    }
}

/* a beat of that kind armed on slot s, its moment frames from now */
static void arm(int s, int kind, int frames) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u = BattleGetUnitPtr(wp, s ? sBA.luigi : sBA.mario);
    Beat* b = &sBA.beat[s];
    memset(b, 0, sizeof(*b));
    b->armed = 1;
    b->kind = kind;
    b->start = sBA.frame;
    b->mark = sBA.frame + frames;
    b->pressedAt = -1;
    b->heldFrom = -1;
    b->window = kind == BEAT_STYLISH ? STYLISH_WINDOW : kind == BEAT_HOLD ? HOLD_LATE : WINDOW;
    b->perfect = kind == BEAT_HOLD ? 3 : PERFECT;
    if (assist() == 1) {
        b->window *= 2;
        b->perfect *= 2;
    }
    if (u != NULL && u->badgesEquipped.Simplifier) {
        b->window += 2 * u->badgesEquipped.Simplifier;
    }
    b->window += 2 * portDojoTeamAssist(); /* (Accessibility's "By command type": Team attacks) */
    b->late = b->window;
    if (!fastTiming() && (kind == BEAT_TIMED || kind == BEAT_STYLISH)) {
        /* the fair pace (WINDOW above): a little wider before the mark, and good after it until a press made in
         * answer to the cue has come in; each assist and Simplifier still widens it the same */
        const int stylish = kind == BEAT_STYLISH;
        const int more = b->window - (stylish ? STYLISH_WINDOW : WINDOW);
        const int reach = (stylish ? FAIR_REACH_STYLISH : FAIR_REACH) - frames;
        b->window = (stylish ? FAIR_STYLISH : FAIR_WINDOW) + more;
        b->late = b->window > reach + more ? b->window : reach + more;
    }
    b->automatic = assist() == 2 || (u != NULL && u->badgesEquipped.AutoCommand);
    b->pad = sBA.one ? 0 : s; /* (two players: Mario's on controller 1, Luigi's on 2) */
    b->k = sBA.armSeq++;
    if (sBA.shared[s]) {
        b->pad = sBA.sharedPad[s]; /* (a shared online battle: this game's player's controller) */
    }
}

/* baArm(unit, frames): that brother's timed beat, its hit landing that many frames from now */
USER_FUNC(baArm) {
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    if (sBA.active && u != NULL) {
        arm(slotOf(u->unitId), BEAT_TIMED, (int)evtGetValue(event, event->args[1]));
    }
    return EVT_RETURN_DONE;
}

/* baArmStylish(unit, frames): a Stylish beat: a press as his pose peaks, a narrower window */
USER_FUNC(baArmStylish) {
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    if (sBA.active && u != NULL) {
        arm(slotOf(u->unitId), BEAT_STYLISH, (int)evtGetValue(event, event->args[1]));
    }
    return EVT_RETURN_DONE;
}

/* baArmHold(unit, frames): a charge: hold (his button or the stick) and let go once the meter is full, frames
 * from now */
USER_FUNC(baArmHold) {
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    if (sBA.active && u != NULL) {
        arm(slotOf(u->unitId), BEAT_HOLD, (int)evtGetValue(event, event->args[1]));
    }
    return EVT_RETURN_DONE;
}

/* baArmMash(frames): both brothers mash into one meter for that many frames (one player: A and B; two: each A) */
USER_FUNC(baArmMash) {
    (void)isFirstCall;
    if (sBA.active) {
        const int frames = (int)evtGetValue(event, event->args[0]);
        /* (the fair pace: a fifth longer, Ember Fan's 80 frames 100) */
        arm(0, BEAT_MASH, fastTiming() ? frames : frames * MASH_FAIR / MASH_FAST);
        sBA.beat[1].armed = 0;
        sBA.beat[0].k2 = sBA.armSeq++; /* (online: the second slot's presses' own key) */
        sBA.mashOwn[0] = sBA.mashOwn[1] = 0;
        sBA.mashIn[0] = sBA.mashIn[1] = 0;
        sBA.mashSent[0] = sBA.mashSent[1] = 0;
    }
    return EVT_RETURN_DONE;
}

/* baArmTogether(frames): both brothers' timed beats on the same mark */
USER_FUNC(baArmTogether) {
    const int frames = (int)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (sBA.active) {
        arm(0, BEAT_TIMED, frames);
        arm(1, BEAT_TIMED, frames);
    }
    return EVT_RETURN_DONE;
}

/* baWaitMark(unit, frames): until that many frames from that brother's mark (- before it) */
USER_FUNC(baWaitMark) {
    BattleUnit* u = unitOf(event, event->args[0]);
    const int off = (int)evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    if (!sBA.active || u == NULL || sBA.frame >= sBA.beat[slotOf(u->unitId)].mark + off) {
        return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

/* a judged beat counted: the combo's tally */
static void tally(int s, int result) {
    sBA.last = result;
    sBA.beats++;
    sBA.goods += result >= 1;
    sBA.perfects += result >= 2;
    if (sBA.beats == 1) {
        sBA.first = result;
    }
    if (sBA.beat[s].kind == BEAT_HOLD) {
        sBA.launch = result;
    }
    printf("[bros] beat %d: %s %s %d\n", sBA.beats, slotName(s),
           sBA.beat[s].kind == BEAT_HOLD      ? "hold"
           : sBA.beat[s].kind == BEAT_MASH    ? "mash"
           : sBA.beat[s].kind == BEAT_STYLISH ? "stylish"
                                              : "timed",
           result);
    fflush(stdout);
}

/* a shared online battle: this game's player's beat, judged here, sent to the others once (baTick, settled) */
static void sendOwn(int s) {
    Beat* b = &sBA.beat[s];
    if (sBA.shared[s] && b->armed && b->judged && !b->sent && b->kind != BEAT_MASH) {
        /* (A mash's presses go as it ends, judgeMashOnline) */
        b->sent = 1;
        portStateSyncBattleDuoPut(b->k, b->result, b->pressedAt, b->presses);
    }
}

/* a beat's result is the one every screen plays: always, but online this game's own beat on a guest's game waits for
 * player 1's game's verdict on it (the result taken there, or a miss when it came too late there,
 * portStateSyncBattleDuoVerdict) and plays that, so no screen lands another hit than player 1's. (iosmem2a: player
 * 1's game scored Luigi's stomp a miss while the guest's landed it good: 1 damage there, 2 here) */
static int settled(int s) {
    Beat* b = &sBA.beat[s];
    int result = 0, at = -1, count = 0, r;
    if (!sBA.shared[s] || b->final || b->kind == BEAT_MASH) {
        return 1;
    }
    if (!b->judged) {
        return 0;
    }
    sendOwn(s);
    r = portStateSyncBattleDuoVerdict(BattleGetUnitPtr(_battleWorkPointer, s ? sBA.luigi : sBA.mario), b->k, &result,
                                      &at, &count);
    if (r == 0) {
        return 0;
    }
    b->final = 1;
    if (r > 0 && result != b->result) {
        printf("[bros] beat #%d: player 1's verdict %d (judged %d here)\n", b->k, result, b->result);
        fflush(stdout);
        b->result = result;
    }
    return 1;
}

/* baWaitJudged(unit, out result): until that brother's beat is judged and its moment reached (online, its result
 * the one every screen plays: settled) */
USER_FUNC(baWaitJudged) {
    BattleUnit* u = unitOf(event, event->args[0]);
    Beat* b;
    int s;
    (void)isFirstCall;
    if (!sBA.active || u == NULL) {
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    }
    s = slotOf(u->unitId);
    b = &sBA.beat[s];
    if (b->armed && (!b->judged || (b->kind != BEAT_HOLD && sBA.frame < b->mark) || !settled(s))) {
        return EVT_RETURN_BLOCK;
    }
    b->armed = 0;
    tally(s, b->result);
    evtSetValue(event, event->args[1], b->result);
    return EVT_RETURN_DONE;
}

/* baWaitMash(out result): until the mash is over */
USER_FUNC(baWaitMash) {
    Beat* b = &sBA.beat[0];
    (void)isFirstCall;
    if (!sBA.active) {
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    if (b->armed && !b->judged) {
        return EVT_RETURN_BLOCK;
    }
    b->armed = 0;
    tally(0, b->result);
    evtSetValue(event, event->args[0], b->result);
    return EVT_RETURN_DONE;
}

/* baWaitTogether(out result): until both brothers' beats are judged: the lower of the two */
USER_FUNC(baWaitTogether) {
    int r;
    (void)isFirstCall;
    if (!sBA.active) {
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    if ((sBA.beat[0].armed && !sBA.beat[0].judged) || (sBA.beat[1].armed && !sBA.beat[1].judged) ||
        sBA.frame < sBA.beat[0].mark || (sBA.beat[0].armed && !settled(0)) || (sBA.beat[1].armed && !settled(1))) {
        return EVT_RETURN_BLOCK;
    }
    sBA.beat[0].armed = sBA.beat[1].armed = 0;
    r = sBA.beat[0].result < sBA.beat[1].result ? sBA.beat[0].result : sBA.beat[1].result;
    tally(0, sBA.beat[0].result);
    tally(1, sBA.beat[1].result);
    sBA.last = r;
    evtSetValue(event, event->args[0], r);
    return EVT_RETURN_DONE;
}

/* baPower(kind, unit): the next hit's power */
USER_FUNC(baPower) {
    const int kind = (int)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    sBA.power = powerOf(kind, sBA.last, unitOf(event, event->args[1]));
    return EVT_RETURN_DONE;
}

/* baWeapon(which, out): the move's hit (0) or its second (1); Ember Fan's burns on a full meter */
USER_FUNC(baWeapon) {
    const int which = (int)evtGetValue(event, event->args[0]);
    const int m = sBA.move >= 0 && sBA.move < BA_COUNT ? sBA.move : 0;
    BattleWeapon* w = which ? &sHit2[m] : &sHit[m];
    (void)isFirstCall;
    if (m == BA_EMBER && sBA.last >= 2) {
        w = &sHit2[m];
    }
    evtSetValue(event, event->args[1], (EvtWord)w);
    return EVT_RETURN_DONE;
}

/* baWhose(beat, out unit): the one whose beat that is: the one who picked the move first, then in turn */
USER_FUNC(baWhose) {
    const int n = (int)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], (n & 1) ? sBA.other : sBA.actor);
    return EVT_RETURN_DONE;
}

/* baLead(beat, out frames): a rhythm's frames to its next beat: each sooner than the last (20, 16, then 14:
 * 30..12 ran Leapfrog 7.9 s, and the touch row's sixth press, 12 frames out, missed, r62_ta2c; 26..14 still ran
 * its five stomps 5.5 s, r62_ta2e). Faster action commands off: 24, 21, then 18 (skipzess). */
USER_FUNC(baLead) {
    const int n = (int)evtGetValue(event, event->args[0]);
    /* (the fair pace, Faster action commands off: 24, 21, 18; the moves' jumps take the lead's frames, so they
     * slow with it) */
    const int f = fastTiming() ? 20 - 4 * n : 24 - 3 * n;
    const int least = fastTiming() ? 14 : FAIR_LEAD_MIN;
    (void)isFirstCall;
    evtSetValue(event, event->args[1], f < least ? least : f);
    return EVT_RETURN_DONE;
}

/* baLeadFault(slam, out frames): Fault Line's slams' leads, each armed as the last is judged: 30, 24, 18, 14 (the
 * quicker pace's; the fair one's 32, 27, 22, 18) */
USER_FUNC(baLeadFault) {
    const int n = (int)evtGetValue(event, event->args[0]);
    /* (the fair pace: 32, 27, 22, 18) */
    const int f = fastTiming() ? 30 - 6 * n : 32 - 5 * n;
    const int least = fastTiming() ? 14 : FAIR_LEAD_MIN;
    (void)isFirstCall;
    evtSetValue(event, event->args[1], f < least ? least : f);
    return EVT_RETURN_DONE;
}

static int alive(BattleUnit* u) {
    return u != NULL && u->currentHp > 0 && !BtlUnit_CheckStatus(u, STATUS_INSTANT_KILL);
}

/* baGoOn(count, most, target, out): the combo goes on: the last press good, the target up, beats left */
USER_FUNC(baGoOn) {
    const int n = (int)evtGetValue(event, event->args[0]);
    const int most = (int)evtGetValue(event, event->args[1]);
    BattleUnit* t = unitOf(event, event->args[2]);
    (void)isFirstCall;
    evtSetValue(event, event->args[3], sBA.active && sBA.last >= 1 && n < most && alive(t));
    return EVT_RETURN_DONE;
}

/* baAlive(unit, out) */
/* baDuo(out): a duo move runs (its halves: each one hits, ba_strike) */
USER_FUNC(baDuo) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], sBA.active && sBA.duo);
    return EVT_RETURN_DONE;
}

/* baNextFoe(attacker, target in/out, part out, out found, weapon): the living foe nearest the felled one (the
 * attacker's opposing side, one a target list may hold, never one whose counter that hit would set off: spikes, fire),
 * its main part; found 0: none left */
static int wouldCounter(BattleUnit* attacker, BattleUnit* target, int partNo, BattleWeapon* weapon);

USER_FUNC(baNextFoe) {
    BattleWork* wp = _battleWorkPointer;
    EvtWord* args = event->args;
    BattleUnit* a = unitOf(event, args[0]);
    BattleUnit* was = unitOf(event, args[1]);
    BattleUnit* best = NULL;
    f32 wx = 0.0f, wy, wz, bestD = 1.0e9f;
    int i;
    (void)isFirstCall;
    if (was != NULL) {
        BtlUnit_GetPos(was, &wx, &wy, &wz);
    }
    for (i = 0; wp != NULL && a != NULL && i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        f32 x, y, z, d;
        if (u == NULL || u == was || u->alliance == a->alliance || !alive(u) ||
            (u->attributeFlags & UNIT_ATTR_NOT_SAMPLED_AS_TARGET) || BtlUnit_GetPartsPtr(u, 1) == NULL ||
            wouldCounter(a, u, 1, (BattleWeapon*)evtGetValue(event, args[4]))) {
            continue;
        }
        BtlUnit_GetPos(u, &x, &y, &z);
        d = fabsf(x - wx);
        if (d < bestD) {
            bestD = d;
            best = u;
        }
    }
    evtSetValue(event, args[3], best != NULL);
    if (best != NULL) {
        evtSetValue(event, args[1], best->unitId);
        evtSetValue(event, args[2], 1);
        printf("[duo] the half's foe went down: on to unit %d\n", best->unitId);
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(baAlive) {
    (void)isFirstCall;
    evtSetValue(event, event->args[1], alive(unitOf(event, event->args[0])));
    return EVT_RETURN_DONE;
}

/* baPrize(out): the rating for the last good beat: a step up for each rating shown before it (Nice, Good, Great,
 * Wonderful, Excellent), one more for a just-right press, the first one a step up after a run of three good beats
 * (Encore's stomp after its poses); Pinwheel's a step every two (GOOD then EXCELLENT x3, r62_ta2g). (Counted by the good beats alone, Piggyback's 7 reached EXCELLENT by its first hammer and
 * showed it three times in a row, flat, r62_ta2e: Mario & Luigi climb, Great, Wonderful, Excellent) */
USER_FUNC(baPrize) {
    int lv = 2 + (sBA.last >= 2) + (sBA.rampSlow ? (sBA.rated + 1) / 2 : sBA.rated) +
             (sBA.rated == 0 && sBA.goods >= 3);
    /* (a finale's EXCELLENT is its own, bigger: Leapfrog's GOOD, GREAT, then EXCELLENT x3 flattened its finisher,
     * r62_ta2f) */
    if (sBA.finale == 2 && sBA.goods == sBA.beats) {
        lv = 6;
    } else if (sBA.finale != 0 && lv > 5) {
        lv = 5;
    }
    (void)isFirstCall;
    evtSetValue(event, event->args[0], lv > 6 ? 6 : lv);
    return EVT_RETURN_DONE;
}

/* baGoodAny(out): any beat of the move was good (the area hits' success) */
USER_FUNC(baGoodAny) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], sBA.goods > 0);
    return EVT_RETURN_DONE;
}

/* baFinisher(out): the move's every beat was good so far (the finisher's punch-in and its bonus) */
USER_FUNC(baFinisher) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], sBA.active && sBA.beats > 0 && sBA.goods == sBA.beats);
    return EVT_RETURN_DONE;
}

/* baArmed(unit, out): that brother's beat is armed and not yet judged (a charge still held) */
USER_FUNC(baArmed) {
    BattleUnit* u = unitOf(event, event->args[0]);
    const Beat* b = u != NULL ? &sBA.beat[slotOf(u->unitId)] : NULL;
    (void)isFirstCall;
    evtSetValue(event, event->args[1], sBA.active && b != NULL && b->armed && !b->judged);
    return EVT_RETURN_DONE;
}

/* baBusy(unit, on): that brother moves in an event of his own (a sibling) */
USER_FUNC(baBusy) {
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    if (u != NULL) {
        sBA.busy[slotOf(u->unitId)] = (int)evtGetValue(event, event->args[1]) != 0;
    }
    return EVT_RETURN_DONE;
}

/* baWaitIdle(unit): until that brother (-1 both) isn't moving in another event */
USER_FUNC(baWaitIdle) {
    const int id = (int)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (!sBA.active) {
        return EVT_RETURN_DONE;
    }
    if (id == -1) {
        return sBA.busy[0] || sBA.busy[1] ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
    }
    {
        BattleUnit* u = unitOf(event, event->args[0]);
        return u != NULL && sBA.busy[slotOf(u->unitId)] ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
    }
}

/* baWaitFrame(frame): until that frame of the move */
USER_FUNC(baWaitFrame) {
    (void)isFirstCall;
    return sBA.active && sBA.frame < (int)evtGetValue(event, event->args[0]) ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

/* baSpot(unit, out offset, out depth): where a brother stands for the move, in front of the target */
USER_FUNC(baSpot) {
    BattleUnit* u = unitOf(event, event->args[0]);
    const int first = u != NULL && u->unitId == sBA.actor;
    int off, depth;
    (void)isFirstCall;
    switch (sBA.move) {
        case BA_CATAPULT:
            off = first ? 70 : 100; /* (the flyer just in front of the launcher's hammer) */
            depth = first ? 0 : -4;
            break;
        case BA_PIGGYBACK:
            off = first ? PIG_RIDER : PIG_HOIST; /* (the carrier a run back from the enemy; the rider behind) */
            depth = 0;
            break;
        default:
            off = first ? 50 : 85;
            depth = first ? -5 : 10;
            break;
    }
    evtSetValue(event, event->args[1], off);
    evtSetValue(event, event->args[2], depth);
    return EVT_RETURN_DONE;
}

/* baNotBehindHome(unit, x in/out): Ember Fan's spots are far back from the front enemy (the flame wave's run);
 * where that's behind the brother's own home (a narrow stage, a foe standing close) he steps forward of his home
 * instead of running back toward the stage's edge. Mario's side faces +x. */
USER_FUNC(baNotBehindHome) {
    BattleUnit* u = unitOf(event, event->args[0]);
    int x = (int)evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    if (sBA.active && (sBA.move == BA_EMBER || sBA.move == BA_PIGGYBACK) && u != NULL) {
        f32 hx, hy, hz;
        BtlUnit_GetHomePos(u, &hx, &hy, &hz);
        if (x < (int)hx + 16) {
            x = (int)hx + 16;
            evtSetValue(event, event->args[1], x);
        }
    }
    return EVT_RETURN_DONE;
}

/* baHammerPose(0 raise, 1 hold, 2 swing, 3 slam, out): the poses by the hammer */
USER_FUNC(baHammerPose) {
    static const char* const kPoses[3][4] = {{"M_H_1A", "M_H_1B", "M_H_1C", "M_H_13"},
                                             {"M_H_5A", "M_H_5B", "M_H_5C", "M_H_14"},
                                             {"M_H_9A", "M_H_9B", "M_H_9C", "M_H_15"}};
    const int which = (int)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], (EvtWord)kPoses[levelOf(NEED_HAMMER) - 1][which < 0 ? 0 : which > 3 ? 3 : which]);
    return EVT_RETURN_DONE;
}

/* baStylishPose(beat, out): the Stylish poses in turn (the Jump's own: M_A_4, M_A_5, M_A_6) */
USER_FUNC(baStylishPose) {
    static const char* const kPoses[3] = {"M_A_4", "M_A_5", "M_A_6"};
    const int n = (int)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], (EvtWord)kPoses[(n < 0 ? 0 : n) % 3]);
    return EVT_RETURN_DONE;
}

/* baSquash(unit, shape): the series' squash and stretch: the unit's scale set to the shape and eased back to
 * where it was over 8 frames (baTick); SQ_LAND a landing's squash, SQ_STRETCH a take-off's, SQ_WINDUP a crouch,
 * SQ_CROUCH a deep one (Catapult's flyer balled up for the hammer) */
USER_FUNC(baSquash) {
    static const f32 kShape[4][2] = {{1.25f, 0.75f}, {0.85f, 1.2f}, {1.12f, 0.88f}, {1.22f, 0.72f}};
    BattleUnit* u = unitOf(event, event->args[0]);
    int shape = (int)evtGetValue(event, event->args[1]);
    int s;
    (void)isFirstCall;
    if (!sBA.active || u == NULL || (u->unitId != sBA.mario && u->unitId != sBA.luigi)) {
        return EVT_RETURN_DONE;
    }
    shape = shape < 0 ? 0 : shape > 3 ? 3 : shape;
    s = slotOf(u->unitId);
    sBA.squashAt[s] = sBA.frame;
    sBA.squashX[s] = kShape[shape][0];
    sBA.squashY[s] = kShape[shape][1];
    return EVT_RETURN_DONE;
}

/* a sign about 2h wide at (x, y, z), its x slid in until it's inside the picture (the 4:3 middle of the 2D
 * camera's +-304: these moves' cameras are close, and the game keeps its signs on the stage only) */
static f32 slideIn(f32 x, f32 y, f32 z, f32 h) {
    int i;
    for (i = 0; i < 24; i++) {
        Vec a = {x - h, y, z}, b = {x + h, y, z}, sa, sb;
        btlGetScreenPoint(&a, &sa);
        btlGetScreenPoint(&b, &sb);
        if (sa.x < -280.0f) {
            x += 8.0f;
        } else if (sb.x > 280.0f) {
            x -= 8.0f;
        } else {
            break;
        }
    }
    return x;
}

/* baStylish(unit): a good Stylish beat: the crowd's cheer and Star Power (as the game's Stylish moves: the
 * header's multiplier, BattleAudience_Case_AcrobatGood) and the game's "Stylish!" over the brother */
USER_FUNC(baStylish) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    if (!sBA.active || u == NULL || wp == NULL) {
        return EVT_RETURN_DONE;
    }
    if (!sBA.duo) {
        build(sBA.move);
        wp->impendingBonuses.stylishCommandMultiplier = (u8)sHeader[sBA.move].stylishCommandMultiplier;
    } else {
        wp->impendingBonuses.stylishCommandMultiplier = 1;
    }
    BattleAudience_Case_AcrobatGood();
    {
        f32 x, y, z, half;
        EffectEntry* eff;
        NiceEffectWork* w;
        int i;
        BtlUnit_GetPos(u, &x, &y, &z);
        if (sBA.ratingSide) {
            /* (beside him toward the stage's middle, level with a hop: over his head its letters flew through
             * him for 0.6 s, Encore r62_ta2d) */
            x += x < 0.0f ? 100.0f : -100.0f;
            y += 70.0f;
        } else {
            y += BtlUnit_GetHeight(u);
        }
        /* (one "Stylish!" at a time: Encore's quick poses piled them up unreadably, r62_ta2b. It pops in whole,
         * as Mario & Luigi's do: the game's letters fly in from the right one by one and only spell it out ~70
         * frames later, scattered across the stage for 0.6-0.75 s, through the brothers, and Piggyback's read
         * after they were home, r62_ta2d/ta2e. So each Stylish restarts the one word at its beat, its letters
         * already in place, springing to full size (the game's own spread, its last 16 frames), then the
         * game's hold and squash away: ~1 s in all, not ~2.4 s) */
        eff = effNameToPtr("ba_stylish");
        if (eff == NULL) {
            eff = effNiceEntry(7, x, y, z);
            if (eff != NULL) {
                effSetName(eff, "ba_stylish");
            }
        }
        if (eff != NULL) {
            w = (NiceEffectWork*)eff->userdata;
            w->overallScale = 0.9f; /* (again: a word caught shrinking away pops back whole) */
            /* (the word runs right of its spot, letter i at 12 i: centred on x, slid inside the picture whole;
             * "TYLISH!" cut at the edge, r62_ta2b) */
            half = 6.0f * (f32)eff->count * w->overallScale;
            x = slideIn(x, y, z, half + 12.0f) - half;
            w->position.x = x;
            w->position.y = y;
            w->position.z = z;
            for (i = 1; i < eff->count; i++) {
                w[i].state = 5;
                w[i].timer = 14;
                w[i].position.x = intplGetValue(8, i * 4, i * 12, 14, 30);
                w[i].scaleX = intplGetValue(12, 0.2f, 1.0f, 14, 30);
                w[i].scaleY = intplGetValue(12, 1.5f, 1.0f, 14, 30);
                w[i].scaleZ = 1.0f;
            }
            psndSFXOn("SFX_SYSTEM_ACROBAT1"); /* (the game plays it as the first letter sets off) */
        }
    }
    printf("[bros] stylish: %s\n", slotName(slotOf(u->unitId)));
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* --- Counters: a brother landing on spikes, fire, ice or a shock --- */

/* the hit the attacker would make on that part would be countered (battle_damage.c's own check, on a scratch
 * record: no side effects) */
static int wouldCounter(BattleUnit* attacker, BattleUnit* target, int partNo, BattleWeapon* weapon) {
    CounterWork cw;
    u32 flags = DAMAGE_FLAG_LAST_HIT;
    BattleUnitPart* part;
    if (attacker == NULL || target == NULL || weapon == NULL || (part = BtlUnit_GetPartsPtr(target, partNo)) == NULL) {
        return 0;
    }
    BattleInitCounterPreCheckWork(&cw);
    BattleCheckCounter(&cw, attacker, target, part, weapon, &flags);
    return !cw.noHazard;
}

/* baWouldCounter(unit, target, part, weapon, out): that hit would be countered (Pinwheel hops over such a foe) */
USER_FUNC(baWouldCounter) {
    EvtWord* args = event->args;
    BattleUnit* t = unitOf(event, args[1]);
    const int r = wouldCounter(unitOf(event, args[0]), t, (int)evtGetValue(event, args[2]),
                               (BattleWeapon*)evtGetValue(event, args[3]));
    (void)isFirstCall;
    if (r && t != NULL) {
        printf("[bros] %s: hops over kind %d (its counter)\n", moveKey(), (int)t->currentKind);
        fflush(stdout);
    }
    evtSetValue(event, args[4], r);
    return EVT_RETURN_DONE;
}

extern EvtWord bros_attack_counter_after[];

/* baCounter(unit, target, part, weapon, out): before a hit lands, whether the target counters it (a stomp on a
 * Spiky Goomba, a hammer on a Lava Bubble). The game's counter then hurts that brother and ends his script (the
 * hit event: BattleRunHitEventDirect), which took the move's script, its ticker and its siblings with it when he
 * was the one who picked the move, and left the move going on around his hurt brother when he wasn't: so the move
 * ends here, both ways. Its end is logged now; a tidy-up event of its own (bros_attack_counter_after, the other
 * brother's "attack" so the battle waits for it) walks both home once the hurt one has landed. */
USER_FUNC(baCounter) {
    BattleWork* wp = _battleWorkPointer;
    EvtWord* args = event->args;
    BattleUnit* u = unitOf(event, args[0]);
    BattleUnit* other;
    EventEntry* e;
    (void)isFirstCall;
    if (!sBA.active || wp == NULL || u == NULL ||
        !wouldCounter(u, unitOf(event, args[1]), (int)evtGetValue(event, args[2]),
                      (BattleWeapon*)evtGetValue(event, args[3]))) {
        evtSetValue(event, args[4], 0);
        return EVT_RETURN_DONE;
    }
    other = BattleGetUnitPtr(wp, u->unitId == sBA.mario ? sBA.luigi : sBA.mario);
    printf("[bros] beat %d countered: %s\n", sBA.beats, slotName(slotOf(u->unitId)));
    printf("[bros] %s ends: %d of %d beats good (countered)\n", moveKey(), sBA.goods, sBA.beats);
    fflush(stdout);
    restoreScales();
    if (sBA.duo) {
        portDuoTeamFinish(); /* (the duo move's end: duo_pc.c's wait_duo count, its other one dimmed) */
    } else {
        sEnded++;
    }
    sBA.countered = u->unitId + 1;
    sBA.active = 0;
    sCounterTail = COUNTER_TAIL;
    e = evtEntry(bros_attack_counter_after, 10, 0);
    if (e != NULL) {
        e->unitId = sBA.actor;
        e->lwData[0] = (EvtWord)u->unitId;
        e->lwData[1] = (EvtWord)(other != NULL ? other->unitId : u->unitId);
        sBA.after = e->eventId;
        if (u->unitId == sBA.actor && other != NULL) {
            other->attackEventId = e->eventId; /* (his own move went with this one: the battle waits for it) */
        }
    }
    evtSetValue(event, args[4], 1);
    return EVT_RETURN_DONE;
}

/* baCounterStop: after the countered hit, when the one hurt was the other brother (the move's script still
 * runs): the script ends here, the tidy-up taking its place as the actor's attack */
USER_FUNC(baCounterStop) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor;
    (void)isFirstCall;
    if (sBA.countered == 0 || wp == NULL || (actor = BattleGetUnitPtr(wp, sBA.actor)) == NULL) {
        return EVT_RETURN_DONE;
    }
    if (sBA.after != 0 && actor->attackEventId == sBA.script) {
        actor->attackEventId = sBA.after;
    }
    if (sBA.script != 0 && evtCheckID(sBA.script)) {
        evtDeleteID(sBA.script);
    }
    return evtCheckID(event->eventId) ? EVT_RETURN_BLOCK : EVT_RETURN_FINISH;
}

/* baCounterWait(unit): until the move's script is gone and that (hurt) brother has landed from his hit */
USER_FUNC(baCounterWait) {
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    if (sBA.script != 0 && evtCheckID(sBA.script)) {
        return EVT_RETURN_BLOCK;
    }
    if (u != NULL && u->damageEventId != 0 && evtCheckID(u->damageEventId)) {
        return EVT_RETURN_BLOCK;
    }
    return EVT_RETURN_DONE;
}

/* baFreeze(unit, part, on): a hit-stop: that unit part's animation held (on) or running again (off) */
USER_FUNC(baFreeze) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u = unitOf(event, event->args[0]);
    BattleUnitPart* part;
    (void)isFirstCall;
    if (wp != NULL && u != NULL && (part = BtlUnit_GetPartsPtr(u, (s32)evtGetValue(event, event->args[1]))) != NULL) {
        part->animSpeed2 = evtGetValue(event, event->args[2]) != 0 ? 0.0f : 1.0f;
    }
    return EVT_RETURN_DONE;
}

/* baPillar(x, y, z, meter): a fire pillar of Fire Drive's trail (effHibashiraEntry, as its _fire_wave) on the
 * floor there, its size by Ember Fan's meter (0 low: a flicker; 1 good; 2 full: a pair, Fire Drive's biggest) */
USER_FUNC(baPillar) {
    EvtWord* args = event->args;
    const f32 x = (f32)evtGetValue(event, args[0]);
    const f32 y = (f32)evtGetValue(event, args[1]);
    const f32 z = (f32)evtGetValue(event, args[2]);
    const int meter = (int)evtGetValue(event, args[3]);
    (void)isFirstCall;
    if (meter >= 2) {
        effHibashiraEntry(0, 1, 45, x, y, z - 8.0f, x, y, z - 8.0f, 3.0f);
        effHibashiraEntry(0, 1, 45, x + 6.0f, y, z + 8.0f, x + 6.0f, y, z + 8.0f, 2.4f);
    } else {
        const f32 scale = meter == 1 ? 2.1f : 0.6f;
        effHibashiraEntry(0, 1, 45, x, y, z, x, y, z, scale);
    }
    return EVT_RETURN_DONE;
}

/* baZoom(out): the camera's zoom for the next beat: in a step for every two good beats (230 down to 170) */
USER_FUNC(baZoom) {
    const int z = 230 - 15 * (sBA.goods / 2);
    (void)isFirstCall;
    evtSetValue(event, event->args[0], z < 170 ? 170 : z);
    return EVT_RETURN_DONE;
}

/* baTakePump(unit, out): 1 when that brother has a mash press to pump for and isn't moving already */
USER_FUNC(baTakePump) {
    BattleUnit* u = unitOf(event, event->args[0]);
    int s, r = 0;
    (void)isFirstCall;
    if (u != NULL) {
        s = slotOf(u->unitId);
        if (sBA.pump[s] > 0 && !sBA.busy[s]) {
            sBA.pump[s] = 0;
            sBA.busy[s] = 1; /* (at once: a press the next frame must not start a second hop) */
            r = 1;
        }
    }
    evtSetValue(event, event->args[1], r);
    return EVT_RETURN_DONE;
}

/* baRating(prize, x, y, z): a good press's rating (Nice..Excellent, the game's btlevtcmd_ACSuccessEffect's signs,
 * sizes and sounds) over that spot, one at a time: the last one still up gives way to it (two at once ran together,
 * "EXCEWONDERFUL", r62_ta2c), always over the spot (the game's flips under it once high: under the damage star),
 * and slid in from the picture's edge (cut to "OOD" there, r62_ta2b; the game keeps it on the stage only, but these
 * moves' cameras are close). */
/* a rating sign gone now: its pose with it (effDelete alone leaves the sign's pose in the pool; the effect's own
 * end releases it) */
static void ratingKill(EffectEntry* eff) {
    NiceEffectWork* w = (NiceEffectWork*)eff->userdata;
    if (w != NULL && w->poseId != -1) {
        animPoseRelease(w->poseId);
        w->poseId = -1;
    }
    effDelete(eff);
}

/* the sign up is this one (same word, same size) and not yet fading (every sign's fade starts after frame 32) */
static int ratingKeeps(EffectEntry* eff, int sign, f32 scale) {
    NiceEffectWork* w = (NiceEffectWork*)eff->userdata;
    AnimationPose* pose;
    if (w == NULL || w->type != sign || w->poseId == -1 || w->overallScale != scale) {
        return 0;
    }
    pose = animPoseGetAnimPosePtr(w->poseId);
    return pose != NULL && pose->localFrame < 28.0f;
}

/* The ratings' view: the picture as it is or is about to be (ba_frame_cam's target, baFrameNote; the live camera at
 * baCamNote), else the live camera. Every rating is placed and kept through it: the old fixed slot (the frame's aim
 * + 0.225 z) sat on the valance for Piggyback and Fault's quake and above the picture for Leapfrog (r62_ta2f3,
 * r62_ta2g4). NDC: -1..1 across, -1..1 up; the picture is 608 x 480. */
#define VIEW_ASPECT 1.2666666f
/* (a sign's top under 0.70 still sat on the valance's gold fringe, which hangs to ~0.72 whenever the valance is in
 * view; the curtains reach in to ~0.8 each side, r64_ta2bros) */
#define VIEW_TOP 0.60f  /* a sign's top stays under this */
#define VIEW_EDGE 0.78f /* and its ends inside this either side: the curtains and the picture's edge */
#define VIEW_SLOT 0.36f /* the slots' sign bottom */
#define WORLD_TOP 160.0f /* and its top under this height on the stage: the valance's edge seen from the wide shot */

typedef struct {
    Vec eye, f, r, u;
    f32 t; /* tan(fovY / 2) */
} RatingView;

static int ratingView(RatingView* v) {
    Vec at;
    f32 len, fov;
    if (sBA.camNoted) {
        v->eye = sBA.camEye;
        at = sBA.camAt;
        fov = sBA.camFov;
    } else {
        CameraEntry* cam = camGetPtr(CAMERA_3D);
        if (cam == NULL) {
            return 0;
        }
        v->eye = cam->cameraPos;
        at = cam->cameraAt;
        fov = cam->fovY > 1.0f ? cam->fovY : 25.0f;
    }
    v->f.x = at.x - v->eye.x;
    v->f.y = at.y - v->eye.y;
    v->f.z = at.z - v->eye.z;
    len = sqrtf(v->f.x * v->f.x + v->f.y * v->f.y + v->f.z * v->f.z);
    if (len < 1.0f) {
        return 0;
    }
    v->f.x /= len;
    v->f.y /= len;
    v->f.z /= len;
    v->r.x = -v->f.z; /* (r = f x up, up = (0, 1, 0); u = r x f) */
    v->r.y = 0.0f;
    v->r.z = v->f.x;
    len = sqrtf(v->r.x * v->r.x + v->r.z * v->r.z);
    if (len < 0.001f) {
        return 0;
    }
    v->r.x /= len;
    v->r.z /= len;
    v->u.x = -v->r.z * v->f.y;
    v->u.y = v->r.z * v->f.x - v->r.x * v->f.z;
    v->u.z = v->r.x * v->f.y;
    v->t = tanf(fov * 0.5f * 3.14159265f / 180.0f);
    return 1;
}

/* where world point (x, y, z) shows in the view (NDC); 0 if behind the eye */
static int viewProject(const RatingView* v, f32 x, f32 y, f32 z, f32* nx, f32* ny) {
    f32 dx = x - v->eye.x, dy = y - v->eye.y, dz = z - v->eye.z;
    f32 cz = dx * v->f.x + dy * v->f.y + dz * v->f.z;
    if (cz < 1.0f) {
        return 0;
    }
    *nx = (dx * v->r.x + dy * v->r.y + dz * v->r.z) / (cz * v->t * VIEW_ASPECT);
    *ny = (dx * v->u.x + dy * v->u.y + dz * v->u.z) / (cz * v->t);
    return 1;
}

/* the point on the stage's plane (z 0) the view shows at (nx, ny); 0 if that ray misses it */
static int viewUnproject(const RatingView* v, f32 nx, f32 ny, f32* x, f32* y) {
    f32 dx = v->f.x + v->r.x * nx * v->t * VIEW_ASPECT + v->u.x * ny * v->t;
    f32 dy = v->f.y + v->r.y * nx * v->t * VIEW_ASPECT + v->u.y * ny * v->t;
    f32 dz = v->f.z + v->r.z * nx * v->t * VIEW_ASPECT + v->u.z * ny * v->t;
    f32 s;
    if (dz > -0.001f || v->eye.z <= 0.0f) {
        return 0;
    }
    s = -v->eye.z / dz;
    *x = v->eye.x + dx * s;
    *y = v->eye.y + dy * s;
    return 1;
}

/* a sign at pos (its bottom middle; half width h, height top) moved until it is inside the view: under the
 * valance, clear of both edges */
static void viewKeep(Vec* pos, f32 h, f32 top) {
    RatingView v;
    f32 lx, ly, rx, ry, tx, ty;
    int i;
    if (pos->y + top > WORLD_TOP && WORLD_TOP - top > 0.0f) {
        pos->y = WORLD_TOP - top;
    }
    if (!ratingView(&v)) {
        return;
    }
    for (i = 0; i < 60; i++) {
        if (!viewProject(&v, pos->x - h, pos->y, pos->z, &lx, &ly) ||
            !viewProject(&v, pos->x + h, pos->y, pos->z, &rx, &ry) ||
            !viewProject(&v, pos->x, pos->y + top, pos->z, &tx, &ty)) {
            return;
        }
        if (ty > VIEW_TOP) {
            pos->y -= 3.0f;
        } else if (rx > VIEW_EDGE && lx > -VIEW_EDGE) {
            pos->x -= 4.0f;
        } else if (lx < -VIEW_EDGE && rx < VIEW_EDGE) {
            pos->x += 4.0f;
        } else if (lx < -VIEW_EDGE && rx > VIEW_EDGE && fabsf(lx + rx) > 0.04f) {
            /* (wider than the room between the edges: centred, so neither end runs off. Left alone it stayed at its
             * slot and EXCELLENT ran off the left edge, Fault's finale and Leapfrog's entry, r67_ta2bros3) */
            pos->x += lx + rx > 0.0f ? -4.0f : 4.0f;
        } else {
            break;
        }
    }
}

/* the live picture's view, whatever frame was noted */
static int liveView(RatingView* v) {
    const int noted = sBA.camNoted;
    int ok;
    sBA.camNoted = 0;
    ok = ratingView(v);
    sBA.camNoted = noted;
    return ok;
}

/* --- The picture's layout each frame (baTick): the rating signs, "Stylish!" and the damage stars kept apart, under
 * the valance and inside the curtains as the camera moves (r64_ta2bros: words on the valance's fringe and the left
 * curtain, Stylish on GREAT's T and under EXCELLENT, the stars on the brothers, on each other, on the words and on
 * the curtains, all placed once and left there as the camera and the brothers moved) --- */

static const char* const kSignNames[2] = {"ba_rating", "ba_rating_b"};
/* the duo moves' two halves' signs (portTeamRating): laid out by the same ticks while a duo move runs (r66_ta2b6: the
 * two words on each other, the stars on them, nothing kept them apart) */
static const char* const kDuoNames[2] = {"duo_rating0", "duo_rating1"};
static int sLayFrame; /* the layout's frames (a Bros. Attack's or a duo move's), the stars' and duo signs' ages */
/* A sign's real extent on the stage, from its model: effNiceDisp draws the pose x 8 x its size from the spot, and
 * the model's bounds (EFF_*_us: its letters' joints, x 0.4 to 13.0 NICE/GOOD, 16.4 GREAT, 31.4 WONDERFUL and
 * EXCELLENT) plus a letter's own width either side. The old guess (30 a letter x 3-6 letters) was half of
 * WONDERFUL's and EXCELLENT's real width and ~0.7 of GOOD's and GREAT's, so the edge checks passed words that ran
 * to the picture's edge and the overlap checks passed two words on each other (Encore's GREAT and EXCELLENT at the
 * right edge, Fault's GOOD/GREAT stacked, r66_ta2bros2) */
static const f32 kSignJointMax[5] = {13.0f, 13.0f, 16.4f, 31.4f, 31.4f}; /* NICE, GOOD, GREAT, WONDERFUL, EXCELLENT */
#define SIGN_LEFT (-2.0f) /* the first letter's left of its joint, the last one's right, the letters' top (model) */
#define SIGN_RIGHT 6.0f
#define SIGN_TALL 5.0f

/* sign (0-4) at that size: its left and right of the spot and its height, on the stage */
static void signExtent(int sign, int poseId, f32 scale, f32* l, f32* r, f32* t) {
    f32 lo = 0.4f, hi = sign >= 0 && sign <= 4 ? kSignJointMax[sign] : 13.0f;
    if (poseId != -1) {
        AnimationPoseData* d = animPoseGetAnimBaseDataPtr(poseId);
        if (d != NULL && d->bboxMax.x - d->bboxMin.x > 4.0f && d->bboxMax.x - d->bboxMin.x < 60.0f) {
            lo = d->bboxMin.x;
            hi = d->bboxMax.x;
        }
    }
    *l = (lo + SIGN_LEFT) * 8.0f * scale;
    *r = (hi + SIGN_RIGHT) * 8.0f * scale;
    *t = SIGN_TALL * 8.0f * scale;
}

/* a sign read: its letters have all come in (its pose past frame 16; GOOD to EXCELLENT land by ~12-15, r67_ta2bros3)
 * and it may bow out for the next word or a brother flying up into it */
#define SIGN_READ 16.0f
#define SIGN_OUT 7 /* a bowing sign shrinks whole about its middle over this many frames */
static int signRead(EffectEntry* eff) {
    NiceEffectWork* w = (NiceEffectWork*)eff->userdata;
    AnimationPose* pose;
    if (w == NULL || w->poseId == -1) {
        return 1;
    }
    pose = animPoseGetAnimPosePtr(w->poseId);
    return pose == NULL || pose->localFrame >= SIGN_READ;
}

typedef struct {
    f32 l, r, b, t;
} Box;

/* a rating sign's box on the stage (effNiceEntry's spot is its bottom, its first letter's joint; signExtent) */
static int signBox(EffectEntry* eff, Box* b) {
    NiceEffectWork* w = eff != NULL ? (NiceEffectWork*)eff->userdata : NULL;
    f32 l, r, t;
    if (w == NULL || w->type < 0 || w->type > 4) {
        return 0;
    }
    signExtent(w->type, w->poseId, w->overallScale, &l, &r, &t);
    b->l = w->position.x + l;
    b->r = w->position.x + r;
    b->b = w->position.y;
    b->t = w->position.y + t;
    return 1;
}


/* "Stylish!"'s box (letter i of count - 1 spans 12 i +-10 across and +-10 up, x its size) */
static int stylishBox(EffectEntry* eff, Box* b) {
    NiceEffectWork* w = eff != NULL ? (NiceEffectWork*)eff->userdata : NULL;
    f32 s;
    if (w == NULL || eff->count < 2) {
        return 0;
    }
    s = w->overallScale;
    b->l = w->position.x + 2.0f * s;
    b->r = w->position.x + (12.0f * (f32)(eff->count - 1) + 10.0f) * s;
    b->b = w->position.y - 10.0f * s;
    b->t = w->position.y + 10.0f * s;
    return 1;
}

static int boxHit(const Box* a, const Box* b, f32 m) {
    return a->l < b->r + m && b->l < a->r + m && a->b < b->t + m && b->b < a->t + m;
}

/* the signs: a slot's re-placed in the live picture each frame (it stays put on the screen as the camera glides),
 * every one kept under the valance and inside the curtains; two on each other: the newer goes under the older */
#define SIGN_DODGE_STEP 14.0f /* a sign's glide aside, a frame */
#define SIGN_DODGE_FAST 32.0f /* (a word still coming in) */
#define SIGN_CLEAR 12.0f      /* a sign's gap to a brother and his cue */

static void keepLive(Vec* c, f32 h, f32 top) {
    const int noted = sBA.camNoted;
    sBA.camNoted = 0;
    viewKeep(c, h, top);
    sBA.camNoted = noted;
}

/* the pair on stage: the brothers, or (a duo move) Mario and the partner */
static BattleUnit* layUnit(int duo, int j) {
    BattleWork* wp = _battleWorkPointer;
    if (wp == NULL) {
        return NULL;
    }
    if (duo) {
        return j ? BattleGetPartyPtr(wp) : BattleGetMarioPtr(wp);
    }
    return BattleGetUnitPtr(wp, j ? sBA.luigi : sBA.mario);
}

/* (a brother's box with his cue over his head (beatDisp: his button 14 over him, a meter under it): the SPC and E
 * cues sat on GREAT and WONDERFUL as the brothers rose, Catapult, Fault, Piggyback, Pinwheel r67_ta2bros3) */
#define CUE_TALL 56.0f
static int layBox(int duo, int j, Box* b) {
    BattleUnit* u = layUnit(duo, j);
    f32 hw;
    if (u == NULL) {
        return 0;
    }
    hw = 0.5f * (f32)BtlUnit_GetWidth(u);
    /* (his cue is wider than he is: the keyboard's SPC keycap ~40 across over a ~24-wide Mario; GREAT's G sat on
     * Mario's SPC, WONDERFUL's W and EXCELLENT's E on Luigi's E, Encore r68_ta2bros4) */
    if (!duo && hw < 24.0f) {
        hw = 24.0f;
    }
    b->l = u->position.x - hw;
    b->r = u->position.x + hw;
    b->b = u->position.y;
    b->t = u->position.y + (f32)BtlUnit_GetHeight(u) + (duo ? 8.0f : CUE_TALL);
    if (u->parts != NULL) {
        /* (and where he is drawn: a script that moves his body part, or offsets its drawing, leaves his position
         * behind (the cue stays there). Leapfrog's and Fault's stars were pushed off the brothers' positions onto
         * the brothers as drawn, ~120 left of their foe, r68_ta2bros4) */
        const BattleUnitPart* p = u->parts;
        f32 x, y;
        if (p->attributes & PART_ATTR_WORLD_POSITION) {
            x = p->position.x + p->displayOffset.x;
            y = p->position.y + p->displayOffset.y;
        } else {
            const f32 dir = p->faceDirection > 0 ? 1.0f : p->faceDirection < 0 ? -1.0f
                            : (f32)_battleWorkPointer->alliances[u->alliance].attackDirection;
            x = u->position.x + p->positionOffset.x * dir + p->displayOffset.x;
            y = u->position.y + p->positionOffset.y + p->displayOffset.y;
        }
        x += u->displayOffset.x;
        y += u->displayOffset.y;
        b->l = fminf(b->l, x - hw);
        b->r = fmaxf(b->r, x + hw);
        b->b = fminf(b->b, y);
        b->t = fmaxf(b->t, y + (f32)BtlUnit_GetHeight(u) + (duo ? 8.0f : 0.0f));
    }
    return 1;
}

static void signUp(int type, f32 scale, int slot, f32 nx, Vec pos);
static void duoSignUp(int type);

static void signsTick(int duo) {
    const char* const* names = duo ? kDuoNames : kSignNames;
    SignState* st = duo ? sDuoSign : sBA.sign;
    SignPend* pd = duo ? &sDuoPend : &sBA.pend;
    EffectEntry* e[2];
    Box b[2];
    int i, j;
    for (i = 0; i < 2; i++) {
        NiceEffectWork* w;
        Vec c;
        Box sb;
        f32 h, lofs, tall, want = 0.0f, wantY = 0.0f, d, step;
        int hit = 0, noWay = 0;
        e[i] = effNameToPtr(names[i]);
        if (e[i] == NULL || !signBox(e[i], &b[i])) {
            e[i] = NULL;
            st[i].out = 0;
            continue;
        }
        w = (NiceEffectWork*)e[i]->userdata;
        if (st[i].out > 0) {
            /* (bowing out: the whole word shrinks about its middle, a pop out rather than a cut) */
            const f32 k = 1.0f - (f32)st[i].out / (f32)SIGN_OUT;
            const f32 mid = 0.5f * (b[i].l + b[i].r);
            if (k <= 0.05f) {
                ratingKill(e[i]);
                e[i] = NULL;
                st[i].out = 0;
                continue;
            }
            st[i].out++;
            w->overallScale = st[i].outScale * k;
            signBox(e[i], &b[i]);
            w->position.x += mid - 0.5f * (b[i].l + b[i].r);
            signBox(e[i], &b[i]);
        }
        lofs = b[i].l - w->position.x;
        h = 0.5f * (b[i].r - b[i].l);
        tall = b[i].t - b[i].b;
        c.x = b[i].l + h - (duo ? 0.0f : st[i].dodge); /* (where it would be without stepping aside) */
        c.y = b[i].b - (duo ? 0.0f : st[i].dodgeY);
        c.z = w->position.z;
        if (!duo && st[i].slot) {
            RatingView v;
            if (liveView(&v) && viewUnproject(&v, st[i].nx, VIEW_SLOT, &c.x, &c.y)) {
                c.z = 0.0f;
            }
        }
        keepLive(&c, h * 1.04f, tall);
        /* (a brother flying up into a word he's read: it bows out; one still coming in steps aside the short way and
         * glides back once he's by. Stepping aside alone couldn't clear WONDERFUL's width inside the picture: Fault's
         * leap and Piggyback's rider through it, r67_ta2bros3; Catapult's flyer through GOOD and GREAT, r66_ta2bros2) */
        sb.l = c.x - h;
        sb.r = c.x + h;
        sb.b = c.y;
        sb.t = c.y + tall;
        {
            /* (the way aside that really clears both brothers once kept inside the picture: left, right, under or
             * over them, the shortest that works. Only "the short way across" pushed WONDERFUL and EXCELLENT into
             * the left curtain, where keepLive put them straight back on Luigi's E cue, Encore r68_ta2bros4; a word
             * no way clears bows out even young) */
            Box ub[2], u;
            int nu = 0, any = 0, k, best = -1;
            f32 bestD = 1.0e9f, bx = 0.0f, by = 0.0f;
            for (j = 0; j < 2; j++) {
                if (layBox(duo, j, &ub[nu])) {
                    if (boxHit(&sb, &ub[nu], SIGN_CLEAR)) {
                        if (!any) {
                            u = ub[nu];
                        } else {
                            u.l = u.l < ub[nu].l ? u.l : ub[nu].l;
                            u.r = u.r > ub[nu].r ? u.r : ub[nu].r;
                            u.b = u.b < ub[nu].b ? u.b : ub[nu].b;
                            u.t = u.t > ub[nu].t ? u.t : ub[nu].t;
                        }
                        any = 1;
                    }
                    nu++;
                }
            }
            hit = any;
            for (k = 0; any && k < 4; k++) {
                Vec t = c;
                Box tb;
                int clear = 1;
                f32 dd;
                if (k == 0) {
                    t.x += (u.l - SIGN_CLEAR) - sb.r;
                } else if (k == 1) {
                    t.x += (u.r + SIGN_CLEAR) - sb.l;
                } else if (k == 2) {
                    t.y += (u.b - SIGN_CLEAR) - sb.t;
                } else {
                    t.y += (u.t + SIGN_CLEAR) - sb.b;
                }
                if (t.y < 0.0f) {
                    continue;
                }
                keepLive(&t, h * 1.04f, tall);
                tb.l = t.x - h;
                tb.r = t.x + h;
                tb.b = t.y;
                tb.t = t.y + tall;
                for (j = 0; j < nu; j++) {
                    if (boxHit(&tb, &ub[j], SIGN_CLEAR - 2.0f)) {
                        clear = 0;
                    }
                }
                dd = fabsf(t.x - c.x) + fabsf(t.y - c.y);
                if (clear && dd < bestD) {
                    bestD = dd;
                    best = k;
                    bx = t.x - c.x;
                    by = t.y - c.y;
                }
            }
            if (any) {
                want = bx;
                wantY = by;
                if (best < 0) {
                    noWay = 1;
                }
            }
        }
        /* (a word keeps its whole life, as the game's do: it leaves only for the next word, once read (pend below), or
         * by its own fade. A brother passing it and no clear spot to step to used to bow it out, read or not:
         * GREAT/WONDERFUL/EXCELLENT showed 2-3 frames as "G"/"Wo"/"EXC", r72_ta2bros5. No clear spot: it stays in
         * its slot, over him, as the game's own words fly over the brothers) */
        (void)hit;
        if (noWay) {
            want = 0.0f;
            wantY = 0.0f;
        }
        if (!duo) {
            /* (a word still coming in slides aside faster than a brother flies: Catapult's flyer rose through GOOD
             * while it slid 10 a frame, r68_ta2bros4) */
            step = signRead(e[i]) ? SIGN_DODGE_STEP : SIGN_DODGE_FAST;
            d = want - st[i].dodge;
            d = d > step ? step : d < -step ? -step : d;
            st[i].dodge += d;
            d = wantY - st[i].dodgeY;
            d = d > step ? step : d < -step ? -step : d;
            st[i].dodgeY += d;
            c.x += st[i].dodge;
            c.y += st[i].dodgeY;
            keepLive(&c, h * 1.04f, tall);
        }
        w->position.x = c.x - h - lofs;
        w->position.y = c.y;
        w->position.z = c.z;
        signBox(e[i], &b[i]);
    }
    if (pd->on) {
        if (e[0] == NULL && e[1] == NULL) {
            pd->on = 0;
            if (duo) {
                duoSignUp(pd->type);
            } else {
                signUp(pd->type, pd->scale, pd->slot, pd->nx, pd->pos);
            }
        } else {
            /* (the word up bows out once read; a word that never reads (a pose gone) goes after 40 frames) */
            for (i = 0; i < 2; i++) {
                if (e[i] != NULL && st[i].out == 0 && (signRead(e[i]) || pd->waited > 40)) {
                    printf("[bros-lay] f%d sign%d bows out for the next word (%s, waited %d)\n", sLayFrame, i,
                           signRead(e[i]) ? "read" : "never read", pd->waited);
                    st[i].out = 1;
                    st[i].outScale = ((NiceEffectWork*)e[i]->userdata)->overallScale;
                }
            }
            pd->waited++;
        }
    }
}

/* "Stylish!": beside the brother who earned it (it pops in over him), never under or on a rating word nor on a
 * brother: the nearest spot across (then a little up or down) clear of both words and both brothers, inside the
 * picture, glided to. (Pushed under the word it read as one pile, GREAT on STYLISH!, Encore r68_ta2bros4; the duos'
 * GOOD over it, dizzy_smash and slap_smash r68; J2: never under a word) */
#define STYLISH_WORD_GAP 18.0f
static EffectEntry* sStyEff; /* the Stylish! this tick left, and where (a pop since moves it) */
static f32 sStyX, sStyY;
static void stylishTick(int duo) {
    const char* const* names = duo ? kDuoNames : kSignNames;
    EffectEntry* st = effNameToPtr("ba_stylish");
    NiceEffectWork* w;
    Box sb, no[4];
    Vec c, best;
    f32 hw, tall, gap[4], bestD = 1.0e9f;
    int i, n = 0, d, k, coming = 0, outside;
    if (st == NULL || !stylishBox(st, &sb)) {
        return;
    }
    w = (NiceEffectWork*)st->userdata;
    for (i = 0; i < 2; i++) {
        EffectEntry* sign = effNameToPtr(names[i]);
        if (signBox(sign, &no[n])) {
            if (!signRead(sign)) {
                /* (a word still coming in grows right from its first letter and up: its room kept whole, so a
                 * Stylish! beside the GR of GREAT isn't under its T once it has landed, Dizzy Smash r_p2d) */
                const f32 wd = no[n].r - no[n].l;
                no[n].r += 0.6f * wd;
                no[n].t += 0.3f * (no[n].t - no[n].b);
                coming = 1;
            }
            gap[n++] = STYLISH_WORD_GAP;
        }
    }
    for (i = 0; i < 2; i++) {
        if (layBox(duo, i, &no[n])) {
            gap[n++] = 8.0f;
        }
    }
    hw = 0.5f * (sb.r - sb.l);
    tall = sb.t - sb.b;
    c.x = 0.5f * (sb.l + sb.r);
    c.y = sb.b;
    c.z = w->position.z;
    {
        const f32 x0 = c.x, y0 = c.y;
        keepLive(&c, hw, tall);
        outside = fabsf(c.x - x0) > 0.5f || fabsf(c.y - y0) > 0.5f; /* (the camera moved it past the picture's edge) */
    }
    best = c;
    for (d = 0; d <= 480 && bestD > 1.0e8f; d += 8) {
        for (k = 0; k < 16; k++) {
            /* (across first, either way; then a line up or down beside him) */
            static const f32 kDy[8] = {0.0f, 24.0f, -24.0f, 48.0f, -48.0f, -72.0f, -96.0f, -120.0f}; /* (a line under a wide word too: no room beside EXCELLENT in the picture, r_p3e) */
            Vec t = c;
            Box tb;
            int clear = 1;
            t.x += (k & 1) ? -(f32)d : (f32)d;
            t.y += kDy[k >> 1];
            if (t.y < 0.0f) {
                continue;
            }
            keepLive(&t, hw, tall);
            {
                /* (a spot keepLive couldn't bring all the way back (it steps 240 at most) is still off the picture:
                 * clear of every word there, it was taken, and "Stylish!" sat cut at the right edge, r_p3a) */
                Vec t2 = t;
                keepLive(&t2, hw, tall);
                if (fabsf(t2.x - t.x) > 0.5f || fabsf(t2.y - t.y) > 0.5f) {
                    continue;
                }
            }
            tb.l = t.x - hw;
            tb.r = t.x + hw;
            tb.b = t.y;
            tb.t = t.y + tall;
            for (i = 0; i < n && clear; i++) {
                if (boxHit(&tb, &no[i], gap[i] - 2.0f)) {
                    clear = 0;
                }
            }
            if (clear) {
                const f32 dd = fabsf(t.x - c.x) + fabsf(t.y - c.y);
                if (dd < bestD) {
                    bestD = dd;
                    best = t;
                }
            }
        }
    }
    if (bestD < 1.0e8f) {
        f32 mx = best.x - c.x, my = best.y - c.y;
        /* (a Stylish! just popped in (re-placed since the last tick) takes its clear spot at once: gliding there from
         * the word's spot it was drawn on the word for a few frames and read as GOOD growing into STYLISH!, Encore
         * r72_ta2bros5) */
        const int fresh = st != sStyEff || fabsf(w->position.x - sStyX) > 0.5f || fabsf(w->position.y - sStyY) > 0.5f;
        if (!fresh && !coming && !outside) {
            mx = mx > SIGN_DODGE_FAST ? SIGN_DODGE_FAST : mx < -SIGN_DODGE_FAST ? -SIGN_DODGE_FAST : mx;
            my = my > SIGN_DODGE_FAST ? SIGN_DODGE_FAST : my < -SIGN_DODGE_FAST ? -SIGN_DODGE_FAST : my;
        }
        c.x += mx;
        c.y += my;
    }
    w->position.x += c.x - 0.5f * (sb.l + sb.r);
    w->position.y += c.y - sb.b;
    sStyEff = st;
    sStyX = w->position.x;
    sStyY = w->position.y;
}

#define STARS 8
/* a damage star's radius on the stage, with its number and points (22 let them touch: a star is ~56 across beside a
 * ~36-tall brother, Fault's quake and Ember's pile, r66_ta2bros2) */
#define STAR_R 30.0f
#define STAR_GAP 6.0f
#define STAR_SAME 36.0f /* a new star this near an older one's first spot is the same foe's: it takes the older's place */
#define STAR_LIFT_MAX 72 /* the most a star is lifted off its spot (another star, a word), and dropped */
#define STAR_DROP_MAX 24
static int sStarNext;
static int sStarBorn[STARS];
static f32 sStarX[STARS];
static f32 sStarLift[STARS]; /* how far the layout has lifted it off the game's spot */

void portBrosAttacksStarPlaced(EffectEntry* star) {
    char name[16];
    EffectEntry* old;
    Vec at;
    int n, i;
    if (star == NULL || !(portBrosAttacksActive() || portDuoActive()) || portConsoleAccurate()) {
        return;
    }
    if (!portDamageStarSpot(star, &at)) {
        at.x = 0.0f;
    }
    /* (one star a foe: a foe hit again shows its new number where the old star was, not a second star on it; Ember's
     * burns piled ~10 stars on five foes and stars beyond 8 went unmanaged, r66_ta2bros2; a star
     * the same frame, its FP star beside it, stays) */
    for (i = 0; i < STARS; i++) {
        snprintf(name, sizeof(name), "ba_star%d", i);
        old = effNameToPtr(name);
        if (old != NULL && old != star && sStarBorn[i] != sLayFrame &&
            fabsf(sStarX[i] - at.x) < STAR_SAME) {
            effSetName(old, "");
            effDelete(old);
        }
    }
    n = sStarNext++ % STARS;
    snprintf(name, sizeof(name), "ba_star%d", n);
    old = effNameToPtr(name);
    if (old != NULL && old != star) {
        /* (the oldest goes: left up unnamed it was laid out by nothing and sat on the others, Fault's quake
         * r67_ta2bros3) */
        effSetName(old, "");
        effDelete(old);
    }
    effSetName(star, name);
    sStarBorn[n] = sLayFrame;
    sStarX[n] = at.x;
    sStarLift[n] = 0.0f;
    /* (the layout's trace: each star's birth spot, then every move and why, beside the pair's spots (the brothers, or
     * a duo's Mario and partner); Leapfrog's and Fault's stars ended ~120 left of their foe on the brothers,
     * r68_ta2bros4. The birth spot is the number's matrix before the star's anim has run: its hit point + 120 across) */
    {
        const int duo = !portBrosAttacksActive();
        BattleUnit* m = layUnit(duo, 0);
        BattleUnit* l = layUnit(duo, 1);
        printf("[bros-lay] f%d star%d born at %.0f %.0f %.0f (mario %.0f %.0f, luigi %.0f %.0f)\n", sLayFrame, n, at.x,
               at.y, at.z, m != NULL ? m->position.x : 0.0f, m != NULL ? m->position.y : 0.0f,
               l != NULL ? l->position.x : 0.0f, l != NULL ? l->position.y : 0.0f);
    }
}

#define STAR_POP 1.5f /* a star popping in, against its resting size */

/* how far a star of radius R at p sits on what it must keep clear of: the brothers and their cues, the stars already
 * placed, the signs and "Stylish!", the floor, the valance and the curtains (0: a free spot; bros: the brothers' part) */
static f32 starClash(const Vec* p, f32 R, const int* placed, int nPlaced, const Vec* c, const f32* rad,
                     const Box* sign, int nSign, const Box* ub, int nu, const RatingView* v, int view, f32* bros) {
    f32 o = 0.0f;
    int j;
    *bros = 0.0f;
    for (j = 0; j < nu + nSign; j++) {
        const Box* b = j < nu ? &ub[j] : &sign[j - nu];
        const f32 m = j < nu ? R : R + STAR_GAP;
        const f32 ox = fminf(p->x + m - b->l, b->r + m - p->x), oy = fminf(p->y + m - b->b, b->t + m - p->y);
        if (ox > 0.0f && oy > 0.0f) {
            o += fminf(ox, oy);
            if (j < nu) {
                *bros += fminf(ox, oy);
            }
        }
    }
    for (j = 0; j < nPlaced; j++) {
        const int k = placed[j];
        const f32 ox = p->x - c[k].x, oy = p->y - c[k].y, need = R + rad[k] + STAR_GAP;
        const f32 d = sqrtf(ox * ox + oy * oy);
        if (d < need) {
            o += need - d;
        }
    }
    if (p->y < R) {
        o += R - p->y;
    }
    if (p->y + R > WORLD_TOP) {
        o += p->y + R - WORLD_TOP;
    }
    if (view) {
        f32 nx, ny, rx, ry;
        if (viewProject(v, p->x, p->y, p->z, &nx, &ny) && viewProject(v, p->x + R, p->y + R, p->z, &rx, &ry) &&
            rx > nx && ry > ny) {
            const f32 sx = R / (rx - nx), sy = R / (ry - ny); /* (stage units a screen unit) */
            if (rx > VIEW_EDGE) {
                o += (rx - VIEW_EDGE) * sx;
            }
            if (nx - (rx - nx) < -VIEW_EDGE) {
                o += (-VIEW_EDGE - (nx - (rx - nx))) * sx;
            }
            if (ry > VIEW_TOP) {
                o += (ry - VIEW_TOP) * sy;
            }
        }
    }
    return o;
}

/* the stars: each kept clear of the brothers (they jump and walk into them), the other stars, the signs and
 * "Stylish!", under the valance and inside the curtains; a new one moves at once, then glides */
static void starsTick(int duo) {
    const char* const* names = duo ? kDuoNames : kSignNames;
    BattleWork* wp = _battleWorkPointer;
    EffectEntry* e[STARS];
    Vec c[STARS];
    f32 rad[STARS];
    Box sign[3], ub[2];
    int nSign = 0, nu = 0, nPlaced = 0, placed[STARS], i, j, k = 0;
    RatingView v;
    const int view = liveView(&v);
    for (i = 0; i < 2; i++) {
        if (signBox(effNameToPtr(names[i]), &sign[nSign])) {
            nSign++;
        }
    }
    if (stylishBox(effNameToPtr("ba_stylish"), &sign[nSign])) {
        nSign++;
    }
    for (i = 0; i < STARS; i++) {
        char name[16];
        snprintf(name, sizeof(name), "ba_star%d", i);
        e[i] = effNameToPtr(name);
        rad[i] = STAR_R;
        if (e[i] != NULL && !portDamageStarSpot(e[i], &c[i])) {
            e[i] = NULL;
        }
        /* (each star's own size: popping in it is up to ~1.5x the resting one; one fixed radius let the popping
         * stars sit on each other, on the brothers and on the curtains, Fault's quake, Ember, Pinwheel r67_ta2bros3) */
        if (e[i] != NULL) {
            const f32 s = portDamageStarSize(e[i]);
            rad[i] = STAR_R * (s > 1.0f ? s : 1.0f);
        }
    }
    (void)wp;
    for (i = 0; i < 2; i++) {
        if (layBox(duo, i, &ub[nu])) {
            nu++;
        }
    }
    /* (oldest first: each star finds a free spot among those already placed this frame. Pushes summed from every
     * neighbour and clamped to a 5-a-frame glide left Fault's quake stars stacked on each other, on EXCELLENT's L and
     * on Mario, r68_ta2bros4: a star on anything now looks for the nearest spot clear of all of it, rising first) */
    for (;;) {
        int pick = -1;
        for (i = 0; i < STARS; i++) {
            int done = 0;
            if (e[i] == NULL) {
                continue;
            }
            for (j = 0; j < nPlaced; j++) {
                if (placed[j] == i) {
                    done = 1;
                }
            }
            if (!done && (pick < 0 || sStarBorn[i] < sStarBorn[pick])) {
                pick = i;
            }
        }
        if (pick < 0) {
            break;
        }
        i = pick;
        {
            /* (a star still popping in grows to ~1.5x: spaced for that from the start, or it grew onto its
             * neighbours after it was placed) */
            const int young = sLayFrame - sStarBorn[i] < 20;
            const f32 R = young && rad[i] < STAR_R * STAR_POP ? STAR_R * STAR_POP : rad[i];
            f32 bros, best, bestBros = 0.0f, o, step, mx, my;
            Vec to = c[i];
            /* (the game's star stays on the foe it hit, over his head, for its whole life. The layout only lifts it
             * (or drops it a little) off another star or a word, never sideways and never for the brothers: the
             * stomping brother stands on his foe, and keeping the star off him shoved it 200-400 px onto the empty
             * fence or the next foe, r72_ta2bros5. Measured from where the game put it, so it never drifts) */
            const Vec home = {c[i].x, c[i].y - sStarLift[i], c[i].z};
            (void)ub;
            (void)nu;
            (void)view;
            o = starClash(&c[i], R, placed, nPlaced, c, rad, sign, nSign, ub, 0, &v, 0, &bros);
            if (o > 0.5f || sStarLift[i] != 0.0f) {
                int d;
                best = starClash(&home, R, placed, nPlaced, c, rad, sign, nSign, ub, 0, &v, 0, &bestBros);
                to = home;
                for (d = 8; d <= STAR_LIFT_MAX && best > 0.5f; d += 8) {
                    int s;
                    for (s = 0; s < 2 && best > 0.5f; s++) {
                        /* (up first; down only a little, it stays over its foe) */
                        Vec p = home;
                        f32 pb, po;
                        if (s == 1 && d > STAR_DROP_MAX) {
                            continue;
                        }
                        p.y += s == 0 ? (f32)d : -(f32)d;
                        po = starClash(&p, R, placed, nPlaced, c, rad, sign, nSign, ub, 0, &v, 0, &pb);
                        if (po < best - 0.5f) {
                            best = po;
                            to = p;
                        }
                    }
                }
                /* (a new star moves at once; any other glides there) */
                step = sLayFrame - sStarBorn[i] < 3 ? 80.0f : 4.0f;
                mx = to.x - c[i].x;
                my = to.y - c[i].y;
                mx = mx > step ? step : mx < -step ? -step : mx;
                my = my > step ? step : my < -step ? -step : my;
                if (mx != 0.0f || my != 0.0f) {
                    portDamageStarShift(e[i], mx, my);
                    sStarLift[i] += my;
                    printf("[bros-lay] f%d star%d %.0f %.0f moved %+.0f %+.0f (clash %.0f, lift %.0f)\n", sLayFrame, i,
                           c[i].x, c[i].y, mx, my, o, sStarLift[i]);
                    c[i].x += mx;
                    c[i].y += my;
                }
            }
            rad[i] = R;
        }
        placed[nPlaced++] = i;
    }
    (void)k;
}

/* baKeep(unit): the camera keeps that foe in the picture from now (-1: none; a framed shot clears it) */
USER_FUNC(baKeep) {
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    sBA.keep = (int)evtGetValue(event, event->args[0]) == -1 || u == NULL ? 0 : u->unitId + 1;
    return EVT_RETURN_DONE;
}

/* the set's sides: no picture sees past this either side on the stage's plane (the backstage, its speaker, shows
 * past the curtains: Catapult's and Ember's opening close-ups, Leapfrog's walk home, Pinwheel's far foe,
 * r64_ta2bros; the frame shots allow 295 at 16:9, and 4:3 pictures that reached ~300 showed it) */
/* (240 still showed the backstage speaker in Fault's walk-home close-up at z 540: the curtains and the speaker stand
 * in front of the stage, so a close picture sees them farther out; the speaker's edge projects to ~222 on the
 * stage's plane there, r66_ta2bros2 f1255) */
#define SET_EDGE 195.0f

void portBrosAttacksCameraKeep(void) {
    BattleWork* wp = _battleWorkPointer;
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    f32 k, d, dz, half, cx, cx0, lo = 1.0e9f, hi = -1.0e9f;
    int ids[3], n = 0, i;
    /* (a counter ends the move but its hurt-and-walk-home shot plays on: the set's sides stay kept through it;
     * Leapfrog's spiky foe showed the backstage speaker at the right edge, r68_ta2bros4) */
    const int tail = !sBA.active && sCounterTail > 0 && gp != NULL && gp->inBattle && wp != NULL &&
                     !(wp->flags & BATTLE_FLAG_COMMAND_INPUT);
    if (tail) {
        sCounterTail--;
    }
    if ((!tail && !portBrosAttacksActive()) || portConsoleAccurate() || cam == NULL || wp == NULL) {
        return;
    }
    k = tanf((cam->fovY > 1.0f ? cam->fovY : 25.0f) * 0.5f * 3.14159265f / 180.0f) * VIEW_ASPECT *
        portWideFrameStretch();
    d = cam->cameraPos.z;
    dz = cam->cameraPos.z - cam->cameraAt.z;
    if (d < 100.0f || dz < 1.0f) {
        return;
    }
    half = d * k;
    cx0 = cx = cam->cameraPos.x + (cam->cameraAt.x - cam->cameraPos.x) * d / dz; /* (the middle on the stage) */
    /* (the beat's foe kept in, with whoever the camera follows, or both brothers in a framed shot: Catapult's and
     * Ember's punch-ins and Encore's dance left the foes out of the picture, r64_ta2bros) */
    if (sBA.keep > 0) {
        ids[n++] = sBA.keep - 1;
        if (wp->cameraWork.mode == 3) {
            ids[n++] = sBA.mario;
            ids[n++] = sBA.luigi;
        } else {
            ids[n++] = wp->cameraWork.unitId;
        }
    }
    for (i = 0; i < n; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, ids[i]);
        if (u == NULL) {
            continue;
        }
        if (u->position.x - 50.0f < lo) {
            lo = u->position.x - 50.0f;
        }
        if (u->position.x + 50.0f > hi) {
            hi = u->position.x + 50.0f;
        }
    }
    if (lo < hi) {
        const f32 need = 0.5f * (hi - lo) / 0.85f;
        if (half < need) {
            f32 to = need / k;
            if (to > 1000.0f) {
                to = 1000.0f;
            }
            cam->cameraAt.z += to - d;
            cam->cameraPos.z = to;
            d = to;
            half = d * k;
        }
        if (lo < cx - 0.85f * half) {
            cx = lo + 0.85f * half;
        }
        if (hi > cx + 0.85f * half) {
            cx = hi - 0.85f * half;
        }
    }
    if (half >= SET_EDGE) {
        cx = 0.0f;
    } else if (cx > SET_EDGE - half) {
        cx = SET_EDGE - half;
    } else if (cx < half - SET_EDGE) {
        cx = half - SET_EDGE;
    }
    cam->cameraPos.x += cx - cx0;
    cam->cameraAt.x += cx - cx0;
}


/* the ratings by level (the game's ACSuccessEffect types 0-6): sign, size, width in letters, sound */
static const f32 kScale[7] = {0.225f, 0.45f, 0.9f, 0.9f, 0.9f, 0.75f, 0.75f};
static const int kSign[7] = {0, 0, 0, 1, 2, 3, 4};

/* a rating's half width, its spot's offset from its left end and its height (signExtent, before its pose exists) */
static f32 signHalf(int type, f32 scale, f32* lofs, f32* tall) {
    f32 l, r;
    signExtent(kSign[type], -1, scale, &l, &r, tall);
    *lofs = l;
    return 0.5f * (r - l);
}
static const char* const kSound[7] = {"SFX_SYSTEM_NICE_25PERCENT1", "SFX_SYSTEM_NICE_50PERCENT1",
                                      "SFX_SYSTEM_NICE1",           "SFX_SYSTEM_GOOD1",
                                      "SFX_SYSTEM_GREAT1",          "SFX_SYSTEM_WONDERFUL1",
                                      "SFX_SYSTEM_EXCELLENT1"};

/* a rating sign up now under a free name (no sign up, or one bowing out): at the slot's spot in the live picture, or
 * at pos, its bottom middle */
static void signUp(int type, f32 scale, int slot, f32 nx, Vec pos) {
    f32 h, lofs, tall;
    EffectEntry* eff;
    const int at = effNameToPtr(kSignNames[0]) == NULL ? 0 : 1;
    if (effNameToPtr(kSignNames[at]) != NULL) {
        return;
    }
    h = signHalf(type, scale, &lofs, &tall);
    sBA.sign[at].slot = slot;
    sBA.sign[at].nx = nx;
    sBA.sign[at].born = sBA.frame;
    sBA.sign[at].dodge = 0.0f;
    sBA.sign[at].dodgeY = 0.0f;
    sBA.sign[at].out = 0;
    if (slot) {
        RatingView v;
        if (ratingView(&v) && viewUnproject(&v, nx, VIEW_SLOT, &pos.x, &pos.y)) {
            pos.z = 0.0f;
            viewKeep(&pos, h * 1.04f, tall);
        }
    }
    eff = effNiceEntry(kSign[type], pos.x - h - lofs, pos.y, pos.z);
    if (eff != NULL) {
        effSetName(eff, kSignNames[at]);
        ((NiceEffectWork*)eff->userdata)->overallScale = scale;
    }
}

USER_FUNC(baRating) {
    EvtWord* args = event->args;
    const int type = (int)evtGetValue(event, args[0]);
    Vec pos;
    f32 h, scale, lofs, tall;
    (void)isFirstCall;
    if (type < 0 || type > 6) {
        return EVT_RETURN_DONE;
    }
    scale = kScale[type] * (sBA.finale == 2 && type == 6 ? 1.3f : 1.0f); /* (the finale's own, bigger) */
    if (sBA.finale == 2) {
        sBA.finale = 1;
    }
    pos.x = (f32)evtGetValue(event, args[1]);
    pos.y = (f32)evtGetValue(event, args[2]) + 50.0f;
    pos.z = (f32)evtGetValue(event, args[3]);
    h = signHalf(type, scale, &lofs, &tall);
    /* (beside: its near edge at the spot, the sign clear of the enemy and his damage stars; slid in on a wider
     * guess: EXCELLENT's T cut at the right edge, the stars on it, r62_ta2g) */
    pos.x += (f32)sBA.ratingDir * h;
    sBA.ratingDir = 0;
    /* (every sign kept inside the picture through the real view, under the valance: slideIn's live-screen check
     * alone let Piggyback's GOOD/WONDERFUL/EXCELLENT sit on the valance and run off the right edge as the camera
     * glided, r62_ta2g4; the sign is ~32 x its scale tall above its spot) */
    viewKeep(&pos, h * 1.04f, tall);
    sBA.rated++;
    {
        const int slot = sBA.slotNext;
        f32 nx = sBA.slotNx;
        EffectEntry* e[2];
        int i;
        sBA.slotNext = 0;
        for (i = 0; i < 2; i++) {
            e[i] = effNameToPtr(kSignNames[i]);
            if (e[i] != NULL && ratingKeeps(e[i], kSign[type], scale)) {
                /* (the same word still sliding in or held: it stays and the beat gets its sound; Fault's quick
                 * slams restarted WONDERFUL every 14-18 frames, "WOND" then gone and beats 5-6 showed nothing,
                 * r62_ta2f2) */
                psndSFX_pit(psndSFXOn_3D(kSound[type], &pos), 0);
                return EVT_RETURN_DONE;
            }
        }
        /* (one word at a time: with one up, this one waits for it to finish coming in and bow out (signsTick); two
         * up at once, the newer pushed under the older, put the second word on the brothers and their cues, Encore's
         * dance, Fault's slams, Piggyback's and Pinwheel's, r67_ta2bros3) */
        if (e[0] != NULL || e[1] != NULL) {
            if (!(sBA.pend.on && sBA.pend.type > type)) { /* (a better word waiting stays) */
                sBA.pend.on = 1;
                sBA.pend.type = type;
                sBA.pend.scale = scale;
                sBA.pend.slot = slot;
                sBA.pend.nx = nx;
                sBA.pend.pos = pos;
                sBA.pend.waited = 0;
            }
            psndSFX_pit(psndSFXOn_3D(kSound[type], &pos), 0);
            return EVT_RETURN_DONE;
        }
        signUp(type, scale, slot, nx, pos);
    }
    psndSFX_pit(psndSFXOn_3D(kSound[type], &pos), 0);
    return EVT_RETURN_DONE;
}

/* baRatingOff: the rating signs up now go (Leapfrog: before the next stomp, whose vaulter and cue flew straight
 * through it, r62_ta2e) */
USER_FUNC(baRatingOff) {
    int i;
    (void)event;
    (void)isFirstCall;
    sBA.pend.on = 0;
    for (i = 0; i < 2; i++) {
        EffectEntry* eff = effNameToPtr(kSignNames[i]);
        if (eff != NULL) {
            ratingKill(eff);
        }
    }
    return EVT_RETURN_DONE;
}

/* baRatingFade: the move is over: the signs up start their own fade now, a word still coming in skips to it (cut
 * off, Encore's GREAT vanished with no exit, r64_ta2bros; held through the walk home it read as an idle tail,
 * Pinwheel r62_ta2g) */
USER_FUNC(baRatingFade) {
    static const f32 kFade[5] = {32.0f, 32.0f, 35.0f, 45.0f, 48.0f}; /* (eff_nice.c's US fade starts, by sign) */
    int i;
    (void)event;
    (void)isFirstCall;
    for (i = 0; i < 2; i++) {
        EffectEntry* eff = effNameToPtr(kSignNames[i]);
        NiceEffectWork* w = eff != NULL ? (NiceEffectWork*)eff->userdata : NULL;
        AnimationPose* pose;
        if (w == NULL || w->poseId == -1 || w->type < 0 || w->type > 4) {
            continue;
        }
        pose = animPoseGetAnimPosePtr(w->poseId);
        if (pose != NULL && pose->localFrame < kFade[w->type]) {
            pose->localFrame = kFade[w->type];
        }
    }
    return EVT_RETURN_DONE;
}

/* baFinale(n): 1 the move ends on a finale rating of its own (the others stop at WONDERFUL); 2 the next rating is
 * it: EXCELLENT, bigger, when every beat was good */
USER_FUNC(baFinale) {
    (void)isFirstCall;
    sBA.finale = (int)evtGetValue(event, event->args[0]);
    return EVT_RETURN_DONE;
}

/* baRampSlow: the ratings climb a step every two shown (Pinwheel) */
USER_FUNC(baRampSlow) {
    (void)event;
    (void)isFirstCall;
    sBA.rampSlow = 1;
    return EVT_RETURN_DONE;
}

/* baRatingSide(on): ba_strike's ratings beside the enemy, on his far side, level with him (Pinwheel: over him they
 * sat in the next spinner's arc, GREAT over Mario's spin, r62_ta2d) */
/* baFrameNote(x, z): ba_frame_cam's middle and distance, for baRatingSide 3's slot */
USER_FUNC(baFrameNote) {
    (void)isFirstCall;
    sBA.frameX = (int)evtGetValue(event, event->args[0]);
    sBA.frameZ = (int)evtGetValue(event, event->args[1]);
    sBA.keep = 0; /* (a framed shot frames what it means to; baKeep after it adds a foe) */
    /* (the picture ba_frame_cam glides to: its eye and aim, as its evt_btl_camera_set_moveto) */
    sBA.camEye.x = (f32)sBA.frameX;
    sBA.camEye.y = 110.0f;
    sBA.camEye.z = (f32)sBA.frameZ;
    sBA.camAt.x = (f32)sBA.frameX;
    sBA.camAt.y = 60.0f;
    sBA.camAt.z = 0.0f;
    sBA.camFov = 25.0f;
    sBA.camNoted = 1;
    return EVT_RETURN_DONE;
}

/* baCamNote: the live camera for baRatingSide 3's slot (Leapfrog's one homing camera, no ba_frame_cam: over the foe
 * its finisher EXCELLENT sat across Mario and the dust with the "4" star on it, r62_ta2f2). Called while the camera
 * is steady (before the finisher's punch-in). Its aim and pos.z - at.z in ba_frame_cam's formula put every rating
 * above the picture (r62_ta2f3: the homing eye sits higher, tilted), so the slot is projected through the view. */
/* baCamLive: a homing camera from here on: ratings follow the live picture, not the last noted frame */
USER_FUNC(baCamLive) {
    (void)event;
    (void)isFirstCall;
    sBA.camNoted = 0;
    return EVT_RETURN_DONE;
}

USER_FUNC(baCamNote) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    (void)event;
    (void)isFirstCall;
    if (cam != NULL) {
        sBA.camEye = cam->cameraPos;
        sBA.camAt = cam->cameraAt;
        sBA.camFov = cam->fovY > 1.0f ? cam->fovY : 25.0f;
        sBA.camNoted = 1;
    }
    return EVT_RETURN_DONE;
}

/* --- The duo moves' ratings and Stylish, the Bros. Attacks' way (duo_pc.c) --- */

/* portTeamRating(type, slot): a duo half's rating (the game's ACSuccessEffect types 0-6) in its own slot at the top
 * of the live picture, slot 0 the middle and 1 the right, under the valance and inside the edges, the damage
 * stars below both (at the foe both halves' words sat on one spot, the stars on their letters, r62_ta2b4) */
/* a duo word up now under a free name, at the top middle of the live picture */
static void duoSignUp(int type) {
    RatingView v;
    EffectEntry* eff;
    Vec pos;
    f32 h, scale, lofs, tall;
    const int noted = sBA.camNoted;
    const int at = effNameToPtr(kDuoNames[0]) == NULL ? 0 : 1;
    if (effNameToPtr(kDuoNames[at]) != NULL) {
        return;
    }
    scale = kScale[type];
    h = signHalf(type, scale, &lofs, &tall);
    sBA.camNoted = 0; /* (the live picture: no Bros. Attack's frame) */
    if (!ratingView(&v) || !viewUnproject(&v, 0.0f, VIEW_SLOT + 0.06f, &pos.x, &pos.y)) {
        sBA.camNoted = noted;
        return;
    }
    pos.z = 0.0f;
    viewKeep(&pos, h * 1.04f, tall);
    sBA.camNoted = noted;
    eff = effNiceEntry(kSign[type], pos.x - h - lofs, pos.y, pos.z);
    if (eff != NULL) {
        effSetName(eff, kDuoNames[at]);
        ((NiceEffectWork*)eff->userdata)->overallScale = scale;
        memset(&sDuoSign[at], 0, sizeof(sDuoSign[at]));
        sDuoSign[at].born = sLayFrame;
    }
}

void portTeamRating(int type, int slot) {
    Vec pos;
    BattleUnit* m;
    if (type < 0 || type > 6) {
        return;
    }
    (void)slot;
    /* (one word at a time, the second half's once the first's has read and bowed out (signsTick): both halves' words
     * up at once, the newer under the older, sat on Mario and the partner with the stars on them, r67_ta2b7) */
    if (effNameToPtr(kDuoNames[0]) != NULL || effNameToPtr(kDuoNames[1]) != NULL) {
        if (!(sDuoPend.on && sDuoPend.type > type)) {
            sDuoPend.on = 1;
            sDuoPend.type = type;
            sDuoPend.waited = 0;
        }
    } else {
        duoSignUp(type);
    }
    m = _battleWorkPointer != NULL ? BattleGetMarioPtr(_battleWorkPointer) : NULL;
    pos.x = m != NULL ? m->position.x : 0.0f;
    pos.y = 60.0f;
    pos.z = 0.0f;
    psndSFX_pit(psndSFXOn_3D(kSound[type], &pos), 0);
}

/* portTeamStylish(x, y, z): "Stylish!" popping in whole at that spot, as baStylish's (the game's letters scattered
 * along the foes' row one by one, dizzy_smash/slap_smash r62_ta2b4) */
void portTeamStylish(f32 x, f32 y, f32 z) {
    EffectEntry* eff = effNameToPtr("ba_stylish");
    NiceEffectWork* w;
    f32 half;
    int i;
    if (eff == NULL) {
        eff = effNiceEntry(7, x, y, z);
        if (eff == NULL) {
            return;
        }
        effSetName(eff, "ba_stylish");
    }
    w = (NiceEffectWork*)eff->userdata;
    w->overallScale = 0.75f; /* (again: a word caught shrinking away pops back whole) */
    half = 6.0f * (f32)eff->count * w->overallScale;
    x = slideIn(x, y, z, half + 12.0f) - half;
    w->position.x = x;
    w->position.y = y;
    w->position.z = z;
    for (i = 1; i < eff->count; i++) {
        w[i].state = 5;
        w[i].timer = 14;
        w[i].position.x = intplGetValue(8, i * 4, i * 12, 14, 30);
        w[i].scaleX = intplGetValue(12, 0.2f, 1.0f, 14, 30);
        w[i].scaleY = intplGetValue(12, 1.5f, 1.0f, 14, 30);
        w[i].scaleZ = 1.0f;
    }
    psndSFXOn("SFX_SYSTEM_ACROBAT1");
}

/* portTeamStylishTick(end): each frame while a duo move runs: its "Stylish!" shrinks away rather than stretching
 * into stripes (stylishExit); end: what's left of it goes */
void portTeamStylishTick(int end) {
    stylishExit(end);
    if (end) {
        memset(sDuoSign, 0, sizeof(sDuoSign));
        memset(&sDuoPend, 0, sizeof(sDuoPend));
    }
    if (!end && !portConsoleAccurate()) {
        signsTick(1);
        stylishTick(1);
        starsTick(1);
        sLayFrame++;
    }
}

/* baHomeInView(out): both brothers' home spots and where they stand are inside the live picture (the walk home
 * stays in it): Fault's miss left Luigi walking off the left edge in the line shot, r62_ta2f3 */
USER_FUNC(baHomeInView) {
    BattleWork* wp = _battleWorkPointer;
    const int ids[2] = {sBA.mario, sBA.luigi};
    RatingView v;
    int i, in = 1;
    f32 nx, ny;
    (void)isFirstCall;
    sBA.camNoted = 0; /* (the live picture) */
    if (ratingView(&v)) {
        for (i = 0; i < 2; i++) {
            BattleUnit* u = BattleGetUnitPtr(wp, ids[i]);
            if (u == NULL) {
                continue;
            }
            if (!viewProject(&v, u->homePosition.x, u->homePosition.y + 20.0f, u->homePosition.z, &nx, &ny) ||
                nx < -0.85f || nx > 0.85f) {
                in = 0;
            }
            if (!viewProject(&v, u->position.x, u->position.y + 20.0f, u->position.z, &nx, &ny) || nx < -0.85f ||
                nx > 0.85f) {
                in = 0;
            }
        }
    }
    evtSetValue(event, event->args[0], in);
    return EVT_RETURN_DONE;
}

USER_FUNC(baRatingSide) {
    (void)isFirstCall;
    sBA.ratingSide = (int)evtGetValue(event, event->args[0]);
    return EVT_RETURN_DONE;
}

/* baRatingSpot(unit, part, out x, out y, out z): where ba_strike's rating goes for that enemy (baRating adds 50):
 * over the damage star, or beside him (baRatingSide) */
/* baRatingSide 3/4's fixed slot: the top of the last ba_frame_cam's picture, its middle (3) or its right half (4:
 * Piggyback's rider springs over the middle). The battle camera sees ~0.225 x its distance above its aim (60) and
 * ~0.3 x to each side in 4:3; baRating adds 50 */
static void slotSpot(f32* x, f32* y, f32* z) {
    RatingView v;
    /* (across: 3 the middle, 4 the right half (Piggyback's rider springs over the middle), 5 the left (Fault's quake
     * EXCELLENT over the foes had their three "5" stars rise onto its letters, r62_ta2f2); its bottom halfway up the
     * sky, baRating's viewKeep brings its top under the valance) */
    f32 nx = sBA.ratingSide == 4 ? 0.35f : sBA.ratingSide == 5 ? -0.45f : 0.0f;
    if (!ratingView(&v) || !viewUnproject(&v, nx, VIEW_SLOT, x, y)) {
        *x = (f32)sBA.frameX;
        *y = 60.0f + 0.225f * (f32)sBA.frameZ - 60.0f;
    }
    *y -= 50.0f; /* (baRating adds 50) */
    sBA.slotNext = 1; /* (baRating re-places it each frame at nx in the live picture) */
    sBA.slotNx = nx;
    *z = 0.0f;
    sBA.ratingDir = 0;
}

USER_FUNC(baRatingSpot) {
    EvtWord* args = event->args;
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u = unitOf(event, args[0]);
    BattleUnit* m;
    BattleUnitPart* part;
    f32 x = 0.0f, y = 0.0f, z = 0.0f;
    (void)isFirstCall;
    if (u != NULL) {
        part = BattleGetUnitPartsPtr(u->unitId, (s32)evtGetValue(event, args[1]));
        if (part != NULL) {
            BtlUnit_GetHitPos(u, part, &x, &y, &z);
        } else {
            BtlUnit_GetPos(u, &x, &y, &z);
        }
    }
    if (sBA.ratingSide >= 3) {
        /* (one fixed slot, top middle of the line's frame, above the spinners' arcs and the stars: beside the foe
         * the GREAT sat on Luigi and the "1" star, WONDERFUL over Mario, the star on EXCELLENT, r62_ta2g2) */
        slotSpot(&x, &y, &z);
    } else if (sBA.ratingSide) {
        m = BattleGetUnitPtr(wp, sBA.mario);
        sBA.ratingDir = (m != NULL && m->position.x > x) ? -1 : 1;
        x += (f32)sBA.ratingDir * 46.0f;
        y -= 34.0f;
    } else {
        y += 16.0f; /* (over the damage star, not under it: r62_ta2c) */
    }
    evtSetValue(event, args[2], (s32)x);
    evtSetValue(event, args[3], (s32)y);
    evtSetValue(event, args[4], (s32)z);
    return EVT_RETURN_DONE;
}

/* baPrizeSpot(unit, out x, y, z): ba_prize_here's rating spot: over the brother, or (baRatingSide 1) behind him,
 * low, or (baRatingSide 2) in front of the pair (Piggyback's GREAT sat over the carrier as his brother landed on him, r62_ta2d) */
USER_FUNC(baPrizeSpot) {
    EvtWord* args = event->args;
    BattleUnit* u = unitOf(event, args[0]);
    f32 x = 0.0f, y = 0.0f, z = 0.0f;
    (void)isFirstCall;
    if (u != NULL) {
        BtlUnit_GetPos(u, &x, &y, &z);
    }
    if (sBA.ratingSide >= 3) { /* (before any framed shot too: Catapult's swing GOOD behind the launcher sat low on the
                                * left curtain, r64_ta2bros) */
        slotSpot(&x, &y, &z); /* (Piggyback's hoist GOOD behind the carrier slid off the left edge, r62_ta2g2) */
    } else if (sBA.ratingSide == 2) {
        /* (in front of the pair, toward the enemies, head high: Fault's slam ratings over the slammer sat on his
         * brother's cue, r62_ta2f) */
        BattleWork* wp = _battleWorkPointer;
        BattleUnit* m = BattleGetUnitPtr(wp, sBA.mario);
        BattleUnit* l = BattleGetUnitPtr(wp, sBA.luigi);
        if (m != NULL && m->position.x > x) {
            x = m->position.x;
        }
        if (l != NULL && l->position.x > x) {
            x = l->position.x;
        }
        x += 30.0f;
        y += 20.0f;
        sBA.ratingDir = 1;
    } else if (sBA.ratingSide) {
        x -= 30.0f; /* (the brothers' side is the left) */
        y += 10.0f;
        sBA.ratingDir = -1;
    } else {
        y += 30.0f;
    }
    evtSetValue(event, args[1], (s32)x);
    evtSetValue(event, args[2], (s32)y);
    evtSetValue(event, args[3], (s32)z);
    return EVT_RETURN_DONE;
}

/* baFlower(on): Ember Fan's Fire Flower in both brothers' hands (the item's own icon over the raised hands, as an
 * item's use shows it: BTL_POSE_ITEM_USE alone holds up nothing, r62_ta2c) */
USER_FUNC(baFlower) {
    (void)isFirstCall;
    sBA.flower = (int)evtGetValue(event, event->args[0]);
    return EVT_RETURN_DONE;
}

/* baMashOn(out): the mash still takes presses */
USER_FUNC(baMashOn) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], sBA.active && sBA.beat[0].armed && sBA.beat[0].kind == BEAT_MASH &&
                                           !sBA.beat[0].judged);
    return EVT_RETURN_DONE;
}

/* baWaitWalks: until neither brother walks in a sibling (baWaitIdle without the running move) */
USER_FUNC(baWaitWalks) {
    (void)event;
    (void)isFirstCall;
    return sBA.busy[0] || sBA.busy[1] ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

/* --- The command --- */

static u32 buttonsOf(int pad, int held) {
    return held ? gp->button[pad] : gp->buttonNew[pad];
}

/* the button slot s presses with: one player A for Mario, B for Luigi; two players each their own A */
static u32 buttonFor(int s) {
    return sBA.one && s == 1 ? PAD_BUTTON_B : PAD_BUTTON_A;
}

/* the controller of this computer a beat's rumble and a test's press cue (portPressCue) go to: its pad, or online this
 * computer's own (the first: the place's pad is only the battle's read of it, ssBattleApplyPad; a guest's beats
 * rumbled no controller and cued a press on a controller the test never pressed) */
static int localPad(int s) {
    return sBA.shared[s] ? 0 : sBA.beat[s].pad;
}

static int pressed(int s, int held) {
    return (buttonsOf(sBA.beat[s].pad, held) & buttonFor(s)) != 0;
}

/* a charge held: his button, or the stick (one player: left Mario, right Luigi; two: either way) */
static int holding(int s) {
    const int x = gp->stickX[sBA.beat[s].pad];
    if (pressed(s, 1)) {
        return 1;
    }
    if (sBA.one) {
        return s == 0 ? x < -40 : x > 40;
    }
    return x < -40 || x > 40;
}

/* a beat judged: the dojo's verdict (frames from the window's first for a timed press) */
static void judged(int s, int noPress) {
    const Beat* b = &sBA.beat[s];
    const char button = (char)(buttonFor(s) == PAD_BUTTON_B ? 'B' : 'A');
    if (b->automatic) {
        return;
    }
    if (b->kind == BEAT_TIMED || b->kind == BEAT_STYLISH) {
        portDojoTeamJudged(1, b->window + b->late + 1, noPress ? -99 : b->pressedAt - (b->mark - b->window), button,
                           b->result);
    } else {
        portDojoTeamJudged(0, 0, 0, button, b->result);
    }
}

/* a shared online battle's mash (slot s's beat, both brothers' presses into one meter): each game counts its own
 * player's presses (its brother's button on its own controller: A, or one player's A and B) over its own frames and
 * sends the count as the mash ends there; another game's brother's count is taken. Every game adds the same counts
 * up, so the meter's result is the same on every screen; the move waits for the counts (baWaitMash). One that never
 * comes (the player gone, or lost a few seconds after the mash ended here): none (portStateSyncBattleDuoLate). The
 * other player's brother pumps in time meanwhile, as an automatic mash's do (his presses are on his own screen).
 * (Before 0.7.0 a duo move's mash on another screen took that game's result whole: this player's presses counted
 * for nothing there, and that game's never saw them) */
static void judgeMashOnline(int s) {
    Beat* b = &sBA.beat[s];
    BattleWork* wp = _battleWorkPointer;
    const int t = b->mark, f = sBA.frame;
    int i, in = 1, total = 0, here = 0;
    for (i = 0; i < 2; i++) {
        const int key = i ? b->k2 : b->k;
        if (sBA.remote[i]) {
            if (!sBA.mashIn[i]) {
                BattleUnit* u = BattleGetUnitPtr(wp, i ? sBA.luigi : sBA.mario);
                int result = 0, at = -1, count = 0;
                int r = portStateSyncBattleDuoTake(u, key, &result, &at, &count);
                if (f < t && (f - b->start + 4 * i) % 8 == 0) {
                    sBA.pump[i]++; /* (his hops in time: his own presses are on his own screen) */
                }
                if (r == 0 && f >= t && portStateSyncBattleDuoLate(u, key)) {
                    r = -1;
                }
                if (r != 0) {
                    sBA.mashIn[i] = 1;
                    sBA.mashOwn[i] = r > 0 && count > 0 ? count : 0;
                }
            }
        } else {
            here = 1;
            if (!sBA.mashSent[i]) {
                const int pad = sBA.sharedPad[i];
                const u32 button = buttonFor(i);
                const int p = (gp->buttonNew[pad] & button) != 0;
                if (portPressCueWanted()) {
                    portPressCue(0, button == PAD_BUTTON_B ? PORT_PRESS_CUE_START_B : PORT_PRESS_CUE_START, 0);
                }
                sBA.pump[i] += p;
                /* (one controller and one button for both: each press counted once) */
                if (!(i == 1 && !sBA.remote[0] && sBA.sharedPad[0] == pad && buttonFor(0) == button)) {
                    sBA.mashOwn[i] += p; /* (Controls' "Hold instead of mashing" is the input's: presses) */
                }
                if (f >= t) {
                    sBA.mashSent[i] = 1;
                    portStateSyncBattleDuoPut(key, 0, -1, sBA.mashOwn[i]);
                }
            }
            if (sBA.mashSent[i] && !sBA.mashIn[i]) {
                /* (player 1's game's verdict on this game's count: the one every screen adds, settled's) */
                int result = 0, at = -1, count = 0;
                const int r = portStateSyncBattleDuoVerdict(BattleGetUnitPtr(wp, i ? sBA.luigi : sBA.mario), key,
                                                            &result, &at, &count);
                if (r != 0) {
                    sBA.mashIn[i] = 1;
                    if (r > 0) {
                        sBA.mashOwn[i] = count > 0 ? count : 0;
                    }
                }
            }
        }
        in &= sBA.mashIn[i];
        total += sBA.mashOwn[i];
    }
    b->presses = total; /* (the meter: this game's presses as they come, everyone's once all are in) */
    if (!in) {
        return;
    }
    b->judged = 1;
    b->result = b->presses >= MASH_PERFECT * (assist() == 1 ? 2 : 3) / 3 ? 2
                : b->presses >= MASH_GOOD * (assist() == 1 ? 2 : 3) / 3  ? 1
                                                                         : 0;
    b->pressedAt = f;
    b->shownTill = f + 20;
    if (here) {
        judged(s, 0); /* (the dojo's verdict: on the screens of the players who mashed) */
    }
}

static void judge(int s) {
    Beat* b = &sBA.beat[s];
    const int t = b->mark, f = sBA.frame;
    int d;
    if (!b->armed || b->judged) {
        return;
    }
    if (sBA.remote[s] && b->kind != BEAT_MASH) {
        /* another game's player's beat (a Bros. Attack's brother or a duo move's half played on another screen):
         * its result once it's here (the move waits for it, baWaitJudged, baWaitTogether: no beat goes on before
         * its result is in, so every screen plays the same beats to the same outcome); none coming (the player
         * gone), or none a few seconds after its window closed here (lost): a miss on every screen
         * (portStateSyncBattleDuoLate), never a wait for ever. (A mash is both players': judgeMashOnline) */
        BattleUnit* u = BattleGetUnitPtr(_battleWorkPointer, s ? sBA.luigi : sBA.mario);
        int result = 0, at = -1, count = 0;
        int r = portStateSyncBattleDuoTake(u, b->k, &result, &at, &count);
        if (r == 0 && f > t + b->late && portStateSyncBattleDuoLate(u, b->k)) {
            r = -1;
        }
        if (r != 0) {
            b->judged = 1;
            b->result = r > 0 ? result : 0;
            b->pressedAt = r > 0 ? at : -1;
            b->presses = r > 0 ? count : 0;
            b->shownTill = f + 12;
        }
        return;
    }
    if (b->automatic) {
        if (b->kind == BEAT_MASH && f < t && (f - b->start) % 8 == 0) {
            sBA.pump[((f - b->start) / 8) & 1]++; /* (the brothers pump in turn as if pressed) */
        }
        if (f >= t) {
            b->judged = 1;
            b->result = 2;
            b->pressedAt = f;
            b->shownTill = f + 12;
        }
        return;
    }
    switch (b->kind) {
        case BEAT_MASH: {
            if (sBA.remote[0] || sBA.remote[1] || sBA.shared[0] || sBA.shared[1]) {
                judgeMashOnline(s);
                return;
            }
            const int p = sBA.one ? ((gp->buttonNew[0] & PAD_BUTTON_A) != 0) + ((gp->buttonNew[0] & PAD_BUTTON_B) != 0)
                                  : ((gp->buttonNew[0] & PAD_BUTTON_A) != 0) + ((gp->buttonNew[1] & PAD_BUTTON_A) != 0);
            if (portPressCueWanted()) {
                portPressCue(0, PORT_PRESS_CUE_START, 0);
                if (!sBA.one) {
                    portPressCue(1, PORT_PRESS_CUE_START, 0);
                } else if (sBA.duo) {
                    portPressCue(0, PORT_PRESS_CUE_START_B, 0); /* (a duo move's partner mashes on B: @acbstart) */
                }
            }
            b->presses += p; /* (Controls' "Hold instead of mashing" is the input's: a hold arrives as presses) */
            /* (each brother pumps for his own presses: one player A Mario, B Luigi; two players each their A) */
            sBA.pump[0] += (gp->buttonNew[0] & PAD_BUTTON_A) != 0;
            sBA.pump[1] += sBA.one ? (gp->buttonNew[0] & PAD_BUTTON_B) != 0 : (gp->buttonNew[1] & PAD_BUTTON_A) != 0;
            if (f >= t) {
                b->judged = 1;
                b->result = b->presses >= MASH_PERFECT * (assist() == 1 ? 2 : 3) / 3 ? 2
                            : b->presses >= MASH_GOOD * (assist() == 1 ? 2 : 3) / 3  ? 1
                                                                                     : 0;
                b->shownTill = f + 20;
                judged(s, 0);
            }
            return;
        }
        case BEAT_HOLD:
            if (portPressCueWanted()) {
                portPressCue(localPad(s), f >= t && f <= t + b->window ? PORT_PRESS_CUE_ZONE : PORT_PRESS_CUE_START, 0);
            }
            if (f == t && gPortHapticsCue != NULL) {
                gPortHapticsCue(localPad(s), PORT_HAPTICS_ZONE); /* the meter is full: let go now (feel only) */
            }
            if (holding(s)) {
                if (b->heldFrom < 0) {
                    b->heldFrom = f;
                }
                if (f > t + b->window) {
                    b->judged = 1; /* held too long */
                    b->result = 0;
                    b->pressedAt = f;
                    b->shownTill = f + 12;
                    judged(s, 0);
                }
                return;
            }
            if (b->heldFrom >= 0) {
                /* let go: in the window after the meter fills (a few frames right at it: just right) */
                b->judged = 1;
                b->pressedAt = f;
                b->result = f < t ? 0 : f - t <= b->perfect ? 2 : f - t <= b->window ? 1 : 0;
                b->shownTill = f + 12;
                judged(s, 0);
                return;
            }
            if (f > t + b->window) {
                b->judged = 1; /* never held */
                b->result = 0;
                b->shownTill = f;
                judged(s, 1);
            }
            return;
        default:
            break;
    }
    /* a timed or Stylish press */
    if (portPressCueWanted()) {
        /* a test's timed press (input_pc.c); a duo move's partner beat, one player's, is B's (@acb, as before) */
        portPressCue(localPad(s), sBA.duo && sBA.one && s == 1 ? PORT_PRESS_CUE_AC_B : PORT_PRESS_CUE_AC, t - f);
    }
    if (f == t - b->window && gPortHapticsCue != NULL) {
        gPortHapticsCue(localPad(s), PORT_HAPTICS_ATTACK); /* the window opens (feel only) */
    }
    /* (a press in the first frames after the beat is armed belongs to the beat before: one player pressing A and B
     * together for his brother's stomp locked this one out as early, its cue gone, Leapfrog's 4th, r62_ta2e) */
    if (pressed(s, 0) && f >= t - b->window - EARLY && (f - b->start >= ARM_GRACE || f >= t - b->window)) {
        b->judged = 1;
        b->pressedAt = f;
        d = f - t < 0 ? t - f : f - t;
        b->result = f < t - b->window ? 0 : d <= b->perfect ? 2 : f <= t + b->late ? 1 : 0;
        b->shownTill = (f > t ? f : t) + 12;
        judged(s, 0);
        return;
    }
    if (f > t + b->late) {
        b->judged = 1; /* not pressed in time */
        b->result = 0;
        b->shownTill = f;
        judged(s, 1);
    }
}

/* the squash and stretch easing back over 8 frames (smoothstep), on the scale the move began with */
static void squashFrame(void) {
    BattleWork* wp = _battleWorkPointer;
    int s;
    for (s = 0; s < 2; s++) {
        BattleUnit* u;
        int age;
        f32 k;
        if (sBA.squashAt[s] < 0 || (u = BattleGetUnitPtr(wp, s ? sBA.luigi : sBA.mario)) == NULL) {
            continue;
        }
        age = sBA.frame - sBA.squashAt[s];
        if (age >= 8) {
            u->scale = sBA.scale0[s];
            continue;
        }
        k = 1.0f - (f32)age / 8.0f;
        k = k * k * (3.0f - 2.0f * k);
        u->scale.x = sBA.scale0[s].x * (1.0f + (sBA.squashX[s] - 1.0f) * k);
        u->scale.y = sBA.scale0[s].y * (1.0f + (sBA.squashY[s] - 1.0f) * k);
        u->scale.z = sBA.scale0[s].z * (1.0f + (sBA.squashX[s] - 1.0f) * k);
    }
}

/* each brother's cue over his head as his beat comes: his button growing to the mark and flashing in the
 * window; a charge's meter filling to the mark; a mash's meter between the two; two players: the player's tag */
static void beatDisp(CameraId camId, void* param) {
    portInterpHold(&sBA, sizeof(sBA)); /* frame rates above 60: the beats as the game frame shown has them */
    const u32 seed = portRandState();
    BattleWork* wp = _battleWorkPointer;
    int slot;
    (void)camId;
    (void)param;
    if (!sBA.active || wp == NULL) {
        return;
    }
    if (sBA.flower) {
        for (slot = 0; slot < 2; slot++) {
            BattleUnit* u = BattleGetUnitPtr(wp, slot ? sBA.luigi : sBA.mario);
            Vec world, pos;
            if (u == NULL) {
                continue;
            }
            world = u->position;
            world.y += (f32)u->height + 4.0f; /* (over the raised hands) */
            btlGetScreenPoint(&world, &pos);
            pos.z = 0.0f;
            iconDispGx(&pos, ICON_DISP_2D, (u16)itemDataTable[ITEM_FIRE_FLOWER].icon_id, 0.9f);
        }
    }
    for (slot = 0; slot < 2; slot++) {
        const Beat* b = &sBA.beat[slot];
        BattleUnit* u = BattleGetUnitPtr(wp, slot ? sBA.luigi : sBA.mario);
        const int lead = b->mark - sBA.frame;
        const s32 button = (s32)buttonFor(slot);
        Vec world, pos;
        f32 scale;
        int down;
        if (u == NULL || (!b->armed && sBA.frame >= b->shownTill) || (b->kind != BEAT_HOLD && lead > SHOW) ||
            (b->judged && b->result == 0 && b->kind != BEAT_MASH)) {
            continue;
        }
        world = u->position;
        world.y += (f32)u->height + 14.0f;
        btlGetScreenPoint(&world, &pos);
        pos.z = 0.0f;
        if (b->kind == BEAT_MASH) {
            /* (the mash's meter between the brothers, both buttons over it) */
            BattleUnit* o = BattleGetUnitPtr(wp, sBA.luigi);
            Vec w2, p2;
            f32 fill = (f32)b->presses / (f32)(MASH_PERFECT * (assist() == 1 ? 2 : 3) / 3);
            if (o != NULL) {
                w2 = o->position;
                w2.y += (f32)o->height + 14.0f;
                btlGetScreenPoint(&w2, &p2);
                pos.x = (pos.x + p2.x) * 0.5f;
                pos.y = pos.y > p2.y ? pos.y : p2.y;
            }
            portUiBar(pos.x - 40.0f, pos.y + 34.0f, 80.0f, fill > 1.0f ? 1.0f : fill,
                      b->judged ? (b->result >= 1 ? 0x30C040FFu : 0xC03030FFu) : 0xF0A020FFu, 3, 1.0f);
            down = (sBA.frame & 4) != 0;
            if (sBA.one) {
                /* (A and B side by side, each its own width apart: a keyboard's wide keycaps, SPC and E, overlapped
                 * at a fixed step) */
                u16 iw = 0, ih = 0;
                Vec pa = pos, pb = pos;
                f32 half;
                iconGetWidthHight(&iw, &ih, (s32)BattleACGetButtonIcon(PAD_BUTTON_A, 0));
                half = ((iw > 0 ? (f32)iw : 32.0f) * 0.8f + 6.0f) * 0.5f;
                pa.x -= half;
                pb.x += half;
                iconDispGx(&pa, ICON_DISP_2D, BattleACGetButtonIcon(PAD_BUTTON_A, down), 0.8f);
                iconDispGx(&pb, ICON_DISP_2D, BattleACGetButtonIcon(PAD_BUTTON_B, !down), 0.8f);
            } else {
                iconDispGx(&pos, ICON_DISP_2D, BattleACGetButtonIcon(PAD_BUTTON_A, down), 0.8f);
            }
            break; /* (one meter for both) */
        }
        if (b->kind == BEAT_HOLD) {
            const int span = b->mark - b->start > 0 ? b->mark - b->start : 1;
            const int from = b->heldFrom >= 0 ? b->heldFrom : sBA.frame;
            f32 fill = b->heldFrom >= 0 ? (f32)(sBA.frame - from) / (f32)(b->mark - from > 0 ? b->mark - from : 1) : 0;
            (void)span;
            if (b->judged) {
                fill = b->result >= 1 ? 1.0f : fill;
            }
            portUiBar(pos.x - 30.0f, pos.y + 34.0f, 60.0f, fill > 1.0f ? 1.0f : fill,
                      sBA.frame >= b->mark && !b->judged ? ((sBA.frame & 4) ? 0xFFF060FFu : 0x30C040FFu)
                                                         : 0xF0A020FFu,
                      3, 1.0f);
            down = b->heldFrom >= 0 && !b->judged;
            scale = 1.0f;
        } else if (b->judged) {
            down = 1;
            scale = 1.0f;
        } else if (lead > b->window) {
            down = 0;
            scale = 0.7f + 0.5f * (f32)(lead - b->window) / (f32)SHOW;
        } else {
            down = (sBA.frame & 2) != 0 || pressed(slot, 1);
            scale = 1.0f;
        }
        iconDispGx(&pos, ICON_DISP_2D, BattleACGetButtonIcon(button, down), scale);
        if (!sBA.one) {
            const unsigned v = portPlayerColour(slot); /* (the players' colours, port/players.h) */
            FontDrawStart_alpha(0xFF);
            FontDrawEdge();
            FontDrawColor((GXColor){(u8)(v >> 24), (u8)(v >> 16), (u8)(v >> 8), 0xFF});
            FontDrawScale(0.7f * portUiGameScaleK(0.7f, 0.95f)); /* (Large text: text_scale.h) */
            FontDrawString(pos.x + 16.0f, pos.y + 10.0f, slot ? "2P" : "1P");
        }
    }
    portRandSetState(seed);
}

int portTeamAttackTakesPresses(int* one) {
    if (portBrosAttacksActive()) {
        if (one != NULL) {
            *one = sBA.one;
        }
        return 1;
    }
    if (portDuoCommandRunning()) {
        if (one != NULL) {
            *one = portDuoOnePlayerNow();
        }
        return 1;
    }
    return 0;
}

/* baTick: the beats judged and drawn and the squashes eased, a frame a call, until the move ends */
USER_FUNC(baTick) {
    (void)event;
    (void)isFirstCall;
    if (!portBrosAttacksActive()) {
        return EVT_RETURN_DONE;
    }
    portBattleSpeedMark(); /* faster battles stay at 1x while the players act */
    judge(0);
    judge(1);
    {
        int s;
        for (s = 0; s < 2; s++) {
            sendOwn(s); /* (a shared online battle: the others take this game's player's result) */
        }
    }
    squashFrame();
    underFrame(0);
    stylishExit(0);
    signsTick(0);
    stylishTick(0);
    starsTick(0);
    sLayFrame++;
    dispEntry(CAMERA_2D, 900.0f, 1, beatDisp, NULL);
    sBA.frame++;
    return EVT_RETURN_BLOCK;
}

/* --- The scripts --- */

/* A hit from LW(11) with weapon LW(13) on the target (LW(3), LW(4)), its press's result LW(10). */
EVT_BEGIN(ba_strike)
    CALL(baAlive, LW(3), LW(0))
    IF_INT_EQUAL(LW(0), 0)
        /* a duo move's other half on a foe its first half felled: it goes on to the next foe its hit reaches, a hop
         * over, so both halves land (each its power, as when the foe outlasts the first: the partner's hit and the
         * duo bonus were lost, coop_duo_local_*, release pass 11-23). A Bros. Attack's chain ends there. */
        CALL(baDuo, LW(0))
        IF_INT_EQUAL(LW(0), 0)
            GOTO(90)
        END_IF
        CALL(baNextFoe, LW(11), LW(3), LW(4), LW(0), LW(13))
        IF_INT_EQUAL(LW(0), 0)
            GOTO(90)
        END_IF
        CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(3), LW(4), 16, LW(0))
        CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(0))
        CALL(baPose, LW(11), TP_JUMP)
        CALL(baSquash, LW(11), SQ_STRETCH)
        CALL(btlevtcmd_SetFallAccel, LW(11), FLOAT(0.69921875f))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_JumpPosition, LW(11), LW(0), LW(1), LW(2), 14, -1)
        CALL(baPose, LW(11), TP_FALL)
        CALL(baSquash, LW(11), SQ_LAND)
    END_IF
    CALL(btlevtcmd_PreCheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_NOT_EQUAL(LW(5), 1)
        IF_INT_EQUAL(LW(5), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(5), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(5), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        CALL(baHitNote, LW(3), LW(5))
        GOTO(90)
    END_IF
    /* (spikes, fire, ice, a shock: the game's counter hurts him and the move ends, baCounter) */
    CALL(baCounter, LW(11), LW(3), LW(4), LW(13), LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(btlevtcmd_CheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(baCounterStop)
        RETURN
    END_IF
    IF_INT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_CheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_NO_STATUS, LW(5))
        CALL(baHitNote, LW(3), 1)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(13), -1)
        GOTO(90)
    END_IF
    CALL(btlevtcmd_CheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    CALL(baHitNote, LW(3), 1)
    CALL(baPrize, LW(6))
    CALL(baRatingSpot, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(baRating, LW(6), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_AudienceDeclareACResult, LW(13), LW(6))
    LABEL(90)
    RETURN
EVT_END()

/* One hit from LW(11) with weapon LW(13) on every enemy it reaches, LW(10) 1 when the presses were good. */
EVT_BEGIN(ba_strike_all)
    CALL(btlevtcmd_GetEnemyBelong, LW(11), LW(0))
    CALL(btlevtcmd_SamplingEnemy, LW(11), LW(0), LW(13))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(90)
    END_IF
    CALL(btlevtcmd_PreCheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT, LW(5))
    SWITCH(LW(5))
        CASE_EQUAL(3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        CASE_EQUAL(6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        CASE_EQUAL(2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        CASE_EQUAL(1)
            IF_INT_EQUAL(LW(10), 0)
                CALL(btlevtcmd_CheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_NO_STATUS, LW(5))
                CALL(baHitNote, LW(3), 1)
            ELSE
                CALL(btlevtcmd_CheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
                CALL(baHitNote, LW(3), 1)
            END_IF
    END_SWITCH
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    WAIT_FRAMES(5)
    GOTO(10)
    LABEL(90)
    IF_INT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(13), -1)
    ELSE
        CALL(baPrize, LW(6))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(13), LW(6))
    END_IF
    RETURN
EVT_END()

/* The good press's rating over the brother LW(11). */
EVT_BEGIN(ba_prize_here)
    CALL(baPrize, LW(6))
    CALL(baPrizeSpot, LW(11), LW(0), LW(1), LW(2))
    CALL(baRating, LW(6), LW(0), LW(1), LW(2))
    RETURN
EVT_END()

/* LW(11) runs to his spot for the move: LW(6) in front of the target (LW(3), LW(4)), LW(7) deeper; faces it. */
EVT_BEGIN(ba_ready)
    CALL(baBusy, LW(11), 1)
    CALL(btlevtcmd_SetMoveSpeed, LW(11), FLOAT(5.0f))
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, LW(11), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), LW(6))
    ADD(LW(2), LW(7))
    CALL(baNotBehindHome, LW(11), LW(0))
    CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(0), LW(2), 1, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(9))
    CALL(btlevtcmd_MovePosition, LW(11), LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(3), LW(4), 16, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(9))
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
    CALL(baBusy, LW(11), 0)
    RETURN
EVT_END()

/* LW(11) hops back off the enemy to his spot (LW(6), LW(7) as ba_ready's). */
EVT_BEGIN(ba_hop_spot)
    CALL(baBusy, LW(11), 1)
    CALL(btlevtcmd_SetFallAccel, LW(11), FLOAT(0.69921875f))
    CALL(baPose, LW(11), TP_JUMP)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, LW(11), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), LW(6))
    ADD(LW(2), LW(7))
    CALL(btlevtcmd_JumpPosition, LW(11), LW(0), LW(1), LW(2), 14, -1) /* (20 before the "tight" bar) */
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
    CALL(baBusy, LW(11), 0)
    RETURN
EVT_END()

/* LW(11) hops back home. */
EVT_BEGIN(ba_hop_home)
    CALL(baBusy, LW(11), 1)
    CALL(btlevtcmd_SetFallAccel, LW(11), FLOAT(0.69921875f))
    CALL(baPose, LW(11), TP_JUMP)
    CALL(btlevtcmd_GetHomePos, LW(11), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpPosition, LW(11), LW(0), LW(1), LW(2), 26, -1)
    CALL(btlevtcmd_SetRotate, LW(11), 0, 0, 0)
    CALL(btlevtcmd_ResetFaceDirection, LW(11))
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
    CALL(baBusy, LW(11), 0)
    RETURN
EVT_END()

/* LW(11) walks home and stands as before. */
EVT_BEGIN(ba_walk_home)
    CALL(baBusy, LW(11), 1)
    CALL(btlevtcmd_SetRotate, LW(11), 0, 0, 0)
    CALL(btlevtcmd_SetRotateOffset, LW(11), 0, 0, 0)
    CALL(btlevtcmd_GetHomePos, LW(11), LW(0), LW(1), LW(2))
    /* (from far down the line he runs: Pinwheel's walk home from the last foe was a 0.55 s tail, r64_ta2bros) */
    CALL(btlevtcmd_GetPos, LW(11), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    SUBTRACT(LW(5), LW(0))
    IF_INT_LESS(LW(5), 0)
        MULTIPLY(LW(5), -1)
    END_IF
    IF_INT_GREATER(LW(5), 110)
        CALL(btlevtcmd_SetMoveSpeed, LW(11), FLOAT(12.0f))
        CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_RUN)
    ELSE
        CALL(btlevtcmd_SetMoveSpeed, LW(11), FLOAT(6.0f))
        CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_WALK)
    END_IF
    CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(0), LW(2), 1, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(9))
    CALL(btlevtcmd_MovePosition, LW(11), LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_ResetFaceDirection, LW(11))
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
    CALL(baBusy, LW(11), 0)
    RETURN
EVT_END()

/* A counter's tidy-up (baCounter), an event of its own: LW(0) the hurt brother, LW(1) the other. Once the hurt
 * one has landed from his hit, both walk home and stand as before. */
EVT_BEGIN(bros_attack_counter_after)
    SET_VALUE(LW(12), LW(0))
    SET_VALUE(LW(13), LW(1))
    CALL(baCounterWait, LW(12))
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_batstage_light_set_player_off)
    IF_INT_NOT_EQUAL(LW(13), LW(12))
        CALL(baBusy, LW(13), 1)
        SET_VALUE(LW(11), LW(13))
        BEGIN_SIBLING_EVENT
            CALL_CHILD(ba_walk_home)
        END_SIBLING_EVENT
    END_IF
    CALL(baBusy, LW(12), 1)
    SET_VALUE(LW(11), LW(12))
    CALL_CHILD(ba_walk_home)
    CALL(baWaitWalks)
    CALL(btlevtcmd_StartWaitEvent, LW(12))
    IF_INT_NOT_EQUAL(LW(13), LW(12))
        CALL(btlevtcmd_StartWaitEvent, LW(13))
    END_IF
    RETURN
EVT_END()

/* LW(11) stomps the target (LW(3), LW(4)), landing LW(6) frames from now. */
EVT_BEGIN(ba_stomp_in)
    CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(3), LW(4), 16, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(9))
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_J_1B"))
    CALL(btlevtcmd_snd_se, LW(11), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 5)
    CALL(btlevtcmd_MarioJumpParam, LW(11), LW(0), LW(1), LW(2), LW(6))
    CALL(btlevtcmd_MarioJumpPosition, LW(11), LW(0), LW(1), LW(2), LW(6), 0, -1)
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_J_1D"))
    RETURN
EVT_END()

/* The finisher's camera: a punch in on the hit, a shake, and back out (a sibling: it never holds the move up). */
EVT_BEGIN(ba_punch)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 3)
    CALL(evt_btl_camera_set_zoom, 0, 120)
    CALL(evt_btl_camera_shake_h, 0, 4, 0, 16, 13)
    WAIT_FRAMES(18)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    RETURN
EVT_END()

/* Leapfrog's finisher camera: a punch IN on the hit from wherever the camera is (relative zoom: ba_punch's set
 * zoom 120 was wider than the run's 220, the picture popped out to the valance, r62_ta2e), a hard shake, and
 * back (a sibling: it never holds the move up). */
EVT_BEGIN(ba_punch_in)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 3)
    CALL(evt_btl_camera_add_zoom, 0, 60)
    CALL(evt_btl_camera_shake_h, 0, 6, 0, 18, 13)
    WAIT_FRAMES(14)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_add_zoom, 0, -60)
    RETURN
EVT_END()

/* A missed beat's stagger: LW(11), once he's done moving, wobbles a moment (the game's own M_N_7). */
EVT_BEGIN(ba_miss)
    CALL(baWaitIdle, LW(11))
    CALL(baPose, LW(11), TP_STAGGER)
    CALL(baSquash, LW(11), SQ_WINDUP)
    WAIT_FRAMES(24)
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
    RETURN
EVT_END()

/* A missed stomp: LW(11) lands hard on the enemy and tumbles off to his spot (LW(6) in front of the target
 * (LW(3), LW(4)), LW(7) deeper), then gets up. */
EVT_BEGIN(ba_tumble)
    CALL(baBusy, LW(11), 1)
    /* (the miss reads at once, as the other moves' misses: the crowd's groan and a puff off him; Catapult's and
     * Piggyback's missed drop showed no miss, r64_ta2bros) */
    CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
    CALL(btlevtcmd_GetPos, LW(11), LW(0), LW(1), LW(2))
    ADD(LW(1), 30)
    CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_snd_se, LW(11), STRING("SFX_VOICE_MARIO_LAND_DAMAGE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baPose, LW(11), TP_HURT)
    CALL(btlevtcmd_SetRotate, LW(11), 0, 0, 0)
    CALL(btlevtcmd_SetRotateOffset, LW(11), 0, 0, 0)
    CALL(btlevtcmd_SetFallAccel, LW(11), FLOAT(0.69921875f))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, LW(11), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), LW(6))
    ADD(LW(2), LW(7))
    CALL(btlevtcmd_JumpPosition, LW(11), LW(0), LW(1), LW(2), 16, -1)
    CALL(baSquash, LW(11), SQ_LAND)
    WAIT_FRAMES(14)
    CALL(baPose, LW(11), TP_GETUP)
    WAIT_FRAMES(12)
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
    CALL(baBusy, LW(11), 0)
    RETURN
EVT_END()

/* A good hit's hit-stop: LW(11) and the target (LW(3), LW(4)) held LW(5) frames, a small shake. */
EVT_BEGIN(ba_hitstop)
    CALL(baFreeze, LW(11), 1, 1)
    CALL(baFreeze, LW(3), LW(4), 1)
    CALL(evt_btl_camera_shake_h, 0, 2, 0, 8, 13)
    WAIT_FRAMES(LW(5))
    CALL(baFreeze, LW(11), 1, 0)
    CALL(baFreeze, LW(3), LW(4), 0)
    RETURN
EVT_END()

/* The camera on LW(11) in motion and the target LW(3), in a step for every two good beats (baZoom). */
EVT_BEGIN(ba_cam)
    CALL(baCamLive)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(11), LW(3))
    CALL(baKeep, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(baZoom, LW(0))
    CALL(evt_btl_camera_set_zoom, 0, LW(0))
    RETURN
EVT_END()

/* LW(11)'s half of the shared victory: a crouch, a hop where he stands, the landing, the victory pose. */
EVT_BEGIN(ba_hop_pose)
    CALL(baBusy, LW(11), 1)
    CALL(btlevtcmd_SetRotate, LW(11), 0, 0, 0)
    CALL(btlevtcmd_ResetFaceDirection, LW(11))
    CALL(baPose, LW(11), TP_CROUCH)
    CALL(baSquash, LW(11), SQ_WINDUP)
    WAIT_FRAMES(5)
    CALL(baSquash, LW(11), SQ_STRETCH)
    CALL(baPose, LW(11), TP_JUMP)
    CALL(btlevtcmd_GetPos, LW(11), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetFallAccel, LW(11), FLOAT(0.8f))
    CALL(btlevtcmd_JumpPosition, LW(11), LW(0), LW(1), LW(2), 16, -1)
    CALL(baSquash, LW(11), SQ_LAND)
    CALL(baPose, LW(11), TP_VICTORY)
    CALL(baBusy, LW(11), 0)
    RETURN
EVT_END()

/* The shared victory of a run with every beat good: both brothers hop together where they stand and hold the
 * victory pose a moment. */
/* A framed shot (the line moves, the quake, Ember's trail): one glide (10 frames, decelerating) to a frame from x
 * LW(5) to x LW(6) (LW(9) the eye's nearest distance), never wider than the stage's default and never past the set
 * at either side (Pinwheel's camera homed on the far foe showed the wing, the wall and the black beyond, r62_ta2d).
 * The battle camera sees ~0.3 x the distance to each side in 4:3 and ~0.39 in 16:9, the set ~295 each side of the
 * middle. Uses LW(0)-LW(2), LW(9). */
EVT_BEGIN(ba_frame_cam)
    SET_VALUE(LW(0), LW(6))
    SUBTRACT(LW(0), LW(5))
    MULTIPLY(LW(0), 17)
    DIVIDE(LW(0), 10)
    ADD(LW(0), 40)
    IF_INT_GREATER(LW(0), LW(9))
        SET_VALUE(LW(9), LW(0))
    END_IF
    IF_INT_GREATER(LW(9), 750)
        SET_VALUE(LW(9), 750)
    END_IF
    SET_VALUE(LW(0), LW(5))
    ADD(LW(0), LW(6))
    DIVIDE(LW(0), 2)
    SET_VALUE(LW(2), LW(9))
    MULTIPLY(LW(2), 39)
    DIVIDE(LW(2), 100)
    SET_VALUE(LW(1), 295)
    SUBTRACT(LW(1), LW(2)) /* (the farthest the middle may go each way) */
    IF_INT_LESS(LW(1), 0)
        SET_VALUE(LW(1), 0)
    END_IF
    IF_INT_GREATER(LW(0), LW(1))
        SET_VALUE(LW(0), LW(1))
    END_IF
    SET_VALUE(LW(2), 0)
    SUBTRACT(LW(2), LW(1))
    IF_INT_LESS(LW(0), LW(2))
        SET_VALUE(LW(0), LW(2))
    END_IF
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(baFrameNote, LW(0), LW(9))
    CALL(evt_btl_camera_set_moveto, 0, LW(0), 110, LW(9), LW(0), 60, 0, 10, 5)
    RETURN
EVT_END()

/* ba_cheer: the shared victory's hop and pose alone, the camera left where it is (Ember Fan: its wide shot holds
 * on the damage stars while the brothers pose in it; ba_victory's cut to them snapped off the stars, r62_ta2d) */
EVT_BEGIN(ba_cheer)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_MARIO_APPEAL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    SET_VALUE(LW(11), LW(15))
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_hop_pose)
    END_SIBLING_EVENT
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_hop_pose)
    CALL(baWaitIdle, -1)
    WAIT_FRAMES(12) /* (the shot already holds on the pose's stage: a shorter hold) */
    RETURN
EVT_END()

EVT_BEGIN(ba_victory)
    CALL(baWaitIdle, -1)
    CALL(baCamLive)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(14), LW(15))
    CALL(baKeep, -1)
    CALL(evt_btl_camera_set_zoom, 0, 220)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_MARIO_APPEAL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    SET_VALUE(LW(11), LW(15))
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_hop_pose)
    END_SIBLING_EVENT
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_hop_pose)
    CALL(baWaitIdle, -1)
    WAIT_FRAMES(18) /* (30 before the "tight" bar: the pose reads in a third of a second) */
    RETURN
EVT_END()

/* ba_home_cam: a frame over both brothers and both home spots (the walk home out of the picture: Luigi off the left
 * edge after Fault's miss, r62_ta2f3). Uses LW(0)-LW(2), LW(5), LW(6), LW(9). */
EVT_BEGIN(ba_home_cam)
    CALL(btlevtcmd_GetHomePos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    SET_VALUE(LW(6), LW(5))
    CALL(btlevtcmd_GetHomePos, LW(15), LW(0), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(14), LW(1), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(15), LW(2), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_LESS(LW(0), LW(5))
        SET_VALUE(LW(5), LW(0))
    END_IF
    IF_INT_GREATER(LW(0), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    IF_INT_LESS(LW(1), LW(5))
        SET_VALUE(LW(5), LW(1))
    END_IF
    IF_INT_GREATER(LW(1), LW(6))
        SET_VALUE(LW(6), LW(1))
    END_IF
    IF_INT_LESS(LW(2), LW(5))
        SET_VALUE(LW(5), LW(2))
    END_IF
    IF_INT_GREATER(LW(2), LW(6))
        SET_VALUE(LW(6), LW(2))
    END_IF
    SUBTRACT(LW(5), 40)
    ADD(LW(6), 40)
    SET_VALUE(LW(9), 540)
    CALL_CHILD(ba_frame_cam)
    RETURN
EVT_END()

/* ba_pose_end: both strike the battle's victory pose where they landed (M_V_2, the fist up; ba_hop_pose's M_V_1
 * didn't read at Leapfrog's distance, "both just stand", r62_ta2f3), the camera left as it is (ba_victory's homing
 * on the pair panned Piggyback's picture past the left curtain into the backstage wall, r62_ta2g4), a short hold. */
EVT_BEGIN(ba_pose_end)
    CALL(baWaitIdle, -1)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_MARIO_APPEAL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
    CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    CALL(btlevtcmd_ResetFaceDirection, LW(14))
    CALL(btlevtcmd_ResetFaceDirection, LW(15))
    CALL(baPose, LW(14), TP_FIST)
    CALL(baPose, LW(15), TP_FIST)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baSquash, LW(15), SQ_LAND)
    WAIT_FRAMES(26) /* (16: the fist up didn't read, Leapfrog and Piggyback r64_ta2bros) */
    RETURN
EVT_END()

/* A mash press's pump: LW(11) crouches and hops where he stands, the Fire Flower up again as he lands. */
EVT_BEGIN(ba_pump)
    CALL(baBusy, LW(11), 1)
    CALL(baPose, LW(11), TP_CROUCH)
    CALL(baSquash, LW(11), SQ_WINDUP)
    WAIT_FRAMES(3)
    CALL(baSquash, LW(11), SQ_STRETCH)
    CALL(baPose, LW(11), TP_JUMP)
    CALL(btlevtcmd_GetPos, LW(11), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetFallAccel, LW(11), FLOAT(1.4f))
    CALL(btlevtcmd_JumpPosition, LW(11), LW(0), LW(1), LW(2), 12, -1) /* (1.4 x 12^2 / 8, 25 high: the 8-frame one,
                                                                        * 11 high, never showed in r62_ta2c) */
    CALL(baSquash, LW(11), SQ_LAND)
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_ITEM_USE)
    CALL(baBusy, LW(11), 0)
    RETURN
EVT_END()

/* BA_JOLT: LW(12) jolts: a small hop where he stands, his pose kept (a slam's ground bounce, a cheer for his
 * brother's pose). Inline (a macro, not a child script): a sibling ends with the script that started it, so it must
 * be the move's own; the move waits for it (baWaitIdle) before it ends. */
#define BA_JOLT                                                                                                        \
    CALL(baBusy, LW(12), 1)                                                                                            \
    BEGIN_SIBLING_EVENT                                                                                                \
        CALL(baSquash, LW(12), SQ_STRETCH)                                                                             \
        CALL(btlevtcmd_GetPos, LW(12), LW(0), LW(1), LW(2))                                                            \
        CALL(btlevtcmd_SetFallAccel, LW(12), FLOAT(1.4f))                                                              \
        CALL(btlevtcmd_JumpPosition, LW(12), LW(0), LW(1), LW(2), 10, -1)                                              \
        CALL(baSquash, LW(12), SQ_LAND)                                                                                \
        CALL(baBusy, LW(12), 0)                                                                                        \
    END_SIBLING_EVENT

/* LW(11) runs a stride (FAULT_STRIDE) forward of his home, toward the enemies, and faces them. */
EVT_BEGIN(ba_step_in)
    CALL(baBusy, LW(11), 1)
    CALL(btlevtcmd_SetMoveSpeed, LW(11), FLOAT(5.0f))
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, LW(11), LW(0), LW(1), LW(2))
    ADD(LW(0), FAULT_STRIDE)
    CALL(btlevtcmd_MovePosition, LW(11), LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_ResetFaceDirection, LW(11))
    CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
    CALL(baBusy, LW(11), 0)
    RETURN
EVT_END()

/* Both brothers to their spots for the move (baSpot), the other in a sibling. */
EVT_BEGIN(ba_both_ready)
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    CALL(baSpot, LW(11), LW(6), LW(7))
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    SET_VALUE(LW(11), LW(14))
    CALL(baSpot, LW(11), LW(6), LW(7))
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

#define LEAP_NEAR 50 /* Leapfrog's two spots in front of the target: the ducker's, the vaulter's */
#define LEAP_FAR 92

/* Leapfrog Stomp: the brothers line up before the enemy; on each beat the one behind dashes, springs off his
 * crouched brother's back and stomps the enemy (his press as he lands), each beat sooner than the last (up to
 * five); a good stomp freezes a moment (the hit-stop), bounces him back to the near spot, crouched: the brother he
 * vaulted, who stood up and hopped back, is the next to vault. A miss: he lands hard and tumbles off. A fifth
 * stomp landed punches in; every beat good: the shared victory. */
EVT_BEGIN(ba_leapfrog)
    CALL(baWeapon, 0, LW(13))
    CALL(baFinale, 1)
    /* the line: the other near the enemy (the first to duck), the one who picked it behind him */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), LEAP_NEAR)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), LEAP_FAR)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* (one camera for the whole run, on the enemy and the line: homing on each beat's vaulter in steps jolted the
     * stage sideways every stomp and threw the ratings from side to side, r62_ta2c) */
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(3), LW(14))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 220)
    /* (every rating in one slot at the top of the picture: over the foe the stars rose into GREAT and WONDERFUL and
     * the finisher's EXCELLENT sat across Mario with the "4" star on it, r62_ta2f2) */
    CALL(baRatingSide, 3)
    SET_VALUE(LW(8), 0)
    LABEL(10)
    /* LW(11) the vaulter, LW(12) the ducker */
    CALL(baWhose, LW(8), LW(11))
    IF_INT_EQUAL(LW(11), LW(14))
        SET_VALUE(LW(12), LW(15))
    ELSE
        SET_VALUE(LW(12), LW(14))
    END_IF
    CALL(baWaitIdle, LW(11))
    CALL(baWaitIdle, LW(12))
    CALL(baCamNote) /* (the slot from the camera as it stands, before this beat's punch-in) */
    CALL(btlevtcmd_CalculateFaceDirection, LW(12), -1, LW(3), LW(4), 16, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(12), LW(9))
    CALL(btlevtcmd_AnimeChangePose, LW(12), 1, STRING("M_I_Y"))
    CALL(baSquash, LW(12), SQ_WINDUP)
    CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(3), LW(4), 16, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(9))
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_I_Y"))
    CALL(baSquash, LW(11), SQ_WINDUP)
    WAIT_FRAMES(3)
    /* onto his brother's back; the last stomp's rating goes as he springs (the vaulter and his cue flew through
     * it, r62_ta2e) */
    CALL(btlevtcmd_GetPos, LW(12), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(12), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(1), -10)
    CALL(baSquash, LW(11), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_J_1B"))
    CALL(btlevtcmd_SetFallAccel, LW(11), FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, LW(11), LW(0), LW(1), LW(2), 7, -1)
    CALL(baRatingOff)
    /* the springboard: the ducker squashes under him, he springs at the enemy; the ducker stands up and hops
     * back behind (the next vaulter) */
    CALL(baSquash, LW(12), SQ_LAND)
    CALL(baBusy, LW(12), 1)
    BEGIN_SIBLING_EVENT
        SET_VALUE(LW(11), LW(12))
        SET_VALUE(LW(6), LEAP_FAR)
        SET_VALUE(LW(7), 0)
        WAIT_FRAMES(6)
        CALL_CHILD(ba_hop_spot)
        CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(3), LW(4), 16, LW(9))
        CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(9))
    END_SIBLING_EVENT
    CALL(baLead, LW(8), LW(6))
    CALL(baArm, LW(11), LW(6))
    CALL(baSquash, LW(11), SQ_STRETCH)
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(11), SQ_LAND)
    CALL(baWaitJudged, LW(11), LW(10))
    ADD(LW(8), 1)
    CALL(baPower, HIT_LEAP, LW(11))
    IF_INT_EQUAL(LW(8), BEATS_LEAP)
        IF_INT_NOT_EQUAL(LW(10), 0)
            /* the finisher reads apart from the stomps before it (r62_ta2e: only its number differed): the punch
             * in, a hard shake, the ground-pound thud, a burst of dust off the enemy and a longer hit-stop */
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
            CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.2f), 0, 0, 0, 0, 0, 0, 0)
        END_IF
        /* (the finisher's rating its own, bigger, in the slot: over him it sat on Mario's head as he landed the
         * punch, r62_ta2f; beside him, across Mario and the dust, r62_ta2f2) */
        CALL(baFinale, 2)
    END_IF
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* the miss: he lands hard and tumbles off; the chain is over */
        SET_VALUE(LW(6), LEAP_NEAR)
        SET_VALUE(LW(7), 0)
        CALL_CHILD(ba_tumble)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(5), 4)
    IF_INT_EQUAL(LW(8), BEATS_LEAP)
        SET_VALUE(LW(5), 10)
    END_IF
    CALL_CHILD(ba_hitstop)
    /* the bounce back to the near spot, landing crouched: the next ducker */
    CALL(baBusy, LW(11), 1)
    SET_VALUE(LW(6), LEAP_NEAR)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_hop_spot)
        CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(3), LW(4), 16, LW(9))
        CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(9))
    END_SIBLING_EVENT
    CALL(baGoOn, LW(8), BEATS_LEAP, LW(3), LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        GOTO(10)
    END_IF
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        /* the cheer on the run's one steady camera: once the bounce lands both strike the pose, no hop (the bounce,
         * then ba_cheer's own hop: 0.6 s after they were back, 5.03 s on the pad, r62_ta2f2) */
        CALL_CHILD(ba_pose_end)
    END_IF
    CALL(baWaitIdle, -1) /* (a script's end ends its siblings: the hop's baBusy 0 never came, the move hung) */
    RETURN
EVT_END()

#define CAT_LAUNCH 112 /* Catapult: the launcher's spot in front of the target, and the flyer's (just before him) */
#define CAT_FLYER 88
#define CAT_LAND 80    /* where the flyer comes down after his bounce */

/* Catapult Hammer: the brothers run up; the flyer crouches with his back to the launcher, who winds his hammer
 * (a charge: hold, let go as the meter fills) and swings: the hammer smacks the flyer (the hit-stop) and flings him
 * spinning high over the enemy, the camera following him up. At the top he dives onto it (a timed press as he
 * lands: the hit-stop, the punch-in when both were good); a good drop bounces him up off it and a Stylish press at
 * the top flips him (the crowd's Star Power), landing beside his brother, who ran in under him. A weak swing (let
 * go early, late or never) only lobs him and the launcher staggers; a missed drop lands hard. One fling: the
 * bar is 4-5 s (the swap and the bat took it to ~9). Floating and ceiling foes in
 * reach; a winged one comes down. */
EVT_BEGIN(ba_catapult)
    /* (the dive's rating in the fixed slot at the top of the fling's frame (beside the enemy GREAT's T was cut at
     * the edge, the "5" star on its G, r62_ta2d2), the swing's behind the launcher, "Stylish!" toward the middle:
     * GREAT came up over Mario and sat over the brothers once home, r62_ta2d) */
    CALL(baRatingSide, 3)
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), CAT_LAUNCH)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), CAT_FLYER)
    SET_VALUE(LW(7), -2)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* the wind-up: the camera close on the pair, the flyer crouched, the launcher's hammer back */
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(15), LW(14))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    CALL(baKeep, LW(3)) /* (the foe in the wind-up's close-up: it left him out and saw past the left curtain) */
    /* (balled up, the dive's tuck: M_I_Y read as Mario standing beside Luigi, r62_ta2b; deep-squashed and still,
     * the ball read as Mario lying face-down at Luigi's feet for 0.7-0.9 s, r62_ta2d; bouncing, still face-down,
     * r62_ta2d2. Now he hops on the spot in the jump's tuck, knees up, as eager as a ball tossed for the bat) */
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(1.0f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 10, -1)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_I_Y"))
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, LW(5))
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_VOICE_MARIO_POWER2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baArmHold, LW(15), 32) /* (40 before: the wind-up was the slowest part, r62_ta2d) */
    BEGIN_SIBLING_EVENT
        /* (the charge builds: the launcher held squashed while the hammer's held back, the flyer hopping on the
         * spot, a crouch and an 8-frame hop in the tuck; it stops the moment the charge is let go) */
        CALL(baWaitIdle, LW(14))
        LOOP(12)
            CALL(baArmed, LW(15), LW(0))
            IF_INT_EQUAL(LW(0), 0)
                BREAK_LOOP
            END_IF
            CALL(baSquash, LW(15), SQ_WINDUP)
            CALL(baSquash, LW(14), SQ_WINDUP)
            WAIT_FRAMES(2)
            CALL(baArmed, LW(15), LW(0))
            IF_INT_EQUAL(LW(0), 0)
                BREAK_LOOP
            END_IF
            CALL(baBusy, LW(14), 1)
            CALL(baSquash, LW(14), SQ_STRETCH)
            CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
            CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
            CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(1.0f))
            CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 8, -1)
            CALL(baSquash, LW(14), SQ_LAND)
            CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_I_Y"))
            CALL(baBusy, LW(14), 0)
        END_LOOP
    END_SIBLING_EVENT
    CALL(baWaitMark, LW(15), -26)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, LW(5))
    CALL(baWaitJudged, LW(15), LW(10))
    SET_VALUE(LW(12), LW(10)) /* (the swing's result) */
    /* the swing */
    IF_INT_EQUAL(LW(12), 0)
        WAIT_FRAMES(6) /* (late and limp) */
    END_IF
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, LW(5))
    WAIT_FRAMES(4)
    IF_INT_NOT_EQUAL(LW(12), 0)
        /* the smack: both held a moment */
        CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
        CALL(baFreeze, LW(15), 1, 1)
        CALL(baFreeze, LW(14), 1, 1)
        CALL(evt_btl_camera_shake_h, 0, 3, 0, 8, 13)
        WAIT_FRAMES(4)
        CALL(baFreeze, LW(15), 1, 0)
        CALL(baFreeze, LW(14), 1, 0)
        /* (the rating behind the launcher, low (baRatingSide): over the flyer toward the enemy, he dove through
         * its letters, r62_ta2d; over the launcher it came up half off the left edge, "OOD", r62_ta2b) */
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_prize_here)
    END_IF
    /* the fling: spinning up over the enemy; a fixed frame from behind the launcher to past the enemy, tall
     * enough for the top of the arc (homing on the flyer took it up to the stage's valance, r62_ta2b; homing on
     * the enemy and the launcher at 320 cut his head off at the top and the cue with it, r62_ta2d) */
    CALL(btlevtcmd_GetPos, LW(15), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    SUBTRACT(LW(5), 90)
    ADD(LW(6), 118) /* (the rating beside the enemy, baRatingSide) */
    SET_VALUE(LW(9), 660)
    CALL_CHILD(ba_frame_cam)
    CALL(baWaitIdle, LW(14)) /* (his last hop of the wind-up down first) */
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_A_1A"))
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 12, 0)
    BEGIN_SIBLING_EVENT
        LOOP(24)
            CALL(btlevtcmd_AddRotate, LW(14), 0, 30, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
    END_SIBLING_EVENT
    IF_INT_EQUAL(LW(12), 0)
        /* (a weak swing: the launcher overswings and staggers) */
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_N_7"))
            WAIT_FRAMES(24)
            CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
            CALL(baBusy, LW(15), 0)
        END_SIBLING_EVENT
    ELSE
        /* (the launcher runs in under the enemy's side, to be beside his brother when he comes down) */
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            WAIT_FRAMES(8)
            SET_VALUE(LW(11), LW(15))
            SET_VALUE(LW(6), 52)
            SET_VALUE(LW(7), 8)
            CALL_CHILD(ba_ready)
        END_SIBLING_EVENT
    END_IF
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    IF_INT_NOT_EQUAL(LW(12), 0)
        ADD(LW(1), 64) /* (150, then 100, took his head out of the top of the picture, r62_ta2b; 76, r62_ta2d) */
    ELSE
        ADD(LW(1), 52)
    END_IF
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 24, -1)
    CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
    CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
    /* the drop: a hang at the top, tucked for the dive (the anticipation), the dive, his press as he lands */
    CALL(baWeapon, 0, LW(13))
    CALL(baArm, LW(14), 24)
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_Z_11"))
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(8)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 5)
    SET_VALUE(LW(6), 16)
    CALL(btlevtcmd_MarioJumpParam, LW(14), LW(0), LW(1), LW(2), LW(6))
    CALL(btlevtcmd_MarioJumpPosition, LW(14), LW(0), LW(1), LW(2), LW(6), 0, -1)
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1D"))
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(baPower, HIT_CATAPULT, LW(14))
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        /* (ba_punch's shake without its zoom: the punch-in was still in as the bounce's "Stylish!" came up, its
         * letters blown up into a blob until the camera pulled out, r62_ta2b) */
        CALL(evt_btl_camera_shake_h, 0, 4, 0, 16, 13)
    END_IF
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* (a missed drop: he lands hard and tumbles off; his brother turns to him; the move ends) */
        SET_VALUE(LW(6), CAT_LAND)
        SET_VALUE(LW(7), -6)
        CALL(btlevtcmd_CalculateFaceDirection, LW(15), -1, LW(3), LW(4), 16, LW(9))
        CALL(btlevtcmd_ChangeFaceDirection, LW(15), LW(9))
        CALL_CHILD(ba_tumble)
        CALL(baWaitIdle, -1)
        GOTO(90)
    END_IF
    SET_VALUE(LW(5), 6)
    CALL_CHILD(ba_hitstop)
    /* the bounce: up off the enemy, a Stylish press at the top flips him */
    CALL(baArmStylish, LW(14), 12)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(14), SQ_STRETCH)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), CAT_LAND)
        ADD(LW(2), -6)
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.42f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 30, -1)
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(14), LW(7))
    IF_INT_NOT_EQUAL(LW(7), 0)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_A_3A"))
        CALL(baStylish, LW(14))
        BEGIN_SIBLING_EVENT
            /* (a whole roll around his middle, slow enough to read: 18 x 20, done before he lands at 30; round his
             * feet it never showed, r62_ta2b) */
            CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 14, 0)
            LOOP(18)
                CALL(btlevtcmd_AddRotate, LW(14), 0, 0, 20)
                WAIT_FRAMES(1)
            END_LOOP
            CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
            CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
        END_SIBLING_EVENT
        /* (his brother jumps for joy under him) */
        SET_VALUE(LW(12), LW(15))
        BA_JOLT
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (in the fling's frame: ba_victory's cut to the pair slid "Stylish!" off the edge,
                              * its "!" cut, r62_ta2d2) */
    END_IF
    LABEL(90)
    RETURN
EVT_END()

#define PIN_STAGE 46 /* Pinwheel: where a brother waits, in front of the enemy he's to spin onto */

/* Pinwheel Line: down the line front to back, each enemy spun on twice, Mario's spin then Luigi's (or the other
 * way round): the next brother takes off the moment the last one lands (the hand-off), spinning (the Spin Jump's
 * spin) onto the enemy; his press as he lands; Defense counts for nothing; a good one freezes a moment (the
 * hit-stop) and bounces him back in front of the enemy, crouched for his next turn. A foe that would counter the
 * spin is hopped over. A miss: he wobbles off hard and the line stops. Every beat good: the shared victory. */
EVT_BEGIN(ba_pinwheel)
    CALL(baWeapon, 0, LW(13))
    CALL(baRatingSide, 3)
    CALL(baRampSlow)
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    /* the first enemy that doesn't counter the spin */
    LABEL(5)
    IF_INT_EQUAL(LW(3), -1)
        RETURN
    END_IF
    CALL(baWouldCounter, LW(14), LW(3), LW(4), LW(13), LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        GOTO(5)
    END_IF
    /* both run in before it, the second crouched */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), PIN_STAGE)
    ADD(LW(6), 30)
    SET_VALUE(LW(7), 8)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
        CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_I_Y"))
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), PIN_STAGE)
    SET_VALUE(LW(7), -4)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    SET_VALUE(LW(8), 0) /* beats */
    SET_VALUE(LW(7), 0) /* spins on this enemy */
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(80)
    END_IF
    CALL(baWhose, LW(8), LW(11))
    CALL(baWouldCounter, LW(11), LW(3), LW(4), LW(13), LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        SET_VALUE(LW(7), 0)
        GOTO(10)
    END_IF
    CALL(baWaitIdle, LW(11))
    /* (the camera on this enemy and the pair, moving only when the line moves on, never past the set: ba_cam's
     * steps tilted it past the set, r62_ta2c; homing on the far foe showed the wing and the black, r62_ta2d) */
    IF_INT_EQUAL(LW(7), 0)
        IF_INT_GREATER(LW(8), 0)
            CALL(baRatingFade) /* (the last foe's sign fades as it pans: killed, it vanished mid-entry, r66_ta2bros2) */
        END_IF
        CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
        CALL(btlevtcmd_GetPos, LW(15), LW(6), EVT_NULLPTR, EVT_NULLPTR)
        IF_INT_GREATER(LW(5), LW(6))
            SET_VALUE(LW(5), LW(6))
        END_IF
        SUBTRACT(LW(5), 30)
        CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
        ADD(LW(6), 170) /* (the rating beside him, its near edge 46 out, baRatingSide) */
        SET_VALUE(LW(9), 480)
        CALL_CHILD(ba_frame_cam)
    END_IF
    CALL(baArm, LW(11), 22)
    CALL(btlevtcmd_CalculateFaceDirection, LW(11), -1, LW(3), LW(4), 16, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(11), LW(9))
    CALL(baSquash, LW(11), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_A_1A"))
    CALL(btlevtcmd_snd_se, LW(11), STRING("SFX_BTL_JUMP_KURURIN1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetRotateOffset, LW(11), 0, 12, 0)
    BEGIN_SIBLING_EVENT
        /* (no sign taken off mid-spin now: GREAT and WONDERFUL vanished mid-entry, "GRE" then nothing, r66_ta2bros2;
         * the ramp climbs every two spins, two signs stack, a third replaces the oldest) */
        LOOP(12)
            CALL(btlevtcmd_AddRotate, LW(11), 0, 54, 0)
            WAIT_FRAMES(1)
        END_LOOP
        LOOP(8)
            CALL(btlevtcmd_AddRotate, LW(11), 0, 54, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(11), 0, 0, 0)
    END_SIBLING_EVENT
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 5)
    SET_VALUE(LW(6), 22) /* (30 before the "tight" bar: eight spins ran ~5 s) */
    CALL(btlevtcmd_MarioJumpParam, LW(11), LW(0), LW(1), LW(2), LW(6))
    CALL(btlevtcmd_MarioJumpPosition, LW(11), LW(0), LW(1), LW(2), LW(6), 0, -1)
    CALL(btlevtcmd_SetRotate, LW(11), 0, 0, 0)
    CALL(btlevtcmd_SetRotateOffset, LW(11), 0, 0, 0)
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_A_1B"))
    CALL(baSquash, LW(11), SQ_LAND)
    CALL(baWaitJudged, LW(11), LW(10))
    IF_INT_EQUAL(LW(7), 0)
        CALL(baPower, HIT_PINWHEEL, LW(11))
    ELSE
        CALL(baPower, HIT_PINWHEEL2, LW(11))
    END_IF
    CALL(baWeapon, 0, LW(13))
    CALL_CHILD(ba_strike)
    ADD(LW(8), 1)
    ADD(LW(7), 1)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(6), PIN_STAGE)
        SET_VALUE(LW(7), -4)
        IF_INT_NOT_EQUAL(LW(11), LW(14))
            ADD(LW(6), 30)
            SET_VALUE(LW(7), 8)
        END_IF
        CALL_CHILD(ba_tumble)
        GOTO(80)
    END_IF
    SET_VALUE(LW(5), 3)
    CALL_CHILD(ba_hitstop)
    /* the bounce back before this enemy, crouched for his next turn */
    CALL(baBusy, LW(11), 1)
    BEGIN_SIBLING_EVENT
        /* (each to his own spot, as at the start: never one on top of the other) */
        SET_VALUE(LW(6), PIN_STAGE)
        SET_VALUE(LW(7), -4)
        IF_INT_NOT_EQUAL(LW(11), LW(14))
            ADD(LW(6), 30)
            SET_VALUE(LW(7), 8)
        END_IF
        CALL_CHILD(ba_hop_spot)
        CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_I_Y"))
    END_SIBLING_EVENT
    IF_INT_GREATER_OR_EQUAL(LW(8), BEATS_PINWHEEL)
        GOTO(80)
    END_IF
    /* two spins an enemy (or one, if the first finished it), then the next down the line */
    CALL(baAlive, LW(3), LW(0))
    IF_INT_EQUAL(LW(0), 0)
        SET_VALUE(LW(7), 2)
    END_IF
    IF_INT_GREATER_OR_EQUAL(LW(7), 2)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        SET_VALUE(LW(7), 0)
    END_IF
    GOTO(10)
    LABEL(80)
    CALL(baWaitIdle, -1) /* (the last hop is this script's sibling: it ends with the script) */
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        /* (in the line's own frame, no cut to the pair; the pose where they stand: ba_cheer's hop and hold read as
         * a 0.5 s idle tail after the EXCELLENT, r62_ta2g3) */
        CALL_CHILD(ba_pose_end)
    END_IF
    RETURN
EVT_END()

/* The line shot (Ember Fan's trail, Fault Line's quake): ba_frame_cam on the brothers and every enemy weapon LW(13)
 * reaches, the last one's damage star with room to its right, 540 the nearest (the default view cut the far foe
 * and his star at the edge, r62_ta2d/ta2e). Uses LW(0)-LW(2), LW(5), LW(6), LW(8), LW(9). */
EVT_BEGIN(ba_line_cam)
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(15), LW(8), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(8))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(8))
        SET_VALUE(LW(8), LW(0))
    END_IF
    CALL(btlevtcmd_GetEnemyBelong, LW(14), LW(0))
    CALL(btlevtcmd_SamplingEnemy, LW(14), LW(0), LW(13))
    CALL(btlevtcmd_GetSelectEnemy, LW(0), LW(1))
    LABEL(10)
    IF_INT_EQUAL(LW(0), -1)
        GOTO(20)
    END_IF
    CALL(btlevtcmd_GetPos, LW(0), LW(2), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(2), LW(8))
        SET_VALUE(LW(8), LW(2))
    END_IF
    IF_INT_LESS(LW(2), LW(5))
        SET_VALUE(LW(5), LW(2))
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(0), LW(1))
    GOTO(10)
    LABEL(20)
    SUBTRACT(LW(5), 40) /* (the brothers' backs) */
    SET_VALUE(LW(6), LW(8))
    ADD(LW(6), 85) /* (the last foe's damage star: 30 put him and his star past the right edge, Ember r62_ta2f2;
                    * 60 at 540 had the front curtain half over him, r62_ta2f; 70 at 600 still had the last "4" on
                    * the right curtain, r62_ta2g4) */
    SET_VALUE(LW(9), 600)
    CALL_CHILD(ba_frame_cam)
    RETURN
EVT_END()

/* Ember Fan's fire trail, Fire Drive's (marioAttackEvent_FireNaguri_object): from in front of LW(11) a line of fire
 * pillars races along the floor (20 a step, every 2 frames: the Fire Flower's slow rain took 100 frames to reach
 * them), each enemy hit (weapon LW(13), LW(10) 1 when good) the moment it reaches him, both frozen 3 frames (the
 * hit-stop); the pillars sized by the meter LW(12) (baPillar); the first hit of a full meter shakes the stage hard
 * (ba_punch's shake). The trail runs on a little past the last one. */
EVT_BEGIN(ba_fire_trail)
    CALL(btlevtcmd_GetPos, LW(11), LW(7), LW(8), LW(9))
    CALL(btlevtcmd_FaceDirectionAdd, LW(11), LW(7), 30)
    CALL(btlevtcmd_TransStageFloorPosition, LW(7), LW(8), LW(9))
    SET_VALUE(LW(2), 0)
    CALL(btlevtcmd_FaceDirectionAdd, LW(11), LW(2), 1) /* (the way it runs: 1 or -1) */
    SET_VALUE(LW(6), 0) /* (punched in yet) */
    CALL(btlevtcmd_snd_se, LW(11), STRING("SFX_BTL_MARIO_HAMMER_FIRE4"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_GetEnemyBelong, LW(11), LW(0))
    CALL(btlevtcmd_SamplingEnemy, LW(11), LW(0), LW(13))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(80)
    END_IF
    LABEL(20)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), EVT_NULLPTR, EVT_NULLPTR)
    SUBTRACT(LW(0), LW(7))
    MULTIPLY(LW(0), LW(2))
    IF_INT_GREATER(LW(0), 0)
        CALL(btlevtcmd_FaceDirectionAdd, LW(11), LW(7), 20)
        CALL(baPillar, LW(7), LW(8), LW(9), LW(12))
        CALL(evt_snd_sfxon_3d, STRING("SFX_ITEM_FIRE_FLOWER1"), LW(7), LW(8), LW(9), 0)
        WAIT_FRAMES(2)
        GOTO(20)
    END_IF
    CALL(btlevtcmd_PreCheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT, LW(5))
    SWITCH(LW(5))
        CASE_EQUAL(3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        CASE_EQUAL(6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        CASE_EQUAL(2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        CASE_EQUAL(1)
            IF_INT_EQUAL(LW(10), 0)
                CALL(btlevtcmd_CheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_NO_STATUS, LW(5))
                CALL(baHitNote, LW(3), 1)
            ELSE
                CALL(btlevtcmd_CheckDamage, LW(11), LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
                CALL(baHitNote, LW(3), 1)
                IF_INT_GREATER_OR_EQUAL(LW(12), 2)
                    IF_INT_EQUAL(LW(6), 0)
                        /* (the camera stays wide on the whole line, as Fire Drive's: the punch is ba_punch's
                         * shake alone, inline: a sibling would end with this child script) */
                        SET_VALUE(LW(6), 1)
                        CALL(evt_btl_camera_shake_h, 0, 4, 0, 16, 13)
                    END_IF
                END_IF
                CALL(baFreeze, LW(3), LW(4), 1)
                CALL(evt_btl_camera_shake_h, 0, 2, 0, 8, 13)
                WAIT_FRAMES(3)
                CALL(baFreeze, LW(3), LW(4), 0)
            END_IF
    END_SWITCH
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(80)
    LOOP(4)
        CALL(btlevtcmd_FaceDirectionAdd, LW(11), LW(7), 20)
        CALL(baPillar, LW(7), LW(8), LW(9), LW(12))
        WAIT_FRAMES(2)
    END_LOOP
    IF_INT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(13), -1)
    ELSE
        CALL(baPrize, LW(6))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(13), LW(6))
    END_IF
    RETURN
EVT_END()

/* Ember Fan: the brothers run to the middle of the stage side by side and raise the Fire Flower; both mash into one
 * meter (one player A Mario, B Luigi; two players each their A) and each press makes that brother pump (a crouch
 * and a hop, the flower up again). Then the verdict: a good meter, both thrust the flower and Fire Drive's trail of
 * fire pillars races along the floor (ba_fire_trail), every ground enemy hit the moment it reaches him; a full meter
 * twin pillars, burns, a hard shake and the shared victory; a low one fizzles: both reel dizzy while a flicker of a
 * trail gives the enemies only the heat. (The Fire Flower's slow rain kept everyone waiting 100 frames.) */
EVT_BEGIN(ba_ember)
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), 176)
    SET_VALUE(LW(7), 14)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), 150)
    SET_VALUE(LW(7), -10)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(14), LW(15))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 210)
    CALL(baKeep, LW(3)) /* (the near foe in the close-up: it left the foes out and saw past the left curtain) */
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_ITEM_USE)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_ITEM_USE)
    CALL(baFlower, 1)
    CALL(evt_snd_sfxon, STRING("SFX_ITEM_FIRE_FLOWER1"), 0)
    WAIT_FRAMES(6)
    CALL(baArmMash, 80) /* (100 before the "tight" bar) */
    /* the pumps: each brother hops for his own presses. This script watches for them itself: a sibling can't start
     * siblings of its own (evt_brother_evt takes the FIRST END_SIBLING_EVENT: no nesting; the nested watcher split
     * wrong and the game ran a NULL script on the first press). baScriptsSound checks every script for it. */
    LOOP(0)
        CALL(baTakePump, LW(14), LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            SET_VALUE(LW(11), LW(14))
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_pump)
            END_SIBLING_EVENT
        END_IF
        CALL(baTakePump, LW(15), LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            SET_VALUE(LW(11), LW(15))
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_pump)
            END_SIBLING_EVENT
        END_IF
        CALL(baMashOn, LW(0))
        IF_INT_EQUAL(LW(0), 0)
            BREAK_LOOP
        END_IF
        WAIT_FRAMES(1)
    END_LOOP
    CALL(baWaitMash, LW(10))
    SET_VALUE(LW(12), LW(10)) /* (the meter: 0 low, 1 good, 2 full) */
    CALL(baWaitIdle, -1)
    CALL(btlevtcmd_ResetFaceDirection, LW(14))
    CALL(btlevtcmd_ResetFaceDirection, LW(15))
    CALL(btlevtcmd_CalculateFaceDirection, LW(14), -1, LW(3), LW(4), 16, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(14), LW(9))
    CALL(btlevtcmd_CalculateFaceDirection, LW(15), -1, LW(3), LW(4), 16, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(15), LW(9))
    CALL(baPower, HIT_EMBER, LW(14))
    CALL(baWeapon, 0, LW(13))
    IF_INT_EQUAL(LW(10), 0)
        /* the fizzle, read on the pair up close (the wide shot made it a weak hit, r62_ta2d): both flowers sputter out
         * in a puff of smoke over their hands, both stagger back (the acrobat-miss sound, M_D_2, as Encore's miss),
         * then reel dizzy while the line shot shows a flicker of a trail lick the enemies (the heat alone) */
        CALL(baFlower, 0)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        ADD(LW(1), 34)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.7998047f), 0, 0, 0, 0, 0, 0, 0)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        ADD(LW(1), 34)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.7998047f), 0, 0, 0, 0, 0, 0, 0)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_D_2"))
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_D_2"))
        CALL(baSquash, LW(14), SQ_WINDUP)
        CALL(baSquash, LW(15), SQ_WINDUP)
        WAIT_FRAMES(16)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ATTACK_MISS3"), 0)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_N_7"))
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_N_7"))
        /* (the stagger up close before the heat: the camera went wide at once and the "2"s read as a weak hit,
         * no stagger seen, r62_ta2f) */
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(baSquash, LW(15), SQ_LAND)
        WAIT_FRAMES(16)
        CALL_CHILD(ba_line_cam)
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_fire_trail)
        WAIT_FRAMES(6)
        CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        RETURN
    END_IF
    /* the thrust: both flowers forward, the camera wide on the line (as Fire Drive's), and the fire trail races
     * from the front brother through every ground enemy (ba_fire_trail): twin pillars on a full meter */
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_prize_here)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_ITEM_USE)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_ITEM_USE)
    CALL_CHILD(ba_line_cam) /* (glides out over the thrust: the line in frame before the fire reaches the far foe) */
    CALL(baGoodAny, LW(10))
    WAIT_FRAMES(4) /* (the flowers thrust a beat before the fire leaves them) */
    CALL(baFlower, 0)
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_fire_trail)
    /* the line shot holds on the damage stars till they clear (the cut back to the pair snapped off them, and the
     * pair stood idle 0.6 s, r62_ta2d): a full meter's victory pose plays inside it, a good one a short hold */
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
    /* (a good meter cheers too: the 1/1 runs just stood there after the fire, r62_ta2f) */
    CALL_CHILD(ba_cheer)
    RETURN
EVT_END()

/* Fault Line: the brothers slam the ground in turn, each slam sooner (up to four), then both at once: a quake on
 * every enemy on the ground and the ceiling that flips shells, the stronger for every good slam and the together
 * press. */
EVT_BEGIN(ba_fault)
    /* (both run in a stride from home, side by side, the camera close on them: their act is the slams) */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_step_in)
    END_SIBLING_EVENT
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_step_in)
    CALL(baWaitIdle, -1)
    CALL(baRatingSide, 3)
    CALL(baFinale, 1)
    /* one fixed frame on the pair for the slams and the leap (homing on Mario rose with every jolt and with the
     * leap into the valance, the cues on it, r62_ta2e): they rise toward its top; room in front for the ratings
     * and above for the leap (the 2p apex's cues on the top edge, Luigi's hammer cut, at 540, r62_ta2f) */
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(15), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    SUBTRACT(LW(5), 50)
    ADD(LW(6), 150)
    SET_VALUE(LW(9), 600)
    CALL_CHILD(ba_frame_cam)
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, LW(5))
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_POWER2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    SET_VALUE(LW(7), 0) /* (the together press was played) */
    SET_VALUE(LW(8), 0)
    /* each slam's beat is armed as the last one is judged, so the leads ARE the rhythm: 30, 24, 18, 14 (armed after
     * the jolt and the hit-stop, four slams ran evenly ~0.5 s apart, r62_ta2e) */
    CALL(baWhose, 0, LW(11))
    CALL(baLeadFault, 0, LW(6))
    CALL(baArm, LW(11), LW(6))
    LABEL(10)
    CALL(baWhose, LW(8), LW(11))
    CALL(baWaitIdle, LW(11)) /* (still in the air from his brother's jolt) */
    CALL(baSquash, LW(11), SQ_WINDUP)
    CALL(baWaitMark, LW(11), -8)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, LW(5))
    CALL(baWaitJudged, LW(11), LW(10))
    IF_INT_EQUAL(LW(10), 0)
        /* the missed slam: the hammer comes down off the beat and glances off the boards (the miss sound, a puff
         * where it hit), he reels back (M_D_2), dizzy a moment (ba_miss's M_N_7 alone read as standing still
         * 0.7 s, r62_ta2f2) */
        CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
        CALL(baHammerPose, 3, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(11), 1, LW(5))
        WAIT_FRAMES(4)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(11), LW(0), LW(1), LW(2))
        ADD(LW(0), 28)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_D_2"))
        CALL(baSquash, LW(11), SQ_WINDUP)
        WAIT_FRAMES(12)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ATTACK_MISS3"), 0)
        CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_N_7"))
        CALL(baSquash, LW(11), SQ_LAND)
        WAIT_FRAMES(10)
        CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
        GOTO(40)
    END_IF
    SET_VALUE(LW(1), LW(8))
    ADD(LW(1), 1)
    IF_INT_LESS(LW(1), BEATS_FAULT)
        CALL(baWhose, LW(1), LW(2))
        CALL(baLeadFault, LW(1), LW(6))
        CALL(baArm, LW(2), LW(6))
    END_IF
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, LW(5))
    WAIT_FRAMES(4)
    CALL(baSquash, LW(11), SQ_LAND)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
    CALL(evt_btl_camera_shake_h, 0, 3, 0, 10, 13)
    CALL_CHILD(ba_prize_here)
    /* the slam's hit-stop on the slammer, and the jolt: the ground bounces his brother up a hop, hammer high */
    CALL(baFreeze, LW(11), 1, 1)
    IF_INT_EQUAL(LW(11), LW(14))
        SET_VALUE(LW(12), LW(15))
    ELSE
        SET_VALUE(LW(12), LW(14))
    END_IF
    BA_JOLT
    WAIT_FRAMES(4)
    CALL(baFreeze, LW(11), 1, 0)
    BEGIN_SIBLING_EVENT
        WAIT_FRAMES(8)
        CALL(baHammerPose, 0, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(11), 1, LW(5))
    END_SIBLING_EVENT
    ADD(LW(8), 1)
    IF_INT_LESS(LW(8), BEATS_FAULT)
        GOTO(10)
    END_IF
    /* together: both crouch and leap high, hammers up, and come down slamming as one (both press as they land) */
    CALL(baWaitIdle, -1)
    /* (no baRatingOff here now: the slams' sign is in front of the pair (baRatingSide 2), clear of the leap; taking
     * it off as they crouched cut the last WONDERFUL as it came in, r62_ta2f2) */
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_I_Y"))
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_I_Y"))
    CALL(baSquash, LW(14), SQ_WINDUP)
    CALL(baSquash, LW(15), SQ_WINDUP)
    WAIT_FRAMES(8)
    CALL(baArmTogether, FAULT_LEAP)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(baHammerPose, 0, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, LW(5))
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.6f)) /* (0.7: the apex past the top edge, r62_ta2f) */
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), FAULT_LEAP, -1)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    BEGIN_SIBLING_EVENT
        /* (the hammers back as they come down: the hold, 8 before the landing) */
        WAIT_FRAMES(FAULT_LEAP - 8)
        CALL(baHammerPose, 1, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, LW(5))
    END_SIBLING_EVENT
    CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.6f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), FAULT_LEAP, -1)
    CALL(baWaitTogether, LW(10))
    CALL(baWaitIdle, -1)
    SET_VALUE(LW(7), 1)
    LABEL(40)
    CALL(baWaitIdle, -1)
    IF_INT_EQUAL(LW(7), 0)
        WAIT_FRAMES(2) /* (14: they stood idle 0.6 s after the missed slam, r62_ta2e) */
        CALL(baHammerPose, 1, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, LW(5))
        WAIT_FRAMES(8)
    END_IF
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, LW(5))
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baSquash, LW(15), SQ_LAND)
    /* the quake as the Quake Hammer's: the line shot on the brothers and every enemy (camera 1 cut the far foe and
     * his star, r62_ta2e), shaking; a line of dust bursts runs from the brothers along the floor to the enemies
     * (the game's kemuri_test), the shockwave. After a missed slam, a weak one: a thud, a little shake, one puff
     * (the full quake read as a hit, r62_ta2e). */
    CALL(baWeapon, 0, LW(13))
    CALL(evt_btl_camera_off_posoffset_manual, 0)
    CALL_CHILD(ba_line_cam)
    IF_INT_EQUAL(LW(7), 0)
        CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
        CALL(evt_btl_camera_shake_h, 0, 2, 0, 10, 13)
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        ADD(LW(0), 24)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        GOTO(50)
    END_IF
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_ULTRAQUAKE1"), 0)
    CALL(evt_btl_camera_shake_h, 0, 8, 0, 42, 13)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        ADD(LW(0), 16)
        LOOP(12)
            CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.7998047f), 0, 0, 0, 0, 0, 0, 0)
            ADD(LW(2), 24)
            CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.7998047f), 0, 0, 0, 0, 0, 0, 0)
            ADD(LW(2), -24)
            ADD(LW(0), 26)
            WAIT_FRAMES(2)
        END_LOOP
    END_SIBLING_EVENT
    /* (the quake's hit-stop: both held over their hammers a moment) */
    CALL(baFreeze, LW(14), 1, 1)
    CALL(baFreeze, LW(15), 1, 1)
    WAIT_FRAMES(6)
    CALL(baFreeze, LW(14), 1, 0)
    CALL(baFreeze, LW(15), 1, 0)
    LABEL(50)
    CALL(baPower, HIT_FAULT, LW(14))
    CALL(baWeapon, 0, LW(13))
    CALL(baGoodAny, LW(10))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike_all)
    /* (the quake crowned: its own big EXCELLENT in front of the pair when every press was good; it had no word,
     * the slams' EXCELLENTs before it, r62_ta2f) */
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        /* (high over the brothers' side of the line shot: in front of them, head high, the foes' three "5" stars
         * rose onto its letters, r62_ta2f2) */
        CALL(baRatingSide, 5)
        CALL(baFinale, 2)
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_prize_here)
    END_IF
    IF_INT_EQUAL(LW(7), 0)
        WAIT_FRAMES(16) /* (the weak quake's "1" stars were still up as the menu came back, r62_ta2f2) */
    END_IF
    WAIT_FRAMES(12)
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (in the quake's line shot: no cut to the pair) */
    ELSE
        IF_INT_NOT_EQUAL(LW(7), 0)
            /* (every slam good but the landing out of step: the jolt rattles both, dizzy a moment) */
            CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_N_7"))
            CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_N_7"))
            CALL(baSquash, LW(14), SQ_WINDUP)
            CALL(baSquash, LW(15), SQ_WINDUP)
            WAIT_FRAMES(30)
            CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
            CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        END_IF
    END_IF
    RETURN
EVT_END()

/* Piggyback Smash: the other crouches a run back from the enemy and the one who picked it hops onto his shoulders
 * (the carrier's timed press as he lands); the carrier runs in under the enemy with him up there while the rider
 * charges his hammer (let go as the meter fills, once they're there) and brings it down from above. A good smash
 * goes on: the carrier crouches and springs (his press on the take-off), the rider hammers at the top (his press),
 * twice, the second higher (the finisher); then the rider flips off his shoulders (a Stylish press) and lands
 * beside him. Spiked foes without the spikes, floating ones in reach. A missed hoist: the rider falls back; a weak
 * smash: no ride on; a missed take-off: the carrier buckles and the rider topples off; a missed top: the hammer
 * whiffs and they come down. */
EVT_BEGIN(ba_piggyback)
    /* (ratings in the fixed slot at the top right of the frame, clear of the rider's springs: beside the enemy and
     * behind the carrier they ran off both edges, "OOD", "WONDERFU", under the damage stars, r62_ta2g2) */
    CALL(baRatingSide, 4)
    CALL_CHILD(ba_both_ready)
    /* the hoist and the ride in: one fixed frame from behind the pair to past the enemy (ba_cam homing on the rider
     * tilted up into the valance, ~20% of the picture, r62_ta2g2) */
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(15), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(5), LW(6))
    END_IF
    SUBTRACT(LW(5), 60)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    ADD(LW(6), 118)
    SET_VALUE(LW(9), 640)
    CALL_CHILD(ba_frame_cam)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_I_Y"))
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baArm, LW(15), 24)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(1), -6)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 24, -1)
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY) /* (he stands up as he catches him) */
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    IF_INT_EQUAL(LW(10), 0)
        /* (he doesn't catch him: the miss reads at once, the groan and a puff off the rider, who hops home while
         * the carrier staggers; the rider hopped home and posed with no read at all, r66_ta2bros2 piggyback_miss) */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        ADD(LW(1), 30)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_LAND_DAMAGE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        SET_VALUE(LW(11), LW(14))
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            CALL_CHILD(ba_hop_home)
        END_SIBLING_EVENT
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_miss)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_prize_here)
    /* the ride in: the carrier runs in under the enemy, his brother up on his shoulders charging his hammer (the
     * two moved together: the same speed over the same run) */
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_POWER2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baArmHold, LW(14), 36) /* (48 before the "tight" bar; the ride in at 2.5 still arrives first) */
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), PIG_UNDER)
        CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(2))
        CALL(btlevtcmd_SetMoveSpeed, LW(15), FLOAT(2.5f))
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_RUN)
        CALL(btlevtcmd_MovePosition, LW(15), LW(0), LW(1), LW(2), 0, -1, 0)
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), PIG_UNDER)
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, LW(1), LW(2))
        CALL(btlevtcmd_SetMoveSpeed, LW(14), FLOAT(2.5f))
        CALL(btlevtcmd_MovePosition, LW(14), LW(0), LW(1), LW(2), 0, -1, 0)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitMark, LW(14), -12)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(baWaitIdle, -1) /* (let go early: the swing comes as they arrive) */
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    WAIT_FRAMES(5)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
    CALL(baWeapon, 0, LW(13))
    CALL(baPower, HIT_PIGGYBACK, LW(14))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* (a weak smash: he slips off and the carrier staggers under him) */
        WAIT_FRAMES(10)
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            CALL_CHILD(ba_hop_home)
        END_SIBLING_EVENT
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_miss)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(5), 6)
    CALL_CHILD(ba_hitstop)
    /* the jumps: the carrier springs (his press on the take-off), the rider hammers at the top (his) */
    SET_VALUE(LW(8), 0)
    LABEL(20)
    CALL(baAlive, LW(3), LW(0))
    IF_INT_EQUAL(LW(0), 0)
        GOTO(70)
    END_IF
    /* (a fixed frame on the pair and the enemy, tall enough for the second spring's rider: ba_cam homing on the
     * carrier rose with him past the top of the set, the rider out of the picture, r62_ta2d) */
    CALL(btlevtcmd_GetPos, LW(15), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    SUBTRACT(LW(5), 60)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    ADD(LW(6), 118)
    SET_VALUE(LW(9), 700) /* (620: the second spring's rider and hammer touched the top edge, r62_ta2g2) */
    CALL_CHILD(ba_frame_cam)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_I_Y"))
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baSquash, LW(14), SQ_WINDUP)
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baArm, LW(15), 12)
    CALL(baWaitJudged, LW(15), LW(10))
    IF_INT_EQUAL(LW(10), 0)
        /* (the take-off missed: he buckles under his brother, who topples off and tumbles) */
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_VOICE_MARIO_LAND_DAMAGE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_N_7"))
        CALL(baSquash, LW(15), SQ_LAND)
        SET_VALUE(LW(11), LW(14))
        SET_VALUE(LW(6), PIG_UNDER + 34)
        SET_VALUE(LW(7), 6)
        CALL_CHILD(ba_tumble)
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    /* the spring: both up together (the same arc), the rider's hammer back for the top */
    CALL(baArm, LW(14), PIG_JUMP / 2)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("M_J_1B"))
    SET_VALUE(LW(6), PIG_JUMP)
    IF_INT_EQUAL(LW(8), 1)
        SET_VALUE(LW(6), PIG_JUMP2) /* (the second jump higher: longer, the same fall) */
        CALL(baArm, LW(14), PIG_JUMP2 / 2)
    END_IF
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.69921875f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), LW(6), -1)
        CALL(baSquash, LW(15), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), LW(6), -1)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitMark, LW(14), -8)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    IF_INT_EQUAL(LW(10), 0)
        /* (the top missed: the hammer whiffs, they come down, he slides off his brother's shoulders) */
        CALL(baWaitIdle, -1)
        SET_VALUE(LW(11), LW(14))
        SET_VALUE(LW(6), PIG_UNDER + 34)
        SET_VALUE(LW(7), 6)
        CALL_CHILD(ba_tumble)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    WAIT_FRAMES(3)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
    IF_INT_EQUAL(LW(8), 0)
        CALL(baPower, HIT_PIGJUMP, LW(14))
    ELSE
        CALL(baPower, HIT_PIGTOP, LW(14))
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch)
            END_SIBLING_EVENT
        END_IF
    END_IF
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(5), 4)
    CALL_CHILD(ba_hitstop)
    CALL(baWaitIdle, -1)
    ADD(LW(8), 1)
    IF_INT_LESS(LW(8), 2)
        GOTO(20)
    END_IF
    LABEL(70)
    /* the dismount: he flips off his brother's shoulders (a Stylish press at the top), landing beside him */
    CALL(baArmStylish, LW(14), 12)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(14), SQ_STRETCH)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), PIG_UNDER + 30)
        ADD(LW(2), 6)
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.42f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 30, -1)
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(14), LW(7))
    IF_INT_NOT_EQUAL(LW(7), 0)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_A_3A"))
        CALL(baStylish, LW(14))
        BEGIN_SIBLING_EVENT
            LOOP(15)
                CALL(btlevtcmd_AddRotate, LW(14), 0, 0, 24)
                WAIT_FRAMES(1)
            END_LOOP
            CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        END_SIBLING_EVENT
        /* (the carrier hops for joy as he comes down) */
        SET_VALUE(LW(12), LW(15))
        BA_JOLT
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_pose_end) /* (ba_victory: the pan past the left curtain, then 0.4 s, r62_ta2g4) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

/* Spotlight Encore: under the stage light the brothers hop in place in turn and strike the Jump's Stylish poses
 * at the top (a press as the pose peaks, up to four): each good one is a Stylish for the crowd's Star Power. A
 * curtain call (the appeal), then a little stomp from the one who picked it. */
EVT_BEGIN(ba_encore)
    /* (the camera close on the pair: the stage's wide shot kept them ~20 pixels tall through the hops, r62_ta2b;
     * a fixed frame, room for the "Stylish!" beside them toward the middle: homing on Mario tilted up into the
     * valance with his hops, r62_ta2d) */
    /* (the stomp's rating in the top slot of its frame: beside the enemy GREAT sat against the right edge, the "2"
     * star on its G, r62_ta2g2; "Stylish!" still beside them toward the middle) */
    CALL(baRatingSide, 3)
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(15), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    SUBTRACT(LW(5), 50)
    ADD(LW(6), 200)
    SET_VALUE(LW(9), 520)
    CALL_CHILD(ba_frame_cam)
    CALL(baKeep, LW(3)) /* (the foe in the dance's picture: the pair alone left the foes out, r64_ta2bros) */
    CALL(evt_batstage_light_set_player_on, 0)
    WAIT_FRAMES(10)
    SET_VALUE(LW(8), 0)
    LABEL(10)
    CALL(baWhose, LW(8), LW(11))
    CALL(baWaitIdle, LW(11))
    /* (a hop that stays in the stage's opening: 1.0 x 24^2 / 8, about 72 high, its peak at 12 (the 30-frame one at
     * 0.7 was as high, but floaty); the 42-frame one went out of the top of the picture, r62_ta2b) */
    CALL(baArmStylish, LW(11), 12)
    CALL(baSquash, LW(11), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_J_1B"))
    CALL(btlevtcmd_GetPos, LW(11), LW(0), LW(1), LW(2))
    CALL(baBusy, LW(11), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_SetFallAccel, LW(11), FLOAT(1.0f))
        CALL(btlevtcmd_JumpPosition, LW(11), LW(0), LW(1), LW(2), 24, -1)
        CALL(baSquash, LW(11), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(11), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(11), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(11), LW(10))
    IF_INT_EQUAL(LW(10), 0)
        /* (the miss shows at once: the crowd's groan and the flop at the top; nothing showed it, r62_ta2b) */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_AnimeChangePose, LW(11), 1, STRING("M_D_2"))
        /* (and reads: a puff where the pose should have been and a squash as he flops; the build26 miss showed
         * ~0.8 s of nothing in the spotlight, r62_ta2d) */
        CALL(baSquash, LW(11), SQ_WINDUP)
        CALL(btlevtcmd_GetPos, LW(11), LW(0), LW(1), LW(2))
        ADD(LW(1), 30)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        GOTO(40)
    END_IF
    CALL(baStylishPose, LW(8), LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(11), 1, LW(5))
    CALL(baStylish, LW(11))
    /* (and its rating, in the top slot: beats 1-4 showed only the one "Stylish!", r64_ta2bros) */
    CALL_CHILD(ba_prize_here)
    /* (his brother hops for him: the next one up) */
    IF_INT_EQUAL(LW(11), LW(14))
        SET_VALUE(LW(12), LW(15))
    ELSE
        SET_VALUE(LW(12), LW(14))
    END_IF
    BA_JOLT
    ADD(LW(8), 1)
    IF_INT_LESS(LW(8), BEATS_ENCORE)
        GOTO(10)
    END_IF
    LABEL(40)
    CALL(baWaitIdle, -1)
    IF_INT_EQUAL(LW(10), 0)
        CALL_CHILD(ba_miss)
    END_IF
    /* the curtain call */
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_APPEAL)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_APPEAL)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_MARIO_APPEAL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_AudienceAppeal, LW(14))
    WAIT_FRAMES(24)
    CALL(evt_batstage_light_set_player_off)
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
    /* (the stomp in a fixed frame on Mario and the enemy, its rating beside him: EXCELLENT over the enemy ran
     * through Mario's bounce, r62_ta2d) */
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    SUBTRACT(LW(5), 50)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    ADD(LW(6), 180) /* (the rating beside him whole: GREAT's T cut at the edge, the star on its G, r62_ta2g) */
    SET_VALUE(LW(9), 520)
    CALL_CHILD(ba_frame_cam)
    /* the little stomp */
    SET_VALUE(LW(11), LW(14))
    CALL(baSpot, LW(11), LW(6), LW(7))
    CALL_CHILD(ba_ready)
    CALL(baWeapon, 0, LW(13))
    CALL(baArm, LW(14), 26)
    SET_VALUE(LW(6), 26)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(baPower, HIT_ENCORE, LW(14))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_NOT_EQUAL(LW(10), 0)
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
    END_IF
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_hop_home)
    END_SIBLING_EVENT
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

/* Every Bros. Attack: the target, the FP, the other's move; the move's own script with the ticker beside it;
 * both brothers home. */
EVT_BEGIN(bros_attack_event)
    SET_VALUE(LW(14), BTL_UNIT_SELF)
    SET_VALUE(LW(15), BTL_UNIT_SELF)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(baBegin, LW(12), LW(14), LW(15), LW(9))
    IF_INT_EQUAL(LW(9), -1)
        SET_VALUE(LW(14), BTL_UNIT_SELF)
        SET_VALUE(LW(15), BTL_UNIT_SELF)
        GOTO(99)
    END_IF
    CALL(baPaid, BTL_UNIT_SELF, -1, LW(10))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF) /* (once the move is sure: no FP lost) */
    CALL(baPaid, BTL_UNIT_SELF, LW(10), EVT_NULLPTR)
    CALL(btlevtcmd_StopWaitEvent, LW(14))
    CALL(btlevtcmd_StopWaitEvent, LW(15))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, LW(14), 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    BEGIN_SIBLING_EVENT
        CALL(baTick)
    END_SIBLING_EVENT
    SWITCH(LW(9))
        CASE_EQUAL(BA_LEAPFROG)
            CALL_CHILD(ba_leapfrog)
        CASE_EQUAL(BA_CATAPULT)
            CALL_CHILD(ba_catapult)
        CASE_EQUAL(BA_PINWHEEL)
            CALL_CHILD(ba_pinwheel)
        CASE_EQUAL(BA_EMBER)
            CALL_CHILD(ba_ember)
        CASE_EQUAL(BA_FAULT)
            CALL_CHILD(ba_fault)
        CASE_EQUAL(BA_PIGGYBACK)
            CALL_CHILD(ba_piggyback)
        CASE_EQUAL(BA_ENCORE)
            CALL_CHILD(ba_encore)
    END_SWITCH
    CALL(baWaitIdle, -1)
    /* (the last sign goes as they head home: fading over the walk read as an idle tail, Pinwheel r62_ta2g) */
    CALL(baRatingFade)
    CALL(baHomeInView, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_home_cam)
    END_IF
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_walk_home)
    END_SIBLING_EVENT
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_walk_home)
    CALL(baWaitIdle, -1)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(baEnd)
    CALL(btlevtcmd_ResetFaceDirection, LW(14))
    CALL(btlevtcmd_ResetFaceDirection, LW(15))
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, LW(14))
    CALL(btlevtcmd_StartWaitEvent, LW(15))
    RETURN
EVT_END()

/* --- The guard: scripts the event manager can run --- */

/* a script's sibling and inline blocks don't nest: evt_brother_evt / evt_inline_evt end a block at the FIRST end
 * opcode after it (no depth), so a block inside another splits wrong and the game runs a NULL script (Ember Fan's
 * pump watcher, r62_ta2b). 1 when sound; the words walked up to the script's end. */
static int scriptSound(const EvtWord* s, const char* name) {
    int depth = 0, n;
    for (n = 0; n < 20000; n++) {
        const u32 word = (u32)*s++;
        const int op = (int)(word & 0xFFFF);
        const int argc = (int)(word >> 16);
        if (op == OPCODE_END_SCRIPT) {
            return 1;
        }
        if (op == OPCODE_BROTHER_EVENT || op == OPCODE_BROTHER_EVENT_ID || op == OPCODE_INLINE_EVENT ||
            op == OPCODE_INLINE_EVENT_ID) {
            if (depth > 0) {
                printf("[bros] script %s nests a sibling or inline block: Bros. Attacks off\n", name);
                fflush(stdout);
                return 0;
            }
            depth++;
        } else if (op == OPCODE_END_BROTHER || op == OPCODE_END_INLINE) {
            depth--;
        }
        s += argc;
    }
    printf("[bros] script %s has no end: Bros. Attacks off\n", name);
    fflush(stdout);
    return 0;
}

static int scriptsSound(void) {
    static int checked = -1;
#define BA_SCRIPT(x) {x, #x}
    static const struct {
        const EvtWord* s;
        const char* name;
    } kScripts[] = {
        BA_SCRIPT(ba_strike),     BA_SCRIPT(ba_strike_all),  BA_SCRIPT(ba_prize_here), BA_SCRIPT(ba_ready),
        BA_SCRIPT(ba_hop_spot),   BA_SCRIPT(ba_hop_home),    BA_SCRIPT(ba_walk_home),  BA_SCRIPT(bros_attack_counter_after),
        BA_SCRIPT(ba_stomp_in),   BA_SCRIPT(ba_punch),       BA_SCRIPT(ba_punch_in),    BA_SCRIPT(ba_miss),       BA_SCRIPT(ba_tumble),
        BA_SCRIPT(ba_hitstop),    BA_SCRIPT(ba_cam),         BA_SCRIPT(ba_hop_pose),   BA_SCRIPT(ba_victory),     BA_SCRIPT(ba_cheer),      BA_SCRIPT(ba_pose_end),   BA_SCRIPT(ba_home_cam),   BA_SCRIPT(ba_line_cam),    BA_SCRIPT(ba_frame_cam),
        BA_SCRIPT(ba_pump),       BA_SCRIPT(ba_step_in),     BA_SCRIPT(ba_both_ready),  BA_SCRIPT(ba_leapfrog),   BA_SCRIPT(ba_catapult),
        BA_SCRIPT(ba_pinwheel),   BA_SCRIPT(ba_fire_trail),  BA_SCRIPT(ba_ember),      BA_SCRIPT(ba_fault),
        BA_SCRIPT(ba_piggyback),  BA_SCRIPT(ba_encore),      BA_SCRIPT(bros_attack_event),
    };
#undef BA_SCRIPT
    size_t i;
    if (checked < 0) {
        checked = 1;
        for (i = 0; i < sizeof(kScripts) / sizeof(kScripts[0]); i++) {
            if (!scriptSound(kScripts[i].s, kScripts[i].name)) {
                checked = 0;
            }
        }
    }
    return checked;
}
