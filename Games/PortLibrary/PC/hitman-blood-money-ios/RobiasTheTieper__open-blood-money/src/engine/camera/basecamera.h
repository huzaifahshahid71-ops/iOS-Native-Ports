#ifndef OPENBLOOD_INCLUDE_ENGINE_CAMERA_BASECAMERA_H
#define OPENBLOOD_INCLUDE_ENGINE_CAMERA_BASECAMERA_H

#include "openblood/engine_types.h"

class ZBaseGeom;

void KeyControlGeom(ZBaseGeom *pBaseGeom, const float fMoveSpeed);

// Priorities select which event list an event base is processed in. Recovered
// from the debug type records for ZEventBase and its derived event classes.
enum EEventPriority {
    PRIORITY_Normal = 0,
    PRIORITY_AboveNormal = 1,
    PRIORITY_Elevator = 2,
    PRIORITY_High = 3,
    PRIORITY_VeryHigh = 4,
    PRIORITY_SuperHigh = 5,
    PRIORITY_BaseCamera = 6,
    PRIORITY_PostFilter = 7,
    PRIORITY_PostFilterHigh = 8,
    INACTIVE_LIST = 9,
    NUMBER_OF_EVENT_LISTS = 10
};

#endif
