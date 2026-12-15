#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CHECKINSIDEMULTI_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CHECKINSIDEMULTI_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class HM3CheckInsideMulti : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    HM3CheckInsideMulti();
    virtual ~HM3CheckInsideMulti();
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void TimeUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void ZeroBit(int32 nBitIdx, int32 &BitField);
    void SetBit(int32 nBitIdx, int32 &BitField);
    bool GetBit(int32 nBitIdx, int32 &BitField);

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgDeactivate;

private:
    REFTAB m_ActorList;
    REF m_rReceiver;
    ZMSG m_msgEnter;
    ZMSG m_msgLeave;
    bool m_bHide;
    bool m_bSendToTrackObjs;
    int32 m_nInside;
    bool m_bActive;
};

typedef char check_hm3checkinsidemulti_size[(sizeof(void *) != 4 || (sizeof(HM3CheckInsideMulti) == 0x60)) ? 1 : -1];

#endif
