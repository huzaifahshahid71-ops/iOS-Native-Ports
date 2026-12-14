/* Level sync (port/include/port/toggles.h): an enemy below Mario's level is
 * brought up to it, in the post-game and on New Game+ files (or always), so
 * a high-level Mario still has fights worth the name. Everything here is a
 * function of the game's own state and the setting, which online takes from
 * the host: both games scale the same enemies the same way. */
#include "port/toggles.h"
#include "port/gameplus.h"
#include "port/settings.h"
#include "port/versus.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>

#define HP_STEP 10      /* % more HP per level below Mario */
#define HP_MAX 400      /* at most this % */
#define ATTACK_LEVELS 6 /* 1 more damage per this many levels below */
#define ATTACK_MAX 6
#define NG_PLUS_AHEAD 8 /* levels above the chapter's usual: a New Game+ file */

static int setting(void) {
    static int* sMode;
    if (sMode == NULL) {
        sMode = portSettingsDeclare("level_sync", 0, 0, 2);
    }
    return *sMode;
}

/* the level a Mario usually has by this point of the story (a little above the
 * chapter's enemies, as most players have him) */
static int usualLevel(int story) {
    static const struct {
        int story, level;
    } kChapters[] = {
        {STORY_STG8_00_START, 27}, {STORY_STG7_00_START, 24},          {STORY_STG6_00_START, 21},
        {STORY_STG5_00_LOGBOOK, 18}, {STORY_STG4_00_WELCOME_TO_STAGE_4, 15}, {STORY_STG3_00_WELCOME_TO_GLITZVILLE, 12},
        {STORY_STG2_00_BOGGLY_WOODS, 9}, {STORY_STG1_00_PETAL_MEADOWS, 5},
    };
    size_t i;
    for (i = 0; i < sizeof(kChapters) / sizeof(kChapters[0]); i++) {
        if (story >= kChapters[i].story) {
            return kChapters[i].level;
        }
    }
    return 3; /* the prologue */
}

/* Mario's level when level sync applies now, else 0 */
static int syncLevel(void) {
    const int mode = setting();
    PouchData* pouch;
    int story;
    if (mode == 0 || portConsoleAccurate() || portVersusOn() || gp == NULL || (pouch = pouchGetPtr()) == NULL) {
        return 0;
    }
    story = swByteGet(GSW_STORY_PROGRESS);
    if (mode == 2 || story >= STORY_STG9_02_RETURN_TO_ROGUEPORT || pouch->level >= usualLevel(story) + NG_PLUS_AHEAD) {
        return pouch->level;
    }
    return 0;
}

/* Higher stat caps (port/include/port/gameplus.h): a Mario whose HP, FP and BP go on growing past the original's
 * caps meets enemies whose ceilings grow with them: twice as high with the caps doubled, none (the level gap's
 * own, at most 98 levels: about 11x HP, 16 more damage) with the caps up to 999 */
static int hpMax(void) {
    const int scale = portStatCapScale();
    return scale == 0 ? 100 + HP_STEP * 98 : HP_MAX * scale;
}

static int attackMax(void) {
    const int scale = portStatCapScale();
    return scale == 0 ? 98 / ATTACK_LEVELS : ATTACK_MAX * scale;
}

int portLevelSyncHp(int hp, int kindLevel) {
    const int level = syncLevel();
    int percent, r;
    if (level <= kindLevel || kindLevel <= 0 || hp <= 0) {
        return hp;
    }
    percent = 100 + HP_STEP * (level - kindLevel);
    percent = percent > hpMax() ? hpMax() : percent;
    r = (hp * percent + 50) / 100;
    printf("[level_sync] enemy level %d to %d: HP %d -> %d (%d%%)\n", kindLevel, level, hp, r, percent);
    fflush(stdout);
    return r;
}

int portLevelSyncLevel(int level) {
    const int mario = syncLevel();
    /* his level (the Star Points: portLevelSyncExp) */
    return mario > 0 && level > 0 && level < mario ? mario : level;
}

int portLevelSyncOn(void) {
    return syncLevel() > 0;
}

/* #113: an enemy's kind level sits well above the Mario who meets it (a Goomba is level 7, a chapter-8 X-Naut
 * about 32), so "his level" (or two above it, as up to 0.6.0) paid 0 or 1 a fight: BtlUnit_GetExp gives half
 * the levels an enemy is over Mario. A fight at a matched level pays as the game's own first one does, a
 * level-1 Mario against a level-7 Goomba: EVEN_GAP levels, 3 Star Points an enemy (4 in a group of 5), plus
 * its kind's bonus; never less than the game itself would give. */
#define EVEN_GAP 6

int portLevelSyncExp(int exp, int bonusExp, int foes) {
    const float scale = foes <= 2 ? 1.0f : foes == 3 ? 1.1f : foes == 4 ? 1.3f : 1.5f;
    int even;
    if (syncLevel() <= 0) {
        return exp;
    }
    even = (int)(scale * (float)EVEN_GAP / 2.0f) + bonusExp;
    if (even > exp) {
        printf("[level_sync] star points %d -> %d (%d foes)\n", exp, even, foes);
        fflush(stdout);
        return even;
    }
    return exp;
}

int portLevelSyncDamage(int damage, int kindLevel) {
    const int level = syncLevel();
    int more;
    if (level <= kindLevel || kindLevel <= 0 || damage <= 0) {
        return damage;
    }
    more = (level - kindLevel) / ATTACK_LEVELS;
    return damage + (more > attackMax() ? attackMax() : more);
}
