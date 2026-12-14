#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/debugbreak.h"
#include "hitman3/background/zonecontrol.h"
#include "engine/geomsbase/zroom.h"
#include "openblood/crt.h"

static const uint32 s_ZoneMasks[9] = { 0, 1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80 };

ZROUTCLASSINFO ZGEOM_ZoneControl_ClassInfo("ZGEOM_ZoneControl", sizeof(ZZoneControl), 0,
    "ZoneControl", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZZoneControl> ZZoneControl_Producer("ZGEOM_ZoneControl", ZGEOM_ZoneControl_ClassInfo);
ZFactoryProducer<ZZoneControl> ZZoneControl_Producer2("ZoneControl", ZGEOM_ZoneControl_ClassInfo);

// 0x002d8318: ZZoneControl::ZZoneControl (64 bytes)
ZZoneControl::ZZoneControl() : m_eZone(0), m_Rooms(2, 0) {}

// 0x002d8358: ZZoneControl::~ZZoneControl (72 bytes)
ZZoneControl::~ZZoneControl() {}

// 0x002d83f8: ZZoneControl::Init (416 bytes)
void ZZoneControl::Init() {
    REF r;
    RefRun RRun;
    if (&m_Rooms) {
        (&m_Rooms)->RunInitNxtRef(&RRun);
        r = (&m_Rooms)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *p = ZGEOM::RefToPtr(r);
            if (!p) {
                (&m_Rooms)->RunDelRef(&RRun);
            } else if (!IsGeomType<ZROOM>(p)) {
                (&m_Rooms)->RunDelRef(&RRun);
                if (IsGeomType<ZGROUP>(p)) {
                    for (ZBaseGeom *pBaseGeom = p->m_pBaseGeom; pBaseGeom;
                        p->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
                        ZGEOM *pChild = pBaseGeom->m_pExtraGeom;
                        if (pChild != p && IsGeomType<ZROOM>(pChild)) {
                            m_Rooms.Add(pChild->GetRef());
                        }
                    }
                }
            }
            r = (&m_Rooms)->RunNxtRef(&RRun);
        }
    }
}

// 0x002d8598: ZZoneControl::GetZone (12 bytes)
void ZZoneControl::GetZone(ESecurityZone_PATCH &zone) {
    ZDebugBreak();
}

// 0x002d85a4: ZZoneControl::SetZone (44 bytes)
void ZZoneControl::SetZone(const ESecurityZone_PATCH &zone) {
    if (zone == 0) {
        m_eZone = 0;
    } else {
        m_eZone = s_ZoneMasks[zone];
    }
}

// 0x002d85d0: ZZoneControl::CopyData (24 bytes)
void ZZoneControl::CopyData(ZEventBase *pSource) {
    memcpy(this, pSource, sizeof(m_eZone));
}

// 0x002d85e8: ZZoneControl::IsRoomInList (56 bytes)
bool ZZoneControl::IsRoomInList(ZROOM *rRoom) {
    return m_Rooms.Exists(rRoom->GetRef());
}

// 0x002d8620: __static_initialization_and_destruction_0 (612 bytes)

// 0x002d8884: global constructors keyed to ZGEOM_ZoneControl_ClassInfo (28 bytes)

// 0x002d88a0: global destructors keyed to ZGEOM_ZoneControl_ClassInfo (28 bytes)

// 0x0045dd7c: ZZoneControl::GetProperties (12 bytes)
const ZPropertyInfo &ZZoneControl::GetProperties() const {
    return Info;
}

// 0x0045dd88: ZFactoryProducer<ZZoneControl>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZZoneControl>::Create(ZROUTCLASSINFO &);

