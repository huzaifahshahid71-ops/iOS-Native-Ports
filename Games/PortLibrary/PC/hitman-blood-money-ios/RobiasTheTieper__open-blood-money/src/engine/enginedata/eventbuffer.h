#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_EVENTBUFFER_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_EVENTBUFFER_H

#include "openblood/engine_types.h"
#include "engine/enginedata/zserializable.h"
#include "engine/zstdlib/fixed_size_memory_manager.h"

class ZEventBase;
class ZOffsetAlloc;

class ZEventBuffer : public ZSerializable {
    friend class ZEventBase;
public:
    explicit ZEventBuffer(uint32 iEventBufferSize);
    virtual ~ZEventBuffer();
    virtual void PreSave(ISerializerStream &stream);
    virtual void PostSave(ISerializerStream &stream);
    virtual void PreLoad(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual bool PostProcess(const FILTER filter, const uint32 pass);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);

    static ZEventBuffer &Instance() { return *m_Instance; }
    ZEventBase *ConvEventRefToPtr(REF ref);
    void *AllocEventRam(uint32 lEventSize);
    void FreeEventRam(ZEventBase *pEvent);

private:
    void InitEventBuffer(uint32 lEventRamSize);
    void FreeEventBuffer();
    REF AllocRef(ZEventBase *pEvent);
    REF AllocRefDirect(ZEventBase *pEvent, uint32 ref);
    void FreeRef(REF ref);

    static ZEventBuffer *m_Instance;

    ZFixedSizeMemoryManager<ZEventBase *> *m_EventRefs;  // 0x04
    char *m_pEventRam;                                   // 0x08
    uint32 m_lEventRamSize;                              // 0x0c
    ZOffsetAlloc *m_pEventAlloc;                         // 0x10
    uint32 m_lAllocatedEventsRam;                        // 0x14
    uint32 m_lNrAllocatedEvents;                         // 0x18
};

typedef char check_zeventbuffer_size[(sizeof(void *) != 4 || (sizeof(ZEventBuffer) == 0x1c)) ? 1 : -1];

#endif
