/* paper_tower_looks.c: the look each Paper Tower floor's room gives itself (its own init script's map
 * animations, effects and hidden stand-in objects), which the tower's host script runs in its place. */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* The room's look script (run with CALL_CHILD after the floor's ways are set up), or NULL when its own
 * init sets nothing up to look at. room: the game's room ("las_00"), not the tower's host map. */
const void* portTowerRoomLook(const char* room);

#ifdef __cplusplus
}
#endif
