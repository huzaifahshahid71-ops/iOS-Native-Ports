#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ZGEOM_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ZGEOM_SI_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/ScriptInterfaces/v3.h"

ZGEOM *GetGeom(REF Ref);
void Zgeom__Printname(REF Ref);
v3 Zgeom__Getsize(REF Ref);
void Zgeom__Setposition(REF Ref, float x, float y, float z);
v3 Zgeom__Getposition(REF Ref);
unsigned char Zgeom__Hascontroller(REF Ref, const char *name);
void Zgeom__Makeinactive(REF Ref);
void Zgeom__Hide(REF Ref, unsigned char bValue);
void Zgeom__Getlocalpoint(REF Ref, v3 &pos);
float Zgeom__Getdistancetoobject(REF Ref, REF rObject);
float Zgeom__Getdistancetopos(REF Ref, v3 pos);
float Zgeom__Getangletoobject(REF Ref, REF rObj);
// The shipped interface returns the in-view flag in a full word: a one-byte
// return adds an `andi 0xff` narrowing that the original does not contain.
int Zgeom__Isinview(REF Ref);
float Zgeom__Getangletogeomdir(REF Ref, REF rObj);
void Zgeom__Copyobjectposdir(REF Ref, REF rSource);
void Zgeom__Copyobjectpos(REF Ref, REF rSource);
void Zgeom__Copyobjectdir(REF Ref, REF rSource);
unsigned char Zgeom__Checkworldpointinside(REF Ref, v3 p);
float Zgeom__Getdistancetoitem(REF Ref, REF rItem);
void Zgeom__Makeactive(REF Ref);
void Zgeom__Setposdir(REF Ref, v3 &pos, v3 &dir);
void Zgeom__Getposdir(REF Ref, v3 &pos, v3 &dir);
v3 Zgeom__Getobjectrelpos(REF Ref, float x, float y, float z);
unsigned char Zgeom__Getclosestposdirinbox(REF Ref, REF rCage, REF rObj, float dist, v3 &boxPos, v3 &boxDir);

#endif
