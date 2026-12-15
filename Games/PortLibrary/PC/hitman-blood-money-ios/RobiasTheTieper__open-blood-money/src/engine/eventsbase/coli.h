#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_COLI_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_COLI_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zmath.h"
#include "engine/collision/old/zcollisionboxold.h"

struct COLI {
    COLI();
    V3 lp;
    V3 ln;
    V3 cp;
    V1 t;
    uint32 m_BoneId;
    STempStripsUniqueId m_HitCache;
    uint32 m_iColiMaterialDescId;
    REF ColiRef;
    V3 vP1;
    V3 vP2;
    V3 vP3;
    bool m_bBothSides;

    void Normal(float *n0) const {
        V3 v0;
        V3 v1;
        vsub(v0, vP2, vP1);
        vsub(v1, vP3, vP1);
        vcross(n0, v1, v0);
        vnorm(n0);
    }
};

typedef char check_coli_size[(sizeof(void *) != 4 || (sizeof(COLI) == 0x68)) ? 1 : -1];

#endif
