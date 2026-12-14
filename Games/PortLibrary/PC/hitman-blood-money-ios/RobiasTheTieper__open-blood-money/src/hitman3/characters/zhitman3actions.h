#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3ACTIONS_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3ACTIONS_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsextend/ziklnkobjactions.h"
class ZHitman3;
class ZHM3Actor;
class ZItem;
class ZHM3ItemContainer;
class ZGROUP;
class ZMatPosAnim;
class ZGEOM;
class ZItemContainer;
class ZItemTemplate;
class ZHM3Item;
class ZLNKWHANDS;
class ZIKHAND;
class ISerializerStream;
class ZHM3ItemWeapon;
class ZHM3ItemTemplateWeapon;
#include "engine/animation/animation.h"
#include "engine/eventsbase/action.h"
using Animation::ActiveAnimation;
using Animation::Header;
#include "engine/geomsextend/zlnkwhandsactions.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/system/actions_new.h"
#include "hitman3/characters/picklockrequest.h"

typedef Animation::ActiveAnimation::ECallType ECallType;

namespace MetaKey {
enum Value {
    PICKUP = 0,
    START = 1,
    END = 2,
    STARTRIGIDBODY = 3,
    ENDRIGIDBODY = 4,
    CONTACT = 5,
    JUMP_CONTACT = 6,
    CAMERA_ON = 7,
    CAMERA_OFF = 8,
    SOUNDSTART = 9,
    SOUNDEND = 10,
    WEAPONCLIPHIDE = 11,
    WEAPONCLIPSHOW = 12,
    WEAPONCLIPRELEASE = 13,
    ALIGNEND = 14,
    IMPACT_BLOOD_CLOUD = 15,
    LEFT_HAND = 16,
    RIGHT_HAND = 17,
    PUT_DOWN = 18,
    SHOOT_START = 19,
    AUDIOEVENT = 400,
    CLIPIN = 500,
    CLIPOUT = 501,
    RELOAD = 502,
    STRING = 1024,
    LEFTLEGUPPOSE = 2000,
    RIGHTLEGUPPOSE = 2001,
    QUICKSTARTAT = 2002
};
}

class ZItemWeapon;
class ZHM3HmAs;
class ZHM3ClothBundle;

enum EStrangleStates {
    eTighten = 0,
    eStrangulate = 1,
    eMiss = 2,
    eSafeStrangle = 3,
    eChairStrangle = 4
};

enum EState {
    eInfectActor = 0,
    eInfectItem = 1,
    eInfectUnconsciousActor = 2
};

enum HitmanActionId {
    HITMANACTION_ChangeClothesFromBundle = 0x10000001,
    HITMANACTION_CloseCombatSword = 0x10000006,
    HITMANACTION_ChangeClothesFromBody = 0x10000002,
    HITMANACTION_PushActor = 0x10000003,
    HITMANACTION_ThrowItem = 0x10000004,
    HITMANACTION_PickLock = 0x10000005,
    HITMANACTION_Strangulate = 0x10000007,
    HITMANACTION_Syringe = 0x10000007,
    HITMANACTION_DropDeadBody = 0x10000009,
    HITMANACTION_HumanShield = 0x1000000a,
    HITMANACTION_BalconyJump = 0x1000001b,
    HITMANACTION_SedateCIAAgent = 0x1000001d,
    HITMANACTION_CloseCombatPickAxe = 0x10000015,
    HITMANACTION_CloseCombatFireExtinguisher = 0x10000016,
    HITMANACTION_CloseCombatBaseballBat = 0x10000017,
    HITMANACTION_CloseCombatPitchfork = 0x10000018,
    HITMANACTION_CloseCombatShovel = 0x10000040,
    HITMANACTION_CloseCombatStungun = 0x1000002b,
    HITMANACTION_CloseCombatHammer = 0x10000029,
    HITMANACTION_CloseCombatScrewdriver = 0x1000002f,
    HITMANACTION_CloseCombatKnife = 0x10000010,
    HITMANACTION_CloseCombatHedgeCutter = 0x10000011,
    HITMANACTION_CloseCombatCaneSword = 0x10000045,
    HITMANACTION_PutDownSuitcase = 0x10000022,
    HITMANACTION_ReviveCIAAgent = 0x10000023,
    HITMANACTION_BreakUtilBox = 0x10000027,
    HITMANACTION_PickupSuitcase = 0x10000038,
    HITMANACTION_Phoning = 0x10000039,
    HITMANACTION_PutDownBurgers = 0x10000042,
    HITMANACTION_Suitcase = 0x1000000c,
    HITMANACTION_HideWeapon = 0x1000000d,
    HITMANACTION_HumanShieldRelease = 0x10000012,
    HITMANACTION_DropWeight = 0x10000025,
    HITMANACTION_PlayAnim = 0x10000028,
    HITMANACTION_CloseCombatStunTarget = 0x10000030,
    HITMANACTION_CloseCombatDisarmTarget = 0x10000031,
    HITMANACTION_StartDragBody = 0x10000033,
    HITMANACTION_UsePhone = 0x10000034,
    HITMANACTION_PutDownBox = 0x1000003b,
    HITMANACTION_BoxFromElevator = 0x1000003c,
    HITMANACTION_BoxToElevator = 0x1000003d,
    HITMANACTION_PickupBurgers = 0x10000041,
    HITMANACTION_KnockOnDoor = 0x10000043,
    HITMANACTION_DestroyDualWeapons = 0x10000037,
    HITMANACTION_PoisonBottle = 0x10000046,
    HITMANACTION_PourFluidOverDevice = 0x1000002e,
    HITMANACTION_StealTape = 0x1000003f,
    HITMANACTION_UnlockDoor = 0x1000002a,
    HITMANACTION_PlaceItemToPos = 0x10000026,
    HITMANACTION_PickupBox = 0x1000003a,
    HITMANACTION_UseKeyCard = 0x1000000f,
    HITMANACTION_PlaceItem = 0x1000001e,
    HITMANACTION_PlaceItemAlt = 0x1000001f,
    HITMANACTION_RetrieveItem = 0x10000020,
    HITMANACTION_RetrieveItemAlt = 0x10000021,
    HITMANACTION_UseComputer = 0x10000036,
    HITMANACTION_Reserved0E = 0x1000000e,
    HITMANACTION_ClimbHatch = 0x10000014,
    HITMANACTION_PackUnpackSuitcase = 0x1000001a,
    HITMANACTION_PlaceBomb = 0x1000001c,
    HITMANACTION_UseSwitch = 0x10000024,
    HITMANACTION_StartStrangleInElev = 0x10000032,
    HITMANACTION_OpenGas = 0x10000035,
    HITMANACTION_DieIngame = 0x1000003e,
    HITMANACTION_PackUnpackRifle = 0x10000044
};

class ZHitmanActionToolFuncs {
public:
    static ZMessageResolver m_msgProjectileHit;
};

class ZHitmanAction : public ZLnkAction {
public:
    virtual ~ZHitmanAction() {}
    virtual void AddCallBack(float fFrame, ECallType eCallType);
    virtual void AddCallBack(MetaKey::Value eMetaKeyValue, ECallType eCallType);
    virtual void AddCallBack(const char *pszMetaKeyString, ECallType eCallType);
    virtual void PlayAnim(Header *pAnim, float fStart, float fLength);
    const char *Name() const;
    int32 GetMetaKeyFrameNr(uint32 lValue, Header *pAnim, int32 *pEntryID);
protected:
    ZHitmanAction(const uint32 lActionId);
    ActiveAnimation *m_pBoneAnim; // 0x8
    ZHitman3 *m_pHitman; // 0xc
};

