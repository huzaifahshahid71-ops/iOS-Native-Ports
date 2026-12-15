#include "engine/drawing/zbonemodifybase.h"
#include "engine/shared/vehicles/zcarmovemodelif.h"
#include "openblood/crt.h"

// 0x00261a80: ZCarMoveModelIF::ZCarMoveModelIF (68 bytes)
ZCarMoveModelIF::ZCarMoveModelIF() {
    BODY = 0;
    WHEEL_FRONT_LEFT = 0;
    WHEEL_FRONT_RIGHT = 0;
    WHEEL_BACK_LEFT = 0;
    WHEEL_BACK_RIGHT = 0;
    WHEEL_BACK_LEFT_2 = 0;
    WHEEL_BACK_RIGHT_2 = 0;
    SEAT_FRONT_LEFT = 0;
    SEAT_FRONT_RIGHT = 0;
    SEAT_BACK_LEFT = 0;
    SEAT_BACK_RIGHT = 0;
    DOOR_FRONT_LEFT = 0;
    DOOR_FRONT_RIGHT = 0;
    DOOR_BACK_LEFT = 0;
    DOOR_BACK_RIGHT = 0;
    AllWheels.m_iSize = 0;
}

// 0x00261ac4: ZCarMoveModelIF::ClearBoneGroups (8 bytes)
void ZCarMoveModelIF::ClearBoneGroups() {
    AllWheels.m_iSize = 0;
}

// 0x00261acc: ZCarMoveModelIF::InitBoneIndexes (968 bytes)
void ZCarMoveModelIF::InitBoneIndexes(const vector_if<SBoneDefinition, uint16> &boneDefs) {
    ClearBoneGroups();
    for (const SBoneDefinition *it = boneDefs.begin(); it != boneDefs.end(); ++it) {
        if (strcasecmp(it->Name, "BODY") == 0)
            BODY = boneDefs.to_index(it);

        if (strcasecmp(it->Name, "WHEEL_FRONT_LEFT") == 0) {
            WHEEL_FRONT_LEFT = boneDefs.to_index(it);
            AllWheels.push_back(WHEEL_FRONT_LEFT);
        }

        if (strcasecmp(it->Name, "WHEEL_FRONT_RIGHT") == 0) {
            WHEEL_FRONT_RIGHT = boneDefs.to_index(it);
            AllWheels.push_back(WHEEL_FRONT_RIGHT);
        }

        if (strcasecmp(it->Name, "WHEEL_BACK_LEFT") == 0) {
            WHEEL_BACK_LEFT = boneDefs.to_index(it);
            AllWheels.push_back(WHEEL_BACK_LEFT);
        }

        if (strcasecmp(it->Name, "WHEEL_BACK_RIGHT") == 0) {
            WHEEL_BACK_RIGHT = boneDefs.to_index(it);
            AllWheels.push_back(WHEEL_BACK_RIGHT);
        }

        if (strcasecmp(it->Name, "WHEEL_BACK_LEFT_2") == 0) {
            WHEEL_BACK_LEFT_2 = boneDefs.to_index(it);
            AllWheels.push_back(WHEEL_BACK_LEFT_2);
        }

        if (strcasecmp(it->Name, "WHEEL_BACK_RIGHT_2") == 0) {
            WHEEL_BACK_RIGHT_2 = boneDefs.to_index(it);
            AllWheels.push_back(WHEEL_BACK_RIGHT_2);
        }

        if (strcasecmp(it->Name, "SEAT_FRONT_LEFT") == 0)
            SEAT_FRONT_LEFT = boneDefs.to_index(it);

        if (strcasecmp(it->Name, "SEAT_FRONT_RIGHT") == 0)
            SEAT_FRONT_RIGHT = boneDefs.to_index(it);

        if (strcasecmp(it->Name, "SEAT_BACK_LEFT") == 0)
            SEAT_BACK_LEFT = boneDefs.to_index(it);

        if (strcasecmp(it->Name, "SEAT_BACK_RIGHT") == 0)
            SEAT_BACK_RIGHT = boneDefs.to_index(it);

        if (strcasecmp(it->Name, "DOOR_FRONT_LEFT") == 0)
            DOOR_FRONT_LEFT = boneDefs.to_index(it);

        if (strcasecmp(it->Name, "DOOR_FRONT_RIGHT") == 0)
            DOOR_FRONT_RIGHT = boneDefs.to_index(it);

        if (strcasecmp(it->Name, "DOOR_BACK_LEFT") == 0)
            DOOR_BACK_LEFT = boneDefs.to_index(it);

        if (strcasecmp(it->Name, "DOOR_BACK_RIGHT") == 0)
            DOOR_BACK_RIGHT = boneDefs.to_index(it);
    }
}
