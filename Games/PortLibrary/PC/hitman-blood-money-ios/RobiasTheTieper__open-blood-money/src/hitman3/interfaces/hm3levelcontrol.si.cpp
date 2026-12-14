#include "hitman3/interfaces/hm3levelcontrol.si.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "hitman3/background/inventory.h"
#include "engine/globals/globals.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/waterbox.h"
#include "hitman3/gui/ingamemap.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/zhitman3movement.h"
#include "engine/geomsextend/zitem.h"

// 0x0040d7c0: Silevelcontrol__Missioncompleted (56 bytes)
void Silevelcontrol__Missioncompleted() {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->MissionCompleted();
    }
}

// 0x0040d7f8: Silevelcontrol__Missionfailed (60 bytes)
void Silevelcontrol__Missionfailed(const char *pText) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->MissionFailed(pText);
    }
}

// 0x0040d834: Silevelcontrol__Characterkilled (60 bytes)
void Silevelcontrol__Characterkilled(REF rActor) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->CharacterKilled(rActor);
    }
}

// 0x0040d870: Silevelcontrol__Characterharmed (60 bytes)
void Silevelcontrol__Characterharmed(REF rActor) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->CharacterHarmed(rActor);
    }
}

// 0x0040d8ac: Silevelcontrol__Completeobjective (60 bytes)
void Silevelcontrol__Completeobjective(int id) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->CompleteObjective(id, true);
    }
}

// 0x0040d8e8: Silevelcontrol__Completeobjectivenotickoffmark (60 bytes)
void Silevelcontrol__Completeobjectivenotickoffmark(int id) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->CompleteObjective(id, false);
    }
}

// 0x0040d924: Silevelcontrol__Uncompleteobjective (60 bytes)
void Silevelcontrol__Uncompleteobjective(int id) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->UnCompleteObjective(id);
    }
}

// 0x0040d960: Silevelcontrol__Hideobjective (60 bytes)
void Silevelcontrol__Hideobjective(int id) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->HideObjective(id);
    }
}

// 0x0040d99c: Silevelcontrol__Unhideobjective (60 bytes)
void Silevelcontrol__Unhideobjective(int id) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->UnHideObjective(id);
    }
}

// 0x0040d9d8: Silevelcontrol__Isobjectivecompleted (56 bytes)
unsigned char Silevelcontrol__Isobjectivecompleted(int id) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    unsigned char result = 0;
    if (levelControl) {
        result = levelControl->IsObjectiveCompleted(id);
    }
    return result;
}

// 0x0040da10: Silevelcontrol__Changeobjectivetext (60 bytes)
void Silevelcontrol__Changeobjectivetext(int id, const char *pText) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->ChangeObjectiveText(id, pText);
    }
}

// 0x0040da4c: Silevelcontrol__Clearchangedobjectivetext (56 bytes)
void Silevelcontrol__Clearchangedobjectivetext(int id) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->ClearChangedObjectiveText(id);
    }
}

// 0x0040da84: Silevelcontrol__Changeobjectivepath (60 bytes)
void Silevelcontrol__Changeobjectivepath(int id, const char *pText) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->ChangeObjectivePath(id, pText);
    }
}

// 0x0040dac0: Silevelcontrol__Clearchangedobjectivepath (56 bytes)
void Silevelcontrol__Clearchangedobjectivepath(int id) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->ClearChangedObjectivePath(id);
    }
}

// 0x0040daf8: Silevelcontrol__Getlevelcontrol (52 bytes)
REF Silevelcontrol__Getlevelcontrol() {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        return levelControl->m_pBaseGeom->GetRef();
    }
    return 0;
}

// 0x0040db2c: Silevelcontrol__Gethitman (32 bytes)
REF Silevelcontrol__Gethitman() {
    return GetHM3GameData()->GetHitman()->GetRef();
}

// 0x0040db4c: Silevelcontrol__Ishitmanrecognizable (36 bytes)
unsigned char Silevelcontrol__Ishitmanrecognizable() {
    return GetHM3GameData()->GetHitman()->IsHitmanRecognizable();
}

