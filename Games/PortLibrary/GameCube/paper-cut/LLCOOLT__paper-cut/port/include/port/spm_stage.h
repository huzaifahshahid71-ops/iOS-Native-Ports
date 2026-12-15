#ifndef PORT_SPM_STAGE_H
#define PORT_SPM_STAGE_H

/* Super Paper Mario's Pixls on the launcher's stage (port/settings/launcher_pixls.cpp; the evaluator in
 * port/src/common/spm_stage_pc.c). The launcher runs before the game, so the game's animation driver isn't there:
 * a Pixl's model (the player's linked disc's a/FRY_*, read and checked as spm_models_pc.c reads them for the game)
 * is posed here on the CPU the way animdrv.c's animPoseMain and dispProc pose it (the keyframes' vertex, node,
 * visibility and texture deltas, the nodes' Hermite in-betweens, the group tree's matrices) and handed back as
 * textured triangles for Dear ImGui. Its textures are the disc's own, decoded in memory. Nothing is written
 * anywhere. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_SPM_STAGE_TEX_MAX 16

/* What portSpmStageRead read from the disc (any thread): the model file and its textures as straight RGBA */
typedef struct PortSpmStageRaw {
    unsigned char* model; /* malloc'd; portSpmStageOpen takes it */
    size_t modelSize;
    int texCount;
    int texW[PORT_SPM_STAGE_TEX_MAX], texH[PORT_SPM_STAGE_TEX_MAX];
    unsigned char* texRgba[PORT_SPM_STAGE_TEX_MAX]; /* malloc'd, w * h * 4 each (NULL: not decoded) */
} PortSpmStageRaw;

/* Pixl which (1 Tippi .. PORT_SPM_PIXLS, spm.h's order) read from the linked disc into raw: 1, or 0 (why logged).
 * Safe off the main thread (portSpmLoad locks). */
int portSpmStageRead(int which, PortSpmStageRaw* raw);
/* raw's textures freed (the model, if not taken, too) */
void portSpmStageRawFree(PortSpmStageRaw* raw);

typedef struct PortSpmStageModel PortSpmStageModel;
/* The model decoded (main thread): takes raw->model. NULL if it isn't one. */
PortSpmStageModel* portSpmStageOpen(PortSpmStageRaw* raw, const char* name);
/* an animation's index by name, -1 none */
int portSpmStageAnim(const PortSpmStageModel* m, const char* name);
/* animation anim's loop length in frames (0: it doesn't loop) and the speed it plays at on the stage: the Pixls'
 * stand and move loops slowed as in the game (portSpmPixlLoopRate, port/spm.h), else 1 */
float portSpmStageAnimRate(const PortSpmStageModel* m, int anim, float* loopLen);
/* the model's bounds (its file's), model units */
void portSpmStageBounds(const PortSpmStageModel* m, float lo[3], float hi[3]);

/* One corner of a triangle: where it lands (place's output: x, y, and z toward the viewer), its texture
 * coordinates and colour */
typedef struct PortSpmStageVtx {
    float x, y, z;
    float u, v;
    unsigned char rgba[4];
} PortSpmStageVtx;

/* Animation anim at frame (60 a second from its start; looped as the file says) posed, and its triangles through
 * place (a 3x4 matrix, row-major: model units to the caller's x, y down, z toward the viewer) into vtx (3 a
 * triangle) with each one's texture (raw's index, -1 none) in tex: how many, at most max. Faces turned away
 * are left out as the GameCube culls them. */
int portSpmStageTris(PortSpmStageModel* m, int anim, float frame, const float place[3][4], PortSpmStageVtx* vtx,
                     int* tex, int max);

#ifdef __cplusplus
}
#endif
#endif
