/* Story mode's battles (Accessibility, "story_mode"; port/include/port/rules.h): every battle plays itself.
 * Each time Mario or the partner is to choose a command, the versus computer chooses it (at its hardest, no Star
 * Powers: versus_cpu_aurora.c, as the story tests' auto battler does), and the action commands and guards are
 * automatic (portGameplus's answer for the assists meanwhile). An item only when Mario or the partner is close to
 * a knock-out; Run Away when nothing the side has hurts any foe (never from a fight the game forbids it in). A
 * lesson (Frankly's, the partners' first fights) ends itself or does its own move. Not in versus fights, and never
 * with the story tests' own auto battler ($TTYD_AUTO_BATTLE). A host hook on the battle's command menu, before
 * every mod's. */
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/rules.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/npcdrv.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <stdlib.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define HARMLESS_COMMANDS 6 /* commands running where nothing hurt a foe: Run Away */

static int sCommands; /* commands chosen this battle */
static const BattleWork* sBattle;
static int sThink;    /* a lesson's: frames before its choice */

static int active(void) {
    static int sTests = -1;
    if (sTests < 0) {
        const char* v = getenv("TTYD_AUTO_BATTLE");
        sTests = v != NULL && atoi(v) != 0;
    }
    return !sTests && portStoryModeBattle();
}

/* a lesson's battle: the menu limited by the lesson's flags (battle.h) */
static int lecture(const BattleWork* wp) {
    return (wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_JUMP | BATTLE_FLAG_LECTURE_HAMMER |
                         BATTLE_FLAG_LECTURE_SPECIAL | BATTLE_FLAG_LECTURE_MENU | BATTLE_FLAG_LECTURE_STEP2)) != 0;
}

/* BattleCommandInit, before: a command to choose */
static int commandInitPre(BattleWork** wp) {
    if (!active()) {
        return 0;
    }
    portVersusCpuCommandBegins();
    if (*wp != sBattle) {
        sBattle = *wp;
        sCommands = 0;
        portVersusCpuAutoReset();
        printf("[story mode] a battle plays itself\n");
        fflush(stdout);
    }
    sCommands++;
    return 0;
}

/* BattleCommandInput, before, each frame of the choice */
static int commandInputPre(s32* r, void** work) {
    BattleWork* wp = (BattleWork*)*work;
    BattleUnit* unit;
    (void)r;
    if (!active() || wp == NULL) {
        return 0;
    }
    unit = BattleGetUnitPtr(wp, wp->activeUnitId);
    if (unit == NULL || unit->alliance != 0) {
        return 0;
    }
    if (lecture(wp)) {
        /* "End Lesson" when the menu has it; a step that allows one move: the lesson's own; everything locked:
           nothing, the lesson goes on by itself */
        if ((wp->flags & BATTLE_FLAG_LECTURE_MENU) &&
            !(wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_STEP2)) && wp->commandMenu.state == 2) {
            if (++sThink >= 30) {
                sThink = 0;
                portVersusCpuLectureEnd(wp, unit);
            }
        } else if (!(wp->flags & BATTLE_FLAG_LECTURE_LOCK_ALL)) {
            portVersusCpuAutoBoost(1);
            portVersusCpuCommandAuto(wp, unit, 0);
        }
        return 0;
    }
    if (portVersusCpuAutoHarmless() >= HARMLESS_COMMANDS &&
        !(wp->fbatInfo != NULL && wp->fbatInfo->setup != NULL &&
          (wp->fbatInfo->setup->battleFlags & NPC_BATTLE_NO_ESCAPE))) {
        portVersusCpuEscape(wp, unit); /* (nothing it has hurts these foes) */
        return 0;
    }
    {
        BattleUnit* mario = BattleGetMarioPtr(wp);
        BattleUnit* party = mario != NULL ? BattleGetPartnerPtr(wp, mario) : NULL;
        const int items = (mario != NULL && mario->currentHp * 4 <= mario->maxHp) ||
                          (party != NULL && party->currentHp > 0 && party->currentHp * 4 <= party->maxHp);
        portVersusCpuAutoBoost(1);
        portVersusCpuCommandAuto(wp, unit, items); /* (once it has chosen, the menu's own last step attacks) */
    }
    return 0;
}

void portStoryModeRegister(void) {
    portModHostAddHook(0, kSlot_BattleCommandInit, (void*)commandInitPre);
    portModHostAddHook(0, kSlot_BattleCommandInput, (void*)commandInputPre);
}
