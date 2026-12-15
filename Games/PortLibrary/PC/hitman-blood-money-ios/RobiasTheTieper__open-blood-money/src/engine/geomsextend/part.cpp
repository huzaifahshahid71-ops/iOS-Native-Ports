#include "engine/shared/vehicles/ppart.h"

// 0x0019d188: PPart::SetNumberOfBones (32 bytes)
void PPart::SetNumberOfBones(uint16 iNumBones) {
    BonesL.set_size(iNumBones);
    BoneDefs.set_size(iNumBones);
    OriginalBonesG.set_size(iNumBones);
}

