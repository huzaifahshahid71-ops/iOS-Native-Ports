#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/skipsavegroup.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"

uint32 ZEventBase::m_DirectRef = 0;
ZEventBase::EStatus ZEventBase::m_DefaultStatus = ZEventBase::STATUS_New;

// 0x00174238: ZEventBase::ZEventBase (324 bytes)
ZEventBase::ZEventBase()
    : m_TimerInterval(0.1f), m_fTimePassed(0), m_lRoutCases(0), m_lEventLists(0) {
    m_fTimePassed = g_pSysInterface->FrameTime + m_TimerInterval * g_pEngineData->m_fEvenOutTimers;
    g_pEngineData->m_fEvenOutTimers += 0.1f;
    if (g_pEngineData->m_fEvenOutTimers >= 1.0f) {
        g_pEngineData->m_fEvenOutTimers = 0.0f;
    }
    m_ClassCall = 0;
    m_Status = STATUS_New;
    m_pBaseGeom = 0;
    m_pScheduleEvent = 0;
    g_pEngineData->NewEventClass(this);
    g_pEngineData->m_EventList.AddEvent(this);
    if (m_DirectRef) {
        m_Ref = ZEventBuffer::Instance().AllocRefDirect(this, m_DirectRef - 1);
        m_DirectRef = 0;
    } else {
        m_Ref = ZEventBuffer::Instance().AllocRef(this);
    }
}

// 0x0017437c: ZEventBase::ZEventBase (324 bytes)

// 0x001744c0: ZEventBase::~ZEventBase (144 bytes)
ZEventBase::~ZEventBase() {
    m_pBaseGeom->RemoveEventFromList(this);
    ZEventBuffer::Instance().FreeRef(m_Ref);
    g_pEngineData->m_EventList.RemoveEvent(this);
    g_pEngineData->DeleteEventClass(this);
}

// 0x00174550: ZEventBase::~ZEventBase (144 bytes)

// 0x001745e0: ZEventBase::~ZEventBase (164 bytes)

// 0x00174684: ZEventBase::DoInit (32 bytes)
ZEventBase *ZEventBase::DoInit(ZEventBase *event) {
    return ChangeStatus(event, m_DefaultStatus, true);
}

// 0x001746a4: ZEventBase::ChangeStatus (336 bytes)
ZEventBase *ZEventBase::ChangeStatus(ZEventBase *event, EStatus status, bool allowed_to_destroy) {
    if (status >= STATUS_Remove && event->m_Status < STATUS_OK) {
        event->m_Status = STATUS_End;
    } else {
        while (event->m_Status < status) {
            const EStatus next_status = static_cast<EStatus>(event->m_Status + 1);
            switch (event->m_Status) {
            case STATUS_New:
                event->Init();
                break;
            case STATUS_Init:
                event->Init2();
                break;
            case STATUS_Loaded:
                event->PostInit();
                break;
            case STATUS_PostInit:
                event->PostInit2();
                break;
            case STATUS_Remove:
                event->End();
                break;
            }
            if (event->m_Status < next_status) {
                event->m_Status = next_status;
            } else if (event->m_Status == STATUS_Remove) {
                if (status < STATUS_Remove) {
                    status = STATUS_End;
                }
            }
        }
    }
    if (event->m_Status == STATUS_End) {
        if (allowed_to_destroy) {
            event->~ZEventBase();
            ZEventBuffer::Instance().FreeEventRam(event);
            return 0;
        }
    }
    return event;
}

// 0x001747f4: ZEventBase::Delete (40 bytes)
void ZEventBase::Delete() {
    if (this) {
        ChangeStatus(this, STATUS_End, true);
    }
}

// 0x0017481c: ZEventBase::PostLoad (8 bytes)
bool ZEventBase::PostLoad(ISerializerStream &) {
    return true;
}

// 0x00174824: ZEventBase::PreSaveGame (8 bytes)
void ZEventBase::PreSaveGame() {}

// 0x0017482c: ZEventBase::SkipSave (104 bytes)
bool ZEventBase::SkipSave() const {
    for (ZBaseGeom *pGeom = m_pBaseGeom->m_pBaseGeom; pGeom; pGeom = pGeom->m_pParent) {
        if (IsGeomType<ZSkipSaveGroup>(pGeom->m_pExtraGeom))
            return true;
    }
    return false;
}

