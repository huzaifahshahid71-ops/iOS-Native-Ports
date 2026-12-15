#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/ztreegroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zlight.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/chunk.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/reftab.h"
#include "engine/collision/octreecompiled.h"
#include "engine/collision/quadtree.h"
#include "engine/collision/treecommon.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/coli.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "openblood/crt.h"

TypeID ZTreeGroup::m_Id = 0;
TypeID ZTreeGroup::m_Mask = 0;
ZFactoryProducer<ZTreeGroup> ZTreeGroup_Producer(0x100020,
    ZGEOMCLASSINFO("ZTreeGroup", sizeof(ZTreeGroup), 0, 0x100020, 0, "ZGROUP",
        ZGeomValidator<ZTreeGroup>::SetTypeIDAndMask, &ZTreeGroup::m_Id, &ZTreeGroup::m_Mask));
ZGEOMCLASSINFO &ZTreeGroup::m_OldClassInfo = ZTreeGroup_Producer.m_Data;

LINKREFTAB *g_pChildTreeGroupsList = 0;

// 0x00196f84: ZTreeGroup::GetDynamicContainer (12 bytes)
void ZTreeGroup::GetDynamicContainer(bool &dynamic_container) {
    dynamic_container = m_bDynamicContainer;
}

// 0x00196f90: ZTreeGroup::SetDynamicContainer (36 bytes)
void ZTreeGroup::SetDynamicContainer(const bool &dynamic_container) {
    MakeDynamicContainer(dynamic_container);
}

// 0x00196fb4: ZTreeGroup::GetStaticContainer (12 bytes)
void ZTreeGroup::GetStaticContainer(bool &static_container) {
    static_container = m_bStaticContainer;
}

// 0x00196fc0: ZTreeGroup::SetStaticContainer (128 bytes)
void ZTreeGroup::SetStaticContainer(const bool &static_container) {
    bool bStatic = false;
    if (IsGeomType<ZROOM>(this) || static_container)
        bStatic = true;
    MakeStaticContainer(bStatic);
}

// 0x00197040: ZTreeGroup::GetPrivate (12 bytes)
void ZTreeGroup::GetPrivate(bool &private_flag) {
    private_flag = m_bPrivate;
}

// 0x0019704c: ZTreeGroup::SetPrivate (36 bytes)
void ZTreeGroup::SetPrivate(const bool &private_flag) {
    MakePrivate(private_flag);
}

// 0x00197070: GeomBoundCubeChk (184 bytes)
bool GeomBoundCubeChk(uint32 lID, SOctreeChk *pDat) {
    SGeomBoundCubeChk *pDat2 = static_cast<SGeomBoundCubeChk *>(pDat);
    ZGeomBuffer *pBuffer = ZGeomBuffer::m_Instance;
    ZBaseGeom *pGeom = pBuffer->GeomRefToBasePtr(lID);
    if (!pGeom)
        return false;
    int32 lOnBits = pDat2->GeomConOn;
    uint32 iGeomColiBits = pGeom->GetColiBits();
    if (((iGeomColiBits | pGeom->m_lControl) & lOnBits) == 0)
        return false;
    if (pGeom->m_lControl & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic | BASEGEOM_Inactive | BASEGEOM_Hidden))
        return false;
    if (pDat2->pGeomList + pDat2->lNrGeomsInList < pDat2->pGeomListEnd) {
        pDat2->pGeomList[pDat2->lNrGeomsInList] = pGeom;
        pDat2->lNrGeomsInList++;
    }
    return true;
}

// 0x00197128: ZTreeGroup::ZTreeGroup (72 bytes)
ZTreeGroup::ZTreeGroup(const char *Name, ZBaseGeom *pBaseGeom) : ZGROUP(Name, pBaseGeom) {
    m_pChildTreeGroupsLists = 0;
    m_pDynamicTree = 0;
    m_bPrivate = false;
    m_bStaticContainer = false;
    m_bDynamicContainer = false;
    InitGlobalBounds();
}

// 0x00197170: ZTreeGroup::ZTreeGroup (72 bytes)

// 0x001971b8: ZTreeGroup::~ZTreeGroup (220 bytes)
ZTreeGroup::~ZTreeGroup() {
    while (m_pGroupFirst) {
        ZBaseGeom *pChild = m_pGroupFirst;
        delete pChild;
    }
    if (m_pBaseGeom->ParentGroup() && !IsPrivate()) {
        if (m_pBaseGeom->ParentGroup()) {
            ZTreeGroup *pParentTree = m_pBaseGeom->ParentGroup()->GetTreeGroup();
            if (pParentTree)
                pParentTree->RemoveChildTreeGroup(this);
        }
    }
    FreeGlobalBounds();
    FreeDynamicTrees();
}

// 0x00197294: ZTreeGroup::~ZTreeGroup (220 bytes)

// 0x00197370: ZTreeGroup::~ZTreeGroup (224 bytes)

// 0x00197450: ZTreeGroup::GetBoundTreeType (8 bytes)
eGlobalTreeType ZTreeGroup::GetBoundTreeType() {
    return GT_TreeGroups;
}

// 0x00197458: ZTreeGroup::CopyData (68 bytes)
void ZTreeGroup::CopyData(const ZGEOM *Source) {
    Source->GetObjectId();
    ZGROUP::CopyData(Source);
}