class ZHitmanActionChangeClothesFromBody : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionChangeClothesFromBody();
    ZHitmanActionChangeClothesFromBody(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
private:
    ZHitman3 *m_pHitman; // 0x10
    ZHM3Actor *m_pActor; // 0x14
    Header *m_pAnimTakeSuit; // 0x18
    ZHM3HmAs *m_pSuitGeom; // 0x1c
    int32 m_nCounter; // 0x20
    ActiveAnimation *m_pBoneAnim; // 0x24
};

class ZHitmanActionChangeClothesFromBundle : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionChangeClothesFromBundle();
    ZHitmanActionChangeClothesFromBundle(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
private:
    ZHitman3 *m_pHitman; // 0x10
    Header *m_pAnimChangeClothes; // 0x14
    ZHM3ClothBundle *m_pClothBundle; // 0x18
    ZHM3HmAs *m_pSuitGeom; // 0x1c
    int32 m_nCounter; // 0x20
    ActiveAnimation *m_pBoneAnim; // 0x24
};

class ZHitmanActionPushActor : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionPushActor();
    ZHitmanActionPushActor(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool CallBack();
    const char *Name() const;
private:
    ZHM3Actor *m_pActor; // 0x10
    Header *m_pAnimPushActor; // 0x14
    bool m_bPushHumanShieldTarget; // 0x18
    unsigned char unknown_019[0x3];
    float m_fBlend; // 0x1c
};

class ZHitmanActionThrowItem : public ZHitmanAction {
public:
    virtual ~ZHitmanActionThrowItem();
    ZHitmanActionThrowItem(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    virtual void ReleaseItem(float fForce);
    bool CheckForColi();
    bool CheckForColiInElevator();
    const char *Name() const;
    void SetThrowAnims(Header *pAnimThrow, Header *pAnimThrowDown, Header *pAnimThrowTighten) {
        m_pAnimThrow = pAnimThrow;
        m_pAnimThrowDown = pAnimThrowDown;
        m_pAnimThrowTighten = pAnimThrowTighten;
    }
    void SetLeftHandThrow(bool bOnOff) { m_bLeftHandThrow = bOnOff; }
    bool IsThrowing() const { return m_bThrowing; }
private:
    ZHitman3 *m_pHitman; // 0x10
    ZItem *m_pItem; // 0x14
    Header *m_pAnim; // 0x18
    Header *m_pAnimThrow; // 0x1c
    Header *m_pAnimThrowDown; // 0x20
    Header *m_pAnimThrowTighten; // 0x24
    uint32 m_iNrFrames; // 0x28
    float m_fAnimPrc; // 0x2c
    float m_fThrowReleaseCheckPrc; // 0x30
    float m_fThrowReleasePrc; // 0x34
    float m_fTimeThrowStart; // 0x38
    float m_fTimeThrowEnd; // 0x3c
    float m_fTimeThrow; // 0x40
    bool m_bThrowing; // 0x44
    bool m_bThrown; // 0x45
    bool m_bLeftHandThrow; // 0x46
    bool m_bThrowCheckedForColi; // 0x47
    float m_fForce; // 0x48
    M33 m_LastItemRot; // 0x4c
    bool m_bItemSlippedInElevator; // 0x70
    unsigned char unknown_071[0x3];
};

class ZHitmanActionPickLock : public ZHitmanAction {
    friend class ZHitman3;
public:
    enum EPickLockStatus {
        eStart = 0,
        eLoop = 1,
        eEnd = 2
    };

    virtual ~ZHitmanActionPickLock();
    ZHitmanActionPickLock(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool RequestPickLock();
    void PickLockInitialMatPos(ZGEOM *pTarget, float *mMat, float *vPos);
private:
    ZHitman3 *m_pHitman; // 0x10
    Header *m_pAnim; // 0x14
    Header *m_pAnimPickLock; // 0x18
    Header *m_pAnimPickLockEnd; // 0x1c
    Header *m_pAnimPickLockStart; // 0x20
    ZGEOM *m_pDoor; // 0x24
    ZItem *m_pSuitcase; // 0x28
    EPickLockStatus m_eStatus; // 0x2c
    ZMSG m_msgPickLockRequest; // 0x30
    ZMSG m_msgPickLockInfoRequest; // 0x32
    bool m_bPickLockInitialPosReached; // 0x34
    unsigned char unknown_035[0x3];
    TIMETYPE m_fTimePickLockStartLoop; // 0x38
};

class ZHitmanActionStrangulate : public ZLnkAction {
public:
    virtual ~ZHitmanActionStrangulate();
    ZHitmanActionStrangulate(ZHitman3 *pHitman, ZItemTemplate *pWeaponTemplate);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool UseHighStrangle();
    bool TargetInFront();
    void SetTarget(ZHM3Actor *pTarget) { m_pTarget = pTarget; }
    void SetAnimStrangulate(Header *pAnim) { m_pAnimStrangulate = pAnim; }
    void SetAnimTighten(Header *pAnim) { m_pAnimStrangulateTighten = pAnim; }
    void SetAnimTightenCrouch(Header *pAnim) { m_pAnimStrangulateTightenCrouch = pAnim; }
    void SetAnimMiss(Header *pAnim) { m_pAnimStrangulateMiss = pAnim; }
private:
    ZHitman3 *m_pHitman; // 0x8
    ZItemTemplate *m_pWeaponTemplate; // 0xc
    ZHM3Actor *m_pTarget; // 0x10
    Header *m_pAnimStrangulate; // 0x14
    Header *m_pAnimStrangulateTighten; // 0x18
    Header *m_pAnimStrangulateTightenCrouch; // 0x1c
    Header *m_pAnimStrangulateMiss; // 0x20
    const char *m_szAnimStrangleVictim; // 0x24
    TIMETYPE m_ttTightenStart; // 0x28
    TIMETYPE m_ttAttackStart; // 0x2c
    int m_eState; // 0x30, EStrangleStates
    int32 m_iNumberFrames; // 0x34
    bool m_bDamageSend; // 0x38
    unsigned char unknown_039[0x3];
    V3 m_vOldPelvisPos; // 0x3c
};

class ZHitmanActionPlayAnim : public ZLnkAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionPlayAnim();
    ZHitmanActionPlayAnim(ZHitman3 *pHitman);
    virtual bool Execute();
    const char *Name() const;
    bool Update();
private:
    ZHitman3 *m_pHitman; // 0x8
    Header *m_pAnim; // 0xc
    int32 m_iNumberFrames; // 0x10
    TIMETYPE m_fTimeStart; // 0x14
    int32 m_nAnimFlags; // 0x18
};

class ZHitmanActionSyringe : public ZLnkAction {
public:
    virtual ~ZHitmanActionSyringe();
    ZHitmanActionSyringe(ZHitman3 *pHitman, ZHM3ItemWeapon *pWeapon, ZHM3Actor *pTarget);
    ZHitmanActionSyringe(ZHitman3 *pHitman, ZHM3ItemWeapon *pWeapon, ZHM3Item *pItem, float fDistY);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    void SnapHitmanToPos(float *vPos);
private:
    int m_eState; // 0x8, EState (eInfectActor, eInfectItem, eInfectUnconsciousActor)
    ZHitman3 *m_pHitman; // 0xc
    ZHM3ItemWeapon *m_pWeapon; // 0x10
    Header *m_pAnimHit; // 0x14
    ZHM3Actor *m_pTarget; // 0x18
    TIMETYPE m_fTimeStart; // 0x1c
    ZHM3Item *m_pItem; // 0x20
    M33 m_mItemMat; // 0x24
    V3 m_vItemPos; // 0x48
    float m_fDistY; // 0x54
};

class ZHitmanActionDropDeadBody : public ZHitmanAction {
public:
    virtual ~ZHitmanActionDropDeadBody();
    ZHitmanActionDropDeadBody(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    virtual void PerformDrop();
    bool Update();
    const char *Name() const;
    bool CalcHMPos(float *m, float *p);
    void SetupPIP();
    void CalculateCameraPos(float *vNewPos);
    void SetTarget(ZHM3Actor *pTarget) { m_pTarget = pTarget; }
    void SetContainer(ZGROUP *pContainer) { m_pContainer = pContainer; }
    void SetAnim(Header *pAnim) { m_pAnim = pAnim; }
    void SetType(int32 iType) { m_iType = iType; }
private:
    ZHM3Actor *m_pTarget; // 0x10
    ZGROUP *m_pContainer; // 0x14
    Header *m_pAnim; // 0x18
    int32 m_iType; // 0x1c
    ZHitman3 *m_pHitman; // 0x20
    int m_iPhase; // 0x24
    M33 m_mMatrix; // 0x28
    V3 m_vVector; // 0x4c
};

class ZHitmanActionGetItem : public ZActionGetItem {
public:
    virtual ~ZHitmanActionGetItem();
    ZHitmanActionGetItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimGetItem, Header *pAnimGetWeapon, bool bMirrorLHandAnims);
    virtual bool CallBack();
    virtual bool SupportsLoadSave() const;
    const char *Name() const;
    void LoadSave(ISerializerStream &stream, bool saving);
};

class ZHitmanActionPutItem : public ZActionPutItem {
public:
    virtual ~ZHitmanActionPutItem();
    ZHitmanActionPutItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimPutItem, Header *pAnimPutWeapon, bool bMirrorLHandAnims);
    virtual bool CallBack();
    virtual bool SupportsLoadSave() const;
    const char *Name() const;
    void LoadSave(ISerializerStream &stream, bool saving);
};

