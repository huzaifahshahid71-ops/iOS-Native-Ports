#include "engine/enginedata/scheduledevent.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "openblood/crt.h"

static char *g_pStoredStack = 0;
static uint32 g_lStoredStackLength = 0;
static void (*g_pFunction)();

#if defined(OPENBLOOD_TARGET_PS2)
char ZScheduledEvent::s_PoolAllocatorBuffer[0x1000 * sizeof(uintptr)];
#else
char __attribute__((aligned(16))) ZScheduledEvent::s_PoolAllocatorBuffer[0x1000 * sizeof(uintptr) * 4];
#endif
REF ZScheduledEvent::s_rEvent = 0;

ZScheduledUpdate *ZScheduledUpdate::s_pScheduler = 0;
uint32 ZScheduledUpdate::m_lMaxCyclesToRun = 1000000;
bool g_bBlockSchedUpdate = false;
static bool s_bPriorityChange[SCHEDULE_PRIORITY_COUNT];
static bool s_bSleeperChanged = false;

ZPoolAllocator ZScheduledEvent::s_PoolAllocator(s_PoolAllocatorBuffer, sizeof(s_PoolAllocatorBuffer),
    "ZScheduledEvent::s_PoolAllocator", false);

// 0x0014d30c: EnterScheduledMode (8 bytes)
static void EnterScheduledMode() {}

// 0x0014d314: ZScheduledEvent::ZScheduledEvent (44 bytes)
ZScheduledEvent::ZScheduledEvent(ZEventBase *pEvent) {
    m_pStoredStack = 0;
    m_lPriority = 0;
    m_lStoredStackLength = 0;
    m_bRunning = false;
    m_bChanged = false;
    m_tNextRun.secs = SCHEDULE_RUN_NOW;
    m_pNxt = 0;
    m_pThread = 0;
    m_rEvent = pEvent->m_Ref;
}

// 0x0014d36c: ZScheduledEvent::~ZScheduledEvent (176 bytes)
ZScheduledEvent::~ZScheduledEvent() {
    if (g_pEngineData == 0 || g_pEngineData->m_pGeomBuffer == 0 || g_pEngineData->m_pGeomBuffer->m_pEventBuffer == 0) {
        return;
    }
    ZScheduledEvent *pThread = m_pThread;
    while (pThread != 0) {
        if (pThread->m_pThread == this) {
            pThread->m_pThread = m_pThread;
            m_pThread = 0;
            if (pThread == pThread->m_pThread) {
                pThread->m_pThread = 0;
            }
            ZScheduledUpdate::SetEvent(ZEventBuffer::Instance().ConvEventRefToPtr(m_rEvent), pThread);
            return;
        }
        pThread = pThread->m_pThread;
    }
}

// 0x0014d41c: ZScheduledEvent::Fork (96 bytes)
ZScheduledEvent *ZScheduledEvent::Fork() {
    return Fork(new ZScheduledEvent(ZEventBuffer::Instance().ConvEventRefToPtr(m_rEvent)));
}

// 0x0014d47c: ZScheduledEvent::Fork (120 bytes)
ZScheduledEvent *ZScheduledEvent::Fork(ZScheduledEvent *pNew) {
    ZScheduledUpdate *pScheduler = ZScheduledUpdate::s_pScheduler;
    pNew->m_pThread = m_pThread ? m_pThread : this;
    m_pThread = pNew;
    pNew->m_lPriority = m_lPriority;
    pNew->m_bChanged = true;
    pScheduler->m_pRunningThreads[m_lPriority].Insert(pNew);
    return pNew;
}

// 0x0014d4f4: ZScheduledScript::Fork (96 bytes)
ZScheduledScript *ZScheduledScript::Fork() {
    return static_cast<ZScheduledScript *>(
        ZScheduledEvent::Fork(new ZScheduledScript(ZEventBuffer::Instance().ConvEventRefToPtr(m_rEvent))));
}