// 0x0019749c: ZTreeGroup::ClassInit (224 bytes)
void ZTreeGroup::ClassInit() {
    ZGROUP::ClassInit();
    CQuadtree *pTree = GetDynamicTreePtr();
    if (pTree) {
        REFTAB32 Geoms;
        STreeGetAll t;
        t.Geoms = &Geoms;
        pTree->GetEverything(&t);
        RefRun RRun;
        Geoms.RunInitNxtRef(&RRun);
        REF Ref = Geoms.RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(Ref);
            if (pBaseGeom) {
                pBaseGeom->DetachFromDynamicContainer(0);
                pBaseGeom->AttachToDynamicContainer();
            }
            Ref = Geoms.RunNxtRef(&RRun);
        }
    }
}

// 0x0019757c: ZTreeGroup::MakePrivate (360 bytes)
void ZTreeGroup::MakePrivate(bool bPrivate) {
    if (m_bPrivate == bPrivate)
        return;
    if (Parent()) {
        ZTreeGroup *pDynTreeGroup = Parent()->GetDynamicTreeGroup();
        if (pDynTreeGroup) {
            if (bPrivate)
                pDynTreeGroup->DetachDynamicGeoms(BaseGeom());
            else
                pDynTreeGroup->AttachDynamicGeoms(BaseGeom());
        }
        ZTreeGroup *pTreeGroup = Parent()->GetTreeGroup();
        if (pTreeGroup) {
            if (bPrivate) {
                uint32 a;
                pTreeGroup->RemoveChildTreeGroup(this);
                if (m_pChildTreeGroupsLists) {
                    for (a = 0; a != m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups; a++)
                        pTreeGroup->RemoveStaticChildTreeGroup(m_pChildTreeGroupsLists->m_pStaticChildTreeGroups[a]);
                }
            } else {
                uint32 a;
                pTreeGroup->AddChildTreeGroup(this);
                if (m_pChildTreeGroupsLists) {
                    for (a = 0; a != m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups; a++)
                        pTreeGroup->AddStaticChildTreeGroup(m_pChildTreeGroupsLists->m_pStaticChildTreeGroups[a]);
                }
            }
        }
    }
    m_bPrivate = bPrivate;
}

// 0x001976e4: ZTreeGroup::AddChildTreeGroup (128 bytes)
void ZTreeGroup::AddChildTreeGroup(ZTreeGroup *pTreeGroup) {
    if (pTreeGroup->IsStaticContainer())
        AddStaticChildTreeGroup(pTreeGroup);
    if (pTreeGroup->IsDynamicContainer())
        AddDynamicChildTreeGroup(pTreeGroup);
}

// 0x00197764: ZTreeGroup::RemoveChildTreeGroup (128 bytes)
void ZTreeGroup::RemoveChildTreeGroup(ZTreeGroup *pTreeGroup) {
    if (pTreeGroup->IsStaticContainer())
        RemoveStaticChildTreeGroup(pTreeGroup);
    if (pTreeGroup->IsDynamicContainer())
        RemoveDynamicChildTreeGroup(pTreeGroup);
}

// 0x001977e4: ZTreeGroup::AddStaticChildTreeGroup (280 bytes)
void ZTreeGroup::AddStaticChildTreeGroup(ZTreeGroup *pTreeGroup) {
    if (!m_pChildTreeGroupsLists) {
        if (!g_pChildTreeGroupsList)
            g_pChildTreeGroupsList = new LINKREFTAB(1, 0x1a0);
        m_pChildTreeGroupsLists = reinterpret_cast<SChildTreeGroups *>(g_pChildTreeGroupsList->Add(0) - 1);
        memset(m_pChildTreeGroupsLists, 0, sizeof(SChildTreeGroups));
    }
    m_pChildTreeGroupsLists->m_pStaticChildTreeGroups[m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups++] = pTreeGroup;
    if (IsPrivate())
        return;
    if (IsStaticContainer())
        return;
    if (!Parent())
        return;
    ZTreeGroup *pParentTreeGroup = Parent()->GetTreeGroup();
    if (pParentTreeGroup)
        pParentTreeGroup->AddStaticChildTreeGroup(pTreeGroup);
}

// 0x001978fc: ZTreeGroup::RemoveStaticChildTreeGroup (340 bytes)
void ZTreeGroup::RemoveStaticChildTreeGroup(ZTreeGroup *pTreeGroup) {
    uint32 a;
    for (a = 0; a != m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups; a++) {
        if (m_pChildTreeGroupsLists->m_pStaticChildTreeGroups[a] == pTreeGroup)
            break;
    }
    if (--m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups) {
        m_pChildTreeGroupsLists->m_pStaticChildTreeGroups[a] =
            m_pChildTreeGroupsLists->m_pStaticChildTreeGroups[m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups];
    } else if (m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups == 0) {
        g_pChildTreeGroupsList->DelRefPtr(reinterpret_cast<REF *>(m_pChildTreeGroupsLists));
        m_pChildTreeGroupsLists = 0;
        if (g_pChildTreeGroupsList->Count() == 0) {
            delete g_pChildTreeGroupsList;
            g_pChildTreeGroupsList = 0;
        }
    }
    if (IsPrivate())
        return;
    if (IsStaticContainer())
        return;
    if (!Parent())
        return;
    ZTreeGroup *pParentTreeGroup = Parent()->GetTreeGroup();
    if (pParentTreeGroup)
        pParentTreeGroup->RemoveStaticChildTreeGroup(pTreeGroup);
}

// 0x00197a50: ZTreeGroup::GetStaticChildTreeGroupList (36 bytes)
uint16 ZTreeGroup::GetStaticChildTreeGroupList(ZTreeGroup ***list) const {
    *list = 0;
    if (!m_pChildTreeGroupsLists)
        return 0;
    *list = m_pChildTreeGroupsLists->m_pStaticChildTreeGroups;
    return m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups;
}

