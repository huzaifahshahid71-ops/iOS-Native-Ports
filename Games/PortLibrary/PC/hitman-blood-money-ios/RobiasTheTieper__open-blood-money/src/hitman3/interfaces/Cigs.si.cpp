#include "hitman3/background/Cigs.h"
#include "engine/geomsbase/zgeom.h"

// 0x00412900: Cigs__Getcig (68 bytes)
REF Cigs__Getcig(REF Ref, REF &smoke) {
    ZCigs *pCigs = static_cast<ZCigs *>(ZGEOM::RefToPtr(Ref));
    if (pCigs) {
        smoke = 0;
        return pCigs->GetCig(smoke);
    }
    return 0;
}

// 0x00412944: Cigs__Freecig (64 bytes)
void Cigs__Freecig(REF Ref, REF r) {
    ZCigs *pCigs = static_cast<ZCigs *>(ZGEOM::RefToPtr(Ref));
    if (pCigs)
        pCigs->FreeCig(r);
}