class ZHitmanActionPickupItem : public ZActionPickupItem {
public:
    virtual ~ZHitmanActionPickupItem();
    ZHitmanActionPickupItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimPickupItem);
    virtual bool CallBack();
    virtual bool SupportsLoadSave() const;
    const char *Name() const;
    void LoadSave(ISerializerStream &stream, bool saving);
};

class ZHitmanActionDropItem : public ZActionDropItem {
public:
    virtual ~ZHitmanActionDropItem();
    ZHitmanActionDropItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimDropItem);
    virtual bool CallBack();
    virtual bool SupportsLoadSave() const;
    const char *Name() const;
    void LoadSave(ISerializerStream &stream, bool saving);
};

class ZHitmanActionSwapItems : public ZActionSwapItems {
public:
    virtual ~ZHitmanActionSwapItems();
    ZHitmanActionSwapItems(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pRHand, ZIKHAND *pLHand, Header *pAnimSwapItems);
    virtual bool CallBack();
    virtual bool SupportsLoadSave() const;
    const char *Name() const;
    void LoadSave(ISerializerStream &stream, bool saving);
};

class ZHitmanActionReloadItem : public ZActionReloadItem {
public:
    virtual ~ZHitmanActionReloadItem();
    ZHitmanActionReloadItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand, Header *pAnimReload, bool bMirror);
    virtual void Terminate();
    virtual bool SupportsLoadSave() const;
    const char *Name() const;
    void LoadSave(ISerializerStream &stream, bool saving);
};

class ZHitmanActionDestroyDualWeapons : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionDestroyDualWeapons();
    ZHitmanActionDestroyDualWeapons(ZHitman3 *pHitman);
    const char *Name() const;
    bool Execute();
private:
    ZHM3ItemTemplateWeapon *m_pWeaponTemplate; // 0x10
    ZHitman3 *m_pHitman; // 0x14
    bool m_bLeftOnly; // 0x18
    unsigned char unknown_019[0x3];
};

class ZHitmanActionHumanShield : public ZLnkAction {
public:
    virtual ~ZHitmanActionHumanShield();
    ZHitmanActionHumanShield(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    const char *Name() const;
    void Terminate();
    void SnapTargetToPos();
    void SetTarget(ZHM3Actor *pTarget) { m_pTarget = pTarget; }
    void SetAnim(Animation::Header *pAnim) { m_pAnim = pAnim; }
private:
    ZHM3Actor *m_pTarget; // 0x8
    Animation::Header *m_pAnim; // 0xc
    ZHitman3 *m_pHitman; // 0x10
};

typedef char check_zhitmanactionhumanshield_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionHumanShield) == 0x14)) ? 1 : -1];

class ZHitmanActionHumanShieldRelease : public ZLnkAction {
public:
    virtual ~ZHitmanActionHumanShieldRelease();
    ZHitmanActionHumanShieldRelease(ZHitman3 *pHitman);
    void SetAnim(Header *pAnim) { m_pAnim = pAnim; }
    virtual bool Execute();
    virtual void Terminate();
    bool CallBack();
    void SetVictimUnconscious();
    const char *Name() const;
private:
    Header *m_pAnim; // 0x8
    ZHitman3 *m_pHitman; // 0xc
    ZHM3Actor *m_pTarget; // 0x10
    bool m_bUnconsciousTarget; // 0x14
    unsigned char unknown_015[0x3];
};

class ZHitmanActionSuitcase : public ZLnkAction {
public:
    virtual ~ZHitmanActionSuitcase();
    ZHitmanActionSuitcase(ZHitman3 *pHitman, ZItem *pItem, Header *pAnim, bool bRetrieve);
    virtual bool Execute();
    virtual bool CallBack();
    const char *Name() const;
private:
    ZHitman3 *m_pHitman; // 0x8
    ZItem *m_pItem; // 0xc
    Header *m_pAnim; // 0x10
    bool m_bRetrieve; // 0x14
    unsigned char unknown_015[0x3];
};

class ZHitmanActionHideWeapon : public ZLnkAction {
public:
    virtual ~ZHitmanActionHideWeapon();
    ZHitmanActionHideWeapon(ZHitman3 *pHitman);
    void SetItemContainer(ZItemContainer *pItemContainer) { m_pItemContainer = pItemContainer; }
    void SetItem(ZItem *pItem) { m_pItemHide = pItem; }
    void SetAnim(Header *pAnim) { m_pAnim = pAnim; }
    virtual bool Execute();
    virtual bool CallBack();
    const char *Name() const;
private:
    ZHitman3 *m_pHitman; // 0x8
    ZItemContainer *m_pItemContainer; // 0xc
    ZItem *m_pItemHide; // 0x10
    Header *m_pAnim; // 0x14
};

