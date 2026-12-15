#include "engine/system/_ps2/packunitcolor.h"
#include "engine/drawing/old/_ps2/calclightdot3.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/system/sqrt.h"
#include "engine/system/minmax.h"
#if !defined(OPENBLOOD_TARGET_PS2)
#include "engine/system/abs.h"
#endif
#include "engine/system/_ps2/dot.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "openblood/crt.h"

static ZBaseGeom *Lights[12];
static V3 g_vEnvCol1;
static V3 g_vEnvCol2;

static V3 g_vEnvDir;

static inline float GetLuminance(const float red, const float green, const float blue) {
    return (red * 76.0f + green * 150.0f + blue * 29.0f) / 255.0f;
}

// 0x00288858: ComputeDot3Lighting (1308 bytes)
void ComputeDot3Lighting(const SPrimStripsDot3PS2 &Prim, const ZMatrix &RootToObj, const ZMatrix &ObjToRoot, ZBaseGeom **pLightsFromListUser, const int lNrLights, uint32 *pDstCol, uint32 *pDstDir, float *vEnvCol1, float *vEnvCol2, float *vEnvDir, const bool bIsDirectional) {
    const bool bGotNormMap = Prim.lNormalMapId != 0;

    vmmul(g_vEnvDir, vEnvDir, RootToObj.m0[0]);
    g_vEnvDir[0] = -g_vEnvDir[0];
    g_vEnvDir[1] = -g_vEnvDir[1];
    g_vEnvDir[2] = -g_vEnvDir[2];
    vscalar(g_vEnvCol2, vEnvCol1, 1.0f / 128.0f);
    vscalar(g_vEnvCol1, vEnvCol2, 1.0f / 128.0f);

    for (int i = 0; i < lNrLights; i++)
        Lights[i] = pLightsFromListUser[i];

    uint32 *pDirs = pDstDir;
    uint32 *pCols = pDstCol;
    float *pSP_Src = reinterpret_cast<float *>(SPR_LIGHT_BUFFER);
    int iEntriesTaken = 0;

    const char *pPackedVertices = reinterpret_cast<const char *>(ResolvePrim(Prim.lVertices));
    const char *pPackedNormals = reinterpret_cast<const char *>(ResolvePrim(Prim.lUVCds));
    const ZPrimChunk *pPrimChunks = reinterpret_cast<const ZPrimChunk *>(ResolvePrim(Prim.lPrimChunks));

    for (uint32 a = 0; a < Prim.lNrChunks; a++) {
        int32 lElems = pPrimChunks->m_lNrElems;
        float fScale = pPrimChunks->m_fVertexScale;
        const int32 *pDMAVertices;
        const int32 *pDMANormals;
        int32 lCurrentDelta[4];
        int32 lCurrentDeltaNorm[2];

        const SPackedStreamHeader *pVertexHeader = reinterpret_cast<const SPackedStreamHeader *>(pPackedVertices);
        const SPackedStreamHeader *pNormalHeader = reinterpret_cast<const SPackedStreamHeader *>(pPackedNormals);
        lCurrentDelta[0] = pVertexHeader->initial.x;
        lCurrentDelta[1] = pVertexHeader->initial.y;
        lCurrentDelta[2] = pVertexHeader->initial.z;
        lCurrentDelta[3] = pVertexHeader->initial.w;
        lCurrentDeltaNorm[0] = pNormalHeader->initial.z;
        lCurrentDeltaNorm[1] = pNormalHeader->initial.w;

        const uint32 lStart = lElems + 3;
        const uint64 lStartNorm = lElems + 4;
        const bool bPackBits = static_cast<uint64>(pVertexHeader->lUnpackCode) == static_cast<uint64>((lElems << 16) | lStart | VIFCODE_UNPACK_FLG | VIFCODE_UNPACK_V4_8);
        const bool bPackBitsNorm = static_cast<uint64>(pNormalHeader->lUnpackCode) == (static_cast<uint64>(static_cast<uint32>((lElems << 16) | VIFCODE_UNPACK_V4_8)) | lStartNorm | VIFCODE_UNPACK_FLG);

        pDMAVertices = reinterpret_cast<const int32 *>(pVertexHeader + 1);
        pDMANormals = reinterpret_cast<const int32 *>(pNormalHeader + 1);
        for (uint32 b = 0; b < static_cast<uint32>(lElems); b++) {
            int32 lDeltaX;
            int32 lDeltaY;
            int32 lDeltaZ;
            int32 lDeltaW;
            if (bPackBits) {
                const SPackedStripDelta8 *pDelta = reinterpret_cast<const SPackedStripDelta8 *>(pDMAVertices);
                lDeltaX = pDelta->x;
                lDeltaY = pDelta->y;
                lDeltaZ = pDelta->z;
                lDeltaW = pDelta->w;
                pDMAVertices += sizeof(*pDelta) / sizeof(*pDMAVertices);
            } else {
                const SPackedStripDelta16 *pDelta = reinterpret_cast<const SPackedStripDelta16 *>(pDMAVertices);
                lDeltaX = pDelta->x;
                lDeltaY = pDelta->y;
                lDeltaZ = pDelta->z;
                lDeltaW = pDelta->w;
                pDMAVertices += sizeof(*pDelta) / sizeof(*pDMAVertices);
            }
            lCurrentDelta[0] += lDeltaX;
            lCurrentDelta[1] += lDeltaY;
            lCurrentDelta[2] += lDeltaZ;
            lCurrentDelta[3] += lDeltaW;
            const float fVertexX = lCurrentDelta[0] * fScale;
            const float fVertexY = lCurrentDelta[1] * fScale;
            const float fVertexZ = lCurrentDelta[2] * fScale;
            const float fNormalZ = lCurrentDelta[3] / 63.0f;

            if (bPackBitsNorm) {
                const SPackedStripDelta8 *pDelta = reinterpret_cast<const SPackedStripDelta8 *>(pDMANormals);
                lDeltaZ = pDelta->z;
                lDeltaW = pDelta->w;
                pDMANormals += sizeof(*pDelta) / sizeof(*pDMANormals);
            } else {
                const SPackedStripDelta16 *pDelta = reinterpret_cast<const SPackedStripDelta16 *>(pDMANormals);
                lDeltaZ = pDelta->z;
                lDeltaW = pDelta->w;
                pDMANormals += sizeof(*pDelta) / sizeof(*pDMANormals);
            }
            lCurrentDeltaNorm[0] += lDeltaZ;
            lCurrentDeltaNorm[1] += lDeltaW;
            const float fNormalX = lCurrentDeltaNorm[0] / 63.0f;
            const float fNormalY = lCurrentDeltaNorm[1] / 63.0f;

            if (iEntriesTaken == LIGHT_BUFFER_ENTRIES) {
                FlushLightBuffer(pDirs, pCols, reinterpret_cast<float *>(SPR_LIGHT_BUFFER), iEntriesTaken, RootToObj, ObjToRoot, lNrLights, bGotNormMap, bIsDirectional);
                pDirs += LIGHT_BUFFER_ENTRIES;
                pCols += LIGHT_BUFFER_ENTRIES;
                pSP_Src = reinterpret_cast<float *>(SPR_LIGHT_BUFFER);
                iEntriesTaken = 0;
            }

            *pSP_Src++ = fVertexX;
            *pSP_Src++ = fVertexY;
            *pSP_Src++ = fVertexZ;
            *pSP_Src++ = 0.0f;
            *pSP_Src++ = fNormalX;
            *pSP_Src++ = fNormalY;
            *pSP_Src++ = fNormalZ;
            *pSP_Src++ = 0.0f;
            pSP_Src += 8;
            iEntriesTaken++;
        }

        pPackedVertices += pPrimChunks->m_lDMAVertexSize * 16;
        pPackedNormals += pPrimChunks->m_lDMAUVSize * 16;
        pPrimChunks++;
    }

    if (iEntriesTaken > 0)
        FlushLightBuffer(pDirs, pCols, reinterpret_cast<float *>(SPR_LIGHT_BUFFER), iEntriesTaken, RootToObj, ObjToRoot, lNrLights, bGotNormMap, bIsDirectional);

    for (int i = 0; i < lNrLights; i++)
        pLightsFromListUser[i] = Lights[i];
}

