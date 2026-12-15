#include "engine/drawing/renderdrawbase.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

// 0x00137920: ZRenderDrawBase::InitAllocation (8 bytes)
void ZRenderDrawBase::InitAllocation() {
}

// 0x00137928: ZRenderDrawBase::GetLargestFreeBlock (8 bytes)
int ZRenderDrawBase::GetLargestFreeBlock() {
    return 0;
}

// 0x00137930: ZRenderDrawBase::Alloc (12 bytes)
void *ZRenderDrawBase::Alloc(int32 lSize, const char *pFile, uint32 lLine) {
    ZDebugBreak();
}

// 0x0013793c: ZRenderDrawBase::Free (12 bytes)
void ZRenderDrawBase::Free(void *pMemory, int32 lSize) {
    ZDebugBreak();
}

// 0x00137948: ZRenderDrawBase::AllocSprites (12 bytes)
void *ZRenderDrawBase::AllocSprites(int32 lSize) {
    ZDebugBreak();
}

// 0x00137954: ZRenderDrawBase::FreeSprites (12 bytes)
void ZRenderDrawBase::FreeSprites(void *pMemory, int32 lSize) {
    ZDebugBreak();
}

// 0x00137960: ZRenderDrawBase::CreateView (412 bytes)
IView *ZRenderDrawBase::CreateView(ZRender *pRender, uint32 lViewId, ZDrawSurface::TARGET lTarget) {
    Invalidate();
    uint32 lViewNumber = 0;
    while (lViewNumber != 32) {
        if (!m_ViewNumberToPointer[lViewNumber]) {
            break;
        }
        lViewNumber++;
    }
    ZRenderViewBase *pView = NewView(pRender, lViewNumber, lViewId);
    pView->CreateSurface(lTarget);
    if (m_bInitialized) {
        pView->Init();
    }
    m_ViewNumberToPointer[pView->m_lViewNumber] = pView;
    AddSortedEntry(m_Views, pView, static_cast<uint8>(1 - lTarget));
    return pView;
}

// 0x00137afc: ZRenderDrawBase::FindView (64 bytes)
IView *ZRenderDrawBase::FindView(uint32 lViewId) {
    for (uint32 i = 0; i != m_Views.Count(); i++) {
        ZRenderViewBase *pView = m_Views[i];
        if (lViewId == 0 || lViewId == pView->m_lViewId) {
            return pView;
        }
    }
    return 0;
}

// 0x00137b3c: ZRenderDrawBase::GetViewByIndex (44 bytes)
IView *ZRenderDrawBase::GetViewByIndex(int32 iViewIndex) {
    return GetEntry(&m_Views, iViewIndex);
}

// 0x00137b68: ZRenderDrawBase::ZRenderDrawBase (60 bytes)
ZRenderDrawBase::ZRenderDrawBase() {
    m_Views.m_lNrEntries = 0;
    m_bValid = false;
    m_bInitialized = false;
    memset(m_ViewNumberToPointer, 0, sizeof(m_ViewNumberToPointer));
}

// 0x00137ba4: ZRenderDrawBase::Init (112 bytes)
void ZRenderDrawBase::Init() {
    for (uint32 i = 0; i != m_Views.m_lNrEntries; i++) {
        m_Views.m_Array[i]->Init();
    }
    m_bInitialized = true;
}

// 0x00137c14: ZRenderDrawBase::End (176 bytes)
void ZRenderDrawBase::End() {
    if (m_bInitialized) {
        Flush();
        for (uint32 i = 0; i != m_Views.Count(); i++) {
            ZRenderViewBase *pRenderView = m_Views[i];
            pRenderView->End();
            delete pRenderView;
        }
        m_Views.Clear();
        memset(m_ViewNumberToPointer, 0, sizeof(m_ViewNumberToPointer));
        m_bInitialized = false;
    }
}

