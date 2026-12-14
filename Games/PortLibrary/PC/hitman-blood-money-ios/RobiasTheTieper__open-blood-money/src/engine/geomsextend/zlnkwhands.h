#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZLNKWHANDS_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZLNKWHANDS_H

#include "openblood/engine_types.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/audio/sounddefowner.h"
#include "engine/serializerlib/ext_zmsg.h"

struct REFTAB;
class ISerializerStream;
class ZItemWeapon;
class ZIKHAND;

// ZTARGET and ZIKHAND embed 32-bit engine objects whose header checks cast a
// null-object address to unsigned int, which the 64-bit native test build
// cannot evaluate, so the native build keeps padding where the target build
// uses the recovered members.
#if !defined(OPENBLOOD_HOST_TEST)
#include "engine/geomsextend/ziklnkobj.h"
#include "engine/geomsextend/zitem.h"

typedef void (ZIKLNKOBJ::*ZIKCALLBACK)();

struct SHandInfo {
    void LoadSave(ISerializerStream &stream, bool saving);

    REF m_rItem;                  // 0x50
    bool m_bIKItemEnabled;        // 0x54
    unsigned char unknown_055[3]; // 0x55, padding
};

typedef char check_shandinfo_size[(sizeof(void *) != 4 || (sizeof(SHandInfo) == 0x8)) ? 1 : -1];
typedef char check_shandinfo_align[(sizeof(void *) != 4 || (__alignof__(SHandInfo) == 4)) ? 1 : -1];

struct ZIKHANDLayoutCheck;

class ZIKHAND : public ZTARGET {
    friend struct ZIKHANDLayoutCheck;
    friend class ZLNKWHANDS;

public:
    ZIKHAND(uint32 lBoneId);
    virtual void LoadSave(ZIKLNKOBJ *pIkLnkObj, ISerializerStream &stream, bool saving);
    virtual REF AttachItem(ZIKLNKOBJ *pIkLnkObj, REF rItem);
    virtual void SlipItem(ZIKLNKOBJ *pIkLnkObj);
    virtual ZItem *GetItem() const;
    virtual ITEMHANDS GetItemType() const;
    virtual void Reset();
    virtual void SetTarget(ZIKLNKOBJ *pIkLnkObj, const float *m0, const float *p0, V1 fTime, ZIKCALLBACK CallBack);
    void PlaceItem(ZIKLNKOBJ *pIkLnkObj, ZItem *pItem);

private:
    SHandInfo m_HandInfo;          // 0x50
    uint32 m_lBoneId;              // 0x58
    V3 m_vItemOffset;              // 0x5c
    ZMSG m_msgInventorySetActive;  // 0x68
};

typedef char check_zikhand_size[(sizeof(void *) != 4 || (sizeof(ZIKHAND) == 0x6c)) ? 1 : -1];
typedef char check_zikhand_align[(sizeof(void *) != 4 || (__alignof__(ZIKHAND) == 4)) ? 1 : -1];

#define OPENBLOOD_ZIKHAND_OFFSET(member) ((unsigned int)&(((ZIKHAND *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZIKHANDLayoutCheck {
    typedef char check_zikhand_handinfo_offset[(OPENBLOOD_ZIKHAND_OFFSET(m_HandInfo) == 0x50) ? 1 : -1];
    typedef char check_zikhand_boneid_offset[(OPENBLOOD_ZIKHAND_OFFSET(m_lBoneId) == 0x58) ? 1 : -1];
    typedef char check_zikhand_itemoffset_offset[(OPENBLOOD_ZIKHAND_OFFSET(m_vItemOffset) == 0x5c) ? 1 : -1];
    typedef char check_zikhand_inventorymsg_offset[(OPENBLOOD_ZIKHAND_OFFSET(m_msgInventorySetActive) == 0x68) ? 1 : -1];
};
#endif
#undef OPENBLOOD_ZIKHAND_OFFSET

#endif

typedef Animation::ZBlendBone ZHandBlendBone __attribute__((aligned(4)));

typedef char check_zhandblendbone_layout[(sizeof(ZHandBlendBone) == 0x30 && __alignof__(ZHandBlendBone) == 4) ? 1 : -1];

struct ZLNKWHANDSLayoutCheck;

enum HANDSPICKUP {
    BP_NONE = 0,
    BP_LEFT = 1,
    BP_RIGHT = 2,
    BP_LEFTRIGHT = 3,
    BP_LEFT_HIDE = 4,
    BP_RIGHT_HIDE = 5,
    BP_RIGHT_SWAP = 6,
    BP_RIGHT_HIDE_NOUESOLD = 7
};

