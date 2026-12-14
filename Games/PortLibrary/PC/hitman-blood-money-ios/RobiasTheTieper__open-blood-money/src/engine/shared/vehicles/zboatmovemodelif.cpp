#include "engine/drawing/zbonemodifybase.h"
#include "engine/shared/vehicles/zboatmovemodelif.h"
#include "openblood/crt.h"

// 0x002641b4: ZBoatMoveModelIF::ZBoatMoveModelIF (32 bytes)
ZBoatMoveModelIF::ZBoatMoveModelIF() {
    BODY = 0;
    SEAT_FRONT_LEFT = 0;
    SEAT_FRONT_RIGHT = 0;
    SEAT_MID_LEFT = 0;
    SEAT_MID_RIGHT = 0;
    SEAT_BACK_LEFT = 0;
    SEAT_BACK_RIGHT = 0;
}

// 0x002641d4: ZBoatMoveModelIF::InitBoneIndexes (400 bytes)
void ZBoatMoveModelIF::InitBoneIndexes(const vector_if<SBoneDefinition, uint16> &boneDefs) {
    for (const SBoneDefinition *it = boneDefs.begin(); it != boneDefs.end(); ++it) {
        if (strcmp(it->Name, "BODY") == 0) {
            BODY = boneDefs.to_index(it);
        }
        if (strcmp(it->Name, "SEAT_FRONT_LEFT") == 0) {
            SEAT_FRONT_LEFT = boneDefs.to_index(it);
        }
        if (strcmp(it->Name, "SEAT_FRONT_RIGHT") == 0) {
            SEAT_FRONT_RIGHT = boneDefs.to_index(it);
        }
        if (strcmp(it->Name, "SEAT_MID_LEFT") == 0) {
            SEAT_MID_LEFT = boneDefs.to_index(it);
        }
        if (strcmp(it->Name, "SEAT_MID_RIGHT") == 0) {
            SEAT_MID_RIGHT = boneDefs.to_index(it);
        }
        if (strcmp(it->Name, "SEAT_BACK_LEFT") == 0) {
            SEAT_BACK_LEFT = boneDefs.to_index(it);
        }
        if (strcmp(it->Name, "SEAT_BACK_RIGHT") == 0) {
            SEAT_BACK_RIGHT = boneDefs.to_index(it);
        }
    }
}

