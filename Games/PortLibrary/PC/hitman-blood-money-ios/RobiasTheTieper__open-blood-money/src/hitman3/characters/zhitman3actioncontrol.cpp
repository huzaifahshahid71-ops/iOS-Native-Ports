#include "hitman3/characters/zhitman3actioncontrol.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/system/abs.h"
#include "engine/enginedata/locale.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/background/bodycontainer.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/background/keycardreader.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/dooropen.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/doorclose.h"
#include "engine/zstdlib/zscriptc_messages.h"

ZMessageResolver ZHM3ActionControl::m_msgRequestDoorInfo("RequestDoorInfo");
ZMessageResolver ZHM3ActionControl::m_msgLockDoor("MSG_LOCKDOOR");
ZMessageResolver ZHM3ActionControl::m_msgUnlockDoor("MSG_UNLOCKDOOR");
ZMessageResolver ZHM3ActionControl::m_msgAction_GetActionList("Action_GetActionList");
ZMessageResolver ZHM3ActionControl::m_msgOpenLid("ContainerOpen");
ZMessageResolver ZHM3ActionControl::m_msgCloseLid("ContainerClose");
ZMessageResolver ZHM3ActionControl::m_msgGetContainerState("ContainerState");
ZMessageResolver ZHM3ActionControl::m_msgDetermineLnkObjLocation("MSG_DETERMINELNKOBJLOC");
ZMessageResolver ZHM3ActionControl::m_msgUseKeyCard("MSG_USEKEYCARD");
ZMessageResolver ZHM3ActionControl::m_msgUseSwitch("MSG_USESWITCH");
ZMessageResolver ZHM3ActionControl::m_msgPlaceBomb("PlaceBomb");
ZMessageResolver ZHM3ActionControl::m_msgPlaceItemToPos("PlaceItemToPos");
ZMessageResolver ZHM3ActionControl::m_msgCanHMUnlockDoor("CanHMUnlockDoor");

static const char *szActionNames[ZHM3ActionControl::eLast] = {
    "None",
    "Cancel",
    "OpenDoor",
    "CloseDoor",
    "LockDoor",
    "UnLockDoor",
    "PickLock",
    "Strangle",
    "HackSlash",
    "PushPerson",
    "Reload",
    "Combine",
    "Drop",
    "Throw",
    "Holster",
    "LookKeyhole",
    "Pickup",
    "ChangeClothes",
    "Talk",
    "HumanShield",
    "HumanShieldRelease",
    "DragBody",
    "PutInSuitcase",
    "ConcealWeapon",
    "HideWeapon",
    "HideInCloset",
    "DropBody",
    "Open lid",
    "Close lid",
    "UseKeyCard",
    "Grab",
    "Release",
    "ClimbHatch",
    "Strangle",
    "PutItemElev",
    "Place Item",
    "Place Bomb",
    "Retrieve Item",
    "Jump Balcony",
    "Action Kill",
    "Elevator Button",
    "Place",
    "Retrieve",
    "Use Switch",
    "Generic",
    "HideBodyTable",
    "PlaceItemToPos",
    "UseHMWeaponStorage",
    "Break UtilBox",
    "ToggleLight",
    "Activate Firealarm",
    "ExitKeyhole",
    "ExitCloset",
    "Surrend Weapons",
    "StealTape",
    "DisposeBody",
    "DisposeBody",
    "DisposeBody",
    "ThrowOverRail",
    "ThrowIntoChute"
};

// 0x003490d8: ZHM3ActionControl::ZHM3ActionControl (136 bytes)
ZHM3ActionControl::ZHM3ActionControl() {
    m_eCurrentAction = eNone;
    m_pCurrentActionObject = 0;
    m_pCombineItem1 = 0;
    m_pCombineItem2 = 0;
    m_pCombineMaster = 0;
    m_pItemContainer = 0;
    m_pPlaceRetrieveItem = 0;
}

// 0x00349160: ZHM3ActionControl::Init (276 bytes)
void ZHM3ActionControl::Init() {
    m_pHitman = GetHM3GameData()->GetHitman();
    m_rHitman = m_pHitman->GetRef();
    int i = 0;
    for (; i < eLast; i++) {
        const char *szLocale;
        switch (i) {
        case eNone:
        case eHackSlash:
        case ePushPerson:
        case eReload:
        case eCombine:
        case eHolster:
        case eChangeClothes:
        case ePutInSuitcase:
        case eConcealWeapon:
        case eHideWeapon:
        case eGrab:
        case eRelease:
        case ePlaceItem:
        case ePlaceBomb:
        case eRetrieveItem:
        case eJumpBalcony:
        case eActionKill:
        case eElevatorButton:
        case eUseSwitch:
        case eGeneric:
        case ePlaceItemToPos:
        case eBreakUtilBox:
        case eUseLightSwitch:
        case eUseFireAlarm:
        case eSurrendWeapon:
        case eStealTape:
            szLocale = "LocalizedInZAction";
            break;
        default:
            szLocale = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Actions", szActionNames[i]);
            break;
        }
        m_LocalizedActionNames.Add(szLocale);
    }
}

