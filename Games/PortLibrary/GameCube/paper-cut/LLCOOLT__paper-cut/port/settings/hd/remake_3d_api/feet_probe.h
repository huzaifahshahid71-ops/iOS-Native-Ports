#ifndef PORT_REMAKE_3D_API_FEET_PROBE_H
#define PORT_REMAKE_3D_API_FEET_PROBE_H
/* feet_probe.inc: the feet probe ($TTYD_REMAKE_FEETLOG, remake_3d_pc.c feetLog) against everything the remake look
 * draws, not the room model alone: the room's shapes (skinned ones posed as drawn), the placed objects, swaps and
 * decorations drawn this frame or the last. The floor on Mario's own storey first: the surface within `band` of y,
 * else the nearest one below y, else the nearest above (within `range`). */
#ifdef __cplusplus
extern "C" {
#endif
typedef struct PortFeetFloor {
    float y;          /* the surface's height (GameCube units) */
    const char* mat;  /* its material */
    const char* what; /* "room", "room skinned", or the placed object's record / model */
    int found;        /* 0: no remake surface within range */
    int above;        /* 1: only a surface above y was found (a roof or the storey over him) */
    int seeThrough;   /* 1: the surface is see-through (water, glass): confirm by a still that it reads as floor */
} PortFeetFloor;
int portRemake3dFeetFloor(float x, float y, float z, float range, float band, PortFeetFloor* out);
/* 1 once a remake room is placed (its transform known): 0 means no remake room here, nothing to compare */
int portRemake3dFeetRoomReady(void);
/* how far a character with its feet at (x, y, z) is drawn up or down onto the visible stair tread (remake_autofit.inc:
 * $TTYD_REMAKE_AUTOFIT, within its clamp; 0 elsewhere) */
float portRemake3dFeetOffset(float x, float y, float z);
/* 1 around character draws in the world's camera, 0 after (menus and the journal are never shifted) */
void portRemake3dFeetWorld(int on);
/* the remake's foot rule's sizes in GameCube units for this room (remake_autofit.inc footRule, footSurface): its
 * four probes' distance across the feet, the highest step up they take, the edge ring's half step and its reach;
 * 0 (and all 0) with no remake room */
int portRemake3dFootRule(float* probe, float* step, float* half, float* reach);
#ifdef __cplusplus
}
#endif
#endif