// 0x00137cc4: ZRenderDrawBase::RemoveView (284 bytes)
bool ZRenderDrawBase::RemoveView(IView *pView) {
    Flush();
    uint32 a = 0;
    while (a != m_Views.Count()) {
        ZRenderViewBase *pRenderView = m_Views[a];
        uint32 lEntryNr = a++;
        if (pRenderView == pView) {
            m_Views.Remove(lEntryNr);
            pRenderView->RemoveCameras();
            pRenderView->End();
            m_ViewNumberToPointer[pRenderView->GetViewNumber()] = 0;
            delete pView;
            Invalidate();
            return true;
        }
    }
    return false;
}

// 0x00137de0: ZRenderDrawBase::ShouldFlush (12 bytes)
bool ZRenderDrawBase::ShouldFlush() const {
    return !m_bValid;
}

// 0x00137dec: ZRenderDrawBase::RemoveViewsUsingRender (136 bytes)
void ZRenderDrawBase::RemoveViewsUsingRender(ZRender *pRender) {
    bool bFound;
    do {
        bFound = false;
        for (uint32 a = 0; a != m_Views.Count(); a++) {
            ZRenderViewBase *pView = m_Views[a];
            if (pRender == pView->m_pRender) {
                bFound = true;
                RemoveView(pView);
                break;
            }
        }
    } while (bFound);
}

// 0x00137e74: ZRenderDrawBase::Flush (12 bytes)
void ZRenderDrawBase::Flush() {
    m_bValid = true;
}

// 0x00137e80: ZRenderDrawBase::BeginFrame (8 bytes)
void ZRenderDrawBase::BeginFrame() {
}

// 0x00137e88: ZRenderDrawBase::EndFrame (8 bytes)
void ZRenderDrawBase::EndFrame() {
}

// 0x00137e90: ZRenderDrawBase::Update (8 bytes)
void ZRenderDrawBase::Update(ZRender *pUpdateRender) {}

// 0x00137e98: ZRenderDrawBase::UpdateBaseGeom (8 bytes)
void ZRenderDrawBase::UpdateBaseGeom(ZBaseGeom *pBaseGeom) {}

// 0x00137ea0: ZRenderDrawBase::ChangePrim (8 bytes)
void ZRenderDrawBase::ChangePrim(ZBaseGeom *pBaseGeom, uint32 lOldPrim) {}

// 0x00137ea8: ZRenderDrawBase::ValidateCaster (8 bytes)
bool ZRenderDrawBase::ValidateCaster(const ZBaseGeom *pCaster) const {
    return true;
}

// 0x00137eb0: ZRenderDrawBase::GetBaseGeomBones (8 bytes)
const ZBone *ZRenderDrawBase::GetBaseGeomBones(const ZBaseGeom *pBaseGeom) const {
    return 0;
}

// 0x00137eb8: ZRenderDrawBase::ValidateReceiver (8 bytes)
bool ZRenderDrawBase::ValidateReceiver(const ZBaseGeom *pReceiver) const {
    return true;
}

// 0x00137ec0: ZRenderDrawBase::EnableOwnerDraw (8 bytes)
void ZRenderDrawBase::EnableOwnerDraw(const ZBaseGeom *pBaseGeom) {
}

// 0x00137ec8: ZRenderDrawBase::DisableOwnerDraw (8 bytes)
void ZRenderDrawBase::DisableOwnerDraw(const ZBaseGeom *pBaseGeom) {
}

// 0x00137ed0: ZRenderDrawBase::GetDrawInfo (120 bytes)
void ZRenderDrawBase::GetDrawInfo(ZOldDrawInfo *pDrawInfo) {
    for (uint32 i = 0; i < m_Views.m_lNrEntries; i++) {
        m_Views.m_Array[i]->GetDrawInfo(pDrawInfo);
    }
}

// 0x00137f48: ZRenderDrawBase::CreateDefaultBones (8 bytes)
void ZRenderDrawBase::CreateDefaultBones(ZBone *pBones, ZLNKOBJ *pLnkObj) {}

// 0x00137f50: ZRenderDrawBase::UpdateRenderSize (140 bytes)
void ZRenderDrawBase::UpdateRenderSize(ZRender *pRender, uint32 sx, uint32 sy) {
    uint32 lViewport[4] = { 0, 0, sx, sy };
    for (uint32 a = 0; a < m_Views.Count(); a++) {
        ZRenderViewBase *pView = m_Views[a];
        if (pRender == pView->m_pRender) {
            pView->SetViewport(lViewport);
        }
    }
}

