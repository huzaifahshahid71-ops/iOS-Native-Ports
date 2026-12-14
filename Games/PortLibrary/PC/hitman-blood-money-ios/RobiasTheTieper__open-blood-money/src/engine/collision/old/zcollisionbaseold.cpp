#include "engine/system/abs.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/zstdlib/chunk.h"
#include "engine/collision/old/_ps2/zcollisionps2.h"
#include "engine/collision/octreecompiled.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/collision/quadtree.h"
#include "engine/geomsbase/ztreegroup.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "openblood/replaceable.h"

ZCollisionBase *ZCollisionBase::s_pCollisionBase = 0;

static bool InnerRoomFuncPoint(uint32 lID, SOctreeChk *pDat);
static bool InnerRoomFuncBox(uint32 lID, SOctreeChk *pDat);
bool CalcRoomLineCallBack(uint32 lID, SOctreeChk *pDat);
bool CalcGeomLineCallBack(uint32 lID, SOctreeChk *pDat);
bool CalcStripLineCallBack(uint32 lID, SOctreeChk *pDat);

inline void STreeGetDynamic::ClearMarks() {
    for (uint32 a = 0; a != lNrMarkedGeoms; a++) {
        pMarkedGeoms[a]->SetControl(0, BASEGEOM_Visited);
    }
    lNrMarkedGeoms = 0;
}

// 0x0014f580: ZRawStrip::IsStrips (16 bytes)
bool ZRawStrip::IsStrips() const {
    return (m_lLength & ZRAWSTRIP_TRIANGLE_LIST) == 0;
}

// 0x0014f590: ZRawStrip::NumTriangles (60 bytes)
uint32 ZRawStrip::NumTriangles() const {
    uint32 lCount = m_lLength & ZRAWSTRIP_COUNT_MASK;
    return IsStrips() ? lCount - 2 : lCount;
}

// 0x0014f5cc: ZRawStrip::NumVertices (68 bytes)
uint32 ZRawStrip::NumVertices() const {
    uint32 lCount = m_lLength & ZRAWSTRIP_COUNT_MASK;
    return IsStrips() ? lCount : lCount * 3;
}

// 0x0014f610: ZRawStrip::FloatsPerTriangle (44 bytes)
uint32 ZRawStrip::FloatsPerTriangle() const {
    return IsStrips() ? 3 : 9;
}

// 0x0014f63c: ZRawStrip::Verts (12 bytes)
float *ZRawStrip::Verts() {
    return reinterpret_cast<float *>(this + 1);
}

// 0x0014f648: ZRawStrip::Next (76 bytes)
ZRawStrip *ZRawStrip::Next() {
    float *pVerts = Verts();
    uint32 lVertexCount = (m_lLength >> 30) * m_lLength + (m_lLength & ZRAWSTRIP_COUNT_MASK);
    return reinterpret_cast<ZRawStrip *>(pVerts + lVertexCount * 3);
}

// 0x0014f694: InnerRoomFuncPoint (500 bytes)
static bool InnerRoomFuncPoint(uint32 lID, SOctreeChk *pDat) {
    SInnerRooms *pDat2 = static_cast<SInnerRooms *>(pDat);
    SRoomTreeBox *pRoomBox = reinterpret_cast<SRoomTreeBox *>(pDat2->m_pRoomTreePtr + lID);
    ZROOM *pRoom = static_cast<ZROOM *>(ZGEOM::RefToPtr(pRoomBox->m_rRoom));
    if (pRoom->RoomControl() & ROOMCONTROL_InInnerRoomList) {
        return false;
    }
    V3 vPos;
    vsub(vPos, pDat2->Cen1, pRoomBox->m_vCen);
    if (!pRoomBox->m_lMatIsAxisAligned) {
        vmtmul(vPos, pRoomBox->m_mMat);
    }
    if (ZAbs(vPos[0]) > pRoomBox->m_vSize[0]
        || ZAbs(vPos[1]) > pRoomBox->m_vSize[1]
        || ZAbs(vPos[2]) > pRoomBox->m_vSize[2]) {
        return false;
    }
    if (pRoomBox->m_rZBound) {
        ZBaseGeom *pBound = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pRoomBox->m_rZBound);
        if (pBound) {
            V3 vPos;
            vsub(vPos, pDat2->Cen1, pRoomBox->m_vPos);
            vmtmul(vPos, pRoomBox->m_mMat);
            if (!g_pRenderDll->m_pPrimControl->CheckPointInsidePrim(pBound->GetPrimHandle(), vPos, 0.0f)) {
                return false;
            }
        }
    }
    if (pDat2->m_pInnerRoomList + pDat2->m_lNrInnerRooms >= pDat2->m_pInnerRoomListEnd) {
        return false;
    }
    pRoom->SetRoomControl(ROOMCONTROL_InInnerRoomList, 0);
    pDat2->m_pInnerRoomList[pDat2->m_lNrInnerRooms++] = pRoom;
    return true;
}

// 0x0014f888: InnerRoomFuncBox (604 bytes)
static bool InnerRoomFuncBox(uint32 lID, SOctreeChk *pDat) {
    SInnerRooms *pDat2 = static_cast<SInnerRooms *>(pDat);
    SRoomTreeBox *pRoomBox = reinterpret_cast<SRoomTreeBox *>(pDat2->m_pRoomTreePtr + lID);
    ZROOM *pRoom = static_cast<ZROOM *>(ZGEOM::RefToPtr(pRoomBox->m_rRoom));
    if (pRoom->RoomControl() & ROOMCONTROL_InInnerRoomList) {
        return false;
    }
    if (pRoomBox->m_lMatIsAxisAligned) {
        V3 vPos;
        V3 vSize;
        vsub(vPos, pDat2->Cen1, pRoomBox->m_vCen);
        vadd(vSize, pDat2->GlobalSize, pRoomBox->m_vSize);
        if (ZAbs(vPos[0]) > vSize[0] || ZAbs(vPos[1]) > vSize[1] || ZAbs(vPos[2]) > vSize[2]) {
            return false;
        }
    } else if (!rectBoxColi(pDat2->Mat1, pDat2->Cen1, pDat2->LocalSize, pRoomBox->m_mMat, pRoomBox->m_vCen, pRoomBox->m_vSize)) {
        return false;
    }
    if (pRoomBox->m_rZBound) {
        ZBaseGeom *pBound = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pRoomBox->m_rZBound);
        if (pBound) {
            V3 vPos;
            vsub(vPos, pDat2->Cen1, pRoomBox->m_vCen);
            vmtmul(vPos, pRoomBox->m_mMat);
            M33 m;
            mmtmul(m, pDat2->Mat1, pRoomBox->m_mMat);
            if (!g_pRenderDll->m_pPrimControl->CheckBoxInsidePrim(pBound->GetPrimHandle(), m, vPos, pDat2->LocalSize)) {
                return false;
            }
        }
    }
    if (pDat2->m_pInnerRoomList + pDat2->m_lNrInnerRooms >= pDat2->m_pInnerRoomListEnd) {
        return false;
    }
    pRoom->SetRoomControl(ROOMCONTROL_InInnerRoomList, 0);
    pDat2->m_pInnerRoomList[pDat2->m_lNrInnerRooms++] = pRoom;
    return true;
}

