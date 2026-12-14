/* Remake maps, battle stages (port/src/common/remake_3d_stage_pc.c): the battle's calls. */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* the battle's maps are loading (bmapLoad): the field's room steps aside, the GameCube's stage until it begins */
void portRemakeStageEnter(void);
/* the battle's stage objects are set up (BattleStageObjectInit): the remake's stage for it, if it has one */
void portRemakeStageBegin(void);
/* the battle's maps are freed (bmapUnLoad): the field's room again */
void portRemakeStageEnd(void);

#ifdef __cplusplus
}
#endif
