#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_ZOLDDRAWINFO_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_ZOLDDRAWINFO_H

#include "openblood/engine_types.h"
#include "engine/system/debugbreak.h"
#include "openblood/crt.h"

// Per-frame render statistics, laid out from the HITMAN3.ELF STABS record.
struct ZOldDrawInfo {
    ZOldDrawInfo() {
        memset(m_UsedBoneTextures, 0, sizeof(m_UsedBoneTextures));
        m_vCameraPosition[0] = 0.0f;
        m_vCameraPosition[1] = 0.0f;
        m_vCameraPosition[2] = 0.0f;
        m_lNrBoneChunks = 0;
        m_lNrBonePrims = 0;
        m_lNrBoneVertices = 0;
        m_lNrWeatherBoxes = 0;
        m_lNrSubList = 0;
        m_lNrSprites = 0;
        m_lNrTrianglesBones = 0;
        m_lNrPrimitives = 0;
        m_lNrTriangles = 0;
        m_lNrDot3Triangles = 0;
        m_lStaticTexturedShadowTriangles = 0;
        m_lStaticUntexturedShadowTriangles = 0;
        m_lNrShadowCasters = 0;
        m_lNrShadowRecievers = 0;
        m_lNrShadowCastersDrawn = 0;
        m_lNrShadowRecieversDrawn = 0;
        m_lNrSplashTri = 0;
        m_lNrVisiSplashTri = 0;
        m_lNrDrawCalls = 0;
    }

    uint32 m_lNrTriangles; // 0x000
    uint32 m_lNrDot3Triangles; // 0x004
    uint32 m_lStaticTexturedShadowTriangles; // 0x008
    uint32 m_lStaticUntexturedShadowTriangles; // 0x00c
    uint32 m_lNrTrianglesBones; // 0x010
    uint32 m_lNrPrimitives; // 0x014
    uint32 m_lNrSprites; // 0x018
    uint32 m_lNrSubList; // 0x01c
    uint32 m_lNrShadowCasters; // 0x020
    uint32 m_lNrShadowRecievers; // 0x024
    uint32 m_lNrShadowCastersDrawn; // 0x028
    uint32 m_lNrShadowRecieversDrawn; // 0x02c
    uint32 m_lNrWeatherBoxes; // 0x030
    uint32 m_lNrSplashTri; // 0x034
    uint32 m_lNrVisiSplashTri; // 0x038
    uint32 m_lNrDrawCalls; // 0x03c
    uint32 m_lNrBoneChunks; // 0x040
    uint32 m_lNrBonePrims; // 0x044
    uint32 m_lNrBoneVertices; // 0x048
    uint8 m_UsedBoneTextures[2048]; // 0x04c
    V3 m_vCameraPosition; // 0x84c

    void AddUsedBoneTexture(uint32 lTextureId) {
        if (lTextureId > 2048) {
            ZDebugBreak();
        }
        m_UsedBoneTextures[lTextureId] = 1;
    }
};

typedef char check_zolddrawinfo_size[(sizeof(void *) != 4 || (sizeof(ZOldDrawInfo) == 0x858)) ? 1 : -1];

#endif