// 0x0014fae4: TreeGetDynamicCallBack (208 bytes)
bool TreeGetDynamicCallBack(uint32 lID, SOctreeChk *pDat) {
    STreeGetDynamic *pDat2 = static_cast<STreeGetDynamic *>(pDat);
    ZGeomBuffer *pGeomBuffer = ZGeomBuffer::m_Instance;
    ZBaseGeom *pBaseGeom = pGeomBuffer->GeomRefToBasePtr(lID);
    if (!pBaseGeom) {
        return false;
    }
    if (pBaseGeom->m_lControl & BASEGEOM_Visited) {
        return false;
    }
    if (pDat2->pRoom) {
        ZBaseGeomRoomList *pRoomList = pBaseGeom->GetRoomListPtr();
        if (!pRoomList || !pRoomList->Exists(pDat2->pRoom)) {
            return false;
        }
    }
    if (pDat2->lNrMarkedGeoms < 1024) {
        pBaseGeom->SetControl(BASEGEOM_Visited, 0);
        pDat2->pMarkedGeoms[pDat2->lNrMarkedGeoms++] = pBaseGeom;
    }
    return TreeGetDynamicCallBackRecur(pDat2, pBaseGeom);
}

// 0x0014fbb4: ZCollisionBase::ZCollisionBase (80 bytes)
ZCollisionBase::ZCollisionBase(bool bPackEnabled) {
    m_pCollisionPackBase = 0;
    m_pBuildOctreeList = 0;
    m_lUniqueSubStripInfoCount = 0;
    m_pUniqueSubStripInfo = 0;
    m_bUniqueInfoLoaded = false;
    m_pRoomColiTree = 0;
    m_pRoomInsideTree = 0;
}

// 0x0014fc04: ZCollisionBase::~ZCollisionBase (16 bytes)
ZCollisionBase::~ZCollisionBase() {}

// 0x0014fc14: ZCollisionBase::~ZCollisionBase (16 bytes)

// 0x0014fc24: ZCollisionBase::~ZCollisionBase (32 bytes)

// 0x0014fc44: ZCollisionBase::GetCollisionPack (8 bytes)
ZCollisionPackBase *ZCollisionBase::GetCollisionPack() {
    return m_pCollisionPackBase;
}

// 0x0014fc4c: ZCollisionBase::FreeSceneMemory (96 bytes)
void ZCollisionBase::FreeSceneMemory() {
    if (m_pRoomColiTree) {
        delete m_pRoomColiTree;
        m_pRoomColiTree = 0;
    }
    if (m_pRoomInsideTree) {
        delete m_pRoomInsideTree;
        m_pRoomInsideTree = 0;
    }
}

// 0x0014fcac: ZCollisionBase::InstallCollisionBuffer (108 bytes)
void ZCollisionBase::InstallCollisionBuffer(char *pData, int32 lDataSize) {
    if (lDataSize != -1) {
        m_pRoomColiTree = new ZOctreeCompiled;
        m_pRoomColiTree->Init(pData);
    }
}

// 0x0014fd18: ZCollisionBase::InstallInsideBuffer (108 bytes)
void ZCollisionBase::InstallInsideBuffer(char *pData, int32 lDataSize) {
    if (lDataSize != -1) {
        m_pRoomInsideTree = new ZOctreeCompiled;
        m_pRoomInsideTree->Init(pData);
    }
}

// 0x0014fd84: ZCollisionBase::SaveUniqueSubStripInfo (52 bytes)
void ZCollisionBase::SaveUniqueSubStripInfo(CHUNK *pChunk) {
    pChunk->AddData(m_pUniqueSubStripInfo, m_lUniqueSubStripInfoCount * sizeof(SUniqueSubStripInfo));
}

// 0x0014fdb8: ZCollisionBase::LoadUniqueSubStripInfo (24 bytes)
void ZCollisionBase::LoadUniqueSubStripInfo(char *pSubStripInfo, uint32 lSize) {
    m_pUniqueSubStripInfo = reinterpret_cast<SUniqueSubStripInfo *>(pSubStripInfo);
    m_lUniqueSubStripInfoCount = lSize / sizeof(SUniqueSubStripInfo);
    m_bUniqueInfoLoaded = true;
}

#if defined(OPENBLOOD_TARGET_PS2)
static inline ZOctreeCompiled *PackedColiTree(char *pTreeSlot) {
    return reinterpret_cast<ZOctreeCompiled *>(pTreeSlot);
}
#else
typedef char check_packed_colitree_fits[(sizeof(ZOctreeCompiled) <= 0x20) ? 1 : -1];

static inline ZOctreeCompiled *PackedColiTree(char *pTreeSlot) {
    return reinterpret_cast<ZOctreeCompiled *>(pTreeSlot - sizeof(endian_uint32));
}
#endif

static inline ZOctree *GetColiOctree(uint32 lColiId) {
    if (lColiId & 1) {
        return PackedColiTree(static_cast<char *>(g_pEngineData->m_pPackedTreeData) + (lColiId & ~1));
    }
    return reinterpret_cast<ZOctree *>(lColiId);
}

