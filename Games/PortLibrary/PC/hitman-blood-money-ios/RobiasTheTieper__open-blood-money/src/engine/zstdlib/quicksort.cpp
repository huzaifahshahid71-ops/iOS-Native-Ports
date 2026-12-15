#include "engine/zstdlib/quicksort.h"
#include "engine/zstdlib/zmath.h"

static uint32 uSeed = 0x026065ca;

inline int32 RandRange(int32 _min, int32 _max) {
    int32 m = uSeed & 0xffffff;
    int32 iTmp = static_cast<int32>(static_cast<float>(m) / static_cast<float>(_max - _min + 1));
    iTmp = m + -(_max - _min + 1) * iTmp;
    return iTmp + _min;
}

// 0x00116f34: QuickSort (384 bytes)
void QuickSort(uintptr *pSortBuffer, int32 iLeft, int32 iRight) {
    uint32 t = uSeed & 31;
    t = uSeed << t;
    t |= uSeed >> (32 - t);
    uSeed += t + 3;
    int32 iL = iLeft;
    int32 iR = iRight;
    int32 n = iRight - iLeft + 1;
    uintptr uMid = pSortBuffer[RandRange(0, n - 1) + iLeft];
    uintptr uTmp;
    do {
        while (pSortBuffer[iL] < uMid) {
            iL++;
        }
        while (uMid < pSortBuffer[iR]) {
            iR--;
        }
        if (iL <= iR) {
            uTmp = pSortBuffer[iL];
            pSortBuffer[iL] = pSortBuffer[iR];
            pSortBuffer[iR] = uTmp;
            iL++;
            iR--;
        }
    } while (iL <= iR);
    if (iLeft < iR)
        QuickSort(pSortBuffer, iLeft, iR);
    if (iL < iRight)
        QuickSort(pSortBuffer, iL, iRight);
}

// 0x001170b4: QuickSort (432 bytes)
void QuickSort(uint32 *pSortBuffer, uint32 *pDataBuffer, int32 iLeft, int32 iRight) {
    uint32 t = uSeed & 31;
    t = uSeed << t;
    t |= uSeed >> (32 - t);
    uSeed += t + 3;
    int32 iL = iLeft;
    int32 iR = iRight;
    int32 n = iRight - iLeft + 1;
    uint32 uMid = pSortBuffer[RandRange(0, n - 1) + iLeft];
    uint32 uTmp;
    do {
        while (pSortBuffer[iL] < uMid) {
            iL++;
        }
        while (uMid < pSortBuffer[iR]) {
            iR--;
        }
        if (iL <= iR) {
            uTmp = pSortBuffer[iL];
            pSortBuffer[iL] = pSortBuffer[iR];
            pSortBuffer[iR] = uTmp;
            uTmp = pDataBuffer[iL];
            pDataBuffer[iL] = pDataBuffer[iR];
            pDataBuffer[iR] = uTmp;
            iL++;
            iR--;
        }
    } while (iL <= iR);
    if (iLeft < iR)
        QuickSort(pSortBuffer, pDataBuffer, iLeft, iR);
    if (iL < iRight)
        QuickSort(pSortBuffer, pDataBuffer, iL, iRight);
}
