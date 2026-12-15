#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_SCHEDULEDEVENT_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_SCHEDULEDEVENT_H

#include "openblood/engine_types.h"
#include "engine/system/poolallocator.h"
#include "openblood/crt.h"

struct ZScheduledEvent;
struct ZScheduledScript;
class ZEventBase;

enum ScheduledRunTime {
    SCHEDULE_RUN_NOW = 0,
    SCHEDULE_STOPPED = -1,
    SCHEDULE_REMOVED = -2
};

enum {
    SCHEDULE_PRIORITY_COUNT = 16,
    SCHEDULE_PRIORITY_BUDGET = 256
};

struct ZScheduledEvent {
    explicit ZScheduledEvent(ZEventBase *pEvent);
    ~ZScheduledEvent();
    virtual void Run();
    virtual ZScheduledEvent *GetNextThread();
    virtual ZScheduledEvent *Fork();
    ZScheduledEvent *Fork(ZScheduledEvent *pNew);
    const uint32 SetPriority(const uint32 lPriority);
    const float GetSleepTimeLeft() const;

    static void *operator new(size_t lSize) { return s_PoolAllocator.Alloc(lSize); }
    static void operator delete(void *pMem) { s_PoolAllocator.Free(pMem); }
#if defined(OPENBLOOD_TARGET_PS2)
    static char s_PoolAllocatorBuffer[0x1000 * sizeof(uintptr)];
#else
    static char s_PoolAllocatorBuffer[0x1000 * sizeof(uintptr) * 4];
#endif
    static ZPoolAllocator s_PoolAllocator;
    static REF s_rEvent;

    REF m_rEvent;                     // 0x04
    ZScheduledEvent *m_pNxt;          // 0x08
    ZScheduledEvent *m_pThread;       // 0x0c
    union {
        void *m_pStoredStack;         // 0x10
        void *m_pUserData;
    };
    uint32 m_lPriority : 4;           // 0x14
    uint32 m_lStoredStackLength : 26;
    uint32 m_bRunning : 1;
    uint32 m_bChanged : 1;
    TIMETYPE m_tNextRun;              // 0x18
};

struct ZScheduledScript : ZScheduledEvent {
    explicit ZScheduledScript(ZEventBase *pEvent);
    virtual void Run();
    virtual ZScheduledScript *GetNextThread();
    virtual ZScheduledScript *Fork();
    void Sleep(float fSeconds);
};

struct ZScheduledEventList {
    ZScheduledEventList() : m_pLast(0) {}
    ZScheduledEvent *First();
    void Insert(ZScheduledEvent *pEvent);
    void InsertSorted(ZScheduledEvent *pEvent, TIMETYPE time);
    void Remove();
    void RemoveEntry(ZScheduledEvent *pBefore);
    void MoveForward() {
        if (First() == 0) {
            return;
        }
        m_pLast = First();
    }

    ZScheduledEvent *m_pLast;         // 0x00
};

class ZScheduledUpdate {
    friend struct ZScheduledEvent;
    friend struct ZScheduledEventList;

public:
    ZScheduledUpdate();
    ~ZScheduledUpdate();
    void ScheduleEvents();
    void AddEvent(ZEventBase *pEvent);
    void RemoveEvent(ZEventBase *pEvent);
    void AttachEvent(ZScheduledEvent *pSchedEvent);
    static void SetEvent(ZEventBase *pEvent, ZScheduledEvent *pSchedEvent);
    static ZScheduledUpdate *s_pScheduler;
    static uint32 m_lMaxCyclesToRun;

private:
    bool DoesPriorityRun();
    void WakeSleepingThreads(const TIMETYPE tFrameTime);
    void NextPriority() {
        m_lPos++;
        if (m_lPos == SCHEDULE_PRIORITY_COUNT) {
            m_lPos = 0;
            m_lPriority = SCHEDULE_PRIORITY_BUDGET;
        }
    }

    ZScheduledEventList m_pRunningThreads[SCHEDULE_PRIORITY_COUNT];  // 0x00
    ZScheduledEventList m_pSleepingThreads;     // 0x40
    uint16 m_lWaterJars[SCHEDULE_PRIORITY_COUNT];                    // 0x44
    int m_lPos;                                 // 0x64
    int m_lPriority;                            // 0x68
};

typedef char check_zscheduledevent_size[(sizeof(void *) != 4 || (sizeof(ZScheduledEvent) == 0x1c)) ? 1 : -1];
typedef char check_zscheduledscript_size[(sizeof(void *) != 4 || (sizeof(ZScheduledScript) == 0x1c)) ? 1 : -1];
typedef char check_zscheduledeventlist_size[(sizeof(void *) != 4 || (sizeof(ZScheduledEventList) == 0x04)) ? 1 : -1];
typedef char check_zscheduledupdate_size[(sizeof(void *) != 4 || (sizeof(ZScheduledUpdate) == 0x6c)) ? 1 : -1];

#endif