// 0x0014fdd0: CalcRoomLineCallBack (480 bytes)
bool CalcRoomLineCallBack(uint32 lID, SOctreeChk *pDat) {
    SRoomLineChk *pDat2 = static_cast<SRoomLineChk *>(pDat);
    SRoomTreeBox *pRoomBox = reinterpret_cast<SRoomTreeBox *>(pDat2->m_pRoomTreePtr + lID);
    ZBaseGeom *pBaseGeom = ZBaseGeom::RefToPtr(pRoomBox->m_rRoom);
    if (!pBaseGeom) {
        return false;
    }
    if (pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden)) {
        return false;
    }
    ZROOM *pRoom = static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom);
    if (pRoom->RoomControl() & ROOMCONTROL_InInnerRoomList) {
        return false;
    }
    if (pDat2->m_lCurWorkRoom == 16) {
        pDat2->m_bWorkRoomsWrapAround = true;
    }
    pDat2->m_lCurWorkRoom &= 0xf;
    if (pDat2->m_bWorkRoomsWrapAround) {
        pDat2->m_pWorkRoomList[pDat2->m_lCurWorkRoom]->SetRoomControl(0, ROOMCONTROL_InInnerRoomList);
    }
    pDat2->m_pWorkRoomList[pDat2->m_lCurWorkRoom++] = pRoom;
    pRoom->SetRoomControl(ROOMCONTROL_InInnerRoomList, 0);
    ZOctree *pOctree = pRoom->GetGlobalTreePtr(static_cast<eGlobalTreeType>(pDat2->eGTT));
    if (pOctree) {
        V3 v1;
        V3 v2;
        vcopy(v1, pDat2->vStart);
        vcopy(v2, pDat2->vVect);
        pBaseGeom->GetLocalPointVect(v1, v2);
        vadd(v2, v2, v1);
        if (pOctree->CheckLinesegment(pDat2->pGeomLineChk, v1, v2)) {
            pDat2->fResT = pDat2->pGeomLineChk->fResT;
            return true;
        }
    }
    return false;
}

// 0x0014ffb0: CalcGeomLineCallBack (500 bytes)
bool CalcGeomLineCallBack(uint32 lID, SOctreeChk *pDat) {
    SGeomLineChk *pDat2 = static_cast<SGeomLineChk *>(pDat);
    ZBaseGeom *pBaseGeom = ZGeomBuffer::Instance().GeomRefToBasePtr(lID);
    if (!pBaseGeom) {
        return false;
    }
    if (!(pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden)) && (pBaseGeom->m_lControl & pDat2->GeomConMask) && pBaseGeom->GetPrimHandle()) {
        ZOctree *pOctree = 0;
        SPrims *pPrim = const_cast<SPrims *>(static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(pBaseGeom->GetPrimHandle())));
        if (pPrim->lType == PRIMTYPE_STRIPS || pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
            pOctree = GetColiOctree(static_cast<SPrimStrips *>(pPrim)->lColiId);
        } else if (pPrim->lType == PRIMTYPE_OBJECT_HEADER) {
            pOctree = GetColiOctree(static_cast<SPrimObjectHeader *>(pPrim)->lColiId);
        }
        V3 v1;
        V3 v2;
        vcopy(v1, pDat2->vStart);
        vcopy(v2, pDat2->vVect);
        pBaseGeom->GetLocalPointVect(v1, v2);
        if (pOctree) {
            vcopy(pDat2->pStripLineChk->vStart, v1);
            vcopy(pDat2->pStripLineChk->vVect, v2);
            vadd(v2, v2, v1);
            if (pOctree->CheckLinesegment(pDat2->pStripLineChk, v1, v2)) {
                pDat2->pStripLineChk->pImpact->pBaseGeom = pBaseGeom;
                pDat2->fResT = pDat2->pStripLineChk->fResT;
                return true;
            }
        }
    }
    return false;
}

// 0x001501a4: CalcStripLineCallBack (116 bytes)
bool CalcStripLineCallBack(uint32 lID, SOctreeChk *pDat) {
    SStripLineChk *pStripLine = static_cast<SStripLineChk *>(pDat);
    SUniqueSubStripInfo *p = reinterpret_cast<SUniqueSubStripInfo *>(pStripLine->pUniqueSubStripInfo + lID);
    if (ZCollisionBase::s_pCollisionBase->CalcLineCollision(pStripLine->pImpact, p, pStripLine->vStart, pStripLine->vVect, pStripLine->bBothSides, pStripLine->ColiMask)) {
        pDat->fResT = pStripLine->pImpact->fPercent;
        return true;
    }
    return false;
}

// 0x00150218: ZCollisionBase::CalcColiLort (812 bytes)
bool ZCollisionBase::CalcColiLort(SExtendedImpactInfo *Impact, ZBaseGeom *pDynBaseGeom, eGlobalTreeType eGTT, const float *vLineStart, const float *vLineDirection, uint32 GeomConMask, bool bBothSides) const {
    V3 vLocalLinePos;
    V3 vLocalLineVect;
    V3 vCheckLinePos;
    float fTime;
    vcopy(vLocalLinePos, vLineStart);
    vcopy(vLocalLineVect, vLineDirection);
    pDynBaseGeom->GetLocalPointVect(vLocalLinePos, vLocalLineVect);
    vsub(vCheckLinePos, vLocalLinePos, pDynBaseGeom->m_vCen);
    if (LineVS_AABB(pDynBaseGeom->m_vSize, vCheckLinePos, vLocalLineVect, &fTime) && fTime < Impact->fPercent) {
        if (IsGeomType<ZGROUP>(pDynBaseGeom)) {
            ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(pDynBaseGeom->m_pExtraGeom)->m_pGroupFirst;
            bool bDynCollision = false;
            while (pBaseGeom) {
                if (!(pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden)) && (pBaseGeom->m_lControl & BASEGEOM_ColiBits)) {
                    bDynCollision |= CalcColiLort(Impact, pBaseGeom, eGTT, vLineStart, vLineDirection, GeomConMask, bBothSides);
                }
                pBaseGeom = pBaseGeom->Next();
            }
            return bDynCollision;
        }
        if (!(pDynBaseGeom->m_lControl & GeomConMask) || pDynBaseGeom->GetBoundTreeType() != eGTT) {
            return false;
        }
        Impact->m_HitCache.lIdLo = 0;
        if (IsGeomType<ZLNKOBJ>(pDynBaseGeom)) {
            uint32 boneId = static_cast<ZLNKOBJ *>(pDynBaseGeom->m_pExtraGeom)->CheckLineCollision(&Impact->fPercent, vLocalLinePos, vLocalLineVect);
            if (!boneId) {
                return false;
            }
            Impact->m_BoneId = boneId;
            vaddscalar(Impact->vPosition, vLocalLinePos, vLocalLineVect, Impact->fPercent);
            Impact->m_HitCache.lIdHi = pDynBaseGeom->GetPrimHandle();
        } else if (!ZCollisionBase::s_pCollisionBase->CalcLineCollision(Impact, pDynBaseGeom, vLocalLinePos, vLocalLineVect, bBothSides, GeomConMask)) {
            return false;
        }
        Impact->pBaseGeom = pDynBaseGeom;
        return true;
    }
    return false;
}

