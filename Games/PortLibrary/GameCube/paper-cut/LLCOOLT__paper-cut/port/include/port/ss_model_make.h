#ifndef PORT_SS_MODEL_MAKE_H
#define PORT_SS_MODEL_MAKE_H

/* A CGFX model (port/include/port/ctr_cgfx.h) made into the game's own model file (an AnimPose file,
 * include/driver/animdrv.h) and its texture file (a TPL), both big-endian as the disc's
 * (port/src/common/ss_model_make_pc.c). Plain C, no game state: tests build it alone. What the files hold is
 * sticker_star.h's "Its models"; portSsModelMake and portSsModelInstall are this plus reading the linked game. */

#include <stddef.h>
#include <stdint.h>

#include "port/ctr_cgfx.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SsMakeOptions {
    float scale;     /* units: Sticker Star's to the game's */
    float frameRate; /* the game's frames per Sticker Star frame */
    int keyStep;     /* Sticker Star frames between keys */
    const char* anims; /* comma-separated names to include; NULL or "": all */
    int noAnimTex;   /* 1: texture-coordinate animations left out */
    const char* hide; /* comma-separated material names whose meshes are left out; NULL or "": none */
} SsMakeOptions;

/* c's model as file name (its fileName; its textureName the same, the texture file served as name + "-"): the
 * model and its TPL, malloc'd. 1, or 0 and why. */
int ssModelMake(const CtrCgfx* c, const SsMakeOptions* o, const char* name, uint8_t** model, uint32_t* modelSize,
                uint8_t** texture, uint32_t* textureSize, char* why, size_t whySize);

#ifdef __cplusplus
}
#endif

#endif
