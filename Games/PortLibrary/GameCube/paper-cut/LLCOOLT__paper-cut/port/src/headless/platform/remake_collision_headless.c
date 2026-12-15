/* Remake hybrid collision on the headless build: no remake room is ever drawn there (remake_3d_headless.c), so the
 * GameCube's collision stays everywhere (port/remake_collision.h). */
#include "port/remake_collision.h"

int portRemake3dRoomCollision(const char** gcMap, float fit[5], unsigned char** data, size_t* size) {
    (void)gcMap;
    (void)fit;
    (void)data;
    (void)size;
    return 0;
}

int portRemake3dPlacedCollision(int index, float mtx[3][4], unsigned char** data, size_t* size, const char** record,
                                unsigned long long* movingSync) {
    (void)index;
    (void)movingSync;
    (void)mtx;
    (void)data;
    (void)size;
    (void)record;
    return -1;
}
