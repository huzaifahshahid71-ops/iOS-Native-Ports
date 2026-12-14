#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CUIACTION_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CUIACTION_H

#include "openblood/engine_types.h"

class ZGEOM;

void RemoveCUIAction(ZGEOM *pGeom, REF rAction);
void RemoveCUIAction(ZGEOM *pGeom, const char *szActionName);
REF AddCUIAction(ZGEOM *pGeom, const char *szActionName, const char *szOptionName, int32 eActionType, ZMSG msgMessage, REF rReceiver, int32 lPriority, int32 lRange);

#endif
