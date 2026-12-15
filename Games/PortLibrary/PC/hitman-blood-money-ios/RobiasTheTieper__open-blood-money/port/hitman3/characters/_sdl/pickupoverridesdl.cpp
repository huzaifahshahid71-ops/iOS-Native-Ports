// 47's pickups and changes of clothes, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): the Lua mods can veto
// them (obm.intercept "pickup" and "disguise").
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/background/clothbundle.h"
#include "hitman3/background/hm3hmas.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/mods/_sdl/modhooks.h"

// Port copy of 0x0036f69c: ZHM3Actor::PickupItem (56 bytes) (src/hitman3/characters/hm3actor.cpp)
void ZHM3Actor::PickupItem(ZItem *pItem)
{
    // Port: a mod can keep 47 from picking the item up.
    if (pItem && IsGeomType<ZHitman3>(this) && !PortModInterceptPickup(pItem->GetRef()))
        return;
    ZLNKWHANDS::PickupItem(pItem);
    OnPickupItem(pItem);
}

// Port copy of 0x00320d9c: ZHitman3::ActionChangeUsingClothbundle (224 bytes) (src/hitman3/characters/zhitman3.cpp)
void ZHitman3::ActionChangeUsingClothbundle(ZHM3ClothBundle *pClothbundle)
{
    if (CurrentLnkActionId()) {
        return;
    }
    // Port: a mod can keep 47 from putting the outfit on.
    if (!PortModInterceptDisguise(pClothbundle->m_rHitmanAs, pClothbundle->GetRef())) {
        return;
    }
    if (!EmptyRHand(false)) {
        return;
    }
    if (!EmptyLHand(false, false)) {
        return;
    }
    ZHitmanActionChangeClothesFromBundle *pAction = static_cast<ZHitmanActionChangeClothesFromBundle *>(CreateLnkAction(HITMANACTION_ChangeClothesFromBundle));
    pAction->m_pAnimChangeClothes = m_pAnimChangeClothes;
    pAction->m_pClothBundle = pClothbundle;
    pAction->m_pSuitGeom = static_cast<ZHM3HmAs *>(ZGEOM::RefToPtr(pClothbundle->m_rHitmanAs));
    RunLnkAction(pAction);
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->DisguiseUsed(pClothbundle->m_rHitmanAs);
    }
}

// Port copy of 0x00320e7c: ZHitman3::ActionChangeUsingBody (228 bytes) (src/hitman3/characters/zhitman3.cpp)
void ZHitman3::ActionChangeUsingBody(ZHM3HmAs *pHitmanAs, ZHM3Actor *pActor)
{
    if (CurrentLnkActionId()) {
        return;
    }
    // Port: a mod can keep 47 from putting the outfit on.
    if (!PortModInterceptDisguise(pHitmanAs ? pHitmanAs->GetRef() : 0, pActor ? pActor->GetRef() : 0)) {
        return;
    }
    if (!EmptyRHand(false)) {
        return;
    }
    if (!EmptyLHand(false, false)) {
        return;
    }
    ZHitmanActionChangeClothesFromBody *pAction = static_cast<ZHitmanActionChangeClothesFromBody *>(CreateLnkAction(HITMANACTION_ChangeClothesFromBody));
    pAction->m_pAnimTakeSuit = m_pAnimChangeClothes;
    pAction->m_pActor = pActor;
    pAction->m_pSuitGeom = pHitmanAs;
    RunLnkAction(pAction);
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (pLevelControl) {
        pLevelControl->DisguiseUsed(pHitmanAs->GetRef());
    }
}
