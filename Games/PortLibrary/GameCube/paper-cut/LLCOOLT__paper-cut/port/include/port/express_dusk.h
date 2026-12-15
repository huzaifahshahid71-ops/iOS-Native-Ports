#ifndef PORT_EXPRESS_DUSK_H
#define PORT_EXPRESS_DUSK_H

/* Dusk rides on the Excess Express (port/src/common/express_dusk_pc.c; Modes > After the story, off by
 * default, Experimental; GitHub #95). */

#ifdef __cplusplus
extern "C" {
#endif

/* The setting's key: "pg_express_dusk". On, after chapter 6 (STORY_STG6_57_A_MAIL_FROM_PEACH and on) a ride
 * that leaves Rogueport or Poshley Heights starts at dusk: the map change into the train's first car
 * (rsh_02_a, entrance "nidome_start") goes to its dusk part (rsh_02_b). seq_mapChangeInit calls this with its
 * next map and entrance; it changes map (0x20 bytes) in place. */
void portExpressDuskMapChange(char* map, const char* bero);
/* the setting is on now (not online, not in a replay) */
int portExpressDuskOn(void);

#ifdef __cplusplus
}
#endif

#endif
