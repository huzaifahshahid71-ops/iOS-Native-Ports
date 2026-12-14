#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZCARMOVEMODELIF_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZCARMOVEMODELIF_H

#include "openblood/engine_types.h"
#include "common/zstl/vectorS"
#include "engine/shared/vehicles/ppart.h"

struct SBoneDefinition;

class ZCarMoveModelIF {
public:
    ZCarMoveModelIF();
    ~ZCarMoveModelIF() {}
    void ClearBoneGroups();
    void InitBoneIndexes(const vector_if<SBoneDefinition, uint16> &boneDefs);

    uint16 BODY;                                  // 0x00
    uint16 WHEEL_FRONT_LEFT;                      // 0x02
    uint16 WHEEL_FRONT_RIGHT;                     // 0x04
    uint16 WHEEL_BACK_LEFT;                       // 0x06
    uint16 WHEEL_BACK_RIGHT;                      // 0x08
    uint16 WHEEL_BACK_LEFT_2;                     // 0x0a
    uint16 WHEEL_BACK_RIGHT_2;                    // 0x0c
    uint16 SEAT_FRONT_LEFT;                       // 0x0e
    uint16 SEAT_FRONT_RIGHT;                      // 0x10
    uint16 SEAT_BACK_LEFT;                        // 0x12
    uint16 SEAT_BACK_RIGHT;                       // 0x14
    uint16 DOOR_FRONT_LEFT;                       // 0x16
    uint16 DOOR_FRONT_RIGHT;                      // 0x18
    uint16 DOOR_BACK_LEFT;                        // 0x1a
    uint16 DOOR_BACK_RIGHT;                       // 0x1c
    uint16 WHEELS_BEGIN_INDEX;                    // 0x1e
    uint16 WHEELS_END_INDEX;                      // 0x20
    std::vectorS<uint16, 8> AllWheels;            // 0x24
};

typedef char check_zcarmovemodelif_size[(sizeof(void *) != 4 || (sizeof(ZCarMoveModelIF) == 0x38)) ? 1 : -1];

#endif