// 0x0014d554: ZScheduledEvent::Run (204 bytes)
void ZScheduledEvent::Run() {
    m_bRunning = true;
    s_rEvent = m_rEvent;
    g_pFunction = EnterScheduledMode;
    g_pStoredStack = static_cast<char *>(m_pStoredStack);
    g_lStoredStackLength = m_lStoredStackLength * sizeof(uint32);
    EnterScheduledMode();
    m_pStoredStack = g_pStoredStack;
    m_lStoredStackLength = g_lStoredStackLength / sizeof(uint32);
    m_bRunning = false;
    s_rEvent = 0;
    g_pFunction = 0;
}

// 0x0014d620: ZScheduledEvent::SetPriority (108 bytes)
const uint32 ZScheduledEvent::SetPriority(const uint32 lPriority) {
    uint32 lOldPriority = m_lPriority;
    m_lPriority = lPriority;
    if (!m_bRunning) {
        TIMETYPE tReady(SCHEDULE_RUN_NOW);
        if (m_tNextRun == tReady) {
            m_bChanged = true;
            s_bPriorityChange[lOldPriority] = true;
            s_bSleeperChanged = true;
        }
    }
    return lOldPriority;
}

// 0x0014d68c: ZScheduledEvent::GetSleepTimeLeft (136 bytes)
const float ZScheduledEvent::GetSleepTimeLeft() const {
    if (m_tNextRun.secs < SCHEDULE_RUN_NOW) {
        return m_tNextRun;
    }
    // A pending delay becomes an absolute wake time when InsertSorted queues it.
    if (m_bChanged) {
        return m_tNextRun;
    }
    float fSleepTimeLeft = m_tNextRun - g_pSysInterface->FrameTime;
    if (fSleepTimeLeft < 0.0f) {
        fSleepTimeLeft = 0.0f;
    }
    return fSleepTimeLeft;
}

// 0x0014d714: ZScheduledScript::ZScheduledScript (48 bytes)
ZScheduledScript::ZScheduledScript(ZEventBase *pEvent) : ZScheduledEvent(pEvent) {}

// 0x0014d744: ZScheduledScript::Run (136 bytes)
void ZScheduledScript::Run() {
    m_bRunning = true;
    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(m_rEvent);
    if (pEvent != 0) {
        ZScheduledUpdate::SetEvent(pEvent, this);
        pEvent->Call(ZEventBase::ROUTCASE_ScheduleUpdate, 0, 0);
    }
    m_bRunning = false;
}

// 0x0014d7cc: ZScheduledScript::Sleep (184 bytes)
void ZScheduledScript::Sleep(float fSeconds) {
    const TIMETYPE tPreviousRun = m_tNextRun;
    m_tNextRun = TIMETYPE(fSeconds >= 0.0f ? fSeconds : SCHEDULE_STOPPED);
    if (tPreviousRun != m_tNextRun) {
        m_bChanged = true;
        s_bSleeperChanged = true;
    }
    if (m_pNxt == 0) {
        m_bChanged = true;
        ZScheduledUpdate::s_pScheduler->AttachEvent(this);
    }
}

// 0x0014d884: ZScheduledEventList::Insert (40 bytes)
void ZScheduledEventList::Insert(ZScheduledEvent *pEvent) {
    ZScheduledEvent *pLast = m_pLast;
    if (pLast != 0) {
        ZScheduledEvent *pFirst = pLast->m_pNxt;
        pLast->m_pNxt = pEvent;
        m_pLast = pEvent;
        pEvent->m_pNxt = pFirst;
    } else {
        m_pLast = pEvent;
        pEvent->m_pNxt = pEvent;
    }
}

// 0x0014d8ac: ZScheduledEventList::InsertSorted (124 bytes)
void ZScheduledEventList::InsertSorted(ZScheduledEvent *pEvent, TIMETYPE tFrameTime) {
    pEvent->m_tNextRun += tFrameTime;
    TIMETYPE tWakeTime = pEvent->m_tNextRun;
    ZScheduledEvent *pLast = m_pLast;
    if (pLast != 0) {
        ZScheduledEvent *pNext;
        do {
            pNext = pLast->m_pNxt;
            if (tWakeTime < pNext->m_tNextRun) {
                pEvent->m_pNxt = pNext;
                pLast->m_pNxt = pEvent;
                return;
            }
            pLast = pNext;
            if (pNext == m_pLast) {
                break;
            }
        } while (pNext != 0);
    }
    Insert(pEvent);
}