// 0x0040db70: Silevelcontrol__Killhitman (8 bytes)
void Silevelcontrol__Killhitman() {}

// 0x0040db78: Silevelcontrol__Getnotoriety (36 bytes)
int Silevelcontrol__Getnotoriety() {
    return GetHM3GameData()->GetLevelLinking()->GetNotoriety();
}

// 0x0040db9c: Silevelcontrol__Getcoverlist (16 bytes)
REF Silevelcontrol__Getcoverlist() {
    return GetHM3GameData()->m_rCoverList;
}

// 0x0040dbac: Silevelcontrol__Start_Actorinvestigatehitman (36 bytes)
void Silevelcontrol__Start_Actorinvestigatehitman(REF rActor) {
    GetHM3GameData()->GetHitman()->OnStartInspection(rActor);
}

// 0x0040dbd0: Silevelcontrol__End_Actorinvestigatehitman (36 bytes)
void Silevelcontrol__End_Actorinvestigatehitman(REF rActor) {
    GetHM3GameData()->GetHitman()->OnEndInspection(rActor);
}

// 0x0040dbf4: Silevelcontrol__Getdifficultysettings (116 bytes)
sDifficultySettings Silevelcontrol__Getdifficultysettings() {
    return GetHM3GameData()->GetDifficultySettings();
}

// 0x0040dc68: Silevelcontrol__Getdifficulty (28 bytes)
int Silevelcontrol__Getdifficulty() {
    return GetHM3GameData()->GetDifficulty();
}

// 0x0040dc84: Silevelcontrol__Ishitmantrespassing (36 bytes)
unsigned char Silevelcontrol__Ishitmantrespassing() {
    return GetHM3GameData()->GetHitman()->IsInUnallowedZone();
}

// 0x0040dca8: Silevelcontrol__Ishitmaninoutsidelocation (36 bytes)
unsigned char Silevelcontrol__Ishitmaninoutsidelocation() {
    return GetHM3GameData()->GetHitman()->IsInOutsideLocation();
}

// 0x0040dccc: Silevelcontrol__Iscontainerallowedhere (56 bytes)
unsigned char Silevelcontrol__Iscontainerallowedhere(REF rItem) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    unsigned char result = 1;
    if (levelControl) {
        result = levelControl->IsContainerAllowedHere(rItem);
    }
    return result;
}

// 0x0040dd04: Silevelcontrol__Gethumanshieldtarget (36 bytes)
REF Silevelcontrol__Gethumanshieldtarget() {
    return GetHM3GameData()->GetHitman()->m_pHumanShieldTarget->GetRef();
}

// 0x0040dd28: Silevelcontrol__Gethitmanhidecloset (36 bytes)
REF Silevelcontrol__Gethitmanhidecloset() {
    return GetHM3GameData()->GetHitman()->m_pCloset->GetRef();
}

// 0x0040dd4c: Silevelcontrol__Getcurrentvictim (36 bytes)
REF Silevelcontrol__Getcurrentvictim() {
    return GetHM3GameData()->GetHitman()->m_pCurrentVictim->GetRef();
}

// 0x0040dd70: Silevelcontrol__Ishitmanincloset (112 bytes)
unsigned char Silevelcontrol__Ishitmanincloset(REF rCloset) {
    if (GetHM3GameData()->GetHitman()->IsInCloset()) {
        if (rCloset == GetHM3GameData()->GetHitman()->m_pCloset->GetRef()) {
            return 1;
        }
    }
    return GetHM3GameData()->GetHitman()->IsInCloset();
}

// 0x0040dde0: Silevelcontrol__Killhitmanincloset (32 bytes)
void Silevelcontrol__Killhitmanincloset() {
    GetHM3GameData()->GetHitman()->KillHitmanInCloset();
}

// 0x0040de00: Silevelcontrol__Getdoorpickedbyhm (36 bytes)
REF Silevelcontrol__Getdoorpickedbyhm() {
    return GetHM3GameData()->GetHitman()->m_pPickLockDoor->GetRef();
}

