#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_PHYSICS_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_PHYSICS_SI_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"

class ZEngineDataBase;

extern ZEngineDataBase *g_pEngineData;

unsigned char Physics__Releasebone(int lRefToBreak, v3 vPos, float fRadius);
unsigned char Physics__Setvelocity(int lRefRigidBody, float fXdeg, float fYdeg, float fZdeg, v3 vVelocity);

#endif