class ZHitmanActionChamberItem : public ZLnkAction {
public:
    virtual ~ZHitmanActionChamberItem();
    ZHitmanActionChamberItem(const uint32 lActionId, ZLNKWHANDS *pActor, ZIKHAND *pHand);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool SupportsLoadSave() const;
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    virtual void ChamberWeapon(ZItemWeapon *pWeapon);
    const char *Name() const;
private:
    ZLNKWHANDS *m_pActor; // 0x8
    ZIKHAND *m_pHand; // 0xc
    ZHM3ItemWeapon *m_pWeapon; // 0x10
    ActiveAnimation *m_pBoneAnim; // 0x14
};

class ZHitmanActionUseKeyCard : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionUseKeyCard();
    ZHitmanActionUseKeyCard(const uint32 lActionId, ZLNKWHANDS *pActor);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    bool CalculateDestPosAndOrientation(float *m0, float *v0);
private:
    ZGEOM *m_pKeyCardReader; // 0x10
    ZItem *m_pKeyCard; // 0x14
    Header *m_pAnimUseKeyCard; // 0x18
    int m_nCounter; // 0x1c
    bool m_bValid; // 0x20
    unsigned char unknown_021[0x3];
    float m_fAnimPrc; // 0x24
};

class ZHitmanActionPackUnpackSuitcase : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionPackUnpackSuitcase();
    ZHitmanActionPackUnpackSuitcase(const uint32 iActionId);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    bool CallBack();
    bool HandlePack(int32 iCount);
    bool HandleUnpack(int32 iCount);
    const char *Name() const;
    void SetupCamera();
    void PlaceCutsequence();
    void PackSniper();
    void PlaceSuitcaseOnGround();
    void DetachSuitcase();
    void SetInitialCrouching(bool bOnOff) { m_bInitialCrouch = bOnOff; }
private:
    ZHitman3 *m_pHitman; // 0x10
    ZHM3ItemContainer *m_pSuitcase; // 0x14
    ZHM3ItemWeapon *m_pWeapon; // 0x18
    Header *m_pAnim; // 0x1c
    bool m_bPackSuitcase; // 0x20
    unsigned char unknown_021[0x3];
    ActiveAnimation *m_pBoneAnim; // 0x24
    int32 m_iCount; // 0x28
    bool m_bInitialCrouch; // 0x2c
    unsigned char unknown_02d[0x3];
    ZGROUP *m_pCutsequence; // 0x30
    ZGEOM *m_pCamera01; // 0x34
    ZGEOM *m_pCamera02; // 0x38
    ZGEOM *m_pCamera03; // 0x3c
    ZGEOM *m_pCameraFocus01; // 0x40
    ZGEOM *m_pCameraFocus02; // 0x44
    ZGEOM *m_pCameraFocus03; // 0x48
};

class ZHitmanActionUseSwitch : public ZHitmanAction {
public:
    virtual ~ZHitmanActionUseSwitch();
    ZHitmanActionUseSwitch(const uint32 lActionId, ZLNKWHANDS *pActor);
    virtual bool Execute();
    virtual bool CallBack();
    const char *Name() const;
    bool CalculateDestPosAndOrientation(float *m0, float *v0);
    void SetMirrorAnim(bool bMirror) { m_bMirrorAnim = bMirror; }
    void SetSendCommandToSwitch(bool bSend) { m_bSendCommandToSwitch = bSend; }
    void SetAnim(Header *pAnim) { m_pAnimUseSwitch = pAnim; }
    void SetSwitch(ZGEOM *pSwitch) { m_pSwitch = pSwitch; }
    void SetDist(float fDist) { m_fDist = fDist; }
    void SetOffsetX(float fOffsetX) { m_fOffsetX = fOffsetX; }
private:
    ZGEOM *m_pSwitch; // 0x10
    float m_fDist; // 0x14
    float m_fOffsetX; // 0x18
    bool m_bMirrorAnim; // 0x1c
    bool m_bSendCommandToSwitch; // 0x1d
    unsigned char unknown_01e[0x2];
    ZHitman3 *m_pHitman; // 0x20
    Header *m_pAnimUseSwitch; // 0x24
    int m_nCounter; // 0x28
};

class ZHitmanPickupSuitcase : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanPickupSuitcase();
    ZHitmanPickupSuitcase(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void SetSuitcase(ZItem *pSuitcase);
private:
    Header *m_pAnimLeft; // 0x10
    Header *m_pAnimRight; // 0x14
    ZItem *m_pSuitcase; // 0x18
    int m_nCounter; // 0x1c
};

class ZHitmanPutDownSuitcase : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanPutDownSuitcase();
    ZHitmanPutDownSuitcase(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
private:
    Header *m_pAnim; // 0x10
    ZItem *m_pSuitcase; // 0x14
    int m_nCounter; // 0x18
};

class ZHitmanDropWeight : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanDropWeight();
    ZHitmanDropWeight(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    const char *Name() const;
    void Terminate();
    void CalcHitmanPosAndOrientation(float *m, float *v);
private:
    Header *m_pAnim; // 0x10
    ZHM3Actor *m_pActor; // 0x14
    ZItem *m_pWeight; // 0x18
    int32 m_nCounter; // 0x1c
};

class ZHitmanActionPlaceItemToPos : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionPlaceItemToPos();
    ZHitmanActionPlaceItemToPos(const uint32 lActionId);
    void SnapHitmanToPos(float *vPos);
    void SetItem(ZItem *pItem) { m_pItem = pItem; }
    void SetDestinationMatPos(float *mMat, float *vPos) {
        mcpy(m_destMat, mMat);
        v3copy(m_destPos, vPos);
        m_bDestMatPosSet = true;
    }
    void SetPickupable(bool bPickupable) { m_bPickupable = bPickupable; }
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
private:
    ZItem *m_pItem; // 0x10
    ZGEOM *m_pDestinationGeom; // 0x14
    float m_fCallBackFrame; // 0x18
    M33 m_destMat; // 0x1c
    V3 m_destPos; // 0x40
    bool m_bDestMatPosSet; // 0x4c
    unsigned char unknown_04d[0x3];
    Header *m_pAnim; // 0x50
    bool m_bPickupable; // 0x54
    unsigned char unknown_055[0x3];
    EActionType m_eCallbackType; // 0x58
    ZGEOM *m_pCallbackGeom; // 0x5c
};

class ZHitmanBreakUtilBox : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanBreakUtilBox();
    ZHitmanBreakUtilBox(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
    void CalcHitmanPosAndOrientation(float *m0, float *v0);
private:
    Header *m_pAnim; // 0x10
    ZGEOM *m_pUtilBox; // 0x14
    int32 m_nCounter; // 0x18
    ZMatPosAnim *m_pMatPosAnim; // 0x1c
    ZGEOM *m_pLid; // 0x20
    bool m_bAntennaBox; // 0x24
    unsigned char unknown_025[0x3];
};

struct sActionData {
    bool m_bCanUnlock : 1;
    uint8 m_nCounter : 7;
};

class ZHitmanUnlockDoor : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanUnlockDoor();
    ZHitmanUnlockDoor(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
    void CalcHitmanPosAndOrientation(float *m, float *v);
private:
    Header *m_pAnim; // 0x10
    ZGEOM *m_pDoor; // 0x14
    sActionData m_ActionData; // 0x18
    unsigned char unknown_019[0x3];
};