enum HANDPICKUP {
    HP_NONE = 0,
    HP_DROP = 1,
    HP_HIDE = 2
};

// Layout of ZLNKWHANDS from the HITMAN3.ELF STABS record (0x384 bytes, derived
// from ZCTRLIKLNKOBJ). The virtuals from AddNearItem to GetCombatStrength are
// vtable slots 254 to 338, declared in slot order; the const and mutable
// GetNearItems occupy slots 316 and 334.
enum EDamageMultBodyPart {
    DAMAGEMULT_Default = 0,
    DAMAGEMULT_Torso = 1,
    DAMAGEMULT_Head = 2,
    DAMAGEMULT_Face = 3,
    DAMAGEMULT_LeftHand = 4,
    DAMAGEMULT_LeftArm = 5,
    DAMAGEMULT_LeftLeg = 6,
    DAMAGEMULT_RightHand = 7,
    DAMAGEMULT_RightArm = 8,
    DAMAGEMULT_RightLeg = 9
};

class ZLNKWHANDS : public ZCTRLIKLNKOBJ {
    friend struct cProperties;
    friend struct ZLNKWHANDSLayoutCheck;
    friend class ZHitman3;
    friend class ZHM3Actor;
    friend class ZActor;
    friend struct ZHM3WeaponsControl;
    friend class ZHitmanActionPlaceItemToPos;

public:
    enum EFootSide {
        RIGHT = 0,
        LEFT = 1,
        CENTER = 2
    };

    ZLNKWHANDS(const char *Name, ZBaseGeom *pBaseGeom);
    static ZMessageResolver m_msgDropItem;
    static ZMessageResolver m_msgPickupItem;

