#ifndef PORT_REMAKE_BATTLE_POSE_H
#define PORT_REMAKE_BATTLE_POSE_H
/* The remake's battle pose tables at run time (remake models on only): the pose name the remake's own table gives a
 * battle part, for the GameCube tables our own pairs name; the remake's entries read from the player's remake files
 * (through port/remake_elf.h), cached in the user folder, never shipped. See
 * remake_battle_pose_pc.c. */
#ifdef __cplusplus
extern "C" {
#endif

struct BattleUnitPart;

/* the remake's name for pose type `type` on this part, when its table differs from the part's GameCube table and the
 * part's GameCube model has that animation; NULL: the GameCube table's answer (no remake files, no table matched,
 * a remake-only clip name, the same name) */
const char* portRemakeBattlePose(struct BattleUnitPart* part, int type);

#ifdef __cplusplus
}
#endif
#endif
