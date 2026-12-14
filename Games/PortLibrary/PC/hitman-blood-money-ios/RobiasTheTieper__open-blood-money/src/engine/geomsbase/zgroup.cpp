#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/reftab.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/abs.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zbound.h"
#include "engine/geomsbase/zlight.h"
#include "engine/drawing/renderbase.h"
#include "engine/serializerlib/serializerstream.h"
#include "common/zstl/zstlstring.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zstring.h"
#include "engine/system/sysinterface.h"

TypeID ZEditorGroup::m_Id = 0;
TypeID ZEditorGroup::m_Mask = 0;
ZFactoryProducer<ZEditorGroup> ZEditorGroup_Producer(0x10002b,
    ZGEOMCLASSINFO("ZEditorGroup", sizeof(ZEditorGroup), 0, 0x10002b, 0, "ZGROUP",
        ZGeomValidator<ZEditorGroup>::SetTypeIDAndMask, &ZEditorGroup::m_Id, &ZEditorGroup::m_Mask));
ZGEOMCLASSINFO &ZEditorGroup::m_OldClassInfo = ZEditorGroup_Producer.m_Data;
TypeID ZGROUP::m_Id = 0;
TypeID ZGROUP::m_Mask = 0;
ZFactoryProducer<ZGROUP> ZGROUP_Producer(0x100001,
    ZGEOMCLASSINFO("ZGROUP", sizeof(ZGROUP), 0, 0x100001, 0, "ZGEOM",
        ZGeomValidator<ZGROUP>::SetTypeIDAndMask, &ZGROUP::m_Id, &ZGROUP::m_Mask));
ZGEOMCLASSINFO &ZGROUP::m_OldClassInfo = ZGROUP_Producer.m_Data;

V1 DistanceBoxAndPoint(const float *p0, const float *s0);

// 0x0017fe20: ZEditorGroup::ZEditorGroup (48 bytes)
ZEditorGroup::ZEditorGroup(const char *Name, ZBaseGeom *pBaseGeom) : ZGROUP(Name, pBaseGeom) {
}

// 0x0017fe50: ZGROUP::GetLightShinesIn (16 bytes)
void ZGROUP::GetLightShinesIn(bool &flag) {
    flag = (m_lGroupCon & GROUP_CONTROL_LIGHT_SHINES_IN) != 0;
}

// 0x0017fe60: ZGROUP::SetLightShinesIn (52 bytes)

void ZGROUP::SetLightShinesIn(const bool &flag) {
    if (flag) {
        m_lGroupCon |= GROUP_CONTROL_LIGHT_SHINES_IN;
    } else {
        m_lGroupCon &= ~GROUP_CONTROL_LIGHT_SHINES_IN;
    }
}

// 0x0017fe94: ZGROUP::GetLightShinesOut (20 bytes)
void ZGROUP::GetLightShinesOut(bool &flag) {
    flag = (m_lGroupCon & GROUP_CONTROL_LIGHT_SHINES_OUT) != 0;
}

// 0x0017fea8: ZGROUP::SetLightShinesOut (52 bytes)

void ZGROUP::SetLightShinesOut(const bool &flag) {
    if (flag) {
        m_lGroupCon |= GROUP_CONTROL_LIGHT_SHINES_OUT;
    } else {
        m_lGroupCon &= ~GROUP_CONTROL_LIGHT_SHINES_OUT;
    }
}

// 0x0017fedc: ZGROUP::ZGROUP (116 bytes)
ZGROUP::ZGROUP(const char *Name, ZBaseGeom *pBaseGeom) : ZGEOM(Name, pBaseGeom) {
    m_OverRideNearFar[0] = 0;
    m_OverRideNearFar[1] = 0;
    m_fPFResMultiplier = 1.0f;
    m_pZBounds = 0;
    float *vSize = m_vSizeInsideCheck;
    vSize[0] = 0;
    vSize[1] = 0;
    vSize[2] = 0;
    m_lGroupCon = GROUP_CONTROL_LIGHT_SHINES_IN | GROUP_CONTROL_LIGHT_SHINES_OUT;
    float *vCen = m_vCenInsideCheck;
    vCen[0] = 0;
    vCen[1] = 0;
    vCen[2] = 0;
}

// 0x0017ffc4: ZGROUP::~ZGROUP (148 bytes)
ZGROUP::~ZGROUP() {
    while (m_pGroupFirst) {
        ZBaseGeom *pChild = m_pGroupFirst;
        delete pChild;
    }
    if (m_pZBounds) {
        delete m_pZBounds;
        m_pZBounds = 0;
    }
}

// 0x00180184: ZGROUP::LoadSave (960 bytes)
void ZGROUP::LoadSave(ISerializerStream &stream, const bool saving) {
    if (saving) {
        uint32 nr_of_geoms = 0;
        ZBaseGeom *base_geom;
        for (base_geom = m_pGroupFirst; base_geom; base_geom = base_geom->Next())
            nr_of_geoms++;
        stream.ExchangeContainer("REFs", nr_of_geoms);
        REF refs[nr_of_geoms];
        uint32 i = 0;
        for (base_geom = m_pGroupFirst; base_geom; base_geom = base_geom->Next())
            refs[i++] = ZGeomBuffer::m_Instance->GeomPtrToRef(base_geom);
        stream.ExchangeArray<REF>("REFs", refs, nr_of_geoms);
        ZGEOM::LoadSave(stream, saving);
        for (base_geom = m_pGroupFirst; base_geom; base_geom = base_geom->Next()) {
            ZGEOM *pGeom = base_geom->m_pExtraGeom;
            stream.Exchange(pGeom->Name(), *pGeom);
        }
    } else {
        uint32 nr_of_geoms = 0;
        stream.ExchangeContainer("REFs", nr_of_geoms);
        REF refs[nr_of_geoms];
        stream.ExchangeArray<REF>("REFs", refs, nr_of_geoms);
        {
            uint32 NumberOfOldGeoms = 0;
            ZBaseGeom *pOldGeom;
            for (pOldGeom = m_pGroupFirst; pOldGeom; pOldGeom = pOldGeom->Next())
                NumberOfOldGeoms++;
            ZBaseGeom *OldGeoms[NumberOfOldGeoms];
            NumberOfOldGeoms = 0;
            for (pOldGeom = m_pGroupFirst; pOldGeom; pOldGeom = pOldGeom->Next()) {
                REF OldGeomRef = ZGeomBuffer::m_Instance->GeomPtrToRef(pOldGeom);
                for (uint32 c = 0; c < nr_of_geoms; c++) {
                    if (refs[c] == OldGeomRef) {
                        OldGeomRef = 0;
                        break;
                    }
                }
                if (OldGeomRef)
                    OldGeoms[NumberOfOldGeoms++] = pOldGeom;
            }
            for (uint32 i = 0; i < NumberOfOldGeoms; i++)
                DetachGeom(OldGeoms[i], false);
        }
        ZGEOM::LoadSave(stream, saving);
        for (uint32 i = 0; i < nr_of_geoms; i++) {
            ZBaseGeom *pCurrentGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(refs[i]);
            if (pCurrentGeom->Parent() != BaseGeom()) {
                if ((pCurrentGeom->m_lControl & BASEGEOM_Dynamic) && (BaseGeom()->m_lControl & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic)))
                    pCurrentGeom->SetControl(0, BASEGEOM_Dynamic);
                AttachGeom(pCurrentGeom, true);
            }
            ZGEOM *pGeom = pCurrentGeom->m_pExtraGeom;
            stream.Exchange(pCurrentGeom->Name(), *pGeom);
        }
    }
}