// 0x00197a74: ZTreeGroup::AddDynamicChildTreeGroup (280 bytes)
void ZTreeGroup::AddDynamicChildTreeGroup(ZTreeGroup *pTreeGroup) {
    if (!m_pChildTreeGroupsLists) {
        if (!g_pChildTreeGroupsList)
            g_pChildTreeGroupsList = new LINKREFTAB(1, 0x1a0);
        m_pChildTreeGroupsLists = reinterpret_cast<SChildTreeGroups *>(g_pChildTreeGroupsList->Add(0) - 1);
        memset(m_pChildTreeGroupsLists, 0, sizeof(SChildTreeGroups));
    }
    m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups[m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups++] = pTreeGroup;
    if (IsPrivate())
        return;
    if (IsDynamicContainer())
        return;
    if (!Parent())
        return;
    ZTreeGroup *pParentTreeGroup = Parent()->GetTreeGroup();
    if (pParentTreeGroup)
        pParentTreeGroup->AddDynamicChildTreeGroup(pTreeGroup);
}

// 0x00197b8c: ZTreeGroup::RemoveDynamicChildTreeGroup (340 bytes)
void ZTreeGroup::RemoveDynamicChildTreeGroup(ZTreeGroup *pTreeGroup) {
    uint32 a;
    for (a = 0; a != m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups; a++) {
        if (m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups[a] == pTreeGroup)
            break;
    }
    if (--m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups) {
        m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups[a] =
            m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups[m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups];
    } else if (m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups == 0) {
        g_pChildTreeGroupsList->DelRefPtr(reinterpret_cast<REF *>(m_pChildTreeGroupsLists));
        m_pChildTreeGroupsLists = 0;
        if (g_pChildTreeGroupsList->Count() == 0) {
            delete g_pChildTreeGroupsList;
            g_pChildTreeGroupsList = 0;
        }
    }
    if (IsPrivate())
        return;
    if (IsDynamicContainer())
        return;
    if (!Parent())
        return;
    ZTreeGroup *pParentTreeGroup = Parent()->GetTreeGroup();
    if (pParentTreeGroup)
        pParentTreeGroup->RemoveDynamicChildTreeGroup(pTreeGroup);
}

// 0x00197ce0: ZTreeGroup::GetDynamicChildTreeGroupList (36 bytes)
uint16 ZTreeGroup::GetDynamicChildTreeGroupList(ZTreeGroup ***list) const {
    *list = 0;
    if (!m_pChildTreeGroupsLists)
        return 0;
    *list = m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups;
    return m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups;
}

// 0x00197d04: CalcColiLort (836 bytes)
bool CalcColiLort(SExtendedImpactInfo *Impact, ZBaseGeom *pDynBaseGeom, const float *vLineStart, const float *vLineDirection, uint32 GeomConMask, ZGEOMCLASSINFO *pGeomClassInfo, bool bBothSides) {
    V3 vLocalLinePos;
    V3 vLocalLineVect;
    V3 vCheckLinePos;
    float fTime;
    vcopy(vLocalLinePos, vLineStart);
    vcopy(vLocalLineVect, vLineDirection);
    pDynBaseGeom->GetLocalPoint(vLocalLinePos);
    pDynBaseGeom->GetLocalVect(vLocalLineVect);
    vsub(vCheckLinePos, vLocalLinePos, pDynBaseGeom->m_vCen);
    if (LineVS_AABB(pDynBaseGeom->m_vSize, vCheckLinePos, vLocalLineVect, &fTime) && fTime < Impact->fPercent) {
        if (IsGeomType<ZGROUP>(pDynBaseGeom)) {
            ZBaseGeom *pBaseGeom = static_cast<ZGROUP *>(pDynBaseGeom->m_pExtraGeom)->m_pGroupFirst;
            bool bDynCollision = false;
            while (pBaseGeom) {
                if (!(pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden)) && (pBaseGeom->m_lControl & BASEGEOM_ColiBits)) {
                    bDynCollision |= CalcColiLort(Impact, pBaseGeom, vLineStart, vLineDirection, GeomConMask, pGeomClassInfo, bBothSides);
                }
                pBaseGeom = pBaseGeom->Next();
            }
            return bDynCollision;
        }
        if (pDynBaseGeom->m_lControl & GeomConMask) {
            if (pGeomClassInfo && !pDynBaseGeom->m_pExtraGeom->GetOldClassInfo()->IsDerivedFrom(pGeomClassInfo)) {
                return false;
            }
            if (IsGeomType<ZLNKOBJ>(pDynBaseGeom)) {
                uint32 boneId = static_cast<ZLNKOBJ *>(pDynBaseGeom->m_pExtraGeom)->CheckLineCollision(&Impact->fPercent, vLocalLinePos, vLocalLineVect);
                if (!boneId) {
                    return false;
                }
                Impact->m_BoneId = boneId;
                vaddscalar(Impact->vPosition, vLocalLinePos, vLocalLineVect, Impact->fPercent);
            } else if (!ZCollisionBase::s_pCollisionBase->CalcLineCollision(Impact, pDynBaseGeom, vLocalLinePos, vLocalLineVect, bBothSides, GeomConMask)) {
                return false;
            }
            Impact->pBaseGeom = pDynBaseGeom;
            Impact->m_HitCache.lIdHi = pDynBaseGeom->GetPrimHandle();
            return true;
        }
    }
    return false;
}

