#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_SECURITYCAMERA_OBJECTVISIBLEUPDATE_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_SECURITYCAMERA_OBJECTVISIBLEUPDATE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_securitycamera_objectvisibleupdate {
    REF camera;
    REF object;
    int data;
    int extradata;
};

typedef _zmsg_securitycamera_objectvisibleupdate zmsg_securitycamera_objectvisibleupdate;

enum {
    MSG_SecurityCamera_ObjectVisibleUpdate = 0x816
};

inline void SendSecurityCameraObjectVisibleUpdate(REF rTarget, ZEventBase *pSender, void *pData) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rTarget);
    REF camera = pSender->GetBaseGeom()->GetRef();
    // Three 32-bit words: REF is pointer-sized natively, so the payload must be
    // addressed through endian_REF rather than through REF*.
    REF object = static_cast<endian_REF *>(pData)[0];
    int data = static_cast<int>(static_cast<endian_REF *>(pData)[1]);
    int extradata = static_cast<int>(static_cast<endian_REF *>(pData)[2]);
    zmsg_securitycamera_objectvisibleupdate _xmit_data;
    _xmit_data.camera = camera;
    _xmit_data.object = object;
    _xmit_data.data = data;
    _xmit_data.extradata = extradata;
    pGeom->SendCommand(MSG_SecurityCamera_ObjectVisibleUpdate, &_xmit_data, 0);
}

#endif
