#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_PTRTABLESDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_PTRTABLESDL_H

// The renderer's caches keyed by a pointer (a prim, an instance, a geom):
// open-addressing tables of a power-of-two number of slots, probed linearly,
// kept at most half full and doubled as they fill. A slot is a struct whose
// key member is 0 while the slot is empty.

#include "openblood/engine_types.h"
#include <SDL3/SDL_stdinc.h>

// A pointer's hash (Fibonacci hashing: the high half of the address times
// 2^64 / phi); mask it to the table's size.
static inline uint32 PtrHashSDL(const void *pKey)
{
    const uint64 lKey = static_cast<uint64>(reinterpret_cast<uintptr>(pKey)) >> 2;
    return static_cast<uint32>((lKey * 0x9e3779b97f4a7c15ull) >> 32);
}

// pKey's slot in a table of lCapacity slots keyed by the member pmKey, or the
// empty slot where it would go.
template <class TSlot, class TKey>
inline TSlot *PtrTableSlotSDL(TSlot *pSlots, uint32 lCapacity, TKey *TSlot::*pmKey, const void *pKey)
{
    uint32 lIndex = PtrHashSDL(pKey) & (lCapacity - 1);
    while (pSlots[lIndex].*pmKey && pSlots[lIndex].*pmKey != pKey)
        lIndex = (lIndex + 1) & (lCapacity - 1);
    return &pSlots[lIndex];
}

// Doubles the table (lInitial slots when it has none) and moves its entries
// over. A failed allocation keeps the table as it was and returns false.
template <class TSlot, class TKey>
inline bool PtrTableGrowSDL(TSlot **ppSlots, uint32 *plCapacity, uint32 lInitial, TKey *TSlot::*pmKey)
{
    const uint32 lCapacity = *plCapacity ? *plCapacity * 2 : lInitial;
    TSlot *pSlots = static_cast<TSlot *>(SDL_calloc(lCapacity, sizeof(TSlot)));
    if (!pSlots)
        return false;
    for (uint32 i = 0; i != *plCapacity; i++) {
        if ((*ppSlots)[i].*pmKey)
            *PtrTableSlotSDL(pSlots, lCapacity, pmKey, (*ppSlots)[i].*pmKey) = (*ppSlots)[i];
    }
    SDL_free(*ppSlots);
    *ppSlots = pSlots;
    *plCapacity = lCapacity;
    return true;
}

// Makes room for one more entry in a table holding lCount, growing it past
// half full. False when it cannot take another (it could not grow and has no
// empty slot to spare): the caller then goes without the entry.
template <class TSlot, class TKey>
inline bool PtrTableReserveSDL(TSlot **ppSlots, uint32 *plCapacity, uint32 lCount, uint32 lInitial, TKey *TSlot::*pmKey)
{
    if ((lCount + 1) * 2 <= *plCapacity)
        return true;
    return PtrTableGrowSDL(ppSlots, plCapacity, lInitial, pmKey) || lCount + 1 < *plCapacity;
}

#endif