// 0x00180544: ZGROUP::PreSaveGame (84 bytes)
void ZGROUP::PreSaveGame() {
    ZGEOM::PreSaveGame();
    for (ZBaseGeom *pChild = m_pGroupFirst; pChild; pChild = pChild->Next())
        pChild->m_pExtraGeom->PreSaveGame();
}

// 0x00180598: ZGROUP::SendCommandRecursive (140 bytes)
void ZGROUP::SendCommandRecursive(ZMSG msg, void *pData, ZGEOM *pCaller) {
    ZGEOM::SendCommandRecursive(msg, pData, pCaller);
    for (ZBaseGeom *pChild = m_pGroupFirst; pChild; pChild = pChild->Next()) {
        if (pChild->m_pExtraGeom)
            pChild->m_pExtraGeom->SendCommandRecursive(msg, pData, pCaller);
    }
}

// 0x00180624: ZGROUP::MakeActiveRecursive (84 bytes)
void ZGROUP::MakeActiveRecursive() {
    const ZBaseGeom *pBaseGeom = m_pBaseGeom;
    while (pBaseGeom) {
        const_cast<ZBaseGeom *>(pBaseGeom)->MakeActive();
        RecurGetNext(&pBaseGeom);
    }
}

// 0x00180678: ZGROUP::SetOverRideNearFar (68 bytes)
void ZGROUP::SetOverRideNearFar(float *NearFar) {
    m_OverRideNearFar[0] = NearFar[0];
    m_OverRideNearFar[1] = NearFar[1];
    if (m_OverRideNearFar[0] == 0.0f && m_OverRideNearFar[1] == 0.0f) {
        m_lGroupCon &= ~GROUP_CONTROL_OVERRIDE_NEAR_FAR;
    } else {
        m_lGroupCon |= GROUP_CONTROL_OVERRIDE_NEAR_FAR;
    }
}

// 0x001806bc: ZGROUP::GetPFResMultiplier (8 bytes)
float ZGROUP::GetPFResMultiplier() const {
    return m_fPFResMultiplier;
}

// 0x001806c4: ZGROUP::LinkBound (152 bytes)
void ZGROUP::LinkBound(REF BoundRef) {
    if (!m_pZBounds)
        m_pZBounds = new REFTAB(32, 0);
    else if (m_pZBounds->Exists(BoundRef))
        return;
    m_pZBounds->Add(BoundRef);
}

// 0x0018075c: ZGROUP::RemoveBound (120 bytes)
void ZGROUP::RemoveBound(REF BoundRef) {
    if (m_pZBounds) {
        m_pZBounds->Remove(BoundRef);
        if (!m_pZBounds->Count()) {
            delete m_pZBounds;
            m_pZBounds = 0;
        }
    }
}

// 0x001807d4: ZGROUP::GetAmbientSettings (8 bytes)
bool ZGROUP::GetAmbientSettings(const float *p0, float *AmbientDir, float *AmbientLowColor, float *AmbientHiColor) const {
    return false;
}

// 0x001807dc: ZGROUP::CheckBoxInside (392 bytes)
bool ZGROUP::CheckBoxInside(const float *m0, const float *p0, const float *s0) const {
    M33 m1;
    mreset(m1);
    if (!rectBoxColi(m1, m_vCenInsideCheck, m_vSizeInsideCheck, m0, p0, s0))
        return false;
    if (!m_pZBounds)
        return true;
    RefRun RRun;
    m_pZBounds->RunInitNxtRef(&RRun);
    REF Ref = m_pZBounds->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
        if (pGeom) {
            V3 p1;
            vsub(p1, p0, pGeom->BaseGeom()->m_vPos);
            vmtmul(p1, pGeom->BaseGeom()->m_mMat);
            mmtmul(m1, m0, pGeom->BaseGeom()->m_mMat);
            if (pGeom->CheckBoxInside(m1, p1, s0))
                return true;
        } else {
            m_pZBounds->RunDelRef(&RRun);
        }
        Ref = m_pZBounds->RunNxtRef(&RRun);
    }
    return false;
}

// 0x00180964: ZGROUP::CheckPointInside (436 bytes)
bool ZGROUP::CheckPointInside(const float *p0, float fDotDist) const {
    V3 v0;
    vsub(v0, m_vCenInsideCheck, p0);
    if (ZAbs(v0[0]) > m_vSizeInsideCheck[0] - fDotDist || ZAbs(v0[1]) > m_vSizeInsideCheck[1] - fDotDist || ZAbs(v0[2]) > m_vSizeInsideCheck[2] - fDotDist)
        return false;
    if (!m_pZBounds)
        return true;
    RefRun RRun;
    m_pZBounds->RunInitNxtRef(&RRun);
    REF Ref = m_pZBounds->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
        if (pGeom) {
            vsub(v0, p0, pGeom->BaseGeom()->m_vPos);
            vmtmul(v0, pGeom->BaseGeom()->m_mMat);
            if (pGeom->CheckPointInside(v0, fDotDist))
                return true;
        } else {
            m_pZBounds->RunDelRef(&RRun);
        }
        Ref = m_pZBounds->RunNxtRef(&RRun);
    }
    return false;
}

