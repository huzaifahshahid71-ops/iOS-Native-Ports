#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZRTSTRINGOBJECT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZRTSTRINGOBJECT_H

#include "openblood/engine_types.h"
#include "common/basic/list.h"

struct ZRefAndSize {
    static const uint32 FreeBit = 0x80000000;
    static const uint32 FreeSizeMask = 0x7fffffff;
    static const uint32 AllocSizeMask = 0xffff;

    bool IsFree() const {
        return static_cast<int32>(m_Data) < 0;
    }

    uint32 GetSize() const {
        return IsFree() ? m_Data & FreeSizeMask : m_Data & AllocSizeMask;
    }

    static const uint32 RefCounterMask = 0x7fff0000;
    static const uint32 RefCounterShift = 16;

    uint32 GetRefCounter() const {
        return (m_Data & RefCounterMask) >> RefCounterShift;
    }

    void SetRefCounter(uint32 count) {
        m_Data = (m_Data & ~RefCounterMask) | ((count << RefCounterShift) & RefCounterMask);
    }

    uint32 m_Data;
};

struct ZRTStringHeader {
    ZRTStringHeader() {}
    ZRTStringHeader(const bool bFree, const uint32 size) {
        if (bFree) {
            m_RefOrSize.m_Data = (size & ZRefAndSize::FreeSizeMask) | ZRefAndSize::FreeBit;
        } else {
            m_RefOrSize.m_Data = size & ZRefAndSize::AllocSizeMask;
        }
    }
    uint32 GetSize() const { return m_RefOrSize.GetSize(); }
    bool IsFreeHeader() const { return m_RefOrSize.IsFree(); }
    ZRefAndSize m_RefOrSize;
};

class ZRTStringObject : public ZRTStringHeader, public ZListNode<ZRTStringObject, 0> {
public:
    explicit ZRTStringObject(uint32 size);
    ~ZRTStringObject();

    bool DecRef() {
        uint32 count = m_RefOrSize.GetRefCounter() - 1;
        m_RefOrSize.SetRefCounter(count);
        return count != 0;
    }

    static void operator delete(void *address);
private:
    friend class ZStringMemoryManager;
    static void *operator new(__SIZE_TYPE__, void *address) { return address; }
};

typedef char check_zrtstringobject_size[(sizeof(void *) != 4 || (sizeof(ZRTStringObject) == 0xc)) ? 1 : -1];

#endif
