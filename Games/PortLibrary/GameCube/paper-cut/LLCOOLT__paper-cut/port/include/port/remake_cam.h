#ifndef PORT_REMAKE_CAM_H
#define PORT_REMAKE_CAM_H

/* The Switch remake's camera roads: map/field/<room>.cam.zst in the player's own extracted remake folder (found and
 * opened through port/include/port/remake_music.h's portRemakeFolderFile / portRemakeOpenRead). Written from the
 * public format notes only; nothing is copied or written anywhere: a room's file is read when asked, into memory.
 *
 * The file is a Zstandard frame holding a little-endian AArch64 ELF relocatable object (the build's
 * "data_fld_roadcam_<room>.cpp"): the road's tables are its data symbols data::fld::roadcam::{camera, curve, shape,
 * face, point, vtx, vtxIdx, area, animCurve, playShape} and the header data::fld::roadcam::data. They are the
 * GameCube game's camera road ("m/<room>/c", include/cam_road.h CamRoadMap) re-exported at version "3.00" with
 * 64-bit pointers and a longer curve record:
 *   GameCube        remake         stride   what
 *   projection      camera         12       fovY, near, far
 *   curves          curve          0x10C    road cameras (GameCube 0xB8)
 *   groups          shape          0x68     floor shapes that pick a curve ("CamCol_*")
 *   strips          face           8        triangle strips of the shapes: an index run into vtxIdx
 *   curveVtx        point          12       curve points then as many directions; also the clamp outlines
 *   groupVtx        vtx            12       shape vertices
 *   stripIdx        vtxIdx         4        strip vertex indices
 *   collGroups      area           0x68     clamp outlines the camera position is kept in ("CamClp_*")
 *   extra           animCurve      32       (new use) a few rooms: a keyed value, 100 and 1.0 seen
 *   -               playShape      0x70     (new) player-volume shapes ("PlyMdl_*"), in the vtx/face tables
 * Field meanings marked "unknown" were seen but are not used by the GameCube game's camRoad code.
 *
 * Pure C, no game state (tests can parse an in-memory object with portRemakeCamParse). Loading needs the port's
 * Zstandard (PORT_HAVE_ZSTD); without it portRemakeCamLoad returns NULL, but an uncompressed .cam beside it is
 * still read. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortRemakeCamCurve {
    char name[0x21];        /* "CamCrv_*" (GameCube: "|MarioSt_CameraRoad|curve1") */
    unsigned char flagsA[4]; /* +0x40, unknown bytes (01 01 00 00 most) */
    float unk44;            /* +0x44, unknown (-2.5..1) */
    float unk48;            /* +0x48, unknown (2.0 most) */
    int typeA, typeB;       /* +0x54, +0x58: GameCube idxA, idxB (1/2, 2) */
    float limA, limB;       /* +0x5C, +0x60: GameCube limA, limB (side limits) */
    float fracA, fracB;     /* +0x64, +0x68: GameCube +0x50/+0x54 (0..1 pair) */
    float dist;             /* +0x6C: camera distance from the curve */
    float angle;            /* +0x78: elevation angle */
    float rot;              /* +0x84: look-at turn */
    int distKey, angleKey, rotKey; /* +0x70, +0x7C, +0x88: unknown small ints beside each (0 most) */
    float shiftXRate;       /* +0x90: sideways shift allowed (0 most; 20, 30 seen) */
    unsigned char flagsB[4]; /* +0x94: GameCube flag (+0x84) and more, bytes */
    float boxMin[3];        /* +0x98: the curve's limit box (GameCube +0x88) */
    float boxMax[3];        /* +0xA4 (GameCube +0x94) */
    int vtxOfs, vtxNum;     /* +0xB0: into point (vtxNum/2 points, then as many directions) */
    int shapeOfs, shapeNum; /* +0xB8: into shape (the floor that picks this curve) */
    int areaOfs, areaNum;   /* +0xC0: into area (the clamp outline; only nonzero tested on GameCube) */
    float yaw;              /* +0xCC: unknown, a heading in degrees (-90, 180, 89.9; 0 most) */
    float unkE8, unkEC;     /* +0xE8, +0xEC: unknown */
    unsigned char raw[0x10C]; /* the record as stored */
} PortRemakeCamCurve;

