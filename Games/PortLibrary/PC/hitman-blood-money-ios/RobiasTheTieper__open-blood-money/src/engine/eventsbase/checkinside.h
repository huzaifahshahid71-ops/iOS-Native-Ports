#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_CHECKINSIDE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_CHECKINSIDE_H

#include "engine/geomsbase/cbaseevent.h"

class ZGEOM;
class ZLIST;

class CCheckInside : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CCheckInside();
    static ZPropertyInfo Info;
    virtual ~CCheckInside() {}
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void TimeUpdate();
    int32 Command(ZMSG Msg, void *pData);
    virtual void SendMessage(ZMSG Msg);
    static ZMSG s_msgActivate;
    static ZMSG s_msgDeActivate;
    friend class ZHM3LevelControlM12;
    friend class ZHM3LevelControlM02;
    friend class ZHM3LevelControlM03;
private:
    ZGEOM *GetTrackObj();
    bool IsInside(ZGEOM *pGeom);
    void CheckInsideGeom(ZGEOM *pGeom);
    void CheckInsideList(ZLIST *pList);
    REF m_TrackObj; // 0x30
    REF m_TargetObj; // 0x34
    ZMSG m_msgEnter; // 0x38
    ZMSG m_msgLeave; // 0x3a
    bool m_bHide; // 0x3c
    bool m_bUseCameraObject; // 0x3d
    bool m_bListBroadCast; // 0x3e
    bool m_bOneShot; // 0x3f
    bool m_bSendLeaveOnStart; // 0x40
    unsigned char unknown_041[0x3];
    REF m_rMainCamera; // 0x44
    ZMSG m_msgGetFollowGeom; // 0x48
    bool m_bIsInside; // 0x4a
    bool m_bFirstUpdate; // 0x4b
};

typedef char check_ccheckinside_size[(sizeof(void *) != 4 || (sizeof(CCheckInside) == 0x4c)) ? 1 : -1];

#endif