// 0x0040de24: Silevelcontrol__Ishitmanlockpicking (36 bytes)
unsigned char Silevelcontrol__Ishitmanlockpicking() {
    return GetHM3GameData()->GetHitman()->IsLockpicking();
}

// 0x0040de48: Silevelcontrol__Ishitmanloookingthroughkeyhole (36 bytes)
unsigned char Silevelcontrol__Ishitmanloookingthroughkeyhole() {
    return GetHM3GameData()->GetHitman()->IsKeyholeCamera();
}

// 0x0040de6c: Silevelcontrol__Ishitmanthrowingstuff (36 bytes)
unsigned char Silevelcontrol__Ishitmanthrowingstuff() {
    return GetHM3GameData()->GetHitman()->IsThrowingStuff();
}

// 0x0040de90: Silevelcontrol__Subscribehitmanchangeclothes (36 bytes)
void Silevelcontrol__Subscribehitmanchangeclothes(REF rSubscriber) {
    GetHM3GameData()->GetLevelControl()->SubscribeHitmanChangeClothes(rSubscriber);
}

// 0x0040deb4: Silevelcontrol__Getcurrenthitmansuit (36 bytes)
REF Silevelcontrol__Getcurrenthitmansuit() {
    return GetHM3GameData()->GetHitman()->m_pCurrentSuit->GetRef();
}

// 0x0040ded8: Silevelcontrol__Ishitmanwearinghitmansuit (32 bytes)
unsigned char Silevelcontrol__Ishitmanwearinghitmansuit() {
    ZHitman3 *hitman = GetHM3GameData()->GetHitman();
    return hitman->m_pCurrentSuit == hitman->m_pHMAsHM;
}

// 0x0040def8: Silevelcontrol__Getcurrenthitmanlefthanditem (68 bytes)
REF Silevelcontrol__Getcurrenthitmanlefthanditem() {
    ZItem *pItem = GetHM3GameData()->GetHitman()->GetLHandItem();
    if (pItem)
        return pItem->GetRef();
    return 0;
}

// 0x0040df3c: Silevelcontrol__Getcurrenthitmanweapontemplate (140 bytes)
REF Silevelcontrol__Getcurrenthitmanweapontemplate() {
    ZItemWeapon *pWeapon = GetHM3GameData()->GetHitman()->GetRHandWeapon();
    if (pWeapon)
        return pWeapon->GetWeaponTemplate()->GetRef();
    pWeapon = GetHM3GameData()->GetHitman()->GetLHandWeapon();
    if (pWeapon)
        return pWeapon->GetWeaponTemplate()->GetRef();
    return 0;
}

// 0x0040dfc8: Silevelcontrol__Getactorfriskinghm (16 bytes)
REF Silevelcontrol__Getactorfriskinghm() {
    return GetHM3GameData()->m_rActorFriskingHM;
}

// 0x0040dfd8: Silevelcontrol__Setactorfriskinghm (16 bytes)
void Silevelcontrol__Setactorfriskinghm(REF rActor) {
    GetHM3GameData()->m_rActorFriskingHM = rActor;
}

// 0x0040dfe8: Silevelcontrol__Getfriskoperation (16 bytes)
eFriskOp Silevelcontrol__Getfriskoperation() {
    return GetHM3GameData()->m_eFriskOperation;
}

// 0x0040dff8: Silevelcontrol__Setfriskoperation (16 bytes)
void Silevelcontrol__Setfriskoperation(eFriskOp fOp) {
    GetHM3GameData()->m_eFriskOperation = fOp;
}

// 0x0040e008: Silevelcontrol__Getcurrentzone (56 bytes)
int Silevelcontrol__Getcurrentzone() {
    ZHitman3 *hitman = GetHM3GameData()->GetHitman();
    if (hitman) {
        return hitman->GetCurrentZone();
    }
    return 0;
}