// 0x00180b18: ZGROUP::GetPointInsideDistance (392 bytes)
V1 ZGROUP::GetPointInsideDistance(const float *p0) {
    V3 v0;
    if (!m_pZBounds) {
        vsub(v0, m_vCenInsideCheck, p0);
        return DistanceBoxAndPoint(v0, m_vSizeInsideCheck);
    }
    V1 fLowestDistance = 1e38f;
    RefRun RRun;
    m_pZBounds->RunInitNxtRef(&RRun);
    REF Ref = m_pZBounds->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
        if (pGeom) {
            V3 v0;
            V1 fDistance;
            vsub(v0, p0, pGeom->BaseGeom()->m_vPos);
            vmtmul(v0, pGeom->BaseGeom()->m_mMat);
            fDistance = pGeom->GetPointInsideDistance(v0);
            if (fDistance < fLowestDistance)
                fLowestDistance = fDistance;
        } else {
            m_pZBounds->RunDelRef(&RRun);
        }
        Ref = m_pZBounds->RunNxtRef(&RRun);
    }
    return fLowestDistance;
}

// 0x00180ca0: ZGROUP::DoInit (300 bytes)
bool ZGROUP::DoInit() {
    if (!ZGEOM::DoInit())
        return false;
    uint32 NumberOfChildren = 0;
    ZBaseGeom *pBaseGeom;
    for (pBaseGeom = m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next())
        NumberOfChildren++;
    REF Geoms[NumberOfChildren];
    uint32 i = 0;
    for (pBaseGeom = m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next())
        Geoms[i++] = ZGeomBuffer::Instance().GeomPtrToRef(pBaseGeom);
    for (uint32 c = NumberOfChildren - 1; c != static_cast<uint32>(-1); c--) {
        pBaseGeom = ZGeomBuffer::Instance().GeomRefToBasePtr(Geoms[c]);
        if (pBaseGeom)
            pBaseGeom->DoInit();
    }
    return true;
}

// 0x00180dcc: ZGROUP::ClassInit (20 bytes)
void ZGROUP::ClassInit() {
    ZGEOM::ClassInit();
}

// 0x00180de0: ZGROUP::CopyData (68 bytes)
void ZGROUP::CopyData(const ZGEOM *Source) {
    const ZGROUP *sourceGroup = static_cast<const ZGROUP *>(Source);
    m_lGroupCon &= GROUP_CONTROL_KEEP_ON_COPY;
    v2copy(m_OverRideNearFar, sourceGroup->m_OverRideNearFar);
    m_lGroupCon |= sourceGroup->m_lGroupCon & ~GROUP_CONTROL_KEEP_ON_COPY;
    ZGEOM::CopyData(Source);
}

// 0x00180e24: ZGROUP::Duplicate (164 bytes)
ZGEOM *ZGROUP::Duplicate(ZGROUP *DestGroup, const char *DupName, bool Recursive) {
    ZGEOM *pDuplicate = ZGEOM::Duplicate(DestGroup, DupName, false);
    if (Recursive && pDuplicate) {
        for (ZBaseGeom *pChild = m_pGroupFirst; pChild; pChild = pChild->Next()) {
            ZGEOM *pChildGeom = pChild->m_pExtraGeom;
            if (pChildGeom)
                pChildGeom->Duplicate(static_cast<ZGROUP *>(pDuplicate), pChildGeom->Name(), true);
        }
    }
    return pDuplicate;
}

// 0x00180ec8: ZGROUP::DuplicateInit (148 bytes)
ZGEOM *ZGROUP::DuplicateInit(ZGROUP *DestGroup, const float *m0, const float *p0, const char *DupName, bool Recursive) {
    ZGEOM *pDuplicate = Duplicate(DestGroup, DupName, Recursive);
    if (!pDuplicate)
        return 0;
    if (m0 && p0)
        pDuplicate->SetMatPos(m0, p0);
    if (!pDuplicate->DoInit())
        pDuplicate = 0;
    return pDuplicate;
}

// 0x00180f5c: ZGROUP::DuplicateToResource (184 bytes)
ZGEOM *ZGROUP::DuplicateToResource(ZGROUP *DestGroup, uint32 lGeomResourceId, const char *DupName, bool Recursive) {
    ZGROUP *pDuplicate = static_cast<ZGROUP *>(ZGEOM::DuplicateToResource(DestGroup, lGeomResourceId, DupName, false));
    if (Recursive && pDuplicate) {
        for (ZBaseGeom *pChild = m_pGroupFirst; pChild; pChild = pChild->Next()) {
            ZGEOM *pGeom = pChild->m_pExtraGeom;
            if (!pGeom)
                ZDebugBreak();
            pGeom->DuplicateToResource(pDuplicate, lGeomResourceId, pGeom->Name(), true);
        }
    }
    return pDuplicate;
}

// 0x00181014: ZGROUP::DuplicateToResourceInit (148 bytes)
ZGEOM *ZGROUP::DuplicateToResourceInit(ZGROUP *DestGroup, uint32 lGeomResourceId, const float *m0, const float *p0, const char *DupName, bool Recursive) {
    ZGEOM *pDuplicate = DuplicateToResource(DestGroup, lGeomResourceId, DupName, Recursive);
    if (!pDuplicate)
        return 0;
    if (m0 && p0)
        pDuplicate->SetMatPos(m0, p0);
    if (!pDuplicate->DoInit())
        pDuplicate = 0;
    return pDuplicate;
}

// 0x001810a8: ZGROUP::AttachGeom (40 bytes)
void ZGROUP::AttachGeom(ZGEOM *pZGeom, bool bCalcMinMax) {
    AttachGeom(pZGeom->m_pBaseGeom, bCalcMinMax);
}

