// The PC version's weapon quick keys, 1 to 7 (Settings().bWeaponHotkeys).
// ZGui reads the CycleCCs..CycleCoins actions where the PC version does, in
// its menus-closed branch; this is the PC's ZHM3InventoryMenu::QuickSelect:
// melee, pistols, SMGs, assault rifles and sniper rifles cycle through the
// item types of that class in the inventory, the binocular key takes the
// binoculars, and the coin key takes a coin.

#include "hitman3/characters/zhitman3.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/menu/elements/inventorymenu.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/geomsextend/zitem.h"
#include "engine/system/_sdl/settingssdl.h"
#include "openblood/crt.h"

enum EQuickKeyCategorySDL {
    QUICK_MELEE = 0,
    QUICK_PISTOLS = 1,
    QUICK_SMGS = 2,
    QUICK_ASSAULT_RIFLES = 3,
    QUICK_SNIPERS = 4,
    QUICK_BINOCULARS = 5,
    QUICK_COINS = 6,
    QUICK_NONE = 7,
    QUICK_CATEGORIES = 7,
    QUICK_MAX_TYPES = 32
};

struct SItemTypeRangeSDL {
    int32 lFirst;
    int32 lLast;
    int32 lCategory;
};

// The PC executable's item classifier, over EHM3ItemType.
static const SItemTypeRangeSDL s_aCategories[] = {
    { 37, 60, QUICK_MELEE },
    { 187, 188, QUICK_MELEE },
    { 199, 202, QUICK_MELEE },
    { 235, 235, QUICK_MELEE },
    { 285, 285, QUICK_MELEE },
    { 312, 319, QUICK_MELEE },
    { 2, 3, QUICK_PISTOLS },
    { 10, 20, QUICK_PISTOLS },
    { 186, 186, QUICK_PISTOLS },
    { 5, 5, QUICK_SMGS },
    { 32, 36, QUICK_SMGS },
    { 6, 7, QUICK_ASSAULT_RIFLES },
    { 21, 27, QUICK_ASSAULT_RIFLES },
    { 4, 4, QUICK_SNIPERS },
    { 28, 31, QUICK_SNIPERS },
    { 266, 266, QUICK_BINOCULARS },
    { 281, 282, QUICK_BINOCULARS },
    { 300, 300, QUICK_COINS },
};

// The type each class last took, so the next tap moves on.
static int32 s_alLastType[QUICK_CATEGORIES];

static int32 Category(int32 lType)
{
    for (uint32 i = 0; i != sizeof(s_aCategories) / sizeof(s_aCategories[0]); i++) {
        if (lType >= s_aCategories[i].lFirst && lType <= s_aCategories[i].lLast)
            return s_aCategories[i].lCategory;
    }
    return QUICK_NONE;
}

static bool HasType(const int32 *plTypes, uint32 lCount, int32 lType)
{
    for (uint32 i = 0; i != lCount; i++) {
        if (plTypes[i] == lType)
            return true;
    }
    return false;
}

// The item types of a class in the inventory, in inventory order, each once:
// UseType takes the first item of a type, and a repeated type would hold the
// cycle on it.
static uint32 TypesOfCategory(ZHitman3 *pHitman, int32 lCategory, int32 *plTypes)
{
    const REFTAB *pInventory = pHitman->GetInventory();
    if (!pInventory)
        return 0;
    uint32 lCount = 0;
    RefRun Run;
    pInventory->RunInitNxtRef(&Run);
    for (REF rItem = pInventory->RunNxtRef(&Run); Run._RunPtr && lCount != QUICK_MAX_TYPES; rItem = pInventory->RunNxtRef(&Run)) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rItem);
        if (!pGeom || !IsGeomType<ZItem>(pGeom))
            continue;
        const int32 lType = ZHM3ItemTool::GetHM3Type(static_cast<ZItem *>(pGeom));
        if (Category(lType) == lCategory && !HasType(plTypes, lCount, lType))
            plTypes[lCount++] = lType;
    }
    return lCount;
}

static void UseType(ZHitman3 *pHitman, int32 lType)
{
    ZItem *pItem = pHitman->GetItemInInventory(static_cast<EHM3ItemType>(lType));
    if (pItem)
        pHitman->UseItem(pItem);
}

void PortWeaponQuickKey(int32 lCategory)
{
    if (lCategory < 0 || lCategory >= QUICK_CATEGORIES || !Settings().bWeaponHotkeys)
        return;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    ZGui *pGui = GetHM3GameData()->GetGUI();
    ZHM3InventoryMenu *pMenu = pGui ? pGui->GetInventoryMenu() : 0;
    if (!pHitman || !pMenu || pHitman->IsDoingLinkActions() || pHitman->IsInBinocularMode() || pHitman->IsInScopeMode() ||
        pHitman->IsOnMovementGuide())
        return;
    if (lCategory == QUICK_COINS) {
        pMenu->SetLastItemType(eHM3ItemCoin);
        char *pszCoin = const_cast<char *>(ZHM3ItemTool::GetHM3ItemName(eHM3ItemCoin));
        if (!pHitman->IsItemInInventory(pszCoin, true))
            PortAddCoin(pMenu);
        UseType(pHitman, eHM3ItemCoin);
        return;
    }
    if (lCategory == QUICK_BINOCULARS) {
        UseType(pHitman, eHM3Binoculars);
        return;
    }
    int32 alTypes[QUICK_MAX_TYPES];
    const uint32 lCount = TypesOfCategory(pHitman, lCategory, alTypes);
    if (!lCount)
        return;
    uint32 lNext = 0;
    for (uint32 i = 0; i != lCount; i++) {
        if (alTypes[i] == s_alLastType[lCategory]) {
            lNext = (i + 1) % lCount;
            break;
        }
    }
    const int32 lType = alTypes[lNext];
    s_alLastType[lCategory] = lType;
    pMenu->SetLastItemType(static_cast<EHM3ItemType>(lType));
    UseType(pHitman, lType);
}