// 0x00150544: ZCollisionBase::CalcDynamicLineCollision (848 bytes)
bool ZCollisionBase::CalcDynamicLineCollision(SExtendedImpactInfo *Impact, const ZTreeGroup *pTreeGroup, eGlobalTreeType eGTT, float *vP, float *vD, bool bBothSides, int32 GeomConMask) const {
    if (!pTreeGroup->Active()) {
        return false;
    }
    CQuadtree *pObjTree = pTreeGroup->GetDynamicTreePtr();
    if (!pObjTree) {
        return false;
    }
    STreeGetRightType t;
    t.pGeomList = const_cast<ZBaseGeom **>(m_GeomList);
    t.pGeomListEnd = const_cast<ZBaseGeom **>(m_GeomList) + 2048;
    t.lGeomConMask = GeomConMask;
    V3 vEnd;
    vadd(vEnd, vP, vD);
    pObjTree->CheckLinesegment(&t, vP, vEnd);
    bool bCollision = false;
    for (uint32 a = 0; a != t.lNrGeomsInList; a++) {
        ZBaseGeom *pDynBaseGeom = m_GeomList[a];
        bCollision |= CalcColiLort(Impact, pDynBaseGeom, eGTT, vP, vD, GeomConMask, bBothSides);
    }
    if (bCollision && Impact->m_BoneId && IsGeomType<ZLNKOBJ>(Impact->pBaseGeom)) {
        ZLNKOBJ *pLnkObj = static_cast<ZLNKOBJ *>(Impact->pBaseGeom->m_pExtraGeom);
        ZBoneModifyBase *pBoneModify = pLnkObj->GetBoneModifier();
        if (pBoneModify) {
            V3 v;
            M33 m;
            pBoneModify->GetBoneMatPos(m, v, Impact->m_BoneId, pLnkObj, 0);
            vsub(v, v, Impact->vPosition);
            createmat(m, v, 0);
            vcopy(Impact->vP1, Impact->vPosition);
            vadd(Impact->vP2, Impact->vPosition, m + 6);
            vadd(Impact->vP3, Impact->vPosition, m + 6);
            vadd(Impact->vP3, Impact->vP3, m + 3);
        } else {
            zmath::vset(Impact->vP1, 0.0f, 0.0f, 0.0f);
            zmath::vset(Impact->vP2, 1.0f, 0.0f, 0.0f);
            zmath::vset(Impact->vP3, 1.0f, 1.0f, 0.0f);
        }
    }
    return bCollision;
}

// 0x00150894: ZCollisionBase::CalcLineCollision (452 bytes)
bool ZCollisionBase::CalcLineCollision(SExtendedImpactInfo *pImpact, ZBaseGeom *pBaseGeom, float *vLineStart, float *vLineDirection, bool bTwoSided, uint32 lColiMask) const {
    if (pBaseGeom->GetPrimHandle()) {
        SPrims *pPrim = const_cast<SPrims *>(static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(pBaseGeom->GetPrimHandle())));
        if (!pPrim) {
            return false;
        }
        ZOctree *pOctree = 0;
        bool bShouldHaveOctree = false;
        if (pPrim->lType == PRIMTYPE_STRIPS || pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
            pOctree = GetColiOctree(static_cast<SPrimStrips *>(pPrim)->lColiId);
            bShouldHaveOctree = true;
        } else if (pPrim->lType == PRIMTYPE_OBJECT_HEADER) {
            pOctree = GetColiOctree(static_cast<SPrimObjectHeader *>(pPrim)->lColiId);
            bShouldHaveOctree = true;
        }
        if (pOctree) {
            SStripLineChk stripchk(pImpact);
            V3 vLineEnd;
            stripchk.pChkFunc = CalcStripLineCallBack;
            stripchk.pImpact = pImpact;
            stripchk.pUniqueSubStripInfo = reinterpret_cast<char *>(m_pUniqueSubStripInfo);
            stripchk.bBothSides = bTwoSided;
            stripchk.ColiMask = lColiMask;
            vcopy(stripchk.vStart, vLineStart);
            vcopy(stripchk.vVect, vLineDirection);
            vadd(vLineEnd, vLineStart, vLineDirection);
            if (pOctree->CheckLinesegment(&stripchk, vLineStart, vLineEnd)) {
                pImpact->pBaseGeom = pBaseGeom;
                return true;
            }
        } else {
            if (bShouldHaveOctree) {
                char szDebugText[128];
                return false;
            }
        }
    }
    return false;
}

// 0x00150a58: ZCollisionBase::LoadInternColiTree (84 bytes)
char *ZCollisionBase::LoadInternColiTree(char *pOctreeBuffer) {
    ZOctreeCompiled *pTree = PackedColiTree(pOctreeBuffer + 4);
    int32 lTreeSize = *reinterpret_cast<int32 *>(pOctreeBuffer);
    znew_placement<ZOctreeCompiled>(pTree);
    pTree->Init(pOctreeBuffer + 0x20);
    return pOctreeBuffer + lTreeSize;
}

// 0x00150aac: ZCollisionBase::LockCollisionBox (100 bytes)
ZCollisionBox *ZCollisionBase::LockCollisionBox(char *pMemBuffer, uint32 lMemBufferSize) {
    m_CollisionBox.Lock();
    m_CollisionBox.SetMemBuffer(pMemBuffer, lMemBufferSize);
    m_CollisionBox.m_lNrStrips = 0;
    return &m_CollisionBox;
}

// 0x00150b10: ZCollisionBase::UnlockCollisionBox (24 bytes)
void ZCollisionBase::UnlockCollisionBox(ZCollisionBox *pCollisionBox) {
    m_CollisionBox.Unlock();
}