// 0x001810d0: ZGROUP::AttachGeom (1116 bytes)
void ZGROUP::AttachGeom(ZBaseGeom *pBaseGeom, bool bCalcMinMax) {
    ZGROUP *pOldGroup = pBaseGeom->ParentGroup();
    if (pBaseGeom->m_pParent) {
        pOldGroup = pBaseGeom->ParentGroup();
        pOldGroup->DetachGeom(pBaseGeom, false);
    }
    if (!Active() && pBaseGeom->Active())
        pBaseGeom->MakeInactive();
    if (GetBaseGeomListType(pBaseGeom) == BGLT_Light)
        m_LightList = g_pEngineData->m_pGeomBuffer->AddGeoms(m_LightList, pBaseGeom, pBaseGeom);
    pBaseGeom->SetParent(m_pBaseGeom);
    if (IsGeomType<ZGROUP>(pBaseGeom)) {
        pBaseGeom->SetNext(m_pGroupFirst);
        pBaseGeom->SetPrev(0);
        if (m_pGroupFirst)
            m_pGroupFirst->SetPrev(pBaseGeom);
        else
            m_pGroupLast = pBaseGeom;
        m_pGroupFirst = pBaseGeom;
        m_NrAttachGeom++;
    } else {
        pBaseGeom->SetPrev(m_pGroupLast);
        pBaseGeom->SetNext(0);
        if (m_pGroupLast)
            m_pGroupLast->SetNext(pBaseGeom);
        else
            m_pGroupFirst = pBaseGeom;
        m_pGroupLast = pBaseGeom;
        m_NrAttachGeom++;
    }
    if ((m_pBaseGeom->m_lControl & BASEGEOM_Hidden) && !g_pEngineData->m_LoadingGame)
        pBaseGeom->Hide(true);
    if (IsGeomType<ZBOUND>(pBaseGeom))
        LinkBound(ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom));
    ZTreeGroup *pTreeGroup = GetTreeGroup();
    if (pTreeGroup)
        pTreeGroup->AttachTreeGroupChilds(pBaseGeom);
    ZTreeGroup *pDynTreeGroup = GetDynamicTreeGroup();
    if (pDynTreeGroup)
        pDynTreeGroup->AttachDynamicGeoms(pBaseGeom);
    if ((pBaseGeom->m_lControl & BASEGEOM_Dynamic) || (IsGeomType<ZGROUP>(pBaseGeom) && (static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->m_lGroupCon & GROUP_CONTROL_BOUNDS_INVALID)))
        InvalidateBounds();
    if (IsGeomType<ZLIGHT>(pBaseGeom) || (IsGeomType<ZGROUP>(pBaseGeom) && (static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->m_lGroupCon & GROUP_CONTROL_CONTAINS_LIGHT)))
        GroupContainsLight();
    if (m_pBaseGeom->m_lControl & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic)) {
        if (m_pBaseGeom->m_lControl & BASEGEOM_Dynamic)
            pBaseGeom->SetDynamicParent(m_pBaseGeom);
        else
            pBaseGeom->SetDynamicParent(m_pBaseGeom->GetDynamicParent());
    }
    if (pBaseGeom->m_lControl & (BASEGEOM_OwnerDraw | BASEGEOM_Hidden | BASEGEOM_Inactive)) {
        pBaseGeom->AttachToRoomsDrawLists(0);
        return;
    }
    if (pBaseGeom->m_lControl & BASEGEOM_Dynamic) {
        if (!pBaseGeom->m_pDynId)
            pBaseGeom->AttachToDynamicContainer();
        pBaseGeom->AssignToRooms();
    }
    pBaseGeom->AttachToRoomsDrawLists(0);
}

// 0x0018152c: ZGROUP::InvalidateBounds (56 bytes)
void ZGROUP::InvalidateBounds() {
    for (ZGROUP *group = this; group; group = group->m_pBaseGeom->ParentGroup()) {
        group->m_lGroupCon |= GROUP_CONTROL_BOUNDS_INVALID;
    }
}

// 0x00181564: ZGROUP::GroupContainsLight (60 bytes)
void ZGROUP::GroupContainsLight() {
    for (ZGROUP *group = this; group; group = group->m_pBaseGeom->ParentGroup()) {
        group->m_lGroupCon |= GROUP_CONTROL_CONTAINS_LIGHT;
    }
}

// 0x001815a0: ZGROUP::DetachGeom (772 bytes)
void ZGROUP::DetachGeom(ZBaseGeom *pBaseGeom, bool bDestroying) {
    pBaseGeom->DetachFromRoomsDrawLists(0);
    if (!(pBaseGeom->m_lControl & (BASEGEOM_OwnerDraw | BASEGEOM_Hidden | BASEGEOM_Inactive))) {
        if (pBaseGeom->m_lControl & BASEGEOM_Dynamic) {
            if (!pBaseGeom->m_pDynId)
                pBaseGeom->DetachFromDynamicContainer(0);
            pBaseGeom->FreeRoomList();
        }
    }
    if (m_pBaseGeom->m_lControl & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic))
        pBaseGeom->RemoveDynamicParent();
    if (!bDestroying) {
        ZTreeGroup *pDynTreeGroup = GetDynamicTreeGroup();
        if (pDynTreeGroup)
            pDynTreeGroup->DetachDynamicGeoms(pBaseGeom);
        ZTreeGroup *pTreeGroup = GetTreeGroup();
        if (pTreeGroup)
            pTreeGroup->DetachTreeGroupChilds(pBaseGeom);
    }
    uint32 lListType = GetBaseGeomListType(pBaseGeom);
    if (lListType == 2) {
        if (g_pSysInterface->WindowFirst) {
            for (ZBaseGeom *pRoom = pBaseGeom; pRoom; pRoom = pRoom->m_pParent) {
                if (IsGeomType<ZROOM>(pRoom))
                    g_pSysInterface->WindowFirst->UpdateBaseGeom(pRoom);
            }
        }
        m_LightList = g_pEngineData->m_pGeomBuffer->RemoveGeoms(m_LightList, pBaseGeom, pBaseGeom);
    }
    if (pBaseGeom->GetPrev())
        pBaseGeom->GetPrev()->SetNext(pBaseGeom->Next());
    else
        m_pGroupFirst = pBaseGeom->Next();
    if (pBaseGeom->Next())
        pBaseGeom->Next()->SetPrev(pBaseGeom->GetPrev());
    else
        m_pGroupLast = pBaseGeom->GetPrev();
    pBaseGeom->SetNext(0);
    pBaseGeom->SetPrev(0);
    pBaseGeom->SetPrev(0);
    pBaseGeom->SetNext(0);
    pBaseGeom->SetParent(0);
    m_NrAttachGeom--;
    if (IsGeomType<ZBOUND>(pBaseGeom))
        RemoveBound(ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom));
    pBaseGeom->SetParent(0);
    pBaseGeom = 0;
}

// 0x001818a4: ZGROUP::CreateGeom (112 bytes)
ZGEOM *ZGROUP::CreateGeom(const char *pName, uint32 iGeomClassId, bool bCalcMinMax) {
    ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->AllocGeom(pName, iGeomClassId, 0);
    if (!pBaseGeom)
        return 0;
    AttachGeom(pBaseGeom, bCalcMinMax);
    return pBaseGeom->m_pExtraGeom;
}

