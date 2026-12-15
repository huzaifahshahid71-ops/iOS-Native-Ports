#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_SECURITYCAMERA_ACTIVATE_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_SECURITYCAMERA_ACTIVATE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_securitycamera_activate {
    REF camera;
};

typedef _zmsg_securitycamera_activate zmsg_securitycamera_activate;

enum {
    MSG_SecurityCamera_Activate = 0x817
};

inline void SendSecurityCameraActivate(REF rTarget, ZEventBase *pSender) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rTarget);
    REF camera = pSender->GetBaseGeom()->GetRef();
    zmsg_securitycamera_activate _xmit_data;
    _xmit_data.camera = camera;
    pGeom->SendCommand(MSG_SecurityCamera_Activate, &_xmit_data, 0);
}

#endif