    virtual ~ZLNKWHANDS();
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    virtual void ClassInit();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void CalcAnimRemapNames();
    virtual ZLnkAction *CreateLnkAction(uint32 lActionId);
    virtual void UpdateTargets();
    virtual void Reset();
    virtual void ResetTargets();
    virtual void RemoveTargets();
    virtual void AddNearItem(REF rItem);
    virtual void RemoveNearItem(REF rItem);
    virtual void OnBoidPushing(ZLNKWHANDS *pOther);
    virtual void OnBoidPushed(ZLNKWHANDS *pOther);
    virtual bool CheckRHandFireTarget();
    virtual REF GetRHandFireTarget();
    virtual void SetAimInPosition(const bool bAimInPosition);
    virtual void AddAction(int32 lAction, REF rItem);
#if !defined(OPENBLOOD_HOST_TEST)
    virtual const char *GetAnimNameFromCollision(ZIKLNKOBJ::SIKBoneCollision *pCol, bool bBigForce, ZItemTemplateWeapon *pITW);
    virtual void ReloadItem(ZItem *pReloadItem);
    virtual void LetItemFall(ZItem *pItem);
#endif
    virtual bool ShowReloadAnim(ZItemWeapon *pWeapon) const;
    virtual bool ShowChamberAnim(ZItemWeapon *pWeapon) const;
#if !defined(OPENBLOOD_HOST_TEST)
    virtual HANDSPICKUP ControlPickup(ZItem *pPickupItem);
#endif
    virtual void ControlUseOneExtra(REF rUseItem);
    virtual void ControlUseOneAlone(REF rUseItem);
    virtual void ControlUseTwo(REF rUseItem1, REF rUseItem2);
#if !defined(OPENBLOOD_HOST_TEST)
    virtual void ControlDrop(ZItem *pUseItem);
    virtual int32 GetPickupAction(HANDPICKUP &lResLHand, HANDPICKUP &lResRHand, HANDSPICKUP &lResBoth, ITEMHANDS lLHand, ITEMHANDS lRHand, ITEMHANDS lPickup, bool bPickupFit) const;
    virtual void ModifyPickupAction(ITEMHANDS &lLHand, ITEMHANDS &lRHand, ITEMHANDS &lPHand, ZItemTemplate *pItemTemplate) const;
#endif
    virtual bool OnlyVerticalAim() const;
    virtual Animation::Header *GetAimAnim(Animation::Header **pRecoil, uint32 &extraFlags);
    virtual void GetPoseEffects(float *poseWeights, int16 *poseIdToIndex);
    virtual void SetHandTarget(int hand, float *worldPos, float weight);
    virtual int DontAnimateAttachers();
    virtual void RemoveLHandIKTarget(V1 fTime, ZIKCALLBACK CallBack);
    virtual void RemoveRHandIKTarget(V1 fTime, ZIKCALLBACK CallBack);
    virtual bool UpdateAimTarget();
    virtual void SetAimTarget(const float *p0, V1 fTime, ZIKCALLBACK CallBack);
    virtual void SetAimTarget(REF rGeom, const float *p0, V1 fTime, ZIKCALLBACK CallBack, int32 lBoneId);
    virtual void RemoveAimTarget(V1 fTime, ZIKCALLBACK CallBack);
    virtual void FreezeAimTarget();
    virtual void DisableAim();
    virtual void EnableAim();
    virtual bool GetAimTarget(float *vTarget);
    virtual bool GetAimTarget(REF *prTarget) const;
    virtual REF GetAimTarget() const;
    virtual float GetDrawWeaponSpeed();
    virtual bool IsAiming() const;
    virtual void SetAimAnimPrc(float fCircle1Prc, float fCircle2Prc, float fBlendPrc);
    virtual void FireShotNotify();
    virtual void SetHitAnimation(const char *szAnimName);
    virtual void SetHitAnimHandle(ZAnimVariationHandle &handle);
#if !defined(OPENBLOOD_HOST_TEST)
    virtual void UseItem(ZItem *pZItem, int32 lType);
    virtual void DropItem(ZItem *pZItem);
    virtual void PickupItem(ZItem *pZItem);
    virtual void Reload(ZItem *pZItem);
    virtual void Chamber(ZItem *pZItem);
    virtual void PerformDrop(ZItem *pItem, bool bAddRigidBody, bool bSilent);
    virtual ZIKHAND *GetRHand();
    virtual ZIKHAND *GetLHand();
    virtual ZItem *GetLHandItem() const;
    virtual ZItem *GetRHandItem() const;
#endif
    virtual ZItemWeapon *GetLHandWeapon() const;
    virtual ZItemWeapon *GetRHandWeapon() const;
#if !defined(OPENBLOOD_HOST_TEST)
    virtual ITEMHANDS GetRHandItemType() const;
    virtual ITEMHANDS GetLHandItemType() const;
    virtual void SetRHandItemState(ITEMSTATE lState);
    virtual void SetLHandItemState(ITEMSTATE lState);
    virtual REF AttachItemToHand(ZIKHAND *pHand, REF rItem);
#endif
    virtual REF AttachRHandItem(REF rItem);
    virtual REF AttachLHandItem(REF rItem);
    virtual REFTAB *GetNearItems() const;
    virtual void SetDialog(const bool bEnable);
    virtual bool GetDialog() const;
    virtual void DialogListen(int32 lType);
    virtual void DialogTalk(int32 lType);
    virtual void SlipRHandItem();
    virtual void SlipLHandItem();
#if !defined(OPENBLOOD_HOST_TEST)
    virtual void ForceLHandItem(ZItem *pZItem, bool bBruteForce);
    virtual void ForceRHandItem(ZItem *pZItem, bool bBruteForce);
#endif
    virtual void DestroyRHandItem();
    virtual void DestroyLHandItem();
    virtual void EmptyHands();
    virtual int32 GetAmmoFor(ZItemWeapon *pWeapon);
    virtual void SetAmmoFor(ZItemWeapon *pWeapon, int32 lNrAmmo);
    virtual void SetLHandIKTarget(const float *m0, const float *p0, V1 fTime, ZIKCALLBACK CallBack);
    virtual void SetRHandIKTarget(const float *m0, const float *p0, V1 fTime, ZIKCALLBACK CallBack);
    virtual void UpdateItemActions();
    virtual void CallBackItemAction();
    virtual REFTAB *GetNearItems();
    virtual SREF PlaySpeech(uint32 lDefinitionIndex, int32 lSoundEvent, bool bUseFilter);
    virtual SREF PlayFootStep(EFootSide ePosition);
    virtual bool IsFirstPersonCamera() const;
    virtual float GetCombatStrength();

    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static bool bInitializedStaticAnimsZLNKWHANDS;
    static float m_fDmgMultDefault;
    static float m_fDmgMultLeftArm;
    static float m_fDmgMultRightArm;
    static float m_fDmgMultLeftLeg;
    static float m_fDmgMultRightLeg;
    static float m_fDmgMultTorso;
    static float m_fDmgMultHead;
    static float m_fDmgMultFace;
    static float m_fDmgMultLeftHand;
    static float m_fDmgMultRightHand;

    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static void StaticReset();
    static uint32 GetListOfLWHObjectsWithinBox(ZLNKWHANDS **pActorsListStart, ZLNKWHANDS **pActorsListEnd, const float *vBoxMatrix, const float *vBoxPosition, const float *vBoxSize);
    void ClassInit2();
    void OnMoved();
    void OnMoving();
    void CalcAimTarget(ZGEOM *pZGeom, float *vTarget, int32 iBodyPart);
    bool IsSpeechPlaying();
    void StopSpeech(bool bRemoveNotifyTargets);
    SREF PlaySpeechResource(uint32 lResourceIdentifier, int32 lSoundEvent);
    SREF PlaySpeechResourceWithFilter(uint32 lResourceIdentifier, int32 lSoundEvent, float fActorRepeat, float fAnyActorRepeat, float fPhraseRepeat);
    SREF PlaySpeechWithFilter(uint32 lDefinitionIndex, int32 lSoundEvent, float fActorRepeat, float fAnyActorRepeat, float fPhraseRepeat);
    bool IsAimInPosition() const { return flags.bits.m_bAimInPosition; }
#if !defined(OPENBLOOD_HOST_TEST)
    void EnableFootStepSounds(bool bEnable) { m_bFootStepSoundsEnabled = bEnable; }
    void EnableFootStepEvents(bool bEnable) { m_bFootStepEventsEnabled = bEnable; }
    bool FootStepSoundsEnabled() const { return m_bFootStepSoundsEnabled; }
    bool FootStepEventsEnabled() const { return m_bFootStepEventsEnabled; }
    void SetFootStepEvent(uint32 lEvent) { m_lFootStepEvent = lEvent; }
    void SetMaterial(uint32 rMaterial) { m_rMaterial = rMaterial; }
    void SetContactMaterialDescID(uint32 lId) {
        if (lId) {
            m_ContactMaterialDescID = lId;
        } else {
            m_ContactMaterialDescID = 1;
        }
    }
#endif
    enum EMaterialType {
        eHiheel = 0,
        eBarefoot = 1,
        eShoe = 2,
        eDogpaw = 3,
        eRatpaw = 4,
        eSlippers = 5,
        eBoot = 6,
        eBody = 7,
        eHead = 8,
        eLefthand = 9,
        eRighthand = 10,
        eLeftfoot = 11,
        eRightfoot = 12,
        eTorsosurface = 13
    };
#if !defined(OPENBLOOD_HOST_TEST)
    const ZSDOwner &GetSoundDef() const { return m_SoundDef; }
    ZSDOwner &GetSoundDef() { return m_SoundDef; }
    const ZSDOwner &GetMaterialDef() const { return m_MaterialDef; }
#endif
    float GetDamageMultForBone(uint8 cBodyPart) const;
    void SetDamageMultForBone(uint8 cBodyPart, float fDamageMult);
    void GetAttachBones(int hands);
    void SetAttachBones(int hands);
    void UpdateVisibilityPosition();

private:
#if !defined(OPENBLOOD_HOST_TEST)
    float m_fLastUpdatedPosition;              // 0x18c
    uint8 m_bInMotion;                         // 0x190
    unsigned char unknown_191[3];              // 0x191, padding
    ZHandBlendBone m_AttachBones[2];               // 0x194
    uint32 m_rSpeechSound;                     // 0x1f4
    ZSDOwner m_SoundDef;                       // 0x1f8
    ZSDOwner m_MaterialDef;                    // 0x208
    float m_fActorPitch;                       // 0x218
    bool m_bFootStepSoundsEnabled;             // 0x21c
    bool m_bFootStepEventsEnabled;             // 0x21d
    unsigned char unknown_21e[2];              // 0x21e
    uint32 m_lFootStepEvent;                   // 0x220
    int32 m_ContactMaterialDescID;             // 0x224
    uint32 m_rMaterial;                        // 0x228
    REF m_rCutSequence;                        // 0x22c
    V1 m_fRecoil;                              // 0x230
    const char *m_pszHitAnim;                  // 0x234
    ZAnimVariationHandle m_HitAnimHandle;      // 0x238
    ZAnimVariationHandle m_pPullItemRight;
    ZAnimVariationHandle m_pPickupItemLeft;
    ZAnimVariationHandle m_pPickupItemRight;
    ZAnimVariationHandle m_pSwapItems;
    ZAnimVariationHandle m_pReloadRevolverLeft;
    ZAnimVariationHandle m_pReloadRevolverRight;
    ZAnimVariationHandle m_pReloadPistolRight;
    ZAnimVariationHandle m_pReloadRifle;
    ZAnimVariationHandle m_pReloadSubMachineGunRight;
    ZAnimVariationHandle m_pReloadShotgun;
    ZAnimVariationHandle m_pReloadPumpgun;
    ZAnimVariationHandle m_pReloadRPG;
    ZAnimVariationHandle m_pReloadGunOneHand;
    ZTARGET m_AimTarget;                       // 0x254
    ZIKHAND m_LHand;                           // 0x2a4
    ZIKHAND m_RHand;                           // 0x310
#else
    unsigned char unknown_18c[0x37c - 0x18c];  // 0x18c, hands and unrecovered actor state
#endif
    REFTAB *m_pNearItems;                      // 0x37c
    union {
        uint8 m_Mask1;
        struct {
            bool m_bDialog : 1;
            bool m_bAimDisabled : 1;
            bool m_bAimInPosition : 1;
        } bits;
    } flags;                                   // 0x380

public:
    static ZMessageResolver m_msgCalcMats;
    static ZMessageResolver m_msgUseItem;
    static ZMessageResolver m_msgCanPickupItem;
    static ZMessageResolver m_msgEnterItemRange;
    static ZMessageResolver m_msgLeaveItemRange;
    static ZMessageResolver m_msgReloadWeapon;
    static ZMessageResolver m_msgSoundStartet;
    static ZMessageResolver m_msgSoundStopped;
    static ZMessageResolver m_msgNotifyMetaStreamReady;
    static ZMSG s_msgCutSequenceEnd;

