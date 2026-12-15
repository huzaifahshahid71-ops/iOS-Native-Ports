#include "hitman3/background/zbloodtrail.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/background/trailcontrol.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/globals/globals.h"

// 0x004127fc: Bloodtrail__Isbloodtrail (88 bytes)
unsigned char Bloodtrail__Isbloodtrail(REF rObj) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rObj);
    bool bIsBloodTrail = false;
    if (pObject)
        bIsBloodTrail = IsGeomType<ZBloodTrail>(pObject);
    return bIsBloodTrail;
}

// 0x00412854: Bloodtrail__Getnexttrailpoint (68 bytes)
REF Bloodtrail__Getnexttrailpoint(REF rCurrentPoint) {
    ZTrailControl *pTrailControl = GetHM3GameData()->GetTrailControl();
    pTrailControl->GetElementByPointer(static_cast<ZBloodTrail *>(ZGEOM::RefToPtr(rCurrentPoint)));
    return pTrailControl->GetNextElementInTrail()->GetRef();
}

// 0x00412898: Bloodtrail__Gettrailnumber (52 bytes)
int Bloodtrail__Gettrailnumber(REF rCurrentPoint) {
    ZTrailControl *pTrailControl = GetHM3GameData()->GetTrailControl();
    return pTrailControl->GetTrailByPointer(static_cast<ZBloodTrail *>(ZGEOM::RefToPtr(rCurrentPoint)));
}

// 0x004128cc: Bloodtrail__Deactivatetrail (52 bytes)
void Bloodtrail__Deactivatetrail(REF rTrailPoint) {
    ZTrailControl *pTrailControl = GetHM3GameData()->GetTrailControl();
    pTrailControl->DeactivateTrail(static_cast<ZBloodTrail *>(ZGEOM::RefToPtr(rTrailPoint)));
}

