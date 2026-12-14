#pragma once
/* The other games' bosses' strikes, read from what is drawn (spm_bosses_aurora.c, ss_bosses_aurora.c; Aurora only).
 *
 * Their moves are played on their own models' animations, picked from the linked discs, so the frame an animation
 * touches its target isn't known ahead. TTYD lands a hit, and so judges its guard, on the frame its attacker touches
 * (unit_boss_koopa.c's bite, unit_boss_gonbaba.c's stomp): these read that frame from the model's own joints as it is
 * drawn (its pose's world positions), so the hit and the guard come with the touch the player sees:
 *  - a lunge (a bite, a swipe, a ram): the first frame a joint is inside the target's box, else the frame its
 *    reach toward the target stops growing (the swing's end);
 *  - a stomp onto the target or a landing: its joints up (the one that rises most, against its own start: a still
 *    tail or a prop below can't hide the leap) and back down near where they began.
 * A group the draw skips (hidden, or under a hidden one) keeps an old place in the pose's buffer: the buffer is marked
 * after each read, and a place not drawn again is left out.
 * And where a lunge stands: face to face with its target, its own front (its joints) a step short of it. */

struct BattleUnit;
struct BattleWeapon;
struct BattleUnitPart;

/* (BOSS_STRIKE_AREA: an attack on everyone's strike, for the tests' tell: bossfx_check.h) */
/* (BOSS_STRIKE_CAST: a spell at range, a snap or a point: what's seen is its cast pose, the frame it is marked) */
enum {
    BOSS_STRIKE_LUNGE = 1,
    BOSS_STRIKE_STOMP = 2,
    BOSS_STRIKE_LAND = 3,
    BOSS_STRIKE_AREA = 4,
    BOSS_STRIKE_THROW = 5,
    BOSS_STRIKE_CAST = 6
};

#define TELLS_JOINTS 4096 /* (the points read: its drawn shapes' vertices (a few of each), by vertex; or its groups) */

typedef struct BossStrike {
    int kind;
    int frames;    /* frames watched */
    int touching0; /* the fewest of its points in the target's box since it began */
    int seen;      /* a frame with its joints read */
    float dir;     /* toward the target: -1, 1 */
    float leadMin, leadMax; /* its reach toward the target (the joint moved furthest toward it from its own start):
                               drawn back to, thrown out to since */
    float upMax;            /* the most any joint has risen over its own start */
    float high0, highMax;   /* its top: at the start, the most since */
    int above;              /* a stomp: all of it over the target's head (then down onto it is the touch) */
    unsigned char had[TELLS_JOINTS];
    float y0[TELLS_JOINTS]; /* each joint's height on the first frame it was read */
    float x0[TELLS_JOINTS]; /* and its x */
} BossStrike;

/* its joints' world places recorded from its next draw on (its part 1's pose; again after a form change) */
void portBossTellsTrack(const struct BattleUnit* self);
/* a strike of the kind begins on target */
void portBossStrikeBegin(BossStrike* s, const struct BattleUnit* self, const struct BattleUnit* target, int kind);
/* each frame after: 1 on the frame it touches */
int portBossStrikeContact(BossStrike* s, const struct BattleUnit* self, const struct BattleUnit* target);
/* where a lunge stands (x) to strike target: its front a step short of the target's near side */
float portBossStandOff(const struct BattleUnit* self, const struct BattleUnit* target);
/* its joints' world places now (up to max), how many */
int portBossJoints(const struct BattleUnit* self, float (*out)[3], int max);
/* the lowest and highest of its joints now, and how far its front reaches toward dir; 0: none read */
int portBossJointsNow(const struct BattleUnit* self, float dir, float* low, float* high, float* lead);
/* its point risen most over its own start now (a strike's): how far up, its x ahead of its unit (toward the target) */
float portBossRiser(const BossStrike* s, const struct BattleUnit* self, float* ahead);

/* A shot of the whole stage that holds the boss (all its joints) and its target, as TTYD's own bosses get the stage
 * view (mode 0) for a move on everyone: the stage view itself when it holds them, else the stage from further back
 * (mode 3, a 30-frame move). leap 1: it will jump (a stomp, a landing), room kept above it for the leap's top and
 * its highest yet; 2: its highest yet (a single hit by one that leaps in its animations: portBossTall). */
void portBossShot(const struct BattleUnit* self, const struct BattleUnit* target, int leap);
/* 1: it has been seen this fight reaching higher than a close two-shot (mode 8) holds (a leap in its animations:
 * Megasparkle Goomba's), so its moves get portBossShot instead */
int portBossTall(const struct BattleUnit* self);

/* 1: a ball of magic (Magic1N64: boss_looks.h's MAGIC) is in target's box now (a throw with no prop of its own:
 * its hit as it gets there, wherever it was sent from) */
int portBossMagicIn(const struct BattleUnit* target);

/* A bite authored on a boss's own neck (Fracktail: its spine is a chain of joints, "joint122" to "joint151", its
 * head on the last; none of its animations brings the head down): the last joints of its longest joint chain bent
 * further about their own z, a part animation (its body as drawn, no whole-sprite transform), the head brought
 * down onto its target.
 * portBossBitePlan: 1 it has such a neck; out: where it stands (x) so its bent head comes down onto target, and the
 * bend (degrees, its sign the way that lowers the head) that brings it to the target's head. portBossBend: its bend
 * now (0: none). */
int portBossBitePlan(const struct BattleUnit* self, const struct BattleUnit* target, float* standX, float* deg);
void portBossBend(const struct BattleUnit* self, float deg);
float portBossBendNow(const struct BattleUnit* self);

/* A refight keeps up with Mario. These bosses wait in Star Haven for good, met after their chapter or long after,
 * and their moves' power is set for Mario at their point (a first playthrough's level there: 4 + 2 per chapter); a
 * Mario far past it (a finished file's level 30 and Defend Plus) took nothing from them ("none of them could hurt
 * me", a playtest's). Each fight sets the boss's chapter: its moves hit 1 harder for each 4 levels Mario is past
 * that point (6 at most); then the Gameplay tab's difficulty scales the hit as any foe's. */
void portBossRefightSet(const char* boss, int chapter);
/* the moves' power (their hpDamageFn): hpDamageWork[0] and the refight's own */
int portBossRefightPower(struct BattleUnit* attacker, struct BattleWeapon* weapon, struct BattleUnit* target,
                         struct BattleUnitPart* part);
