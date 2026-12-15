#ifndef PORT_CTR_CGFX_H
#define PORT_CTR_CGFX_H

/* CGFX (BCRES), the 3DS SDK's graphics container, decoded (port/src/common/ctr_cgfx_pc.c): its first model (bones,
 * meshes as triangles, materials), its textures (every PICA format to RGBA8) and its animations (skeletal, material,
 * visibility) evaluated at any frame. For Sticker Star's models (port/include/port/sticker_star.h, whose
 * portSsModelInstall makes them into the game's own model files); a feature that draws one itself can use this.
 *
 * Written from the format's public descriptions (3dbrew "CGFX", the community's notes on the NW4C layouts) and checked
 * against the player's own files; Paper Cut's own code. Plain C, no game state: tests build it alone. Little-endian
 * files; offsets in them self-relative. Units are the file's (Sticker Star: Y up). Not thread-safe per object. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CtrCgfx CtrCgfx;

/* data (size bytes, plain: ctrUnpackOwned first) parsed; owned from here on (freed by ctrCgfxClose, or here on
 * failure). NULL with why (English) if it isn't a CGFX file this reads. */
CtrCgfx* ctrCgfxOpen(uint8_t* data, size_t size, char* why, size_t whySize);
void ctrCgfxClose(CtrCgfx* c);

/* ---- Textures (its TXOB image textures) ---- */
int ctrCgfxTextureCount(const CtrCgfx* c);
const char* ctrCgfxTextureName(const CtrCgfx* c, int i);
int ctrCgfxTextureFind(const CtrCgfx* c, const char* name);
/* PICA format of i (0 RGBA8, 1 RGB8, 2 RGBA5551, 3 RGB565, 4 RGBA4, 5 LA8, 6 HILO8, 7 L8, 8 A8, 9 LA4, 10 L4, 11 A4,
 * 12 ETC1, 13 ETC1A4) and its size */
int ctrCgfxTextureFormat(const CtrCgfx* c, int i, int* w, int* h);
/* i's first level as straight RGBA8, its top row first, malloc'd: NULL if damaged. Texture coordinates are V up:
 * (u, v) samples column u * w, row (1 - v) * h from the top. */
unsigned char* ctrCgfxTextureDecode(const CtrCgfx* c, int i, int* w, int* h);
/* The same for any PICA texture's bytes (format as above; 8x8 tiles, Morton order inside) */
unsigned char* ctrPicaDecode(const uint8_t* data, size_t size, int format, int w, int h);

/* ---- The model (its first CMDL) ---- */

typedef struct CtrBone {
    char name[64];
    int parent;           /* -1 the root */
    float scale[3];       /* at rest, local */
    float rotate[3];      /* radians, applied X then Y then Z (R = Rz Ry Rx) */
    float translate[3];
    float world[3][4];    /* at rest: model space from the bone's (row-major 3x4) */
    int billboard;        /* the file's billboard mode (0 none) */
    int segmentScale;     /* 1: segment scale compensation, its own flag (its parent's scale undone for it) */
} CtrBone;

typedef struct CtrVertex {
    float pos[3];         /* model space at rest */
    float local[3];       /* in its bone's space (bone below) */
    float nrm[3];         /* model space at rest (0 0 0: none) */
    float uv[2];          /* its first texture coordinates (as stored: 0..1, V up) */
    uint8_t color[4];     /* RGBA (255s when it has none) */
    int bone;             /* the bone it moves with (a smooth-skinned one's heaviest) */
    int skinCount;        /* a smooth-skinned one's bones (weights over 0, at most 4; 0: rigid, on bone) */
    int skinBone[4];
    float skinWeight[4];  /* (summing to 1) */
} CtrVertex;

typedef struct CtrMesh {
    char name[64];        /* its mesh's name in the file ("" none) */
    int material;         /* index, -1 none */
    int visible;          /* at rest (one the file never shows, its game showing it by code: shown, ctrCgfxOpen) */
    int priority;         /* its render priority */
    int skinning;         /* 0 none (all of it on one bone), 1 rigid, 2 smooth */
    int vertexCount;
    CtrVertex* vertices;
    int triangleCount;
    uint16_t* triangles;  /* 3 a triangle, into vertices */
} CtrMesh;

