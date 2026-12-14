#ifndef PORT_FLIP_SECRETS_H
#define PORT_FLIP_SECRETS_H

/* Flip-only secrets (the setting "flip_secrets", on by default; Experimental "flip_secrets"; Games and mods >
 * Super Paper Mario, with Flip to 3D; port/src/common/flip_secrets_pc.c). With Tippi out (your own Super Paper Mario linked),
 * 24 rooms across the adventure (kRooms: Rogueport and three or so an area) each hide one thing that only the flipped
 * view shows: a coin stash, a pouch of an everyday item, or a paper scrap. Flipped, it stands down the room's old
 * depth, somewhere Mario can walk to from where he flipped (the room's floor searched outward from him, step by step,
 * no wall or drop between; never on water, spikes or lava), bobbing as an icon; walking into it while flipped takes
 * it, with the coin sound. Nothing is placed in the room itself: no path or scene is ever blocked.
 *
 * Found ones are kept in the file's own save (a flag a room, PORT_GSWF_FLIP_SECRETS_*): a file reloaded unsaved has
 * them back to find, another file its own. The Journal's Plaques read the same flags as a bar ("Flip Side": the
 * first; "Depth Perception": all 24). The rewards come from no finite supply: coins and shop items (a full bag: coins
 * instead).
 *
 * Never with the flip refused (multiplayer, a replay), online or in a replay. $TTYD_FLIP_SECRETS=log prints where each
 * is placed and taken ("[flip secrets] ..."); =here places this room's at Mario's own feet plus 40 down the depth
 * (tests: the room need not be one of kRooms, it counts as the first). */

#ifdef __cplusplus
extern "C" {
#endif

/* each game frame (pixl_flip3d_pc.c's portFlip3dFrame): placed at the first flip in a room, drawn while flipped,
 * taken by walking into it */
void portFlipSecretsFrame(void);
/* how many there are, and found on this file */
int portFlipSecretsCount(void);
int portFlipSecretsFound(void);
/* the found ones on this file: a bit a room */
unsigned portFlipSecretsMask(void);

#ifdef __cplusplus
}
#endif

#endif