// 0x00150b28: CallBackStripInsideBox (152 bytes)
bool CallBackStripInsideBox(uint32 lID, SOctreeChk *pDat) {
    SStripInsideBoxCubeChk *pStripCubeCheck = static_cast<SStripInsideBoxCubeChk *>(pDat);
    SUniqueSubStripInfo *pId = reinterpret_cast<SUniqueSubStripInfo *>(pStripCubeCheck->pUniqueSubStripInfo + lID);
    uint32 lRoomLeft = pStripCubeCheck->pMemBufferEnd - pStripCubeCheck->pMemBuffer;
    if (lRoomLeft < 0x27c) {
        return false;
    }
    ZRawStrip *pRawStrip = reinterpret_cast<ZRawStrip *>(pStripCubeCheck->pMemBuffer);
    pRawStrip->m_pBaseGeom = pStripCubeCheck->pBaseGeom;
    char *pRawStripEnd = pStripCubeCheck->pCollisionBase->GetStripVerticesFromId(pRawStrip, pId, pStripCubeCheck->lColiMask, pStripCubeCheck->mBaseGeomToBox, pStripCubeCheck->vBaseGeomToBox, pStripCubeCheck->vBoxDimensions);
    if (pRawStripEnd == pStripCubeCheck->pMemBuffer) {
        return false;
    }
    pStripCubeCheck->pMemBuffer = pRawStripEnd;
    pStripCubeCheck->lNrStrips++;
    return true;
}

// 0x00150bc0: ZCollisionBase::GetStripsInsideBox (664 bytes)
bool ZCollisionBase::GetStripsInsideBox(uint32 *pNrStrips, char *pMemBuffer, uint32 lMemBufferSize, const float *mBoxMatrix, const float *vBoxPosition, const float *vBoxDimensions, uint32 lColiMask, bool bCheckStatic, bool bCheckDynamic, eGlobalTreeType eGTT) const {
    ZBaseGeom *BaseGeoms[2048];
    uint32 lNrBaseGeoms = GetGeomsInBox(BaseGeoms, BaseGeoms + 2048, eGTT, mBoxMatrix, vBoxPosition, vBoxDimensions, lColiMask, bCheckStatic, bCheckDynamic, true);
    SStripInsideBoxCubeChk StripCubeCheck;
    StripCubeCheck.pChkFunc = CallBackStripInsideBox;
    StripCubeCheck.pMemBuffer = pMemBuffer;
    StripCubeCheck.pMemBufferEnd = pMemBuffer + lMemBufferSize;
    StripCubeCheck.lColiMask = lColiMask;
    StripCubeCheck.pUniqueSubStripInfo = reinterpret_cast<char *>(m_pUniqueSubStripInfo);
    StripCubeCheck.pCollisionBase = this;
    StripCubeCheck.lNrStrips = 0;
    vcopy(StripCubeCheck.vBoxDimensions, vBoxDimensions);
    char *pPackedTreeData = static_cast<char *>(g_pEngineData->m_pPackedTreeData);
    for (uint32 a = 0; a != lNrBaseGeoms; a++) {
        ZBaseGeom *pBaseGeom = BaseGeoms[a];
        uint32 lPrim = pBaseGeom->GetPrimHandle();
        if (!lPrim) {
            continue;
        }
        const SPrims *pPrim = ResolvePrim(lPrim);
        ZOctree *pOctree = 0;
        if (pPrim->lType == PRIMTYPE_STRIPS || pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
            uint32 lColiId = static_cast<const SPrimStrips *>(pPrim)->lColiId;
            pOctree = reinterpret_cast<ZOctree *>(lColiId);
            if (lColiId & 1) {
                pOctree = PackedColiTree(pPackedTreeData + (lColiId & ~1));
            }
        } else if (pPrim->lType == PRIMTYPE_OBJECT_HEADER) {
            uint32 lColiId = static_cast<const SPrimObjectHeader *>(pPrim)->lColiId;
            pOctree = reinterpret_cast<ZOctree *>(lColiId);
            if (lColiId & 1) {
                pOctree = PackedColiTree(pPackedTreeData + (lColiId & ~1));
            }
        }
        if (!pOctree) {
            continue;
        }
        vcopy(StripCubeCheck.vBaseGeomToBox, vBoxPosition);
        mcpy(StripCubeCheck.mBaseGeomToBox, mBoxMatrix);
        StripCubeCheck.pBaseGeom = pBaseGeom;
        pBaseGeom->GetLocalMatPos(StripCubeCheck.mBaseGeomToBox, StripCubeCheck.vBaseGeomToBox);
        V3 s0;
        vcopy(s0, vBoxDimensions);
        TransformBox(StripCubeCheck.mBaseGeomToBox, s0);
        V3 vMin;
        V3 vMax;
        vadd(vMax, StripCubeCheck.vBaseGeomToBox, s0);
        vsub(vMin, StripCubeCheck.vBaseGeomToBox, s0);
        pOctree->CheckCube(&StripCubeCheck, vMin, vMax);
    }
    *pNrStrips = StripCubeCheck.lNrStrips;
    uint32 lRoomLeft = StripCubeCheck.pMemBufferEnd - StripCubeCheck.pMemBuffer;
    return (lRoomLeft < 0xe4) == 0;
}

// 0x00150e58: ZCollisionBase::GetRoomsLst (224 bytes)
uint32 ZCollisionBase::GetRoomsLst(ZROOM **pRoomList, ZROOM **pRoomListEnd, ZOctreeCompiled *pRoomTree, const float *vPos) const {
    SInnerRooms InnerRooms;
    InnerRooms.m_pRoomTreePtr = static_cast<char *>(pRoomTree->GetTreeDataPtr());
    InnerRooms.pChkFunc = InnerRoomFuncPoint;
    InnerRooms.m_pInnerRoomList = pRoomList;
    InnerRooms.m_pInnerRoomListEnd = pRoomListEnd;
    InnerRooms.m_lNrInnerRooms = 0;
    vcopy(InnerRooms.Cen1, vPos);
    pRoomTree->CheckPoint(&InnerRooms, vPos);
    for (uint32 a = 0; a != InnerRooms.m_lNrInnerRooms; a++) {
        pRoomList[a]->SetRoomControl(0, ROOMCONTROL_InInnerRoomList);
    }
    return InnerRooms.m_lNrInnerRooms;
}