// 0x00198048: ZTreeGroup::ChkLineColi (332 bytes)
bool ZTreeGroup::ChkLineColi(COLI *pColi, eGlobalTreeType eGTT, int32 GeomConMask, int32 lGeomType, bool bCheckStatic, bool bCheckDynamic) const {
    if (!Active())
        return false;
    SExtendedImpactInfo Impact;
    Impact.Reset();
    Impact.fPercent = pColi->t;
    Impact.m_BoneId = 0;
    if (!ZCollisionBase::s_pCollisionBase->CalcLineColi(&Impact, eGTT, pColi->lp, pColi->ln, pColi->m_bBothSides, GeomConMask, bCheckStatic, bCheckDynamic))
        return false;
    pColi->ColiRef = ZGeomBuffer::m_Instance->GeomPtrToRef(Impact.pBaseGeom);
    pColi->t = Impact.fPercent;
    pColi->m_HitCache.lIdLo = Impact.m_HitCache.lIdLo;
    pColi->m_HitCache.lIdHi = Impact.m_HitCache.lIdHi;
    v3copy(pColi->cp, Impact.vPosition);
    pColi->m_iColiMaterialDescId = Impact.m_iColiMaterialDescId;
    pColi->m_BoneId = Impact.m_BoneId;
    v3copy(pColi->vP1, Impact.vP1);
    v3copy(pColi->vP2, Impact.vP2);
    v3copy(pColi->vP3, Impact.vP3);
    return true;
}

// 0x00198194: ZTreeGroup::CheckDynamicLineColi (8 bytes)
bool ZTreeGroup::CheckDynamicLineColi(eGlobalTreeType eGTT, float *vP, float *vD,
    bool bBothSides, int32 GeomConMask, int32 lGeomType) const {
    return false;
}

// 0x0019819c: ZTreeGroup::CalcDynamicLineColiRecur (544 bytes)
bool ZTreeGroup::CalcDynamicLineColiRecur(SExtendedImpactInfo *Impact, eGlobalTreeType eGTT, const V3p vP, const V3p vD, bool bBothSides, int32 GeomConMask, ZGEOMCLASSINFO *pGeomClassInfo) const {
    if (!Active())
        return false;
    CQuadtree *pTree = GetDynamicTreePtr();
    bool bHit = false;
    if (pTree) {
        V3 vLocalP;
        V3 vLocalD;
        v3copy(vLocalP, vP);
        v3copy(vLocalD, vD);
        GetLocalPoint(vLocalP);
        GetLocalVect(vLocalD);
        V3 vEnd;
        vadd(vEnd, vLocalP, vLocalD);
        ZBaseGeom *pGeoms[2048];
        STreeGetRightType t;
        t.pGeomList = pGeoms;
        t.pGeomListEnd = pGeoms + 2048;
        t.lGeomConMask = GeomConMask;
        pTree->CheckLinesegment(&t, vLocalP, vEnd);
        for (uint32 i = 0; i != t.lNrGeomsInList; i++)
            bHit |= CalcColiLort(Impact, pGeoms[i], vP, vD, GeomConMask, pGeomClassInfo, bBothSides);
    }
    if (m_pChildTreeGroupsLists) {
        for (uint32 i = 0; i != m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups; i++)
            bHit |= m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups[i]->CalcDynamicLineColiRecur(Impact, eGTT, vP, vD, bBothSides, GeomConMask, pGeomClassInfo);
    }
    return bHit;
}

// 0x001983bc: ZTreeGroup::CalcDynamicLineColi (360 bytes)
bool ZTreeGroup::CalcDynamicLineColi(SExtendedImpactInfo *Impact, eGlobalTreeType eGTT, const V3p vP, const V3p vD, bool bBothSides, int32 GeomConMask, ZGEOMCLASSINFO *pGeomClassInfo) const {
    if (!Active())
        return false;
    CQuadtree *pTree = GetDynamicTreePtr();
    if (!pTree)
        return false;
    bool bHit = false;
    ZBaseGeom *pGeoms[2048];
    STreeGetRightType t;
    t.pGeomList = pGeoms;
    t.pGeomListEnd = pGeoms + 2048;
    t.lGeomConMask = GeomConMask;
    V3 vEnd;
    vadd(vEnd, vP, vD);
    pTree->CheckLinesegment(&t, vP, vEnd);
    for (uint32 i = 0; i != t.lNrGeomsInList; i++)
        bHit |= CalcColiLort(Impact, pGeoms[i], vP, vD, GeomConMask, pGeomClassInfo, bBothSides);
    return bHit;
}

// 0x00198524: ZTreeGroup::GetDynamicTreePtr (8 bytes)
CQuadtree *ZTreeGroup::GetDynamicTreePtr() const {
    return m_pDynamicTree;
}

// 0x0019852c: RemapGeomIDSave (8 bytes)
// The save-side geometry ID remap is the identity function in this build: the
// recovered body returns its argument unchanged.
uint32 RemapGeomIDSave(uint32 lID) {
    return lID;
}

// 0x00198534: RemapGeomIDLoad (8 bytes)
// The load-side geometry ID remap is the identity function in this build: the
// recovered body returns its argument unchanged.
uint32 RemapGeomIDLoad(uint32 lID) {
    return lID;
}

