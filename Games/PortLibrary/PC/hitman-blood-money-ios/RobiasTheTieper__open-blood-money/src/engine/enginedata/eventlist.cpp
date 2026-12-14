#include "engine/enginedata/enginedatabase.h"
#include "common/basic/list.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zgeom.h"

// 0x00148a84: ZEventList::ZEventList (56 bytes)
ZEventList::ZEventList() {
    m_NumberOfEvents = 0;
    m_pCurrentEvent = 0;
    m_Iterator = m_EventLists[9].End();
}

// 0x00148abc: ZEventList::~ZEventList (88 bytes)
ZEventList::~ZEventList() {
}

// 0x00148b14: ZEventList::Clear (84 bytes)
void ZEventList::Clear() {
    for (uint32 i = 0; i < 10; i++)
        m_EventLists[i].UnlinkAll();
    m_NumberOfEvents = 0;
}

// 0x00148b68: ZEventList::FrameUpdate (520 bytes)
void ZEventList::FrameUpdate() {
    g_pSysInterface->m_fMainCurTime = g_pSysInterface->FrameTime;
    bool bPause = g_pEngineData->m_bPause;
    ZEventBase *pOnlyEventUpdate = g_pEngineData->m_pOnlyEventUpdate;
    for (uint32 c = 8; c != 0xffffffff; c--) {
        ZList<ZEventBase, false, 0> *pEventList = &m_EventLists[c];
        m_Iterator = pEventList->Begin();
        while (m_Iterator != pEventList->End()) {
            m_pCurrentEvent = m_Iterator;
            ++m_Iterator;
            if (bPause) {
                if (!(m_pCurrentEvent->m_lRoutCases & ZEventBase::ROUTCASE_FrameUpdateWhenPaused))
                    continue;
            }
            if (pOnlyEventUpdate && pOnlyEventUpdate != m_pCurrentEvent)
                continue;
            ZGEOM *pGeom = m_pCurrentEvent->m_pBaseGeom;
            if (m_pCurrentEvent->m_lEventLists & ZEventBase::ROUTCASE_FrameUpdate) {
                if (m_pCurrentEvent->m_ClassCall) {
                    pGeom->GetOldClassInfo();
                    pGeom->ClassFrameUpdate();
                } else {
                    m_pCurrentEvent->EventName();
                    m_pCurrentEvent->Call(ZEventBase::ROUTCASE_FrameUpdate, 0, 0);
                }
            }
            ZEventBase *pTimeEvent = m_pCurrentEvent;
            if (pTimeEvent && (pTimeEvent->m_lEventLists & ZEventBase::ROUTCASE_TimeUpdate) && g_pSysInterface->FrameTime >= pTimeEvent->m_fTimePassed) {
                pTimeEvent->m_fTimePassed += pTimeEvent->m_TimerInterval;
                if (pTimeEvent->m_ClassCall)
                    pGeom->ClassTimeUpdate();
                else
                    pTimeEvent->Call(ZEventBase::ROUTCASE_TimeUpdate, 0, 0);
            }
        }
    }
    m_pCurrentEvent = 0;
}

// 0x00148d70: ZEventList::AddEvent (52 bytes)
void ZEventList::AddEvent(ZEventBase *event) {
    m_NumberOfEvents++;
    m_EventLists[9].m_Head.AddPrev(event ? static_cast<ZListNode<ZEventBase, 0> *>(event) : 0);
}

// 0x00148da4: ZEventList::RemoveEvent (80 bytes)
void ZEventList::RemoveEvent(ZEventBase *event) {
    ZListIterator<ZEventBase, 0> currentEvent = m_Iterator;
    if (event == currentEvent)
        ++m_Iterator;
    if (event == m_pCurrentEvent)
        m_pCurrentEvent = 0;
    m_NumberOfEvents--;
    event->Unlink();
}

// 0x00148df4: ZEventList::ActivateFrameUpdate (100 bytes)
void ZEventList::ActivateFrameUpdate(ZEventBase *event) {
    ZListNode<ZEventBase, 0> &node = *event;
    node.Unlink();
    m_EventLists[event->GetEventPriority()].m_Head.AddNext(&node);
}

// 0x00148e58: ZEventList::DeactivateFrameUpdate (120 bytes)
void ZEventList::DeactivateFrameUpdate(ZEventBase *event) {
    ZListIterator<ZEventBase, 0> currentEvent = m_Iterator;
    if (event == currentEvent)
        ++m_Iterator;
    if (event == m_pCurrentEvent)
        m_pCurrentEvent = 0;
    event->Unlink();
    m_EventLists[9].m_Head.AddPrev(event ? static_cast<ZListNode<ZEventBase, 0> *>(event) : 0);
}

// 0x00148ed0: ZEventList::DoInit (256 bytes)
void ZEventList::DoInit() {
    const uint32 NumberOfEvents = m_NumberOfEvents;
    REF EventRefs[NumberOfEvents];
    REF *pCurrentEventRef = EventRefs;
    ZList<ZEventBase, false, 0> *pEventList = m_EventLists;
    uint32 nrLists = 10;
    while (nrLists--) {
        for (ZListIterator<ZEventBase, 0> iterator = pEventList->Begin(); iterator != pEventList->End();
            ++iterator)
            *pCurrentEventRef++ = iterator->GetRef();
        pEventList++;
    }
    for (uint32 c = 0; c < NumberOfEvents; c++) {
        ZEventBase *pCurrentEvent = ZEventBuffer::Instance().ConvEventRefToPtr(EventRefs[c]);
        if (pCurrentEvent)
            ZEventBase::DoInit(pCurrentEvent);
    }
}