// 0x00349274: ZHM3ActionControl::Update (236 bytes)
void ZHM3ActionControl::Update(ZAction *pNearestAction) {
    m_pNearestFrontEnemy = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_pHitman->m_rNearestFrontEnemy));
    m_fNearestEnemyAngle = m_pNearestFrontEnemy
        ? ZAbs(m_pHitman->GetAngleToObject(m_pNearestFrontEnemy->GetRef()))
        : 0.0f;
    m_fNearestEnemyFaceHitmanAngle = m_pNearestFrontEnemy
        ? ZAbs(m_pNearestFrontEnemy->GetAngleToObject(m_pHitman->GetRef()))
        : 0.0f;
    m_pRightHandItem = m_pHitman->GetRHandItem();
    m_pLeftHandItem = m_pHitman->GetLHandItem();
    m_pCurrentZAction = pNearestAction;
    m_eCurrentAction = eNone;
    HandleSpecialActionsPreUpdate(pNearestAction);
    UpdateHitmanActions(m_pCurrentZAction);
    CompareDecideCurrentAction(m_pCurrentZAction);
}

// 0x00349360: ZHM3ActionControl::UpdateHitmanActions (1204 bytes)
void ZHM3ActionControl::UpdateHitmanActions(ZAction *pNearestAction) {
    if (!m_pHitman->GetHumanShieldTarget() && m_pNearestFrontEnemy && m_pRightHandItem) {
        uint8 bDraggingBody = m_pHitman->IsDraggingBody();
        if (!bDraggingBody
            && m_pNearestFrontEnemy->m_eActorSpecies == eHuman
            && m_pNearestFrontEnemy->GetActorState() == ZActor::ACTORSTATE_AWAKE
            && m_pNearestFrontEnemy->IsInInterruptableState()
            && m_pNearestFrontEnemy->m_sActorElevatorInfo.eAEState != AE_MOVE_INSIDEELEVATOR
            && m_pNearestFrontEnemy->m_sActorElevatorInfo.eAEState != AE_MOVE_OUTSIDEELEVATOR
            && !m_pNearestFrontEnemy->GetNearDeath()
            && !m_pNearestFrontEnemy->IsSittingDown()
            && !m_pNearestFrontEnemy->IsRagdollActive()
            && m_fNearestEnemyFaceHitmanAngle > 140.0f
            && IsGeomType<ZItemWeapon>(m_pRightHandItem)) {
            ZItemTemplateWeapon *pWeaponTemplate = static_cast<ZItemWeapon *>(m_pRightHandItem)->GetWeaponTemplate();
            switch (pWeaponTemplate->GetWeaponType()) {
            case WT_PISTOL:
            case WT_REVOLVER:
                m_eCurrentAction = eHumanShield;
                break;
            }
        }
    }
    if (m_pHitman->GetHumanShieldTarget()) {
        if (!m_pHitman->GetMovementHumanShield()->bReloadActive) {
            m_eCurrentAction = eHumanShieldRelease;
        } else {
            m_eCurrentAction = eNone;
        }
    }
    if (!m_pRightHandItem && m_pLeftHandItem
        && IsGeomType<ZHM3Item>(m_pLeftHandItem)
        && static_cast<ZHM3Item *>(m_pLeftHandItem)->GetHM3ItemType() == eHM3Suitcase
        && pNearestAction && pNearestAction->GetType() == AT_PICKUP
        && IsGeomType<ZItem>(pNearestAction->GetBaseGeom())
        && IsSuitcaseObject(static_cast<ZItem *>(pNearestAction->GetBaseGeom()))) {
        m_eCurrentAction = ePutInSuitcase;
        m_pCurrentActionObject = pNearestAction->GetBaseGeom();
    }
    if (!m_pRightHandItem && m_pLeftHandItem
        && IsGeomType<ZHM3ItemContainer>(m_pLeftHandItem)
        && m_pHitman->IsItemSuitcase(m_pLeftHandItem, true)
        && pNearestAction && pNearestAction->GetType() == AT_PICKUP
        && IsGeomType<ZItem>(pNearestAction->GetBaseGeom())
        && IsSuitcaseObject(static_cast<ZItem *>(pNearestAction->GetBaseGeom()))) {
        m_eCurrentAction = ePutInSuitcase;
        m_pCurrentActionObject = pNearestAction->GetBaseGeom();
    }
    if (m_pRightHandItem && !m_pLeftHandItem
        && pNearestAction && pNearestAction->GetType() == AT_PICKUP
        && IsHideWeaponItemWeapon(m_pRightHandItem)
        && IsHideWeaponItemContainer(pNearestAction->GetBaseGeom())) {
        m_eCurrentAction = eHideWeapon;
        m_pCurrentActionObject = pNearestAction->GetBaseGeom();
    }
    if ((m_pHitman->m_CurrentStatus & PLAYER_STATUS_DraggingBody) || m_pHitman->GetHumanShieldTarget()) {
        if (!m_pHitman->GetHumanShieldTarget() && pNearestAction && pNearestAction->GetType() == AT_BODYCONTAINER) {
            CBodyContainer *pBodyContainer = static_cast<CBodyContainer *>(pNearestAction->GetBaseGeom()->FindEvent("BodyContainer"));
            if (pBodyContainer->m_rContainedBody)
                return;
            if (pBodyContainer->IsClose() || pBodyContainer->IsClosing())
                return;
            switch (pBodyContainer->m_eType) {
            case BC_CRATE:
                m_eCurrentAction = eADisposeBodyToCrate;
                break;
            case BC_DUMPSTER:
                m_eCurrentAction = eADisposeBodyToDumpster;
                break;
            case BC_GARBAGETRUCK:
                m_eCurrentAction = eADisposeBodyGarbageTruck;
                break;
            default:
                ZDebugBreak();
                break;
            }
        } else {
            m_pHitman->CheckDisposeGeoms();
            if (m_pHitman->m_RailInfo.pRailGeom && !m_pHitman->GetHumanShieldTarget()) {
                m_eCurrentAction = eAThrowRail;
            } else if (m_pHitman->m_pChuteColiGeom) {
                m_eCurrentAction = eAThrowChute;
            }
        }
    }
    if (m_pHitman->m_pCameraControl && m_pHitman->m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eKeyholeCamera) {
        m_eCurrentAction = eExitKeyhole;
    }
    if (m_pHitman->m_pCameraControl && m_pHitman->m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eClosetCamera) {
        m_eCurrentAction = eExitCloset;
    }
}