// 0x00181914: ZGROUP::CreateResourceGeom (208 bytes)
ZGEOM *ZGROUP::CreateResourceGeom(const char *pName, uint32 iGeomResourceId, uint32 lGeomClassType, bool bCalcMinMax) {
    if (g_pEngineData->ResourcesDisabled())
        return CreateGeom(pName, lGeomClassType, bCalcMinMax);
    ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->AllocResourceGeom(pName, iGeomResourceId, lGeomClassType);
    if (!pBaseGeom)
        return 0;
    AttachGeom(pBaseGeom, bCalcMinMax);
    return pBaseGeom->m_pExtraGeom;
}

// 0x001819e4: ZGROUP::CreateAndInitGeom (64 bytes)
ZGEOM *ZGROUP::CreateAndInitGeom(const char *pName, uint32 iGeomClassId, bool bCalcMinMax) {
    ZGEOM *pGeom = CreateGeom(pName, iGeomClassId, bCalcMinMax);
    pGeom->DoInit();
    return pGeom;
}

// 0x00181a24: ZGROUP::CreateParentsRecur (264 bytes)
void ZGROUP::CreateParentsRecur(ZGROUP *ZParent, ZGROUP **ZDest, bool bAllowLoadWorlds) {
    ZGROUP *ZGroup;
    if (!ZParent->Parent())
        return;
    CreateParentsRecur(ZParent->Parent(), ZDest, true);
    ZGroup = static_cast<ZGROUP *>((*ZDest)->FindGeom(ZParent->Name(), 0));
    while (ZGroup && (ZGroup->m_lGroupCon & GROUP_FIND_LOAD_WORLD))
        ZGroup = static_cast<ZGROUP *>((*ZDest)->FindGeom(ZParent->Name(), ZGroup->m_pBaseGeom));
    if (ZGroup)
        *ZDest = ZGroup;
    else
        *ZDest = static_cast<ZGROUP *>(ZParent->Duplicate(*ZDest, 0, false));
}

// 0x00181b2c: ZGROUP::SetGroupControl (24 bytes)
void ZGROUP::SetGroupControl(uint32 lAddBits, uint32 lRemBits) {
    m_lGroupCon = (m_lGroupCon & ~lRemBits) | lAddBits;
}

// 0x00181b44: ZGROUP::SetMoving (124 bytes)
void ZGROUP::SetMoving(bool bMoving) {
    const ZBaseGeom *pBaseGeom = m_pBaseGeom;
    while (pBaseGeom) {
        pBaseGeom->m_pExtraGeom->CreateExData();
        pBaseGeom->m_pExtraGeom->pExData->_lControl |= EXGEOM_MovingObject;
        RecurGetNext(&pBaseGeom);
    }
}

// 0x00181bc0: ZGROUP::GroupControl (8 bytes)
uint32 ZGROUP::GroupControl() const {
    return m_lGroupCon;
}

// 0x00181bc8: ZGROUP::GroupDepth (36 bytes)
uint32 ZGROUP::GroupDepth() {
    uint32 depth = 0;
    for (ZBaseGeom *pParent = m_pBaseGeom; pParent; pParent = pParent->m_pParent) {
        depth++;
    }
    return depth;
}

// 0x00181bec: ZGROUP::IsRoot (28 bytes)
bool ZGROUP::IsRoot() const {
    return this == g_pEngineData->m_pRoot;
}

// 0x00181c08: ZGROUP::CorrectCenSizeRecur (112 bytes)
void ZGROUP::CorrectCenSizeRecur() {
    for (ZBaseGeom *pChild = m_pGroupFirst; ForGroupsCheck(pChild); pChild = pChild->Next())
        static_cast<ZGROUP *>(pChild->m_pExtraGeom)->CorrectCenSizeRecur();
    CorrectCenSize();
}

// 0x00181c78: ZGROUP::CorrectCenSize (276 bytes)
void ZGROUP::CorrectCenSize() {
    V3 Max1;
    V3 Min1;
    V3 Max2;
    V3 Min2;
    vadd(Max1, m_pBaseGeom->Cen(), m_pBaseGeom->Size());
    vsub(Min1, m_pBaseGeom->Cen(), m_pBaseGeom->Size());
    CalcCenSize();
    if (m_pBaseGeom->m_fRadius == 0.0f)
        return;
    vadd(Max2, m_pBaseGeom->Cen(), m_pBaseGeom->Size());
    vsub(Min2, m_pBaseGeom->Cen(), m_pBaseGeom->Size());
}

// 0x00181d8c: ZGROUP::GetCenSizeRecur (688 bytes)
void ZGROUP::GetCenSizeRecur(float *vCen, float *vSize, bool bIgnoreHidden) {
    V3 Max = { -1e38f, -1e38f, -1e38f };
    V3 Min = { 1e38f, 1e38f, 1e38f };
    bool bChildrenFound = false;
    for (ZBaseGeom *pBaseGeom = m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        if (pBaseGeom->DisableParentBoundAdjust())
            continue;
        if (bIgnoreHidden && (pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden)))
            continue;
        bChildrenFound = true;
        V3 Cen1;
        V3 Size1;
        V3 Max1;
        V3 Min1;
        if (IsGeomType<ZGROUP>(pBaseGeom))
            static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom)->GetCenSizeRecur(Cen1, Size1, bIgnoreHidden);
        else {
            pBaseGeom->GetCen(Cen1);
            pBaseGeom->GetSize(Size1);
        }
        TransformBox(pBaseGeom->m_mMat, Size1);
        vmmul(Cen1, pBaseGeom->m_mMat);
        vadd(Cen1, pBaseGeom->Pos());
        vadd(Max1, Cen1, Size1);
        vsub(Min1, Cen1, Size1);
        vmax(Max, Max1);
        vmin(Min, Min1);
    }
    if (bChildrenFound) {
        vadd(vCen, Max, Min);
        vscalar(vCen, 0.5f);
        vsub(vSize, Max, vCen);
    } else {
        GetCen(vCen);
        GetSize(vSize);
    }
}