static inline int32 FloatBits(float value) {
    return *reinterpret_cast<int32 *>(&value);
}

static inline void TransformPoint(float *vres, const float *vSrc, const ZMatrix &mat) {
    vmmul(vres, vSrc, mat.m0[0]);
    vadd(vres, mat.p0);
}

static inline uint32 PackColor(const Vec3 &v) {
    uint32 uRes;
    ZPackUnitColor(uRes, v.x, v.y, v.z, 255.0f, 0.0f, 0.5f, 1.0f);
    return uRes;
}

// 0x00288d74: FlushLightBuffer (1856 bytes)
void FlushLightBuffer(uint32 *pOutDirs, uint32 *pOutCols, float *pSrc, const int iNumEntries, const ZMatrix &RootToObj, const ZMatrix &ObjToRoot, const int iNrLights, const bool bGotNormMap, const bool bIsDirectional) {
    if (bIsDirectional)
        ApplyDirectionalLighting(pSrc, iNumEntries);
    else
        ApplyEnvironmentLighting(pSrc, iNumEntries);

    for (int l = 0; l < iNrLights; l++) {
        const ZBaseGeom &light = *Lights[l];
        ZOldDrawBase *pDrawBase = static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase());
        const ZMatrix &LtoW = static_cast<ZLightDrawEntry *>(pDrawBase->GetDrawIdToPointer()[light.m_lDrawId & DRAW_ID_INDEX_MASK])->m_RootMatrix;
        const SPrimLight *pPrimLight = static_cast<const SPrimLight *>(ResolvePrim(light.GetPrimHandle()));

        V3 Color;
        Color[0] = static_cast<float>((pPrimLight->lDiffuseColor >> 16) & 0xff);
        Color[1] = static_cast<float>((pPrimLight->lDiffuseColor >> 8) & 0xff);
        Color[2] = static_cast<float>(pPrimLight->lDiffuseColor & 0xff);
        vscalar(Color, Color, pPrimLight->fMultiplier / 255.0f);

        float fDistOffset;
        float fDistScale;
        GetDistAttenuation(pPrimLight, &fDistScale, &fDistOffset);

        V3 lPos;
        TransformPoint(lPos, LtoW.p0, RootToObj);
        const Vec3 vLightPos(lPos[0], lPos[1], lPos[2]);
        const Vec3 vLightCol(Color[0], Color[1], Color[2]);
        const float lumi = GetLuminance(Color[0], Color[1], Color[2]);

        if (pPrimLight->lLightType == LIGHTTYPE_OMNI || pPrimLight->lLightType == LIGHTTYPE_SPOTSQUARE) {
            if (pPrimLight->lLightType == LIGHTTYPE_OMNI) {
                const SPrimLightSpotPS2 *pSpotLight = static_cast<const SPrimLightSpotPS2 *>(pPrimLight);
                const float fCircSpotScale = pSpotLight->fLightConst2;
                const float fCircSpotAdd = -pSpotLight->fCosFallOff * fCircSpotScale;
                V3 lTmp = { LtoW.m0[0][0], LtoW.m0[0][1], LtoW.m0[0][2] };
                vmmul(lTmp, RootToObj.m0[0]);
                const Vec3 lDir = Normalize(Vec3(lTmp[0], lTmp[1], lTmp[2]));
                ApplyCircSpotLighting(pSrc, iNumEntries, vLightPos, vLightCol, lDir, fDistScale, fDistOffset, fCircSpotScale, fCircSpotAdd, lumi);
            } else {
                const SPrimLightSpotSquarePS2 *pSquareLight = static_cast<const SPrimLightSpotSquarePS2 *>(pPrimLight);
                M33 toProj;
                mmtmul(toProj, ObjToRoot.m0[0], LtoW.m0[0]);
                const float fTanHotSpot = tanf(pSquareLight->fHotSpot);
                const float fTanFallOff = tanf(pSquareLight->fFallOff);
                const float fTanFallOffX = ZSqrt(pSquareLight->fAspect) * fTanFallOff;
                const float fTanFallOffY = fTanFallOffX / pSquareLight->fAspect;
                const float hotpct = fTanHotSpot / fTanFallOff;
                const float ihotpct = 1.0f - hotpct;
                const float fScaleX = 1.0f / (fTanFallOffX * ihotpct);
                const float fScaleY = 1.0f / (fTanFallOffY * ihotpct);
                const float fSquareAdd = -1.0f / ihotpct;
                toProj[6] *= fScaleX;
                toProj[3] *= fScaleX;
                toProj[0] *= fScaleX;
                toProj[7] *= fScaleY;
                toProj[4] *= fScaleY;
                toProj[1] *= fScaleY;
                ApplySquareSpotLighting(pSrc, iNumEntries, vLightPos, vLightCol, toProj, fDistScale, fDistOffset, fSquareAdd, lumi);
            }
        } else {
            ApplyOmniLighting(pSrc, iNumEntries, vLightPos, vLightCol, fDistScale, fDistOffset, lumi);
        }
    }

    for (int i = 0; i < iNumEntries; i++) {
        const Vec3 norm(pSrc[4], pSrc[5], pSrc[6]);
        Vec3 dir(pSrc[8], pSrc[9], pSrc[10]);
        Vec3 color(pSrc[12], pSrc[13], pSrc[14]);
        color.x = ZMin(color.x, 2.0f);
        color.y = ZMin(color.y, 2.0f);
        color.z = ZMin(color.z, 2.0f);
        if (bGotNormMap) {
            float scale = 1.3f;
            float fLenSq = ZDot(&dir.x, &dir.x);
            fLenSq = ZSqrt(fLenSq);
            if (FloatBits(fLenSq) > 0) {
                const float fUnitScale = 1.0f / fLenSq;
                dir.x *= fUnitScale;
                dir.y *= fUnitScale;
                dir.z *= fUnitScale;
                float myDot = ZMin(ZMax(ZDot(&norm.x, &dir.x), 0.0f), 1.0f);

                if (FloatBits(myDot) > 0)
                    scale = 1.0f / myDot;
                scale = ZMin(scale, 1.3f);
            }
            const float fColorScale = ZMin(2.0f / ZMax(ZMax(color.x, color.y), ZMax(color.z, 0.00001f)), scale);
            color.x *= fColorScale;
            color.y *= fColorScale;
            color.z *= fColorScale;
        }
        pSrc += 16;
        *pOutDirs++ = PackColor(Vec3(dir.x * 0.5f + 0.5f, dir.y * 0.5f + 0.5f, dir.z * 0.5f + 0.5f));
        *pOutCols++ = PackColor(Vec3(color.x * 0.5f, color.y * 0.5f, color.z * 0.5f));
    }
}