// 0x00349814: ZHM3ActionControl::CompareDecideCurrentAction (224 bytes)
void ZHM3ActionControl::CompareDecideCurrentAction(ZAction *pNearestAction) {
    if (m_eCurrentAction == eNone && pNearestAction) {
        EHM3Action action = GetActionEnumType(pNearestAction->m_eType, pNearestAction, true);
        if (!GetHM3GameData()->GetOSD() || action != eChangeClothes) {
            m_eCurrentAction = action;
            m_pCurrentActionObject = pNearestAction->m_pBaseGeom;
        }
    }
    if (m_eCurrentAction == eExitKeyhole && pNearestAction && pNearestAction->m_eType == AT_OPERATEDOOR && m_pHitman->IsKeyholeCamera()) {
        SDoorInfoRequest request;
        ZGEOM *pObject = pNearestAction->m_pBaseGeom;
        m_pHitman->SendCommand(pObject, m_msgRequestDoorInfo, &request);
        if (request.eDoorState != DSCLOSED) {
            m_pHitman->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
            m_eCurrentAction = eNone;
        }
    }
}

// 0x003498f4: ZHM3ActionControl::GetActionEnumType (608 bytes)
ZHM3ActionControl::EHM3Action ZHM3ActionControl::GetActionEnumType(EActionType eActionType, ZAction *pAction, bool bSetActionObject) {
    switch (eActionType) {
    case AT_PICKUP:
        if (!GetHM3GameData()->GetOSD()) {
            if (bSetActionObject)
                m_pCurrentActionObject = pAction->m_pBaseGeom;
        } else if (pAction->m_pBaseGeom && IsGeomType<ZItem>(pAction->m_pBaseGeom)) {
            if (CheckCombineItems(static_cast<ZItem *>(pAction->m_pBaseGeom)))
                return eCombine;
        }
        return ePickup;
    case AT_CLOTHES:
        if (!GetHM3GameData()->GetOSD() && bSetActionObject)
            m_pCurrentActionObject = pAction->m_pBaseGeom;
        return eChangeClothes;
    case AT_OPENDOOR:
        return eOpenDoor;
    case AT_CLOSEDOOR:
        return eCloseDoor;
    case AT_DIALOG:
        return eTalk;
    case AT_GENERIC:
        return eGeneric;
    case AT_PLACEITEM:
        return ePlaceItem;
    case AT_DRAG:
        return eDragBody;
    case AT_PICKDOOR:
        return ePickLock;
    case AT_PEEKHOLE:
        return eLookKeyhole;
    case AT_DROPBODY:
        return eDropBody;
    case AT_HIDECLOSET:
        return eHideInCloset;
    case AT_GRAB:
        return eGrab;
    case AT_RELEASE:
        return eRelease;
    case AT_PUTITEMELEVATOR:
        return ePutItemElevator;
    case AT_JUMPBALCONY:
        return eJumpBalcony;
    case AT_PLACEBOMB:
        return ePlaceBomb;
    case AT_ACTIONKILL:
        return eActionKill;
    case AT_USESWITCH:
        return eUseSwitch;
    case AT_HIDEBODYTABLE:
        return eHideBodyOnTable;
    case AT_RETRIEVEITEM:
        return eRetrieveItem;
    case AT_USEKEYCARD:
        return eUseKeyCard;
    case AT_CLIMBHATCH:
        return eClimbHatch;
    case AT_STRANGELINELEVATOR:
        return eStrangleInElevator;
    case AT_ELEVATORBUTTON:
        return eElevatorButton;
    case AT_PLACEITEMTOPOS:
        return ePlaceItemToPos;
    case AT_HMUSEWEAPONSTORAGE:
        return eHitmanUseWeaponStorage;
    case AT_BREAKUTILBOX:
        return eBreakUtilBox;
    case AT_USELIGHTSWITCH:
        return eUseLightSwitch;
    case AT_USEFIREALARM:
        return eUseFireAlarm;
    case AT_SURRENDWEAPON:
        return eSurrendWeapon;
    case AT_STEALTAPE:
        return eStealTape;
    case AT_COMBINE:
        return eCombine;
    case AT_OPERATEDOOR:
        return GetCurrentActionDoorContextEnum(pAction, bSetActionObject);
    case AT_BODYCONTAINER: {
        SBodyContainerState state;
        pAction->m_pBaseGeom->SendCommand(m_msgGetContainerState, &state, 0);
        if (bSetActionObject)
            m_pCurrentActionObject = pAction->m_pBaseGeom;
        if (state.eState == STATE_CLOSE)
            return eOpenLid;
        if (state.eState == STATE_OPEN)
            return eCloseLid;
        break;
    }
    default:
        break;
    }
    return eNone;
}

