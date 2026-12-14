#include "engine/enginedata/exchange_templates.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/offsetalloc.h"
#include "engine/system/debugbreak.h"

ZEventBuffer *ZEventBuffer::m_Instance = 0;

// 0x0014802c: ZEventBuffer::ZEventBuffer (128 bytes)
ZEventBuffer::ZEventBuffer(uint32 iEventBufferSize) {
    m_pEventRam = 0;
    m_lEventRamSize = 0;
    m_pEventAlloc = 0;
    m_lNrAllocatedEvents = 0;
    m_lAllocatedEventsRam = 0;
    iEventBufferSize = (iEventBufferSize + 15) & ~15;
    InitEventBuffer(iEventBufferSize);
    m_EventRefs = new ZFixedSizeMemoryManager<ZEventBase *>(0x2000);
    m_Instance = this;
}

// 0x001480ac: ZEventBuffer::~ZEventBuffer (104 bytes)
ZEventBuffer::~ZEventBuffer() {
    FreeEventBuffer();
    delete m_EventRefs;
    m_Instance = 0;
}

// 0x00148114: ZEventBuffer::~ZEventBuffer (108 bytes)

// 0x00148180: ZEventBuffer::AllocRef (128 bytes)
REF ZEventBuffer::AllocRef(ZEventBase *pEvent) {
    ZEventBase **pBlock = m_EventRefs->Alloc();
    *pBlock = pEvent;
    return m_EventRefs->Ptr2REF(pBlock);
}

// 0x00148200: ZEventBuffer::AllocRefDirect (68 bytes)
REF ZEventBuffer::AllocRefDirect(ZEventBase *pEvent, uint32 ref) {
    *m_EventRefs->AllocDirect(ref) = pEvent;
    return ref + 1;
}

// 0x00148244: ZEventBuffer::FreeRef (116 bytes)
void ZEventBuffer::FreeRef(REF ref) {
    void *pBlock = m_EventRefs->ZFixedSizeMemoryManagerBase::REF2Ptr(ref);
    m_EventRefs->Free(pBlock);
}

// 0x001482b8: ZEventBuffer::ConvEventRefToPtr (108 bytes)
ZEventBase *ZEventBuffer::ConvEventRefToPtr(REF ref) {
    ZEventBase **pBlock = static_cast<ZEventBase **>(
        m_EventRefs->ZFixedSizeMemoryManagerBase::REF2Ptr(ref));
    if (!pBlock) {
        return 0;
    }
    return *pBlock;
}

// 0x00148324: ZEventBuffer::InitEventBuffer (128 bytes)
void ZEventBuffer::InitEventBuffer(uint32 lEventRamSize) {
    if (m_pEventRam || m_pEventAlloc) {
        FreeEventBuffer();
    }
    m_lEventRamSize = lEventRamSize;
    m_pEventRam = new char[lEventRamSize];
    m_pEventAlloc = new ZOffsetAlloc(0, m_lEventRamSize, 0x200, 0);
}

// 0x001483a4: ZEventBuffer::FreeEventBuffer (96 bytes)
void ZEventBuffer::FreeEventBuffer() {
    if (m_pEventRam) {
        delete m_pEventRam;
        m_pEventRam = 0;
    }
    if (m_pEventAlloc) {
        delete m_pEventAlloc;
        m_pEventAlloc = 0;
    }
    m_lEventRamSize = 0;
    m_lAllocatedEventsRam = 0;
}

// 0x00148404: ZEventBuffer::AllocEventRam (128 bytes)
void *ZEventBuffer::AllocEventRam(uint32 lEventSize) {
    lEventSize = (lEventSize + 3) & ~3;
    if (lEventSize > 0x3ffff) {
        ZDebugBreak();
    }
    m_lAllocatedEventsRam += lEventSize;
    const int32 lOffset = m_pEventAlloc->Alloc((lEventSize + 15) & ~15, true);
    ZEventBase *pEvent = reinterpret_cast<ZEventBase *>(m_pEventRam + lOffset);
    pEvent->m_lEventAllocSize = lEventSize >> 2;
    return pEvent;
}

// 0x00148484: ZEventBuffer::FreeEventRam (88 bytes)
void ZEventBuffer::FreeEventRam(ZEventBase *pEvent) {
    const uint32 lAllocSize = pEvent->m_lEventAllocSize << 2;
    m_pEventAlloc->Free(reinterpret_cast<char *>(pEvent) - m_pEventRam, (lAllocSize + 15) & ~15);
    m_lAllocatedEventsRam -= lAllocSize;
}

// 0x001484dc: ZEventBuffer::PreSave (8 bytes)
void ZEventBuffer::PreSave(ISerializerStream &stream) {}

