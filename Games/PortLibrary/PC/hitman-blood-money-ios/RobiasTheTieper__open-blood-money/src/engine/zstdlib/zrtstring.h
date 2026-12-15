#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZRTSTRING_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZRTSTRING_H

#include "engine/zstdlib/zrtstringobject.h"
#include "engine/zstdlib/string_memory_manager.h"

struct ZRTString {
    ZRTString() : m_StringObject(0) {}

    ZRTString(const char *string) {
        Setup(ZStringMemoryManager::Instance().GetStringObject(string));
    }

    ZRTString(const ZRTString &string) : m_StringObject(string.m_StringObject) {
        AddRef();
    }

    ZRTString &operator=(const ZRTString &string) {
        if (m_StringObject != string.m_StringObject) {
            Cleanup();
            Setup(string.m_StringObject);
        }
        return *this;
    }

    ZRTString &operator=(const char *string) {
        Cleanup();
        Setup(ZStringMemoryManager::Instance().GetStringObject(string));
        return *this;
    }

private:
    void Setup(ZRTStringObject *string_object) {
        m_StringObject = string_object;
        AddRef();
    }

public:
    void AddRef() {
        if (m_StringObject) {
            ZRefAndSize &reference = m_StringObject->m_RefOrSize;
            reference.m_Data = (reference.m_Data & ~ZRefAndSize::RefCounterMask) | (((reference.m_Data & ZRefAndSize::RefCounterMask) + (1 << ZRefAndSize::RefCounterShift)) & ZRefAndSize::RefCounterMask);
        }
    }

    int Compare(const char *string) const;

    ~ZRTString() {
        Cleanup();
    }

    const char *GetString() const {
        return m_StringObject ? reinterpret_cast<const char *>(m_StringObject + 1) : 0;
    }

    const char *GetStringData() const {
        return reinterpret_cast<const char *>(m_StringObject + 1);
    }

    operator const char *() const {
        return GetString();
    }

    void Cleanup() {
        if (m_StringObject) {
            if (!m_StringObject->DecRef()) {
                delete m_StringObject;
            }
        }
    }

    ZRTStringObject *m_StringObject;
};

#endif