// 0x0014d928: ZScheduledEventList::Remove (104 bytes)
void ZScheduledEventList::Remove() {
    ZScheduledEvent *pFirst = First();
    ZScheduledEvent *pLast = m_pLast;
    if (pLast == First()) {
        m_pLast = 0;
    } else {
        m_pLast->m_pNxt = First()->m_pNxt;
    }
    pFirst->m_pNxt = 0;
}

// 0x0014d990: ZScheduledEventList::RemoveEntry (48 bytes)
void ZScheduledEventList::RemoveEntry(ZScheduledEvent *pBefore) {
    ZScheduledEvent *pRemoved = pBefore->m_pNxt;
    if (pRemoved == pBefore) {
        pRemoved->m_pNxt = 0;
        m_pLast = 0;
        return;
    }
    if (pRemoved == m_pLast) {
        m_pLast = pBefore;
    }
    pBefore->m_pNxt = pRemoved->m_pNxt;
    pRemoved->m_pNxt = 0;
}

// 0x0014d9c0: ZScheduledUpdate::WakeSleepingThreads (436 bytes)
void ZScheduledUpdate::WakeSleepingThreads(const TIMETYPE tFrameTime) {
    ZScheduledEvent *pFirst;
    ZScheduledEvent *pEntry;
    for (;;) {
        pFirst = m_pSleepingThreads.First();
        if (pFirst == 0) {
            return;
        }
        if (tFrameTime < pFirst->m_tNextRun) {
            break;
        }
        m_pSleepingThreads.Remove();
        pFirst->m_tNextRun = TIMETYPE(SCHEDULE_RUN_NOW);
        m_pRunningThreads[pFirst->m_lPriority].Insert(pFirst);
    }
    // A sleep or priority change can leave an event in the wrong queue.
    // Keep the predecessor in place when unlinking from a circular list.
    if (s_bSleeperChanged) {
        s_bSleeperChanged = false;
        ZScheduledEvent *pPrev = m_pSleepingThreads.m_pLast;
        if (pPrev != 0) {
            do {
                pEntry = pPrev->m_pNxt;
                if (pEntry->m_bChanged) {
                    m_pSleepingThreads.RemoveEntry(pPrev);
                    s_pScheduler->AttachEvent(pEntry);
                } else {
                    pPrev = pEntry;
                }
            } while (pPrev != 0 && pPrev != m_pSleepingThreads.m_pLast);
        }
        for (int i = 0; i < SCHEDULE_PRIORITY_COUNT; i++) {
            if (!s_bPriorityChange[i]) {
                continue;
            }
            s_bPriorityChange[i] = false;
            ZScheduledEvent *pPrev = m_pRunningThreads[i].m_pLast;
            if (pPrev == 0) {
                continue;
            }
            do {
                pEntry = pPrev->m_pNxt;
                if (pEntry->m_bChanged) {
                    if (pEntry->m_lPriority == i) {
                        pEntry->m_bChanged = false;
                    } else {
                        m_pRunningThreads[i].RemoveEntry(pPrev);
                        s_pScheduler->AttachEvent(pEntry);
                        if (pEntry == pPrev) {
                            break;
                        }
                        continue;
                    }
                }
                pPrev = pEntry;
            } while (pPrev != 0 && pPrev != m_pRunningThreads[i].m_pLast);
        }
    }
}