// 0x00174894: ZEventBase::ChangeEventActivity (272 bytes)
void ZEventBase::ChangeEventActivity() {
    uint32 rout_cases = m_lRoutCases;
    if (!m_pBaseGeom->m_pBaseGeom->Active()) {
        rout_cases &= ~(ROUTCASE_TimeUpdate | ROUTCASE_FrameUpdate | ROUTCASE_ScheduleUpdate);
    }
    if (rout_cases & (ROUTCASE_TimeUpdate | ROUTCASE_FrameUpdate)) {
        if (!(m_lEventLists & (ROUTCASE_TimeUpdate | ROUTCASE_FrameUpdate))) {
            g_pEngineData->m_EventList.ActivateFrameUpdate(this);
        }
    } else if (m_lEventLists & (ROUTCASE_TimeUpdate | ROUTCASE_FrameUpdate)) {
        g_pEngineData->m_EventList.DeactivateFrameUpdate(this);
    }
    if (rout_cases & ROUTCASE_ScheduleUpdate) {
        if (!(m_lEventLists & ROUTCASE_ScheduleUpdate)) {
            g_pEngineData->GetEventScheduler()->AddEvent(this);
        }
    } else if (m_lEventLists & ROUTCASE_ScheduleUpdate) {
        g_pEngineData->m_pScheduledUpdate->RemoveEvent(this);
    }
    m_lEventLists = (m_lEventLists & ~(ROUTCASE_TimeUpdate | ROUTCASE_FrameUpdate | ROUTCASE_ScheduleUpdate)) | (rout_cases & (ROUTCASE_TimeUpdate | ROUTCASE_FrameUpdate | ROUTCASE_ScheduleUpdate));
}

// 0x001749a4: ZEventBase::ActivateFrameUpdate (80 bytes)
void ZEventBase::ActivateFrameUpdate(bool run_when_pause) {
    if (run_when_pause) {
        m_lRoutCases |= ROUTCASE_FrameUpdateWhenPaused;
    } else {
        m_lRoutCases &= ~ROUTCASE_FrameUpdateWhenPaused;
    }
    if (!(m_lRoutCases & ROUTCASE_FrameUpdate)) {
        m_lRoutCases |= ROUTCASE_FrameUpdate;
        ChangeEventActivity();
    }
}

// 0x001749f4: ZEventBase::DeactivateFrameUpdate (36 bytes)
void ZEventBase::DeactivateFrameUpdate() {
    m_lRoutCases &= ~ROUTCASE_FrameUpdate;
    ChangeEventActivity();
}

// 0x00174a18: ZEventBase::ActivateTimeUpdate (204 bytes)
void ZEventBase::ActivateTimeUpdate(float timer_interval) {
    if (timer_interval > 0.0f) {
        m_TimerInterval = timer_interval;
    }
    m_fTimePassed = g_pSysInterface->FrameTime + m_TimerInterval * g_pEngineData->m_fEvenOutTimers;
    g_pEngineData->m_fEvenOutTimers += 0.1f;
    if (g_pEngineData->m_fEvenOutTimers >= 1.0f) {
        g_pEngineData->m_fEvenOutTimers = 0.0f;
    }
    if (!(m_lRoutCases & ROUTCASE_TimeUpdate)) {
        m_lRoutCases |= ROUTCASE_TimeUpdate;
        ChangeEventActivity();
    }
}

// 0x00174ae4: ZEventBase::DeactivateTimeUpdate (36 bytes)
void ZEventBase::DeactivateTimeUpdate() {
    m_lRoutCases &= ~ROUTCASE_TimeUpdate;
    ChangeEventActivity();
}

// 0x00174b08: ZEventBase::DeactivateScheduleUpdate (36 bytes)
void ZEventBase::DeactivateScheduleUpdate() {
    m_lRoutCases &= ~ROUTCASE_ScheduleUpdate;
    ChangeEventActivity();
}

// 0x00174b2c: ZEventBase::OnlyUpdateMe (48 bytes)
void ZEventBase::OnlyUpdateMe(bool bOnlyMe) {
    if (bOnlyMe) {
        g_pEngineData->m_pOnlyEventUpdate = this;
    } else if (g_pEngineData->m_pOnlyEventUpdate == this) {
        g_pEngineData->m_pOnlyEventUpdate = 0;
    }
}

// 0x00174b5c: ZEventBase::Call (148 bytes)
int32 ZEventBase::Call(uint32 Case, void *Param1, int32 Param2) {
    char szDebugText[128];
    if (!IsRunning()) {
        return 1;
    }
    DoEvent(Case, Param2, Param1);
    if (!ZEventBuffer::Instance().ConvEventRefToPtr(m_Ref)) {
        return 0;
    }
    bool bDestroyed = m_Status > STATUS_PostInit2;
    if (bDestroyed) {
        ChangeStatus(this, STATUS_End, true);
    }
    return 1;
}

// 0x00174bf0: ZEventBase::Remove (28 bytes)
void ZEventBase::Remove() {
    ChangeStatus(this, STATUS_Remove, false);
}

