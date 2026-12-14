#include "engine/audio/soundengine/locationcontroller.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zmath.h"

// 0x001648dc: ZLocationController::ZLocationController (48 bytes)
ZLocationController::ZLocationController() {
    m_pCurrentLocation = 0;
    m_pPreviousLocation = 0;
    m_rCurrentRoom = 0;
}

// 0x0016490c: ZLocationController::Update (108 bytes)
void ZLocationController::Update(ZROOM *pRoom, float *vListener) {
    if (pRoom) {
        V3 position;
        M33 matrix;
        mreset(matrix);
        float x = vListener[0];
        float y = vListener[1];
        float z = vListener[2];
        position[0] = x;
        position[1] = y;
        position[2] = z;
        pRoom->GetLocalMatPos(matrix, position);
    }
}