// 0x0040e040: Silevelcontrol__Starteventcamera (140 bytes)
int Silevelcontrol__Starteventcamera(REF rTarget, eEventCameraType type, REF rExtraGeom, eEventCameraPosition ePosition) {
    ZHM3CameraEventCameraClass *pCamera = GetHM3GameData()->GetEventCamera();
    ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
    ZGEOM *pExtraGeom = ZGEOM::RefToPtr(rExtraGeom);
    return pCamera->PushEvent(pTarget, type, 0, pExtraGeom, 0, static_cast<EventCamera::EViewPosition>(ePosition));
}

// 0x0040e0cc: Silevelcontrol__Starteventcameralookatgeom (132 bytes)
int Silevelcontrol__Starteventcameralookatgeom(REF rTarget, REF rPos, eEventCameraPosition ePosition) {
    ZHM3CameraEventCameraClass *pCamera = GetHM3GameData()->GetEventCamera();
    ZGEOM *pPos = ZGEOM::RefToPtr(rPos);
    ZGEOM *pTarget = ZGEOM::RefToPtr(rTarget);
    return pCamera->PushEvent(pPos, eEventCameraType_AttachToGeomLookAtGeom, 0, pTarget, 0, static_cast<EventCamera::EViewPosition>(ePosition));
}

// 0x0040e150: Silevelcontrol__Starteventcamerawithcameraboneanim (132 bytes)
int Silevelcontrol__Starteventcamerawithcameraboneanim(REF rTarget, int PlayAnimId, int iPosition) {
    ZLNKOBJ *pTarget = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(rTarget));
    int id = 0;
    if (pTarget) {
        ZHM3CameraEventCameraClass *pCamera = GetHM3GameData()->GetEventCamera();
        id = pCamera->PushEvent(pTarget, eEventCameraType_CamBoneAnim, pTarget->GetActiveAnimation(PlayAnimId), 0, 0, static_cast<EventCamera::EViewPosition>(iPosition));
    }
    return id;
}

// 0x0040e1d4: Silevelcontrol__Endeventcamera (52 bytes)
void Silevelcontrol__Endeventcamera(int id) {
    GetHM3GameData()->GetEventCamera()->PopEvent(id);
}

// 0x0040e208: Silevelcontrol__Getguardsfriskbox (32 bytes)
REF Silevelcontrol__Getguardsfriskbox(REF rActor) {
    return GetHM3GameData()->GetGuardsFriskBox(rActor);
}

// 0x0040e228: Silevelcontrol__Hashmweaponinhand (196 bytes)
unsigned char Silevelcontrol__Hashmweaponinhand() {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    bool bHasWeapon = false;
    if (pHitman) {
        ZItem *pRightItem = pHitman->GetRHandItem();
        if (pRightItem && IsGeomType<ZHM3ItemWeapon>(pRightItem)) {
            bHasWeapon = true;
        } else {
            ZItem *pLeftItem = pHitman->GetLHandItem();
            if (pLeftItem && IsGeomType<ZHM3ItemWeapon>(pLeftItem))
                bHasWeapon = true;
            else
                bHasWeapon = false;
        }
    }
    return bHasWeapon;
}

// 0x0040e2ec: Silevelcontrol__Incfriskfails (24 bytes)
void Silevelcontrol__Incfriskfails() {
    ++ZHM3LevelControl::m_stats.lFriskFailed;
}

// 0x0040e304: Silevelcontrol__Incheadshots (24 bytes)
void Silevelcontrol__Incheadshots() {
    ++ZHM3LevelControl::m_stats.lHeadShots;
}

// 0x0040e31c: Silevelcontrol__Inctargetspoisoned (24 bytes)
void Silevelcontrol__Inctargetspoisoned() {
    ++ZHM3LevelControl::m_stats.lTargetsPoisoned;
}

// 0x0040e334: Silevelcontrol__Incsedates (24 bytes)
void Silevelcontrol__Incsedates() {
    ++ZHM3LevelControl::m_stats.lEnemiesSedated;
}

// 0x0040e34c: Silevelcontrol__Incimpersonations (24 bytes)
void Silevelcontrol__Incimpersonations() {
    ++ZHM3LevelControl::m_stats.lImpersonations;
}