// 0x00349b54: ZHM3ActionControl::ActOnCurrentAction (1060 bytes)
bool ZHM3ActionControl::ActOnCurrentAction() {
    bool bActionStarted = true;
    switch (GetCurrentAction()) {
    case ePushPerson:
        m_pHitman->StartActionPushActor(m_pNearestFrontEnemy, true, 0, false);
        break;
    case eHumanShield:
        m_pHitman->StartActionHumanShield(m_pNearestFrontEnemy);
        break;
    case eHumanShieldRelease:
        m_pHitman->StartActionHumanShieldRelease();
        break;
    case ePutInSuitcase:
        m_pHitman->StartActionSuitcase(static_cast<ZItem *>(GetCurrentActionObject()));
        break;
    case eHideWeapon:
        m_pHitman->StartActionHideWeapon(static_cast<ZItemWeapon *>(GetCurrentActionObject()));
        break;
    case eOpenDoor: {
        zmsg_dooropen _xmit_data;
        _xmit_data.roperator = m_rHitman;
        GetCurrentActionObject()->SendCommand(ZMSG_RequestDoorOpen, &_xmit_data, 0);
        break;
    }
    case eCloseDoor: {
        zmsg_doorclose _xmit_data;
        _xmit_data.roperator = m_rHitman;
        GetCurrentActionObject()->SendCommand(ZMSG_RequestDoorClose, &_xmit_data, 0);
        break;
    }
    case eOpenLid:
        m_pHitman->SendCommand(GetCurrentActionObject(), m_msgOpenLid, reinterpret_cast<void *>(m_rHitman));
        break;
    case eCloseLid:
        m_pHitman->SendCommand(GetCurrentActionObject(), m_msgCloseLid, reinterpret_cast<void *>(m_rHitman));
        break;
    case eUseKeyCard:
        GetCurrentActionObject()->SendCommand(m_msgUseKeyCard, reinterpret_cast<void *>(m_rHitman), 0);
        break;
    case eLookKeyhole:
        m_pHitman->OnKeyholeEnter(GetCurrentActionObject());
        break;
    case eHideInCloset:
        m_pHitman->OnHideClosetEnter(GetCurrentActionObject());
        break;
    case eExitKeyhole:
        if (m_pHitman->m_pCameraControl->GetCurrentCameraMode() == ZHM3Camera::eKeyholeCamera) {
            m_pHitman->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
        }
        break;
    case ePickLock:
        m_pHitman->PickLockInitialize(GetCurrentActionObject());
        break;
    case eUnLockDoor:
        m_pHitman->StartActionUnlockDoor(GetCurrentActionObject());
        break;
    case eLockDoor:
        m_pHitman->SendCommand(GetCurrentActionObject(), m_msgLockDoor, reinterpret_cast<void *>(m_rHitman));
        break;
    case eDragBody:
        m_pHitman->StartActionDragBody(static_cast<ZHM3Actor *>(GetCurrentActionObject()));
        break;
    case eUseSwitch:
    case eUseLightSwitch:
    case eUseFireAlarm:
        m_pHitman->StartActionUseSwitch(GetCurrentActionObject(), GetCurrentAction(), true);
        break;
    case eCombine:
        m_pHitman->CombineItems(m_pCombineMaster, m_pCombineItem1, m_pCombineItem2);
        return true;
    case eClimbHatch:
        m_pHitman->StartActionClimbHatch(GetCurrentActionObject());
        break;
    case eStrangleInElevator:
        m_pHitman->StartActionStrangleInElevator(GetCurrentActionObject(), m_pHitman->m_pElevatorStrangleTarget);
        break;
    case ePutItemElevator:
        m_pHitman->StartActionBoxToElevator(static_cast<ZGROUP *>(GetCurrentActionObject()));
        break;
    case ePlaceItem:
    case ePlace:
        m_pHitman->PlaceItemToContainer(m_pItemContainer, m_pPlaceRetrieveItem);
        m_pItemContainer = 0;
        m_pPlaceRetrieveItem = 0;
        break;
    case eRetrieveItem:
    case eRetrieve:
        m_pHitman->RetrieveItemFromContainer(static_cast<ZHM3ItemContainer *>(m_pItemContainer), m_pPlaceRetrieveItem);
        m_pItemContainer = 0;
        m_pPlaceRetrieveItem = 0;
        break;
    case eActionKill:
        m_pHitman->StartActionKill(GetCurrentZAction());
        break;
    case eElevatorButton:
        GetCurrentActionObject()->SendCommand(GetCurrentZAction()->GetMessage(), 0, 0);
        bActionStarted = true;
        break;
    case ePlaceBomb:
        GetCurrentActionObject()->SendCommand(static_cast<ZMSG>(m_msgPlaceBomb), 0, 0);
        break;
    case eBreakUtilBox:
        m_pHitman->StartActionBreakUtilBox(GetCurrentActionObject());
        break;
    case eHideBodyOnTable:
        m_pHitman->StartActionHideBodyOnTable(GetCurrentZAction());
        break;
    case ePlaceItemToPos:
        GetCurrentActionObject()->SendCommand(static_cast<ZMSG>(m_msgPlaceItemToPos), 0, 0);
        break;
    case eHitmanUseWeaponStorage:
        m_pHitman->StartActionUseWeaponStorage(GetCurrentZAction());
        break;
    case eExitCloset:
        if (m_pHitman->m_pCameraControl->GetCurrentCameraMode() != ZHM3Camera::eClosetCamera)
            break;
        if (g_pSysInterface->FrameTime < m_pHitman->m_fLastEnterClosetTime + 0.5f)
            break;
        m_pHitman->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
        break;
    case eTalk:
    case eSurrendWeapon:
    case eStealTape:
        GetCurrentActionObject()->SendCommand(GetCurrentZAction()->GetMessage(), 0, 0);
        break;
    case eADisposeBodyToDumpster:
        m_pHitman->StartActionDropDeadBody(eDisposeBodyToDumpster, m_pHitman->GetDragTarget(),
            static_cast<ZGROUP *>(GetCurrentZAction()->m_pBaseGeom));
        break;
    case eADisposeBodyToCrate:
        m_pHitman->StartActionDropDeadBody(eDisposeBodyToCrate, m_pHitman->GetDragTarget(),
            static_cast<ZGROUP *>(GetCurrentZAction()->m_pBaseGeom));
        break;
    case eADisposeBodyGarbageTruck:
        m_pHitman->StartActionDropDeadBody(eDisposeBodyGarbageTruck, m_pHitman->GetDragTarget(),
            static_cast<ZGROUP *>(GetCurrentZAction()->m_pBaseGeom));
        break;
    case eAThrowRail:
        m_pHitman->StartActionDropDeadBody(eThrowRail, m_pHitman->GetDragTarget(), 0);
        break;
    case eAThrowChute:
        m_pHitman->StartActionDropDeadBody(eThrowChute, m_pHitman->GetDragTarget(), 0);
        break;
    default:
        bActionStarted = false;
        break;
    case eStrangle:
    case eHackSlash:
    case eReload:
    case eDrop:
    case eThrow:
    case eHolster:
    case ePickup:
    case eChangeClothes:
    case eConcealWeapon:
    case eDropBody:
    case eGrab:
    case eRelease:
    case eJumpBalcony:
        bActionStarted = false;
        break;
    }
    return bActionStarted;
}

