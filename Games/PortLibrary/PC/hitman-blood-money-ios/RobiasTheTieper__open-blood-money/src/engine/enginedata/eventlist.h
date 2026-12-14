#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_EVENTLIST_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_EVENTLIST_H

#include "openblood/engine_types.h"
#include "common/basic/list.h"

class ZEventBase;

// The event list occupies 0x5c bytes at 0x30 of the engine database.
class ZEventList {
public:
    ZEventList();
    ~ZEventList();
    void AddEvent(ZEventBase *event);
    void RemoveEvent(ZEventBase *event);
    void ActivateFrameUpdate(ZEventBase *event);
    void DeactivateFrameUpdate(ZEventBase *event);
    void Clear();
    void DoInit();
    void FrameUpdate();

private:
    uint32 m_NumberOfEvents;                        // 0x00
    ZList<ZEventBase, false, 0> m_EventLists[10];   // 0x04
    ZListIterator<ZEventBase, 0> m_Iterator;        // 0x54
    ZEventBase *m_pCurrentEvent;                    // 0x58
};

#endif
