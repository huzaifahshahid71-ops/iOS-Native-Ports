/* Buddy mode (port/include/port/play_together.h): co-op players as helpers who take no damage, guard by
 * themselves and can't run from a fight. Which character a player plays in battle is second_player_pc.c's
 * (portSecondPlayerPlayerFor: the controller that guards a unit, or plays its turn); this only asks it, so the
 * same character is a helper's in every game of a shared battle (the controllers and the host's setting are
 * every game's alike). Plain C, every build. */
#include "port/play_together.h"
#include "port/ac_cue.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include <stdio.h>

static int mode(void) {
    static int* sMode;
    if (sMode == NULL) {
        sMode = portSettingsDeclare("buddy_mode", 0, 0, 2);
    }
    return sMode != NULL ? *sMode : 0;
}

/* controller index (1-3) is a helper's under the setting */
static int helper(int pad) {
    const int m = mode();
    return pad >= 1 && pad <= 3 && (m == 2 || (m == 1 && pad == 1));
}

/* the player (controller 1-3) who plays unit as a helper: guard 1 its guards, 0 its turn; 0 none */
static int helperOf(BattleUnit* unit, int guard) {
    int pad;
    if (unit == NULL || unit->alliance != 0 || portVersusOn()) {
        return 0;
    }
    pad = portSecondPlayerPlayerFor(unit, guard);
    return helper(pad) ? pad : 0;
}

int portBuddyDamage(BattleUnit* target, int damage) {
    const int pad = damage > 0 ? helperOf(target, 1) : 0;
    if (damage > 0) {
        portRuleTrace("buddy_mode", mode() != 0, pad != 0 ? "player %d's character takes no damage (%d)"
                                                          : "a hit of %d on a character no helper plays (%d)",
                      pad != 0 ? pad + 1 : damage, damage);
    }
    if (pad == 0) {
        return damage;
    }
    printf("[buddy] %dP's character: %d damage taken away\n", pad + 1, damage);
    fflush(stdout);
    return 0;
}

int portBuddyGuard(BattleUnit* unit, int defenceResult) {
    const int pad = helperOf(unit, 1);
    portRuleTrace("buddy_mode", mode() != 0, pad != 0 ? "player %d's character's guard (judged %d)"
                                                      : "a guard as ever (judged %d)",
                  pad != 0 ? pad + 1 : defenceResult, defenceResult);
    if (pad == 0 || defenceResult >= 4) {
        return defenceResult; /* (a guard or a Superguard of the player's own stays theirs) */
    }
    printf("[buddy] %dP's character guards by itself\n", pad + 1);
    fflush(stdout);
    return 4;
}

int portBuddyNoEscape(BattleUnit* unit) {
    const int pad = helperOf(unit, 0);
    portRuleTrace("buddy_mode", mode() != 0, pad != 0 ? "Run Away greyed on %dP's turn" : "Run Away as ever (%d)",
                  pad != 0 ? pad + 1 : 1);
    return pad != 0;
}