class ZHitmanActionCloseCombatStunTarget : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionCloseCombatStunTarget();
    ZHitmanActionCloseCombatStunTarget(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
private:
    ZHM3Actor *m_pTarget; // 0x10
    Header *m_pAnimHitman; // 0x14
    Header *m_pAnimTarget; // 0x18
    ZHitman3 *m_pHitman; // 0x1c
    ZItem *m_pWeapon; // 0x20
    const char *m_szAnimPostStun; // 0x24
    bool m_bFirstFrame; // 0x28
    unsigned char unknown_029[0x3];
};

class ZHitmanActionCloseCombatDisarmTarget : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionCloseCombatDisarmTarget();
    ZHitmanActionCloseCombatDisarmTarget(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool DisarmTarget();
private:
    ZHM3Actor *m_pTarget; // 0x10
    Header *m_pAnimHitman; // 0x14
    Header *m_pAnimTarget; // 0x18
    Header *m_pAnimFastHitman; // 0x1c
    ZHitman3 *m_pHitman; // 0x20
    const char *m_szAnimPostStun; // 0x24
    bool m_bFirstFrame; // 0x28
    bool m_bDisarmed; // 0x29
    unsigned char unknown_02a[0x2];
    float m_fDisarmPrc; // 0x2c
    bool m_bFastDisarm; // 0x30
    unsigned char unknown_031[0x3];
    float m_fFastAnimPrc; // 0x34
    bool m_bSetBackEnableUBHoldAnimOnTarget; // 0x38
    unsigned char unknown_039[0x3];
};

class ZHitmanActionStartDragBody : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionStartDragBody();
    ZHitmanActionStartDragBody(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual bool CallBack();
    const char *Name() const;
private:
    ZHM3Actor *m_pTarget; // 0x10
    Header *m_pAnim; // 0x14
    ZHitman3 *m_pHitman; // 0x18
};

class ZHitmanPhoning : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanPhoning();
    ZHitmanPhoning(const uint32 lActionId);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    bool StartDialog(int nSeqId);
private:
    Header *m_pAnim; // 0x10
    ZItem *m_pPhone; // 0x14
    ZItem *m_pLHItem; // 0x18
    ZItem *m_pRHItem; // 0x1c
    char *m_pTalkSequence[5]; // 0x20
    uint8 m_nCounter; // 0x34
    unsigned char unknown_035[0x3];
    float m_fTS; // 0x38
};

class ZHitmanPickupBox : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanPickupBox();
    ZHitmanPickupBox(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void SetBox(ZItem *pBox);
    void CalcHitmanPosAndOrientation(float *m0, float *v0);
private:
    Header *m_pAnim; // 0x10
    ZItem *m_pBox; // 0x14
};

class ZHitmanPutDownBox : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanPutDownBox();
    ZHitmanPutDownBox(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
private:
    Header *m_pAnim; // 0x10
    ZItem *m_pBox; // 0x14
};

class ZHitmanBoxFromElevator : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanBoxFromElevator();
    ZHitmanBoxFromElevator(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void SetBox(ZItem *pBox);
    void CalcHitmanPosAndOrientation(float *m0, float *v0);
private:
    Header *m_pAnim; // 0x10
    ZItem *m_pBox; // 0x14
    ZGROUP *m_pElevator; // 0x18
};

class ZHitmanBoxToElevator : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanBoxToElevator();
    ZHitmanBoxToElevator(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void CalcHitmanPosAndOrientation(float *m0, float *v0);
private:
    Header *m_pAnim; // 0x10
    ZItem *m_pBox; // 0x14
    ZGROUP *m_pElevator; // 0x18
};

class ZHitmanActionPackUnpackRifle : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionPackUnpackRifle();
    ZHitmanActionPackUnpackRifle(const uint32 iActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void SetupCamera();
    void PlaceSuitcaseOnGround();
    void PlaceCutsequence();
    void SetInitialCrouching(bool bOnOff) { m_bInitialCrouch = bOnOff; }
private:
    ZHitman3 *m_pHitman; // 0x10
    ZHM3ItemContainer *m_pSuitcase; // 0x14
    ZHM3ItemWeapon *m_pWeapon; // 0x18
    Header *m_pAnim; // 0x1c
    bool m_bPackSuitcase; // 0x20
    unsigned char unknown_021[0x3];
    ActiveAnimation *m_pBoneAnim; // 0x24
    int32 m_iCount; // 0x28
    bool m_bInitialCrouch; // 0x2c
    unsigned char unknown_02d[0x3];
    int m_nCounter; // 0x30
    ZGROUP *m_pCutsequence; // 0x34
    ZGEOM *m_pCamera01; // 0x38
    ZGEOM *m_pCamera02; // 0x3c
    ZGEOM *m_pCameraFocus01; // 0x40
    ZGEOM *m_pCameraFocus02; // 0x44
};

class ZHitmanActionStealTape : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionStealTape();
    ZHitmanActionStealTape(const uint32 lActionId);
    virtual bool Execute();
    virtual void Terminate();
    bool AnimEnd(ActiveAnimation *pBoneAnim);
private:
    ZGEOM *m_pVCR; // 0x10
    Header *m_pAnim; // 0x14
};

class ZHitmanPickupBurgers : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanPickupBurgers();
    ZHitmanPickupBurgers(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void SetBurgers(ZItem *pBurgers);
    void CalcHitmanPosAndOrientation(float *m0, float *v0);
private:
    Header *m_pAnim; // 0x10
    ZItem *m_pBurgers; // 0x14
};

class ZHitmanPutDownBurgers : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanPutDownBurgers();
    ZHitmanPutDownBurgers(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void CalcHitmanPosAndOrientation(float *m0, float *v0);
private:
    Header *m_pAnim; // 0x10
    ZItem *m_pBurgers; // 0x14
    ZGEOM *m_pBuffet; // 0x18
    float m_fOldMovePool; // 0x1c
};

