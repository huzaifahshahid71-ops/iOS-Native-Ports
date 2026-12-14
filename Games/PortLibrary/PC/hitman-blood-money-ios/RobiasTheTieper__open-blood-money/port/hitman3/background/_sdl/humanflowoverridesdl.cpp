// The crowd's port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): the launcher's character detail distance keeps crowd
// members on their detailed meshes farther out, and in widescreen the crowd is
// chosen over the whole screen's width, not the 4:3 picture's.
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/humanflow.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/_ps2/globals.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/reftab.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/geomsbase/zlight.h"
#include "engine/zstdlib/zstring.h"
#include "engine/eventsbase/coli.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsextend/zactor.h"
#include "engine/drawing/renderdrawbase.h"
#include "openblood/refcast.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/system/minmaxoperator.h"
#include "engine/zstdlib/extpolymath.h"
#include "openblood/crt.h"
#include "common/zstl/zstlstring.h"
#include "engine/drawing/old/_sdl/blobshadowsdl.h"
#include "engine/drawing/old/_sdl/viewportsdl.h"

// ZHFlow::CalcProjectedFrustrum (src/hitman3/background/humanflow.cpp,
// 0x002c4ad4) with the far corners at the screen's side edges: the game takes
// them at the 4:3 projection's (Proj3D of +-0.5), so in widescreen people in
// the strips past the 4:3 edges could be left out, most with a level camera
// (the shoulder camera), and appeared as the camera turned towards them. Other
// cameras (the PIP camera) keep the game's corners.
static void CrowdFrustum(ZHFlow *pFlow, float *pVertices, ZCameraSpace *pCameraSpace)
{
    float fFar = pCameraSpace->m_fFar;
    fFar = ZMIN(fFar, 5000.0f);
    const float fEdge = pCameraSpace->IsMain() ? 0.5f * PortScreenEdgeScale() : 0.5f;
    float Vertices[15];
    uint32 a;
    vcopy(Vertices, pCameraSpace->m_CameraToRoot.p0);
    for (a = 0; a != 4; a++)
        Vertices[a * 3 + 5] = fFar;
    V2 v0;
    v0[0] = -fEdge;
    v0[1] = -0.5f;
    pCameraSpace->Proj3D(&Vertices[3], v0);
    v0[0] = fEdge;
    v0[1] = -0.5f;
    pCameraSpace->Proj3D(&Vertices[6], v0);
    v0[0] = fEdge;
    v0[1] = 0.5f;
    pCameraSpace->Proj3D(&Vertices[9], v0);
    v0[0] = -fEdge;
    v0[1] = 0.5f;
    pCameraSpace->Proj3D(&Vertices[12], v0);
    for (a = 0; a != 4; a++) {
        vmmul(&Vertices[a * 3 + 3], pCameraSpace->m_CameraToRoot.m0[0]);
        vadd(&Vertices[a * 3 + 3], pCameraSpace->m_CameraToRoot.p0);
    }
    pFlow->ProjectVertices(Vertices, 5);
    memcpy(pVertices, Vertices, sizeof(Vertices));
}