// 0x00349f78: ZHM3ActionControl::GetCurrentActionName (28 bytes)
const char *ZHM3ActionControl::GetCurrentActionName() {
    return GetActionName(m_eCurrentAction, 0);
}

// 0x00349f94: ZHM3ActionControl::GetActionName (112 bytes)
const char *ZHM3ActionControl::GetActionName(EHM3Action eAction, ZAction *pAction) {
    switch (eAction) {
    case eHackSlash:
    case ePushPerson:
    case eReload:
    case eCombine:
    case eHolster:
    case eChangeClothes:
    case ePutInSuitcase:
    case eConcealWeapon:
    case eHideWeapon:
    case eGrab:
    case eRelease:
    case ePlaceItem:
    case ePlaceBomb:
    case eRetrieveItem:
    case eJumpBalcony:
    case eActionKill:
    case eElevatorButton:
    case eUseSwitch:
    case eGeneric:
    case ePlaceItemToPos:
    case eBreakUtilBox:
    case eUseLightSwitch:
    case eUseFireAlarm:
    case eSurrendWeapon:
    case eStealTape:
        if (pAction)
            return pAction->GetActionName();
        if (m_pCurrentZAction)
            return m_pCurrentZAction->GetActionName();
        return "Bug This To LP!! (Thanks)";
    }
    return m_LocalizedActionNames[eAction].c_str();
}