// 0x0019853c: ZTreeGroup::SaveBoundTrees (508 bytes)
uint32 ZTreeGroup::SaveBoundTrees(CHUNK *pChunk, uint32 lTreeOffset) {
    for (uint32 a = 0; a != GT_SIZE; a++) {
        if (m_pGlobalTrees[a]) {
            int32 lSize;
            void *pOctreeBuffer = m_pGlobalTrees[a]->Compile(lSize);
            ZOctreeCompiled pOctreeCompiled;
            pOctreeCompiled.Init(pOctreeBuffer);
            pOctreeCompiled.RemapObjects(RemapGeomIDSave);
            int32 elSize = lSize;
            pChunk->AddData(&elSize, sizeof(elSize));
            float fScale = m_pGlobalTrees[a]->GetScale();
            V3 vOrigin;
            m_pGlobalTrees[a]->GetOrigin(vOrigin);
            V3 evOrigin;
            v3copy(evOrigin, vOrigin);
            pChunk->AddData(&fScale, sizeof(fScale));
            pChunk->AddData(evOrigin, sizeof(V3));
            uint32 lAlign[] = { 0, 0, 0, 0 };
            pChunk->AddData(lAlign, sizeof(V3));
            pChunk->AddData(pOctreeBuffer, lSize);
            pChunk->AddData(lAlign, (-lSize) & 0xf);
            ::operator delete(pOctreeBuffer);
            lTreeOffset = ((-lSize) & 0xf) + (lTreeOffset + lSize) + 0x20;
        } else {
            uint32 lNothing = 0;
            pChunk->AddData(&lNothing, sizeof(lNothing));
            lTreeOffset += sizeof(lNothing);
            uint32 lAlign[] = { 0, 0, 0, 0 };
            pChunk->AddData(lAlign, sizeof(V3));
            lTreeOffset += sizeof(V3);
        }
    }
    return lTreeOffset;
}

// 0x00198738: ZTreeGroup::LoadBoundTrees (268 bytes)
char *ZTreeGroup::LoadBoundTrees(char *pOctreeBuffer) {
    FreeGlobalBounds();
    for (uint32 a = 0; a != GT_SIZE; a++) {
        uint32 lSize = *reinterpret_cast<const uint32 *>(pOctreeBuffer);
        pOctreeBuffer += sizeof(uint32);
        if (lSize) {
            float fScale = *reinterpret_cast<const float *>(pOctreeBuffer);
            pOctreeBuffer += sizeof(float);
            V3 vOrigin;
            v3copy(vOrigin, reinterpret_cast<const float *>(pOctreeBuffer));
            pOctreeBuffer += 0x18;
            ZOctreeCompiled *pOctree = new ZOctreeCompiled();
            pOctree->Init(pOctreeBuffer);
            pOctree->SetScale(fScale);
            pOctree->SetOrigin(vOrigin);
            m_pGlobalTrees[a] = pOctree;
            pOctreeBuffer += (lSize + 0xf) & ~0xf;
            pOctree->RemapObjects(RemapGeomIDLoad);
        } else {
            m_pGlobalTrees[a] = 0;
            pOctreeBuffer += 0xc;
        }
    }
    return pOctreeBuffer;
}

// 0x00198844: ZTreeGroup::MakeStaticContainer (384 bytes)
void ZTreeGroup::MakeStaticContainer(bool bStaticContainer) {
    if (m_bStaticContainer == bStaticContainer)
        return;
    if (bStaticContainer) {
        m_bStaticContainer = true;
        if (IsPrivate())
            return;
        if (!Parent())
            return;
        ZTreeGroup *pTreeGroup = Parent()->GetTreeGroup();
        if (!pTreeGroup)
            return;
        pTreeGroup->AddStaticChildTreeGroup(this);
        if (m_pChildTreeGroupsLists) {
            for (uint32 a = 0; a != m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups; a++)
                pTreeGroup->RemoveStaticChildTreeGroup(m_pChildTreeGroupsLists->m_pStaticChildTreeGroups[a]);
        }
    } else {
        FreeGlobalBounds();
        m_bStaticContainer = false;
        if (IsPrivate())
            return;
        if (!Parent())
            return;
        ZTreeGroup *pTreeGroup = Parent()->GetTreeGroup();
        if (!pTreeGroup)
            return;
        pTreeGroup->RemoveStaticChildTreeGroup(this);
        if (m_pChildTreeGroupsLists) {
            for (uint32 a = 0; a != m_pChildTreeGroupsLists->m_iNrStaticChildTreeGroups; a++)
                pTreeGroup->AddStaticChildTreeGroup(m_pChildTreeGroupsLists->m_pStaticChildTreeGroups[a]);
        }
    }
}

// 0x001989c4: ZTreeGroup::MakeDynamicContainer (404 bytes)
void ZTreeGroup::MakeDynamicContainer(bool bDynamicContainer) {
    if (this != g_pEngineData->m_pRoot)
        return;
    if (m_bDynamicContainer == bDynamicContainer)
        return;
    if (bDynamicContainer) {
        m_bDynamicContainer = true;
        if (IsPrivate())
            return;
        if (!Parent())
            return;
        ZTreeGroup *pTreeGroup = Parent()->GetTreeGroup();
        if (!pTreeGroup)
            return;
        pTreeGroup->AddDynamicChildTreeGroup(this);
        if (m_pChildTreeGroupsLists) {
            for (uint32 a = 0; a != m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups; a++)
                pTreeGroup->RemoveDynamicChildTreeGroup(m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups[a]);
        }
    } else {
        m_bDynamicContainer = false;
        FreeDynamicTrees();
        if (IsPrivate())
            return;
        if (!Parent())
            return;
        ZTreeGroup *pTreeGroup = Parent()->GetTreeGroup();
        if (!pTreeGroup)
            return;
        pTreeGroup->RemoveDynamicChildTreeGroup(this);
        if (m_pChildTreeGroupsLists) {
            for (uint32 a = 0; a != m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups; a++)
                pTreeGroup->AddDynamicChildTreeGroup(m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups[a]);
        }
    }
}

