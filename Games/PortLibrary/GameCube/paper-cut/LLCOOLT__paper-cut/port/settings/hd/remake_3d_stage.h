// Remake maps, battle stages: the C++ half (remake_3d_stage.inc, inside remake_3d.cpp) and the game's C half
// (port/src/common/remake_3d_stage_pc.c); no game types cross.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* a battle's stage began: the field's area ("hei"), the GameCube stage ("<stage map>:<object>,<object>,...", its
 * objects in the stage's order) and Mario's rank (0-3: the theatre bti_01..04); sig NULL: the battle ended (the
 * field's room again) */
void portRemake3dStageSet(const char* area, const char* sig, int rank);
/* the GameCube stage objects the remake's pieces move with: how many, each one's name */
int portRemake3dStageAnchors(void);
const char* portRemake3dStageAnchorName(int i);
/* anchor i this frame: its map object's model-to-world matrix (NULL: no such object), shown, its colour's alpha */
void portRemake3dStageAnchor(int i, float (*mtx)[4], int shown, int alpha);

/* the C half: hands every anchor its map object before the stage is drawn */
void portRemakeStageAnchorsUpdate(void);
/* the C half: the level-up's spotlight (room_lamps.cpp): 1 while the battle's first spotlight cone shows,
 * with Mario's place in the world and the cone's alpha (0..1) */
int portRemakeLvUpSpot(float mario[3], float* alpha);
/* src/battle/battle_seq_end.c: the level-up's select lamps (room_lamps.cpp): 1 while the HP, FP and BP blocks are
 * shown, *sel the block picked (0 HP, 1 FP, 2 BP) once the choice is up, else -1 */
int portLvupLampState(int* sel);
/* the C half: the player's place in the world (1), or 0 when there is none */
int portRemakePlayerPos(float out[3]);

#ifdef __cplusplus
}
#endif