// 0x0034a004: ZHM3ActionControl::PickupsInRange (444 bytes)
bool ZHM3ActionControl::PickupsInRange() {
    REFTAB *prtNearItems = m_pHitman->GetNearItems();
    if (prtNearItems && prtNearItems->Count()) {
        RefRun RRun;
        prtNearItems->RunInitNxtRef(&RRun);
        for (REF rObject = prtNearItems->RunNxtRef(&RRun); RRun._RunPtr; rObject = prtNearItems->RunNxtRef(&RRun)) {
            ZGEOM *pObject = ZGEOM::RefToPtr(rObject);
            if (!pObject)
                continue;
            if (m_pHitman->GetRHandItem() == pObject)
                continue;
            if (m_pHitman->GetLHandItem() == pObject)
                continue;
            if (pObject->m_pBaseGeom->m_lControl & BASEGEOM_Hidden)
                continue;
            if (IsGeomType<ZItem>(pObject)) {
                if (static_cast<ZItem *>(pObject)->GetItemOwner() == m_pHitman)
                    continue;
            }
            ActionArray *pActions = 0;
            pObject->SendCommand(m_msgAction_GetActionList, &pActions, m_pHitman);
            if (!pActions)
                continue;
            uint32 lNumActions = pActions->Count();
            for (uint32 i = 0; i < lNumActions; i++) {
                ZAction *pAction = (*pActions)[i];
                if (!pAction)
                    continue;
                if (pAction->m_eType == AT_PICKUP || pAction->m_eType == AT_CLOTHES)
                    return true;
            }
        }
    }
    return false;
}

// 0x0034a1c0: ZHM3ActionControl::IsSuitcaseObject (188 bytes)
bool ZHM3ActionControl::IsSuitcaseObject(ZItem *pItem) {
    EHM3ItemType eType;
    if (IsGeomType<ZHM3Item>(pItem)) {
        eType = static_cast<ZHM3Item *>(pItem)->GetHM3ItemType();
    } else if (IsGeomType<ZHM3ItemWeapon>(pItem)) {
        eType = static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3ItemType();
    } else {
        return false;
    }
    switch (eType) {
    case eHM3CustomHardballer:
    case eHM3CustomSniper:
    case eHM3CustomSMG:
    case eHM3CustomMG:
    case eHM3CustomSG:
        return true;
    default:
        return false;
    }
}