// 0x00150f38: ZCollisionBase::GetRoomsLst (396 bytes)
uint32 ZCollisionBase::GetRoomsLst(ZROOM **pRoomList, ZROOM **pRoomListEnd, ZOctreeCompiled *pRoomTree, const float *Mat1, const float *Cen1, const float *Size1) const {
    SInnerRooms InnerRooms;
    V3 vMin;
    V3 vMax;
    V3 vSize2;
    InnerRooms.m_pRoomTreePtr = static_cast<char *>(pRoomTree->GetTreeDataPtr());
    InnerRooms.pChkFunc = InnerRoomFuncBox;
    InnerRooms.m_pInnerRoomListEnd = pRoomListEnd;
    InnerRooms.m_pInnerRoomList = pRoomList;
    InnerRooms.m_lNrInnerRooms = 0;
    mcpy(InnerRooms.Mat1, Mat1);
    vcopy(InnerRooms.Cen1, Cen1);
    vcopy(InnerRooms.LocalSize, Size1);
    vcopy(vSize2, Size1);
    TransformBox(Mat1, vSize2);
    vsub(vMin, Cen1, vSize2);
    vadd(vMax, Cen1, vSize2);
    vcopy(InnerRooms.GlobalSize, vSize2);
    pRoomTree->CheckCube(&InnerRooms, vMin, vMax);
    for (uint32 a = 0; a != InnerRooms.m_lNrInnerRooms; a++) {
        pRoomList[a]->SetRoomControl(0, ROOMCONTROL_InInnerRoomList);
    }
    return InnerRooms.m_lNrInnerRooms;
}

// 0x001510c4: ZCollisionBase::GetInsideRoomsLst (56 bytes)
uint32 ZCollisionBase::GetInsideRoomsLst(ZROOM **ppRoomsBegin, ZROOM **ppRoomsEnd, const float *vMin, const float *vMax, const float *vCenter) const {
    return GetRoomsLst(ppRoomsBegin, ppRoomsEnd, m_pRoomInsideTree, vMin, vMax, vCenter);
}

// 0x001510fc: ZCollisionBase::GetColiRoomsLst (56 bytes)
uint32 ZCollisionBase::GetColiRoomsLst(ZROOM **ppRoomsBegin, ZROOM **ppRoomsEnd, const float *vMin, const float *vMax, const float *vCenter) const {
    return GetRoomsLst(ppRoomsBegin, ppRoomsEnd, m_pRoomColiTree, vMin, vMax, vCenter);
}

// 0x00151134: ZCollisionBase::GetInnerRoomsLst (564 bytes)
uint32 ZCollisionBase::GetInnerRoomsLst(ZROOM **pRoomList, ZROOM **pRoomListEnd, const float *Mat1, const float *Cen1, const float *Size1, bool bIncludeBackdrop) const {
    if (!m_pRoomInsideTree) {
        return 0;
    }
    if (pRoomList >= pRoomListEnd) {
        return 0;
    }
    int32 Nr = GetRoomsLst(pRoomList, pRoomListEnd, m_pRoomInsideTree, Cen1);
    if (!Nr) {
        Nr = GetRoomsLst(pRoomList, pRoomListEnd, m_pRoomInsideTree, Mat1, Cen1, Size1);
    }
    if (Nr > 1) {
        for (uint32 a = 0; a != Nr; a++) {
            ZGROUP *pGroup = pRoomList[a];
            if (!pGroup) {
                continue;
            }
            uint32 lGroupDepth = pGroup->GroupDepth();
            for (uint32 b = 0; b != Nr; b++) {
                ZGROUP *pGroup2 = pRoomList[b];
                if (!pGroup2) {
                    continue;
                }
                uint32 lGroupDepth2 = pGroup2->GroupDepth();
                if (lGroupDepth2 == lGroupDepth) {
                    continue;
                }
                if (lGroupDepth < lGroupDepth2) {
                    while (lGroupDepth2 != lGroupDepth) {
                        lGroupDepth2--;
                        pGroup2 = pGroup2->m_pBaseGeom->ParentGroup();
                    }
                    if (pGroup2 == pGroup) {
                        pRoomList[a] = 0;
                    }
                } else {
                    ZGROUP *pGroup1 = pGroup;
                    uint32 lGroupDepth1 = lGroupDepth;
                    while (lGroupDepth1 != lGroupDepth2) {
                        lGroupDepth1--;
                        pGroup1 = pGroup1->m_pBaseGeom->ParentGroup();
                    }
                    if (pGroup1 == pGroup2) {
                        pRoomList[b] = 0;
                    }
                }
            }
        }
    }
    uint32 b = 0;
    for (uint32 a = 0; a != Nr; a++) {
        ZROOM *pRoom = pRoomList[a];
        if (!pRoom) {
            continue;
        }
        if (bIncludeBackdrop || !IsGeomType<ZBackdrop>(pRoom)) {
            pRoomList[b++] = pRoom;
        }
    }
    return b;
}

// 0x00151368: ZCollisionBase::CalcLineColi (376 bytes)
bool ZCollisionBase::CalcLineColi(SExtendedImpactInfo *pImpact, ZROOM *pRoom, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask) const {
    ZOctree *pOctree = pRoom->GetGlobalTreePtr(eGTT);
    if (!pOctree) {
        return false;
    }
    SGeomLineChk GeomLineChk(pImpact);
    SStripLineChk StripLineChk(pImpact);
    GeomLineChk.GeomConMask = GeomConMask;
    GeomLineChk.pChkFunc = CalcGeomLineCallBack;
    GeomLineChk.pStripLineChk = &StripLineChk;
    vcopy(GeomLineChk.vStart, vPos);
    vcopy(GeomLineChk.vVect, vVect);
    StripLineChk.pChkFunc = CalcStripLineCallBack;
    StripLineChk.pImpact = pImpact;
    StripLineChk.pUniqueSubStripInfo = reinterpret_cast<char *>(m_pUniqueSubStripInfo);
    StripLineChk.bBothSides = bBothSides;
    StripLineChk.ColiMask = GeomConMask;
    V3 vEnd;
    vadd(vEnd, vPos, vVect);
    if (!pOctree->CheckLinesegment(&GeomLineChk, vPos, vEnd)) {
        return false;
    }
    pImpact->pBaseGeom->GetRootPoint(pImpact->vPosition);
    pImpact->m_iColiMaterialDescId = FindMaterialDescriptor(pImpact->m_HitCache.lIdHi);
    return true;
}

