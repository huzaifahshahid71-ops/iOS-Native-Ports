/* Challenge rules (port/include/port/gameplus.h; the Challenges tab's
 * presets and switches: port/settings/features/challenges.cpp). Each is a
 * declared setting, off by default, checked by the battle code in small
 * TARGET_PC blocks:
 *   challenge_ohko            any enemy hit that does damage knocks Mario or
 *                             the partner out (battle_damage.c)
 *   challenge_guard           1: no Guard (a Superguard still works), 2:
 *                             neither (battle_ac.c)
 *   challenge_commands        1: attack commands' windows as with 2
 *                             Unsimplifiers, 2: as with 3 (battle_ac.c)
 *   challenge_no_battle_items the Items command is greyed out in battle
 *                             (battle_seq_command.c)
 * and the run rules (port/include/port/run_rules.h, run_rules_pc.c):
 *   challenge_no_levels       battles give no Star Points: Mario never
 *                             levels up
 *   challenge_one_partner     only the file's first partner fights
 *   challenge_no_badges       no badge can be worn
 *   challenge_permadeath      a partner knocked out in battle never fights
 *                             again on that file
 *   challenge_first_partner   (with permadeath) only each chapter's first
 *                             partner may fight
 *   challenge_fresh_seed      (with permadeath) each new file takes a new
 *                             randomizer seed */
#include <stdio.h>
#include <string.h>
#include "port/gameplus.h"
#include "port/lua_mods.h"
#include "port/rules.h"
#include "port/settings.h"

static const struct {
    const char* key;
    int def, min, max;
} kChallenges[] = {
    {"challenge_ohko", 0, 0, 1},
    {"challenge_guard", 0, 0, 2},
    {"challenge_commands", 0, 0, 2},
    {"challenge_no_battle_items", 0, 0, 1},
    {"challenge_no_levels", 0, 0, 1},
    {"challenge_one_partner", 0, 0, 1},
    {"challenge_no_badges", 0, 0, 1},
    {"challenge_permadeath", 0, 0, 1},
    {"challenge_first_partner", 0, 0, 1},
    {"challenge_fresh_seed", 0, 0, 1},
};
#define CHALLENGES ((int)(sizeof(kChallenges) / sizeof(kChallenges[0])))

void portChallengeDeclare(void) {
    static int sDone;
    size_t i;
    if (sDone) {
        return;
    }
    sDone = 1;
    for (i = 0; i < sizeof(kChallenges) / sizeof(kChallenges[0]); i++) {
        portSettingsDeclare(kChallenges[i].key, kChallenges[i].def, kChallenges[i].min, kChallenges[i].max);
    }
}

/* a mode's own rules (portChallengeOverride): in memory only, so no settings save, quit or crash keeps them */
static int sOverride[CHALLENGES] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
_Static_assert(CHALLENGES == 10, "sOverride: one -1 a rule");

static int overrideIndex(const char* key) {
    size_t i;
    for (i = 0; key != 0 && i < sizeof(kChallenges) / sizeof(kChallenges[0]); i++) {
        if (strcmp(kChallenges[i].key, key) == 0) {
            return (int)i;
        }
    }
    return -1;
}

void portChallengeOverride(const char* key, int value) {
    const int i = overrideIndex(key);
    if (i >= 0) {
        sOverride[i] = value < 0 ? -1 : value > kChallenges[i].max ? kChallenges[i].max : value;
    }
}

int portChallenge(const char* key) {
    int* v;
    int rule;
    const int o = overrideIndex(key);
    portChallengeDeclare();
    if (portLuaRule(key, &rule)) {
        return rule; /* a Lua mod's rules.set (port/include/port/lua_mods.h) */
    }
    v = portSettingsFind(key);
    if (o >= 0 && sOverride[o] >= 0 && (v == 0 || *v < sOverride[o])) {
        return sOverride[o]; /* a mode's rule (the Pit of 1000's layers), at least the player's own */
    }
    if (v != 0 && *v != 0) { /* the first time each rule is found on (the tests' signal) */
        static const char* sTold[CHALLENGES];
        size_t i = 0;
        while (i < CHALLENGES && sTold[i] != 0 && strcmp(sTold[i], key) != 0) {
            i++;
        }
        if (i < CHALLENGES && sTold[i] == 0) {
            sTold[i] = key;
            printf("[challenge] %s: on (%d)\n", key, *v);
        }
    }
    return v != 0 ? *v : 0;
}

int portChallengeDamage(int damage, int targetHp) {
    if (damage > 0 && targetHp > damage) {
        portRuleTrace("challenge_ohko", portChallenge("challenge_ohko"), "a hit of %d on %d HP: %d taken", damage,
                      targetHp, portChallenge("challenge_ohko") ? targetHp : damage);
    }
    if (damage > 0 && portChallenge("challenge_ohko") && targetHp > damage) {
        printf("[challenge] one-hit KO: %d damage made %d\n", damage, targetHp);
        return targetHp;
    }
    return damage;
}

int portChallengeGuard(int result) {
    const int g = portChallenge("challenge_guard");
    /* 4: a Guard, 5: a Superguard; 2: not guarded (battle_ac.c) */
    if (result == 4 || result == 5) {
        portRuleTrace("challenge_guard", g != 0, "a %s (Guarding %d): %s", result == 4 ? "Guard" : "Superguard", g,
                      (g >= 1 && result == 4) || (g >= 2 && result == 5) ? "refused" : "taken");
    }
    if ((g >= 1 && result == 4) || (g >= 2 && result == 5)) {
        printf("[challenge] guarding: a %s refused\n", result == 4 ? "Guard" : "Superguard");
        result = 2;
    }
    return portLuaGuardResult(result); /* Lua mods' "guard_result" */
}

int portChallengeCommandLevel(int level) {
    static int sTold;
    const int c = portChallenge("challenge_commands");
    const int was = level;
    level += c == 0 ? 0 : c == 1 ? 2 : 3;
    if (level > 6) {
        level = 6;
    }
    portRuleTrace("challenge_commands", c != 0, "an attack command at level %d (was %d)", level, was);
    if (level != was && !sTold) {
        sTold = 1;
        printf("[challenge] attack command level %d -> %d\n", was, level);
    }
    return portLuaCommandLevel(level); /* Lua mods' "command_level" */
}
