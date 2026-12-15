#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/zelevatorbound.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/zstring.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"

TypeID ZELEVATORBOUND::m_Id = 0;
TypeID ZELEVATORBOUND::m_Mask = 0;
ZFactoryProducer<ZELEVATORBOUND> ZELEVATORBOUND_Producer(0x200112,
    ZGEOMCLASSINFO("ZELEVATORBOUND", sizeof(ZELEVATORBOUND), 0, 0x200112, 0, "ZSTDOBJ",
        ZGeomValidator<ZELEVATORBOUND>::SetTypeIDAndMask, &ZELEVATORBOUND::m_Id, &ZELEVATORBOUND::m_Mask));
ZGEOMCLASSINFO &ZELEVATORBOUND::m_OldClassInfo = ZELEVATORBOUND_Producer.m_Data;

// 0x003035e0: ZELEVATORBOUND::PostLoad (40 bytes)
// Elevator bounds suppress drawing and clear collision bits; the serializer
// stream is unused by the shipped body.
bool ZELEVATORBOUND::PostLoad(ISerializerStream &stream) {
    m_pBaseGeom->SetControl(BASEGEOM_NoDraw, BASEGEOM_ColiBits);
    return true;
}

// 0x00303608: ZELEVATORBOUND::ZELEVATORBOUND (88 bytes)
ZELEVATORBOUND::ZELEVATORBOUND(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_bHasTopBox = false;
    FillV3(m_vTopBoxSize, 0.0f);
    FillV3(m_vTopBoxCenter, 0.0f);
}

// 0x00303660: ZELEVATORBOUND::~ZELEVATORBOUND (36 bytes)
ZELEVATORBOUND::~ZELEVATORBOUND() {}

// 0x00303684: ZELEVATORBOUND::~ZELEVATORBOUND (52 bytes)

// 0x003036b8: ZELEVATORBOUND::GetBoundTreeType (8 bytes)
eGlobalTreeType ZELEVATORBOUND::GetBoundTreeType() { return GT_None; }

// 0x003036c0: ZELEVATORBOUND::CalcCenSize (456 bytes)
void ZELEVATORBOUND::CalcCenSize() {
    ZSTDOBJ::CalcCenSize();
    ZGROUP *pParent = Parent();
    while (pParent && pParent != g_pEngineData->m_pRoot) {
        if ((pParent->Control() & BASEGEOM_Dynamic) || pParent->FindEvent("ElevatorHouse"))
            break;
        pParent = pParent->Parent();
    }
    const ZBaseGeom *pBaseGeom = 0;
    ZGEOM *pHatch = 0;
    for (pBaseGeom = pParent->m_pBaseGeom; pBaseGeom; pParent->RecurGetNext(&pBaseGeom)) {
        if (!pBaseGeom) {
            continue;
        }
        if (!stristr(pBaseGeom->m_pExtraGeom->m_pBaseGeom->Name(), "hatch")) {
            continue;
        }
        pHatch = pBaseGeom->m_pExtraGeom;
        break;
    }
    if (!pHatch) {
        return;
    }
    V3 s0;
    V3 c0;
    v3copy(s0, m_pBaseGeom->Size());
    v3copy(m_vTopBoxSize, s0);
    m_vTopBoxSize[1] = 50.0f;
    v3copy(c0, m_pBaseGeom->Cen());
    v3copy(m_vTopBoxCenter, c0);
    m_vTopBoxCenter[1] = s0[1] * 2.0f + 50.0f;
    s0[1] = s0[1] + 50.0f;
    c0[1] = c0[1] + 50.0f;
    SetRadius(vlen(s0) + 1.0f);
    SetSize(s0);
    SetCen(c0);
}

// 0x00303888: __static_initialization_and_destruction_0 (340 bytes)

// 0x003039dc: global constructors keyed to ZELEVATORBOUND::m_Id (28 bytes)

// 0x003039f8: global destructors keyed to ZELEVATORBOUND::m_Id (28 bytes)

// 0x00460d4c: ZELEVATORBOUND::GetProperties (12 bytes)
const ZPropertyInfo &ZELEVATORBOUND::GetProperties() const {
    return Info;
}

// 0x00460d58: ZELEVATORBOUND::GetObjectId (12 bytes)
TypeID ZELEVATORBOUND::GetObjectId() const {
    return m_Id;
}

// 0x00460d64: ZELEVATORBOUND::GetObjectIdAndMask (28 bytes)
void ZELEVATORBOUND::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00460d80: ZELEVATORBOUND::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZELEVATORBOUND::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00460d8c: ZGeomValidator<ZELEVATORBOUND>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZELEVATORBOUND>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00460da0: ZFactoryProducer<ZELEVATORBOUND>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZELEVATORBOUND>::Create(ZGEOMCLASSINFO &);

// 0x00460de8: znew_placement<ZELEVATORBOUND, char const*, ZBaseGeom*> (48 bytes)
template ZELEVATORBOUND *znew_placement<ZELEVATORBOUND, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

