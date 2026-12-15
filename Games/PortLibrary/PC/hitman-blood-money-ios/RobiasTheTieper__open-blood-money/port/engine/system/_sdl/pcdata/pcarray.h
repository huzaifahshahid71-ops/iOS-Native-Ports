#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCARRAY_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCARRAY_H

// The growable arrays of the PC data converters (pcprims.cpp,
// pccollision.cpp); the port's units build with -nostdinc++. An all-zero
// one (a calloc'd or memset record holding it) is an empty, healthy array. A
// failed allocation leaves the contents as they were and sets bFailed for
// good, so a converter may push without checking each call and test Ok()
// once before it uses the result.

#include "engine/system/_sdl/portbytes.h"
#include "openblood/engine_types.h"
#include <stdlib.h>
#include <string.h>

template <class T> struct TPcArray {
    T *p;
    uint32 n;
    uint32 cap;
    bool bFailed;

    TPcArray() : p(0), n(0), cap(0), bFailed(false) {}
    ~TPcArray() { free(p); }

    bool Ok() const { return !bFailed; }

    bool Reserve(uint32 lCount)
    {
        if (bFailed)
            return false;
        if (lCount <= cap)
            return true;
        uint32 lNew = cap ? cap : 16;
        while (lNew < lCount)
            lNew *= 2;
        T *pNew = static_cast<T *>(realloc(p, static_cast<size_t>(lNew) * sizeof(T)));
        if (!pNew) {
            bFailed = true;
            return false;
        }
        p = pNew;
        cap = lNew;
        return true;
    }

    bool Resize(uint32 lCount)
    {
        if (!Reserve(lCount))
            return false;
        n = lCount;
        return true;
    }

    bool Push(const T &Value)
    {
        // Value may be an element of this array (FirstNew.Push(FirstNew[i])),
        // which Reserve's realloc moves.
        const T Copy = Value;
        if (n == cap && !Reserve(n + 1))
            return false;
        p[n++] = Copy;
        return true;
    }

    T &operator[](uint32 i) { return p[i]; }
    const T &operator[](uint32 i) const { return p[i]; }
    void Clear() { n = 0; }

    // Hands the storage over (the caller frees it).
    T *Detach()
    {
        T *pOut = p;
        p = 0;
        n = cap = 0;
        return pOut;
    }

private:
    TPcArray(const TPcArray &);
    TPcArray &operator=(const TPcArray &);
};

// A byte buffer the converters write their output into, little-endian.
struct SPcBytes : TPcArray<uint8> {
    bool Put(const void *pData, uint32 lSize)
    {
        if (!Reserve(n + lSize))
            return false;
        memcpy(p + n, pData, lSize);
        n += lSize;
        return true;
    }
    bool U8(uint8 lValue) { return Put(&lValue, 1); }
    bool U16(uint16 lValue)
    {
        uint8 a[2];
        PortWriteU16LE(a, lValue);
        return Put(a, 2);
    }
    bool U32(uint32 lValue)
    {
        uint8 a[4];
        PortWriteU32LE(a, lValue);
        return Put(a, 4);
    }
    bool I32(int32 lValue) { return U32(static_cast<uint32>(lValue)); }
    bool F32(float fValue)
    {
        uint8 a[4];
        PortWriteF32LE(a, fValue);
        return Put(a, 4);
    }
    bool Zero(uint32 lSize)
    {
        if (!Reserve(n + lSize))
            return false;
        memset(p + n, 0, lSize);
        n += lSize;
        return true;
    }
    bool Align(uint32 lAlign) { return Zero((lAlign - n % lAlign) % lAlign); }
};

#endif
