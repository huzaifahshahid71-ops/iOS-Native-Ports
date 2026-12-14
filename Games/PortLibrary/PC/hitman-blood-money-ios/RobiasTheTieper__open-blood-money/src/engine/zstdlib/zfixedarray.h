#ifndef OPENBLOOD_ENGINE_ZSTDLIB_ZFIXEDARRAY_H
#define OPENBLOOD_ENGINE_ZSTDLIB_ZFIXEDARRAY_H

#include "openblood/engine_types.h"

template <class T> T *znew_placement(void *pMemory);

template <class T, int N> class ZFixedArray {
public:
    void Reset();
    uint16 Count() const { return m_lCount; }
    T *Add() {
        T *pObject = 0;
        if (m_lFirstFreeEntry != 0xffff) {
            char *pEntry = m_Array + m_lFirstFreeEntry * sizeof(T);
            m_lFirstFreeEntry = *reinterpret_cast<uint16 *>(pEntry);
            znew_placement<T>(pEntry);
            pObject = reinterpret_cast<T *>(pEntry);
            m_lCount++;
        }
        return pObject;
    }
    void Remove(T *pObject) {
        m_lCount--;
        *reinterpret_cast<uint16 *>(pObject) = m_lFirstFreeEntry;
        m_lFirstFreeEntry = GetIndex(pObject);
    }
    uint32 GetIndex(const T *pObject) const {
        return pObject - reinterpret_cast<const T *>(m_Array);
    }
    void InitializeFreeList() {
        m_lCount = 0;
        m_lFirstFreeEntry = 0;
        char *pEntry = m_Array;
        int lEntry = 0;
        do {
            int lNext = lEntry + 1;
            *reinterpret_cast<uint16 *>(pEntry) = lNext;
            lEntry = lNext;
            pEntry += sizeof(T);
        } while (lEntry != N - 1);
        *reinterpret_cast<uint16 *>(pEntry) = 0xffff;
    }
private:
    char m_Array[N * sizeof(T)];
    uint16 m_lCount;
    uint16 m_lFirstFreeEntry;
};

template <class T, int N> void ZFixedArray<T, N>::Reset() {
    InitializeFreeList();
}

#endif