// Port copy of ZHFlow::DrawBufferViewUpdate (src/hitman3/background/humanflow.cpp, 0x002c5f10).
bool ZHFlow::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace)
{
    if (!m_pFlowData)
        return true;
    if (g_pSysInterface->m_lFrameCount != m_lDrawBufferViewUpdateFrame) {
        m_lDrawBufferViewUpdateFrame = g_pSysInterface->m_lFrameCount;
        m_BoneArrayManager.Flip();
    }
    uint32 lMaxNumAvailableInstances = m_BoneArrayManager.GetNumFreeInstances();
    if (lMaxNumAvailableInstances < 101)
        return false;
    lMaxNumAvailableInstances -= 100;
    if (lMaxNumAvailableInstances >= 301)
        lMaxNumAvailableInstances = 300;
    if (!pCameraSpace->IsMain()) {
        if (lMaxNumAvailableInstances >= 51)
            lMaxNumAvailableInstances = 50;
    }
    float Vertices[15];
    ZFlowData *pFlowData = m_pFlowData;
    ZFlowBitPlane *pColiPlane = pFlowData->ColiBitPlane();
    uint8 *pVisibleMap = static_cast<uint8 *>(__builtin_alloca(pColiPlane->DataByteSize() + sizeof(ZFlowPlaneBase)));
    memset(pVisibleMap, 0, pColiPlane->DataByteSize() + sizeof(ZFlowPlaneBase));
    ZFlowBitPlane *pVisibleBitmap = reinterpret_cast<ZFlowBitPlane *>(pVisibleMap);
    pVisibleBitmap->Initialize(pColiPlane->SizeX(), pColiPlane->SizeY());
    // Port: the frustum reaches the screen's side edges (CrowdFrustum).
    CrowdFrustum(this, Vertices, pCameraSpace);
    TraceVisibleMap(Vertices, pVisibleBitmap, pColiPlane);
    ExtendVisibleMap(pVisibleBitmap);
    ZFlow32Plane *pDistancePlane = pFlowData->DistancePlane();
    int32 lObserverX = static_cast<int32>((Vertices[0] + 0.5f) * static_cast<float>(pDistancePlane->SizeX()));
    int32 lObserverY = static_cast<int32>((Vertices[1] + 0.5f) * static_cast<float>(pDistancePlane->SizeY()));
    ZVisibleFlowInstances VisibleLinks(lObserverX, lObserverY);
    CollectAllVisibleLinks(&VisibleLinks, Vertices, pVisibleBitmap);
    ZBaseGeomType BaseGeomTypes[8];
    memset(BaseGeomTypes, 0, sizeof(BaseGeomTypes));
    uint32 a;
    for (a = 0; a != m_Objects.Count(); a++) {
        ZHFlowLnkObj *pHFlowLnkObj = m_Objects[a];
        BaseGeomTypes[a].m_LOD[0].m_lPrim = pHFlowLnkObj->BaseGeom()->GetPrimHandle();
        BaseGeomTypes[a].m_LOD[1].m_lPrim = pHFlowLnkObj->m_pSetup->m_lLODPrimMedium;
        BaseGeomTypes[a].m_LOD[2].m_lPrim = pHFlowLnkObj->m_pSetup->m_lLODPrimLow;
    }
    uint32 lCount = 0;
    float fLODScale = tanf(DegToRad(33.7f)) / pCameraSpace->CalcFieldOfViewX();
    // Port: the launcher's character detail distance keeps crowd members on their
    // detailed meshes farther out.
    fLODScale *= static_cast<float>(PortCharacterDetail());
    uint32 LODLevelsEnd[3] = { static_cast<uint32>(fLODScale * 5.0f), static_cast<uint32>(fLODScale * 10.0f), 0x100 };
    // Port: the first end is clamped too; the game clamps only the second. The
    // loops below test with != over m_FirstEntries[256], so a first end past 0x100
    // (the detail multiplier, or a narrow scope view) would read past it and never
    // stop.
    if (LODLevelsEnd[0] > 0x100)
        LODLevelsEnd[0] = 0x100;
    if (LODLevelsEnd[1] > 0x100)
        LODLevelsEnd[1] = 0x100;
    ZAttachPrimType AttachPrimTypes[96];
    memset(AttachPrimTypes, 0, sizeof(AttachPrimTypes));
    uint32 lCurrentLevel = 0;
    m_lNumPushFlowInstances = 0;
    uint32 lNumVisibleAttachedPrims = 0;
    for (a = 0; a != 3; a++) {
        for (; lCurrentLevel != LODLevelsEnd[a]; lCurrentLevel++) {
            ZEntry *pEntry = VisibleLinks.m_FirstEntries[lCurrentLevel];
            while (pEntry) {
                const ZFlowInstance *pFlowInstance = pEntry->m_pFirstFlowInstance;
                while (pFlowInstance) {
                    BaseGeomTypes[static_cast<uint8>(pFlowInstance->BaseGeomType())].m_LOD[a].m_lCount++;
                    if (m_lNumPushFlowInstances < 64)
                        m_pPushFlowInstances[m_lNumPushFlowInstances++] = pFlowInstance;
                    if (pFlowInstance->m_lAttachedLODPrimIndex != 0xff && lNumVisibleAttachedPrims < 100) {
                        ZAttachedLODPrims *pAttachedLODPrims = &m_AttachedLODPrims[pFlowInstance->m_lAttachedLODPrimIndex];
                        AttachPrimTypes[pAttachedLODPrims->m_lGlobalIndices[a]].m_lCount++;
                        lNumVisibleAttachedPrims++;
                    }
                    lCount++;
                    if (lCount == lMaxNumAvailableInstances)
                        goto Counted;
                    pFlowInstance = pFlowInstance->m_pNextSameLookup;
                }
                if (lCount == lMaxNumAvailableInstances)
                    goto Counted;
                pEntry = pEntry->m_pNext;
            }
        }
        if (lCount == lMaxNumAvailableInstances)
            break;
    }
Counted:
    uint32 lTotal = 0;
    for (a = 0; a != m_Objects.Count(); a++)
        for (uint32 b = 0; b != 3; b++)
            lTotal += BaseGeomTypes[a].m_LOD[b].m_lCount;
    uint32 lTotalAttached = 0;
    for (a = 0; a != m_AttachedPrims.Count(); a++)
        lTotalAttached += AttachPrimTypes[a].m_lCount;
    SBonesArray::SInstance *pInstances = m_BoneArrayManager.GetBoneInstances(lTotal + lTotalAttached);
    SBonesArray::SInstance *pInstancesAccessories = pInstances + lTotal;
    const float *pResetBones = ZBoneArrayManager::m_ResetBones;
    BlobShadowSetIgnoredBones(pResetBones);
    for (a = 0; a != lTotalAttached; a++)
        pInstancesAccessories[a].pBones = pResetBones;
    lTotal = 0;
    for (a = 0; a != m_Objects.Count(); a++) {
        for (uint32 b = 0; b != 3; b++) {
            BaseGeomTypes[a].m_LOD[b].m_pInstance = &pInstances[lTotal];
            lTotal += BaseGeomTypes[a].m_LOD[b].m_lCount;
        }
    }
    lCount = 0;
    lCurrentLevel = 0;
    lTotalAttached = 0;
    for (a = 0; a != m_AttachedPrims.Count(); a++) {
        AttachPrimTypes[a].m_lPrim = m_AttachedPrims[a].m_lPrim;
        AttachPrimTypes[a].m_lBoneIndex = m_AttachedPrims[a].m_lBoneIndex;
        AttachPrimTypes[a].m_pInstance = &pInstancesAccessories[lTotalAttached];
        lTotalAttached += AttachPrimTypes[a].m_lCount;
    }
    VisibleUpdateBegin();
    lNumVisibleAttachedPrims = 0;
    for (a = 0; a != 3; a++) {
        for (; lCurrentLevel != LODLevelsEnd[a]; lCurrentLevel++) {
            ZEntry *pEntry = VisibleLinks.m_FirstEntries[lCurrentLevel];
            while (pEntry) {
                const ZFlowInstance *pFlowInstance = pEntry->m_pFirstFlowInstance;
                while (pFlowInstance) {
                    SBonesArray::SInstance *pInstance = BaseGeomTypes[static_cast<uint8>(pFlowInstance->BaseGeomType())].m_LOD[a].m_pInstance++;
                    GetState(pFlowInstance)->VisibleUpdate(this, pFlowInstance, pInstance);
                    if (pFlowInstance->m_lAttachedLODPrimIndex != 0xff && lNumVisibleAttachedPrims < 100) {
                        ZHFlowLnkObj *pHFlowLnkObj = m_Objects[pFlowInstance->BaseGeomType()];
                        const float *pOrigGlobalBones = pHFlowLnkObj->GetGlobalPrimToDeformBones();
                        ZAttachedLODPrims *pAttachedLODPrims = &m_AttachedLODPrims[pFlowInstance->m_lAttachedLODPrimIndex];
                        SBonesArray::SInstance *pAttachInstance = AttachPrimTypes[pAttachedLODPrims->m_lGlobalIndices[a]].m_pInstance++;
                        pAttachInstance->pLightInfo = pInstance->pLightInfo;
                        lNumVisibleAttachedPrims++;
                        if (m_lNumberDelayedAttach < 100) {
                            m_DelayedAttach[m_lNumberDelayedAttach].m_lBoneIndex = AttachPrimTypes[pAttachedLODPrims->m_lGlobalIndices[a]].m_lBoneIndex;
                            m_DelayedAttach[m_lNumberDelayedAttach].m_pOrigGlobalBones = pOrigGlobalBones;
                            m_DelayedAttach[m_lNumberDelayedAttach].m_pInstance = pInstance;
                            m_DelayedAttach[m_lNumberDelayedAttach].m_pAttachInstance = pAttachInstance;
                            m_lNumberDelayedAttach++;
                        }
                    }
                    lCount++;
                    if (lCount == lMaxNumAvailableInstances)
                        goto Drawn;
                    pFlowInstance = pFlowInstance->m_pNextSameLookup;
                }
                if (lCount == lMaxNumAvailableInstances)
                    goto Drawn;
                pEntry = pEntry->m_pNext;
            }
        }
        if (lCount == lMaxNumAvailableInstances)
            break;
    }
Drawn:
    VisibleUpdateEnd();
    SBonesArray *pBonesArray = m_BoneArrayManager.GetBoneArray(m_Objects.Count() * 3);
    if (pBonesArray) {
        lTotal = 0;
        for (a = 0; a != m_Objects.Count(); a++) {
            ZLOD *pLOD = BaseGeomTypes[a].m_LOD;
            for (uint32 b = 0; b != 3; b++) {
                pBonesArray->lNumInstances = pLOD[b].m_lCount;
                if (pBonesArray->lNumInstances) {
                    pBonesArray->pInstances = &pInstances[lTotal];
                    pDrawBuffer->DrawBonesArray(pLOD[b].m_lPrim, pBonesArray++);
                    lTotal += pLOD[b].m_lCount;
                }
            }
        }
    }
    lTotalAttached = 0;
    pBonesArray = m_BoneArrayManager.GetBoneArray(96);
    if (pBonesArray) {
        for (a = 0; a != 96; a++) {
            pBonesArray->lNumInstances = AttachPrimTypes[a].m_lCount;
            if (pBonesArray->lNumInstances) {
                pBonesArray->pInstances = &pInstancesAccessories[lTotalAttached];
                pDrawBuffer->DrawBonesArray(AttachPrimTypes[a].m_lPrim, pBonesArray++);
                lTotalAttached += AttachPrimTypes[a].m_lCount;
            }
        }
    }
    return true;
}