// 0x0040e364: Silevelcontrol__Incpusheddeath (24 bytes)
void Silevelcontrol__Incpusheddeath() {
    ++ZHM3LevelControl::m_stats.lEnemiesPushedToDeath;
}

// 0x0040e37c: Silevelcontrol__Inctargetssniped (24 bytes)
void Silevelcontrol__Inctargetssniped() {
    ++ZHM3LevelControl::m_stats.lTargetsSniped;
}

// 0x0040e394: Silevelcontrol__Incbodiesfound (88 bytes)
void Silevelcontrol__Incbodiesfound(REF rActor) {
    if (GetHM3GameData()->GetLevelControl()) {
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
        if (pActor)
            GetHM3GameData()->GetLevelControl()->IncBodiesFound(pActor);
    }
}

// 0x0040e3ec: Silevelcontrol__Incsedatedbodiesfound (44 bytes)
void Silevelcontrol__Incsedatedbodiesfound() {
    if (GetHM3GameData()->GetLevelControl()) {
        ++ZHM3LevelControl::m_stats.lSedatedBodiesFound;
    }
}

// 0x0040e418: Silevelcontrol__Incbloodtrailsfound (44 bytes)
void Silevelcontrol__Incbloodtrailsfound() {
    if (GetHM3GameData()->GetLevelControl()) {
        ++ZHM3LevelControl::m_stats.lBloodTrailsFound;
    }
}

// 0x0040e444: Silevelcontrol__Incclosecombatkill (44 bytes)
void Silevelcontrol__Incclosecombatkill() {
    if (GetHM3GameData()->GetLevelControl()) {
        ++ZHM3LevelControl::m_stats.lCloseCombatKills;
    }
}

// 0x0040e470: Silevelcontrol__Incaccidentkill (92 bytes)
void Silevelcontrol__Incaccidentkill(REF rActor) {
    if (GetHM3GameData()->GetLevelControl()) {
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
        if (pActor)
            GetHM3GameData()->GetLevelControl()->IncAccidentKills(pActor, false);
    }
}

// 0x0040e4cc: Silevelcontrol__Incaccidentkillignoredamage (92 bytes)
void Silevelcontrol__Incaccidentkillignoredamage(REF rActor) {
    if (GetHM3GameData()->GetLevelControl()) {
        ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
        if (pActor)
            GetHM3GameData()->GetLevelControl()->IncAccidentKills(pActor, true);
    }
}

// 0x0040e528: Silevelcontrol__Setchangeclothesallowed (28 bytes)
void Silevelcontrol__Setchangeclothesallowed(unsigned char bValue) {
    GetHM3GameData()->GetHitman()->m_ActionState.m_bChangingClothesAllowed = bValue != 0;
}

// 0x0040e544: Silevelcontrol__Caughtontape (104 bytes)
void Silevelcontrol__Caughtontape() {
    ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
    if (!pLevelControl) {
        return;
    }
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman->m_pHMAsHM != pHitman->m_pCurrentSuit) {
        if (!pLevelControl->m_bTapeStolen) {
            ZHM3LevelControl::m_stats.lCaughtOnTape = ZHM3LevelControl::m_stats.lCaughtOnTape != 2 ? 1 : 2;
        }
    } else if (!pLevelControl->m_bTapeStolen) {
        ZHM3LevelControl::m_stats.lCaughtOnTape = 2;
    }
}

// 0x0040e5ac: Silevelcontrol__Tapestolen (40 bytes)
void Silevelcontrol__Tapestolen() {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->m_bTapeStolen = true;
        ZHM3LevelControl::m_stats.lCaughtOnTape = 0;
    }
}

// 0x0040e5d4: Silevelcontrol__Weaponused (60 bytes)
void Silevelcontrol__Weaponused(REF rWeapon, REF rVictim) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->WeaponUsed(rWeapon, rVictim);
    }
}

// 0x0040e610: Silevelcontrol__Settargetnum (60 bytes)
void Silevelcontrol__Settargetnum(REF rTarget, int iTargetNum) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->SetTargetNum(rTarget, iTargetNum);
    }
}

