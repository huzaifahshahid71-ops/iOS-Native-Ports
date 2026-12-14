#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_HM3ACTOR_SI_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_HM3ACTOR_SI_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/ScriptInterfaces/audioevent.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/damage.h"
#include "hitman3/interfaces/mood.h"
#include "hitman3/interfaces/audiotype.h"

ZHM3Actor *GetZHM3Actor(REF Ref);
void Zhm3Actor__Dummy(REF Ref);
void Zhm3Actor__Setblinking(REF Ref, unsigned char enable);
void Zhm3Actor__Initmapicon(REF Ref);
void Zhm3Actor__Forceshowmapicon(REF Ref);
void Zhm3Actor__Die(REF Ref);
void Zhm3Actor__Setcharactertype(REF Ref, eCharacterType eType);
eCharacterType Zhm3Actor__Getcharactertype(REF Ref, REF rActor);
void Zhm3Actor__Setleavebloodtrail(REF Ref, unsigned char b);
void Zhm3Actor__Setvisionrangesandfovs(REF Ref, float relaxedrange, float relaxedfov, float alertrange, float alertfov);
void Zhm3Actor__Setvisionrangeandfov(REF Ref, float range, float fov);
void Zhm3Actor__Setmood(REF Ref, eMood mood, float weight);
float Zhm3Actor__Gettension(REF Ref);
eNeed Zhm3Actor__Getmaxneed(REF Ref, float min);
void Zhm3Actor__Setneed(REF Ref, eNeed need, float t);
void Zhm3Actor__Setneedtime(REF Ref, eNeed need, float t);
float Zhm3Actor__Getneed(REF Ref, eNeed need);
void Zhm3Actor__Lockubanim(REF Ref, unsigned char bLock);
void Zhm3Actor__Enableubholdanims(REF Ref);
void Zhm3Actor__Disableubholdanims(REF Ref);
unsigned char Zhm3Actor__Enableubholdanim(REF Ref);
unsigned char Zhm3Actor__Isubanimlocked(REF Ref);
void Zhm3Actor__Resetweapon(REF Ref);
unsigned char Zhm3Actor__Isweapondrawn(REF Ref);
unsigned char Zhm3Actor__Currentweaponcanbeholstered(REF Ref);
void Zhm3Actor__Setisholdingshootableiteml(REF Ref, unsigned char b);
void Zhm3Actor__Setisholdingshootableitemr(REF Ref, unsigned char b);
unsigned char Zhm3Actor__Isaimingattarget(REF Ref, REF rTarget, float precision, REF &rColiRef, v3 &vColiPos);
unsigned char Zhm3Actor__Reloadweapon(REF Ref, unsigned char forceReload);
unsigned char Zhm3Actor__Isbodyknownandunchanged(REF Ref, REF rBody);
void Zhm3Actor__Registerdeadbody(REF Ref, REF rBody);
void Zhm3Actor__Situp(REF Ref);
unsigned char Zhm3Actor__Findliedowngeom(REF Ref, v3 &vPos, v3 &vDir, unsigned char bFromLeft);
int Zhm3Actor__Liedown(REF Ref, unsigned char bFromLeft);
REF Zhm3Actor__Findlightswitch(REF Ref);
int Zhm3Actor__Getbodyposition(REF Ref);
void Zhm3Actor__Setbodyposition(REF Ref, int iBodyPosition);
void Zhm3Actor__Setbodypositionunknown(REF Ref);
void Zhm3Actor__Setbodypositionnormal(REF Ref);
void Zhm3Actor__Setneardeath(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Dropbloodstain(REF Ref);
void Zhm3Actor__Activatebloodspurt(REF Ref, int iBoneId, v3 &vSpurtDir);
void Zhm3Actor__Wantbloodstain(REF Ref, unsigned char bWantIt);
void Zhm3Actor__Setwantbloodonhit(REF Ref, unsigned char bWantIt);
unsigned char Zhm3Actor__Getflankingpos(REF Ref, REF rTarget, eDirection dir, v3 &pos);
unsigned char Zhm3Actor__Getbodycheckposdir(REF Ref, REF rActor, v3 &pos, v3 &dir);
void Zhm3Actor__Getposonpath(REF Ref, REF rActor, float fDist, v3 &pos);
void Zhm3Actor__Userigidbodyonpush(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Useubragdoll(REF Ref, unsigned char bOnOff);
unsigned char Zhm3Actor__Actorbeingpushed(REF Ref);
unsigned char Zhm3Actor__Isactorbeingkilled(REF Ref, REF rActor);
unsigned char Zhm3Actor__Isbodybag(REF Ref, REF rBody);
unsigned char Zhm3Actor__Maybebodybagged(REF Ref, REF rBody);
void Zhm3Actor__Setmaybebodybagged(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Setignorehelprequests(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Setissearching(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Setactorspecies(REF Ref, int i);
void Zhm3Actor__Disableragdollanddieanim(REF Ref);
unsigned char Zhm3Actor__Ishitmanvisible(REF Ref);
void Zhm3Actor__Setignoredisguise(REF Ref, unsigned char bValue);
unsigned char Zhm3Actor__Isignoredisguise(REF Ref);
float Zhm3Actor__Calculatestopdistancetoavoidobstacle(REF Ref);
void Zhm3Actor__Setinterruptable(REF Ref, unsigned char v);
void Zhm3Actor__Positionlock(REF Ref);
void Zhm3Actor__Positionunlock(REF Ref);
void Zhm3Actor__Addmouthemitter(REF Ref, REF rEmitter);
void Zhm3Actor__Removemouthemitter(REF Ref, REF rEmitter);
unsigned char Zhm3Actor__Isinoutsidelocation(REF Ref);
unsigned char Zhm3Actor__Ishitmanhidingbehindnextdoor(REF Ref, REF &rDoor, v3 &vDoorCorner);
void Zhm3Actor__Idlelookat(REF Ref, REF rLookAt);
void Zhm3Actor__Setdisableragdollforshots(REF Ref, unsigned char bDisable);

#endif
