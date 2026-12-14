#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_HM3WEAPON_SI_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_HM3WEAPON_SI_H

#include "openblood/engine_types.h"

enum _eWeaponType {
    eWeaponType_NoWeapon = 0,
    eWeaponType_CloseCombat = 1,
    eWeaponType_Gun = 2,
    eWeaponType_Smg = 3,
    eWeaponType_Rifle = 4,
    eWeaponType_OtherWeapon = 5
};

typedef _eWeaponType eWeaponType;

#endif