// 0x001514e0: ZCollisionBase::FindMaterialDescriptor (140 bytes)
OBM_FN uint32 ZCollisionBase::FindMaterialDescriptor(uint32 lPrim) const {
    if (!lPrim) {
        return 1;
    }
    const SPrims *pPrim = static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(lPrim));
    if (pPrim->lType == PRIMTYPE_STRIPS || pPrim->lType == PRIMTYPE_STRIPS_DOT3 || pPrim->lType == PRIMTYPE_BONE_STRIPS) {
        if (pPrim->lTextureId) {
            const ZTexturePS2 *pTexture = static_cast<const ZTexturePS2 *>(g_pRenderDll->GetTexture(pPrim->lTextureId));
            return pTexture->m_lMaterialDescription;
        }
        return 1;
    }
    return 1;
}

// 0x0015156c: ZCollisionBase::CalcLineColi (44 bytes)
bool ZCollisionBase::CalcLineColi(SExtendedImpactInfo *pImpact, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask, bool bCheckStatic, bool bCheckDynamic) const {
    return CalcLineColi_(pImpact, eGTT, vPos, vVect, bBothSides, GeomConMask, bCheckStatic, bCheckDynamic);
}

// 0x00151598: ZCollisionBase::CalcLineColi_ (636 bytes)
bool ZCollisionBase::CalcLineColi_(SExtendedImpactInfo *pImpact, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask, bool bCheckStatic, bool bCheckDynamic) const {
    pImpact->m_HitCache.lId = 0;
    bool bCollision = false;
    if (bCheckStatic) {
        SRoomLineChk RoomLineChk(pImpact);
        SGeomLineChk GeomLineChk(pImpact);
        SStripLineChk StripLineChk(pImpact);
        RoomLineChk.pChkFunc = CalcRoomLineCallBack;
        RoomLineChk.pGeomLineChk = &GeomLineChk;
        RoomLineChk.eGTT = eGTT;
        RoomLineChk.m_pRoomTreePtr = static_cast<char *>(m_pRoomColiTree->GetTreeDataPtr());
        RoomLineChk.m_lCurWorkRoom = 0;
        RoomLineChk.m_bWorkRoomsWrapAround = false;
        vcopy(RoomLineChk.vStart, vPos);
        vcopy(RoomLineChk.vVect, vVect);
        GeomLineChk.pChkFunc = CalcGeomLineCallBack;
        GeomLineChk.GeomConMask = GeomConMask;
        GeomLineChk.pStripLineChk = &StripLineChk;
        vcopy(GeomLineChk.vStart, vPos);
        vcopy(GeomLineChk.vVect, vVect);
        StripLineChk.pChkFunc = CalcStripLineCallBack;
        StripLineChk.pUniqueSubStripInfo = reinterpret_cast<char *>(m_pUniqueSubStripInfo);
        StripLineChk.pImpact = pImpact;
        StripLineChk.bBothSides = bBothSides;
        StripLineChk.ColiMask = GeomConMask;
        V3 vEnd;
        vadd(vEnd, vPos, vVect);
        bCollision |= m_pRoomColiTree->CheckLinesegment(&RoomLineChk, vPos, vEnd);
        uint32 lNrRooms = RoomLineChk.m_lCurWorkRoom;
        if (RoomLineChk.m_bWorkRoomsWrapAround) {
            lNrRooms = 16;
        }
        for (uint32 b = 0; b != lNrRooms; b++) {
            RoomLineChk.m_pWorkRoomList[b]->SetRoomControl(0, ROOMCONTROL_InInnerRoomList);
        }
    }
    if (bCheckDynamic) {
        if (g_pEngineData->m_pRoot->IsDynamicContainer()) {
            bCollision |= CalcDynamicLineCollision(pImpact, g_pEngineData->m_pRoot, eGTT, vPos, vVect, bBothSides, GeomConMask);
        }
    }
    if (!bCollision) {
        return false;
    }
    pImpact->pBaseGeom->GetRootPoint(pImpact->vPosition);
    pImpact->m_iColiMaterialDescId = FindMaterialDescriptor(pImpact->m_HitCache.lIdHi);
    return true;
}

// 0x00151814: ZCollisionBase::CheckLineColi (52 bytes)
bool ZCollisionBase::CheckLineColi(SExtendedImpactInfo *pImpact, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask, bool bCheckStatic, bool bCheckDynamic) const {
    return CalcLineColi(pImpact, eGTT, vPos, vVect, bBothSides, GeomConMask, bCheckStatic, bCheckDynamic);
}

// 0x00151848: ZCollisionBase::GetGeomsInBoxLocal (320 bytes)
uint32 ZCollisionBase::GetGeomsInBoxLocal(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, ZTreeGroup *pTreeGroup, eGlobalTreeType eGTT, const float *mMat, const float *vCen, const float *vSize, int32 GeomConMask, bool bCheckStatic, bool bCheckDynamic, bool bExact) const {
    uint32 lNrGeoms = 0;
    if (bCheckStatic) {
        lNrGeoms = pTreeGroup->GetStaticGeomsInBound(pGeomList, pGeomListEnd, eGTT, mMat, vCen, vSize, GeomConMask, bExact);
    }
    if (bCheckDynamic) {
        V3 vCen2;
        M33 mMat2;
        vcopy(vCen2, vCen);
        mcpy(mMat2, mMat);
        pTreeGroup->GetRootMatPos(mMat2, vCen2);
        lNrGeoms += GetDynamicGeomsInBox(pGeomList + lNrGeoms, pGeomListEnd, eGTT, mMat2, vCen2, vSize, GeomConMask, bExact);
    }
    return lNrGeoms;
}

// 0x00151988: ZCollisionBase::GetGeomsInBox (412 bytes)
uint32 ZCollisionBase::GetGeomsInBox(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, eGlobalTreeType eGTT, const float *mMat, const float *vCen, const float *vSize, int32 GeomConMask, bool bCheckStatic, bool bCheckDynamic, bool bExact) const {
    uint32 lNrGeoms = 0;
    if (bCheckStatic) {
        ZROOM *RoomList[256];
        int32 lNrRooms = GetRoomsLst(RoomList, RoomList + 256, m_pRoomColiTree, mMat, vCen, vSize);
        for (uint32 a = 0; a != lNrRooms; a++) {
            ZROOM *pRoom = RoomList[a];
            V3 vCen2;
            M33 mMat2;
            vcopy(vCen2, vCen);
            mcpy(mMat2, mMat);
            pRoom->GetLocalMatPos(mMat2, vCen2);
            lNrGeoms += pRoom->GetStaticGeomsInBound(pGeomList + lNrGeoms, pGeomListEnd, eGTT, mMat2, vCen2, vSize, GeomConMask, bExact);
        }
    }
    if (bCheckDynamic) {
        lNrGeoms += GetDynamicGeomsInBox(pGeomList + lNrGeoms, pGeomListEnd, eGTT, mMat, vCen, vSize, GeomConMask, bExact);
    }
    return lNrGeoms;
}