typedef struct PortRemakeCamShape { /* shape, area and playShape records */
    char name[0x41];
    float boxMin[3], boxMax[3]; /* +0x40, +0x4C (area: +0x40 count words, see raw) */
    int vtxOfs, vtxNum;   /* shape/playShape: +0x58 into vtx; area: +0x60 into point */
    int faceOfs, faceNum; /* shape/playShape: +0x60 into face; area: 0 */
    int segments;         /* area: +0x44, the outline's segment count (vtxNum / 2 - 2); else 0 */
    float areaWidth;      /* area: +0x5C, unknown (40.0 seen); else 0 */
    int extra[2];         /* playShape: +0x68, +0x6C unknown */
    unsigned char raw[0x70];
} PortRemakeCamShape;

typedef struct PortRemakeCamFace {
    int idxOfs, num; /* a triangle strip: num indices from vtxIdx[idxOfs] */
} PortRemakeCamFace;

typedef struct PortRemakeCamAnim { /* an animCurve: a value along the curve's t */
    char type;          /* 'd': n values, linear; 's': n (value, step) pairs, linear where step is 0, else held */
    int n;              /* +0x08 */
    float t0, t1;       /* +0x0C, +0x10: the t range the n keys span */
    float* v;           /* +0x18 (relocated): n or 2n floats; NULL when unreadable */
    int vCount;
} PortRemakeCamAnim;

typedef struct PortRemakeCam {
    char room[16];
    char version[8];  /* "3.00" (GameCube "1.01") */
    float fovY, nearZ, farZ; /* camera: 25, then 1/500 or 0.01/10000 */
    int curveNum, shapeNum, faceNum, pointNum, vtxNum, vtxIdxNum, areaNum, animNum, playNum;
    PortRemakeCamCurve* curves;
    PortRemakeCamShape* shapes;
    PortRemakeCamFace* faces;
    float (*points)[3];
    float (*vtx)[3];
    int* vtxIdx;
    PortRemakeCamShape* areas;
    float (*anims)[8]; /* each animCurve record as 8 words read as floats (word 2 is an int: 100) */
    PortRemakeCamShape* plays;
    PortRemakeCamAnim* animCurves; /* animNum of them, their pointers followed through the object's relocations */
} PortRemakeCam;

/* A room's road ("gor_01"): NULL when the folder has no such file, it can't be read, or it isn't one. */
PortRemakeCam* portRemakeCamLoad(const char* room);
/* the same from the extracted folder dir (the remake models' root, $TTYD_REMAKE_ROOT); NULL dir: as portRemakeCamLoad */
PortRemakeCam* portRemakeCamLoadIn(const char* dir, const char* room);
/* The same from an already unpacked ELF object in memory (not kept); room may be NULL. */
PortRemakeCam* portRemakeCamParse(const void* elf, size_t size, const char* room);
void portRemakeCamFree(PortRemakeCam* cam);
/* animCurve i at t (0..1); def when there is no such curve or it can't be read */
float portRemakeCamAnimAt(const PortRemakeCam* cam, int i, float t, float def);

/* A curve by name (NULL none) */
const PortRemakeCamCurve* portRemakeCamCurveFind(const PortRemakeCam* cam, const char* name);
/* Curve point i (0 .. vtxNum/2-1) and its direction: 1, or 0 out of range */
int portRemakeCamCurvePoint(const PortRemakeCam* cam, const PortRemakeCamCurve* c, int i, float pos[3], float dir[3]);
/* The curve whose floor shapes' boxes hold (x, z) at height y (the first; -1 none): a quick pick by the boxes
 * only, the GameCube game tests the strips' triangles. */
int portRemakeCamCurveAt(const PortRemakeCam* cam, float x, float y, float z);

#ifdef __cplusplus
}
#endif

#endif
