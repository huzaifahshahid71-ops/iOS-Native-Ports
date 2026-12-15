#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_EVENTCAMERATYPE_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_EVENTCAMERATYPE_H

enum _eEventCameraType {
    eEventCameraType_None = 0,
    eEventCameraType_DeadBody = 1,
    eEventCameraType_Sniper = 2,
    eEventCameraType_TopView = 3,
    eEventCameraType_FrontView = 4,
    eEventCameraType_CamBoneAnim = 5,
    eEventCameraType_AttachToGeom = 6,
    eEventCameraType_AttachToGeomLookAtGeom = 7,
    eEventCameraType_BombTrigger = 8,
    eEventCameraType_ActorFall = 9,
    eEventCameraType_SecurityCamera = 10,
    eEventCameraType_SideView = 11
};

typedef _eEventCameraType eEventCameraType;

#endif
