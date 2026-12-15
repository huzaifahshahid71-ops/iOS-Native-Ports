#ifndef PORT_WORLD_NPC_CLEAR_H
#define PORT_WORLD_NPC_CLEAR_H

#include <stddef.h>

/* In-world mode NPCs never stand in the story's way (port/src/common/world_npc_clear_pc.c).
 *
 * Paper Cut's own people in the game's rooms (the Modes-in-the-world hosts, the Box Office's usher, the merchants,
 * the PM64 partners and bosses, the post-game's people, the card players' X-Naut...: an NPC named pc_..., pb_... or
 * pg_...) must never take an A press meant for the story: a way out, a door or another A spot, or one of the game's
 * own people. (pm64run_39b: the usher on gor_03's way north took the A meant for the road; pm64run_49b: the Puni
 * Elder, his talk switched off by the story for Bowser's visit, was given the card offer and took Bowser's A at the
 * planter.)
 *
 *   portWorldSpotBlocks   the spot check a host's place passes before it is set (no way out, door or A spot,
 *                         person, block or item near; world_entrances_aurora.c's, for every spawner)
 *   portWorldNpcAuditFrame  each field frame (gameplus_pc.c): once per room visit, each of our NPCs standing there
 *                         is checked: the ring Mario can talk to it from (npcdrv.c's reach: half Mario's width and
 *                         its own, and 10) must not meet a way out's hit object, a door or other A spot, or a
 *                         talkable person of the game's. Logged "[worldnpc] NAME in MAP: clear ..." or
 *                         "[worldnpc] OVERLAP NAME in MAP: ..." (the lint: rows worldnpc_audit_*); an overlap is
 *                         also mended at once: its width (so its reach) shrunk until clear, else its talk taken
 *                         away in this room, so the story's thing always wins.
 *
 *   (the stand check, the same frame) where each of ours stands as a player sees it: on the floor (not in a counter
 *                         or wall), no body of the game's people against it or in one line with it toward the camera
 *                         (watched a while: clerks walk their counters), and ($TTYD_WORLDNPC_REACH=1, the placement
 *                         rows) one Mario can walk up to from where he came in. Logged "[worldnpc] MISPLACED NAME in
 *                         MAP at x y z: why" (rows fail on it), else "[worldnpc] stand NAME in MAP ...: clear".
 *
 * $TTYD_WORLDNPC_AUDIT=0 turns the audit off (its lines and its mending, the stand check's too). */

#ifdef __cplusplus
extern "C" {
#endif

/* one of Paper Cut's own NPCs (its name pc_..., pb_... or pg_...) */
int portWorldNpcIsOurs(const char* name);

/* the thing a person at (x, y, z) would stand in the way of (what: its kind and name; dist: how far), or 0: clear.
 * self: the NPC's own name (not counted); our hosts' signs (pc_we_...) are not counted either */
int portWorldSpotBlocks(float x, float y, float z, const char* self, char* what, size_t size, float* dist);

void portWorldNpcAuditFrame(void);

/* A talk reach of its own for one of ours, kept apart from its body (playtest 4, "This toad hitbox is too big": the
 * Glitz Pit clerk's reach was widened by its width, which is also the cylinder Mario bumps into, so he stopped short
 * of empty air around it). Every person of ours keeps the body the game gives its model (its tribe's width and
 * height); one that needs a longer reach (a clerk behind a bench) gets extra units here, added to npcdrv.c's talk
 * check (fbatEncountCheck: half Mario's width and the NPC's, and 10) and to the audit's reach above, which shrinks this
 * extra first when the reach meets the story's things. Set again at each spawn (0 takes it away). */
struct NpcEntry;
void portNpcSetTalkExtra(const char* name, float extra);
float portNpcTalkExtra(const struct NpcEntry* npc);

#ifdef __cplusplus
}
#endif

#endif