typedef char check_zhitmanactionstrangulate_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionStrangulate) == 0x48)) ? 1 : -1];
typedef char check_zhitmanactionplayanim_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionPlayAnim) == 0x1c)) ? 1 : -1];
typedef char check_zhitmanactionsyringe_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionSyringe) == 0x58)) ? 1 : -1];
typedef char check_zhitmanactiondropdeadbody_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionDropDeadBody) == 0x58)) ? 1 : -1];
typedef char check_zhitmanactiongetitem_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionGetItem) == 0x24)) ? 1 : -1];
typedef char check_zhitmanactionputitem_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionPutItem) == 0x24)) ? 1 : -1];
typedef char check_zhitmanactionpickupitem_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionPickupItem) == 0x18)) ? 1 : -1];
typedef char check_zhitmanactiondropitem_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionDropItem) == 0x14)) ? 1 : -1];
typedef char check_zhitmanactionswapitems_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionSwapItems) == 0x18)) ? 1 : -1];
typedef char check_zhitmanactionreloaditem_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionReloadItem) == 0x44)) ? 1 : -1];
typedef char check_zhitmanactiondestroydualweapons_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionDestroyDualWeapons) == 0x1c)) ? 1 : -1];
typedef char check_zhitmanactionhumanshield_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionHumanShield) == 0x14)) ? 1 : -1];
typedef char check_zhitmanactionhumanshieldrelease_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionHumanShieldRelease) == 0x18)) ? 1 : -1];
typedef char check_zhitmanactionsuitcase_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionSuitcase) == 0x18)) ? 1 : -1];
typedef char check_zhitmanactionhideweapon_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionHideWeapon) == 0x18)) ? 1 : -1];
typedef char check_zhitmanactionchamberitem_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionChamberItem) == 0x18)) ? 1 : -1];
typedef char check_zhitmanactionusekeycard_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionUseKeyCard) == 0x28)) ? 1 : -1];
typedef char check_zhitmanactionpackunpacksuitcase_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionPackUnpackSuitcase) == 0x4c)) ? 1 : -1];
typedef char check_zhitmanactionuseswitch_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionUseSwitch) == 0x2c)) ? 1 : -1];
typedef char check_zhitmanpickupsuitcase_size[(sizeof(void *) != 4 || (sizeof(ZHitmanPickupSuitcase) == 0x20)) ? 1 : -1];
typedef char check_zhitmanputdownsuitcase_size[(sizeof(void *) != 4 || (sizeof(ZHitmanPutDownSuitcase) == 0x1c)) ? 1 : -1];
typedef char check_zhitmandropweight_size[(sizeof(void *) != 4 || (sizeof(ZHitmanDropWeight) == 0x20)) ? 1 : -1];
typedef char check_zhitmanactionplaceitemtopos_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionPlaceItemToPos) == 0x60)) ? 1 : -1];
typedef char check_zhitmanbreakutilbox_size[(sizeof(void *) != 4 || (sizeof(ZHitmanBreakUtilBox) == 0x28)) ? 1 : -1];
typedef char check_zhitmanunlockdoor_size[(sizeof(void *) != 4 || (sizeof(ZHitmanUnlockDoor) == 0x1c)) ? 1 : -1];
typedef char check_zhitmanactionclosecombatstuntarget_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionCloseCombatStunTarget) == 0x2c)) ? 1 : -1];
typedef char check_zhitmanactionclosecombatdisarmtarget_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionCloseCombatDisarmTarget) == 0x3c)) ? 1 : -1];
typedef char check_zhitmanactionstartdragbody_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionStartDragBody) == 0x1c)) ? 1 : -1];
typedef char check_zhitmanphoning_size[(sizeof(void *) != 4 || (sizeof(ZHitmanPhoning) == 0x3c)) ? 1 : -1];
typedef char check_zhitmanpickupbox_size[(sizeof(void *) != 4 || (sizeof(ZHitmanPickupBox) == 0x18)) ? 1 : -1];
typedef char check_zhitmanputdownbox_size[(sizeof(void *) != 4 || (sizeof(ZHitmanPutDownBox) == 0x18)) ? 1 : -1];
typedef char check_zhitmanboxfromelevator_size[(sizeof(void *) != 4 || (sizeof(ZHitmanBoxFromElevator) == 0x1c)) ? 1 : -1];
typedef char check_zhitmanboxtoelevator_size[(sizeof(void *) != 4 || (sizeof(ZHitmanBoxToElevator) == 0x1c)) ? 1 : -1];
typedef char check_zhitmanactionpackunpackrifle_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionPackUnpackRifle) == 0x48)) ? 1 : -1];

typedef char check_zhitmanaction_size[(sizeof(void *) != 4 || (sizeof(ZHitmanAction) == 0x10)) ? 1 : -1];
typedef char check_zhitmanactionchangeclothesfrombody_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionChangeClothesFromBody) == 0x28)) ? 1 : -1];
typedef char check_zhitmanactionchangeclothesfrombundle_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionChangeClothesFromBundle) == 0x28)) ? 1 : -1];
typedef char check_zhitmanactionpushactor_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionPushActor) == 0x20)) ? 1 : -1];
typedef char check_zhitmanactionthrowitem_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionThrowItem) == 0x74)) ? 1 : -1];
typedef char check_zhitmanactionpicklock_size[(sizeof(void *) != 4 || (sizeof(ZHitmanActionPickLock) == 0x3c)) ? 1 : -1];

class ZHM3PlaceAction : public ZHitmanAction {
public:
    virtual ~ZHM3PlaceAction();
    ZHM3PlaceAction(const uint32 lActionId);
    void SetItem(ZItem *pItem) { m_pItem = pItem; }
    void SetItemContainer(ZItemContainer *pContainer) { m_pContainer = pContainer; }
    void SetPickupAnim(Header *pAnim) { m_pPickupAnim = pAnim; }
    void SetSwapAnim(Header *pAnim) { m_pSwapAnim = pAnim; }
    virtual bool Execute();
    bool CallBack();
    void InsertItem();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void Terminate();
    bool Update();
private:
    ZItem *m_pItem; // 0x10
    ZItemContainer *m_pContainer; // 0x14
    Header *m_pPickupAnim; // 0x18
    Header *m_pSwapAnim; // 0x1c
    bool m_bUseSwap; // 0x20
    unsigned char unknown_021[0x3];
};

class ZHM3RetrieveAction : public ZHitmanAction {
public:
    virtual ~ZHM3RetrieveAction();
    ZHM3RetrieveAction(const uint32 lActionId);
    void SetItem(ZItem *pItem) { m_pItem = pItem; }
    void SetItemContainer(ZItemContainer *pContainer) { m_pContainer = pContainer; }
    void SetPickupAnim(Header *pAnim) { m_pPickupAnim = pAnim; }
    void SetSwapAnim(Header *pAnim) { m_pSwapAnim = pAnim; }
    virtual bool Execute();
    bool CallBack();
    void RetrieveItem();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void Terminate();
    bool Update();
private:
    ZItem *m_pItem; // 0x10
    ZItemContainer *m_pContainer; // 0x14
    Header *m_pPickupAnim; // 0x18
    Header *m_pSwapAnim; // 0x1c
    bool m_bUseSwap; // 0x20
    unsigned char unknown_021[0x3];
};

#include "hitman3/characters/damagetype.h"

class ZHitmanActionCloseCombatHit;

typedef bool (ZHitmanActionCloseCombatHit::*HMACTIONIMPACTCALLBACK)(ZLNKWHANDS *pLnkWHands, const float *vFrom,
    const float *vTo, float t);

