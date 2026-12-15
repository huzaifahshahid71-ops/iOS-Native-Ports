#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/background/affectedbylightswitch.h"
#include "hitman3/background/lightflicker.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zlight.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZGEOM_LightFlicker_ClassInfo("ZGEOM_LightFlicker", sizeof(ZLightFlicker), 0,
    "LightFlicker", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZLightFlicker> ZLightFlicker_Producer("ZGEOM_LightFlicker", ZGEOM_LightFlicker_ClassInfo);
ZFactoryProducer<ZLightFlicker> ZLightFlicker_Producer2("LightFlicker", ZGEOM_LightFlicker_ClassInfo);

// 0x00300008: ZLightFlicker::ZLightFlicker (104 bytes)
ZLightFlicker::ZLightFlicker() : m_OnGeoms(1, 0), m_OffGeoms(1, 0) {
    m_bState = true;
    m_fTimeCounter = 1e38f;
    m_fDelay = 0.0f;
}

// 0x00300070: ZLightFlicker::~ZLightFlicker (80 bytes)
ZLightFlicker::~ZLightFlicker() {}

// 0x00300120: ZLightFlicker::Init (92 bytes)
void ZLightFlicker::Init() {
    m_pAffectedByLightSwitch = static_cast<ZAffectedByLightSwitch *>(m_pBaseGeom->FindEvent("AffectedByLightSwitch"));
    if (!m_iFlickerTime) {
        ActivateFrameUpdate(false);
    }
}

// 0x0030017c: ZLightFlicker::FrameUpdate (300 bytes)
void ZLightFlicker::FrameUpdate() {
    if (m_pAffectedByLightSwitch && !m_pAffectedByLightSwitch->m_bState) {
        return;
    }
    if (m_iFlickerTime) {
        if (m_fTimeCounter > m_iFlickerTime && m_bState) {
            DeactivateFrameUpdate();
            return;
        }
        m_fTimeCounter += g_pSysInterface->m_fActualTimeDelta;
    }
    if (m_fDelay > 0.0f) {
        m_fDelay -= g_pSysInterface->m_fActualTimeDelta;
    } else if (m_bState) {
        m_bState = false;
        Toggle();
        m_fDelay = (rand() % 101) * m_fOffTime * 0.01f;
    } else {
        m_bState = true;
        Toggle();
        m_fDelay = (rand() % 101) * m_fOnTime * 0.01f;
    }
}

// 0x003002a8: ZLightFlicker::SetActive (116 bytes)
void ZLightFlicker::SetActive(bool bState) {
    if (bState && m_fOffTime != 0.0f) {
        if (m_iFlickerTime && g_pSysInterface->m_lFrameCount < 3) {
            return;
        }
        m_fTimeCounter = 0.0f;
        ActivateFrameUpdate(false);
    } else {
        DeactivateFrameUpdate();
    }
}

// 0x0030031c: ZLightFlicker::Toggle (312 bytes)
void ZLightFlicker::Toggle() {
    if (m_pAffectedByLightSwitch) {
        m_pAffectedByLightSwitch->SetActiveAll(m_bState);
    } else if (m_OnGeoms.Count() <= 0 && m_OffGeoms.Count() <= 0) {
        ZGEOM *geom = m_pBaseGeom;
        SetActive(geom, m_bState);
    } else {
        if (&m_OnGeoms) {
            RefRun run;
            (&m_OnGeoms)->RunInitNxtRef(&run);
            REF geomRef = (&m_OnGeoms)->RunNxtRef(&run);
            while (run._RunPtr) {
                ZGEOM *geom = ZGEOM::RefToPtr(geomRef);
                SetActive(geom, m_bState);
                geomRef = (&m_OnGeoms)->RunNxtRef(&run);
            }
        }
        if (&m_OffGeoms) {
            RefRun run;
            (&m_OffGeoms)->RunInitNxtRef(&run);
            REF geomRef = (&m_OffGeoms)->RunNxtRef(&run);
            while (run._RunPtr) {
                ZGEOM *geom = ZGEOM::RefToPtr(geomRef);
                SetActive(geom, !m_bState);
                geomRef = (&m_OffGeoms)->RunNxtRef(&run);
            }
        }
    }
    PlaySound();
}

// 0x00300454: ZLightFlicker::SetActive (292 bytes)
void ZLightFlicker::SetActive(ZGEOM *pGeom, bool bState) {
    if (IsGeomType<ZLIGHT>(pGeom)) {
        if (pGeom->m_pBaseGeom->m_pExtraGeom->Active()) {
            if (bState) {
                static_cast<ZLIGHT *>(pGeom)->SetMultiplier(1.0f);
            } else {
                static_cast<ZLIGHT *>(pGeom)->SetMultiplier(0.0f);
            }
        }
    } else if (IsGeomType<ZENVIRONMENT>(pGeom)) {
        static_cast<ZENVIRONMENT *>(pGeom)->ToggleColor(bState);
    } else if (pGeom->Active()) {
        pGeom->Hide(!bState);
    }
}

// 0x00300578: ZLightFlicker::PlaySound (240 bytes)
void ZLightFlicker::PlaySound() {
    if (m_rSound) {
        M33 orientation = { 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f };
        V3 position;
        ZGEOM *geom = m_pBaseGeom;
        geom->GetPos(position);
        SREF soundRef = m_pBaseGeom->m_pBaseGeom->ParentGroup()->AddSound3d(orientation, position, m_rSound, 0, 0, 0);
        ZSoundObject *sound = static_cast<ZSoundObject *>(g_pEngineData->SRefToPtr(soundRef));
        if (sound) {
            sound->m_fLPCutOffFreq = 0.0f;
            sound->m_fInnerConeAngle = 120.0f;
            sound->m_OuterConeVolume = -60;
            sound->m_fOuterConeAngle = 170.0f;
        }
    }
}

// 0x00300668: __static_initialization_and_destruction_0 (612 bytes)

// 0x003008cc: global constructors keyed to ZGEOM_LightFlicker_ClassInfo (28 bytes)

// 0x003008e8: global destructors keyed to ZGEOM_LightFlicker_ClassInfo (28 bytes)

// 0x00460844: ZLightFlicker::GetProperties (12 bytes)
const ZPropertyInfo &ZLightFlicker::GetProperties() const {
    return Info;
}

// 0x00460850: ZFactoryProducer<ZLightFlicker>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZLightFlicker>::Create(ZROUTCLASSINFO &);

