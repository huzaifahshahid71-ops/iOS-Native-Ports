#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsbase/ztrianglelist.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/debugbreak.h"

// 0x0027832c: ZPrimInstDrawEntry::TextureDrawEntry (132 bytes)
ZTextureDrawEntry *ZPrimInstDrawEntry::TextureDrawEntry() const {
    ZPrimDrawEntry *pPrimDrawEntry = m_pPrimDrawEntry;
    ZTextureDrawEntry *pTextureDrawEntry = pPrimDrawEntry->m_pTextureDrawEntry;
    if (!pTextureDrawEntry) {
        return 0;
    }
    uint16 lTextureFrameNr = pTextureDrawEntry->m_lTextureFrameNr;
    if (!lTextureFrameNr) {
        return pTextureDrawEntry;
    }
    ZTextureBase *pFrameTexture = pPrimDrawEntry->GetTextureFrame(lTextureFrameNr);
    if (!pFrameTexture) {
        return 0;
    }
    ZOldDrawBase *pDrawBase = static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase());
    return static_cast<ZTextureDrawEntry *>(pDrawBase->GetDrawIdToPointer()[pFrameTexture->m_lDrawEntryId & DRAW_ID_INDEX_MASK]);
}

// 0x002783b0: ZPrimInstDrawEntry::GetDrawInfo (44 bytes)
void ZPrimInstDrawEntry::GetDrawInfo(ZOldDrawInfo *pDrawInfo) const {
    if (m_pPrimDrawEntry) {
        m_pPrimDrawEntry->GetDrawInfo(pDrawInfo);
    }
}

// 0x002783dc: ZPrimDrawEntry::GetTextureNrFrames (48 bytes)
uint32 ZPrimDrawEntry::GetTextureNrFrames() const {
    if (m_pTextureDrawEntry) {
        return m_pTextureDrawEntry->GetTextureNrFrames();
    }
    return 0;
}

// 0x0027840c: ZPrimDrawEntry::GetTextureFrame (48 bytes)
ZTextureBase *ZPrimDrawEntry::GetTextureFrame(uint32 lTextureFrameNr) const {
    if (m_pTextureDrawEntry) {
        return m_pTextureDrawEntry->GetTextureFrame(lTextureFrameNr);
    }
    return 0;
}

enum {
    HQ_LIGHT_DATA_BYTES = 0x2e0,
    DEFORM_BONE_RESERVED_ENTRIES = 2,
    BONE_DATA_FIXED_BYTES = sizeof(SGeomBoneBuffer) + DEFORM_BONE_RESERVED_ENTRIES * sizeof(ZBone),
    BONE_DATA_ALIGNMENT = 0x40,
    HQ_LIGHT_ALIGNMENT = 0x10
};

// 0x0027843c: ZGeomDrawEntry::HQLightsMaxByteSize (20 bytes)
uint32 ZGeomDrawEntry::HQLightsMaxByteSize() {
    return (m_lGeomControl & GEOMCONTROL_HQLIGHTS) ? HQ_LIGHT_DATA_BYTES : 0;
}

// 0x00278450: ZGeomDrawEntry::BonesSize (88 bytes)
uint32 ZGeomDrawEntry::BonesSize(int modelSize) {
    uint32 lNrBones = m_lNumAllocatedBones;
    if (m_lGeomControl & GEOMCONTROL_DEFORMBONES) {
        lNrBones = lNrBones * 2;
    }
    uint32 lBonesByteSize = lNrBones * sizeof(ZBone);
    uint32 lSize = lBonesByteSize + modelSize;
    return lSize + (lBonesByteSize + HQLightsMaxByteSize()) + BONE_DATA_FIXED_BYTES;
}

// 0x002784a8: ZGeomDrawEntry::DeformBones (68 bytes)
ZMatrix *ZGeomDrawEntry::DeformBones() {
    uint32 lNrBones = m_lNumAllocatedBones;
    if (m_lGeomControl & GEOMCONTROL_DEFORMBONES) {
        lNrBones = lNrBones * 2;
    }
    return reinterpret_cast<ZMatrix *>(Bones() + lNrBones + DEFORM_BONE_RESERVED_ENTRIES);
}

// 0x002784ec: ZGeomDrawEntry::DeformBones2 (96 bytes)
ZMatrix *ZGeomDrawEntry::DeformBones2() {
    if (!(m_lGeomControl & GEOMCONTROL_DEFORMBONES)) {
        return 0;
    }
    uint32 lNrDeformBones = m_lNumAllocatedBones * 2;
    ZBone *pBones = Bones() + lNrDeformBones;
    pBones += m_lNumAllocatedBones;
    return reinterpret_cast<ZMatrix *>(pBones + DEFORM_BONE_RESERVED_ENTRIES);
}