    static TAudioPropertyID m_MaterialProperty_SoundContact;
    static TAudioPropertyID m_MaterialProperty_SoundMaterial;

    static ZAnimVariationHandle m_pPullGunRight;
    static ZAnimVariationHandle m_pPutItemLeft;
    static ZAnimVariationHandle m_pPutItemRight;
    static ZAnimVariationHandle m_pPutGunLeft;
    static ZAnimVariationHandle m_pPutGunRight;
    static ZAnimVariationHandle m_pDropItemLeft;
    static ZAnimVariationHandle m_pDropItemRight;
    static ZAnimVariationHandle m_pAimRHandGuns;
    static ZAnimVariationHandle m_pListen[2];
    static ZAnimVariationHandle m_pTalk[2];
    static ZAnimVariationHandle m_pChamberGunLeft;
    static ZAnimVariationHandle m_pChamberGunRight;
    static ZAnimVariationHandle m_pChamberRifle;
    static ZAnimVariationHandle m_pChamberShotgun;
    static ZAnimVariationHandle m_pChamberPumpgun;
    static ZAnimVariationHandle m_pChamberRPG;
    static ZAnimVariationHandle m_pChamberGrenade;
};

#if !defined(OPENBLOOD_HOST_TEST)
template <class Dest, class Source>
void vcpy(Dest *v0, const Source *v1);