// 0x0034a27c: ZHM3ActionControl::IsHideWeaponItemWeapon (196 bytes)
bool ZHM3ActionControl::IsHideWeaponItemWeapon(ZItem *pItem) {
    if (!IsGeomType<ZHM3ItemWeapon>(pItem)) {
        return false;
    }
    ZItemTemplateWeapon *pTemplate = static_cast<ZItemTemplateWeapon *>(pItem->GetItemTemplate());
    if (pTemplate->GetItemSize() == ITEMSIZE_LARGE) {
        return false;
    }
    switch (pTemplate->GetWeaponType()) {
    case WT_PISTOL:
    case WT_REVOLVER:
    case WT_KNIFE:
    case WT_PIANO:
    case WT_OTHER:
    case WT_CLOSECOMBAT:
        return true;
    default:
        return false;
    }
}

// 0x0034a340: ZHM3ActionControl::IsHideWeaponItemContainer (144 bytes)
bool ZHM3ActionControl::IsHideWeaponItemContainer(ZGEOM *pGeom) {
    if (!IsGeomType<ZHM3ItemContainer>(pGeom)) {
        return false;
    }
    switch (static_cast<ZHM3ItemContainer *>(pGeom)->GetHM3ItemType()) {
    case eHM3Suitcase:
    case eHM3Flowers:
    case eHM3GroceryCrate:
        return true;
    default:
        return false;
    }
}

// 0x0034a3d0: ZHM3ActionControl::GetCurrentActionDoorContextEnum (712 bytes)
ZHM3ActionControl::EHM3Action ZHM3ActionControl::GetCurrentActionDoorContextEnum(ZAction *pNearestAction, bool bSetActionObject) {
    SDoorInfoRequest sRequest;
    bool bDoorControlledByKeycardReader;
    m_pHitman->SendCommand(pNearestAction->m_pBaseGeom, m_msgRequestDoorInfo, &sRequest);
    bDoorControlledByKeycardReader = sRequest.rKeyCardReader || sRequest.rKeyCardReader2;
    if (bSetActionObject)
        m_pCurrentActionObject = pNearestAction->m_pBaseGeom;
    if (m_pHitman->IsInScopeMode() && !m_pHitman->IsReloadingOnProgress())
        return eNone;
    if (m_pHitman->IsKeyholeCamera() && sRequest.eDoorState != DSCLOSED) {
        m_pHitman->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
        return eNone;
    }
    if (m_pHitman->IsKeyholeCamera())
        return eNone;
    if (sRequest.bKeyHole && m_pHitman->IsCrouchingMode(true) && sRequest.eDoorState == DSCLOSED
        && CanLookKeyhole(pNearestAction->m_pBaseGeom, &sRequest)) {
        return eLookKeyhole;
    }
    if (!m_pHitman->m_pHumanShieldTarget && CanLookKeyhole(pNearestAction->m_pBaseGeom, &sRequest)
        && sRequest.bLocked && sRequest.eDoorState == DSCLOSED && !bDoorControlledByKeycardReader) {
        bool bCanUnlock = false;
        pNearestAction->m_pBaseGeom->SendCommand(m_msgCanHMUnlockDoor, &bCanUnlock, 0);
        if (bCanUnlock)
            return eUnLockDoor;
        return sRequest.bLockPickable ? ePickLock : eUnLockDoor;
    }
    if (bDoorControlledByKeycardReader) {
        if (sRequest.eDoorState == DSOPENING || sRequest.eDoorState == DSOPEN || sRequest.eDoorState == DSCLOSEWAIT)
            return eCloseDoor;
        if (sRequest.eDoorState == DSCLOSING)
            return eOpenDoor;
        if (sRequest.rKeyCardReader && sRequest.rKeyCardReader2)
            return eNone;
        sQueryLnkObjLocation Query;
        Query.rLnkObj = m_rHitman;
        m_pHitman->SendCommand(sRequest.rKeyCardReader, m_msgDetermineLnkObjLocation, &Query);
        if (!Query.bSameside)
            return eOpenDoor;
    } else {
        if (!sRequest.bLocked) {
            if (sRequest.eDoorState == DSCLOSING || sRequest.eDoorState == DSCLOSED)
                return eOpenDoor;
        }
        if (!sRequest.bLocked && (sRequest.eDoorState == DSOPENING || sRequest.eDoorState == DSOPEN || sRequest.eDoorState == DSCLOSEWAIT))
            return eCloseDoor;
        if (sRequest.bLocked && (sRequest.eDoorState == DSCLOSING || sRequest.eDoorState == DSCLOSEWAIT))
            return eCloseDoor;
        if (sRequest.bLocked && (sRequest.eDoorState == DSOPENING || sRequest.eDoorState == DSOPEN))
            return eCloseDoor;
    }
    return eNone;
}