// 0x001484e4: ZEventBuffer::PostSave (8 bytes)
void ZEventBuffer::PostSave(ISerializerStream &stream) {}

// 0x001484ec: ZEventBuffer::PreLoad (8 bytes)
void ZEventBuffer::PreLoad(ISerializerStream &stream) {}

// 0x001484f4: ZEventBuffer::PostLoad (8 bytes)
bool ZEventBuffer::PostLoad(ISerializerStream &stream) { return true; }

// 0x001484fc: ZEventBuffer::PostProcess (8 bytes)
bool ZEventBuffer::PostProcess(const FILTER, const uint32 pass) { return true; }

// 0x00148504: ZEventBuffer::LoadObject (796 bytes)
void ZEventBuffer::LoadObject(IInputSerializerStream &stream) {
    uint32 n_events = m_EventRefs->Count();
    stream.ExchangeContainer(stream.GetToken("NumberOfEvents"), n_events);
    REF refs[n_events];
    const char *typenames[n_events];
    stream.ExchangeArray("REFs", refs, n_events);
    stream.ExchangeArray("REFTypes", typenames, n_events);
    ZEventBase **pEvents = m_EventRefs->BaseAddress();
    uint32 index = 0;
    for (uint32 c = 0; c < n_events; c++) {
        uint32 nr_events = m_EventRefs->REF2IndexInBlock(refs[c]);
        for (; index < nr_events; index++) {
            ZEventBase **event = pEvents + index;
            if (m_EventRefs->GetID(event) >= 0) {
                (*event)->Delete();
            }
        }
        ZEventBase **event = pEvents + index;
        uint32 event_ref = m_EventRefs->Ptr2Index(event);
        if (event_ref != refs[c]) {
            if (event_ref != 0xffffffff) {
                (*event)->Delete();
            }
            if (typenames[c][0] != '@' || typenames[c][1] != 0) {
                ZEventBase::m_DirectRef = refs[c] + 1;
                if (typenames[c][0] != 0) {
                    ZFactory<ZBaseConRout>::ProducerData *pProducer =
                        ZBaseConRout::GetFactory().Find(typenames[c]);
                    if (pProducer) {
                        pProducer->m_pCreator(*pProducer);
                    }
                } else {
                    ZEventBufferTag eventBuffer;
                    new (eventBuffer) ZEventBase();
                }
            }
        }
        index++;
    }
}

// 0x00148820: ZEventBuffer::SaveObject (612 bytes)
void ZEventBuffer::SaveObject(IOutputSerializerStream &stream) {
    uint32 n_events = m_EventRefs->Count();
    REF refs[n_events];
    const char *typenames[n_events];
    uint32 c = 0;
    for (ZFixedSizeMemoryManagerBase::Iterator i = m_EventRefs->Begin(); i != m_EventRefs->End(); ++i) {
        ZEventBase **pBlock = static_cast<ZEventBase **>(i.Get());
        refs[c] = m_EventRefs->Ptr2Index(pBlock);
        const char *event_name;
        if ((*pBlock)->SkipSave()) {
            event_name = "@";
        } else {
            event_name = (*pBlock)->EventName();
            if (!event_name) {
                event_name = "";
            }
        }
        typenames[c] = event_name;
        c++;
    }
    stream.ExchangeContainer(stream.GetToken("NumberOfEvents"), n_events);
    stream.ExchangeArray(stream.GetToken("REFs"), refs, n_events);
    stream.ExchangeArray(stream.GetToken("REFTypes"), typenames, n_events);
}

// 0x0043ca24: ISerializerStream::ExchangeArray<unsigned int> (88 bytes)
template void ISerializerStream::ExchangeArray<unsigned int>(const char *, unsigned int *, uint32);
#if !defined(OPENBLOOD_TARGET_PS2)
template void ISerializerStream::ExchangeArray<REF>(const char *, REF *, uint32);
template void ISerializerStream::ExchangeArray<REF>(ZToken, REF *, uint32);
#endif

// 0x0043ca7c: ISerializerStream::ExchangeArray<char const*> (88 bytes)
template void ISerializerStream::ExchangeArray<const char *>(const char *, const char **, uint32);

// 0x0043cad4: ISerializerStream::ExchangeArray<unsigned int> (164 bytes)
template void ISerializerStream::ExchangeArray<unsigned int>(ZToken, unsigned int *, uint32);

// 0x0043cb78: ISerializerStream::ExchangeArray<char const*> (164 bytes)
template void ISerializerStream::ExchangeArray<const char *>(ZToken, const char **, uint32);