// 0x002894b4: GetDistAttenuation (96 bytes)
void GetDistAttenuation(const SPrimLight *pPrimLight, float *pDistScale, float *pDistOffset) {
    switch (pPrimLight->lLightType) {
    case LIGHTTYPE_SPOT:
        *pDistOffset = static_cast<const SPrimLightOmniPS2 *>(pPrimLight)->fLightConst1;
        *pDistScale = -static_cast<const SPrimLightOmniPS2 *>(pPrimLight)->fInverseFarMinusNear;
        break;
    case LIGHTTYPE_OMNI:
        *pDistOffset = static_cast<const SPrimLightSpotPS2 *>(pPrimLight)->fLightConst1;
        *pDistScale = -static_cast<const SPrimLightSpotPS2 *>(pPrimLight)->fScale;
        break;
    case LIGHTTYPE_SPOTSQUARE:
        *pDistOffset = static_cast<const SPrimLightSpotSquarePS2 *>(pPrimLight)->fLightConst1;
        *pDistScale = -static_cast<const SPrimLightSpotSquarePS2 *>(pPrimLight)->fScale;
        break;
    default:
        ZDebugBreak();
        break;
    }
}

// Fixed scale the VU0 distance attenuation program multiplies the squared
// distance with, so a light of a given range reaches zero inside its radius.
static const float g_fDistAttenuationBias = 0.0001f;