// 0x0040e64c: Silevelcontrol__Gethminventoryitem (68 bytes)
REF Silevelcontrol__Gethminventoryitem(const char *sTemplateName) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman && pHitman->m_pInventoryEvent)
        return pHitman->m_pInventoryEvent->IsItemTypeInInventory(sTemplateName);
    return 0;
}

// 0x0040e690: Silevelcontrol__Isitemtemplateinhminventory (56 bytes)
unsigned char Silevelcontrol__Isitemtemplateinhminventory(REF itemTemplate) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman)
        return pHitman->IsItemTemplateInInventory(itemTemplate);
    return 0;
}

// 0x0040e6c8: Silevelcontrol__Isiteminhminventory (68 bytes)
unsigned char Silevelcontrol__Isiteminhminventory(REF item) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    unsigned char bResult = 0;
    if (pHitman && pHitman->m_pInventoryEvent) {
        bool bInInventory;
        pHitman->m_pInventoryEvent->IsItemInInventory(item, &bInInventory);
        bResult = bInInventory;
    }
    return bResult;
}

// 0x0040e70c: Silevelcontrol__Copyhmtoref (92 bytes)
void Silevelcontrol__Copyhmtoref(REF rPos) {
    ZGEOM *pRef = ZGEOM::RefToPtr(rPos);
    if (pRef) {
        M33 mRoot;
        V3 vRoot;
        pRef->GetRootTM(mRoot, vRoot);
        GetHM3GameData()->GetHitman()->SetRootTMParent(mRoot, vRoot);
    }
}

// 0x0040e768: Silevelcontrol__Audioaddpauseobject (56 bytes)
void Silevelcontrol__Audioaddpauseobject(REF rSource) {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        levelControl->AudioAddPauseObject(rSource);
    }
}

// 0x0040e7a0: Silevelcontrol__Starteventmusic (36 bytes)
int Silevelcontrol__Starteventmusic(int SoundDefEntry) {
    return GetHM3GameData()->GetLevelControl()->StartEventMusic(SoundDefEntry);
}

// 0x0040e7c4: Silevelcontrol__Createsecuritydevicefromtemplate (56 bytes)
REF Silevelcontrol__Createsecuritydevicefromtemplate() {
    ZHM3LevelControl *levelControl = GetHM3GameData()->GetLevelControl();
    if (levelControl) {
        return levelControl->CreateSecurityDeviceFromTemplate();
    }
    return 0;
}

// 0x0040e7fc: Silevelcontrol__Getsuitcaseinhitmanshand (96 bytes)
REF Silevelcontrol__Getsuitcaseinhitmanshand() {
    if (GetHM3GameData()->GetHitman()->IsCarryingSuitcase(false))
        return GetHM3GameData()->GetHitman()->GetLHandItem()->GetRef();
    return 0;
}

// 0x0040e85c: Silevelcontrol__Isdooropen (192 bytes)
unsigned char Silevelcontrol__Isdooropen(REF rDoor) {
    if (!rDoor) {
        return 0;
    }
    ZGEOM *pGeom = ZGEOM::RefToPtr(rDoor);
    if (!pGeom->FindEvent("SingleDoor") && !pGeom->FindEvent("MultiDoor")) {
        return 0;
    }
    SDoorInfoRequest req;
    pGeom->SendCommand(g_pEngineData->RegisterZMsg("RequestDoorInfo", 0, 0, 0), &req, 0);
    return req.eDoorState != DSCLOSED;
}

// 0x0040e91c: Silevelcontrol__Isdoorlocked (124 bytes)
unsigned char Silevelcontrol__Isdoorlocked(REF rDoor) {
    if (!rDoor) {
        return 0;
    }
    ZGEOM *pGeom = ZGEOM::RefToPtr(rDoor);
    SDoorInfoRequest req;
    req.bLocked = false;
    pGeom->SendCommand(g_pEngineData->RegisterZMsg("RequestDoorInfo", 0, 0, 0), &req, 0);
    return req.bLocked;
}