class ZHitmanActionCloseCombatHit : public ZHitmanAction {
public:
    virtual ~ZHitmanActionCloseCombatHit();
    ZHitmanActionCloseCombatHit(uint32 iActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    virtual void Terminate();
    virtual void SetTightenAnim(Header *pAnim);
    virtual void SetHitAnim(Header *pAnim);
    virtual void SetMissAnim(Header *pAnim);
    virtual void SetTightenAnim(Header *pAnim3rd, Header *pAnim1st);
    virtual void SetHitAnim(Header *pAnim3rd, Header *pAnim1st);
    virtual void SetMissAnim(Header *pAnim3rd, Header *pAnim1st);
    virtual EDamageType GetDamageType() const;
    virtual float GetBaseDamage() const;
    virtual void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const = 0;
    virtual bool IsNormalAttackEnabled() const;
    virtual bool IsMissAnimActive() const;
    virtual bool IsSpecialAttackSittinEnabled() const;
    virtual bool HandleSpecialAttack(ZHM3Actor *pActor);
    virtual void AdjustForStatus(float *vFrom, float *vTo, float *pSize);
    virtual float CalcImpactFrame() const = 0;
    virtual void PlayImpactSound(int32 lHitBodyPart, float fImpactFrame) const;
    virtual void OnReleaseChargeHit() const;
    virtual Header *GetChargeHitTightenAnim();
    virtual Header *GetChargeHitAnim();
    virtual Header *GetChargeHitMiss();
    virtual Header *GetChargeHitSpecialTightenAnim();
    virtual void ExecuteKillDamage();
    virtual void SnapTargetToPos(V3 &p1);
    virtual bool IsSpecialAttackAligned(ZHM3Actor *pEnemy);
    uint32 GetListOfActorsWithinBox(ZHM3Actor **pActorsListStart, ZHM3Actor **pActorsListEnd, const float *vBoxMatrix,
        const float *vBoxPosition, const float *vBoxSize, const ZLNKWHANDS *pThisActor) const;
    virtual float GetSpecialAttackAngle() const;
    virtual void DisplaySpecialAttackTighten();
    virtual ActiveAnimation *GetBoneAnimation();
    virtual void AdjustForStatus(ZHitman3 *pHitman, float *vFrom, float *vTo, float *pSize);
    bool IsHitmanTargetAligned(ZHM3Actor *pTarget, float fMaxAngle);
    bool CheckColiLineForSolidBackground(V3 &vFrom, V3 &vTo, ZGEOM *pTarget);
    bool IsAnimFileRegMale(ZHM3Actor *pActor);
    void CreatePanicInCrowd(float fRadius);
    bool ImpactCallBack(ZLNKWHANDS *pLnkWHands, const float *vFrom, const float *vTo, float t);
    ZHM3Actor *CheckEnemyImpact(const float *vFrom, const float *vTo, float fSize, HMACTIONIMPACTCALLBACK ImpactCallBack,
        const ZLNKWHANDS *pThisActor, int32 *lBodyPart);
    enum EStatus {
        eTighten = 0,
        eTightenSpecial = 1,
        eReleaseSpecial = 2,
        eHit = 3,
        eMiss = 4,
        eKill = 5,
        eFinishAnimation = 6
    };
protected:
    ZHitman3 *m_pHitman; // 0x10
    ZLNKWHANDS *m_pTarget; // 0x14
    float m_fFirstImpactTime; // 0x18
    float m_fAnimPrcSpecialTighten; // 0x1c
    float m_fSpecialTightenApexPrc; // 0x20
    TIMETYPE m_ttTightenStart; // 0x24
    Header *m_pAnimChargeHitTighten[2]; // 0x28
    Header *m_pAnimChargeHit[2]; // 0x30
    Header *m_pAnimChargeHitMiss[2]; // 0x38
    int32 m_iAction; // 0x40
    int32 m_iNumberFrames; // 0x44
    ActiveAnimation *m_pBoneAnim; // 0x48
    bool m_bHitTarget; // 0x4c
    bool m_bSpecialAttackActive; // 0x4d
    bool m_bSpecialAttackAligned; // 0x4e
    unsigned char unknown_04f[0x1];
    EStatus m_eStatus; // 0x50
    V3 m_vFrom; // 0x54
    V3 m_vTo; // 0x60
    V3 m_vImpactPoint; // 0x6c
    V3 m_vImpactNormal; // 0x78
    int32 m_lImpactBodyPart; // 0x84
    ZHM3ItemWeapon *m_pWeapon; // 0x88
    V3 m_vOldPelvisPos; // 0x8c
    REF m_rCrowd; // 0x98
};

class ZHitmanActionChargeHitKnife : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitKnife();
    ZHitmanActionChargeHitKnife(uint32 iActionId);
    virtual void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    virtual Header *GetChargeHitAnim();
    virtual Header *GetChargeHitMiss();
    virtual Header *GetChargeHitSpecialTightenAnim();
    bool IsSpecialAttackSittinEnabled() const;
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitHedgeCutter : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitHedgeCutter();
    ZHitmanActionChargeHitHedgeCutter(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    Header *GetChargeHitSpecialTightenAnim();
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
    bool IsMissAnimActive() const;
};

class ZHitmanActionChargeHitPickAxe : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitPickAxe();
    ZHitmanActionChargeHitPickAxe(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitFireExtinguisher : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitFireExtinguisher();
    ZHitmanActionChargeHitFireExtinguisher(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitBaseballBat : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitBaseballBat();
    ZHitmanActionChargeHitBaseballBat(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitPitchfork : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitPitchfork();
    ZHitmanActionChargeHitPitchfork(uint32 iActionId);
    virtual void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    virtual Header *GetChargeHitSpecialTightenAnim();
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitStungun : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitStungun();
    ZHitmanActionChargeHitStungun(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitHammer : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitHammer();
    ZHitmanActionChargeHitHammer(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitScrewdriver : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitScrewdriver();
    ZHitmanActionChargeHitScrewdriver(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    Header *GetChargeHitSpecialTightenAnim();
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitShovel : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitShovel();
    ZHitmanActionChargeHitShovel(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
};

class ZHitmanActionChargeHitCaneSword : public ZHitmanActionCloseCombatHit {
public:
    virtual ~ZHitmanActionChargeHitCaneSword();
    ZHitmanActionChargeHitCaneSword(uint32 iActionId);
    virtual bool HandleSpecialAttack(ZHM3Actor *pHitEnemy);
    void GetHitFromToSize(float *vFrom, float *vTo, float *pSize) const;
    float CalcImpactFrame() const;
};

class ZHitmanActionClimbHatch : public ZHitmanAction {
public:
    virtual ~ZHitmanActionClimbHatch();
    ZHitmanActionClimbHatch(const uint32 lActionId, ZLNKWHANDS *pActor, ZGEOM *pHatch);
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    void CalcHMOrientation(float *mHM);
    bool CallBack();
    void SetAnim(Header *pAnim) { m_pAnimClimbHatch = pAnim; }
private:
    ZGEOM *m_pHatch; // 0x10
    Header *m_pAnimClimbHatch; // 0x14
    V3 m_vCamOffset; // 0x18
    ZGEOM *m_pCameraGeom; // 0x24
    int8 m_iFrameCounter; // 0x28
    bool m_bPausedTillTermination; // 0x29
    unsigned char unknown_02a[0x2];
};

class ZHitmanActionBalconyJump : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionBalconyJump();
    ZHitmanActionBalconyJump(const uint32 lActionId);
    virtual bool Execute();
    virtual void Terminate();
    const char *Name() const;
    bool CallBack();
private:
    Header *m_pAnim; // 0x10
    ZHitman3 *m_pHitman; // 0x14
    ZGEOM *m_pStartPos; // 0x18
};

class ZHitmanActionPlaceBomb : public ZHitmanAction {
public:
    virtual ~ZHitmanActionPlaceBomb();
    ZHitmanActionPlaceBomb(const uint32 lActionId);
    virtual bool Execute();
    virtual bool CallBack();
    virtual void Terminate();
    void SetItem(ZItem *pItem) { m_pItem = pItem; }
    void SetAnim(Header *pAnim) { m_pAnim = pAnim; }
    void SetAnimDestGeom(ZGEOM *pAnimDestGeom) { m_pAnimDestGeom = pAnimDestGeom; }
    void SetRigGeom(ZGEOM *pRigGeom) { m_pRigGeom = pRigGeom; }
    void SetCallBackFrame(int iCallBackFrame) { m_iCallBackFrame = iCallBackFrame; }
    void SetPickupable(bool bPickupable) { m_bPickupable = bPickupable; }
    void SetMirror(bool bMirror) { m_bMirror = bMirror; }
private:
    ZItem *m_pItem; // 0x10
    Header *m_pAnim; // 0x14
    ZHitman3 *m_pHitman; // 0x18
    ZGEOM *m_pAnimDestGeom; // 0x1c
    ZGEOM *m_pRigGeom; // 0x20
    int m_iCallBackFrame; // 0x24
    bool m_bPickupable; // 0x28
    bool m_bMirror; // 0x29
    unsigned char unknown_02a[0x2];
};

class ZHitmanSedateCIAAgent : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanSedateCIAAgent();
    ZHitmanSedateCIAAgent(const uint32 lActionId);
    virtual bool Execute();
    virtual void Terminate();
    const char *Name() const;
    bool CallBack();
    void LookForSyringe();
    void CalcHitmanPosAndOrientation(float *m0, float *v0);
private:
    Header *m_pAnim; // 0x10
    ZHM3Actor *m_pActor; // 0x14
    ZItem *m_pSyringe; // 0x18
};

class ZHitmanReviveCIAAgent : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanReviveCIAAgent();
    ZHitmanReviveCIAAgent(const uint32 lActionId);
    virtual bool Execute();
    virtual void Terminate();
    const char *Name() const;
    bool CallBack();
    void LookForSyringe();
    void CalcHitmanPosAndOrientation(float *m, float *v);
private:
    Header *m_pAnim; // 0x10
    ZHM3Actor *m_pActor; // 0x14
    ZItem *m_pSyringe; // 0x18
};

class ZHitmanActionPourFluidOverDevice : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionPourFluidOverDevice();
    ZHitmanActionPourFluidOverDevice(const uint32 lActionId);
    virtual bool Execute();
    virtual void Terminate();
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    bool CallBack();
    void CalcHitmanPosAndOrientation(float *m, float *v);
private:
    Header *m_pAnim; // 0x10
    ZGEOM *m_pObject; // 0x14
    ZItem *m_pItem; // 0x18
};

class ZHitmanActionKnockOnDoor : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionKnockOnDoor();
    ZHitmanActionKnockOnDoor(const uint32 lActionId);
    virtual bool Execute();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    bool CallBack();
    void CalcHitmanPosAndOrientation(float *m, float *v);
private:
    Header *m_pAnim; // 0x10
    ZGEOM *m_pDoor; // 0x14
};

class ZHitmanStartStrangleInElev : public ZHitmanAction {
public:
    virtual ~ZHitmanStartStrangleInElev();
    ZHitmanStartStrangleInElev(const uint32 lActionId);
    void SetAnim(Header *pAnim) { m_pAnim = pAnim; }
    void SetTarget(ZHM3Actor *pTarget) { m_pTarget = pTarget; }
    void SetHatch(ZGEOM *pHatch) { m_pHatch = pHatch; }
    virtual bool Execute();
    virtual void Terminate();
    const char *Name() const;
    bool CallBack();
    void CalcHitmanPosAndOrientation(float *m, float *v);
    bool CheckColi(float *vFrom, float *vTo);
private:
    Header *m_pAnim; // 0x10
    ZHM3Actor *m_pTarget; // 0x14
    ZGEOM *m_pHatch; // 0x18
    ZItem *m_pDetachedLeftHandItem; // 0x1c
};

class ZHitmanUsePhone : public ZHitmanAction {
public:
    virtual ~ZHitmanUsePhone();
    ZHitmanUsePhone(ZHitman3 *pHitman);
    virtual bool Execute();
    virtual void Terminate();
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    bool CallBack();
private:
    ZItem *m_pItemPhone; // 0x10
    Header *m_pAnimUsePhone; // 0x14
    ZHM3Actor *m_pTarget; // 0x18
    int m_nCounter; // 0x1c
    ZHitman3 *m_pHitman; // 0x20
};

class ZHitmanOpenGas : public ZHitmanAction {
public:
    virtual ~ZHitmanOpenGas();
    ZHitmanOpenGas(const uint32 lActionId);
    void SetAnim(Header *pAnim) { m_pAnim = pAnim; }
    void SetTarget(ZHM3Actor *pTarget) { m_pTarget = pTarget; }
    void SetGasTank(ZGEOM *pGasTank) { m_pGasTank = pGasTank; }
    void SetMsg(ZMSG RelayMsg) { m_RelayMsg = RelayMsg; }
    void SetSoundObj(REF rSoundObj) { m_rSoundObj = rSoundObj; }
    void SetOpening(bool bOpening) { m_bOpening = bOpening; }
    virtual bool Execute();
    virtual void Terminate();
    const char *Name() const;
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    bool CallBack();
    void CalcHitmanPosAndOrientation(float *m, float *v);
private:
    Header *m_pAnim; // 0x10
    ZGEOM *m_pGasTank; // 0x14
    ZHM3Actor *m_pTarget; // 0x18
    ZMSG m_RelayMsg; // 0x1c
    unsigned char unknown_01e[0x2];
    REF m_rSoundObj; // 0x20
    bool m_bOpening; // 0x24
    unsigned char unknown_025[0x3];
};

class ZHitmanUseComputer : public ZHitmanAction {
public:
    virtual ~ZHitmanUseComputer();
    ZHitmanUseComputer(const uint32 lActionId);
    virtual bool Execute();
    virtual void Terminate();
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    bool CallBack();
    void CalcHitmanPosAndOrientation(float *m, float *v);
    Header *m_pAnim; // 0x10
    ZGEOM *m_pComputer; // 0x14
    bool m_bPlayFullAnim; // 0x18
private:
    unsigned char unknown_019[0x3];
};

class ZHitmanActionDieIngame : public ZHitmanAction {
public:
    virtual ~ZHitmanActionDieIngame();
    ZHitmanActionDieIngame(const uint32 lActionId, ZLNKWHANDS *pActor, Header *pAnim);
    void SetUseRagdoll(bool bUseRagdoll) { m_bUseRagdoll = bUseRagdoll; }
    virtual bool Execute();
    virtual bool Update();
    virtual void Terminate();
    void SetupCamera();
    void PlaceCutsequence();
private:
    ZLNKWHANDS *m_pActor; // 0x10
    Header *m_pAnim; // 0x14
    ZGROUP *m_pCutsequence; // 0x18
    ZGEOM *m_pCamera01; // 0x1c
    ZGEOM *m_pCamera02; // 0x20
    ZGEOM *m_pCameraFocus01; // 0x24
    ZGEOM *m_pCameraFocus02; // 0x28
    ActiveAnimation *m_pBoneAnim; // 0x2c
    uint32 m_iHitmanColiBits; // 0x30
    bool m_bUseRagdoll; // 0x34
    unsigned char unknown_035[0x3];
    float m_fLastFrame; // 0x38
    int32 m_iCount; // 0x3c
    float m_fStartTime; // 0x40
};

class ZHitmanActionPoisonBottle : public ZHitmanAction {
    friend class ZHitman3;
public:
    virtual ~ZHitmanActionPoisonBottle();
    ZHitmanActionPoisonBottle(const uint32 lActionId);
    virtual bool Execute();
    virtual void Terminate();
    bool AnimEnd(ActiveAnimation *pBoneAnim);
    bool CallBack();
    void CalcHitmanPosAndOrientation(float *m, float *v);
private:
    Header *m_pAnim; // 0x10
    ZGEOM *m_pObject; // 0x14
};

#endif
