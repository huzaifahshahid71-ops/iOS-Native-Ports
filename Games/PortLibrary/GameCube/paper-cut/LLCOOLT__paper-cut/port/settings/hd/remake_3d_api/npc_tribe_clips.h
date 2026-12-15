#ifndef PORT_REMAKE_3D_API_NPC_TRIBE_CLIPS_H
#define PORT_REMAKE_3D_API_NPC_TRIBE_CLIPS_H
/* npc_tribe_clips.inc: whether a field character's remake row would draw `clip` (its model's own) where the GameCube
 * animation gcName draws another clip today (remake_npc_tribe_pc.c) */
#ifdef __cplusplus
extern "C" {
#endif
int portRemake3dTribeClip(const char* file, const char* gcName, const char* clip);
/* the remake model file basename a field character's row draws for gcName, or NULL (no row, a battle or
   Play-as row) */
const char* portRemake3dTribeModel(const char* file, const char* gcName);
#ifdef __cplusplus
}
#endif
#endif
