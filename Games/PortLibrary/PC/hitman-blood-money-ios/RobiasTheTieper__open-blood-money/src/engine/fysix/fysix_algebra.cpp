#include "engine/fysix/fysix_algebra.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"

static const float MIN_VECTOR_LENGTH = 0.000001f;

static inline int32 IsShorterThan(float fValue, float fLimit) {
    return *reinterpret_cast<const int32 *>(&fValue) < *reinterpret_cast<const int32 *>(&fLimit);
}

// 0x0025b9d0: Solve3x3System (400 bytes)
bool Solve3x3System(const float *base2, const float *target2_global, float *lincomb) {
    float d = base2[0] * base2[4] * base2[8] + base2[1] * base2[5] * base2[6] + base2[2] * base2[3] * base2[7]
        - base2[2] * base2[4] * base2[6] - base2[1] * base2[3] * base2[8] - base2[0] * base2[5] * base2[7];
    float fAbsD = ZAbs(d);
    if (IsShorterThan(fAbsD, MIN_VECTOR_LENGTH))
        return false;
    float invd = 1.0f / d;
    lincomb[0] = (target2_global[0] * base2[4] * base2[8] + target2_global[1] * base2[5] * base2[6]
                     + target2_global[2] * base2[3] * base2[7] - target2_global[2] * base2[4] * base2[6]
                     - target2_global[1] * base2[3] * base2[8] - target2_global[0] * base2[5] * base2[7])
        * invd;
    lincomb[1] = (base2[0] * target2_global[1] * base2[8] + base2[1] * target2_global[2] * base2[6]
                     + base2[2] * target2_global[0] * base2[7] - base2[2] * target2_global[1] * base2[6]
                     - base2[1] * target2_global[0] * base2[8] - base2[0] * target2_global[2] * base2[7])
        * invd;
    lincomb[2] = (base2[0] * base2[4] * target2_global[2] + base2[1] * base2[5] * target2_global[0]
                     + base2[2] * base2[3] * target2_global[1] - base2[2] * base2[4] * target2_global[0]
                     - base2[1] * base2[3] * target2_global[2] - base2[0] * base2[5] * target2_global[1])
        * invd;
    return true;
}

// 0x0025bb60: RandomUnitVector (236 bytes)
void RandomUnitVector(float *v) {
    float fLength;
    do {
        zmath::vset(v, -0.5f + g_pSysInterface->FRand(0, 0), -0.5f + g_pSysInterface->FRand(0, 0),
            -0.5f + g_pSysInterface->FRand(0, 0));
        fLength = vlen(v);
    } while (IsShorterThan(fLength, MIN_VECTOR_LENGTH));
    vscalar(v, 1.0f / fLength);
}
