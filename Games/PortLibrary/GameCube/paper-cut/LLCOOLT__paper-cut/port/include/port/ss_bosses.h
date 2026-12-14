#ifndef PORT_SS_BOSSES_H
#define PORT_SS_BOSSES_H

/* Sticker Star's bosses in Star Haven (port/src/aurora/ss_bosses_aurora.c; the setting "ss_bosses", on by default,
 * tagged Experimental; Games and mods > Sticker Star). With the player's own Paper Mario: Sticker Star linked
 * (port/include/port/sticker_star.h), eight of its bosses wait in Star Haven (pm64_haven_aurora.c's room, open with
 * this on even without a Paper Mario 64 ROM), one more after each chapter: Megasparkle Goomba, Tower Power Pokey,
 * Gooper Blooper, Petey Piranha, Mizzter Blizzard, Kamek, Bowser Jr., and Bowser after the last. Talk to one for a
 * turn-based fight on Rogueport's underground stage: a design of Paper Cut's own for TTYD's battles (there is no
 * Sticker Star decompilation, and nothing of that game's scripts is used; no Thing sticker is needed), drawn with
 * the linked game's own models and animations (portSsModelInstall), and its own boss themes playing.
 * A loss is no Game Over; the first win of each gives a badge (GSW SS_BOSSES, save_words.h), every win its coins
 * and Star Points. Off online and in replays. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_SS_BOSS_COUNT 8

/* the setting on, Sticker Star linked (portSsOn), not online or in a replay */
int portSsBossesOn(void);
/* portSsBossesOn and the story far enough for Star Haven (chapter 1): pm64_haven_aurora.c opens the room for it */
int portSsBossesHaven(void);
/* start-up (pm64_media_aurora.c): the texts, the Tattle entries, the room's hooks */
void portSsBossesInit(void);
/* win_log.c's Tattle card: unit type kind is one of these bosses in its fight now (its card shows its name alone,
 * not the stand-in unit type's number) */
int portSsBossTattleCardIs(int kind);
/* boss b (0 Megasparkle Goomba .. 7 Bowser, the order above) beaten on this file: 1. For other features' rewards
 * (a reward per refight stays finite: each boss's first win counts once). */
int portSsBossBeaten(int b);

#ifdef __cplusplus
}
#endif

#endif
