#ifndef PORT_PLAZA_TOADETTE_H
#define PORT_PLAZA_TOADETTE_H

/* Toadette back in Rogueport's plaza after the story (port/src/aurora/plaza_toadette_aurora.c; a tester's idea,
 * on always, no setting of its own). The Toadette who taught Mario the Ultra Hammer in the plaza (gor_01's
 * キノピコ, the key-item lessons' teacher, the game's c_jpiko_p model; the remake's own with the remake look) stands
 * near where its chest fell, once the story is over (GSW_STORY_PROGRESS at STORY_STG8_END_AFTER_THE_BATTLE or
 * later), and is glad to see him again: a few lines the first time each run, one after. Placed by port/include/
 * port/world_people.h (never online, in a replay, or while Mario hasn't the controls). Logged "[toadette] ...". */

#ifdef __cplusplus
extern "C" {
#endif

void portPlazaToadetteInit(void);

#ifdef __cplusplus
}
#endif

#endif
