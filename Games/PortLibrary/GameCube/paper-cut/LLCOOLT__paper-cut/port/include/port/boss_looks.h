#pragma once
/* The looks of the other games' bosses' moves in flight (spm_bosses_aurora.c, ss_bosses_aurora.c): what travels
 * from the boss to its target, or over everyone, between its wind-up and its hit, played from TTYD's own effect
 * library (its PM64 effects among them, as pm64_bosses_aurora.c's looks). Aurora only. */

struct BattleUnit;

enum {
    BOSS_LOOK_NONE,
    BOSS_LOOK_MAGIC,      /* a ball of magic flown from its hand to the target (Magic1, the shape spell's) */
    BOSS_LOOK_DARK_ORB,   /* the same, dark, with a dark ring where it lands (Count Bleck's void) */
    BOSS_LOOK_FIRE,       /* a breath of fire from its mouth over the target(s) (BreathFire's stream) */
    BOSS_LOOK_ICE_BREATH, /* the stream in white and ice blue, snow dust where it lands */
    BOSS_LOOK_INK,        /* a jet of ink at the target (the water gun's, dark) */
    BOSS_LOOK_QUAKE,      /* dust rolling along the floor from it to everyone, rubble at their feet */
    BOSS_LOOK_SWEEP,      /* dust thrown along the floor from it to everyone (a tail, a body thrown across) */
    BOSS_LOOK_ROCKS,      /* rocks from above onto everyone (Gareki) */
    BOSS_LOOK_SNOW,       /* snow from above onto everyone, snow dust at their feet */
    BOSS_LOOK_LEAVES,     /* leaves blown over everyone */
    BOSS_LOOK_SPARKLE,    /* stardust over everyone */
    BOSS_LOOK_DARK_WAVE,  /* a dark ring at it and a dark flash over everyone */
    BOSS_LOOK_FIRE_PILLAR,/* pillars of fire at everyone's feet (Hibashira) */
    BOSS_LOOK_BLAST,      /* a blast over everyone (an explosion each) */
    BOSS_LOOK_COINS,      /* coins (rubees) raining onto everyone */
    BOSS_LOOK_SPELLS,     /* a ball of magic at each of everyone */
    BOSS_LOOK_GREEN_FLAME,/* green fire falling onto the target, dust where it lands (Mr. L's Green Thunder) */
    BOSS_LOOK_COUNT
};

/* plays the look from `self` to `target` (NULL: at everyone on the player's side); fire and forget */
void portBossLook(int look, const struct BattleUnit* self, const struct BattleUnit* target);
/* the frames from a move's strike until its look reaches the target(s), where its hit (and its guard) lands: a ball
 * of magic flies 24 frames, a breath's stream about 16; a rock falls 29, leaves, snow and green fire 12;
 * dust, a flash, stardust, coins and the rest are there at once (4) */
int portBossLookArrival(int look);
/* its landing on the target(s), at its arrival (the hit's frame): snow's and green fire's dust at their feet as it
 * comes down on them (put there with the look, it showed before the fall) */
void portBossLookLand(int look, const struct BattleUnit* self, const struct BattleUnit* target);
/* its name, for the logs */
const char* portBossLookName(int look);
