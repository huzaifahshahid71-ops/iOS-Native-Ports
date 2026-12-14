/* The headless build: no remake rooms, no custom draws, no hold (port/settings/hd/remake_3d_api/room_lit_hold.h) */
#include "../../../../settings/hd/remake_3d_api/room_lit_hold.h"

int portRemakeRoomLitHold(void) { return 0; }
int portWorkerPipelinesCoverHold(void) { return 0; }
void portWorkerPipelinesCoverLetGo(void) {}