typedef struct CtrMaterial {
    char name[64];
    int texture;          /* its first texture mapper's texture (a ctrCgfxTexture index), -1 none */
    int wrapS, wrapT;     /* 0 clamp, 1 repeat, 2 mirror (the sampler's) */
    int uvSource;         /* the texture coordinator's source (0: the first texture coordinates) */
    int matrixMode;       /* 0 Maya, 1 Softimage, 2 3ds Max */
    float uvScale[2], uvRotate, uvTranslate[2]; /* the texture coordinator's own values */
    float uvMatrix[2][3]; /* the transform those make: s' = m00 s + m01 t + m02, t' = m10 s + m11 t + m12 */
    uint8_t diffuse[4];   /* its diffuse colour */
    int translucent;      /* 1: alpha blended (its render layer translucent), 2: alpha tested only */
    int cull;             /* the faces the 3DS's GPU culls for it (its face culling command): 0 none, 1 the
                             counter-clockwise (front) ones, 2 the clockwise (back) ones */
} CtrMaterial;

int ctrCgfxHasModel(const CtrCgfx* c);
int ctrCgfxBoneCount(const CtrCgfx* c);
const CtrBone* ctrCgfxBone(const CtrCgfx* c, int i);
int ctrCgfxBoneFind(const CtrCgfx* c, const char* name);
int ctrCgfxMeshCount(const CtrCgfx* c);
const CtrMesh* ctrCgfxMesh(const CtrCgfx* c, int i);
int ctrCgfxMaterialCount(const CtrCgfx* c);
const CtrMaterial* ctrCgfxMaterial(const CtrCgfx* c, int i);
/* The rest pose's bounds over every mesh (model space: min xyz, max xyz); 0 if it has none */
int ctrCgfxBounds(const CtrCgfx* c, float bbox[6]);

/* ---- Animations ---- */
enum { CTR_ANIM_SKELETAL, CTR_ANIM_MATERIAL, CTR_ANIM_VISIBILITY, CTR_ANIM_KINDS };
int ctrCgfxAnimCount(const CtrCgfx* c, int kind);
const char* ctrCgfxAnimName(const CtrCgfx* c, int kind, int i);
int ctrCgfxAnimFind(const CtrCgfx* c, int kind, const char* name);
/* Its length in frames and whether it loops */
float ctrCgfxAnimFrames(const CtrCgfx* c, int kind, int i);
int ctrCgfxAnimLoops(const CtrCgfx* c, int kind, int i);

/* A bone's local transform */
typedef struct CtrSrt {
    float scale[3];
    float rotate[3];  /* radians, R = Rz Ry Rx */
    float translate[3];
} CtrSrt;
/* Skeletal animation i at frame: every bone's local transform into out (ctrCgfxBoneCount of them; a bone or a part
 * the animation doesn't move keeps its rest value). i -1: the rest pose. */
void ctrCgfxSampleSkeleton(const CtrCgfx* c, int i, float frame, CtrSrt* out);
/* The bones' model-space matrices (row-major 3x4) for local transforms (the hierarchy, with segment scale
 * compensation where a bone has it) */
void ctrCgfxWorld(const CtrCgfx* c, const CtrSrt* local, float (*world)[3][4]);
/* Material animation i at frame: each material's texture coordinator translate (2), rotate and scale (2) into
 * uv (5 floats a material: ts tt r ss st; one the animation leaves alone keeps its own) and its diffuse colour
 * into color (4 bytes a material; NULL skips). */
void ctrCgfxSampleMaterials(const CtrCgfx* c, int i, float frame, float* uv, uint8_t* color);
/* Visibility animation i at frame: each mesh's visibility (1 shown) into visible (ctrCgfxMeshCount of them) */
void ctrCgfxSampleVisibility(const CtrCgfx* c, int i, float frame, uint8_t* visible);
/* The transform a material's coordinator values make (ctrCgfxSampleMaterials' 5 floats), as CtrMaterial.uvMatrix */
void ctrCgfxUvMatrix(int matrixMode, const float* uv, float m[2][3]);

#ifdef __cplusplus
}
#endif

#endif
