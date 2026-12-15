#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_M02_DRINKAPHRO_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_M02_DRINKAPHRO_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

enum {
    MSG_M02_DrinkAphro = 0x897
};

inline void SendM02_DrinkAphro(REF rTarget) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rTarget);
    pGeom->SendCommand(static_cast<ZMSG>(MSG_M02_DrinkAphro), 0, 0);
}

#endif
