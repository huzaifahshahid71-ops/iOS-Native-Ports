/* Remake hybrid collision (port/src/common/remake_collision_pc.c): in a remake room, the room's static walls and
 * floors come from the remake's own collision mesh (map/field/<room>.csb), placed as the remake room is drawn, so
 * Mario walks on what is drawn. Every GameCube hit object that the game's scripts or data name (doors, exits,
 * items, switches, binds, groups), that the map's animations move, or that carries an attribute (water, spikes,
 * slits, boat panels, damage...) stays the GameCube's, and the remake's surfaces around it are left out: there the
 * GameCube wins. A GameCube object the remake's mesh does not cover (a house the remake places as an object of its
 * own) stays too. The GameCube room (remake off) never reaches any of this.
 * $TTYD_REMAKE_HYBRID_COL: unset or 0 = off (the GameCube's collision everywhere), 1 = the trial rooms, all = every
 * remake room. Chosen at the room's load. */
#pragma once

#include <stddef.h>
#include "driver/hitdrv.h"

#ifdef __cplusplus
extern "C" {
#endif

/* driver/mapdrv.c _mapLoad, after hitEntry: the room's hit objects are built; swap in the remake's surfaces */
void portRemakeColMapLoaded(MapWork* wp, const char* map, s32 group);
/* driver/hitdrv.c hitPreCheck: after the live GameCube objects, link the remake's into the active list; returns
 * the list's new last entry */
HitEntry* portRemakeColLink(MapWork* wp, HitEntry* prev);
/* driver/hitdrv.c hitGetName: 1 when hit is one of the remake's (they live outside the map's own table) */
int portRemakeColOwns(const HitEntry* hit);
/* 1 while the hybrid collision is in use for the current room (logs, tests) */
int portRemakeColActive(void);

/* port/settings/hd/remake_3d.cpp (Aurora; 0 on headless): the room just set's GameCube map, its place (scale, tx,
 * ty, tz, rotY) and the remake's .csb read whole (malloc'd); bit 1: the row hides bones */
int portRemake3dRoomCollision(const char** gcMap, float fit[5], unsigned char** data, size_t* size);
/* remake_collision_pc.c, for the stair check (remake_autofit.inc): the floors of a room's .csb (faces whose normal
 * points up) placed by fit as above, 9 floats a face (its corners); returns the count, *out malloc'd */
int portRemakeColFloors(const unsigned char* data, size_t size, const float fit[5], float** out);
/* the same file: the room's placed object number index (the remake's data_Mobj records as drawn), its own
 * collision (<model>.csb, malloc'd) and its place in the GameCube room (3x4); -1 past the last, 0 none for it.
 * *movingSync: bit N set, the model's moves take bone Sync_N off its rest pose, so the "Sync_N_*" sub-scenes go
 * (bit 63: every N >= 63) */
int portRemake3dPlacedCollision(int index, float mtx[3][4], unsigned char** data, size_t* size, const char** record,
                                unsigned long long* movingSync);

#ifdef __cplusplus
}
#endif
