#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ITEM_SI_HELPER_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ITEM_SI_HELPER_H

#include "openblood/engine_types.h"

class ZItem;
class ZLNKWHANDS;

ZItem *GetValidItem(REF rItem);
ZLNKWHANDS *GetValidIKLnkObj(REF rActor);
bool SlipItemFromHand(ZLNKWHANDS *pActor, ZItem *pItem, bool bNoImpactEvent);

#endif
