#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZANIMSEQUENCE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZANIMSEQUENCE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/reftab.h"
class ZGEOM;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZAnimSequence : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZAnimSequence();
    virtual ~ZAnimSequence();
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init2();
    void AddRemapGeom(REF rOriginal, REF rDuplicate);
    REF GetRemapGeom(REF rOriginal);
    void PreToRun();
    void RunToPost();
    void StartSequence();
    void StopSequence();
    void SwitchSequenceObjects(REFTAB *prtSrc1, REFTAB *prtSrc2);
private:
    void RefTabSub(REFTAB *prtDiff, REFTAB *prtSrc1, REFTAB *prtSrc2) const;
    ZMSG m_msgActivate; // 0x30
    ZMSG m_msgSetPostLevel; // 0x32
    REFTAB m_ObjectsPre; // 0x34
    REFTAB m_ObjectsRun; // 0x50
    REFTAB m_ObjectsPost; // 0x6c
    REF m_rOriginalAlign; // 0x88
    REF m_rSequenceAlign; // 0x8c
    float m_fRunningTime; // 0x90
    bool m_bDuplicate; // 0x94
    unsigned char unknown_095[3];
    TIMETYPE m_fActivateTime; // 0x98
    bool m_bRunning; // 0x9c
    unsigned char unknown_09d[3];
    REFTAB m_RefRemap; // 0xa0
};

#endif