// 0x0018203c: ZGROUP::CalcCenSize (936 bytes)
void ZGROUP::CalcCenSize() {
    V3 Max = { -1e38f, -1e38f, -1e38f };
    V3 Min = { 1e38f, 1e38f, 1e38f };
    V3 InsideMax = { -1e38f, -1e38f, -1e38f };
    V3 InsideMin = { 1e38f, 1e38f, 1e38f };
    if (!Parent() && (m_lGeomControl & GEOMCTRL_Display)) {
        zmath::vset(Max, 2500.0f, 0.0f, 2500.0f);
        zmath::vset(Min, -2500.0f, 0.0f, -2500.0f);
    }
    for (ZBaseGeom *pZGeom = m_pGroupFirst; pZGeom; pZGeom = pZGeom->Next()) {
        V3 Cen1;
        V3 Size1;
        if (pZGeom->DisableParentBoundAdjust())
            continue;
        if (!strcmp(pZGeom->Name(), "MOVETOCREATION"))
            continue;
        if (!pZGeom->GetParentBox(Cen1, Size1))
            continue;
        V3 Max1;
        V3 Min1;
        vadd(Max1, Cen1, Size1);
        vsub(Min1, Cen1, Size1);
        vmax(Max, Max1);
        vmin(Min, Min1);
        vmax(InsideMax, Max1);
        vmin(InsideMin, Min1);
    }
    if (Max[0] == -1e38f) {
        SetCen(0.0f, 0.0f, 0.0f);
        SetSize(0.0f, 0.0f, 0.0f);
        SetRadius(0.0f);
    } else {
        V3 v0;
        vadd(v0, Max, Min);
        vscalar(v0, 0.5f);
        SetCen(v0);
        vsub(v0, Max, v0);
        SetSize(v0);
        SetRadius(vlen(v0) + 1.0f);
    }
    if (InsideMax[0] == -1e38f) {
        vsetzero(m_vSizeInsideCheck);
        vsetzero(m_vCenInsideCheck);
    } else {
        vadd(m_vCenInsideCheck, InsideMax, InsideMin);
        vscalar(m_vCenInsideCheck, 0.5f);
        vsub(m_vSizeInsideCheck, InsideMax, m_vCenInsideCheck);
    }
}

// 0x001823e4: ZGROUP::CalcCenSizeRecur (212 bytes)
void ZGROUP::CalcCenSizeRecur() {
    for (ZBaseGeom *child = m_pGroupFirst; child; child = child->Next()) {
        if (IsGeomType<ZGROUP>(child))
            static_cast<ZGROUP *>(child->m_pExtraGeom)->CalcCenSizeRecur();
        else
            child->CalcCenSize(false);
    }
    CalcCenSize();
}

// 0x001824b8: ZGROUP::GetBoundTreeType (8 bytes)
eGlobalTreeType ZGROUP::GetBoundTreeType() {
    return GT_Groups;
}

// 0x001824c0: ZGROUP::Freeze (92 bytes)
void ZGROUP::Freeze(bool OnOff) {
    ZGEOM::Freeze(OnOff);
    for (ZBaseGeom *pChild = m_pGroupFirst; pChild; pChild = pChild->Next()) {
        pChild->Freeze(OnOff);
    }
}

// 0x0018251c: ZGROUP::FindMaskGeom (300 bytes)
ZGEOM *ZGROUP::FindMaskGeom(const char *pSearchName, int32 lMask) const {
    const char *pathEnd = strchr(pSearchName, '\\');
    if (!pathEnd)
        pathEnd = pSearchName + strlen(pSearchName);
    uint32 nameLength = pathEnd - pSearchName;
    for (ZBaseGeom *child = m_pGroupFirst; ForGroupsCheck(child); child = child->Next()) {
        ZGROUP *group = static_cast<ZGROUP *>(child->m_pExtraGeom);
        if ((group->m_lGroupCon & lMask) && strlen(group->Name()) == nameLength && !memicmp(group->Name(), pSearchName, nameLength)) {
            if (!*pathEnd)
                return group;
            return group->FindGeom(pathEnd + 1, 0);
        }
    }
    return 0;
}

// 0x00182648: ZGROUP::FindMasterGeom (36 bytes)
ZGEOM *ZGROUP::FindMasterGeom(const char *pSearchName) const {
    return FindMaskGeom(pSearchName, GROUP_FIND_MASTER);
}

// 0x0018266c: ZGROUP::FindLoadWorldGeom (36 bytes)
ZGEOM *ZGROUP::FindLoadWorldGeom(const char *pSearchName) const {
    return FindMaskGeom(pSearchName, GROUP_FIND_LOAD_WORLD);
}

// 0x00182690: ZGROUP::FindGeom (848 bytes)
ZGEOM *ZGROUP::FindGeom(const char *GName, ZBaseGeom *pZGeomContinue) {
    const char *NameEnd;
    if (!GName)
        return 0;
    if (!*GName)
        return 0;
    if (!Parent() && !strcasecmp(GName, "ROOT"))
        return this;
    if (pZGeomContinue) {
        const char *NameEnd = strrchr(GName, '\\');
        if (NameEnd)
            GName = NameEnd + 1;
        for (pZGeomContinue = pZGeomContinue->Next(); pZGeomContinue; pZGeomContinue = pZGeomContinue->Next()) {
            if (!IsGeomType<ZGROUP>(pZGeomContinue) || (IsGeomType<ZGROUP>(pZGeomContinue) && !(reinterpret_cast<ZGROUP *>(pZGeomContinue)->m_lGroupCon & (GROUP_FIND_MASTER | GROUP_FIND_LOAD_WORLD)))) {
                if (pZGeomContinue->m_pExtraGeom && !striwcmp(pZGeomContinue->m_pExtraGeom->Name(), GName))
                    return pZGeomContinue->m_pExtraGeom;
            }
        }
    } else {
        if (strlen(GName) >= sizeof("ROOT\\") && !memcmp(GName, "ROOT\\", sizeof("ROOT\\") - 1))
            GName += 5;
        NameEnd = strchr(GName, '\\');
        if (NameEnd) {
            uint32 cmplen = NameEnd - GName;
            for (ZBaseGeom *pBaseGeom = m_pGroupFirst; ForGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->Next()) {
                ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
                if (!(pGroup->m_lGroupCon & (GROUP_FIND_MASTER | GROUP_FIND_LOAD_WORLD)) && strlen(pGroup->Name()) == cmplen && !memicmp(pGroup->Name(), GName, cmplen)) {
                    ZGEOM *pZGeom = pGroup->FindGeom(NameEnd + 1, 0);
                    if (pZGeom)
                        return pZGeom;
                }
            }
        } else {
            for (ZBaseGeom *pZGeom = m_pGroupFirst; pZGeom; pZGeom = pZGeom->Next()) {
                if (!IsGeomType<ZGROUP>(pZGeom) || !(static_cast<ZGROUP *>(pZGeom->m_pExtraGeom)->m_lGroupCon & (GROUP_FIND_MASTER | GROUP_FIND_LOAD_WORLD))) {
                    if (pZGeom->m_pExtraGeom && !striwcmp(pZGeom->m_pExtraGeom->Name(), GName))
                        return pZGeom->m_pExtraGeom;
                }
            }
        }
    }
    return 0;
}

