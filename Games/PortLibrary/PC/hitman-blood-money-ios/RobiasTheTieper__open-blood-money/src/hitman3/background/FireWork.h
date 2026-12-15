#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FIREWORK_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FIREWORK_H

class ISerializerStream;
class ZGEOM;

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/serializerlib/ext_zmsg.h"
class ZGROUP;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class CFireworkGroupController : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
    friend struct CFireworkGroupControllerLayoutCheck;

public:
    CFireworkGroupController();
    virtual ~CFireworkGroupController();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivateGroup;
    void CopyData(ZEventBase *pSource);
    bool PostLoad(ISerializerStream &stream);
    void FrameUpdate();
    void Init();
    void ActivateGroup();

private:
    float m_fActivationPeriod;      // 0x30
    bool m_bRunAtStartup;           // 0x34
    bool m_bFirstRun;               // 0x35
    unsigned char unknown_036[2];   // 0x36 alignment
    float m_fLastActivationTime;    // 0x38
};

#if defined(OPENBLOOD_TARGET_PS2)
struct CFireworkGroupControllerLayoutCheck {
    typedef char check_activationperiod_offset[((unsigned int)&(((CFireworkGroupController *)0)->m_fActivationPeriod) == 0x30) ? 1 : -1];
    typedef char check_runatstartup_offset[((unsigned int)&(((CFireworkGroupController *)0)->m_bRunAtStartup) == 0x34) ? 1 : -1];
    typedef char check_firstrun_offset[((unsigned int)&(((CFireworkGroupController *)0)->m_bFirstRun) == 0x35) ? 1 : -1];
    typedef char check_lastactivationtime_offset[((unsigned int)&(((CFireworkGroupController *)0)->m_fLastActivationTime) == 0x38) ? 1 : -1];
};
#endif

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_cfireworkgroupcontroller_size[(sizeof(CFireworkGroupController) == 0x3c) ? 1 : -1];
typedef char check_cfireworkgroupcontroller_align[(__alignof__(CFireworkGroupController) == 4) ? 1 : -1];
#endif

class CFireworkBox : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend struct CFireworkBoxLayoutCheck;

public:
    CFireworkBox();
    virtual ~CFireworkBox();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivateGroup;
    static ZMessageResolver m_msgActivate;
    void CopyData(ZEventBase *pSource);
    bool PostLoad(ISerializerStream &stream);
    int32 Command(ZMSG Msg, void *pData);
    void FrameUpdate();
    void Init();
    void ActivateFirework();
    void CalculateRandomCone(float *m0);

private:
    REF m_rVisibilityBox;              // 0x30 serialized visibility box reference
    REF m_rFireWorkEffectGroup;        // 0x34 serialized effect group reference
    float m_fActivationPeriod;         // 0x38
    int m_nNumbeOfShots;               // 0x3c recovered spelling
    float m_fConeAngle;                // 0x40
    float m_fRandomHeight;             // 0x44
    bool m_bShootAtActivation;         // 0x48
    unsigned char unknown_049[3];      // 0x49 alignment before the counter
    int m_nShotCounter;                // 0x4c
    float m_fLastActivationTime;       // 0x50
};

#if defined(OPENBLOOD_TARGET_PS2)
struct CFireworkBoxLayoutCheck {
    typedef char check_visibilitybox_offset[((unsigned int)&(((CFireworkBox *)0)->m_rVisibilityBox) == 0x30) ? 1 : -1];
    typedef char check_fireworkeffectgroup_offset[((unsigned int)&(((CFireworkBox *)0)->m_rFireWorkEffectGroup) == 0x34) ? 1 : -1];
    typedef char check_boxactivationperiod_offset[((unsigned int)&(((CFireworkBox *)0)->m_fActivationPeriod) == 0x38) ? 1 : -1];
    typedef char check_numbeofshots_offset[((unsigned int)&(((CFireworkBox *)0)->m_nNumbeOfShots) == 0x3c) ? 1 : -1];
    typedef char check_coneangle_offset[((unsigned int)&(((CFireworkBox *)0)->m_fConeAngle) == 0x40) ? 1 : -1];
    typedef char check_randomheight_offset[((unsigned int)&(((CFireworkBox *)0)->m_fRandomHeight) == 0x44) ? 1 : -1];
    typedef char check_shootatactivation_offset[((unsigned int)&(((CFireworkBox *)0)->m_bShootAtActivation) == 0x48) ? 1 : -1];
    typedef char check_shotcounter_offset[((unsigned int)&(((CFireworkBox *)0)->m_nShotCounter) == 0x4c) ? 1 : -1];
    typedef char check_boxlastactivationtime_offset[((unsigned int)&(((CFireworkBox *)0)->m_fLastActivationTime) == 0x50) ? 1 : -1];
};
#endif

typedef char check_cfireworkbox_size[(sizeof(void *) != 4 || (sizeof(CFireworkBox) == 0x54)) ? 1 : -1];
typedef char check_cfireworkbox_align[(sizeof(void *) != 4 || (__alignof__(CFireworkBox) == 4)) ? 1 : -1];

#endif
