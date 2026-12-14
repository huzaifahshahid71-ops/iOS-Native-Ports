#include "hitman3/characters/zlnkactionqueue.h"
#include "engine/serializerlib/serializerstream.h"

// 0x00393d60: ZLnkActionQueue::ZLnkActionQueue (52 bytes)
ZLnkActionQueue::ZLnkActionQueue(ZIKLNKOBJ *pActor) : ZActionDispatcher(pActor) {
    m_pActionQueue = 0;
}

// 0x00393d94: ZLnkActionQueue::Execute (124 bytes)
bool ZLnkActionQueue::Execute(ZLnkAction *pAction) {
    if (!m_pActionQueue) {
        m_pActionQueue = new ZActionQueueList(4, 0);
    }
    m_pActionQueue->Add(reinterpret_cast<REF>(pAction));
    return true;
}

// 0x00393e10: ZLnkActionQueue::DispatchNextAction (184 bytes)
void ZLnkActionQueue::DispatchNextAction() {
    if (m_pActionQueue && m_pActionQueue->Count() != 0) {
        REF *pFirst = 0;
        if (m_pActionQueue) {
            RefRun run;
            m_pActionQueue->RunInitNxtRef(&run);
            pFirst = m_pActionQueue->RunNxtRefPtr(&run);
        }
        ZLnkAction *pAction = reinterpret_cast<ZLnkAction *>(*pFirst);
        m_pActor->m_Active |= pAction->GetActionId();
        ZActionDispatcher::Execute(pAction);
    }
}

// 0x00393ec8: ZLnkActionQueue::RemoveAction (208 bytes)
void ZLnkActionQueue::RemoveAction(ZLnkAction *pAction) {
    if (m_pActionQueue) {
        RefRun RRun;
        m_pActionQueue->RunInitNxtRef(&RRun);
        REF *pRef = m_pActionQueue->RunNxtRefPtr(&RRun);
        while (pRef) {
            if (reinterpret_cast<REF>(pAction) != *pRef) {
                break;
            }
            pAction->Terminate();
            m_pActor->m_Active &= ~pAction->GetActionId();
            m_pActionQueue->RunDelRef(&RRun);
            delete pAction;
            return;
        }
    }
}

// 0x00393f98: ZLnkActionQueue::RemoveCurrentAction (56 bytes)
void ZLnkActionQueue::RemoveCurrentAction() {
    if (m_pCurrentAction) {
        RemoveAction(m_pCurrentAction);
        m_pCurrentAction = 0;
    }
}

// 0x00393fd0: ZLnkActionQueue::RemoveAllActions (200 bytes)
void ZLnkActionQueue::RemoveAllActions() {
    if (m_pCurrentAction) {
        DropAction();
    }
    if (m_pActionQueue) {
        RefRun run;
        m_pActionQueue->RunInitNxtRef(&run);
        REF *pEntry = m_pActionQueue->RunNxtRefPtr(&run);
        while (pEntry) {
            ZLnkAction *pAction = reinterpret_cast<ZLnkAction *>(*pEntry);
            if (pAction) {
                m_pActionQueue->RunDelRef(&run);
                delete pAction;
            }
            pEntry = m_pActionQueue->RunNxtRefPtr(&run);
        }
    }
}

// 0x00394098: ZLnkActionQueue::Update (52 bytes)
void ZLnkActionQueue::Update() {
    if (!m_pCurrentAction) {
        DispatchNextAction();
    }
    ZActionDispatcher::Update();
}

// 0x003940cc: ZLnkActionQueue::CheckActionQueueForId (160 bytes)
bool ZLnkActionQueue::CheckActionQueueForId(uint32 iID) {
    if (m_pActionQueue) {
        RefRun run;
        m_pActionQueue->RunInitNxtRef(&run);
        REF *pEntry = m_pActionQueue->RunNxtRefPtr(&run);
        while (pEntry) {
            ZLnkAction *pAction = reinterpret_cast<ZLnkAction *>(*pEntry);
            if (pAction->GetActionId() == iID) {
                return true;
            }
            pEntry = m_pActionQueue->RunNxtRefPtr(&run);
        }
    }
    return false;
}

// 0x0039416c: ZLnkActionQueue::LoadSave (472 bytes)
void ZLnkActionQueue::LoadSave(ISerializerStream &stream, const bool saving) {
    bool currentActionIsNULL = m_pCurrentAction == 0;
    stream.Exchange("currentActionIsNULL", currentActionIsNULL);
    int count = 0;
    if (m_pActionQueue) {
        count = m_pActionQueue->Count();
    }
    stream.Exchange("count", count);
    if (saving) {
        if (m_pActionQueue) {
            RefRun RRun;
            m_pActionQueue->RunInitNxtRef(&RRun);
            for (REF *pRef = m_pActionQueue->RunNxtRefPtr(&RRun); pRef;
                pRef = m_pActionQueue->RunNxtRefPtr(&RRun)) {
                ZLnkAction *pAction = reinterpret_cast<ZLnkAction *>(*pRef);
                if (!pAction) {
                    continue;
                }
                LoadSaveLnkAction(stream, saving, &pAction);
            }
        }
    } else {
        for (int i = 0; i < count; i++) {
            ZLnkAction *pAction = 0;
            LoadSaveLnkAction(stream, saving, &pAction);
            if (!m_pActionQueue) {
                m_pActionQueue = new ZActionQueueList(4, 0);
            }
            m_pActionQueue->Add(reinterpret_cast<REF>(pAction));
        }
    }
    if (!currentActionIsNULL) {
        REF *pRef = 0;
        if (m_pActionQueue) {
            RefRun RRun;
            m_pActionQueue->RunInitNxtRef(&RRun);
            pRef = m_pActionQueue->RunNxtRefPtr(&RRun);
        }
        m_pCurrentAction = reinterpret_cast<ZLnkAction *>(*pRef);
    } else {
        m_pCurrentAction = 0;
    }
}

// 0x00467354: ZLnkActionQueue::~ZLnkActionQueue (36 bytes)
ZLnkActionQueue::~ZLnkActionQueue() {}

// 0x00467378: ZLnkActionQueue::~ZLnkActionQueue (52 bytes)
