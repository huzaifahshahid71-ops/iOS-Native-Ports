#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZSTACKARRAY_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZSTACKARRAY_H

#include "openblood/engine_types.h"
#include "engine/system/debugbreak.h"
#include "openblood/crt.h"

template <int N, class T>
struct ZStackArray {
    uint32 m_lNrEntries;
    T m_Array[N];

    struct iterator {
        T *m_pCurrent;

        iterator() : m_pCurrent(0) {}
        iterator(T *pCurrent) : m_pCurrent(pCurrent) {}
        bool operator!=(const iterator &it) const { return m_pCurrent != it.m_pCurrent; }
        bool operator==(const iterator &it) const { return m_pCurrent == it.m_pCurrent; }
        operator T *() const { return m_pCurrent; }
        iterator operator++(int) {
            iterator it = *this;
            m_pCurrent++;
            return it;
        }
        iterator &operator++() {
            m_pCurrent++;
            return *this;
        }
    };

    ZStackArray() { m_lNrEntries = 0; }
    ZStackArray(const ZStackArray &rhs) { *this = rhs; }
    const ZStackArray &operator=(const ZStackArray &rhs);
    iterator begin() const { return const_cast<T *>(m_Array); }
    iterator end() const { return const_cast<T *>(m_Array) + m_lNrEntries; }
    uint32 TotalNrEntries() const { return m_lNrEntries; }
    uint32 Count() const { return m_lNrEntries; }

    inline int32 Find(const T &lValue) const;
    inline bool Exists(const T &lValue) const;

    T &operator[](int32 lIndex) { return m_Array[lIndex]; }
    const T &operator[](int32 lIndex) const { return m_Array[lIndex]; }
    uint32 Add(const T &value) {
        if (m_lNrEntries + 1 > N) {
            ZDebugBreak();
        }
        m_Array[m_lNrEntries++] = value;
        return m_lNrEntries - 1;
    }

    void Clear() { m_lNrEntries = 0; }

    const T &Get(uint32 lEntryNr) const { return (*this)[lEntryNr]; }
    const T &Peek() const { return Get(m_lNrEntries - 1); }

    void RemoveAt(int32 lIndex) {
        m_Array[lIndex] = m_Array[--m_lNrEntries];
    }
    uint32 GetIndex(T *pEntry) { return pEntry - m_Array; }
    void erase(iterator &it) { RemoveAt(GetIndex(it)); }

    void Remove(uint32 lEntryNr) { m_Array[lEntryNr] = m_Array[--m_lNrEntries]; }

    T Pop() {
        T ret = Get(m_lNrEntries - 1);
        Remove(m_lNrEntries - 1);
        return ret;
    }
};

template <int N, class T>
inline const ZStackArray<N, T> &ZStackArray<N, T>::operator=(const ZStackArray<N, T> &rhs) {
    m_lNrEntries = rhs.m_lNrEntries;
    for (uint32 i = 0; i != m_lNrEntries; i++) {
        m_Array[i] = rhs.m_Array[i];
    }
    return *this;
}

template <int N, class T>
struct ZSafeStackArray : ZStackArray<N, T> {
    const T &Top() const {
        int32 lIndex = this->m_lNrEntries - 1;
        return this->m_Array[lIndex];
    }
};

template <int N, class T, class S>
struct ZStackArrayInsert : ZStackArray<N, T> {
    S m_SortValues[N];

    using ZStackArray<N, T>::Add;
    uint32 Add(const T &lValue, S SortValue) {
        if (this->m_lNrEntries == N) {
            ZDebugBreak();
        }
        int32 a;
        for (a = 0; a != this->m_lNrEntries; a++) {
            if (m_SortValues[a] < SortValue) {
                for (int32 b = this->m_lNrEntries; b != a - 1 && b > 0; b--) {
                    m_SortValues[b] = m_SortValues[b - 1];
                    (*this)[b] = this->m_Array[b - 1];
                }
                break;
            }
        }
        m_SortValues[a] = SortValue;
        this->m_Array[a] = lValue;
        this->m_lNrEntries++;
        return a;
    }
    S GetSortValue(int32 lEntryNr) const { return m_SortValues[lEntryNr]; }

    void Remove(int32 lIndex) {
        uint32 lMoveEntries = this->m_lNrEntries - lIndex - 1;
        if (lMoveEntries) {
#if defined(OPENBLOOD_TARGET_PS2)
            memcpy(&this->m_Array[lIndex], &this->m_Array[lIndex + 1], lMoveEntries * sizeof(T));
            memcpy(&m_SortValues[lIndex], &m_SortValues[lIndex + 1], lMoveEntries * sizeof(S));
#else
            memmove(&this->m_Array[lIndex], &this->m_Array[lIndex + 1], lMoveEntries * sizeof(T));
            memmove(&m_SortValues[lIndex], &m_SortValues[lIndex + 1], lMoveEntries * sizeof(S));
#endif
        }
        this->m_lNrEntries--;
    }
};

#endif
