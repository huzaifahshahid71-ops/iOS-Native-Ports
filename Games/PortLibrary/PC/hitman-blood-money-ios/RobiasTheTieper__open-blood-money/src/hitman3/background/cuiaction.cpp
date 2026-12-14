#include "hitman3/background/cuiaction.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/eventsbase/action.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/enginedata/enginedatabase.h"

// 0x002f4300: RemoveCUIAction (56 bytes)
void RemoveCUIAction(ZGEOM *pGeom, REF rAction) {
    ZAction *pAction = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(rAction));
    if (pAction) {
        pAction->SafeDelete();
    }
}

// 0x002f4338: RemoveCUIAction (116 bytes)
void RemoveCUIAction(ZGEOM *pGeom, const char *szActionName) {
    ZMSG msgRemoveNamedAction = g_pEngineData->RegisterZMsg("RemoveNamedAction", 0, 0, 0);
    pGeom->SendCommand(msgRemoveNamedAction, const_cast<char *>(szActionName), 0);
}

// 0x002f43ac: AddCUIAction (200 bytes)
REF AddCUIAction(ZGEOM *pGeom, const char *szActionName, const char *szOptionName, int32 eActionType, ZMSG msgMessage, REF rReceiver, int32 lPriority, int32 lRange) {
    REF rAction = 0;
    ZAction *pAction = static_cast<ZAction *>(pGeom->AddEvent("ZGEOM_Action"));
    if (pAction) {
        pAction->Initialize(szActionName, szOptionName, static_cast<EActionType>(eActionType), msgMessage, rReceiver, lPriority, lRange, 0);
        rAction = pAction->m_Ref;
    }
    return rAction;
}

