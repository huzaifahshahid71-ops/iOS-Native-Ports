#ifndef PORT_SORRY_H
#define PORT_SORRY_H

/* Sorry, Mario (port/src/common/sorry_pc.c): after the story, the chapter 4 villains say sorry. A tester's idea
 * (Discord #playtest-reports, 0.7.0): "in post game doopliss is at his steeple and vivians sisters are at twilight
 * town and all 3 are sorry".
 *
 * The game has none of it: Beldam and Marilyn are seen once after the story, in the epilogue's Twilight Town scene
 * (usu_00.c epilogue_evt, story 402: they come to Vivian and go again), and Doopliss only in the credits (end_00);
 * from the return to Rogueport on (story 405) neither the steeple nor the town has them.
 *
 * Where and when: once the story is over and Mario is back in Rogueport (STORY_STG9_02_RETURN_TO_ROGUEPORT: past
 * the epilogue's scenes in these rooms), Doopliss stands on Creepy Steeple's top floor (jin_04), on his own rug in
 * the room where Mario first met him, and Beldam and Marilyn float in Twilight Town's west square (usu_00). Always
 * there then (no setting: they are people of the world, not a feature); not in a mode's run, a replay or online.
 *
 * Each says sorry once, in character (Doopliss sulky, then theatrical; Beldam grudging; Marilyn grunts), with a
 * line between them and Vivian when she is the partner out; after that a short line of their own. The apology heard
 * is kept on the file (PORT_GSWF_PG_SORRY_*). Goombella's field Tattle of each is Paper Cut's own (the NPC's name as
 * its tag). The game's own models, tribes and poses (npc_data.c: ランペル, マジョリン, マリリン), so the speaker's name
 * tag is the game's (who_speaks.h).
 *
 * Logs: "[sorry] ..." (set, the talk, the apology heard). Tests: $TTYD_SORRY_SPOT_<DOOPLISS|BELDAM|MARILYN>="x,y,z"
 * places one elsewhere (placement checks). */

#ifdef __cplusplus
extern "C" {
#endif

/* start-up, once (Aurora's playmodes start, headless main): the field frame's hook */
void portSorryRegister(void);

#ifdef __cplusplus
}
#endif

#endif
