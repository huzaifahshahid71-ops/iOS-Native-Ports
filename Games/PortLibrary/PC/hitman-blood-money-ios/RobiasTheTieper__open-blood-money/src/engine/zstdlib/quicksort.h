#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_QUICKSORT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_QUICKSORT_H

#include "openblood/engine_types.h"

void QuickSort(uintptr *pSortBuffer, int32 iLeft, int32 iRight);
void QuickSort(uint32 *pSortBuffer, uint32 *pDataBuffer, int32 iLeft, int32 iRight);

#endif
