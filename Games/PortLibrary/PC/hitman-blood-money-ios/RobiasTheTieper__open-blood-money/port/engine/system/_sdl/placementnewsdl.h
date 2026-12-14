#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PLACEMENTNEWSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PLACEMENTNEWSDL_H

// Placement new for port units, which cannot include <new>, and static storage
// to build one object in. The operator shares its guard with the engine's copy
// in src/common/zstl/zstlvector.h, so either header may come first.

#include "openblood/crt.h"

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pAddress) throw() { return pAddress; }
#endif

// Room for one T, aligned for any member it can hold (a vtable pointer, 64-bit
// integers, floating point), for an object built in place with placement new.
template <class T>
union TPlacementStorage {
    char aBytes[sizeof(T)];
    void *pAlignPointer;
    long long lAlignInteger;
    long double fAlignFloat;

    void *Address() { return aBytes; }
};

#endif