// 0x0040e998: Silevelcontrol__Getclosestposter (48 bytes)
void Silevelcontrol__Getclosestposter(REF rActor, REF &rPoster, v3 &pos) {
    GetHM3GameData()->GetClosestPoster(rActor, rPoster, &pos.x);
}

// 0x0040e9c8: Silevelcontrol__Getreachablehitmanpfpos (52 bytes)
void Silevelcontrol__Getreachablehitmanpfpos(v3 &pos) {
    ZHitman3 *hitman = GetHM3GameData()->GetHitman();
    V3 reachablePos;
    vcopy(reachablePos, hitman->m_vLastValidPFPos);
    vcopy(&pos.x, reachablePos);
}

// 0x0040e9fc: Silevelcontrol__Getclosestexitposforclimbinghitman (164 bytes)
unsigned char Silevelcontrol__Getclosestexitposforclimbinghitman(v3 checkPos, v3 &exitPos) {
    if (GetHM3GameData()->GetHitman()->GetMovementClimbWall() == 0) {
        return 0;
    }
    ZHM3HitmanMovementGuide *pGuide = ZHM3MovementGuideTools::m_pActiveGuide;
    if (pGuide == 0) {
        return 0;
    }
    V3 mountPos;
    vcopy(mountPos, &checkPos.x);
    pGuide->GetNearestMountPos(mountPos, false);
    vcopy(&exitPos.x, mountPos);
    return 1;
}

// 0x0040eaa0: Silevelcontrol__Ishitmaninreachableposition (20 bytes)
unsigned char Silevelcontrol__Ishitmaninreachableposition() {
    return GetHM3GameData()->GetHitman()->m_bIsInValidComponent;
}

// 0x0040eab4: Silevelcontrol__Ishitmaninsidepathfinder (136 bytes)
unsigned char Silevelcontrol__Ishitmaninsidepathfinder() {
    V3 HMEntityPos;
    V3 hmPos;
    vcopy(HMEntityPos, GetHM3GameData()->GetHitman()->m_Entity.GetLocation().Position());
    vset(hmPos, 0.0f, 0.0f, 0.0f);
    GetHM3GameData()->GetHitman()->GetRootPoint(hmPos);
    return vdist(hmPos, HMEntityPos) < 0.01f;
}

// 0x0040eb3c: Silevelcontrol__Forcecloselasthitmandoor (32 bytes)
void Silevelcontrol__Forcecloselasthitmandoor() {
    GetHM3GameData()->GetHitman()->ForceCloseLastHitmanDoor();
}

// 0x0040eb5c: Silevelcontrol__Ishitmaninelevator (48 bytes)
REF Silevelcontrol__Ishitmaninelevator() {
    return GetHM3GameData()->GetHitman()->IsInElevator();
}

// 0x0040eb8c: Silevelcontrol__Ishitmantopofelevator (20 bytes)
unsigned char Silevelcontrol__Ishitmantopofelevator() {
    return GetHM3GameData()->GetHitman()->m_bHMIsOnTopOfElevator;
}

// 0x0040eba0: Silevelcontrol__Showonmap (72 bytes)
void Silevelcontrol__Showonmap(REF rObj, unsigned char bShow) {
    SIconInstance *pIcon = GetHM3GameData()->GetIngameMap()->GetIcon(rObj);
    if (pIcon) {
        pIcon->bVisible = bShow != 0;
    }
}

// 0x0040ebe8: Silevelcontrol__Isactorinwaterbox (60 bytes)
unsigned char Silevelcontrol__Isactorinwaterbox(REF rActor) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
    if (pGeom) {
        return ZWaterBoxManager::Instance().Find(pGeom) != 0;
    }
    return 0;
}

// 0x0040ec24: Silevelcontrol__Remove_Existing_Eventcam (32 bytes)
void Silevelcontrol__Remove_Existing_Eventcam() {
    GetHM3GameData()->GetEventCamera()->Remove_Existing_EventCam();
}

