#include "hitman3/background/m13poscontroller.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/ScriptInterfaces/v3.h"

// 0x00411db0: Poscontroller__Addactor (112 bytes)
void Poscontroller__Addactor(REF Ref, REF rActor) {
    ZM13PosController *pController = static_cast<ZM13PosController *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pController) {
        ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
        if (pActor)
            pController->AddActor(pActor);
    }
}

// 0x00411e20: Poscontroller__Removeactor (112 bytes)
void Poscontroller__Removeactor(REF Ref, REF rActor) {
    ZM13PosController *pController = static_cast<ZM13PosController *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pController) {
        ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
        if (pActor)
            pController->RemoveActor(pActor);
    }
}

// 0x00411e90: Poscontroller__Getposition (136 bytes)
v3 Poscontroller__Getposition(REF Ref, REF rActor) {
    v3 vPosition;
    ZM13PosController *pController = static_cast<ZM13PosController *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pController) {
        ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
        if (pActor)
            pController->GetPosition(pActor, &vPosition.x);
    }
    return vPosition;
}