#if !defined(OPENBLOOD_TARGET_PS2)
struct SDot3Vertex {
    V4 position;
    V4 normal;
    V4 direction;
    V4 color;
};

void SetDot3Environment(bool directional, const float *axis, const float *ambient, const float *direct, const float *normal, float *direction, float *color) {
    float dot = ZDot(axis, normal);
    float facing = ZMax(dot, 0.0f);
    if (directional) {
        float ambientLuminance = GetLuminance(ambient[0], ambient[1], ambient[2]);
        float directLuminance = GetLuminance(direct[0], direct[1], direct[2]);
        for (int i = 0; i < 3; i++) {
            color[i] = ambient[i] + (direct[i] - ambient[i]) * facing;
            direction[i] = normal[i] * ambientLuminance + (axis[i] * directLuminance) * facing;
        }
    } else {
        for (int i = 0; i < 3; i++) {
            color[i] = (ambient[i] + direct[i]) * 0.5f + (direct[i] - ambient[i]) * 0.5f * dot;
            direction[i] = (normal[i] + axis[i] * facing) - normal[i] * facing;
        }
        float length = ZSqrt(ZDot(direction, direction));
        if (length > 0.0f)
            vscalar(direction, direction, GetLuminance(color[0], color[1], color[2]) / length);
    }
}

static float SpotIntensity(const SDot3Light &light, const float *toLight) {
    float cone;
    if (light.shape == DOT3_CIRCULAR_SPOT) {
        cone = fclamp(light.coneOffset - ZDot(light.axis, toLight) * light.coneScale, 0.0f, 1.0f);
    } else {
        V3 projected;
        vmmul(projected, toLight, light.projection);
        float depth = -projected[2];
        if (depth <= 0.0f)
            return 0.0f;
        float horizontal = fclamp(-light.coneOffset - ZAbs(projected[0] / depth), 0.0f, 1.0f);
        float vertical = fclamp(-light.coneOffset - ZAbs(projected[1] / depth), 0.0f, 1.0f);
        cone = horizontal * vertical;
    }
    return cone * cone * (3.0f - 2.0f * cone);
}

void AddDot3Light(const SDot3Light &light, const float *position, const float *normal, float *direction, float *color) {
    V3 toLight;
    vsub(toLight, light.position, position);
    float distance = ZSqrt(ZDot(toLight, toLight));
    if (distance == 0.0f)
        return;
    vscalar(toLight, toLight, 1.0f / distance);
    float range = fclamp(light.rangeOffset + light.rangeScale * distance, 0.0f, 1.0f);
    float intensity = range * fclamp(ZDot(normal, toLight), 0.0f, 1.0f);
    float directionFloor = g_fDistAttenuationBias;
    if (light.shape != DOT3_OMNI) {
        intensity *= SpotIntensity(light, toLight);
        directionFloor *= 2.0f;
    }
    float weight = light.luminance * ZMax(intensity, directionFloor);
    for (int i = 0; i < 3; i++) {
        color[i] += light.color[i] * intensity;
        direction[i] += toLight[i] * weight;
    }
}

static void ApplyDot3Light(float *vertices, int count, SDot3Light &light, const Vec3 &position, const Vec3 &color, float scale, float offset, float luminance) {
    v3copy(light.position, &position.x);
    v3copy(light.color, &color.x);
    light.rangeScale = scale;
    light.rangeOffset = offset;
    light.luminance = luminance;
    SDot3Vertex *vertex = reinterpret_cast<SDot3Vertex *>(vertices);
    for (int i = 0; i < count; i++, vertex++)
        AddDot3Light(light, vertex->position, vertex->normal, vertex->direction, vertex->color);
}
#endif

