#include "hitman3/interfaces/guardquartercontroller.si.h"
#include "engine/geomsbase/zgeom.h"

// 0x00410318: GetGQC (36 bytes)
// The event reference names a guard quarter controller; its ZEventBase
// subobject is at offset 0, so the event pointer is also the controller
// pointer. The null test keeps the call a normal jal, because returning the
// conversion directly makes the pinned compiler emit a sibling jump.
ZGuardQuarterController *GetGQC(REF Ref) {
    if (ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref))
        return static_cast<ZGuardQuarterController *>(pEvent);
    return 0;
}

// 0x0041033c: Guardquartercontroller__Initializeweaponstorage (64 bytes)
void Guardquartercontroller__Initializeweaponstorage(REF Ref, REF rWeaponTemplate) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->InitializeWeaponStorage(rWeaponTemplate);
}

// 0x0041037c: Guardquartercontroller__Registeractor (64 bytes)
void Guardquartercontroller__Registeractor(REF Ref, REF rActor) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->RegisterActor(rActor);
}

// 0x004103bc: Guardquartercontroller__Delegatetask (60 bytes)
void Guardquartercontroller__Delegatetask(REF Ref, sGQCTask task) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->DelegateTask(task);
}

// 0x004103f8: Guardquartercontroller__Taskdone (64 bytes)
void Guardquartercontroller__Taskdone(REF Ref, REF rGuard) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->TaskDone(rGuard);
}

// 0x00410438: Guardquartercontroller__Accepttask (60 bytes)
void Guardquartercontroller__Accepttask(REF Ref, sGQCTask task) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->AcceptTask(task);
}

// 0x00410474: Guardquartercontroller__Actornotavailable (64 bytes)
void Guardquartercontroller__Actornotavailable(REF Ref, REF rGuard) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->ActorNotAvailable(rGuard);
}

// 0x004104b4: Guardquartercontroller__Getclosestbodybagbox (100 bytes)
REF Guardquartercontroller__Getclosestbodybagbox(REF Ref, REF rActor) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController) {
        ZGEOM *pActor = ZGEOM::RefToPtr(rActor);
        if (pActor)
            return pController->GetClosestBodyBagBox(pActor);
    }
    return 0;
}

// 0x00410518: Guardquartercontroller__Decreasebodybagboxcapacity (64 bytes)
void Guardquartercontroller__Decreasebodybagboxcapacity(REF Ref, REF rBox) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->DecreaseBodyBagBoxCapacity(rBox);
}

// 0x00410558: Guardquartercontroller__Canaddweapontostorage (64 bytes)
unsigned char Guardquartercontroller__Canaddweapontostorage(REF Ref, REF rWeapon) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        return pController->CanAddWeaponToStorage(rWeapon);
    return false;
}

// 0x00410598: Guardquartercontroller__Placeweaponinstorage (64 bytes)
void Guardquartercontroller__Placeweaponinstorage(REF Ref, REF rWeapon) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->PlaceWeaponInStorage(rWeapon);
}

// 0x004105d8: Guardquartercontroller__Removeweaponfromstorage (64 bytes)
void Guardquartercontroller__Removeweaponfromstorage(REF Ref, REF rWeapon) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->RemoveWeaponFromStorage(rWeapon);
}

// 0x00410618: Guardquartercontroller__Getstorageposdirref (104 bytes)
void Guardquartercontroller__Getstorageposdirref(REF Ref, v3 &pos, v3 &dir, REF &rBox) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        pController->GetStoragePosDirRef(&pos.x, &dir.x, rBox);
}

// 0x00410680: Guardquartercontroller__Isweaponinstorage (64 bytes)
unsigned char Guardquartercontroller__Isweaponinstorage(REF Ref, REF rWeaponTemplate) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        return pController->IsWeaponInStorage(rWeaponTemplate);
    return false;
}

// 0x004106c0: Guardquartercontroller__Getweaponreffromstorage (64 bytes)
REF Guardquartercontroller__Getweaponreffromstorage(REF Ref, REF rWeaponTemplate) {
    ZGuardQuarterController *pController = GetGQC(Ref);
    if (pController)
        return pController->GetWeaponRefFromStorage(rWeaponTemplate);
    return 0;
}

