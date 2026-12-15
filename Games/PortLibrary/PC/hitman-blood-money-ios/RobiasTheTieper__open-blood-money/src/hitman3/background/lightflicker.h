#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_LIGHTFLICKER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_LIGHTFLICKER_H
#include "openblood/engine_types.h"

class ZAffectedByLightSwitch;
class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZLightFlicker : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZLightFlicker();
    virtual ~ZLightFlicker();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void FrameUpdate();
    void SetActive(bool bState);
    void Toggle();
    void SetActive(ZGEOM *pGeom, bool bState);
    void PlaySound();

    static ZPropertyInfo Info;

private:
    AUDIOREF m_rSound;
    REFTAB m_OnGeoms;
    REFTAB m_OffGeoms;
    float m_fOnTime;
    float m_fOffTime;
    uint8 m_iFlickerTime;
    ZAffectedByLightSwitch *m_pAffectedByLightSwitch;
    bool m_bState;
    float m_fDelay;
    float m_fTimeCounter;
};

typedef char check_zlightflicker_size[(sizeof(void *) != 4 || (sizeof(ZLightFlicker) == 0x88)) ? 1 : -1];

#endif