// 0x00198b58: ZTreeGroup::IsStaticContainer (8 bytes)
bool ZTreeGroup::IsStaticContainer() const {
    return m_bStaticContainer;
}

// 0x00198b60: ZTreeGroup::IsDynamicContainer (8 bytes)
bool ZTreeGroup::IsDynamicContainer() const {
    return m_bDynamicContainer;
}

// 0x00198b68: ZTreeGroup::IsPrivate (8 bytes)
bool ZTreeGroup::IsPrivate() const {
    return m_bPrivate;
}

// 0x00198b70: ZTreeGroup::CreateDynamicTrees (288 bytes)
void ZTreeGroup::CreateDynamicTrees() {
    m_pDynamicTree = new CQuadtree(0x2800);
    V3 vCen;
    float fMaxSize = GetOriginAndSize(vCen);
    if (this == g_pEngineData->m_pRoot) {
        if (fMaxSize < 5000.0f)
            fMaxSize = 5000.0f;
    } else {
        if (fMaxSize < 1000.0f)
            fMaxSize = 1000.0f;
    }
    float fScale = 32000.0f / fMaxSize;
    m_pDynamicTree->SetOrigin(vCen);
    m_pDynamicTree->SetScale(fScale);
    AttachDynamicGeoms(BaseGeom());
    if (m_pChildTreeGroupsLists) {
        for (uint32 i = 0; i != m_pChildTreeGroupsLists->m_iNrDynamicChildTreeGroups; i++)
            m_pChildTreeGroupsLists->m_pDynamicChildTreeGroups[i]->CreateDynamicTrees();
    }
}

// 0x00198c90: ZTreeGroup::AddDynamicGeom (284 bytes)
CQuadtreeObj *ZTreeGroup::AddDynamicGeom(ZBaseGeom *pDynBaseGeom) {
    CQuadtree *pTree = GetDynamicTreePtr();
    if (!pTree)
        return 0;
    V3 vCen;
    V3 vSize;
    M33 m;
    V3 vMin;
    V3 vMax;
    mreset(m);
    pDynBaseGeom->GetCen(vCen);
    pDynBaseGeom->GetRootMatPos(m, vCen);
    pDynBaseGeom->GetSize(vSize);
    GetLocalMatPos(m, vCen);
    TransformBox(m, vSize);
    vsub(vMin, vCen, vSize);
    vadd(vMax, vCen, vSize);
    return pTree->AddMinMax(vMin, vMax, ZGeomBuffer::Instance().GeomPtrToRef(pDynBaseGeom));
}

// 0x00198dac: ZTreeGroup::MoveDynamicGeom (268 bytes)
void ZTreeGroup::MoveDynamicGeom(ZBaseGeom *pDynBaseGeom) {
    if (!pDynBaseGeom->m_pDynId)
        return;
    CQuadtree *pTree = GetDynamicTreePtr();
    V3 vCen;
    V3 vSize;
    M33 m;
    V3 vMin;
    V3 vMax;
    mreset(m);
    pDynBaseGeom->GetCen(vCen);
    pDynBaseGeom->GetRootMatPos(m, vCen);
    pDynBaseGeom->GetSize(vSize);
    GetLocalMatPos(m, vCen);
    TransformBox(m, vSize);
    vsub(vMin, vCen, vSize);
    vadd(vMax, vCen, vSize);
    pTree->Move(pDynBaseGeom->m_pDynId, vMin, vMax);
}

// 0x00198eb8: ZTreeGroup::RemoveDynamicGeom (80 bytes)
void ZTreeGroup::RemoveDynamicGeom(ZBaseGeom *pBaseGeom) {
    if (pBaseGeom->m_pDynId)
        GetDynamicTreePtr()->Delete(pBaseGeom->m_pDynId);
}

// 0x00198f08: ZTreeGroup::GetStaticGeomsInBound (588 bytes)
uint32 ZTreeGroup::GetStaticGeomsInBound(ZBaseGeom **pGeomList, ZBaseGeom **pGeomListEnd, eGlobalTreeType eGTT, const float *mMat, const float *vCen, const float *vSize, uint32 lGeomConMask, bool bExact) const {
    ZOctree *pOctree = GetGlobalTreePtr(eGTT);
    if (!pOctree)
        return 0;
    SGeomBoundCubeChk chk;
    chk.pChkFunc = GeomBoundCubeChk;
    chk.GeomConOn = lGeomConMask;
    chk.pGeomList = pGeomList;
    chk.pGeomListEnd = pGeomListEnd;
    chk.lNrGeomsInList = 0;
    V3 vBoxSize;
    v3copy(vBoxSize, vSize);
    TransformBox(mMat, vBoxSize);
    V3 vMin;
    V3 vMax;
    vsub(vMin, vCen, vBoxSize);
    vadd(vMax, vCen, vBoxSize);
    pOctree->CheckCube(&chk, vMin, vMax);
    if (bExact && chk.lNrGeomsInList) {
        V3 vBoxCen;
        v3copy(vBoxCen, vCen);
        M33 mBoxMat;
        mcpy(mBoxMat, mMat);
        GetRootMatPos(mBoxMat, vBoxCen);
        uint32 lNrGeoms = chk.lNrGeomsInList;
        for (uint32 a = 0; a != lNrGeoms; a++) {
            ZBaseGeom *pGeom = pGeomList[a];
            V3 vGeomCen;
            M33 mGeomMat;
            pGeom->GetCen(vGeomCen);
            mreset(mGeomMat);
            pGeom->GetRootMatPos(mGeomMat, vGeomCen);
            if (!rectBoxColi(mBoxMat, vBoxCen, vSize, mGeomMat, vGeomCen, pGeom->Size())) {
                pGeomList[a] = pGeomList[lNrGeoms - 1];
                a--;
                lNrGeoms--;
            }
        }
        chk.lNrGeomsInList = lNrGeoms;
    }
    return chk.lNrGeomsInList;
}