static inline ZBone *AlignBoneData(void *pBoneData) {
    uintptr lAddress = reinterpret_cast<uintptr>(pBoneData) + sizeof(SGeomBoneBuffer);
    uint32 lMisalignment = lAddress & (BONE_DATA_ALIGNMENT - 1);
    if (lMisalignment) {
        lAddress = lAddress - lMisalignment + BONE_DATA_ALIGNMENT;
    }
    return reinterpret_cast<ZBone *>(lAddress);
}

// 0x0027854c: ZGeomDrawEntry::Bones (44 bytes)
ZBone *ZGeomDrawEntry::Bones() {
    if (!m_lNumAllocatedBones) {
        return 0;
    }
    return AlignBoneData(m_pBoneData);
}

// 0x00278578: ZGeomDrawEntry::Bones2 (72 bytes)
ZBone *ZGeomDrawEntry::Bones2() {
    if (!m_lNumAllocatedBones || !(m_lGeomControl & GEOMCONTROL_DEFORMBONES)) {
        return 0;
    }
    return AlignBoneData(m_pBoneData) + m_lNumAllocatedBones;
}

// 0x002785c0: ZGeomDrawEntry::HQLights (88 bytes)
uint32 *ZGeomDrawEntry::HQLights() {
    if (!(m_lGeomControl & GEOMCONTROL_HQLIGHTS)) {
        return 0;
    }
    uint32 lNrBones = m_lNumAllocatedBones;
    if (m_lGeomControl & GEOMCONTROL_DEFORMBONES) {
        lNrBones = lNrBones * 2;
    }
    ZMatrix *pDeformBones = DeformBones();
    return reinterpret_cast<uint32 *>((reinterpret_cast<uintptr>(pDeformBones + lNrBones) + (HQ_LIGHT_ALIGNMENT - 1)) & ~(HQ_LIGHT_ALIGNMENT - 1));
}

// 0x00278618: ZGeomDrawEntry::GetModelBuffer (52 bytes)
char *ZGeomDrawEntry::GetModelBuffer() {
    return static_cast<char *>(m_pBoneData) + BonesSize(0);
}

// 0x0027864c: ZGeomDrawEntry::UpdateActiveNumBones (460 bytes)
void ZGeomDrawEntry::UpdateActiveNumBones() {
    const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(ResolvePrim(m_pBaseGeom->GetPrimHandle()));
    const SPrimHeaderStripBones *pHeader = reinterpret_cast<const SPrimHeaderStripBones *>(ResolvePrim(pPrim->lTempHeader));
    uint32 lDrawEntryId = m_pBaseGeom->m_lDrawEntryId;
    ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(m_pBaseGeom->m_pExtraGeom);
    uint8 lLODMask = 0;
    for (uint32 a = 0; a != static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase())->m_Views.m_lNrEntries; ++a) {
        ZOldViewBase *pView = static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase())->GetOldView(a);
        if (pView->IsViewEntryValid(lDrawEntryId)) {
            lLODMask |= static_cast<ZGeomViewEntry *>(pView->GetViewEntry(lDrawEntryId))->m_lLODLevelNew;
        }
    }
    if (lLODMask) {
        const uint16 *pNumBonesLOD = pHeader->NumBonesUsedLOD;
        int32 lNumBonesLODNew = 0;
        while (lLODMask) {
            if (lLODMask & 0x80) {
                if (lNumBonesLODNew < *pNumBonesLOD) {
                    lNumBonesLODNew = *pNumBonesLOD;
                }
            }
            lLODMask <<= 1;
            ++pNumBonesLOD;
        }
        int32 lNumBonesOld = pLnkObj->m_pBoneModify->m_lNumActiveBones;
        pLnkObj->m_pBoneModify->m_lNumActiveBones = lNumBonesLODNew;
        if (lNumBonesOld < lNumBonesLODNew) {
            static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase())->CreateDefaultBones(this, false, lNumBonesOld);
        }
    }
}

// 0x00278818: ZGeomDrawEntry::BoundingBox (24 bytes)
float *ZGeomDrawEntry::BoundingBox() {
    if (!m_lNumAllocatedBones) {
        return 0;
    }
    return static_cast<SGeomBoneBuffer *>(m_pBoneData)->aBounds;
}

// 0x00278830: ZGeomDrawEntry::SetEnvironment (36 bytes)
void ZGeomDrawEntry::SetEnvironment(ZLightDrawEntry *pEnvironment) {
    if (!pEnvironment) {
        m_pEnvironment1 = 0;
        m_lGeomControl &= ~GEOMCONTROL_ENVIRONMENT;
    } else {
        m_pEnvironment1 = pEnvironment;
        m_lGeomControl |= GEOMCONTROL_ENVIRONMENT;
    }
}