// 0x00137fdc: ZRenderDrawBase::FreeDeviceBuffers (8 bytes)
void ZRenderDrawBase::FreeDeviceBuffers() {
}

// 0x00137fe4: ZRenderDrawBase::AllocateDeviceBuffers (8 bytes)
void ZRenderDrawBase::AllocateDeviceBuffers() {
}

// 0x00137fec: ZRenderDrawBase::FindPostFilterForCamera (124 bytes)
ZPostFilter *ZRenderDrawBase::FindPostFilterForCamera(ZBaseGeom *pBaseCamera) const {
    for (uint32 a = 0; a != m_Views.Count(); a++) {
        ZRenderViewBase *pView = m_Views[a];
        ZPostFilter *pPostFilter = pView->FindPostFilterForCamera(pBaseCamera);
        if (pPostFilter) {
            return pPostFilter;
        }
    }
    return 0;
}

// 0x00138068: ZRenderDrawBase::GetViewList (12 bytes)
ZStackArrayInsert<32, ZRenderViewBase *, uint8> &ZRenderDrawBase::GetViewList() {
    return m_Views;
}

// 0x00138074: ZDecalMarkControllerBase::ZDecalMarkControllerBase (100 bytes)
ZDecalMarkControllerBase::ZDecalMarkControllerBase() {
    m_BoneDecals.InitializeFreeList();
    m_pBonesFirst = 0;
    m_pBonesLast = 0;
    memset(m_BoneDecalsLookup, 0, sizeof(m_BoneDecalsLookup));
}

#if !defined(OPENBLOOD_TARGET_PS2)
void ZDecalMarkControllerBase::ClearBoneDecals() {
    m_BoneDecals.Reset();
    m_pBonesFirst = m_pBonesLast = 0;
    memset(m_BoneDecalsLookup, 0, sizeof(m_BoneDecalsLookup));
}
#endif

// 0x001380d8: ZDecalMarkControllerBase::AddBoneDecal (776 bytes)
void ZDecalMarkControllerBase::AddBoneDecal(ZLNKOBJ *pLnkObj, const float *vPosition, const float *vDirection, float fRadius, uint32 lBoneId, uint32 lSourcePrim) {
    if (!pLnkObj->GetBoneModifier()) {
        return;
    }
    uint8 lLookup = pLnkObj->GetBoneModifier()->DecalLookup();
    V3 vLocalPos;
    V3 vLocalDir;
    ZMatrix ObjectToWorld;
    pLnkObj->GetRootTM(ObjectToWorld.m0[0], ObjectToWorld.p0);
    const ZBone *pGlobalBones = pLnkObj->m_pBoneModify->GetBones(pLnkObj);
    const uint8 *pIndexLookup = g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(pLnkObj->PrimHandle());
#if !defined(OPENBLOOD_TARGET_PS2)
    if (!pGlobalBones || !pIndexLookup || !pLnkObj->GetGlobalPrimBones() || lBoneId >= 256 || pIndexLookup[lBoneId] >= pLnkObj->NumActiveBones())
        return;
#endif
    uint32 lBoneIndex = pIndexLookup[lBoneId];
    vsub(vLocalPos, vPosition, ObjectToWorld.p0);
    vmtmul(vLocalPos, ObjectToWorld.m0[0]);
    const ZBone *pBone = pGlobalBones + lBoneIndex;
    vsub(vLocalPos, pBone->_Pos);
    vmtmul(vLocalPos, pBone->_Mat);
    vmtmul(vLocalDir, vDirection, ObjectToWorld.m0[0]);
    vmtmul(vLocalDir, pBone->_Mat);
    const ZBone *pPrimBone = pLnkObj->GetGlobalPrimBones() + pIndexLookup[lBoneId];
    vmmul(vLocalPos, pPrimBone->_Mat);
    vadd(vLocalPos, pPrimBone->_Pos);
    vmmul(vLocalDir, pPrimBone->_Mat);
    ZBonesDecal *pBonesDecal;
    if (m_BoneDecals.Count() == 32) {
        pBonesDecal = GetAvailBoneDecal();
    } else {
        pBonesDecal = m_BoneDecals.Add();
    }
    v3copy(pBonesDecal->m_vPosition, vLocalPos);
    vnorm(pBonesDecal->m_vDirection, vLocalDir);
    pBonesDecal->m_pLnkObj = pLnkObj;
#if !defined(OPENBLOOD_TARGET_PS2)
    pBonesDecal->ownerRef = pLnkObj->GetRef();
    pBonesDecal->lookup = lLookup;
#endif
    pBonesDecal->m_fRadius = fRadius;
    pBonesDecal->m_lBoneId = lBoneId;
    pBonesDecal->m_lSourcePrim = lSourcePrim;
    pBonesDecal->m_fRandomAngle = g_pSysInterface->FRand(0, 0) * 6.2831845f;
    pBonesDecal->m_pNextSameLookup = m_BoneDecalsLookup[lLookup];
    pBonesDecal->m_pNext = m_pBonesFirst;
    if (m_pBonesFirst) {
        m_pBonesFirst->m_pPrev = pBonesDecal;
    }
    m_pBonesFirst = pBonesDecal;
    pBonesDecal->m_pPrev = 0;
    if (!m_pBonesLast) {
        m_pBonesLast = pBonesDecal;
    }
    m_BoneDecalsLookup[lLookup] = pBonesDecal;
    pLnkObj->m_pBaseGeom->SetControl(BoneDecalControl, 0);
}

