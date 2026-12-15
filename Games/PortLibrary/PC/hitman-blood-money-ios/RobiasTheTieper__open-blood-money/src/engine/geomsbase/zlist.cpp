#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zlist.h"
#include "engine/zstdlib/reftab.h"
#include "openblood/crt.h"

TypeID ZLIST::m_Id = 0;
ZLIST *ZLIST::m_TrackLinkObjectsInstance = 0;

TypeID ZLIST::m_Mask = 0;
ZFactoryProducer<ZLIST> ZLIST_Producer(GEOMCLASS_List,
    ZGEOMCLASSINFO("ZLIST", sizeof(ZLIST), 0, GEOMCLASS_List, 0, "ZGEOM",
        ZGeomValidator<ZLIST>::SetTypeIDAndMask, &ZLIST::m_Id, &ZLIST::m_Mask));
ZGEOMCLASSINFO &ZLIST::m_OldClassInfo = ZLIST_Producer.m_Data;

// 0x00186ed8: ZLIST::GetGeomList (124 bytes)
void ZLIST::GetGeomList(REFTAB32 &reftab) {
    if (m_pZList) {
        RefRun run;
        m_pZList->RunInitNxtRef(&run);
        REF rGeom = m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            reftab.Add(rGeom);
            rGeom = m_pZList->RunNxtRef(&run);
        }
    }
}

// 0x00186f54: ZLIST::SetGeomList (236 bytes)
void ZLIST::SetGeomList(const REFTAB32 &reftab) {
    delete m_pZList;
    m_pZList = new REFTAB(32, 0);
    if (&reftab) {
        RefRun run;
        reftab.RunInitNxtRef(&run);
        REF rGeom = reftab.RunNxtRef(&run);
        while (run._RunPtr) {
            if (ZGEOM::RefToPtr(rGeom))
                m_pZList->Add(rGeom);
            rGeom = reftab.RunNxtRef(&run);
        }
    }
}

// 0x00187040: ZLIST::ZLIST (56 bytes)
ZLIST::ZLIST(const char *Name, ZBaseGeom *pBaseGeom) : ZGEOM(Name, pBaseGeom) {
    m_pZList = 0;
    Setup();
}

// 0x00187078: ZLIST::ZLIST (56 bytes)

// 0x001870b0: ZLIST::~ZLIST (88 bytes)
ZLIST::~ZLIST() {
    delete m_pZList;
    Cleanup();
}

// 0x00187108: ZLIST::~ZLIST (88 bytes)

// 0x00187160: ZLIST::~ZLIST (92 bytes)

// 0x001871bc: ZLIST::PostLoad (32 bytes)
// The list stores no serialized state of its own; Setup performs the only
// post-load work, and loading always succeeds.
bool ZLIST::PostLoad(ISerializerStream &stream) {
    Setup();
    return true;
}

// 0x001871dc: ZLIST::Setup (84 bytes)
void ZLIST::Setup() {
    if (strcmp(Name(), "TrackLinkObjects") == 0)
        m_TrackLinkObjectsInstance = this;
}

// 0x00187230: ZLIST::Cleanup (68 bytes)
void ZLIST::Cleanup() {
    if (strcmp(Name(), "TrackLinkObjects") == 0)
        m_TrackLinkObjectsInstance = 0;
}

// 0x00187274: ZLIST::ClassInit (20 bytes)
void ZLIST::ClassInit() {
    ZGEOM::ClassInit();
}

// 0x00187288: ZLIST::SendCommandRecursive (184 bytes)
void ZLIST::SendCommandRecursive(ZMSG msg, void *pData, ZGEOM *pCaller) {
    ZGEOM::SendCommandRecursive(msg, pData, pCaller);
    if (m_pZList) {
        RefRun run;
        m_pZList->RunInitNxtRef(&run);
        REF rGeom = m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            if (pGeom)
                pGeom->SendCommandRecursive(msg, pData, pCaller);
            rGeom = m_pZList->RunNxtRef(&run);
        }
    }
}

// 0x00187340: ZLIST::SendCommandToList (164 bytes)
void ZLIST::SendCommandToList(ZMSG msg, void *pData) {
    if (m_pZList) {
        RefRun run;
        m_pZList->RunInitNxtRef(&run);
        REF rGeom = m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            if (pGeom)
                pGeom->SendCommand(msg, pData, 0);
            rGeom = m_pZList->RunNxtRef(&run);
        }
    }
}

void ZLIST::AddGeom(REF GeomRef) {
    if (!m_pZList)
        m_pZList = new REFTAB(32, 0);
    if (!m_pZList->Exists(GeomRef))
        m_pZList->Add(GeomRef);
}

void ZLIST::AddGeom(ZGEOM *pZGeom) {
    AddGeom(pZGeom->GetRef());
}

void ZLIST::RemoveGeom(REF GeomRef) {
    if (m_pZList)
        m_pZList->Remove(GeomRef);
}

void ZLIST::RemoveGeom(ZGEOM *pZGeom) {
    RemoveGeom(pZGeom->GetRef());
}

// 0x00187524: ZLIST::CalcCenSize (88 bytes)
void ZLIST::CalcCenSize() {
    SetCen(0.0f, 0.0f, 0.0f);
    SetSize(0.0f, 0.0f, 0.0f);
    SetRadius(0.0f);
}

// 0x0018757c: ZLIST::AddMeshNrs (8 bytes)
bool ZLIST::AddMeshNrs(MeshNrs *MeshNrsPtr) {
    return false;
}

// 0x00187584: ZLIST::CheckPointInside (196 bytes)
bool ZLIST::CheckPointInside(const float *p0, float fDotDist) const {
    if (m_pZList) {
        RefRun run;
        m_pZList->RunInitNxtRef(&run);
        REF rGeom = m_pZList->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
            if (pGeom && pGeom->CheckPointInside(p0, fDotDist))
                return true;
            rGeom = m_pZList->RunNxtRef(&run);
        }
    }
    return false;
}

// 0x00187648: ZLIST::Script_GetRefNr (40 bytes)
int ZLIST::Script_GetRefNr(int lIdx) {
    return m_pZList->GetRefNr(lIdx);
}

// 0x00187670: ZLIST::Script_GetCount (40 bytes)
int ZLIST::Script_GetCount() {
    return m_pZList->Count();
}

// 0x00187698: ZLIST::DisableParentBoundAdjust (8 bytes)
bool ZLIST::DisableParentBoundAdjust() {
    return true;
}

// 0x001876a0: __static_initialization_and_destruction_0 (340 bytes)

// 0x001877f4: global constructors keyed to ZLIST::m_Id (28 bytes)

// 0x00187810: global destructors keyed to ZLIST::m_Id (28 bytes)

// 0x00440f20: ZLIST::GetProperties (12 bytes)
const ZPropertyInfo &ZLIST::GetProperties() const {
    return Info;
}

// 0x00440f2c: ZLIST::GetObjectId (12 bytes)
TypeID ZLIST::GetObjectId() const {
    return m_Id;
}

// 0x00440f38: ZLIST::GetObjectIdAndMask (28 bytes)
void ZLIST::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00440f54: ZLIST::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLIST::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00440f60: ZGeomValidator<ZLIST>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLIST>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00440f74: ZFactoryProducer<ZLIST>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZLIST>::Create(ZGEOMCLASSINFO &);

template ZLIST *znew_placement<ZLIST, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

