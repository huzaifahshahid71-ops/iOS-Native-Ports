#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_SECURITYCAMERA_DEACTIVATE_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_SECURITYCAMERA_DEACTIVATE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_securitycamera_deactivate {
    REF camera;
};

typedef _zmsg_securitycamera_deactivate zmsg_securitycamera_deactivate;

enum {
    MSG_SecurityCamera_Deactivate = 0x818
};

inline void SendSecurityCameraDeactivate(REF rTarget, ZEventBase *pSender) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rTarget);
    REF camera = pSender->GetBaseGeom()->GetRef();
    zmsg_securitycamera_deactivate _xmit_data;
    _xmit_data.camera = camera;
    pGeom->SendCommand(MSG_SecurityCamera_Deactivate, &_xmit_data, 0);
}

#endif