// 0x00278854: ZGeomDrawEntry::SetOwner (36 bytes)
void ZGeomDrawEntry::SetOwner(ZGeomDrawEntry *pOwner) {
    if (!pOwner) {
        m_pOwner = 0;
        m_lGeomControl &= ~GEOMCONTROL_OWNER;
    } else {
        m_pOwner = pOwner;
        m_lGeomControl |= GEOMCONTROL_OWNER;
    }
}

// 0x00278878: ZGeomDrawEntry::GetAttachedGeoms (384 bytes)
uint32 ZGeomDrawEntry::GetAttachedGeoms(ZAttachedGeom *pAttachedBaseGeoms, uint32 lMaxNrBaseGeoms) {
    if (!Bones() || !m_pBaseGeom) {
        return 0;
    }
    uint32 lNrBaseGeoms = 0;
    ZBoneModifyBase *pBoneModify = static_cast<ZLNKOBJ *>(m_pBaseGeom->m_pExtraGeom)->GetBoneModifier();
    if (!pBoneModify) {
        return 0;
    }
    for (uint32 a = 0; a != pBoneModify->m_AttachedGeoms.Count(); a++) {
        ZBoneModifyBase::ZAttachGeom *pAttachedGeom = &pBoneModify->m_AttachedGeoms[a];
        ZGeomBuffer *pGeomBuffer = ZGeomBuffer::m_Instance;
        ZBaseGeom *pBaseGeom = pGeomBuffer->GeomRefToBasePtr(pAttachedGeom->m_rBaseGeom);
        if (!pBaseGeom) {
            pBoneModify->m_AttachedGeoms.RemoveAt(a--);
        } else if (!(pBaseGeom->m_lControl & (BASEGEOM_NoDraw | BASEGEOM_Hidden))) {
            pAttachedBaseGeoms[lNrBaseGeoms].m_pBaseGeom = pBaseGeom;
            pAttachedBaseGeoms[lNrBaseGeoms].m_lBoneId = pAttachedGeom->m_lBoneId;
            lNrBaseGeoms++;
            if (!lNrBaseGeoms == lMaxNrBaseGeoms) {
                break;
            }
        }
    }
    return lNrBaseGeoms;
}

// 0x002789f8: ZRoomDrawEntry::GetSplashTextures (368 bytes)
uint32 ZRoomDrawEntry::GetSplashTextures(ZTextureBase **pSplashTextures, uint32 lMaxNrTextures) const {
    ZROOM *pRoom = m_pRoom;
    if (!pRoom || pRoom->m_rTriangleList) {
        return 0;
    }
    ZTriangleList *pTriangleList = static_cast<ZTriangleList *>(ZGEOM::RefToPtr(pRoom->m_rTriangleList));
    if (!pTriangleList) {
        return 0;
    }
    ZPackedTriangleListHeader *pPackedTriangleListHeader = pTriangleList->m_pTriangles;
    if (!pPackedTriangleListHeader) {
        return 0;
    }
    ZPackedTriangleMesh *pPackedTriangleMesh = pPackedTriangleListHeader->GetFirstMesh();
    uint32 lLastMaterialId = 0xffffffff;
    uint32 lCount = 0;
    for (uint32 a = 0; a != pPackedTriangleListHeader->m_lNrTriangleMeshes; a++) {
        if (lLastMaterialId != pPackedTriangleMesh->m_lMaterialId) {
            lLastMaterialId = pPackedTriangleMesh->m_lMaterialId;
            uint32 lTextureId = pTriangleList->m_MaterialIdtoTextureId[lLastMaterialId];
            if (lTextureId != 0xffffffff) {
                ZTextureBase *pTexture = g_pRenderDll->GetTexture(lTextureId);
                if (pTexture) {
                    if (lCount == lMaxNrTextures) {
                        ZDebugBreak();
                    }
                    pSplashTextures[lCount++] = pTexture;
                }
            }
        }
        pPackedTriangleMesh = pPackedTriangleMesh->Next();
    }
    return lCount;
}

// 0x00278b68: ZTextureDrawEntry::GetTextureNrFrames (28 bytes)
uint32 ZTextureDrawEntry::GetTextureNrFrames() const {
    uint32 *pAnimData = m_pTexture->AnimData();
    if (!pAnimData) {
        return 1;
    }
    return *pAnimData;
}

// 0x00278b84: ZTextureDrawEntry::GetTextureFrame (80 bytes)
ZTextureBase *ZTextureDrawEntry::GetTextureFrame(uint32 lTextureFrameNr) const {
    ZTextureBase *pTexture = m_pTexture;
    if (!lTextureFrameNr)
        return pTexture;
    uint32 *pAnimData = m_pTexture->AnimData();
    if (!pAnimData)
        return pTexture;
    return g_pRenderDll->GetTexture(pAnimData[lTextureFrameNr + 1]);
}
