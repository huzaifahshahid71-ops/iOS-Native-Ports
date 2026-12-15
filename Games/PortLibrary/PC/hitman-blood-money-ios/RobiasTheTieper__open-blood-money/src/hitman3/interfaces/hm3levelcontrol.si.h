#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_HM3LEVELCONTROL_SI_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_HM3LEVELCONTROL_SI_H

#include "hitman3/levelcontrol/levelcontrolbase.h"

#include "engine/ScriptInterfaces/v3.h"

#include "hitman3/interfaces/eventcameraposition.h"

unsigned char Silevelcontrol__Isobjectivecompleted(int id);
void Silevelcontrol__Changeobjectivetext(int id, const char *pText);
void Silevelcontrol__Clearchangedobjectivetext(int id);
void Silevelcontrol__Changeobjectivepath(int id, const char *pText);
void Silevelcontrol__Clearchangedobjectivepath(int id);
void Silevelcontrol__Killhitman();
REF Silevelcontrol__Getcoverlist();
sDifficultySettings Silevelcontrol__Getdifficultysettings();
int Silevelcontrol__Getdifficulty();
unsigned char Silevelcontrol__Ishitmaninoutsidelocation();
unsigned char Silevelcontrol__Iscontainerallowedhere(REF rItem);
void Silevelcontrol__Subscribehitmanchangeclothes(REF rSubscriber);
REF Silevelcontrol__Getactorfriskinghm();
void Silevelcontrol__Setactorfriskinghm(REF rActor);
eFriskOp Silevelcontrol__Getfriskoperation();
void Silevelcontrol__Setfriskoperation(eFriskOp fOp);
REF Silevelcontrol__Getguardsfriskbox(REF rActor);
void Silevelcontrol__Incfriskfails();
void Silevelcontrol__Incheadshots();
void Silevelcontrol__Inctargetspoisoned();
void Silevelcontrol__Incsedates();
void Silevelcontrol__Incimpersonations();
void Silevelcontrol__Incpusheddeath();
void Silevelcontrol__Inctargetssniped();
void Silevelcontrol__Incsedatedbodiesfound();
void Silevelcontrol__Incbloodtrailsfound();
void Silevelcontrol__Incclosecombatkill();
void Silevelcontrol__Tapestolen();
void Silevelcontrol__Weaponused(REF rWeapon, REF rVictim);
void Silevelcontrol__Settargetnum(REF rTarget, int iTargetNum);
void Silevelcontrol__Audioaddpauseobject(REF rSource);
int Silevelcontrol__Starteventmusic(int SoundDefEntry);
REF Silevelcontrol__Createsecuritydevicefromtemplate();
void Silevelcontrol__Getclosestposter(REF rActor, REF &rPoster, v3 &pos);
int Silevelcontrol__Getnotoriety();
unsigned char Silevelcontrol__Ishitmanincloset(REF rCloset);
unsigned char Silevelcontrol__Ishitmanloookingthroughkeyhole();
void Silevelcontrol__Caughtontape();
unsigned char Silevelcontrol__Isdooropen(REF rDoor);
unsigned char Silevelcontrol__Isdoorlocked(REF rDoor);
unsigned char Silevelcontrol__Getclosestexitposforclimbinghitman(v3 checkPos, v3 &exitPos);
unsigned char Silevelcontrol__Ishitmaninsidepathfinder();
void Silevelcontrol__Showonmap(REF rObj, unsigned char bShow);
unsigned char Silevelcontrol__Isactorinwaterbox(REF rActor);

#endif
