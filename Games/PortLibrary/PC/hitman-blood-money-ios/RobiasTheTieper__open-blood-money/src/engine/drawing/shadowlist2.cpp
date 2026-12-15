#include "engine/drawing/shadowlist2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/enginedata/listuser.h"
#include "engine/geomsbase/zlight.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/dot.h"
#include "openblood/crt.h"

extern "C" void Shadow_Calc(float *pVerts, const float *pMtx, const float *pPos);
bool TriangleAABBOverlap(V3p pSize, V3p v0, V3p v1, V3p v2);

static inline bool IsShadowReceiver(const ZBaseGeom *pReceiver) {
    if (pReceiver->m_lDrawId && !(pReceiver->Control() & BASEGEOM_NoDraw))
        return true;
    return false;
}

// 0x00139058: ZShadowListBuild::ProcessLight (2564 bytes)
void ZShadowListBuild::ProcessLight(CListUser *pListUser, ZBaseGeom *pLightBaseGeom) {
    if (!pLightBaseGeom->DrawId())
        return;
    int lShadowDetail = g_pSysInterface->m_lShadowDetail;
    if (static_cast<ZLIGHT *>(pLightBaseGeom->GetGeom())->LightCon() & (LIGHT_DISABLED | LIGHT_SCATTER))
        return;
    if (!(pLightBaseGeom->Control() & BASEGEOM_CastShadow))
        return;
    if (!pLightBaseGeom->m_uListID)
        return;
    uint32 lNumObjects;
    const ZBaseGeom **apObjects = reinterpret_cast<const ZBaseGeom **>(pListUser->UnfoldList(&lNumObjects, pLightBaseGeom->m_uListID));
    m_lNumReceivers = 0;
    m_lNumCasters = 0;
    const SPrimLightSpotSquare *pPrim = static_cast<const SPrimLightSpotSquare *>(ResolvePrim(pLightBaseGeom->GetPrimHandle()));
    M33 matLight;
    V3 vLightPos;
    V3 b;
    V3 c;
    V3 d;
    V3 e;
    bool isSpot = false;
    if (pPrim->lLightType == LIGHTTYPE_OMNI || pPrim->lLightType == LIGHTTYPE_SPOTSQUARE) {
        isSpot = true;
        pLightBaseGeom->GetRootTM(matLight, vLightPos);
        float x;
        float y;
        float fScale;
        if (pPrim->lLightType == LIGHTTYPE_SPOTSQUARE) {
            float fAspect = ZSqrt(pPrim->fAspect);
            float tanangle = tanf(pPrim->fFallOff);
            x = tanangle * fAspect;
            y = tanangle / fAspect;
            fScale = pPrim->fFarRange;
        } else {
            x = y = tanf(pPrim->fFallOff);
            fScale = pPrim->fFarRange;
        }
        zmath::vset(b, -x * fScale, -y * fScale, fScale);
        zmath::vset(c, -x * fScale, y * fScale, fScale);
        zmath::vset(d, x * fScale, y * fScale, fScale);
        zmath::vset(e, x * fScale, -y * fScale, fScale);
    }
    for (uint32 iObject = 0; iObject < lNumObjects; iObject++) {
        const ZBaseGeom *pObject = apObjects[iObject];
        bool bCasterOk = true;
        if (pObject->Control() & BASEGEOM_CastShadow) {
            bool bLnkObj = IsGeomType<ZIKLNKOBJ>(pObject);
            if (bLnkObj) {
                if (lShadowDetail == 1 && IsGeomType<ZCTRLIKLNKOBJ>(pObject)) {
                    if (static_cast<ZCTRLIKLNKOBJ *>(pObject->GetGeom())->GetController() != ZCTRLIKLNKOBJ::CONTROLLER_HUMAN)
                        bCasterOk = false;
                }
            } else {
                bCasterOk = false;
            }
        } else {
            bCasterOk = false;
        }
        if (bCasterOk) {
            if (isSpot) {
                M33 matObj;
                V3 vObjCen;
                V3 vSize;
                static const float fScaleBB = 0.5f;
                M33 matFinal;
                V3 a;
                V3 ab;
                V3 ac;
                V3 ad;
                V3 ae;
                V3 n[5];
                v3copy(vObjCen, pObject->Cen());
                mreset(matObj);
                pObject->GetRootMatPos(matObj, vObjCen);
                v3copy(vSize, pObject->Size());
                vSize[0] *= fScaleBB;
                vSize[2] *= fScaleBB;
                ZMatrixTransform<6>(matFinal, a, matLight, vLightPos, matObj, vObjCen);
                vmmul(ab, b, matFinal);
                vmmul(ac, c, matFinal);
                vmmul(ad, d, matFinal);
                vmmul(ae, e, matFinal);
                vcross(n[0], ab, ac);
                vcross(n[1], ad, ae);
                vcross(n[2], ac, ad);
                vcross(n[3], ae, ab);
                vnorm(n[0]);
                vnorm(n[1]);
                vnorm(n[2]);
                vnorm(n[3]);
                vneg(n[4], matLight);
                vmtmul(n[4], matObj);
                bool bReject = false;
                for (int iPlane = 0; iPlane < 5; iPlane++) {
                    if (ZDot(n[iPlane], a) + ZAbs(vSize[0] * n[iPlane][0]) + ZAbs(vSize[1] * n[iPlane][1]) + ZAbs(vSize[2] * n[iPlane][2]) < 0.0f) {
                        bReject = true;
                        break;
                    }
                }
                if (bReject)
                    continue;
            }
            m_paCasters[m_lNumCasters++] = pObject;
            m_lNumCasters = m_lNumCasters < 0x80 ? m_lNumCasters : 0x7f;
        }
        const uint32 lReceiverMask = BASEGEOM_ReceiveShadow | BASEGEOM_InDrawList;
        if ((pObject->Control() & lReceiverMask) == lReceiverMask && IsShadowReceiver(pObject)) {
            m_paReceivers[m_lNumReceivers++] = pObject;
            m_lNumReceivers = m_lNumReceivers < 0x80 ? m_lNumReceivers : 0x7f;
        }
    }
    if (NewSetBegin(pLightBaseGeom)) {
        V3 vLightRootPos;
        vreset(vLightRootPos);
        pLightBaseGeom->GetRootPoint(vLightRootPos);
        int lNumCasters = m_lNumCasters;
        for (int iCaster = 0; iCaster < lNumCasters; iCaster++) {
            const ZBaseGeom *pCaster = m_paCasters[iCaster];
            if (!ValidateCaster(pCaster))
                continue;
            V3 vCasterRootPosLow;
            V3 vCasterRootPosMid;
            V3 vCasterRootPosTop;
            v3copy(vCasterRootPosLow, pCaster->Cen());
            vCasterRootPosLow[1] -= pCaster->Size()[1];
            pCaster->GetRootPoint(vCasterRootPosLow);
            v3copy(vCasterRootPosTop, pCaster->Cen());
            vCasterRootPosTop[1] += pCaster->Size()[1];
            pCaster->GetRootPoint(vCasterRootPosTop);
            v3copy(vCasterRootPosMid, pCaster->Cen());
            pCaster->GetRootPoint(vCasterRootPosMid);
            if (!NewCasterBegin(pCaster))
                continue;
            int lNumReceivers = m_lNumReceivers;
            for (int iReceiver = 0; iReceiver < lNumReceivers; iReceiver++) {
                const ZBaseGeom *pReceiver = m_paReceivers[iReceiver];
                V3 vtx[4];
                V3 vDir;
                ZMatrix mtx;
                ZMatrix *pMtx;
                V3 vSize;
                v3copy(vtx[0], vCasterRootPosLow);
                v3copy(vtx[1], vCasterRootPosTop);
                vsub(vDir, vCasterRootPosLow, vLightRootPos);
                vnorm(vDir);
                vscalar(vDir, 1000.0f);
                vadd(vtx[3], vtx[0], vDir);
                vsub(vDir, vCasterRootPosTop, vLightRootPos);
                vnorm(vDir);
                vscalar(vDir, 1000.0f);
                vadd(vtx[2], vtx[1], vDir);
                ZOldDrawEntryBase *pDrawEntry = static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase())->GetDrawEntry(pReceiver->m_lDrawId);
                if (pDrawEntry) {
                    pMtx = &static_cast<ZGeomDrawEntry *>(pDrawEntry)->m_RootMatrix;
                } else {
                    pReceiver->GetRootTM(mtx.m0[0], mtx.p0);
                    pMtx = &mtx;
                }
                Shadow_Calc(vtx[0], pMtx->m0[0], pReceiver->Cen());
                vscalar(vSize, pReceiver->Size(), 1.2f);
                if (TriangleAABBOverlap(vSize, vtx[0], vtx[1], vtx[2]) || TriangleAABBOverlap(vSize, vtx[0], vtx[2], vtx[3]))
                    RegisterReceiver(pReceiver);
            }
        }
        NewSetEnd();
    }
}