// 0x0014db74: ZScheduledUpdate::DoesPriorityRun (108 bytes)
bool ZScheduledUpdate::DoesPriorityRun() {
    // Each non-empty queue earns half the previous queue's credit.
    // Wrapping back to priority zero resets the increment to a full budget.
    bool bRun = false;
    m_lWaterJars[m_lPos] += static_cast<uint16>(m_lPriority);
    m_lPriority >>= 1;
    if (m_lWaterJars[m_lPos] >= SCHEDULE_PRIORITY_BUDGET) {
        m_lWaterJars[m_lPos] -= SCHEDULE_PRIORITY_BUDGET;
        bRun = true;
    }
    NextPriority();
    return bRun;
}

// 0x0014dbe0: ZScheduledUpdate::ZScheduledUpdate (108 bytes)
ZScheduledUpdate::ZScheduledUpdate()
    : m_lPos(0), m_lPriority(SCHEDULE_PRIORITY_BUDGET) {
    memset(m_lWaterJars, 0, sizeof(m_lWaterJars));
    s_pScheduler = this;
}

// 0x0014dc4c: ZScheduledUpdate::~ZScheduledUpdate (212 bytes)
ZScheduledUpdate::~ZScheduledUpdate() {
    ZScheduledEvent *pEvent;
    for (int i = 0; i < SCHEDULE_PRIORITY_COUNT; i++) {
        while ((pEvent = m_pRunningThreads[i].First()) != 0) {
            m_pRunningThreads[i].Remove();
            delete pEvent;
        }
    }
    while ((pEvent = m_pSleepingThreads.First()) != 0) {
        m_pSleepingThreads.Remove();
        delete pEvent;
    }
    s_pScheduler = 0;
}

// 0x0014dd20: ZScheduledUpdate::ScheduleEvents (548 bytes)
void ZScheduledUpdate::ScheduleEvents() {
    if (g_bBlockSchedUpdate || g_pEngineData->m_bPause) {
        return;
    }
    TIMETYPE tFrameTime = g_pSysInterface->FrameTime;
    uint64 lCyclesStart = g_pSysInterface->TimeStampCounter(0, 0);
    WakeSleepingThreads(tFrameTime);
    uint32 lEmptyPriorities = 0;
    for (;;) {
        uint64 lCurrentCycles = g_pSysInterface->TimeStampCounter(0, 0);
        if (lCurrentCycles - lCyclesStart >= m_lMaxCyclesToRun) {
            return;
        }
        const uint32 lPriorityToRun = m_lPos;
        ZScheduledEvent *pFirst = m_pRunningThreads[lPriorityToRun].First();
        if (pFirst == 0) {
            lEmptyPriorities++;
            if (lEmptyPriorities == SCHEDULE_PRIORITY_COUNT) {
                return;
            }
            NextPriority();
            continue;
        }
        lEmptyPriorities = 0;
        if (!DoesPriorityRun()) {
            continue;
        }
        pFirst->Run();
        // A stopped event leaves the queue but stays alive until explicitly removed.
        TIMETYPE tNextRun = pFirst->m_tNextRun;
        const bool bReady = tNextRun == TIMETYPE(SCHEDULE_RUN_NOW);
        if (!bReady) {
            if (tNextRun > 0) {
                m_pRunningThreads[lPriorityToRun].Remove();
                m_pSleepingThreads.InsertSorted(pFirst, tFrameTime);
            } else {
                m_pRunningThreads[lPriorityToRun].Remove();
                if (tNextRun == TIMETYPE(SCHEDULE_REMOVED)) {
                    delete pFirst;
                }
            }
        } else if (pFirst->m_lPriority != lPriorityToRun) {
            m_pRunningThreads[lPriorityToRun].Remove();
            m_pRunningThreads[pFirst->m_lPriority].Insert(pFirst);
        }
        m_pRunningThreads[lPriorityToRun].MoveForward();
    }
}

// 0x0014df44: ZScheduledEventList::First (112 bytes)
ZScheduledEvent *ZScheduledEventList::First() {
    // The tail links back to the head. Requeue changed heads until the first is stable.
    if (m_pLast) {
        ZScheduledEvent *pFirst = m_pLast->m_pNxt;
        while (pFirst->m_bChanged) {
            if (m_pLast == pFirst) {
                m_pLast = 0;
            } else {
                m_pLast->m_pNxt = pFirst->m_pNxt;
            }
            pFirst->m_pNxt = 0;
            ZScheduledUpdate::s_pScheduler->AttachEvent(pFirst);
            if (!m_pLast) {
                return 0;
            }
            pFirst = m_pLast->m_pNxt;
        }
        return pFirst;
    }
    return 0;
}