// 0x001829e0: ZGROUP::AddSound2d (60 bytes)
SREF ZGROUP::AddSound2d(int32 lSfxIdx) {
    SREF sound = 0;
    if (g_pSysInterface->m_pSoundDll)
        sound = g_pSysInterface->m_pSoundDll->AddSound2d(lSfxIdx);
    return sound;
}

// 0x00182a1c: ZGROUP::AddSound3d (476 bytes)
SREF ZGROUP::AddSound3d(float *mOrientation, float *vPosition, int32 lSfxIdx, int32 lEvent, REF rSender, REF rSender2) {
    SREF rSound = 0;
    if (!g_pSysInterface->m_pSoundDll)
        return 0;
    ZROOM *pRoom = m_pBaseGeom->GetOwnerRoom();
    if (pRoom && (pRoom->RoomControl() & ROOMCONTROL_DisableAudioEvents) == 0 && lEvent) {
        V3 Pos;
        v3copy(Pos, vPosition);
        GetRootPoint(Pos);
        g_pSysInterface->m_pSoundDll->AddEvent(this, Pos, lEvent, lSfxIdx, rSender, rSender2);
    }
    if (!lSfxIdx)
        return 0;
    rSound = g_pSysInterface->m_pSoundDll->AddSound3d(this, lSfxIdx, mOrientation, vPosition);
    if (!rSound)
        return 0;
    ZSoundObject *pSnd = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(rSound));
    if (!pSnd)
        return 0;
    SSound *pSound = g_pSysInterface->m_pSoundDll->GetPackedObjectAs<ZAudioType<ZAudioTypes::Sound>::ZPacked>(pSnd->m_rSound);
    if (!pSound)
        return 0;
    pSnd->SetDistanceFromVolume(*pSound);
    return rSound;
}

// 0x00182bf8: ZGROUP::RecurGetNext (264 bytes)
void ZGROUP::RecurGetNext(const ZBaseGeom **ZGeom) const {
    if (!m_NrAttachGeom && *ZGeom == m_pBaseGeom) {
        *ZGeom = 0;
        return;
    }
    if (IsGeomType<ZGROUP>(*ZGeom)) {
        ZGROUP *pGroup = static_cast<ZGROUP *>((*ZGeom)->m_pExtraGeom);
        if (pGroup->m_pGroupFirst) {
            *ZGeom = pGroup->m_pGroupFirst;
            return;
        }
    }
    do {
        if ((*ZGeom)->Next()) {
            *ZGeom = (*ZGeom)->Next();
            return;
        }
        *ZGeom = (*ZGeom)->m_pParent;
        if (*ZGeom == m_pBaseGeom)
            *ZGeom = 0;
    } while (*ZGeom);
}

// 0x00182d00: ZGROUP::RecurGetNextGroup (336 bytes)
void ZGROUP::RecurGetNextGroup(const ZBaseGeom **pGroup) const {
    ZGROUP *pGroupObj = static_cast<ZGROUP *>((*pGroup)->m_pExtraGeom);
    ZBaseGeom *pFirst = pGroupObj->m_pGroupFirst;
    if (pFirst && IsGeomType<ZGROUP>(pFirst)) {
        *pGroup = pFirst;
        return;
    }
    if (*pGroup == m_pBaseGeom) {
        *pGroup = 0;
        return;
    }
    do {
        if ((*pGroup)->Next()) {
            *pGroup = (*pGroup)->Next();
            if (IsGeomType<ZGROUP>(*pGroup))
                return;
        }
        *pGroup = (*pGroup)->m_pParent;
        if (*pGroup == m_pBaseGeom)
            *pGroup = 0;
    } while (*pGroup);
}

// 0x00182e50: ZGROUP::RecurGetNextExclRoom (364 bytes)
void ZGROUP::RecurGetNextExclRoom(const ZBaseGeom **ZGeom) const {
    if (!m_NrAttachGeom && *ZGeom == m_pBaseGeom) {
        *ZGeom = 0;
        return;
    }
    if (IsGeomType<ZGROUP>(*ZGeom) && (*ZGeom == m_pBaseGeom || !IsGeomType<ZROOM>(*ZGeom))) {
        ZGROUP *pGroup = static_cast<ZGROUP *>((*ZGeom)->m_pExtraGeom);
        if (pGroup->m_pGroupFirst) {
            *ZGeom = pGroup->m_pGroupFirst;
            return;
        }
    }
    do {
        if ((*ZGeom)->Next()) {
            *ZGeom = (*ZGeom)->Next();
            return;
        }
        *ZGeom = (*ZGeom)->m_pParent;
        if (*ZGeom == m_pBaseGeom)
            *ZGeom = 0;
    } while (*ZGeom);
}

// 0x00182fbc: ZGROUP::GetStaticLights (164 bytes)
ZBaseGeom **ZGROUP::GetStaticLights(ZBaseGeom **pDrawGeomsList, ZBaseGeom **pDrawGeomsListEnd) {
    SGeomPairRecursion cursor;
    cursor.InitPair(m_LightList);
    while (cursor.pCur) {
        uintptr *pCur = cursor.pCur;
        uintptr lEntry = *pCur++;
        ZBaseGeom *pFirst = reinterpret_cast<ZBaseGeom *>(lEntry & GEOM_LIST_POINTER_MASK);
        lEntry = *pCur++;
        cursor.pCur = pCur;
        ZBaseGeom *pLast = reinterpret_cast<ZBaseGeom *>(lEntry & GEOM_LIST_POINTER_MASK);
        lEntry &= BGLT_SIZE - 1;
        if (lEntry == BGLT_Light) {
            if (pDrawGeomsList >= pDrawGeomsListEnd)
                return pDrawGeomsList;
            *pDrawGeomsList++ = pFirst;
            *pDrawGeomsList++ = pLast;
        }
        cursor.NextPair();
    }
    return pDrawGeomsList;
}