// 0x00174c0c: ZEventBase::Reset (8 bytes)
void ZEventBase::Reset() {}

// 0x00174c14: ZBaseConRout::GetFactory (64 bytes)
ZFactory<ZBaseConRout> &ZBaseConRout::GetFactory() {
    static ZFactory<ZBaseConRout> instance;
    return instance;
}

// 0x00174c54: ZBaseConRout::~ZBaseConRout (36 bytes)
ZBaseConRout::~ZBaseConRout() {}

// 0x00174c78: ZBaseConRout::~ZBaseConRout (36 bytes)

// 0x00174c9c: ZBaseConRout::~ZBaseConRout (64 bytes)

// 0x00174cdc: __tcf_2 (8 bytes)

// 0x0043fa04: ZEventBase::GetProperties (12 bytes)
const ZPropertyInfo &ZEventBase::GetProperties() const {
    return Info;
}

// 0x0043fa10: ZEventBase::GetEventPriority (8 bytes)
EEventPriority ZEventBase::GetEventPriority() const {
    return PRIORITY_Normal;
}

// 0x0043fa18: ZEventBase::Init (8 bytes)
void ZEventBase::Init() {}

// 0x0043fa20: ZEventBase::Init2 (8 bytes)
void ZEventBase::Init2() {}

// 0x0043fa28: ZEventBase::PostInit (8 bytes)
void ZEventBase::PostInit() {}

// 0x0043fa30: ZEventBase::PostInit2 (8 bytes)
void ZEventBase::PostInit2() {}

// 0x0043fa38: ZEventBase::CopyData (8 bytes)
void ZEventBase::CopyData(ZEventBase *pSource) {}

// 0x0043fa40: ZEventBase::EventName (8 bytes)
const char *ZEventBase::EventName() { return 0; }

// 0x0043fa48: ZEventBase::ExpandBounds (8 bytes)
void ZEventBase::ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom) {}

// 0x0043fa50: ZEventBase::RegisterInstance (8 bytes)
void ZEventBase::RegisterInstance(uint32 lInstanceCount) {}

// 0x0043fa58: ZEventBase::CheckPointSave (8 bytes)
void ZEventBase::CheckPointSave(ZCheckPointBuffer &CheckPointSave) {}

// 0x0043fa60: ZEventBase::CheckPointLoad (8 bytes)
void ZEventBase::CheckPointLoad(ZCheckPointBuffer &CheckPointLoad) {}

// 0x0043fa68: ZEventBase::TimeUpdate (8 bytes)
void ZEventBase::TimeUpdate() {}

// 0x0043fa70: ZEventBase::FrameUpdate (8 bytes)
void ZEventBase::FrameUpdate() {}

// 0x0043fa78: ZEventBase::Command (8 bytes)
int32 ZEventBase::Command(ZMSG Msg, void *pData) { return 0; }

// 0x0043fa80: ZEventBase::DoEvent (8 bytes)
int32 ZEventBase::DoEvent(int32 lType, int32 lParam, void *pData) { return 0; }

// 0x0043fa88: ZEventBase::End (8 bytes)
void ZEventBase::End() {}

// 0x0043fa90: ZEventBase::EditorCommand (8 bytes)
void ZEventBase::EditorCommand(unsigned short Msg, void *pData) {}

// 0x0043fa98: ZEventBase::SchedUpdate (8 bytes)
void ZEventBase::SchedUpdate() {}

// 0x0043faa0: ZBaseConRout::InitBaseConRout (16 bytes)
void ZBaseConRout::InitBaseConRout(ZROUTCLASSINFO *pRoutClassInfo) {
    m_pRoutClassInfo = pRoutClassInfo;
    m_lRoutCases = pRoutClassInfo->m_lRoutCases;
}

// 0x0043fab0: ZBaseConRout::EventName (24 bytes)
const char *ZBaseConRout::EventName() {
    return m_pRoutClassInfo ? m_pRoutClassInfo->m_szRoutName : 0;
}

// 0x0043fac8: ZBaseConRout::UnknownCommand (8 bytes)
int32 ZBaseConRout::UnknownCommand(ZMSG Msg, void *pData) { return 0; }

// 0x0043fad0: ZBaseConRout::DoEvent (144 bytes)
int32 ZBaseConRout::DoEvent(int32 lType, int32 lParam, void *pData) {
    switch (lType) {
    case ROUTCASE_TimeUpdate:
        TimeUpdate();
        break;
    case ROUTCASE_FrameUpdate:
        FrameUpdate();
        break;
    case ROUTCASE_Command:
        Command(static_cast<ZMSG>(lParam), pData);
        break;
    case ROUTCASE_ScheduleUpdate:
        SchedUpdate();
        break;
    }
    return 0;
}

