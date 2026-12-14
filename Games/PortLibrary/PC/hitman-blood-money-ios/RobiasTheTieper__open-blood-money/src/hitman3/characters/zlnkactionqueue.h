#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZLNKACTIONQUEUE_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZLNKACTIONQUEUE_H

#include "openblood/engine_types.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsextend/ziklnkobjactions.h"

class ISerializerStream;

typedef LINKREFTAB ZActionQueueList;

struct ZLnkActionQueueLayoutCheck;

class ZLnkActionQueue : public ZActionDispatcher {
    friend struct ZLnkActionQueueLayoutCheck;

public:
    ZLnkActionQueue(ZIKLNKOBJ *pActor);
    virtual ~ZLnkActionQueue();
    virtual bool Execute(ZLnkAction *pAction);
    virtual void Update();
    virtual void RemoveCurrentAction();
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    virtual bool CheckActionQueueForId(uint32 iID);
    void DispatchNextAction();
    void RemoveAction(ZLnkAction *pAction);
    void RemoveAllActions();

private:
    ZActionQueueList *m_pActionQueue; // 0x0c
};

typedef char check_zlnkactionqueue_size[(sizeof(void *) != 4 || (sizeof(ZLnkActionQueue) == 0x10)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZLnkActionQueueLayoutCheck {
    typedef char check_zlnkactionqueue_queue_offset[((unsigned int)&(((ZLnkActionQueue *)0)->m_pActionQueue) == 0xc) ? 1 : -1];
};
#endif

#endif