// 0x00289514: ApplyOmniLighting (292 bytes)
void ApplyOmniLighting(float *pSrc, const int iNumVerts, const Vec3 &vPosLight, const Vec3 &vColLight, const float fDistScale, const float fDistOffset, const float lumi) {
#if defined(OPENBLOOD_TARGET_PS2)
    SLightSetup Setup;
    Setup.vLumi.x = lumi;
    Setup.vLumi.y = lumi;
    Setup.vLumi.z = lumi;
    Setup.vLumi.w = 0.0f;
    Setup.vAttenuation.x = fDistScale;
    Setup.vAttenuation.y = fDistOffset;
    Setup.vAttenuation.z = g_fDistAttenuationBias;
    Setup.vAttenuation.w = 0.0f;
    Setup.vPosition.x = vPosLight.x;
    Setup.vPosition.y = vPosLight.y;
    Setup.vPosition.z = vPosLight.z;
    Setup.vPosition.w = 0.0f;
    Setup.vColor.x = vColLight.x;
    Setup.vColor.y = vColLight.y;
    Setup.vColor.z = vColLight.z;
    Setup.vColor.w = 0.0f;

    // Each vertex is four quads: position, normal, lit colour and lit
    // direction. The VU0 program lights two vertices per call, so the sequence
    // below is the hand-pipelined loop the original ran. Its two cursors stay
    // in $t0/$t1, so pin them there: %0 is the current vertex, %1 the last.
    register float *pVertex __asm__("$8");
    register float *pLastVertex __asm__("$9");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "sll %1, %2, 6\n\t"
        "daddu %0, %3, $0\n\t"
        "add %1, %3, %1\n\t"
        "addiu %0, %0, -0x40\n\t"
        "addiu %1, %1, -0x40\n\t"
        "lqc2 $vf28, %4\n\t"
        "lqc2 $vf29, %5\n\t"
        "lqc2 $vf30, %6\n\t"
        "lqc2 $vf31, %7\n\t"
        "lqc2 $vf1, 0x40(%0)\n\t"
        "lqc2 $vf2, 0x50(%0)\n\t"
        "vcallms 0x0\n\t"
        "lqc2 $vf11, 0x80(%0)\n\t"
        "lqc2 $vf12, 0x90(%0)\n\t"
        "vcallms 0x88\n\t"
        "lqc2 $vf1, 0xc0(%0)\n\t"
        "lqc2 $vf2, 0xd0(%0)\n\t"
        "vcallms 0x0\n\t"
        "lqc2 $vf11, 0x100(%0)\n\t"
        "lqc2 $vf12, 0x110(%0)\n\t"
        "vcallms 0x88\n\t"
        "lqc2 $vf1, 0x140(%0)\n\t"
        "lqc2 $vf2, 0x150(%0)\n\t"
        "lqc2 $vf4, 0x60(%0)\n\t"
        "lqc2 $vf3, 0x70(%0)\n\t"
        "vcallms 0x0\n\t"
        "nop\n\t"
        "1:\n\t"
        "lqc2 $vf11, 0x180(%0)\n\t"
        "lqc2 $vf12, 0x190(%0)\n\t"
        "lqc2 $vf14, 0xa0(%0)\n\t"
        "lqc2 $vf13, 0xb0(%0)\n\t"
        "vcallms 0x88\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf17, 0x20(%0)\n\t"
        "beq %0, %1, 2f\n\t"
        "sqc2 $vf16, 0x30(%0)\n\t"
        "lqc2 $vf1, 0x180(%0)\n\t"
        "lqc2 $vf2, 0x190(%0)\n\t"
        "lqc2 $vf4, 0xa0(%0)\n\t"
        "lqc2 $vf3, 0xb0(%0)\n\t"
        "vcallms 0x0\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf22, 0x20(%0)\n\t"
        "bne %0, %1, 1b\n\t"
        "sqc2 $vf21, 0x30(%0)\n\t"
        "2:\n\t"
        ".set reorder\n\t"
        : "=&r"(pVertex), "=&r"(pLastVertex)
        : "r"(iNumVerts), "r"(pSrc), "m"(Setup.vLumi), "m"(Setup.vAttenuation), "m"(Setup.vPosition), "m"(Setup.vColor)
        : "memory");
#else
    SDot3Light light;
    light.shape = DOT3_OMNI;
    ApplyDot3Light(pSrc, iNumVerts, light, vPosLight, vColLight, fDistScale, fDistOffset, lumi);
#endif
}

// 0x00289638: ApplyCircSpotLighting (416 bytes)
void ApplyCircSpotLighting(float *pSrc, const int iNumVerts, const Vec3 &vPosLight, const Vec3 &vColLight, const Vec3 &vDirLight, const float fDistScale, const float fDistOffset, const float fCircSpotScale, const float fCircSpotAdd, const float lumi) {
#if defined(OPENBLOOD_TARGET_PS2)
    SCircSpotLightSetup Setup;
    const float fDoubleLumi = lumi + lumi;
    Setup.vDirX.x = 0.0f;
    Setup.vDirX.y = 0.0f;
    Setup.vDirX.z = vDirLight.x;
    Setup.vDirX.w = 0.0f;
    Setup.vDirY.x = 0.0f;
    Setup.vDirY.y = 0.0f;
    Setup.vDirY.z = vDirLight.y;
    Setup.vDirY.w = 0.0f;
    Setup.vDirZ.x = 0.0f;
    Setup.vDirZ.y = 0.0f;
    Setup.vDirZ.z = vDirLight.z;
    Setup.vDirZ.w = 0.0f;
    Setup.vAttenuation.x = fDistOffset;
    Setup.vAttenuation.y = 0.0f;
    Setup.vAttenuation.z = fCircSpotAdd;
    Setup.vAttenuation.w = 0.0f;
    Setup.vScale.x = fDistScale;
    Setup.vScale.y = 1.5f;
    Setup.vScale.z = -fCircSpotScale;
    Setup.vScale.w = 0.0f;
    Setup.vLumi.x = fDoubleLumi;
    Setup.vLumi.y = fDoubleLumi;
    Setup.vLumi.z = fDoubleLumi;
    Setup.vLumi.w = 0.0f;
    Setup.vPosition.x = vPosLight.x;
    Setup.vPosition.y = vPosLight.y;
    Setup.vPosition.z = vPosLight.z;
    Setup.vPosition.w = 0.0f;
    Setup.vColor.x = vColLight.x + vColLight.x;
    Setup.vColor.y = vColLight.y + vColLight.y;
    Setup.vColor.z = vColLight.z + vColLight.z;
    Setup.vColor.w = 0.0001f;

    // The VU0 sequence keeps its two cursors in $t0/$t1, so pin them there and
    // let the sequence itself walk them: %0 is the current vertex, %1 the last.
    register float *pVertex __asm__("$8");
    register float *pLastVertex __asm__("$9");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "sll %1, %2, 6\n\t"
        "daddu %0, %3, $0\n\t"
        "add %1, %3, %1\n\t"
        "addiu %0, %0, -0x40\n\t"
        "addiu %1, %1, -0x40\n\t"
        "lqc2 $vf6, %4\n\t"
        "lqc2 $vf7, %5\n\t"
        "lqc2 $vf8, %6\n\t"
        "lqc2 $vf27, %7\n\t"
        "lqc2 $vf28, %8\n\t"
        "lqc2 $vf29, %9\n\t"
        "lqc2 $vf30, %10\n\t"
        "lqc2 $vf31, %11\n\t"
        "lqc2 $vf1, 0x40(%0)\n\t"
        "lqc2 $vf2, 0x50(%0)\n\t"
        "vcallms 0x110\n\t"
        "lqc2 $vf11, 0x80(%0)\n\t"
        "lqc2 $vf12, 0x90(%0)\n\t"
        "vcallms 0x1b0\n\t"
        "lqc2 $vf1, 0xc0(%0)\n\t"
        "lqc2 $vf2, 0xd0(%0)\n\t"
        "vcallms 0x110\n\t"
        "lqc2 $vf11, 0x100(%0)\n\t"
        "lqc2 $vf12, 0x110(%0)\n\t"
        "vcallms 0x1b0\n\t"
        "lqc2 $vf1, 0x140(%0)\n\t"
        "lqc2 $vf2, 0x150(%0)\n\t"
        "lqc2 $vf4, 0x60(%0)\n\t"
        "lqc2 $vf3, 0x70(%0)\n\t"
        "vcallms 0x110\n\t"
        "nop\n\t"
        "1:\n\t"
        "lqc2 $vf11, 0x180(%0)\n\t"
        "lqc2 $vf12, 0x190(%0)\n\t"
        "lqc2 $vf14, 0xa0(%0)\n\t"
        "lqc2 $vf13, 0xb0(%0)\n\t"
        "vcallms 0x1b0\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf17, 0x20(%0)\n\t"
        "beq %0, %1, 2f\n\t"
        "sqc2 $vf16, 0x30(%0)\n\t"
        "lqc2 $vf1, 0x180(%0)\n\t"
        "lqc2 $vf2, 0x190(%0)\n\t"
        "lqc2 $vf4, 0xa0(%0)\n\t"
        "lqc2 $vf3, 0xb0(%0)\n\t"
        "vcallms 0x110\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf22, 0x20(%0)\n\t"
        "bne %0, %1, 1b\n\t"
        "sqc2 $vf21, 0x30(%0)\n\t"
        "2:\n\t"
        ".set reorder\n\t"
        : "=&r"(pVertex), "=&r"(pLastVertex)
        : "r"(iNumVerts), "r"(pSrc), "m"(Setup.vDirX), "m"(Setup.vDirY), "m"(Setup.vDirZ), "m"(Setup.vAttenuation), "m"(Setup.vScale), "m"(Setup.vLumi), "m"(Setup.vPosition), "m"(Setup.vColor)
        : "memory");
