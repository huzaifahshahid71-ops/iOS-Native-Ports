#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/affectedbylightswitch.h"
#include "hitman3/background/lightflicker.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zlight.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/geomsbase/zroom.h"

ZROUTCLASSINFO ZGROUP_AffectedByLightSwitch_ClassInfo("ZGROUP_AffectedByLightSwitch", sizeof(ZAffectedByLightSwitch), 0,
    "AffectedByLightSwitch", "ZGROUP", 0, 0, 0);
ZFactoryProducer<ZAffectedByLightSwitch> ZAffectedByLightSwitch_Producer(
    "ZGROUP_AffectedByLightSwitch", ZGROUP_AffectedByLightSwitch_ClassInfo);
ZFactoryProducer<ZAffectedByLightSwitch> ZAffectedByLightSwitch_Producer2(
    "AffectedByLightSwitch", ZGROUP_AffectedByLightSwitch_ClassInfo);
ZMessageResolver ZAffectedByLightSwitch::s_msgSetActive("SetActive");
ZMessageResolver ZAffectedByLightSwitch::s_msgActivate("Activate");
ZMessageResolver ZAffectedByLightSwitch::s_msgDeactivate("Deactivate");

// 0x002f3490: ZAffectedByLightSwitch::ZAffectedByLightSwitch (92 bytes)
ZAffectedByLightSwitch::ZAffectedByLightSwitch() : m_OnGeoms(1, 0), m_OffGeoms(1, 0) {
    m_bState = true;
    m_bAssigned = false;
}

// 0x002f34ec: ZAffectedByLightSwitch::~ZAffectedByLightSwitch (80 bytes)
ZAffectedByLightSwitch::~ZAffectedByLightSwitch() {}

// 0x002f359c: ZAffectedByLightSwitch::Init (400 bytes)
void ZAffectedByLightSwitch::Init() {
    if (m_OnGeoms.Count() <= 0 && m_OffGeoms.Count() <= 0) {
        if (IsGeomType<ZROOM>(GetBaseGeom())) {
            Remove();
            return;
        }
        m_OnGeoms.Add(GetBaseGeom()->GetRef());
    }
    if (&m_OnGeoms) {
        RefRun run;
        (&m_OnGeoms)->RunInitNxtRef(&run);
        REF geomRef = (&m_OnGeoms)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!geomRef || !ZGEOM::RefToPtr(geomRef)) {
                (&m_OnGeoms)->RunDelRef(&run);
            }
            geomRef = (&m_OnGeoms)->RunNxtRef(&run);
        }
    }
    if (&m_OffGeoms) {
        RefRun run;
        (&m_OffGeoms)->RunInitNxtRef(&run);
        REF geomRef = (&m_OffGeoms)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!geomRef || !ZGEOM::RefToPtr(geomRef)) {
                (&m_OffGeoms)->RunDelRef(&run);
            }
            geomRef = (&m_OffGeoms)->RunNxtRef(&run);
        }
    }
    m_bState = true;
}

// 0x002f372c: ZAffectedByLightSwitch::PostInit (24 bytes)
void ZAffectedByLightSwitch::PostInit() {
    SetActiveAll(m_bState);
}

// 0x002f3744: ZAffectedByLightSwitch::Command (100 bytes)
int32 ZAffectedByLightSwitch::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgSetActive) {
        SetActive(pData != 0);
    } else if (Msg == s_msgActivate) {
        SetActive(true);
    } else if (Msg == s_msgDeactivate) {
        SetActive(false);
    }
    return 0;
}

// 0x002f37a8: ZAffectedByLightSwitch::SetActive (136 bytes)
void ZAffectedByLightSwitch::SetActive(bool bState) {
    m_bState = bState;
    SetActiveAll(bState);
    if (!g_pEngineData->m_LoadingGame) {
        ZLightFlicker *flicker = static_cast<ZLightFlicker *>(m_pBaseGeom->FindEvent("LightFlicker"));
        if (flicker) {
            flicker->SetActive(bState);
        }
    }
}

// 0x002f3830: ZAffectedByLightSwitch::SetActive (340 bytes)
void ZAffectedByLightSwitch::SetActive(ZGEOM *pGeom, bool bState) {
    if (!pGeom) {
        ZDebugBreak();
    }
    if (IsGeomType<ZENVIRONMENT>(pGeom)) {
        static_cast<ZENVIRONMENT *>(pGeom)->ToggleColor(bState);
        return;
    }
    if (IsGeomType<ZParticleEmitter>(pGeom)) {
        if (bState) {
            pGeom->SendCommand(g_pEngineData->RegisterZMsg("Activate", 0, 0, 0), 0, 0);
        }
    } else if (IsGeomType<ZLIGHT>(pGeom)) {
        pGeom->Activate(bState);
    }
    if (bState) {
        pGeom->MakeActive();
    } else {
        pGeom->MakeInactive();
    }
}

// 0x002f3984: ZAffectedByLightSwitch::SetActiveAll (252 bytes)
void ZAffectedByLightSwitch::SetActiveAll(bool bState) {
    if (&m_OnGeoms) {
        RefRun run;
        (&m_OnGeoms)->RunInitNxtRef(&run);
        REF geomRef = (&m_OnGeoms)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *geom = ZGEOM::RefToPtr(geomRef);
            if (geom) {
                SetActive(geom, bState);
            }
            geomRef = (&m_OnGeoms)->RunNxtRef(&run);
        }
    }
    if (&m_OffGeoms) {
        RefRun run;
        (&m_OffGeoms)->RunInitNxtRef(&run);
        REF geomRef = (&m_OffGeoms)->RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *geom = ZGEOM::RefToPtr(geomRef);
            if (geom) {
                SetActive(geom, !bState);
            }
            geomRef = (&m_OffGeoms)->RunNxtRef(&run);
        }
    }
}

// 0x002f3a80: __static_initialization_and_destruction_0 (852 bytes)

// 0x002f3dd4: global constructors keyed to ZGROUP_AffectedByLightSwitch_ClassInfo (28 bytes)

// 0x002f3df0: global destructors keyed to ZGROUP_AffectedByLightSwitch_ClassInfo (28 bytes)

// 0x0045f4cc: ZAffectedByLightSwitch::GetProperties (12 bytes)
const ZPropertyInfo &ZAffectedByLightSwitch::GetProperties() const {
    return Info;
}

// 0x0045f4d8: ZFactoryProducer<ZAffectedByLightSwitch>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZAffectedByLightSwitch>::Create(ZROUTCLASSINFO &);

