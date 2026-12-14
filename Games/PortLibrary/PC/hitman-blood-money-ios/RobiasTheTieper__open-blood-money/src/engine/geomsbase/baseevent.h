#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_BASEEVENT_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_BASEEVENT_H

#include "engine/system/debugbreak.h"
#include "engine/enginedata/eventbuffer.h"
#include "openblood/engine_types.h"

class ISerializerStream;
class IInputSerializerStream;
class IOutputSerializerStream;
class ZGEOM;
class ZBaseGeom;
class ZCheckPointBuffer;
struct ZScheduledEvent;

#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/camera/basecamera.h"
#include "engine/serializerlib/rtp.h"
#include "common/basic/list.h"

namespace RTP { struct ZPropertyInfo; }
class ZEventBase : public RTP::cBase, public ZListNode<ZEventBase, 0> {
public:
    static void operator delete(void *pEvent) {
        ZDebugBreak();
        ZEventBuffer::Instance().FreeEventRam(static_cast<ZEventBase *>(pEvent));
    }
    enum EStatus {
        STATUS_New = 0,
        STATUS_Init = 1,
        STATUS_Init2 = 2,
        STATUS_Loaded = 3,
        STATUS_PostInit = 4,
        STATUS_PostInit2 = 5,
        STATUS_Remove = 6,
        STATUS_End = 7,
        STATUS_OK = 5
    };

    enum ERoutCase {
        ROUTCASE_TimeUpdate = 0x8,
        ROUTCASE_FrameUpdate = 0x10,
        ROUTCASE_Command = 0x20,
        ROUTCASE_FrameUpdateWhenPaused = 0x100,
        ROUTCASE_ScheduleUpdate = 0x1000
    };

    ZEventBase();
    virtual ~ZEventBase();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual EEventPriority GetEventPriority() const;
    virtual void Init();
    virtual void Init2();
    virtual void PostInit();
    virtual void PostInit2();
    virtual void CopyData(ZEventBase *pSource);
    virtual const char *EventName();
    virtual void ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom);
    virtual void PreSaveGame();
    virtual void RegisterInstance(uint32 lInstanceCount);
    virtual void CheckPointSave(ZCheckPointBuffer &CheckPointSave);
    virtual void CheckPointLoad(ZCheckPointBuffer &CheckPointLoad);
    virtual void Reset();
    virtual void TimeUpdate();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual int32 DoEvent(int32 lType, int32 lParam, void *pData);
    virtual void End();
    virtual void EditorCommand(ZMSG Msg, void *pData);
    virtual void Remove();
    virtual void SchedUpdate();

    static ZEventBase *DoInit(ZEventBase *event);
    static ZEventBase *ChangeStatus(ZEventBase *event, EStatus status, bool allowed_to_destroy);
    void Delete();
    int32 Call(uint32 Case, void *Param1, int32 Param2);
    bool SkipSave() const;
    void OnlyUpdateMe(bool bOnlyMe);
    void ChangeEventActivity();
    void ActivateTimeUpdate(float timer_interval);
    void ActivateFrameUpdate(bool run_when_pause);
    void DeactivateFrameUpdate();
    void DeactivateTimeUpdate();
    void DeactivateScheduleUpdate();
    REF GetRef() const { return m_Ref; }
    bool IsRunning() const { return m_Status >= STATUS_Init && m_Status <= STATUS_PostInit2; }
    ZGEOM *GetBaseGeom() const { return m_pBaseGeom; }

    static ZPropertyInfo Info;
    static EStatus m_DefaultStatus;
    static uint32 m_DirectRef;

    // 0x04 is the list node base, ZListNode<ZEventBase, 0>
    REF m_Ref;                         // 0x0c
    float m_TimerInterval;             // 0x10
    TIMETYPE m_fTimePassed;            // 0x14
    uint32 m_lRoutCases;               // 0x18
    uint32 m_lEventLists;              // 0x1c
    uint8 m_ClassCall;                 // 0x20
    uint8 m_Status;                    // 0x21
    uint16 m_lEventAllocSize;          // 0x22
    ZGEOM *m_pBaseGeom;                // 0x24 geometry the event is attached to
    ZScheduledEvent *m_pScheduleEvent; // 0x28 scheduled event, if any
};

typedef char check_zeventbase_size[(sizeof(void *) != 4 || (sizeof(ZEventBase) == 0x2c)) ? 1 : -1];
typedef char check_zeventbase_align[(sizeof(void *) != 4 || (__alignof__(ZEventBase) == 4)) ? 1 : -1];

#include "engine/globals/classinfo.h"
#include "common/basic/zfactory.h"

struct ZROUTCLASSINFO : ZNonResourceClassInfo {
    ZROUTCLASSINFO(const char *szClassInfoName, uint32 lSize, const char *szParameters, const char *szRoutName,
        const char *szGeomName, int32 lPrio, uint32 lRoutCases, const char *)
        : ZNonResourceClassInfo(szClassInfoName, CIT_RoutClass, lSize, szParameters) {
        m_szRoutName = szRoutName;
        m_szGeomName = szGeomName;
        m_lPrio = lPrio;
        m_lRoutCases = lRoutCases;
    }

    const char *m_szRoutName;
    const char *m_szGeomName;
    int32 m_lPrio;
    uint32 m_lRoutCases;
    uint16 m_iClassInfoNr;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zroutclassinfo_size[(sizeof(ZROUTCLASSINFO) == 0x34) ? 1 : -1];
typedef char check_zroutclassinfo_name_offset[((unsigned int)&(((ZROUTCLASSINFO *)0)->m_szRoutName) == 0x20) ? 1 : -1];
typedef char check_zroutclassinfo_cases_offset[((unsigned int)&(((ZROUTCLASSINFO *)0)->m_lRoutCases) == 0x2c) ? 1 : -1];
#endif

class ZBaseConRout : public ZEventBase {
public:
    struct ZRoutCreator {};
    typedef ZProductDescription<ZBaseConRout, const char *, 16, ZROUTCLASSINFO, ZRoutCreator> ProductDescription;

    static ZFactory<ZBaseConRout> &GetFactory();
    virtual ~ZBaseConRout();
    virtual const char *EventName();
    virtual int32 DoEvent(int32 lType, int32 lParam, void *pData);
    virtual void InitBaseConRout(ZROUTCLASSINFO *pRoutClassInfo);
    virtual int32 UnknownCommand(ZMSG Msg, void *pData);

    ZROUTCLASSINFO *m_pRoutClassInfo;  // 0x2c
};

typedef char check_zbaseconrout_size[(sizeof(void *) != 4 || (sizeof(ZBaseConRout) == 0x30)) ? 1 : -1];

#endif
