#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_CALCLIGHTDOT3_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_CALCLIGHTDOT3_H

#include "engine/drawing/_ps2/packedstrip.h"
#include "openblood/engine_types.h"
#include "engine/zstdlib/Vec3.h"
#include "engine/zstdlib/Mat44.h"

struct SLightVector {
    float x;
    float y;
    float z;
    float w;
};

struct SPrimStripsDot3PS2;
struct SPrimLight;
class ZBaseGeom;
struct ZMatrix;

// Light parameters the VU0 macro-mode lighting programs read from the stack.
// Each quad is loaded into one of the vf28..vf31 parameter registers.
struct SLightSetup {
    SLightVector vLumi; // 0x00
    SLightVector vAttenuation; // 0x10
    SLightVector vPosition; // 0x20
    SLightVector vColor; // 0x30
};

typedef char check_slightsetup_size[(sizeof(SLightSetup) == 0x40) ? 1 : -1];

// Environment lighting parameters for the directional VU0 program: the
// direction per lane register, the base environment colour, the colour
// change towards the second environment colour, and the light it emits.
struct SDirectionalLightSetup {
    SLightVector vDirX; // 0x00
    SLightVector vDirY; // 0x10
    SLightVector vDirZ; // 0x20
    SLightVector vEnvColor; // 0x30
    SLightVector vColorDelta; // 0x40
    SLightVector vDirectionalColor; // 0x50
};

typedef char check_sdirectionallightsetup_size[(sizeof(SDirectionalLightSetup) == 0x60) ? 1 : -1];

// Circular spot light parameters for the VU0 program: the direction per lane
// register, the cone falloff terms, the distance scale, the doubled light
// colour, and the vertex position and doubled colour the program consumes.
struct SCircSpotLightSetup {
    SLightVector vDirX; // 0x00
    SLightVector vDirY; // 0x10
    SLightVector vDirZ; // 0x20
    SLightVector vAttenuation; // 0x30
    SLightVector vScale; // 0x40
    SLightVector vLumi; // 0x50
    SLightVector vPosition; // 0x60
    SLightVector vColor; // 0x70
};

typedef char check_scircspotlightsetup_size[(sizeof(SCircSpotLightSetup) == 0x80) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
enum ELightScratchpad {
    SPR_LIGHT_BUFFER = 0x70000000
};
#else
#include "engine/system/scratchpad.h"
static unsigned char *const SPR_LIGHT_BUFFER = g_Scratchpad;

enum EDot3LightShape {
    DOT3_OMNI,
    DOT3_CIRCULAR_SPOT,
    DOT3_SQUARE_SPOT
};

struct SDot3Light {
    EDot3LightShape shape;
    V3 position;
    V3 color;
    float luminance;
    float rangeScale;
    float rangeOffset;
    V3 axis;
    float coneScale;
    float coneOffset;
    M33 projection;
};

void AddDot3Light(const SDot3Light &light, const float *position, const float *normal, float *direction, float *color);
void SetDot3Environment(bool directional, const float *axis, const float *ambient, const float *direct, const float *normal, float *direction, float *color);
#endif

enum {
    LIGHT_BUFFER_ENTRIES = 0xc0
};

void ComputeDot3Lighting(const SPrimStripsDot3PS2 &Prim, const ZMatrix &RootToObj, const ZMatrix &ObjToRoot, ZBaseGeom **pLightsFromListUser, const int lNrLights, uint32 *pDstCol, uint32 *pDstDir, float *vEnvCol1, float *vEnvCol2, float *vEnvDir, const bool bIsDirectional);
void FlushLightBuffer(uint32 *pOutDirs, uint32 *pOutCols, float *pSrc, const int iNumEntries, const ZMatrix &RootToObj, const ZMatrix &ObjToRoot, const int iNrLights, const bool bGotNormMap, const bool bIsDirectional);
void GetDistAttenuation(const SPrimLight *pPrimLight, float *pDistScale, float *pDistOffset);
void ApplyOmniLighting(float *pSrc, const int iNumVerts, const Vec3 &vPosLight, const Vec3 &vColLight, const float fDistScale, const float fDistOffset, const float lumi);
void ApplyCircSpotLighting(float *pSrc, const int iNumVerts, const Vec3 &vPosLight, const Vec3 &vColLight, const Vec3 &vDirLight, const float fDistScale, const float fDistOffset, const float fCircSpotScale, const float fCircSpotAdd, const float lumi);
void ApplySquareSpotLighting(float *pSrc, const int iNumVerts, const Vec3 &vPosLight, const Vec3 &vColLight, const float *mMatProj, const float fDistScale, const float fDistOffset, const float fSquareAdd, const float lumi);
void ApplyEnvironmentLighting(float *pSrc, const int iNumVerts);
void ApplyDirectionalLighting(float *pSrc, const int iNumVerts);

#endif
