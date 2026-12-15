#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_SCENE_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_SCENE_SI_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"

class ZEngineDataBase;

extern ZEngineDataBase *g_pEngineData;

void Scene__Setobjectpositionv3(REF rObj, v3 pos);
v3 Scene__Getobjectposition(REF rObj);
int Scene__Getgeomsinsidebox(REF rBox, REF &GeomArray, int capacity, unsigned char bStatic, unsigned char bDynamic);
int Scene__Getactorsinbox(REF rBox, REF &ActorArray, int capacity);
unsigned char Scene__Isbox(REF rBox);
unsigned char Scene__Isposinsidebox(REF rBox, v3 pos);
v3 Scene__Getposinbox(REF rBox);
void Scene__Setscale(REF rBox, float x, float y, float z);
float Scene__Getdistancebetweenobjects(REF object1, REF object2);
float Scene__Getdistbetweenobjectandpos(REF object1, v3 vPos);
float Scene__Getdistbetweenobjectandpos2D(REF object1, v3 vPos);
int Scene__Getnumofaccessdenies(REF rFriskBox, REF rFriskTarget);
int Scene__Getdoorstatus(REF rDoor);
REF Scene__Getparent(REF rGeom);
unsigned char Scene__Isshattered(REF rShatterGroup);
unsigned char Scene__Isground(REF rGeom);
unsigned char Scene__Setnoiselevel(REF rRoom, int iNoiseLevel);
int Scene__Getnoiselevel(REF rRoom);

#endif
