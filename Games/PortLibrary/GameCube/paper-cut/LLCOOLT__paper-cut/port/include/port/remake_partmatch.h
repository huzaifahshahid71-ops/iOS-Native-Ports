/* Remake maps: the part matcher's run-time questions about the GameCube room (port/src/common/remake_partmatch_pc.c),
 * asked by remake_3d_partmatch.inc (the keep sweep's last step: pair, folded, gone or keep for each part still kept)
 * and its support check (an object standing on a part the sweep left out). */
#ifndef PORT_REMAKE_PARTMATCH_H
#define PORT_REMAKE_PARTMATCH_H

#ifdef __cplusplus
extern "C" {
#endif

/* 1: one of the room's map animations moves part `name` or a joint above it (its jointAnims list names it) */
int portRemakePartAnimated(const char* name);

/* what the GameCube's collision does where the box lo..hi stands: 2 a hit object of that very name, 1 a floor
 * (a downward ray at its middle or one of four points about it lands inside the box's height, facing up), 0 none */
int portRemakePartWalkable(const char* name, const float* lo, const float* hi);

/* the placed objects a support could carry, by index: map objects (blocks, item boxes, save blocks, switches) then
 * field items. Its name and its base (world, GameCube units); 0 past the last */
int portRemakeSupportObject(int i, const char** name, float* base);

#ifdef __cplusplus
}
#endif

#endif
