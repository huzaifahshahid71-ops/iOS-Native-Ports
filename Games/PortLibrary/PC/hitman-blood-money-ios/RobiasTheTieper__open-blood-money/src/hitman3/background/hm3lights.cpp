#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/hm3lights.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/serializerlib/ext_zmsg.h"

ZROUTCLASSINFO ZGEOM_LightOnOff_ClassInfo("ZGEOM_LightOnOff", sizeof(CLightOnOff), 0,
    "LightOnOff", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CLightOnOff> CLightOnOff_Producer("ZGEOM_LightOnOff", ZGEOM_LightOnOff_ClassInfo);
ZFactoryProducer<CLightOnOff> CLightOnOff_Producer2("LightOnOff", ZGEOM_LightOnOff_ClassInfo);
ZMessageResolver CLightOnOff::m_msgActivate("Activate");
ZMessageResolver CLightOnOff::m_msgDeactivate("Deactivate");

// 0x002f8378: CLightOnOff::CLightOnOff (48 bytes)
CLightOnOff::CLightOnOff() {}

// 0x002f83a8: CLightOnOff::Init (8 bytes)
void CLightOnOff::Init() {}

// 0x002f83b0: CLightOnOff::Command (300 bytes)
int32 CLightOnOff::Command(ZMSG Msg, void *pData) {
    if (IsGeomType<ZENVIRONMENT>(m_pBaseGeom)) {
        ZENVIRONMENT *environment = static_cast<ZENVIRONMENT *>(m_pBaseGeom);
        bool enabled;
        if (Msg == m_msgActivate) {
            enabled = true;
        } else if (Msg == m_msgDeactivate) {
            enabled = false;
        } else {
            return 0;
        }
        environment->ToggleColor(enabled);
    } else if (IsGeomType<ZLIGHT>(m_pBaseGeom)) {
        ZLIGHT *light = static_cast<ZLIGHT *>(m_pBaseGeom);
        if (Msg == m_msgActivate) {
            light->Enable();
        } else if (Msg == m_msgDeactivate) {
            light->Disable();
        }
    } else {
        if (Msg == m_msgActivate) {
            m_pBaseGeom->MakeActive();
        } else if (Msg == m_msgDeactivate) {
            m_pBaseGeom->MakeInactive();
        }
    }
    return 0;
}

// 0x002f84dc: __static_initialization_and_destruction_0 (776 bytes)

// 0x002f87e4: global constructors keyed to ZGEOM_LightOnOff_ClassInfo (28 bytes)

// 0x002f8800: global destructors keyed to ZGEOM_LightOnOff_ClassInfo (28 bytes)

// 0x0045fa78: CLightOnOff::~CLightOnOff (36 bytes)
CLightOnOff::~CLightOnOff() {}

// 0x0045fadc: CLightOnOff::GetProperties (12 bytes)
const ZPropertyInfo &CLightOnOff::GetProperties() const {
    return Info;
}

// 0x0045fae8: ZFactoryProducer<CLightOnOff>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CLightOnOff>::Create(ZROUTCLASSINFO &);