typedef char check_zlnkwhands_size[(sizeof(void *) != 4 || (sizeof(ZLNKWHANDS) == 0x384)) ? 1 : -1];
typedef char check_zlnkwhands_align[(sizeof(void *) != 4 || (__alignof__(ZLNKWHANDS) == 4)) ? 1 : -1];

#define OPENBLOOD_ZLNKWHANDS_OFFSET(member) ((unsigned int)&(((ZLNKWHANDS *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZLNKWHANDSLayoutCheck {
    typedef char check_zlnkwhands_last_updated_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_fLastUpdatedPosition) == 0x18c) ? 1 : -1];
    typedef char check_zlnkwhands_in_motion_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_bInMotion) == 0x190) ? 1 : -1];
    typedef char check_zlnkwhands_reload_first_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_pReloadRevolverLeft) == 0x242) ? 1 : -1];
    typedef char check_zlnkwhands_reload_last_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_pReloadGunOneHand) == 0x252) ? 1 : -1];
    typedef char check_zlnkwhands_speech_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_rSpeechSound) == 0x1f4) ? 1 : -1];
    typedef char check_zlnkwhands_recoil_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_fRecoil) == 0x230) ? 1 : -1];
    typedef char check_zlnkwhands_aim_target_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_AimTarget) == 0x254) ? 1 : -1];
    typedef char check_zlnkwhands_lhand_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_LHand) == 0x2a4) ? 1 : -1];
    typedef char check_zlnkwhands_rhand_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_RHand) == 0x310) ? 1 : -1];
    typedef char check_zlnkwhands_near_items_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(m_pNearItems) == 0x37c) ? 1 : -1];
    typedef char check_zlnkwhands_flags_offset[(OPENBLOOD_ZLNKWHANDS_OFFSET(flags) == 0x380) ? 1 : -1];
};
#endif
#undef OPENBLOOD_ZLNKWHANDS_OFFSET

#endif

#endif
