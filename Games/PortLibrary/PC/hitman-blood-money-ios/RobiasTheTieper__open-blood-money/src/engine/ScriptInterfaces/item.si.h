#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ITEM_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ITEM_SI_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"

class ZItem;

ZItem *GetValidItem(REF rItem);
REF Item__Getparent(REF rItem);
void Item__Setscale(REF rItem, float fScale);
void Item__Setvisibletonpcs(REF rItem, unsigned char bValue);
unsigned char Item__Isitemlarge(REF rItem);
anim Item__Getanim(REF rItem, const char *animName);
int Item__Setownerparent(REF rOwner, REF rParent, REF rItem);
unsigned char Item__Isitemcigarette(REF rItem);
void Item__Setforceunpickablebyhm(REF rItem, unsigned char bValue);
unsigned char Item__Hastemplate(REF rTemplate, REF rItem);
int Item__Attachrhand(REF rActor, REF rItem);
int Item__Attachlhand(REF rActor, REF rItem);
int Item__Detachrhand(REF rActor, REF rItem);
int Item__Detachlhand(REF rActor, REF rItem);
void Item__Resetedibleitem(REF rItem, v3 rRebirthPosition);
int Item__Setowner(REF rActor, REF rItem);
REF Item__Getitemincontainer(REF rItemContainer, const char *pTemplateName);
REF Item__Putlhitemtopos(REF rActor, v3 pos);
REF Item__Putrhitemtopos(REF rActor, v3 pos);
unsigned char Item__Containweapons(REF rItemContainer);
unsigned char Item__Containmetallicweapons(REF rItemContainer);
unsigned char Item__Iscontainercontainsitem(REF rItemContainer, REF rItem);
unsigned char Item__Useitemactivateanimation(REF rWeapon);
unsigned char Item__Iscontainerisempty(REF rItemContainer);
unsigned char Item__Getforceunpickablebyhm(REF rItem);
int Item__Playanimsegment(REF rItem, anim avhIndex, int mode, float from, float to, float speed);
unsigned char Item__Isitemontopofelevator(REF rItem);

#endif