#else
    SDot3Light light;
    light.shape = DOT3_CIRCULAR_SPOT;
    v3copy(light.axis, &vDirLight.x);
    light.coneScale = fCircSpotScale;
    light.coneOffset = fCircSpotAdd;
    ApplyDot3Light(pSrc, iNumVerts, light, vPosLight, vColLight, fDistScale, fDistOffset, lumi);
#endif
}

// 0x002897d8: ApplySquareSpotLighting (576 bytes)
void ApplySquareSpotLighting(float *pSrc, const int iNumVerts, const Vec3 &vPosLight, const Vec3 &vColLight, const float *mMatProj, const float fDistScale, const float fDistOffset, const float fSquareAdd, const float lumi) {
#if defined(OPENBLOOD_TARGET_PS2)
    float pArgs[32] = {
        0.0f, -mMatProj[6], -mMatProj[7], -mMatProj[8],
        0.0f, -mMatProj[3], -mMatProj[4], -mMatProj[5],
        0.0f, -mMatProj[0], -mMatProj[1], -mMatProj[2],
        -fDistOffset, fSquareAdd, fSquareAdd, -1.0f,
        -fDistScale, 1.0f, 1.0f, 0.0f,
        lumi * -2.0f, lumi * -2.0f, lumi * -2.0f, 0.0f,
        vPosLight.x, vPosLight.y, vPosLight.z, 0.0f,
        vColLight.x + vColLight.x, vColLight.y + vColLight.y, vColLight.z + vColLight.z, 0.0001f
    };

    register float *pVertex __asm__("$8");
    register float *pLastVertex __asm__("$9");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "sll %1, %2, 6\n\t"
        "daddu %0, %3, $0\n\t"
        "add %1, %3, %1\n\t"
        "addiu %0, %0, -0x40\n\t"
        "addiu %1, %1, -0x40\n\t"
        "lqc2 $vf24, %4\n\t"
        "lqc2 $vf25, %5\n\t"
        "lqc2 $vf26, %6\n\t"
        "lqc2 $vf27, %7\n\t"
        "lqc2 $vf28, %8\n\t"
        "lqc2 $vf29, %9\n\t"
        "lqc2 $vf30, %10\n\t"
        "lqc2 $vf31, %11\n\t"
        "lqc2 $vf1, 0x40(%0)\n\t"
        "lqc2 $vf2, 0x50(%0)\n\t"
        "vcallms 0x250\n\t"
        "lqc2 $vf11, 0x80(%0)\n\t"
        "lqc2 $vf12, 0x90(%0)\n\t"
        "vcallms 0x328\n\t"
        "lqc2 $vf1, 0xc0(%0)\n\t"
        "lqc2 $vf2, 0xd0(%0)\n\t"
        "vcallms 0x250\n\t"
        "lqc2 $vf11, 0x100(%0)\n\t"
        "lqc2 $vf12, 0x110(%0)\n\t"
        "vcallms 0x328\n\t"
        "lqc2 $vf1, 0x140(%0)\n\t"
        "lqc2 $vf2, 0x150(%0)\n\t"
        "lqc2 $vf4, 0x60(%0)\n\t"
        "lqc2 $vf3, 0x70(%0)\n\t"
        "vcallms 0x250\n\t"
        "nop\n\t"
        "1:\n\t"
        "lqc2 $vf11, 0x180(%0)\n\t"
        "lqc2 $vf12, 0x190(%0)\n\t"
        "lqc2 $vf14, 0xa0(%0)\n\t"
        "lqc2 $vf13, 0xb0(%0)\n\t"
        "vcallms 0x328\n\t"
        "nop\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf17, 0x20(%0)\n\t"
        "beq %0, %1, 2f\n\t"
        "sqc2 $vf16, 0x30(%0)\n\t"
        "lqc2 $vf1, 0x180(%0)\n\t"
        "lqc2 $vf2, 0x190(%0)\n\t"
        "lqc2 $vf4, 0xa0(%0)\n\t"
        "lqc2 $vf3, 0xb0(%0)\n\t"
        "vcallms 0x250\n\t"
        "nop\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf22, 0x20(%0)\n\t"
        "bne %0, %1, 1b\n\t"
        "sqc2 $vf21, 0x30(%0)\n\t"
        "2:\n\t"
        ".set reorder\n\t"
        : "=&r"(pVertex), "=&r"(pLastVertex)
        : "r"(iNumVerts), "r"(pSrc), "m"(pArgs[0]), "m"(pArgs[4]), "m"(pArgs[8]), "m"(pArgs[12]), "m"(pArgs[16]), "m"(pArgs[20]), "m"(pArgs[24]), "m"(pArgs[28])
        : "memory");
