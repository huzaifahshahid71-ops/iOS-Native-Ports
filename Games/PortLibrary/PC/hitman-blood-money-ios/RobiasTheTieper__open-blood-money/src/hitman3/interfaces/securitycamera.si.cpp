#include "hitman3/background/securitycamera.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/ScriptInterfaces/v3.h"

// 0x00411c88: Zhm3Securitycamera__Getfusebox (92 bytes)
REF Zhm3Securitycamera__Getfusebox(REF rthis) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rthis);
    ZSecurityCamera *pCamera = 0;
    if (pObject)
        pCamera = static_cast<ZSecurityCamera *>(pObject->FindEvent("SecurityCamera"));
    if (pCamera)
        return pCamera->GetFuseBox();
    return 0;
}

// 0x00411ce4: Zhm3Securitycamera__Getradiochannel (80 bytes)
int Zhm3Securitycamera__Getradiochannel(REF rthis) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rthis);
    ZSecurityCamera *pCamera = 0;
    if (pObject)
        pCamera = static_cast<ZSecurityCamera *>(pObject->FindEvent("SecurityCamera"));
    if (pCamera)
        return pCamera->m_iRadioChannel;
    return 0;
}

// 0x00411d34: Zhm3Securitycamera__Getfootpoint (124 bytes)
v3 Zhm3Securitycamera__Getfootpoint(REF rthis) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rthis);
    ZSecurityCamera *pCamera = 0;
    v3 footPoint;
    if (pObject)
        pCamera = static_cast<ZSecurityCamera *>(pObject->FindEvent("SecurityCamera"));
    if (pCamera)
        pCamera->GetFootPoint(&footPoint.x);
    return footPoint;
}