// 0x00199154: ZTreeGroup::InitGlobalBounds (44 bytes)
void ZTreeGroup::InitGlobalBounds() {
    int i = 0;
    while (i != GT_SIZE) {
        m_pGlobalTrees[i] = 0;
        i++;
    }
}

// 0x00199180: ZTreeGroup::FreeGlobalBounds (116 bytes)
void ZTreeGroup::FreeGlobalBounds() {
    for (long long i = 0; i != GT_SIZE; i++) {
        if (m_pGlobalTrees[i]) {
            delete m_pGlobalTrees[i];
            m_pGlobalTrees[i] = 0;
        }
    }
}

// 0x001991f4: ZTreeGroup::FreeDynamicTrees (72 bytes)
void ZTreeGroup::FreeDynamicTrees() {
    if (m_pDynamicTree) {
        delete m_pDynamicTree;
        m_pDynamicTree = 0;
    }
}

// 0x0019923c: ZTreeGroup::GetOriginAndSize (928 bytes)
float ZTreeGroup::GetOriginAndSize(V3p vCen) {
    V3 vSize;
    V3 vMin;
    V3 vMax;
    GetCen(vCen);
    GetSize(vSize);
    vsub(vMin, vCen, vSize);
    vadd(vMax, vCen, vSize);
    ZBaseGeom *pBaseGeom = BaseGeom();
    V3 vC;
    V3 vS;
    M33 mM;
    while (pBaseGeom) {
        if (IsGeomType<ZLIGHT>(pBaseGeom)) {
            pBaseGeom->GetCen(vC);
            pBaseGeom->GetSize(vS);
            mreset(mM);
            pBaseGeom->GetRootMatPos(mM, vC);
            GetLocalMatPos(mM, vC);
            TransformBox(mM, vS);
            V3 vMin2;
            V3 vMax2;
            vsub(vMin2, vC, vS);
            vadd(vMax2, vC, vS);
            vmin(vMin, vMin2);
            vmax(vMax, vMax2);
        }
        if (pBaseGeom->m_lControl & BASEGEOM_Bit19) {
            pBaseGeom->GetCen(vC);
            pBaseGeom->GetSize(vS);
            mreset(mM);
            pBaseGeom->GetRootMatPos(mM, vC);
            if (pBaseGeom->m_pExtraGeom)
                pBaseGeom->m_pExtraGeom->ExpandBounds(mM, vC, vS, 0);
            GetLocalMatPos(mM, vC);
            TransformBox(mM, vS);
            V3 vMin2;
            V3 vMax2;
            vsub(vMin2, vC, vS);
            vadd(vMax2, vC, vS);
            vmin(vMin, vMin2);
            vmax(vMax, vMax2);
        }
        RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom));
    }
    V3 v = { 0.1f, 0.1f, 0.1f };
    vsub(vMin, vMin, v);
    vadd(vMax, vMax, v);
    vsub(vSize, vMax, vMin);
    vscalar(vSize, 0.5f);
    float fMaxSize = vSize[1] > vSize[0] ? vSize[1] : vSize[0];
    if (fMaxSize < vSize[2])
        fMaxSize = vSize[2];
    vadd(vCen, vMin, vSize);
    return fMaxSize;
}

// 0x001995dc: ZTreeGroup::RemoveGlobalBound (52 bytes)
void ZTreeGroup::RemoveGlobalBound(eGlobalTreeType type, ZBaseGeom *, COctreeObj *pObject) {
    m_pGlobalTrees[type]->Delete(pObject, false);
}

// 0x00199610: ZTreeGroup::MoveGlobalBound (56 bytes)
void ZTreeGroup::MoveGlobalBound(eGlobalTreeType type, ZBaseGeom *, COctreeObj *pObject, float *vMin, float *vMax) {
    m_pGlobalTrees[type]->Move(pObject, vMin, vMax);
}

// 0x00199648: ZTreeGroup::GetGlobalTreePtr (16 bytes)
ZOctree *ZTreeGroup::GetGlobalTreePtr(eGlobalTreeType type) const {
    return m_pGlobalTrees[type];
}

// 0x00199658: ZTreeGroup::AttachDynamicGeoms (400 bytes)
void ZTreeGroup::AttachDynamicGeoms(ZBaseGeom *pBaseGeom) {
    if (IsGeomType<ZGROUP>(pBaseGeom)) {
        ZTreeGroup *pTreeGroup = static_cast<ZTreeGroup *>(pBaseGeom->m_pExtraGeom);
        if (IsGeomType<ZTreeGroup>(pBaseGeom)) {
            if (pTreeGroup->IsPrivate())
                return;
            if (pTreeGroup->IsDynamicContainer() && pBaseGeom != BaseGeom())
                return;
        }
        for (ZBaseGeom *pBaseGeom1 = pTreeGroup->m_pGroupFirst; pBaseGeom1; pBaseGeom1 = pBaseGeom1->Next())
            AttachDynamicGeoms(pBaseGeom1);
    }
    if (pBaseGeom == BaseGeom())
        return;
    if (!(pBaseGeom->m_lControl & BASEGEOM_Dynamic))
        return;
    if (pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden | BASEGEOM_OwnerDraw))
        return;
    pBaseGeom->AttachToDynamicContainer();
}