#else
    SDot3Light light;
    light.shape = DOT3_SQUARE_SPOT;
    memcpy(light.projection, mMatProj, sizeof(light.projection));
    light.coneOffset = fSquareAdd;
    ApplyDot3Light(pSrc, iNumVerts, light, vPosLight, vColLight, fDistScale, fDistOffset, lumi);
#endif
}

// 0x00289a18: ApplyEnvironmentLighting (536 bytes)
void ApplyEnvironmentLighting(float *pSrc, const int iNumVerts) {
#if defined(OPENBLOOD_TARGET_PS2)
    const float dx = g_vEnvDir[0];
    const float dy = g_vEnvDir[1];
    const float dz = g_vEnvDir[2];
    const float fDr = (g_vEnvCol2[0] - g_vEnvCol1[0]) * 0.5f;
    const float fDg = (g_vEnvCol2[1] - g_vEnvCol1[1]) * 0.5f;
    const float fDb = (g_vEnvCol2[2] - g_vEnvCol1[2]) * 0.5f;
    float pArgs[31] = {
        0.0f, 0.0f, GetLuminance(1.0f, 0.0f, 0.0f), 0.0f,
        0.0f, 0.0f, GetLuminance(0.0f, 1.0f, 0.0f), 0.0f,
        0.0f, 0.0f, GetLuminance(0.0f, 0.0f, 1.0f), 0.0f,
        dx * fDr, dx * fDg, dx * fDb, dx,
        dy * fDr, dy * fDg, dy * fDb, dy,
        dz * fDr, dz * fDg, dz * fDb, dz,
        (g_vEnvCol2[0] + g_vEnvCol1[0]) * 0.5f, (g_vEnvCol2[1] + g_vEnvCol1[1]) * 0.5f, (g_vEnvCol2[2] + g_vEnvCol1[2]) * 0.5f, 0.0f,
        dx, dy, dz
    };

    register float *pVertex __asm__("$8");
    register float *pLastVertex __asm__("$9");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "sll %1, %2, 6\n\t"
        "daddu %0, %3, $0\n\t"
        "add %1, %3, %1\n\t"
        "addiu %0, %0, -0x40\n\t"
        "addiu %1, %1, -0x40\n\t"
        "lqc2 $vf6, %4\n\t"
        "lqc2 $vf7, %5\n\t"
        "lqc2 $vf8, %6\n\t"
        "lqc2 $vf27, %7\n\t"
        "lqc2 $vf28, %8\n\t"
        "lqc2 $vf29, %9\n\t"
        "lqc2 $vf30, %10\n\t"
        "lqc2 $vf31, %11\n\t"
        "lqc2 $vf2, 0x50(%0)\n\t"
        "vcallms 0x400\n\t"
        "lqc2 $vf12, 0x90(%0)\n\t"
        "vcallms 0x478\n\t"
        "lqc2 $vf2, 0xd0(%0)\n\t"
        "vcallms 0x400\n\t"
        "lqc2 $vf12, 0x110(%0)\n\t"
        "vcallms 0x478\n\t"
        "1:\n\t"
        "lqc2 $vf2, 0x150(%0)\n\t"
        "vcallms 0x400\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf17, 0x20(%0)\n\t"
        "beq %0, %1, 2f\n\t"
        "sqc2 $vf16, 0x30(%0)\n\t"
        "lqc2 $vf12, 0x150(%0)\n\t"
        "vcallms 0x478\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf22, 0x20(%0)\n\t"
        "bne %0, %1, 1b\n\t"
        "sqc2 $vf21, 0x30(%0)\n\t"
        "2:\n\t"
        ".set reorder\n\t"
        : "=&r"(pVertex), "=&r"(pLastVertex)
        : "r"(iNumVerts), "r"(pSrc), "m"(pArgs[0]), "m"(pArgs[4]), "m"(pArgs[8]), "m"(pArgs[12]), "m"(pArgs[16]), "m"(pArgs[20]), "m"(pArgs[24]), "m"(pArgs[28])
        : "memory");