// 0x0034a698: ZHM3ActionControl::HandleSpecialActionsPreUpdate (184 bytes)
void ZHM3ActionControl::HandleSpecialActionsPreUpdate(ZAction *pNearestAction) {
    if (pNearestAction && pNearestAction->m_eType == AT_PICKUP) {
        ZGEOM *item = pNearestAction->m_pBaseGeom;
        if (IsGeomType<ZItemAmmo>(item)) {
            item->FreeEvent("QRigidBody");
            ZItemAmmo *ammo = static_cast<ZItemAmmo *>(item);
            ammo->SetState(IS_HIDE, 0);
            ammo->SetItemOwner(m_rHitman, 0, true, true);
        }
    }
}

// 0x0034a750: ZHM3ActionControl::CheckCombineItems (264 bytes)
bool ZHM3ActionControl::CheckCombineItems(ZItem *pItem) {
    EHM3ItemType eItemType = m_pHitman->GetItemType(pItem);
    EHM3ItemType eCombineType = eHM3NoType;
    ZStackArray<10, SCombineItems>::iterator it = m_pHitman->m_CombineItems.begin();
    while (it != m_pHitman->m_CombineItems.end()) {
        if (eItemType == (*it).m_eItemType1) {
            eCombineType = (*it).m_eItemType2;
            break;
        }
        if (eItemType == (*it).m_eItemType2) {
            eCombineType = (*it).m_eItemType1;
            break;
        }
        it++;
    }
    if (eCombineType) {
        m_pCombineMaster = (*it).m_pCombineGroup;
        m_pCombineItem1 = pItem;
        m_pCombineItem2 = m_pHitman->GetRHandItem();
        if (m_pHitman->GetItemType(m_pCombineItem2) == eCombineType)
            return true;
        m_pCombineItem2 = m_pHitman->GetLHandItem();
        if (m_pHitman->GetItemType(m_pCombineItem2) == eCombineType)
            return true;
    }
    return false;
}

// 0x0034a858: ZHM3ActionControl::LoadObject (8 bytes)
void ZHM3ActionControl::LoadObject(IInputSerializerStream &stream) {}

// 0x0034a860: ZHM3ActionControl::SaveObject (8 bytes)
void ZHM3ActionControl::SaveObject(IOutputSerializerStream &stream) {}

// 0x0034a868: ZHM3ActionControl::CanLookKeyhole (644 bytes)
bool ZHM3ActionControl::CanLookKeyhole(ZGEOM *pDoor, SDoorInfoRequest *pReq) {
    if (m_pHitman->IsInScopeMode())
        return false;
    V3 v0;
    V3 v1;
    V3 vRefNorm;
    V3 vHMToDoor;
    V3 c0;
    V3 s0;
    M33 m0;
    M33 m1;
    pDoor->GetRootTM(m1, v1);
    pDoor->GetSize(s0);
    s0[1] = 50.0f;
    s0[2] = 35.0f;
    v3copy(vRefNorm, pReq->vReferenceNormal);
    m_pHitman->GetRootTM(m0, v0);
    pDoor->GetCen(v1);
    pDoor->GetRootPoint(v1);
    pDoor->GetRootVect(vRefNorm);
    v1[1] = v0[1];
    vsub(vHMToDoor, v1, v0);
    vnorm(vHMToDoor);
    if (ZDot(vHMToDoor, vRefNorm) > 0.0f)
        vneg(vRefNorm);
    v3copy(c0, m0);
    vneg(c0);
    if (ZDot(c0, vRefNorm) > 0.0f)
        return false;
    vscalar(vRefNorm, 35.0f);
    vadd(c0, v1, vRefNorm);
    vsub(v0, v0, c0);
    vmtmul(v0, m1);
    if (ZAbs(v0[0]) <= s0[0] && ZAbs(v0[1]) <= s0[1] && ZAbs(v0[2]) <= s0[2])
        return true;
    return false;
}

// 0x0034aaec: __static_initialization_and_destruction_0 (1080 bytes)

// 0x0034af24: global constructors keyed to ZHM3ActionControl::m_msgRequestDoorInfo (28 bytes)

// 0x0034af40: global destructors keyed to ZHM3ActionControl::m_msgRequestDoorInfo (28 bytes)

