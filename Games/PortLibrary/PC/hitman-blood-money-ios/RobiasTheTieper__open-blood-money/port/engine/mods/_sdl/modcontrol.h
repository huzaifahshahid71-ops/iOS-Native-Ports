#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODCONTROL_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODCONTROL_H

#include "openblood/engine_types.h"

enum EModControlRequest {
    MOD_CONTROL_REQUEST_NONE = 0,
    MOD_CONTROL_REQUEST_ACTION = 1,
    MOD_CONTROL_REQUEST_EQUIP = 2,
    MOD_CONTROL_REQUEST_HOLSTER = 3
};

enum EModControlMenu {
    MOD_CONTROL_MENU_ANY = -1,
    MOD_CONTROL_MENU_ACTION = 0,
    MOD_CONTROL_MENU_PICKUP = 1
};

struct SModControlRequest {
    int32 lType;
    int32 lMenu;
    int32 lActionType;
    REF rObject;
};

bool PortModControlPendingRequest(SModControlRequest *pRequest);
void PortModControlFinishRequest(bool bDone);
bool PortModControlStick(float *pfX, float *pfY, float fDeadZone);
bool PortModControlForcedAction(const char *pszName);

#endif
