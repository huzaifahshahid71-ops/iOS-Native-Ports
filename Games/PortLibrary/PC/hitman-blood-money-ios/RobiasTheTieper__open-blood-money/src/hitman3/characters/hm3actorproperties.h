#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACTORPROPERTIES_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACTORPROPERTIES_H

struct REFTAB;

#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"

struct ZHM3ActorPropertiesLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZHM3ActorProperties : public ZSTDOBJ {
    friend struct cProperties;
    friend struct ZHM3ActorPropertiesLayoutCheck;
public:
    ZHM3ActorProperties(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3ActorProperties();
    virtual void ClassInit2();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void ClassInit();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    virtual REFTAB *GetKnownHitmanAses();
    bool IsKnownHitmanAs(REF rHitmanAs);
    float GetInspectionMultiplier(float distance);
    void ClassFrameUpdate();
    int32 ClassCommand(ZMSG Msg, void *pData);
    float GetRecognizeSpeedKnown() const { return m_fRecognizeSpeedKnown; }
    int32 GetForgetTime() const { return m_iForgetTime; }
private:
    REFTAB *m_prtKnownHitmanAses;   // 0x10
    float m_fRecognizeSpeedKnown;   // 0x14
    int32 m_iForgetTime;            // 0x18
    float m_fInspectionDistMin;     // 0x1c
    float m_fInspectionDistMax;     // 0x20
};

typedef char check_zhm3actorproperties_size[(sizeof(void *) != 4 || (sizeof(ZHM3ActorProperties) == 0x24)) ? 1 : -1];
typedef char check_zhm3actorproperties_align[(sizeof(void *) != 4 || (__alignof__(ZHM3ActorProperties) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3ActorPropertiesLayoutCheck {
    typedef char check_zhm3actorproperties_knownhitmanases_offset[((unsigned int)&(((ZHM3ActorProperties *)0)->m_prtKnownHitmanAses) == 0x10) ? 1 : -1];
    typedef char check_zhm3actorproperties_recognizespeed_offset[((unsigned int)&(((ZHM3ActorProperties *)0)->m_fRecognizeSpeedKnown) == 0x14) ? 1 : -1];
    typedef char check_zhm3actorproperties_forgettime_offset[((unsigned int)&(((ZHM3ActorProperties *)0)->m_iForgetTime) == 0x18) ? 1 : -1];
    typedef char check_zhm3actorproperties_inspectiondistmin_offset[((unsigned int)&(((ZHM3ActorProperties *)0)->m_fInspectionDistMin) == 0x1c) ? 1 : -1];
    typedef char check_zhm3actorproperties_inspectiondistmax_offset[((unsigned int)&(((ZHM3ActorProperties *)0)->m_fInspectionDistMax) == 0x20) ? 1 : -1];
};
#endif

#endif
