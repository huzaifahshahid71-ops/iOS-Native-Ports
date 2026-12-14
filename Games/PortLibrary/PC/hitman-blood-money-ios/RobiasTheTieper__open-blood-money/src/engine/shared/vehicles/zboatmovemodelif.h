#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZBOATMOVEMODELIF_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZBOATMOVEMODELIF_H

#include "openblood/engine_types.h"
#include "engine/shared/vehicles/ppart.h"

struct SBoneDefinition;

class ZBoatMoveModelIF {
public:
    ZBoatMoveModelIF();
    void InitBoneIndexes(const vector_if<SBoneDefinition, uint16> &boneDefs);

    unsigned short BODY;                         // 0x0
    unsigned short SEAT_FRONT_LEFT;              // 0x2
    unsigned short SEAT_FRONT_RIGHT;             // 0x4
    unsigned short SEAT_MID_LEFT;                // 0x6
    unsigned short SEAT_MID_RIGHT;               // 0x8
    unsigned short SEAT_BACK_LEFT;               // 0xa
    unsigned short SEAT_BACK_RIGHT;              // 0xc
};

typedef char check_zboatmovemodelif_size[(sizeof(void *) != 4 || (sizeof(ZBoatMoveModelIF) == 0xe)) ? 1 : -1];

#endif