#else
    SDot3Vertex *vertex = reinterpret_cast<SDot3Vertex *>(pSrc);
    for (int i = 0; i < iNumVerts; i++, vertex++)
        SetDot3Environment(false, g_vEnvDir, g_vEnvCol1, g_vEnvCol2, vertex->normal, vertex->direction, vertex->color);
#endif
}

// 0x00289c30: ApplyDirectionalLighting (384 bytes)
void ApplyDirectionalLighting(float *pSrc, const int iNumVerts) {
#if defined(OPENBLOOD_TARGET_PS2)
    SDirectionalLightSetup Setup;
    const float fBrightness1 = (g_vEnvCol1[0] * 76.0f + g_vEnvCol1[1] * 150.0f + g_vEnvCol1[2] * 29.0f) / 255.0f;
    const float fBrightness2 = (g_vEnvCol2[0] * 76.0f + g_vEnvCol2[1] * 150.0f + g_vEnvCol2[2] * 29.0f) / 255.0f;
    Setup.vDirX.x = g_vEnvDir[0];
    Setup.vDirX.y = 0.0f;
    Setup.vDirX.z = 0.0f;
    Setup.vDirX.w = 0.0f;
    // The setup quads are independent, so the assignment order below only
    // fixes the original's store scheduling and can be read in any order.
    Setup.vDirY.y = 0.0f;
    Setup.vDirY.z = 0.0f;
    Setup.vDirY.x = g_vEnvDir[1];
    Setup.vDirY.w = 0.0f;
    Setup.vDirZ.y = 0.0f;
    Setup.vDirZ.z = 0.0f;
    Setup.vDirZ.w = 0.0f;
    Setup.vDirZ.x = g_vEnvDir[2];
    Setup.vEnvColor.x = g_vEnvCol1[0];
    Setup.vEnvColor.y = g_vEnvCol1[1];
    Setup.vEnvColor.z = g_vEnvCol1[2];
    Setup.vEnvColor.w = fBrightness1;
    Setup.vColorDelta.x = g_vEnvCol2[0] - g_vEnvCol1[0];
    Setup.vColorDelta.y = g_vEnvCol2[1] - g_vEnvCol1[1];
    Setup.vColorDelta.z = g_vEnvCol2[2] - g_vEnvCol1[2];
    Setup.vColorDelta.w = 0.0f;
    Setup.vDirectionalColor.x = fBrightness2 * g_vEnvDir[0];
    Setup.vDirectionalColor.y = fBrightness2 * g_vEnvDir[1];
    Setup.vDirectionalColor.z = fBrightness2 * g_vEnvDir[2];
    Setup.vDirectionalColor.w = 0.0f;

    // The VU0 sequence keeps its two cursors in $t0/$t1, so pin them there and
    // let the sequence itself walk them: %0 is the current vertex, %1 the last.
    register float *pVertex __asm__("$8");
    register float *pLastVertex __asm__("$9");
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "sll %1, %2, 6\n\t"
        "daddu %0, %3, $0\n\t"
        "add %1, %3, %1\n\t"
        "addiu %0, %0, -0x40\n\t"
        "addiu %1, %1, -0x40\n\t"
        "lqc2 $vf6, %4\n\t"
        "lqc2 $vf7, %5\n\t"
        "lqc2 $vf8, %6\n\t"
        "lqc2 $vf29, %7\n\t"
        "lqc2 $vf30, %8\n\t"
        "lqc2 $vf31, %9\n\t"
        "lqc2 $vf2, 0x50(%0)\n\t"
        "vcallms 0x4f0\n\t"
        "lqc2 $vf12, 0x90(%0)\n\t"
        "vcallms 0x530\n\t"
        "nop\n\t"
        "1:\n\t"
        "lqc2 $vf2, 0xd0(%0)\n\t"
        "vcallms 0x4f0\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf17, 0x20(%0)\n\t"
        "beq %0, %1, 2f\n\t"
        "sqc2 $vf16, 0x30(%0)\n\t"
        "lqc2 $vf12, 0xd0(%0)\n\t"
        "vcallms 0x530\n\t"
        "addiu %0, %0, 0x40\n\t"
        "sqc2 $vf22, 0x20(%0)\n\t"
        "bne %0, %1, 1b\n\t"
        "sqc2 $vf21, 0x30(%0)\n\t"
        "2:\n\t"
        ".set reorder\n\t"
        : "=&r"(pVertex), "=&r"(pLastVertex)
        : "r"(iNumVerts), "r"(pSrc), "m"(Setup.vDirX), "m"(Setup.vDirY), "m"(Setup.vDirZ), "m"(Setup.vEnvColor), "m"(Setup.vColorDelta), "m"(Setup.vDirectionalColor)
        : "memory");
#else
    SDot3Vertex *vertex = reinterpret_cast<SDot3Vertex *>(pSrc);
    for (int i = 0; i < iNumVerts; i++, vertex++)
        SetDot3Environment(true, g_vEnvDir, g_vEnvCol1, g_vEnvCol2, vertex->normal, vertex->direction, vertex->color);
#endif
}

