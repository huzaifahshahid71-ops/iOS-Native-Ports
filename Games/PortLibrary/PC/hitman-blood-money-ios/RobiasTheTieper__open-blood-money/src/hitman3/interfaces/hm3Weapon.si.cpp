#include "hitman3/interfaces/hm3Weapon.si.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/characters/hm3items.h"

// 0x0040ef28: Hm3Weapon__Getweapontemplate (124 bytes)
REF Hm3Weapon__Getweapontemplate(REF rWeapon) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rWeapon);
    if (pObject && IsGeomType<ZItemWeapon>(pObject))
        return ZHM3ItemTool::GetHM3ItemTemplateWeapon(static_cast<ZItem *>(pObject))->GetRef();
    return 0;
}

// 0x0040efa4: Hm3Weapon__Getweapontype (124 bytes)
eWeaponType Hm3Weapon__Getweapontype(REF rWeaponTemplate) {
    ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(ZGEOM::RefToPtr(rWeaponTemplate));
    if (pTemplate) {
        switch (pTemplate->GetWeaponType()) {
        case WT_PISTOL:
        case WT_REVOLVER:
            return eWeaponType_Gun;
        case WT_SUBMACHINEGUN:
            return eWeaponType_Smg;
        case WT_MACHINEGUN:
        case WT_RIFLE:
        case WT_PUMPGUN:
        case WT_SHOTGUN:
            return eWeaponType_Rifle;
        default:
            return eWeaponType_CloseCombat;
        }
    }
    return eWeaponType_NoWeapon;
}

// 0x0040f020: Hm3Weapon__Gettimebetweenshots (68 bytes)
float Hm3Weapon__Gettimebetweenshots(REF rWeaponTemplate) {
    ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(ZGEOM::RefToPtr(rWeaponTemplate));
    if (pTemplate)
        return pTemplate->GetTimeBetweenShots();
    return 1.0f;
}

// 0x0040f064: Hm3Weapon__Getweaponoperations (60 bytes)
int Hm3Weapon__Getweaponoperations(REF rWeaponTemplate) {
    ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(ZGEOM::RefToPtr(rWeaponTemplate));
    if (pTemplate)
        return pTemplate->GetWeaponOperations();
    return 0;
}

// 0x0040f0a0: Hm3Weapon__Weaponfiresprojectiles (132 bytes)
unsigned char Hm3Weapon__Weaponfiresprojectiles(REF rWeapon) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rWeapon);
    if (!pObject || !IsGeomType<ZItemWeapon>(pObject))
        return 0;
    return ZHM3ItemTool::GetHM3ItemTemplateWeapon(static_cast<ZItem *>(pObject))->CanFireProjectiles();
}

// 0x0040f124: Hm3Weapon__Getprojectilesinmagazine (120 bytes)
int Hm3Weapon__Getprojectilesinmagazine(REF rWeapon) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rWeapon);
    if (!pObject || !IsGeomType<ZItemWeapon>(pObject))
        return 0;
    return static_cast<ZItemWeapon *>(pObject)->GetProjectilesInMagazine();
}

// 0x0040f19c: Hm3Weapon__Emptyweapon (120 bytes)
unsigned char Hm3Weapon__Emptyweapon(REF rWeapon) {
    if (!Hm3Weapon__Weaponfiresprojectiles(rWeapon))
        return 0;
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(rWeapon));
    if (!pWeapon)
        return 0;
    pWeapon->SetProjectilesInMagazine(0);
    pWeapon->SetBulletInChamber(false);
    return 1;
}

// 0x0040f214: Hm3Weapon__Setprojectilesinmagazine (148 bytes)
unsigned char Hm3Weapon__Setprojectilesinmagazine(REF rWeapon, char iNumBullets, unsigned char bBulletInChamber) {
    if (!Hm3Weapon__Weaponfiresprojectiles(rWeapon))
        return 0;
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(rWeapon));
    if (!pWeapon)
        return 0;
    pWeapon->SetProjectilesInMagazine(iNumBullets);
    pWeapon->SetBulletInChamber(bBulletInChamber);
    return 1;
}

// 0x0040f2a8: Hm3Weapon__Weaponissmall (92 bytes)
unsigned char Hm3Weapon__Weaponissmall(REF rWeapon) {
    ZItemWeapon *pWeapon = static_cast<ZItemWeapon *>(ZGEOM::RefToPtr(rWeapon));
    if (pWeapon && static_cast<uint32>(pWeapon->GetWeaponTemplate()->GetWeaponType()) <= WT_SUBMACHINEGUN)
        return 1;
    return 0;
}

// 0x0040f304: Hm3Weapon__Issniper (132 bytes)
unsigned char Hm3Weapon__Issniper(REF rWeapon) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rWeapon);
    if (!pObject || !IsGeomType<ZItemWeapon>(pObject))
        return 0;
    return static_cast<ZHM3ItemTemplateWeapon *>(ZHM3ItemTool::GetHM3ItemTemplateWeapon(static_cast<ZItem *>(pObject)))->HasSniperMode();
}

// 0x0040f388: Hm3Weapon__Isdetectable (120 bytes)
unsigned char Hm3Weapon__Isdetectable(REF rItemContainer) {
    ZGEOM *pObject = ZGEOM::RefToPtr(rItemContainer);
    if (!pObject || !IsGeomType<ZHM3ItemContainer>(pObject))
        return 0;
    return static_cast<ZHM3ItemContainer *>(pObject)->IsDetectable();
}