// 0x001997e8: ZTreeGroup::DetachDynamicGeoms (388 bytes)
void ZTreeGroup::DetachDynamicGeoms(ZBaseGeom *pBaseGeom) {
    if (IsGeomType<ZGROUP>(pBaseGeom)) {
        ZTreeGroup *pTreeGroup = static_cast<ZTreeGroup *>(pBaseGeom->m_pExtraGeom);
        if (IsGeomType<ZTreeGroup>(pBaseGeom)) {
            if (pTreeGroup->IsPrivate())
                return;
            if (pTreeGroup->IsDynamicContainer() && pBaseGeom != BaseGeom())
                return;
        }
        for (ZBaseGeom *pBaseGeom1 = pTreeGroup->m_pGroupFirst; pBaseGeom1; pBaseGeom1 = pBaseGeom1->Next())
            DetachDynamicGeoms(pBaseGeom1);
    }
    if (pBaseGeom != BaseGeom() && (pBaseGeom->m_lControl & BASEGEOM_Dynamic))
        pBaseGeom->DetachFromDynamicContainer(0);
}

// 0x0019996c: ZTreeGroup::AttachTreeGroupChilds (340 bytes)
void ZTreeGroup::AttachTreeGroupChilds(ZBaseGeom *pBaseGeom) {
    if (!IsGeomType<ZGROUP>(pBaseGeom))
        return;
    ZTreeGroup *pTreeGroup = GetTreeGroup();
    if (!pTreeGroup)
        return;
    if (IsGeomType<ZTreeGroup>(pBaseGeom)) {
        ZTreeGroup *pChildTreeGroup = static_cast<ZTreeGroup *>(pBaseGeom->m_pExtraGeom);
        if (!pChildTreeGroup->IsPrivate())
            pTreeGroup->AddChildTreeGroup(pChildTreeGroup);
        return;
    }
    for (ZBaseGeom *pBaseGeom1 = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->m_pGroupFirst; ForGroupsCheck(pBaseGeom1); pBaseGeom1 = pBaseGeom1->Next())
        AttachTreeGroupChilds(pBaseGeom1);
}

// 0x00199ac0: ZTreeGroup::DetachTreeGroupChilds (340 bytes)
void ZTreeGroup::DetachTreeGroupChilds(ZBaseGeom *pBaseGeom) {
    if (!IsGeomType<ZGROUP>(pBaseGeom))
        return;
    ZTreeGroup *pTreeGroup = GetTreeGroup();
    if (!pTreeGroup)
        return;
    if (IsGeomType<ZTreeGroup>(pBaseGeom)) {
        ZTreeGroup *pChildTreeGroup = static_cast<ZTreeGroup *>(pBaseGeom->m_pExtraGeom);
        if (!pChildTreeGroup->IsPrivate())
            pTreeGroup->RemoveChildTreeGroup(pChildTreeGroup);
        return;
    }
    for (ZBaseGeom *pBaseGeom1 = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->m_pGroupFirst; ForGroupsCheck(pBaseGeom1); pBaseGeom1 = pBaseGeom1->Next())
        DetachTreeGroupChilds(pBaseGeom1);
}

// 0x00199c14: ZTreeGroup::AddZGEOMBoxLst (332 bytes)
void ZTreeGroup::AddZGEOMBoxLst(eGlobalTreeType eGTT, REFTAB *pGeomRefTab, const float *Mat1, const float *Cen1, const float *Size1, int32 GeomConMask, int32 lGeomType, bool bCheckDynamic) const {
    M33 mMat2;
    V3 vCen2;
    ZBaseGeom *GeomList[2048];
    uint32 Nr = pGeomRefTab->Count();
    mcpy(mMat2, Mat1);
    v3copy(vCen2, Cen1);
    GetRootMatPos(mMat2, vCen2);
    Nr = ZCollisionBase::s_pCollisionBase->GetGeomsInBox(GeomList, GeomList + 2048, eGTT, mMat2, vCen2, Size1, GeomConMask, true, bCheckDynamic, true);
    for (uint32 i = 0; i != Nr; i++)
        pGeomRefTab->Add(ZGeomBuffer::m_Instance->GeomPtrToRef(GeomList[i]));
}

// 0x00199d60: __static_initialization_and_destruction_0 (340 bytes)

// 0x00199eb4: global constructors keyed to ZTreeGroup::m_Id (28 bytes)

// 0x00199ed0: global destructors keyed to ZTreeGroup::m_Id (28 bytes)

// 0x004423a8: ZTreeGroup::GetProperties (12 bytes)
const ZPropertyInfo &ZTreeGroup::GetProperties() const {
    return Info;
}

// 0x004423b4: ZTreeGroup::GetObjectId (12 bytes)
TypeID ZTreeGroup::GetObjectId() const {
    return m_Id;
}

// 0x004423c0: ZTreeGroup::GetObjectIdAndMask (28 bytes)
void ZTreeGroup::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004423dc: ZTreeGroup::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZTreeGroup::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004423e8: ZGeomValidator<ZTreeGroup>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZTreeGroup>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004423fc: ZFactoryProducer<ZTreeGroup>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZTreeGroup>::Create(ZGEOMCLASSINFO &);

// 0x00442444: znew_placement<ZTreeGroup, char const*, ZBaseGeom*> (48 bytes)
template ZTreeGroup *znew_placement<ZTreeGroup, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

