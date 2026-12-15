#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD_PARTICLE_ASMPS2_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD_PARTICLE_ASMPS2_H

#include "openblood/engine_types.h"

struct SSpriteArrayElementParticle;

enum {
    PARTICLE_ANGLE_STEPS = 0x1000,
    PARTICLE_ANGLE_MASK = PARTICLE_ANGLE_STEPS - 1,
    PARTICLE_COLOR_SEGMENTS = 7
};

struct SParticleVU1 {
    float vC1[3];
    float fStartTime;
    float vC2[3];
    float fColorRate;
};

extern "C" const SSpriteArrayElementParticle *ParticleCalc(const SSpriteArrayElementParticle *pSprites, void *pDest,
    uint32 lNrSprites, uint64 lExtraUnpack);

#endif
