#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_HM3BOID_SI_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_HM3BOID_SI_H

#include "hitman3/characters/hm3boid.h"
#include "engine/ScriptInterfaces/scene.si.h"

ZHM3Boid *GetZHM3Boid(REF Ref);
void Zhm3Boid__Die(REF Ref);
float Zhm3Boid__Getdistancefrombonetoobject(REF Ref, int bone, REF rObj);
v3 Zhm3Boid__Getfacing(REF Ref);
void Zhm3Boid__Disableboid(REF Ref);
void Zhm3Boid__Disableallbehaviors(REF Ref);
void Zhm3Boid__Updatelocalspace(REF Ref, unsigned char bOnOff);
void Zhm3Boid__Setminmaxspeed(REF Ref, float minSpeed, float maxSpeed);
void Zhm3Boid__Setglobalbonescale(REF Ref, float fScale);
void Zhm3Boid__Resetspeed(REF Ref);
void Zhm3Boid__Setminmaxforce(REF Ref, float minForce, float maxForce);
void Zhm3Boid__Setvisionrangeandangle(REF Ref, float range, float angle);
void Zhm3Boid__Applyconstantforce(REF Ref, float x, float y, float z, unsigned char onOff);
void Zhm3Boid__Enablebanking(REF Ref, unsigned char bOnOff);
void Zhm3Boid__Setforceconstraint(REF Ref, float x, float y, float z);
void Zhm3Boid__Enableseparation(REF Ref, float separationDist, int priority);
void Zhm3Boid__Enablecohesion(REF Ref, int priority);
void Zhm3Boid__Enableallignment(REF Ref, int priority);
void Zhm3Boid__Enableflee(REF Ref, REF rFlee, float threshold, int priority);
void Zhm3Boid__Enablefall(REF Ref, float x, float y, float z, int priority);
void Zhm3Boid__Enablestayinbox(REF Ref, REF rBox, int priority);
void Zhm3Boid__Enablestayinspherepos(REF Ref, v3 p, float radius, int priority);
void Zhm3Boid__Enablestayinsphere(REF Ref, REF Sphere, float radius, int priority);
void Zhm3Boid__Enablefollowwaypoints(REF Ref, REF rWpList, float swDist, int mode, int priority);
void Zhm3Boid__Enablewander2D(REF Ref, float dtheta, float radius, float OffsetX, float OffsetZ, int priority);
void Zhm3Boid__Enableseekref(REF Ref, REF rTarget, int priority);
void Zhm3Boid__Enableseekpos(REF Ref, v3 p, int priority);
void Zhm3Boid__Enablefallbehavior(REF Ref, float x, float y, float z, int priority);
void Zhm3Boid__Setdragtarget(REF Ref, REF rTarget, int boneNr, v3 pos);
void Zhm3Boid__Releasedragtarget(REF Ref, unsigned char bDisable);

#endif
