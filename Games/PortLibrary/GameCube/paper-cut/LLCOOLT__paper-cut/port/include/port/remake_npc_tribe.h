#ifndef PORT_REMAKE_NPC_TRIBE_H
#define PORT_REMAKE_NPC_TRIBE_H
/* The remake's field NPC states over the GameCube tribe's slot animations (port/src/common/remake_npc_tribe_pc.c):
 * src/driver/npcdrv.c hands each tribe slot animation it plays through portRemakeTribeAnim. */
#ifdef __cplusplus
extern "C" {
#endif

struct NpcTribeInfo;

enum { PORT_TRIBE_STOP, PORT_TRIBE_STAY, PORT_TRIBE_TALK, PORT_TRIBE_WALK, PORT_TRIBE_RUN, PORT_TRIBE_DAMAGE,
       PORT_TRIBE_SLOTS };

/* the name to play for the tribe's slot animation gcName on pose poseId: a remake-only name (the remake tribe's state
 * clip, the GameCube model playing gcName meanwhile: animdrv.c portAnimRemakeOnlyAdd) where the remake look draws
 * that NPC and its row would draw another clip for gcName; else gcName itself */
const char* portRemakeTribeAnim(const struct NpcTribeInfo* tribe, int slot, const char* gcName, int poseId);

#ifdef __cplusplus
}
#endif
#endif
