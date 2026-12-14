#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3ACTIONCONTROL_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3ACTIONCONTROL_H

enum EHM3ActionType {
    AT_COMBINE = 42
};

#include "hitman3/background/doors.h"
#include "hitman3/characters/hm3itemtype.h"

struct SCombineItems {
    EHM3ItemType m_eItemType1;
    EHM3ItemType m_eItemType2;
    ZGROUP *m_pCombineGroup;
};

struct SDoorInfoRequest {
    EDoorState eDoorState;
    bool bLocked;
    bool bKeyHole;
    const char *szKeyName;
    REF rKeyCardReader;
    REF rKeyCardReader2;
    V3 vReferenceNormal;
    V3 vRootNormal;
    bool bLockPickable;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_sdoorinforequest_size[(sizeof(SDoorInfoRequest) == 0x30) ? 1 : -1];
typedef char check_sdoorinforequest_state_offset[((unsigned int)&(((SDoorInfoRequest *)0)->eDoorState) == 0) ? 1 : -1];
#endif

#include "engine/zstdlib/zstackarray.h"
#include "common/zstl/zstlstring.h"
#include "engine/eventsbase/action.h"
#include "engine/serializerlib/ext_zmsg.h"

class ZHitman3;
class ZHM3Actor;
class ZItem;
class ZItemContainer;
class IInputSerializerStream;
class IOutputSerializerStream;

struct ZHM3ActionControl {
    enum EHM3Action {
        eNone = 0,
        eCancel = 1,
        eOpenDoor = 2,
        eCloseDoor = 3,
        eLockDoor = 4,
        eUnLockDoor = 5,
        ePickLock = 6,
        eStrangle = 7,
        eHackSlash = 8,
        ePushPerson = 9,
        eReload = 10,
        eCombine = 11,
        eDrop = 12,
        eThrow = 13,
        eHolster = 14,
        eLookKeyhole = 15,
        ePickup = 16,
        eChangeClothes = 17,
        eTalk = 18,
        eHumanShield = 19,
        eHumanShieldRelease = 20,
        eDragBody = 21,
        ePutInSuitcase = 22,
        eConcealWeapon = 23,
        eHideWeapon = 24,
        eHideInCloset = 25,
        eDropBody = 26,
        eOpenLid = 27,
        eCloseLid = 28,
        eUseKeyCard = 29,
        eGrab = 30,
        eRelease = 31,
        eClimbHatch = 32,
        eStrangleInElevator = 33,
        ePutItemElevator = 34,
        ePlaceItem = 35,
        ePlaceBomb = 36,
        eRetrieveItem = 37,
        eJumpBalcony = 38,
        eActionKill = 39,
        eElevatorButton = 40,
        ePlace = 41,
        eRetrieve = 42,
        eUseSwitch = 43,
        eGeneric = 44,
        eHideBodyOnTable = 45,
        ePlaceItemToPos = 46,
        eHitmanUseWeaponStorage = 47,
        eBreakUtilBox = 48,
        eUseLightSwitch = 49,
        eUseFireAlarm = 50,
        eExitKeyhole = 51,
        eExitCloset = 52,
        eSurrendWeapon = 53,
        eStealTape = 54,
        eADisposeBodyToDumpster = 55,
        eADisposeBodyToCrate = 56,
        eADisposeBodyGarbageTruck = 57,
        eAThrowRail = 58,
        eAThrowChute = 59,
        eLast = 60
    };

    enum EDropBodyMode {
        eDropNone = 0,
        eReleaseBody = 1,
        eDisposeBodyToDumpster = 2,
        eDisposeBodyToCrate = 3,
        eThrowRail = 4,
        eThrowChute = 5,
        eDisposeBodyGarbageTruck = 6,
        eDisposeBodyOnTable = 7
    };

    ZHM3ActionControl();
    void Init();
    void Update(ZAction *pNearestAction);
    void UpdateHitmanActions(ZAction *pNearestAction);
    void CompareDecideCurrentAction(ZAction *pNearestAction);
    EHM3Action GetActionEnumType(EActionType eActionType, ZAction *pAction, bool bSetActionObject);
    EHM3Action GetCurrentActionDoorContextEnum(ZAction *pNearestAction, bool bSetActionObject);
    static ZMessageResolver m_msgGetContainerState;
    static ZMessageResolver m_msgRequestDoorInfo;
    static ZMessageResolver m_msgLockDoor;
    static ZMessageResolver m_msgUnlockDoor;
    static ZMessageResolver m_msgAction_GetActionList;
    static ZMessageResolver m_msgOpenLid;
    static ZMessageResolver m_msgCloseLid;
    static ZMessageResolver m_msgDetermineLnkObjLocation;
    static ZMessageResolver m_msgUseKeyCard;
    static ZMessageResolver m_msgUseSwitch;
    static ZMessageResolver m_msgPlaceBomb;
    static ZMessageResolver m_msgPlaceItemToPos;
    static ZMessageResolver m_msgCanHMUnlockDoor;
    bool ActOnCurrentAction();
    const char *GetCurrentActionName();
    const char *GetActionName(EHM3Action eAction, ZAction *pAction);
    bool PickupsInRange();
    bool IsSuitcaseObject(ZItem *pItem);
    bool IsHideWeaponItemWeapon(ZItem *pItem);
    bool IsHideWeaponItemContainer(ZGEOM *pGeom);
    void HandleSpecialActionsPreUpdate(ZAction *pNearestAction);
    bool CheckCombineItems(ZItem *pItem);
    bool CanLookKeyhole(ZGEOM *pDoor, SDoorInfoRequest *pReq);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    EHM3Action GetCurrentAction() const { return m_eCurrentAction; }
    ZGEOM *GetCurrentActionObject() const { return m_pCurrentActionObject; }
    ZAction *GetCurrentZAction() const { return m_pCurrentZAction; }
    void SetCurrentAction(EHM3Action eAction) { m_eCurrentAction = eAction; }
    void SetCurrentActionObject(ZGEOM *pObject) { m_pCurrentActionObject = pObject; }
    void SetCurrentZAction(ZAction *pAction) { m_pCurrentZAction = pAction; }
    void SetItemContainer(ZItemContainer *pItemContainer) { m_pItemContainer = pItemContainer; }
    void SetPlaceRetrieveItem(ZItem *pItem) { m_pPlaceRetrieveItem = pItem; }

    ZHitman3 *m_pHitman; // 0x004
    REF m_rHitman; // 0x008
    EHM3Action m_eCurrentAction;
    ZGEOM *m_pCurrentActionObject; // 0x010
    ZAction *m_pCurrentZAction; // 0x014
    ZItem *m_pRightHandItem; // 0x018
    ZItem *m_pLeftHandItem; // 0x01c
    ZItem *m_pCombineItem1; // 0x020
    ZItem *m_pCombineItem2; // 0x024
    ZGEOM *m_pCombineMaster; // 0x028
    ZItemContainer *m_pItemContainer; // 0x02c
    ZItem *m_pPlaceRetrieveItem; // 0x030
    ZStackArray<61, zstring> m_LocalizedActionNames;
    REF m_rNearestFrontEnemy; // 0x314
    ZHM3Actor *m_pNearestFrontEnemy; // 0x318
    float m_fNearestEnemyAngle; // 0x31c
    float m_fNearestEnemyFaceHitmanAngle; // 0x320

    float GetNearestEnemyFaceHitmanAngle() const { return m_fNearestEnemyFaceHitmanAngle; }
};

#endif