// 0x0014dfb4: ZScheduledUpdate::AttachEvent (188 bytes)
void ZScheduledUpdate::AttachEvent(ZScheduledEvent *pSchedEvent) {
    if (!pSchedEvent->m_bChanged) {
        return;
    }
    pSchedEvent->m_bChanged = false;
    TIMETYPE tNextRun = pSchedEvent->m_tNextRun;
    const bool bReady = tNextRun == TIMETYPE(SCHEDULE_RUN_NOW);
    if (!bReady) {
        if (tNextRun > 0) {
            m_pSleepingThreads.InsertSorted(pSchedEvent, g_pSysInterface->FrameTime);
        } else if (tNextRun == TIMETYPE(SCHEDULE_REMOVED)) {
            delete pSchedEvent;
        }
        return;
    }
    m_pRunningThreads[pSchedEvent->m_lPriority].Insert(pSchedEvent);
}

// 0x0014e070: ZScheduledUpdate::AddEvent (188 bytes)
void ZScheduledUpdate::AddEvent(ZEventBase *pEvent) {
    if (pEvent->m_pScheduleEvent != 0) {
        ZDebugBreak();
    }
    if (strcmp(pEvent->EventName(), "ScriptC") == 0) {
        pEvent->m_pScheduleEvent = new ZScheduledScript(pEvent);
    } else {
        pEvent->m_pScheduleEvent = new ZScheduledEvent(pEvent);
    }
    m_pRunningThreads[0].Insert(pEvent->m_pScheduleEvent);
}

// 0x0014e12c: ZScheduledUpdate::RemoveEvent (84 bytes)
void ZScheduledUpdate::RemoveEvent(ZEventBase *pEvent) {
    ZScheduledEvent *pSchedEvent = pEvent->m_pScheduleEvent;
    if (!pSchedEvent) {
        ZDebugBreak();
    }
    pSchedEvent->m_tNextRun = TIMETYPE(SCHEDULE_REMOVED);
    if (!pSchedEvent->m_bRunning) {
        pSchedEvent->m_bChanged = true;
    }
    pEvent->m_pScheduleEvent = 0;
}

// 0x0014e180: __static_initialization_and_destruction_0 (140 bytes)

// 0x0014e20c: global constructors keyed to ZScheduledEvent::s_PoolAllocatorBuffer (28 bytes)

// 0x0014e228: global destructors keyed to ZScheduledEvent::s_PoolAllocatorBuffer (28 bytes)

// 0x0043d1ac: ZScheduledUpdate::SetEvent (8 bytes)
void ZScheduledUpdate::SetEvent(ZEventBase *pEvent, ZScheduledEvent *pSchedEvent) {
#if !defined(OPENBLOOD_TARGET_PS2)
    // A reaped fork can outlive its event natively: the event buffer has
    // already cleared the REF (ConvEventRefToPtr returns null), while the
    // original's teardown order guarantees a live event here. There is nothing
    // to clear on a dead event, and the null write would fault at
    // m_pScheduleEvent's offset.
    if (!pEvent) {
        static bool s_bReported = false;
        if (!s_bReported) {
            s_bReported = true;
            printf("scheduledevent: a reaped fork outlived its event\n");
        }
        return;
    }
#endif
    pEvent->m_pScheduleEvent = pSchedEvent;
}

// 0x0043d1b4: ZScheduledEvent::GetNextThread (8 bytes)
ZScheduledEvent *ZScheduledEvent::GetNextThread() {
    return m_pThread;
}

// 0x0043d1bc: ZScheduledScript::GetNextThread (8 bytes)
ZScheduledScript *ZScheduledScript::GetNextThread() {
    return static_cast<ZScheduledScript *>(m_pThread);
}

