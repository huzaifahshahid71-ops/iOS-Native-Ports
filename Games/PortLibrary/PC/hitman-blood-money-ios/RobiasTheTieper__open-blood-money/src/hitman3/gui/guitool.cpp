#include "hitman3/gui/guitool.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/renderbase.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zmath.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsextend/zitem.h"
#include "openblood/crt.h"

// 0x003b8610: ZGUITool::FitInFrustum (516 bytes)
void ZGUITool::FitInFrustum(float *v3Pos, const float *v3ObjectSize, ZCAMERA *pCamera, const float *v2ViewPortSize, float fMultiply, bool bUseLargestSide) {
    float fTan = tanf(pCamera->GetFOV() * 0.5f * 0.01745329f);
    float fSideSize = v3ObjectSize[2];
    float fSideSize2 = v3ObjectSize[0];
    float fDistanceY;
    if (bUseLargestSide) {
        fDistanceY = fSideSize;
        fSideSize = fSideSize2 < fSideSize ? fSideSize2 : fSideSize;
        fSideSize2 = fSideSize2 > fDistanceY ? fSideSize2 : fDistanceY;
    }
    float fDistance = fSideSize + fSideSize2 / fTan;
    if (bUseLargestSide) {
        fDistanceY = fSideSize2 + v2ViewPortSize[0] / v2ViewPortSize[1] * v3ObjectSize[1] / (fTan * g_pSysInterface->WindowFirst->PixelAspectXY());
    } else {
        fDistanceY = fSideSize + v2ViewPortSize[0] / v2ViewPortSize[1] * v3ObjectSize[1] / (fTan * g_pSysInterface->WindowFirst->PixelAspectXY());
    }
    fDistance = fDistanceY > fDistance ? fDistanceY : fDistance;
    fDistance *= fMultiply;
    V3 v3CamPos;
    M33 m33;
    pCamera->GetPos(v3CamPos);
    pCamera->GetMat(m33);
    V3 v3CamNormal = { 0.0f, 0.0f, 1.0f };
    vmmul(v3CamNormal, m33);
    vscalar(v3Pos, v3CamNormal, fDistance);
    vadd(v3Pos, v3Pos, v3CamPos);
}

// 0x003b8814: ZGUITool::GetCenSize (540 bytes)
void ZGUITool::GetCenSize(ZGEOM *pGeom, float *v3Cen, float *v3Size) {
    ZBaseGeom *pBaseGeom;
    if (IsGeomType<ZItem>(pGeom)) {
        ZItem *pItem = static_cast<ZItem *>(pGeom);
        if (pItem->GetMain()) {
            pBaseGeom = pItem->GetMain()->m_pBaseGeom;
        } else {
            pBaseGeom = pGeom->m_pBaseGeom;
        }
    } else {
        pBaseGeom = pGeom->m_pBaseGeom;
    }
    V3 v3Max;
    V3 v3Min;
    const SPrims *pPrim = static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(pBaseGeom->GetPrimHandle()));
    if (!pPrim) {
        return;
    }
    if (pPrim->lType == PRIMTYPE_OBJECT_HEADER) {
        const SPrimObjectHeader *pPrimObject = static_cast<const SPrimObjectHeader *>(pPrim);
        v3copy(v3Min, pPrimObject->vMin);
        v3copy(v3Max, pPrimObject->vMax);
    } else if (pPrim->lType < PRIMTYPE_SPRITES_ARRAY || pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        const SPrimDrawSetup *pPrimDrawSetup = static_cast<const SPrimDrawSetup *>(ResolvePrim(pBaseGeom->GetPrimHandle()));
        const SPrimObjectHeader *pPrimObject = static_cast<const SPrimObjectHeader *>(g_pRenderDll->m_pPrimControl->GetPrimData(pPrimDrawSetup->lTempHeader));
        v3copy(v3Min, pPrimObject->vMax);
        v3copy(v3Max, pPrimObject->vMin);
    }
    vsub(v3Size, v3Max, v3Min);
    vscalar(v3Size, 0.5f);
    vadd(v3Cen, v3Min, v3Max);
    vscalar(v3Cen, 0.5f);
    pBaseGeom->GetRootPoint(v3Cen);
    pBaseGeom->GetRootVect(v3Size);
}

// 0x003b8a30: ZGUITool::CenterGeom (72 bytes)
void ZGUITool::CenterGeom(ZGEOM *pGeom) {
    V3 vCenter;
    V3 vSize;
    GetCenSize(pGeom, vCenter, vSize);
    vneg(vCenter);
    pGeom->SetPos(vCenter);
}

