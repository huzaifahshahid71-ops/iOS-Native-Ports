#ifndef PORT_HEADS_UP_H
#define PORT_HEADS_UP_H

/* A heads-up before you miss something (the setting "missable_headsup", on by default; Experimental
 * "missable_headsup"; port/src/aurora/heads_up_aurora.c). Missing a Tattle for good is the one way 100% is lost:
 * a foe met in no ordinary fight (a boss, a boss's company, a Glitz Pit fighter whose match comes once; port/
 * include/port/game_tables.h portEnemyOneTime) can only be Tattled in its own fight. When a battle starts with one
 * the Tattle Log hasn't, and Goombella is in the party, a card at the top says so for a few seconds, never naming
 * the foe: "You may never meet a foe here again. Tattle it while you can!" Once a battle; not where the fight can
 * be had again (a mode's, a raid's, a Glitz Pit career's or exhibition's), in a replay or online. Draw-only. Logged "[headsup] ...".
 *
 * What's left for later: the Troubles and badges a chapter's end closes (the game has almost none, and each needs
 * its own hand-checked line). */

#ifdef __cplusplus
extern "C" {
#endif

int portHeadsUpOn(void);
/* 1: the Tattle Log has unit (BattleUnitType) or one Tattled with it */
int portTattleLogHas(int unit);
void portHeadsUpFrame(void);

#ifdef __cplusplus
}
#endif

#endif
