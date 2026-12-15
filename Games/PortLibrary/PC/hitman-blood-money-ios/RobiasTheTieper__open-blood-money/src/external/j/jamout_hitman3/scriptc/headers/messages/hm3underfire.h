#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_HM3UNDERFIRE_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_HM3UNDERFIRE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_hm3underfire {
    unsigned char btotheleft;
    REF rattacker;
    REF rweapon;
    float x;
    float y;
    float z;
    float dx;
    float dy;
    float dz;
};

typedef _zmsg_hm3underfire zmsg_hm3underfire;

enum {
    MSG_HM3_UnderFire = 0x923
};

inline void SendHM3UnderFire(ZGEOM *pGeom, REF rattacker, REF rweapon, float x, float y, float z, float dx, float dy, float dz, bool bToTheLeft) {
    zmsg_hm3underfire _xmit_data;
    _xmit_data.btotheleft = bToTheLeft;
    _xmit_data.rattacker = rattacker;
    _xmit_data.rweapon = rweapon;
    _xmit_data.x = x;
    _xmit_data.y = y;
    _xmit_data.z = z;
    _xmit_data.dx = dx;
    _xmit_data.dy = dy;
    _xmit_data.dz = dz;
    pGeom->SendCommand(MSG_HM3_UnderFire, &_xmit_data, 0);
}

#endif
