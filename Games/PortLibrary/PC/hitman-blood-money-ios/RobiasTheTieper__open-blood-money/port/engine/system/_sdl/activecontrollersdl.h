#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_ACTIVECONTROLLERSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_ACTIVECONTROLLERSDL_H

// The game's active controller (SysInput::m_iActiveController), as the
// game's file-static ActiveController helpers (zhitman3movement.cpp) give it
// to the port's copies of game functions that start a haptic effect.

#include "engine/system/sysinput.h"

static inline SysInput::ZDevice *PortActiveController()
{
    return SysInput::instance->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController);
}

#endif
