#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZTREFTAB_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZTREFTAB_H

#include "engine/zstdlib/zstackarray.h"

template <int N, class T> inline int32 ZStackArray<N, T>::Find(const T &lValue) const {
    for (uint32 i = 0; i != m_lNrEntries; i++) {
        if (m_Array[i] == lValue) {
            return i;
        }
    }
    return -1;
}

template <int N, class T> inline bool ZStackArray<N, T>::Exists(const T &lValue) const {
    return Find(lValue) != -1;
}

#endif