// 0x00151b24: ZCollisionBase::GetDynamicGeomsInBox (580 bytes)
uint32 ZCollisionBase::GetDynamicGeomsInBox(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, eGlobalTreeType eGTT, const float *mMat, const float *vCen, const float *vSize, uint32 lGeomConMask, bool bExact) const {
    CQuadtree *pObjTree = g_pEngineData->m_pRoot->GetDynamicTreePtr();
    if (!pObjTree) {
        return 0;
    }
    STreeGetDynamic t;
    t.pGeomList = pGeomList;
    t.pGeomListEnd = pGeomListEnd;
    t.lGeomConMask = lGeomConMask;
    t.eGTT = eGTT;
    t.lNrGeomsInList = 0;
    t.pRoom = 0;
    t.pChkFunc = TreeGetDynamicCallBack;
    t.lNrMarkedGeoms = 0;
    V3 vSize1;
    vcopy(vSize1, vSize);
    TransformBox(mMat, vSize1);
    V3 vMin;
    V3 vMax;
    vsub(vMin, vCen, vSize1);
    vadd(vMax, vCen, vSize1);
    pObjTree->CheckCube(&t, vMin, vMax);
    t.ClearMarks();
    if (bExact && t.lNrGeomsInList) {
        uint32 lNrGeoms = t.lNrGeomsInList;
        for (uint32 a = 0; a != lNrGeoms; a++) {
            ZBaseGeom *pBaseGeom = pGeomList[a];
            V3 v;
            M33 m;
            pBaseGeom->GetCen(v);
            mreset(m);
            pBaseGeom->GetRootMatPos(m, v);
            if (!rectBoxColi(mMat, vCen, vSize, m, v, pBaseGeom->m_vSize)) {
                pGeomList[a] = pGeomList[lNrGeoms - 1];
                a--;
                lNrGeoms--;
            }
        }
        t.lNrGeomsInList = lNrGeoms;
    }
    return t.lNrGeomsInList;
}

// 0x00151d68: ZCollisionBase::GetDynamicGeomsInBoxInRooms (620 bytes)
uint32 ZCollisionBase::GetDynamicGeomsInBoxInRooms(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, eGlobalTreeType eGTT, ZROOM **pRoomList, uint32 lNrRooms, const float *mMat, const float *vCen, const float *vSize, uint32 lGeomConMask, bool bExact) const {
    CQuadtree *pObjTree = g_pEngineData->m_pRoot->GetDynamicTreePtr();
    if (!pObjTree) {
        return 0;
    }
    STreeGetDynamic t;
    t.pGeomList = pGeomList;
    t.pGeomListEnd = pGeomListEnd;
    t.lGeomConMask = lGeomConMask;
    t.eGTT = eGTT;
    t.lNrGeomsInList = 0;
    t.pRoom = 0;
    t.pChkFunc = TreeGetDynamicCallBack;
    t.lNrMarkedGeoms = 0;
    if (lNrRooms) {
        V3 vSize1;
        vcopy(vSize1, vSize);
        TransformBox(mMat, vSize1);
        V3 vMin;
        V3 vMax;
        vsub(vMin, vCen, vSize1);
        vadd(vMax, vCen, vSize1);
        for (uint32 a = 0; a != lNrRooms; a++) {
            t.pRoom = pRoomList[a];
            pObjTree->CheckCube(&t, vMin, vMax);
        }
        t.ClearMarks();
    }
    if (bExact && t.lNrGeomsInList) {
        uint32 lNrGeoms = t.lNrGeomsInList;
        for (uint32 a = 0; a != lNrGeoms; a++) {
            ZBaseGeom *pBaseGeom = pGeomList[a];
            V3 v;
            M33 m;
            pBaseGeom->GetCen(v);
            mreset(m);
            pBaseGeom->GetRootMatPos(m, v);
            if (!rectBoxColi(mMat, vCen, vSize, m, v, pBaseGeom->m_vSize)) {
                pGeomList[a] = pGeomList[lNrGeoms - 1];
                a--;
                lNrGeoms--;
            }
        }
        t.lNrGeomsInList = lNrGeoms;
    }
    return t.lNrGeomsInList;
}

// 0x00151fd4: ZCollisionBase::InitCollision (60 bytes)
void ZCollisionBase::InitCollision(bool) {
    s_pCollisionBase = new ZCollisionPS2(false);
}

template ZOctreeCompiled *znew_placement<ZOctreeCompiled>(void *);

// 0x0043d21c: ZCollisionBase::IsCollisionBoxLocked (8 bytes)
bool ZCollisionBase::IsCollisionBoxLocked() const {
    return m_CollisionBox.IsLocked();
}

// 0x0043d224: TreeGetDynamicCallBackRecur (292 bytes)
bool TreeGetDynamicCallBackRecur(STreeGetDynamic *pDat2, ZBaseGeom *pBaseGeom) {
    if (!(pBaseGeom->m_lControl & pDat2->lGeomConMask)) {
        return false;
    }
    if (pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden)) {
        return false;
    }
    bool b = false;
    if (pBaseGeom->GetBoundTreeType() == pDat2->eGTT) {
        uint32 lNrGeomsInList = pDat2->lNrGeomsInList;
        ZBaseGeom **pGeomList = pDat2->pGeomList;
        if (pGeomList + lNrGeomsInList < pDat2->pGeomListEnd) {
            pGeomList[lNrGeomsInList] = pBaseGeom;
            pDat2->lNrGeomsInList = lNrGeomsInList + 1;
            b = true;
        }
    }
    if (!IsGeomType<ZGROUP>(pBaseGeom)) {
        return b;
    }
    ZBaseGeom *pBaseGeom2 = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->m_pGroupFirst;
    while (pBaseGeom2 != 0) {
        b |= TreeGetDynamicCallBackRecur(pDat2, pBaseGeom2);
        pBaseGeom2 = pBaseGeom2->Next();
    }
    return b;
}