// 0x00183060: ZGROUP::ResetGroupPosition (324 bytes)
void ZGROUP::ResetGroupPosition(bool bReset) {
    if (bReset) {
        if (m_lGroupCon & GROUP_CONTROL_POSITION_RESET)
            return;
        SetGroupControl(GROUP_CONTROL_POSITION_RESET, 0);
    } else {
        if (!(m_lGroupCon & GROUP_CONTROL_POSITION_RESET))
            return;
        SetGroupControl(0, GROUP_CONTROL_POSITION_RESET);
    }
    V3 vRem;
    v3copy(vRem, m_pBaseGeom->m_vCen);
    v3copy(m_pBaseGeom->m_vCen, m_pBaseGeom->m_vPos);
    v3copy(m_pBaseGeom->m_vPos, vRem);
    vsub(vRem, m_pBaseGeom->m_vPos, m_pBaseGeom->m_vCen);
    for (ZBaseGeom *p = m_pGroupFirst; p; p = p->Next())
        vsub(p->m_vPos, vRem);
}

// 0x001831a4: ZGROUP::SetRootTM (20 bytes)
void ZGROUP::SetRootTM(const float *RTMat, const float *RTPos) {
    ZGEOM::SetRootTM(RTMat, RTPos);
}

// 0x001831b8: ZGROUP::CalcRoomCenSizeRecur (688 bytes)
bool ZGROUP::CalcRoomCenSizeRecur(float *vMin, float *vMax, float *vPos, float *mMat, ZROOM *pParentRoomDebugDraw) {
    bool bResult = false;
    for (ZBaseGeom *pBaseGeom = m_pGroupFirst; pBaseGeom; pBaseGeom = pBaseGeom->Next()) {
        if (IsGeomType<ZROOM>(pBaseGeom)) {
            static_cast<ZROOM *>(pBaseGeom->m_pExtraGeom)->CalcRoomCenSizeRecur();
        } else if (IsGeomType<ZGROUP>(pBaseGeom)) {
            V3 vChildPos;
            M33 mChildMat;
            ZGEOM *pChild = pBaseGeom->m_pExtraGeom;
            vmmul(vChildPos, pChild->m_pBaseGeom->Pos(), mMat);
            vadd(vChildPos, vPos);
            mmmul(mChildMat, pChild->m_pBaseGeom->m_mMat, mMat);
            bResult |= static_cast<ZGROUP *>(pChild)->CalcRoomCenSizeRecur(vMin, vMax, vChildPos, mChildMat, pParentRoomDebugDraw);
        } else {
            V3 vCen;
            V3 vSize;
            M33 mMat2;
            V3 vPos2;
            V3 vMin2;
            V3 vMax2;
            mmmul(mMat2, mMat, pBaseGeom->m_mMat);
            if (pBaseGeom->CalcPrimCenSizeAlongMat(vCen, vSize, mMat2)) {
                vmmul(vPos2, pBaseGeom->Pos(), mMat);
                vadd(vCen, vPos2);
                vadd(vCen, vPos);
                vsub(vMin2, vCen, vSize);
                vadd(vMax2, vCen, vSize);
                vmin(vMin, vMin2);
                vmax(vMax, vMax2);
                bResult = true;
            }
        }
    }
    return bResult;
}

// 0x00183468: ForGroupsCheck (112 bytes)
int32 ForGroupsCheck(const ZBaseGeom *ZGroup) {
    if (ZGroup && IsGeomType<ZGROUP>(ZGroup))
        return 1;
    return 0;
}

// 0x001834d8: ForNotGroupsCheck (112 bytes)
int32 ForNotGroupsCheck(const ZBaseGeom *pBaseGeom) {
    if (pBaseGeom && !IsGeomType<ZGROUP>(pBaseGeom))
        return 1;
    return 0;
}

// 0x00183548: __static_initialization_and_destruction_0 (608 bytes)

// 0x001837a8: global constructors keyed to ZEditorGroup::m_Id (28 bytes)

// 0x001837c4: global destructors keyed to ZEditorGroup::m_Id (28 bytes)

// 0x00440564: ZDllSound::GetPackedObjectAs<ZAudioType<(ZAudioTypes::EType)1>::ZPacked> (36 bytes)
template SSound *ZDllSound::GetPackedObjectAs<ZAudioType<(ZAudioTypes::EType)1>::ZPacked>(uint32);

// 0x00440588: ZEditorGroup::~ZEditorGroup (36 bytes)
ZEditorGroup::~ZEditorGroup() {}

// 0x004405ac: ZEditorGroup::~ZEditorGroup (52 bytes)

// 0x004405e0: ZGROUP::GetProperties (12 bytes)
const ZPropertyInfo &ZGROUP::GetProperties() const {
    return Info;
}

// 0x004405ec: ZGROUP::GetObjectId (12 bytes)
TypeID ZGROUP::GetObjectId() const {
    return m_Id;
}

// 0x004405f8: ZGROUP::GetObjectIdAndMask (28 bytes)
void ZGROUP::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440614: ZGROUP::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZGROUP::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440620: ZGROUP::IsRecursiveActivateAllowed (8 bytes)
bool ZGROUP::IsRecursiveActivateAllowed() {
    return true;
}

// 0x00440628: ZGROUP::DynamicGroupOnScreen (8 bytes)
bool ZGROUP::DynamicGroupOnScreen() {
    return false;
}

// 0x00440630: ZEditorGroup::GetProperties (12 bytes)
const ZPropertyInfo &ZEditorGroup::GetProperties() const {
    return Info;
}

// 0x0044063c: ZEditorGroup::GetObjectId (12 bytes)
TypeID ZEditorGroup::GetObjectId() const {
    return m_Id;
}

// 0x00440648: ZEditorGroup::GetObjectIdAndMask (28 bytes)
void ZEditorGroup::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440664: ZEditorGroup::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZEditorGroup::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440670: ZGeomValidator<ZEditorGroup>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZEditorGroup>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440684: ZGeomValidator<ZGROUP>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZGROUP>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440698: ZFactoryProducer<ZEditorGroup>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZEditorGroup>::Create(ZGEOMCLASSINFO &);

// 0x004406e0: ZFactoryProducer<ZGROUP>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZGROUP>::Create(ZGEOMCLASSINFO &);

// 0x00440728: znew_placement<ZEditorGroup, char const*, ZBaseGeom*> (48 bytes)
template ZEditorGroup *znew_placement<ZEditorGroup, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00440758: znew_placement<ZGROUP, char const*, ZBaseGeom*> (48 bytes)
template ZGROUP *znew_placement<ZGROUP, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

