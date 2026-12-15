#include "hitman3/background/FriskBox.h"
#include "engine/geomsbase/zgeom.h"

// 0x00411908: Friskbox__Addguardtofriskbox (64 bytes)
void Friskbox__Addguardtofriskbox(REF Ref, REF rGuard) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    if (pFriskBox)
        pFriskBox->AddGuardToFriskBox(rGuard);
}

// 0x00411948: Friskbox__Removeguardfromfriskbox (64 bytes)
void Friskbox__Removeguardfromfriskbox(REF Ref, REF rGuard) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    if (pFriskBox)
        pFriskBox->RemoveGuardFromFriskBox(rGuard);
}

// 0x00411988: Friskbox__Setenabled (68 bytes)
void Friskbox__Setenabled(REF Ref, unsigned char bValue) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    if (pFriskBox)
        pFriskBox->SetEnabled(bValue);
}

// 0x004119cc: Friskbox__Isenabled (52 bytes)
unsigned char Friskbox__Isenabled(REF Ref) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    bool bResult = false;
    if (pFriskBox)
        bResult = pFriskBox->IsEnabled();
    return bResult;
}

// 0x00411a00: Friskbox__Playfriskokanimmirrored (68 bytes)
unsigned char Friskbox__Playfriskokanimmirrored(REF Ref, REF rFriskGuard) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    bool bPlayed = false;
    if (pFriskBox)
        bPlayed = pFriskBox->PlayFriskOKAnimMirrored(rFriskGuard);
    return bPlayed;
}

// 0x00411a44: Friskbox__Addsuitcase (64 bytes)
void Friskbox__Addsuitcase(REF Ref, REF rSuitcase) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    if (pFriskBox)
        pFriskBox->AddSuitcase(rSuitcase);
}

// 0x00411a84: Friskbox__Removesuitcase (64 bytes)
void Friskbox__Removesuitcase(REF Ref, REF rSuitcase) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    if (pFriskBox)
        pFriskBox->RemoveSuitcase(rSuitcase);
}

// 0x00411ac4: Friskbox__Ishitmancarryingconfsuitcase (56 bytes)
unsigned char Friskbox__Ishitmancarryingconfsuitcase(REF Ref) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    bool bCarrying = false;
    if (pFriskBox)
        bCarrying = pFriskBox->IsHitmanCarryingConfSuitcase();
    return bCarrying;
}

// 0x00411afc: Friskbox__Setsuitcaseplaced (64 bytes)
void Friskbox__Setsuitcaseplaced(REF Ref, REF rSuitcase) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    if (pFriskBox)
        pFriskBox->SetSuitcasePlaced(rSuitcase);
}

// 0x00411b3c: Friskbox__Issurrendweaponenabled (52 bytes)
unsigned char Friskbox__Issurrendweaponenabled(REF Ref) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    bool bResult = false;
    if (pFriskBox)
        bResult = pFriskBox->IsSurrendWeaponEnabled();
    return bResult;
}

// 0x00411b70: Friskbox__Canpickupweaponsitems (52 bytes)
unsigned char Friskbox__Canpickupweaponsitems(REF Ref) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    bool bResult = false;
    if (pFriskBox)
        bResult = pFriskBox->CanPickupWeaponsItems();
    return bResult;
}

// 0x00411ba4: Friskbox__Sethitmanssuitcasechecked (68 bytes)
void Friskbox__Sethitmanssuitcasechecked(REF Ref, unsigned char b) {
    ZFriskBox *pFriskBox = static_cast<ZFriskBox *>(ZGEOM::RefToPtr(Ref));
    if (pFriskBox)
        pFriskBox->SetSuitcaseChecked(b);
}

