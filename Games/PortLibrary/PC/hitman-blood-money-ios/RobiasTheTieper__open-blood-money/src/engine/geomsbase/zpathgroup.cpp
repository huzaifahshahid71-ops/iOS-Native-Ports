#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zpathgroup.h"
#include "engine/zstdlib/zmath.h"

TypeID ZPATHGROUP::m_Id = 0;
TypeID ZPATHGROUP::m_Mask = 0;
ZFactoryProducer<ZPATHGROUP> ZPATHGROUP_Producer(0x1000de,
    ZGEOMCLASSINFO("ZPATHGROUP", sizeof(ZPATHGROUP), 0, 0x1000de, 0, "ZGROUP",
        ZGeomValidator<ZPATHGROUP>::SetTypeIDAndMask, &ZPATHGROUP::m_Id, &ZPATHGROUP::m_Mask));
ZGEOMCLASSINFO &ZPATHGROUP::m_OldClassInfo = ZPATHGROUP_Producer.m_Data;

// 0x0018cb78: ZPATHGROUP::ZPATHGROUP (88 bytes)
ZPATHGROUP::ZPATHGROUP(const char *Name, ZBaseGeom *pBaseGeom) : ZGROUP(Name, pBaseGeom) {
    m_prtLines = new REFTAB(8, 0);
}

// 0x0018cbd0: ZPATHGROUP::~ZPATHGROUP (160 bytes)
ZPATHGROUP::~ZPATHGROUP() {
    if (m_prtLines) {
        RefRun run;
        m_prtLines->RunInitNxtRef(&run);
        REF rLine = m_prtLines->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM::RefToPtr(rLine)->Delete();
            rLine = m_prtLines->RunNxtRef(&run);
        }
    }
    delete m_prtLines;
}

// 0x0018cc70: ZPATHGROUP::~ZPATHGROUP (168 bytes)

// 0x0018cd18: ZPATHGROUP::ClassInit (36 bytes)
void ZPATHGROUP::ClassInit() {
    Hide(true);
}

// 0x0018cd3c: ZPATHGROUP::CreatePath (304 bytes)
void ZPATHGROUP::CreatePath() {
    const ZBaseGeom *pGeom;
    V3 vPos1;
    bool bFirst = true;
    int32 Count = 0;

    for (pGeom = m_pBaseGeom; pGeom; RecurGetNext(&pGeom)) {
        if (pGeom != m_pBaseGeom) {
            Count++;
            if (bFirst) {
                vsetzero(vPos1);
                pGeom->GetRootPoint(vPos1);
                bFirst = false;
            } else {
                V3 vPos2;
                vsetzero(vPos2);
                pGeom->GetRootPoint(vPos2);
                v3copy(vPos1, vPos2);
            }
        }
    }

    if (Count == 1) {
        for (pGeom = m_pBaseGeom; pGeom; RecurGetNext(&pGeom)) {
            if (pGeom != m_pBaseGeom) {
                M33 m;
                V3 s;
                V3 v;
                pGeom->GetRootTM(m, v);
                zmath::vset(s, 100.0f, 0.0f, 100.0f);
                break;
            }
        }
    }
}

// 0x0018ce6c: ZPATHGROUP::RemovePath (132 bytes)
void ZPATHGROUP::RemovePath() {
    if (m_prtLines) {
        RefRun run;
        m_prtLines->RunInitNxtRef(&run);
        REF rLine = m_prtLines->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM::RefToPtr(rLine)->Delete();
            rLine = m_prtLines->RunNxtRef(&run);
        }
    }
    m_prtLines->Clear();
}

// 0x0018cef0: __static_initialization_and_destruction_0 (340 bytes)

// 0x0018d044: global constructors keyed to ZPATHGROUP::m_Id (28 bytes)

// 0x0018d060: global destructors keyed to ZPATHGROUP::m_Id (28 bytes)

// 0x00441640: ZPATHGROUP::GetProperties (12 bytes)
const ZPropertyInfo &ZPATHGROUP::GetProperties() const {
    return Info;
}

// 0x0044164c: ZPATHGROUP::GetObjectId (12 bytes)
TypeID ZPATHGROUP::GetObjectId() const {
    return m_Id;
}

// 0x00441658: ZPATHGROUP::GetObjectIdAndMask (28 bytes)
void ZPATHGROUP::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441674: ZPATHGROUP::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZPATHGROUP::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZPATHGROUP>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441694: ZFactoryProducer<ZPATHGROUP>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZPATHGROUP>::Create(ZGEOMCLASSINFO &);

template ZPATHGROUP *znew_placement<ZPATHGROUP, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

