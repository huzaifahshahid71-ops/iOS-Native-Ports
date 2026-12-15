#ifndef PORT_REMAKE_3D_API_ROOM_LIT_HOLD_H
#define PORT_REMAKE_3D_API_ROOM_LIT_HOLD_H
/* room_lit_hold.inc: the fade into a remake room (fadedrv.c) held closed until the room's light is drawn (its
 * pipelines built: room_deferred.cpp litHold), for a few seconds at most, so the room is never seen unlit and then
 * lit on screen. 0 in every other room, and with the remake rooms off. */
#ifdef __cplusplus
extern "C" {
#endif
int portRemakeRoomLitHold(void);
/* worker_pipelines.cpp: any room's fade in held closed while the custom draws' pipelines its first frames asked for
 * (behind the fade: portFadeCovered) are built off the game thread, at most its limit; 0 in the headless build */
int portWorkerPipelinesCoverHold(void);
/* (a press while it holds) let it go now */
void portWorkerPipelinesCoverLetGo(void);
/* fadedrv.c: the picture is hidden behind a fade now (a fade out that ended, a fade in at its first tenth) */
int portFadeCovered(void);
#ifdef __cplusplus
}
#endif
#endif