// 0x001383e0: ZDecalMarkControllerBase::GetAvailBoneDecal (284 bytes)
ZDecalMarkControllerBase::ZBonesDecal *ZDecalMarkControllerBase::GetAvailBoneDecal() {
    ZBonesDecal *pPrevious = 0;
    ZBonesDecal *pDecal = m_pBonesLast;
#if defined(OPENBLOOD_TARGET_PS2)
    uint8 lLookup = pDecal->m_pLnkObj->m_pBoneModify->DecalLookup();
#else
    uint8 lLookup = pDecal->lookup;
#endif
    ZBonesDecal *pLookup = m_BoneDecalsLookup[lLookup];
    while (pLookup) {
        if (pLookup == pDecal) {
            if (!pPrevious)
                m_BoneDecalsLookup[lLookup] = m_BoneDecalsLookup[lLookup]->m_pNextSameLookup;
            else
                pPrevious->m_pNextSameLookup = pDecal->m_pNextSameLookup;
            break;
        }
        pPrevious = pLookup;
        pLookup = pLookup->m_pNextSameLookup;
    }
    bool bFound = false;
    pLookup = m_BoneDecalsLookup[lLookup];
    while (pLookup) {
        if (pLookup->m_pLnkObj == pDecal->m_pLnkObj) {
            bFound = true;
            break;
        }
        pLookup = pLookup->m_pNextSameLookup;
    }
#if !defined(OPENBLOOD_TARGET_PS2)
    bFound = bFound || ZGEOM::RefToPtr(pDecal->ownerRef) != pDecal->m_pLnkObj;
#endif
    if (!bFound)
        pDecal->m_pLnkObj->m_pBaseGeom->SetControl(0, BoneDecalControl);
    if (pDecal == m_pBonesLast)
        m_pBonesLast = pDecal->m_pPrev;
    if (pDecal == m_pBonesFirst)
        m_pBonesFirst = pDecal->m_pNext;
    if (pDecal->m_pPrev)
        pDecal->m_pPrev->m_pNext = pDecal->m_pNext;
    if (pDecal->m_pNext)
        pDecal->m_pNext->m_pPrev = pDecal->m_pPrev;
    memset(pDecal, 0xd5, sizeof(ZBonesDecal));
    return pDecal;
}

// 0x0043b744: znew_placement<ZDecalMarkControllerBase::ZBonesDecal> (8 bytes)
template ZDecalMarkControllerBase::ZBonesDecal *znew_placement<ZDecalMarkControllerBase::ZBonesDecal>(void *pMemory);

