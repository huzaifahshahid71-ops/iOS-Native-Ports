#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_CAR_SI_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_CAR_SI_H

#include "openblood/engine_types.h"
#include "openblood/refcast.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/shared/vehicles/orgcarmovemodel.h"
#include "engine/shared/vehicles/pathmover.h"
#include "engine/shared/vehicles/zcar.h"

void Zcar__Moveto(REF Ref, v3 pos, unsigned char bStopAtDist);
v3 Zcar__Getpathendpoint(REF Ref);
v3 Zcar__Getpathstartpoint(REF Ref);
void Zcar__Setpath(REF Ref, REF rPath, unsigned char bInitDirPos);
void Zcar__Attachactortoseat(REF Ref, REF actor, int seat);
void Zcar__Detachactorfromseat(REF Ref, REF actor, int seat);
void Zcar__Tempstop(REF Ref, float fStopDist);

template <>
ZCar *ref_cast<ZCar>(REF ref);

#endif
