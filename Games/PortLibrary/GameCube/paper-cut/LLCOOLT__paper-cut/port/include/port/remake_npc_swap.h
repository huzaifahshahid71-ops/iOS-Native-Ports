#ifndef PORT_REMAKE_NPC_SWAP_H
#define PORT_REMAKE_NPC_SWAP_H
/* The remake's own character for a room's NPC where the remake changed it (port/src/common/remake_npc_swap_pc.c):
 * the remake look draws a field NPC by its GameCube model file, but the remake's room tables (#h0c66a7c19822db89) give some
 * NPCs another tribe than the GameCube's setup does (nok_00's ノコノコB: a Toad on the GameCube, a Koopa in the
 * remake). */
#ifdef __cplusplus
extern "C" {
#endif

/* For the pose poseId drawn as GameCube file *file playing *anim: when it is a field NPC of the current room whose
 * remake tribe is a GameCube tribe with another model file that has a remake row, *file becomes that model file and
 * *anim that tribe's animation (the same slot, else the same name under its prefix); returns 1. Else 0, unchanged.
 * $TTYD_REMAKE_NPC_SWAP=0: off. Logged once per room and NPC: "[remakenpc] <room> <npc>: <file> -> <file>". */
int portRemakeNpcSwap(int poseId, const char** file, const char** anim);

#ifdef __cplusplus
}
#endif
#endif
