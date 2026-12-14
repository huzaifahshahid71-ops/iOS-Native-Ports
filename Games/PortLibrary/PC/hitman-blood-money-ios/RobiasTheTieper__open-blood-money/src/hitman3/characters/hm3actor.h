#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACTOR_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACTOR_H

struct ZGEOM;
#include "openblood/engine_types.h"
#include "engine/geomsextend/zactor.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/materialdescriptiondb.h"
#include "engine/eventsbase/coli.h"
class ZItemWeapon;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"
#include "hitman3/gui/interestlevel.h"
#include "hitman3/characters/zhitman3actioncontrol.h"

class COLI;
class ZGEOMCLASSINFO;
class ZBaseGeom;
class ISerializerStream;
class ZItem;
class ZItemTemplate;
class ZHM3ItemTemplateWeapon;
class ZHM3ItemWeapon;
class ZHM3HmAs;
class ZHitman3;
class ZLNKOBJ;
class ZLNKWHANDS;
class ZROOM;
class ZParticleEmitter;
class ZAllocMany;
class ZBloodSplatters;
class ZDynamicObstacle;
struct ZHM3Damage;

class SRigidBodyVelocity;
class ZLnkAction;
class REFTAB;
class TAnimHeader;
struct LocomotionInfo;
struct SIKBoneCollision;
struct SHitInfo;
namespace Animation { struct Header; }
typedef Animation::Header AnimHeader;

namespace PF4 { class ZDynamicObstacle; }

enum EActorMessage {
    MSG_ActorDamage = 0x921,
    MSG_MoveChairFinished = 0x854,
    MSG_StunGunAttackFinished = 0x87e,
    MSG_ActorPushedFalling = 0x92c
};

#include "hitman3/interfaces/charactertype.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/lnkanimend.h"

enum EActorMapIcon {
    ActorMapIcon_Enemy = 11,
    ActorMapIcon_Neutral = 12,
    ActorMapIcon_Target = 13,
    ActorMapIcon_Animal = 15,
    ActorMapIcon_EnemyDead = 16,
    ActorMapIcon_NeutralDead = 17,
    ActorMapIcon_TargetDead = 18,
    ActorMapIcon_AnimalDead = 19,
    ActorMapIcon_Police = 20,
    ActorMapIcon_PoliceDead = 21,
    ActorMapIcon_VIP = 23,
    ActorMapIcon_OptionalTarget = 28,
    ActorMapIcon_DeadOptionalTarget = 29
};

#include "hitman3/interfaces/need.h"
#include "hitman3/interfaces/direction.h"

enum EActorSpecies {
    eHuman = 0,
    eDog = 1,
    eRat = 2,
    eCorpse = 3,
    eWheelChair = 4
};

enum eActorElevatorState {
    AE_NONE = 0,
    AE_WAITING_FORELEVATOR = 1,
    AE_MOVE_INSIDEELEVATOR = 2,
    AE_INSIDE_ELEVATOR = 3,
    AE_MOVE_OUTSIDEELEVATOR = 4
};

struct sUseElevatorInfo {
    REF rFrom;                                   // 0x00
    REF rTo;                                     // 0x04
    REF rElevator;                               // 0x08
    eActorElevatorState eAEState;                // 0x0c
    V3 vLinkEndPos;                              // 0x10
    TIMETYPE tEndPosReqTime;                     // 0x1c
    int nCellIdx;                                // 0x20
    bool bMoving;                                // 0x24
    unsigned char unknown_25[0x3];
    void LoadSave(ISerializerStream &stream);
};

struct ZDecaying {
    float value;
    float m_fTime;
    float m_fMax;
    float m_fMin;
    ZDecaying() {
        value = 0.0f;
        m_fMax = 100.0f;
        m_fTime = 5.0f;
    }
    void Update() {
        value -= g_pSysInterface->DeltaFrameTime * m_fTime;
        if (value < m_fMin)
            value = m_fMin;
        if (value > m_fMax)
            value = m_fMax;
    }
    void LoadSave(ISerializerStream &stream);
};

class ZHM3Actor : public ZActor {
public:
    ZHM3Actor(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3Actor();
    virtual void PostSave(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual bool WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const;
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void PostClassInit();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void LocalStateIK();
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl);
    virtual REF IsInElevator() const;
    TIMETYPE GetEndPosReqTime() { return m_sActorElevatorInfo.tEndPosReqTime; }
    void SetEndPosReqTime(TIMETYPE tTime) { m_sActorElevatorInfo.tEndPosReqTime = tTime; }
    virtual float GetElevatorDeltaY() const;
    virtual bool ActivateRagdoll(bool bActive, bool bTimeOutActive, bool bDrag);
    virtual void CalcAnimRemapNames();
    virtual ZLnkAction *CreateLnkAction(uint32 lActionId);
    virtual void GetVisionPos(float *vPos) const;
    virtual void OnBoidPushed(ZLNKWHANDS *pOther);
    virtual Animation::Header *GetAimAnim(Animation::Header **pRecoil, uint32 &extraFlags);
    virtual void GetPoseEffects(float *poseWeights, int16 *poseIdToIndex);
    virtual float GetDrawWeaponSpeed();
    virtual SREF PlaySpeech(uint32 lDefinitionIndex, int32 lSoundEvent, bool bUseFilter);
    virtual SREF PlayFootStep(EFootSide eSide);
    virtual float GetCombatStrength();
    virtual ACTORSTATE SetActorState(const ACTORSTATE ActorState);
    virtual void ShootIntoGround(float *vPos, const bool bForce, const bool bMakeDustAndSoundAndCalcHint);
    virtual void OnPathFinished(uint32 lReason);
    virtual void OnPathCanceled(PATH_CANCEL_REASONS lReason);
    virtual void OnPathCanceledLockedDoor(uint32 lReason);
    virtual void OnPathError(PATH_ERRORS lReason);
    virtual void OnSound(REFTAB *pTab);
    virtual void DieByForce(const float *vHitPos, const float *vHitDir, float fForce, REF rKiller);
    virtual bool VerifyPlayerVisible();
    virtual void DeterminePathLookAt(LocomotionInfo *info, float *vCurPos, float *vCurDir, float *vNewPos, float *vNewDir);
    virtual bool CanLookAt(ZGEOM *geom) const;
    virtual bool IsOnStairs() const;
    virtual Animation::Header *GetCurrentUBAnim(ZItem *pRHandItem, ZItem *pLHandItem, bool &bRightHanded) const;
    virtual Animation::ActiveAnimation *ActivateAnimSegmentWithCameraBone(Animation::Header *pAnimHeader, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed);
    virtual SREF PlaySpeechResource(uint32 lResourceIdentifier, int32 lSoundEvent);
    virtual SREF PlaySpeechResourceWithFilter(uint32 lResourceIdentifier, int32 lSoundEvent, float fActorRepeat, float fAnyActorRepeat, float fPhraseRepeat);
    virtual void SetWeapon(REF rWeapon);
    virtual REF GetWeapon() const;
    virtual void SetWeaponTemplate(const REF rWeaponTemplate);
    virtual REF GetWeaponTemplate() const;
    virtual void FireWeapon(REF rWeapon, bool bAim, float precision, bool bWantEvent);
    virtual void Bite(int anim, float *pos, float *dir, float frame, float damage);
    virtual void Punch(bool bIsRight);
    virtual void StunGunAttack();
    virtual void ThrowKnifeAtRef(REF rKnife, REF rTarget);
    virtual void ActivateRagdollOrAnim();
    virtual void ActivateRagdollNextFrame();
    virtual void InitializeHitpoints(float fHitpoints);
    virtual void SetHitpoints(float fHitpoints);
    virtual float GetHitpoints();
    virtual float TakeDamage(float fDamage);
    virtual float GetHealth();
    virtual float GetWeaponStrength();
    virtual bool IsDragEnabled() const;
    virtual ZItemTemplate *GetItemTemplate(const REF rItemTemplate);
    virtual ZItem *CreateItemFromItemTemplate(const REF rItemTemplate);
    virtual bool ActivateItem(const REF rItem, int lHand);
    virtual bool ConcealItem(const REF rItem, bool bRightHand);
    virtual void EnablePickupClothes();
    virtual void DisablePickupClothes();
    virtual bool IsWearingClothes() const;
    virtual void OnHitmanChangedClothes();
    virtual REF GetHitmanAs();
    virtual REF GetActorProperties();
    virtual void SetScriptUBAnim(Animation::Header *pAnimHeader, bool OnOff);
    virtual uint32 GetDeadBodyFlags(ZLNKOBJ *pActor);
    virtual void StartDrag(REF rDragger);
    virtual void EndDrag();
    virtual bool GetAutoAimTarget();
    virtual void SetAutoAimTarget(bool bOnOff);
    virtual void StoreUBHoldAnims();
    virtual void MapUBHoldAnimsToIdx();
    virtual Animation::Header *GetItemAssignedUBAnim(ZItem *pItem) const;
    virtual void LoadSave(ISerializerStream &stream);
    virtual bool ActivateRigidBody(const SRigidBodyVelocity *initVel);
    enum EActorBodyPosition {
        eNormal = 0,
        eSittingDown = 1,
        eSittingDownBar = 2,
        eLyingDown = 3,
        eUnknown = 4,
        eSittingDownBed = 5
    };

    enum ESittingDetails {
        eNone = 0,
        eLeft = 1,
        eCenter = 2,
        eRight = 3
    };

    struct SBodyInfo {
        ZGEOM *pBody;                            // 0x00
        int16 oldpos[3];                         // 0x04
        bool bNude;                              // 0x0a
        unsigned char unknown_0b;
        void LoadSave(ISerializerStream &stream);
        void SetPos(const float *p0) {
            oldpos[0] = static_cast<int16>(p0[0]);
            oldpos[1] = static_cast<int16>(p0[1]);
            oldpos[2] = static_cast<int16>(p0[2]);
        }
        void GetPos(V3 &p0) {
            p0[0] = oldpos[0];
            p0[1] = oldpos[1];
            p0[2] = oldpos[2];
        }
    };

    enum EBloodSpurtType {
        eBloodSpurt = 0,
        eKnifeSlash = 1,
        eKnifeSlit = 2,
        eKnifeImpact = 3,
        eBluntImpact = 4
    };

    void Initialize(const char *Name, ZBaseGeom *pBaseGeom);
    int32 CalcBoneNumber(float *p0, ZIKLNKOBJ::SIKBoneCollision BoneColi);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    void OnHitObject(COLI *pColi);
    void OnZHM3Damage(ZHM3Damage *pDamage);
    void ManageDamage(ZHM3Damage *pDamage);
    void OnProjectileDamage(SHitInfo *pHitInfo);
    float CalcDamage(ZIKLNKOBJ::SIKBoneCollision *BoneColi, int32 iDamageType, float fBaseDamage);
    const char *GetAnimNameFromCollision(ZIKLNKOBJ::SIKBoneCollision *pCol, bool bBigForce, int &iAnimMode);
    static ZMessageResolver m_msgInfectedAnastetic;
    static TypeID m_Id;
    static TypeID m_Mask;
    int32 GetAmmoFor(ZItemWeapon *pWeapon);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void SetAmmoFor(ZItemWeapon *pWeapon, int32 lNrAmmo);
    static void StaticReset();
    static bool bInitializedStaticAnimsZHM3Actor;
    static bool m_bIsLoadingSavegame;
    static float m_sfLastPush;
    static float m_TimeOfLastAnyActorSpeech;
    static ZAnimVariationHandle m_pPunchRifle2;
    static ZAnimVariationHandle m_pDieForward;
    static ZAnimVariationHandle m_pDieBackward;
    static ZAnimVariationHandle m_pDieStrangle;
    static ZAnimVariationHandle m_pAnimDieStrangleChair;
    static ZAnimVariationHandle m_pAnimHumanShieldGrab;
    static ZAnimVariationHandle m_pAnimHumanShieldAmbient;
    static ZAnimVariationHandle m_pAnimHumanShieldWalkForward;
    static ZAnimVariationHandle m_pAnimHumanShieldWalkBackward;
    static ZAnimVariationHandle m_pAnimHumanShieldWalkRight;
    static ZAnimVariationHandle m_pAnimHumanShieldWalkLeft;
    static ZAnimVariationHandle m_pAnimHumanShieldTurnLeft;
    static ZAnimVariationHandle m_pAnimHumanShieldTurnRight;
    static ZAnimVariationHandle m_pAnimHumanShieldAim;
    static ZAnimVariationHandle m_pAnimHumanShieldAimWalk;
    static ZAnimVariationHandle m_pAnimHumanShieldAimEnter;
    static ZAnimVariationHandle m_pAnimHumanShieldAimExit;
    static ZAnimVariationHandle m_pAnimHumanShieldKnockout;
    static ZAnimVariationHandle m_pAnimHumanShieldReloadDown;
    static ZAnimVariationHandle m_pAnimHumanShieldReloadUp;
    void AddUBHoldAnim(int32 &iIdx, const char *szHandleName) { m_aUBAnims[iIdx++] = GetAnimHeaderFromHandleName(szHandleName); }
    Animation::Header *GetAnimHumanShieldAmbient() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldAmbient); }
    Animation::Header *GetAnimHumanShieldWalkForward() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldWalkForward); }
    Animation::Header *GetAnimHumanShieldWalkBackward() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldWalkBackward); }
    Animation::Header *GetAnimHumanShieldWalkRight() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldWalkRight); }
    Animation::Header *GetAnimHumanShieldWalkLeft() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldWalkLeft); }
    Animation::Header *GetAnimHumanShieldKnockout() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldKnockout); }
    Animation::Header *GetAnimHumanShieldTurnLeft() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldTurnLeft); }
    Animation::Header *GetAnimHumanShieldTurnRight() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldTurnRight); }
    Animation::Header *GetAnimHumanShieldAimEnter() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldAimEnter); }
    Animation::Header *GetAnimHumanShieldReloadDown() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldReloadDown); }
    Animation::Header *GetAnimHumanShieldReloadUp() const { return GetAnimHeaderFromVariation(m_pAnimHumanShieldReloadUp); }
    Animation::Header *GetAnimDieStrangleChair() const { return GetAnimHeaderFromVariation(m_pAnimDieStrangleChair); }
    static ZAnimVariationHandle m_pAnimHedgeCutterKill;
    static ZAnimVariationHandle m_pAnimBaseballBatKill;
    static ZAnimVariationHandle m_pAnimFireExtinguisherKill;
    static ZAnimVariationHandle m_pAnimHammerKill;
    static ZAnimVariationHandle m_pAnimPickAxeKill;
    static ZAnimVariationHandle m_pAnimPitchforkKill;
    static ZAnimVariationHandle m_pAnimShovelKill;
    static ZAnimVariationHandle m_pAnimCaneSwordKill;
    static ZAnimVariationHandle m_pAnimStungunKill;
    static ZAnimVariationHandle m_pAnimScrewdriverKill;
    static ZAnimVariationHandle m_pAnimStunFront;
    static ZAnimVariationHandle m_pAnimDisarmTakeGun;
    static ZAnimVariationHandle m_pDieOnSpot;
    static ZAnimVariationHandle m_pBeingDisposed;
    static ZAnimVariationHandle m_pBeingDisposedToTruck;
    static ZAnimVariationHandle m_pLieDownFromLeft;
    static ZMessageResolver m_msgChangeSuit;
    static ZMessageResolver m_msgChangeNude;
    static ZMessageResolver m_msgChangeNormalCloth;
    static ZMessageResolver m_msgProjectileHit;
    static ZMessageResolver m_msgDragStart;
    static ZMessageResolver m_msgDragEnd;
    static ZMessageResolver m_msgChangeMesh;
    static ZMessageResolver m_msgHitObject;
    static ZMessageResolver m_msgActorDamage;
    static ZMessageResolver m_msgActorDie;
    static ZMessageResolver m_msgAddItemToInventory;
    static ZMessageResolver s_msgGetHatchGeom;
    static ZMessageResolver s_msgGetPivotDelta;
    static ZMessageResolver m_msgWaterBoxEnter;
    static ZMessageResolver m_msgWaterBoxLeave;
    enum EAnimHandles {
        eHandlePistolHold = 0,
        eHandlePistolRecoil = 1,
        eAnimHandles = 2
    };

    enum EMood {
        eNoMood = 0,
        eSadMood = 1,
        eRageMood = 2,
        eSmileMood = 3,
        eSmile1Mood = 4,
        eHappyMood = 5,
        eScaredMood = 6,
        ePainMood = 7,
        eWonderingMood = 8,
        eWorriedMood = 9,
        eDisgustMood = 10,
        eAngryMood = 11,
        eSneerMood = 12,
        eSurpriseMood = 13,
        eYellMood = 14,
        eFrown = 15,
        eDeathMoods = 16
    };

    static TScenePropertyID m_MaterialProperty_BloodStain;
    static ZAnimVariationHandle m_AnimHandles[eAnimHandles];
    static void ResolveStaticResourceRefs();
    static int m_MoodBlinkid;
    static int m_MoodSadId;
    static int m_MoodTerrorId;
    static int m_MoodRageId;
    static int m_MoodSmile0Id;
    static int m_MoodSmileCId;
    static int m_MoodHappyId;
    static int m_MoodYuckId;
    static int m_MoodAngryId;
    static int m_MoodMouthOpenId;
    static int m_MoodSneerId;
    static int m_MoodJawOpenId;
    static int m_MoodLookUpId;
    static int m_MoodWideId;
    static int m_MoodSurpriseId;
    static int m_MoodYellId;
    static int m_MoodFrownId;
    static int m_MoodWobbleId;
    static int m_MoodCryCId;
    static int m_MoodCry0Id;
    static int m_MoodPain0Id;
    static int m_MoodPainCId;
    static int m_MoodMouthPullDownId;
    static ZMessageResolver m_msgRequestDeltaY;
    static ZMessageResolver s_msgActivate;
    static ZMessageResolver s_msgDeactivate;
    static ZMessageResolver s_msgRegisterNearbyUser;
    static ZMessageResolver s_msgUnregisterNearbyUser;
    static ZAnimVariationHandle m_pStunGunAttack;
    static ZAnimVariationHandle m_pPunchLeft;
    static ZAnimVariationHandle m_pPunchGun;
    static ZAnimVariationHandle m_pPunchRifle1;
    static ZAnimVariationHandle m_pDieSyringe;
    static ZAnimVariationHandle m_pDieSyringeCostume;
    static ZAnimVariationHandle m_pDieSyringeSittingDown;
    bool HasCostumeDieSyringeAnim() const;
    Animation::Header *GetAnimDieSyringe() const;
    void GetOverrideHitpoints(uint32 &hp);
    void ResetWeapon();
    void WantBloodStain(bool bWantIt);
    void SetMood(uint8 mood, float weight);
    void SetInterruptable(bool bInterruptable);
    bool IsInInterruptableState();
    bool WantBloodOnHit() const;
    bool WantViewPrimHideUnhideRequest() const;

    void InitMapIcon(bool bForceShow);
    bool CreateBloodPoolAndCheckRetry();
    void ResetDoorUse();
    void UpdateDoorUse();
    void UpdateElevatorState(bool bForce);
    void HandleClothDragActions();
    uint32 GetNormalIcon();
    uint32 GetDeadIcon();
    void LookAt(REF rGeom);
    void OnNewPath();
    bool FindSitDownGeom(float *vPos, float *vDir, bool &bIsBarChair, int iSitDirection, REF rGeom);
    bool FindLieDownGeom(float *vPos, float *vDir, bool bFromLeft);
    REF FindLightSwitch();
    void SetTension(eInterestlevel l);
    void SetVisionRangeAndFOV(float range, float fov);
    eNeed GetMaxNeed(float min);
    void SetNeed(eNeed need, float val);
    float GetNeed(eNeed need);
    void UpdateNeeds();
    void AttachToElevator(REF rElevGroup);
    void DetachFromElevator();
    void UpdateAttachDetachElevator();
    void SetNeedTime(eNeed need, float t);
    bool IsWeaponDrawn();
    bool CanHolsterWeapon();
    bool HolsterWeapon();
    bool HolsterWeaponInstant();
    bool TriggerWeaponPush(ZHM3ItemTemplateWeapon *pTemplate);
    bool IsBeingPushed() const;
    void SetOverrideHitpoints(const uint32 &hp);
    int32 SitDown(Animation::Header *pAnim, bool bMirror);
    int32 SitDownInstant(Animation::Header *pAnim, bool bMirror);
    int32 LieDown(bool bFromLeft);
    void SitUp();
    bool IsBodyKnownAndUnchanged(REF rActor);
    void RegisterDeadBody(REF rActor);
    void DropBloodStain();
    void PickupItem(ZItem *pItem);
    void Die();
    void ShootIntoGroundCallback(SExtendedImpactInfo *pImpact);
    void IdleLookAt(REF rLookAt);
    void DragBody(ZHM3Actor *pDragTarget);
    void MoveHipOutOfGeometry();
    void UpdateDragCarry();
    void UpdateCollisionSoundAndEffects();
    void OnObjectVisible(ZMSG Msg, void *pData);
    bool IsBeingKilled() const { return flags.bits.m_bIsBeingKilled; }
    void SetBeingKilled(bool bBeingKilled) { flags.bits.m_bIsBeingKilled = bBeingKilled; }
    bool CanOpenDoors() const { return flags.bits.m_bCanOpenDoors; }
    bool IsHumanShield() const { return hitmanTrackingFlags.bits.m_IsHumanShield; }
    bool IsHoldingShootableItem() const {
        return flags2.bits.m_bIsHoldingShootableItemR || flags2.bits.m_bIsHoldingShootableItemL;
    }
    SREF PlaySpeechResourceNoFilter(uint32 lResourceIdentifier, int32 lSoundEvent);
    SREF PlaySpeechWithFilter(uint32 lDefinitionIndex, int32 lSoundEvent, float fActorRepeat, float fAnyActorRepeat, float fPhraseRepeat);
    void AllocBreathEmitter();
    void FreeBreathEmitter();
    void RemoveAllMouthEmitters();
    void UpdateMouthEmitters();
    void AddMouthEmitter(REF rEmitter);
    void RemoveMouthEmitter(REF rEmitter);
    bool IsHitmanHidingBehindNextDoor(REF &rDoor, float *vDoorCorner);
    bool CanPlayOneliner(float fTimeThreshold);
    bool GetFlankingPos(REF rTarget, eDirection dir, float *pos);
    bool GetBodyCheckPosDir(float *pos, float *dir);
    void GetPosOnPath(REF rActor, float fDist, float *vPos);
    void OnPickupItem(ZItem *pItem);
    void OnChangeNude();
    void OnChangeNormalCloth();
    void EnableDrag(bool bActionOnly);
    void DisableDrag(bool bActionOnly);
    bool ReloadWeapon(bool forceReload);
    bool IsAimingAtTarget(REF rTarget, float precision, REF &coliRef, float *coliPos);
    bool IsFriendWithinFireCone(float *vTargetDir, float fPrecision);
    float CalculateStopDistanceToAvoidObstacle();
    int32 PlayAnimSegmentWithCameraBone(int32 iAnimIndex, uint32 dwMode, float fFrom, float fTo, float fSpeed);
    int32 PlayAnimSegmentWithCameraBone(Animation::Header *pAnimHeader, uint32 dwMode, float fFrom, float fTo, float fSpeed);
    bool CanPlayAnimSegmentPF(Animation::Header *pAnimHeader, float fFrom, float fTo, bool bMirror);
    void ActivateBloodSpurt(uint32 iBoneIndex, const float (&vSpurtDir)[3], const EBloodSpurtType eSpurtType);
    void ActivateBloodSpurt(const float (&vLocation)[3], const float (&vSpurtDir)[3], const EBloodSpurtType eSpurtType);
    void StartActionRepairUtilBox(ZGEOM *pUtilBox);
    void StartActorStrangulatedInElevator(ZGEOM *pHatch);
    void StartActionCIARemoved(ZHM3Actor *pWarden, ZGEOM *pBed, ZGEOM *pCDoor, ZGEOM *pElevDoor, ZGEOM *pCam1, ZGEOM *pCam2, PF4::ZDynamicObstacle *pObstacle);
    void StartActionMoveChair(Animation::Header *pAnim, bool bReset);
    bool StartActionMoveChairIfApplicable(Animation::Header *pAnim, bool bReset);
    uint32 FindUBAnimIdx(const char *szAnimName);
    void OnPushed(float *p0, bool bIgnoreAiming, bool bPushedFromHSMode);
    bool CheckBloodSplatter(ZBloodSplatters *bloodsplatter, const float *lp, const float *ln, uint8 lBoneId, ZLNKOBJ *lnkobj, uint32 lSourcePrim, bool bSlide);
    void CreateBloodSplatter(float *vPos, float *vDir, uint8 lBoneId);
    ZAllocMany *GetSpurtEffect(EBloodSpurtType eSpurtType);
    void SetLastHitPos(float *vPos);
    void SetLastHitDir(float *vDir);
    void SetLastHitForce(float fForce);
    void ResetHitmanTracking();
    bool ShouldActorBleed();
    void OnObjectNotVisible(ZMSG Msg, void *pData);
    void CheckRunningHitman(float fDist);
    void CheckArmedHitman(float fDist);
    void CheckShootableItem(float *vOrigin, float *vDir, REF rWeapon, REF rWeaponOwner);
    void CheckStealthyHitman(float fDist);
    void CheckHitmanVicinity(float fDist);
    void CheckLockpickingHitman(float fDist);
    void ForceObjectVisibleUpdate(uint32 rObj, uint32 iFlags, uint32 iExtraFlags);
    void SetLockUbAnim(bool bLock);
    bool GetLockUbAnim();
    bool GetLeaveBloodTrail() { return flags.bits.m_bLeaveBloodTrail; }
    void SetLeaveBloodTrail(bool bLeave) { flags.bits.m_bLeaveBloodTrail = bLeave; }
    void SetBloodStainDropped(bool bDropped) { flags.bits.m_bBloodStainDropped = bDropped; }
    void SetBodyPosition(EActorBodyPosition eBodyPosition) { m_eBodyPosition = eBodyPosition; }
    EActorBodyPosition GetBodyPosition() const { return m_eBodyPosition; }
    EActorSpecies GetActorSpecies() const { return m_eActorSpecies; }
    bool IsSittingDown() const { return m_eBodyPosition == eSittingDown || m_eBodyPosition == eSittingDownBar; }
    bool IsSittingPosition() const { return static_cast<uint32>(m_eBodyPosition - 1) < 2; }
    void SetUseFurnitureMat(const M33 &m) { mattoquat(m_qUseFurniture, m); }
    void GetUseFurnitureMat(M33 &m) { quattomat(m, m_qUseFurniture); }
    void OnRoomChange(ZROOM *pRoom);
    ZROOM *GetActorCurrentRoom() const;
    void SetHumanShield(bool bOnOff);
    REF CreateWeapon();
    void CreateAndHideWeapon();
    static uint32 GetListOfActorsWithinBox(ZActor **pActorsListStart, ZActor **pActorsListEnd, const float *vBoxMatrix, const float *vBoxPosition, const float *vBoxSize);
    void UpdateReloadAnims(ZHM3ItemTemplateWeapon *pTemplate);
    bool IsRagdoll();
    REF GetDragPerson();
    void SetBaseForce(float fForce);
    void SetLastDamageWeapon(ZHM3ItemWeapon *pWeapon);
    ZHM3ItemWeapon *GetLastDamageWeapon();
    bool IsLastWeaponDamageOwnerHitman() const;
    float GetStartingHitpoints();
    void SetNearDeath(bool bNearDeath);
    bool GetNearDeath() const { return flags.bits.m_bNearDeath; }
    void SetWantBloodOnHit(bool bWantBlood);
    void SetAccidentKilled(bool bAccidentKilled);
    bool IsAccidentKilled() const;
    bool IsDressBloody() const;
    void SetBodyBag();
    void PutBodyOnTable(float *m, float *p, bool bMakeInvisible);
    void StartDrop(ZHitman3 *pHitman, ZHM3ActionControl::EDropBodyMode iType, float *m, float *v);
    void SetMayBeBodyBagged(bool bMayBeBodyBagged);
    void SetIgnoreHelpRequests(bool bIgnore);
    bool WillIgnoreHelpRequests() { return flags.bits.m_bIgnoreHelpRequest; }
    void SetIsSearching(bool bSearching);
    void SetVisionRangesAndFOVs(float fRelaxedRange, float fRelaxedFOV, float fAlertRange, float fAlertFOV);
    void SetSuspectedSuit(ZHM3HmAs *pSuit);
    bool IsSuitSuspected(ZHM3HmAs *pSuit);
    bool IsSearching() const { return flags.bits.m_bIsSearching; }
    float GetTension() { return m_fTension; }
    void IncreaseTension(float fAmount);
    void ReleaseTension();
    bool CCWeaponTriggersBloodSpray(ZItem *pWeapon);
    void OnReleaseItemFromHands(ZItem *pItem);
    void DropItemsInHand();
    bool IsCarryingTwoHandedWeapon();
    bool IsCarryingOneHandedWeapon();

    eCharacterType m_eCharacterType;             // 0x8b0
    REF m_rHitmanAs;                             // 0x8b4
    REF m_rWeapon;                               // 0x8b8
    REF m_rWeaponTemplate;                       // 0x8bc
    bool m_bIsInOutsideLocation;                 // 0x8c0
    bool m_bIsInWater;                           // 0x8c1
    unsigned char unknown_8c2[0x2];
    ZHM3ItemWeapon *m_pLastDamageFromWeapon;     // 0x8c4
    REF m_rDragTarget;                           // 0x8c8
    ZIKLNKOBJ *m_pDragPerson;                    // 0x8cc
    int8 m_iDragBone;                            // 0x8d0
    int8 m_iDragParticle;                        // 0x8d1
    unsigned char unknown_8d2[0x2];
    float m_fStartingHitpoints;                  // 0x8d4
    float m_fHitpoints;                          // 0x8d8
    float m_fTension;                            // 0x8dc
    bool m_bDecayTension;                        // 0x8e0
    unsigned char unknown_8e1[0x3];
    float m_fRelaxedVisionRange;                 // 0x8e4
    float m_fRelaxedFOV;                         // 0x8e8
    float m_fAlertVisionRange;                   // 0x8ec
    float m_fAlertFOV;                           // 0x8f0
    ZHM3HmAs *m_pSuspectedSuit;                  // 0x8f4
    uint32 m_lOriginalVariantId;                 // 0x8f8
    uint32 m_lOriginalPrim;                      // 0x8fc
    float m_fHunger;                             // 0x900
    float m_fHungerTime;                         // 0x904
    float m_fThirst;                             // 0x908
    float m_fThirstTime;                         // 0x90c
    float m_fToilet;                             // 0x910
    float m_fToiletTime;                         // 0x914
    float m_fInterest;                           // 0x918
    float m_fInterestTime;                       // 0x91c
    ZDecaying m_PushAnnoyance;                   // 0x920
    V3 m_vLastHitPos;                            // 0x930
    V3 m_vLastHitDir;                            // 0x93c
    float m_fLastHitForce;                       // 0x948
    TIMETYPE m_tBeganSeeingHitman;               // 0x94c
    TIMETYPE m_tBeganSeeingHitmanRunning;        // 0x950
    TIMETYPE m_tFriskBoxIntrusionStartTime;      // 0x954
    TIMETYPE m_tBeganSeeingHitmanStealthy;       // 0x958
    struct {
        ZGEOM *m_CurrentDoorGeom;                // 0x95c
        int32 m_LastDoorPing;                    // 0x960
        int32 m_LastDirectPathQuery;             // 0x964
        float m_HasPausedSecs;                   // 0x968
        V3 m_DoorNormal;                         // 0x96c
        union {
            uint8 m_LoadSaveMask;                // 0x978
            struct {
                bool m_bOpenDoorAnimStarted : 1;
                bool m_bDoorIsDouble : 1;
                uint32 m_iMoveThroughDirection : 1;
                bool m_bMovingThroughDoor : 1;
                uint32 m_iIsDoorOpen : 2;
            } bits;
        };
    } m_UseDoorInfo;
    union {
        int16 loadSaveMask;
        struct {
            bool m_bCheckIfHitmanIsArmed : 1;
            bool m_bHitManVisiblyArmed : 1;
            bool m_bPreFrameUpdateDie : 1;
            bool m_bHitmanRunningTooLong : 1;
            bool m_bHitmanStealthyTooLong : 1;
            bool m_bHitmanIsNear : 1;
            bool m_bHitmanIntrudedFriskBox : 1;
            bool m_bDressPropertyBloodyDress : 1;
            bool m_bCheckLockpickingHitman : 1;
            bool m_bHitmanVisiblyLockpicking : 1;
            bool m_IsHumanShield : 1;
            bool m_bBulletWentThroughMe : 1;
        } bits;
    } hitmanTrackingFlags;                       // 0x97c
    REF m_rActorProperties;                      // 0x980
    float m_HumanShieldWeight;                   // 0x984
    Animation::Header *m_pScriptUbAnim;          // 0x988
    Animation::Header *m_pSpecialPushAnim;       // 0x98c
    ZAnimVariationHandle m_pPutBodyOnTable;      // 0x990
    unsigned char unknown_992[0x2];
    Animation::Header *m_aUBAnims[17];           // 0x994
    EActorBodyPosition m_eBodyPosition;          // 0x9d8
    ESittingDetails m_eSittingDetails;           // 0x9dc
    union {
        int32 loadSaveMask;
        struct {
            bool m_bScriptUbAnimActive : 1;
            bool m_bBloodStainDropped : 1;
            bool m_bWearingClothes : 1;
            bool m_bTakeClothesActionActive : 1;
            bool m_bDrageActionActive : 1;
            bool m_bIsAutoaimTarget : 1;
            bool m_bLockUbAnim : 1;
            bool m_bMayDisable : 1;
            bool m_bBodyReported : 1;
            bool m_bUnconscious : 1;
            bool m_bWeaponCreated : 1;
            uint8 m_iRagdollAtNextFrame : 2;
            bool m_bUseUBRagdoll : 1;
            bool m_bRelayShootIntoGroundCB : 1;
            bool m_bUseRigidBodyOnPush : 1;
            bool m_bNearDeath : 1;
            bool m_bMayBeBodyBagged : 1;
            bool m_bIsBodyBag : 1;
            bool m_bIgnoreHelpRequest : 1;
            bool m_bHitmanVisible : 1;
            bool m_bIgnoreDisguise : 1;
            bool m_bIsInInterruptableState : 1;
            bool m_bLeaveBloodTrail : 1;
            bool m_bIsBeingKilled : 1;
            bool m_bAttachToElevator : 1;
            bool m_bDetachFromElevator : 1;
            bool m_bAccidentKilled : 1;
            bool m_bIsSearching : 1;
            bool m_bMovingRagdoll : 1;
            bool m_bCanOpenDoors : 1;
            bool m_bLastDamageWeaponOwnerIsHitman : 1;
        } bits;
    } flags;                                     // 0x9e0
    float m_fBaseForce;                          // 0x9e4
    Animation::ActiveAnimation *m_pDeathAnim;    // 0x9e8
    EActorSpecies m_eActorSpecies;               // 0x9ec
    SBodyInfo m_BodyArray[10];                   // 0x9f0
    uint8 m_iMaxBody;                            // 0xa68
    uint8 m_iStoreBody;                          // 0xa69
    unsigned char unknown_a6a[0x2];
    ZROOM *m_pCurrentRoom;                       // 0xa6c
    float m_BlinkCycle;                          // 0xa70
    uint8 m_Mood;                                // 0xa74
    unsigned char unknown_a75[0x3];
    float m_MoodScale;                           // 0xa78
    uint8 m_iScriptPriorityUpdate;               // 0xa7c
    unsigned char unknown_a7d[0x3];
    ZGEOM *m_pChair;                             // 0xa80
    float m_qUseFurniture[4];                    // 0xa84
    V3 m_vUseFurniture;                          // 0xa94
    bool m_bOnScreenLastFrame;                   // 0xaa0
    unsigned char unknown_aa1[0x3];
    float m_fLeaveScreenTime;                    // 0xaa4
    ZParticleEmitter *m_pBreathEmitter;          // 0xaa8
    REFTAB *m_pMouthEmitters;                    // 0xaac
    float m_fTimeSinceLastOneliner;              // 0xab0
    bool m_bBlinkingDisabled;                    // 0xab4
    bool m_bUBHoldAnimsEnabled;                  // 0xab5
    unsigned char unknown_ab6[0x2];
    eInterestlevel m_eLastPushedLevel;           // 0xab8
    sUseElevatorInfo m_sActorElevatorInfo;       // 0xabc
    REF m_rContainingElevator;                   // 0xae4
    REF m_rOldParent;                            // 0xae8
    union {
        uint32 loadSaveMask2;
        struct {
            uint8 m_iTimeToNextElevatorUpdate;
            bool m_bDieWithoutRagdollOrAnim : 1;
            bool m_bDieWithoutRagdollOneshot : 1;
            bool m_bForceDisableDragAction : 1;
            bool m_bUpdateElevatorState : 1;
            bool m_bDoNotAddActorToVisionSystem : 1;
            bool m_bDoNotMoveHipOutOfGeometry : 1;
            bool m_bDisableRagdollForShots : 1;
            bool m_bDragActionShown : 1;
            bool m_bClothActionShown : 1;
            bool m_bInContainer : 1;
            bool m_bRigidBodyInUse : 1;
            uint8 m_iLookAtTime : 3;
            bool m_bIsHoldingShootableItemL : 1;
            bool m_bIsHoldingShootableItemR : 1;
            bool m_bWantBloodOnHit : 1;
        } bits;
    } flags2;                                    // 0xaec
    int m_iNumVariants;                          // 0xaf0
    bool m_bHidePrimFromCamera;                  // 0xaf4
    unsigned char unknown_af5[0x3];
    float m_fLastClothActionStatusChange;        // 0xaf8
    float m_fLastDragActionStatusChange;         // 0xafc
};

typedef char check_hm3actor_size[(sizeof(void *) != 4 || (sizeof(ZHM3Actor) == 0xb00)) ? 1 : -1];

inline void ZHM3Actor::SetAccidentKilled(bool bAccidentKilled) {
    flags.bits.m_bAccidentKilled = bAccidentKilled;
}

inline bool ZHM3Actor::IsAccidentKilled() const {
    return flags.bits.m_bAccidentKilled;
}

inline bool ZHM3Actor::IsDressBloody() const {
    return hitmanTrackingFlags.bits.m_bDressPropertyBloodyDress;
}

inline bool ZHM3Actor::IsSuitSuspected(ZHM3HmAs *pSuit) {
    return m_pSuspectedSuit == pSuit;
}

inline void ZHM3Actor::SetVisionRangesAndFOVs(float relaxedrange, float relaxedfov, float alertrange, float alertfov) {
    m_fRelaxedVisionRange = relaxedrange;
    m_fRelaxedFOV = relaxedfov;
    m_fAlertVisionRange = alertrange;
    m_fAlertFOV = alertfov;
    SetVisionRangeAndFOV(relaxedrange, relaxedfov);
}

#include "hitman3/characters/damagetype.h"

struct SHitInfo {
    COLI *pColi;
    REF rShot;
    REF rWeapon;
    REF rWeaponOwner;
    REF rWeaponTemplate;
    float fRange;
};

typedef SHitInfo THitInfo;

struct ZHM3Damage {
    SHitInfo HitInfo;    // 0x00
    COLI m_Coli;
    EDamageType m_eDamageType;   // 0x80
    bool m_bBigForce;    // 0x84
    unsigned char unknown_085[3];
    float m_fBaseDamage;    // 0x88
    uint32 m_BodyPart;    // 0x8c
    float *GetHitLocation() { return HitInfo.pColi->cp; }
    float *GetHitNormal() { return HitInfo.pColi->ln; }
    EDamageType GetDamageType() { return m_eDamageType; }
    float GetBaseDamage() { return m_fBaseDamage; }
    inline __attribute__((always_inline)) ZHM3Damage() {
        HitInfo.pColi = &m_Coli;
        HitInfo.rShot = 0;
        HitInfo.rWeapon = 0;
        HitInfo.rWeaponOwner = 0;
        HitInfo.rWeaponTemplate = 0;
        HitInfo.fRange = 0.0f;
        m_Coli.lp[0] = 0.0f;
        m_Coli.lp[1] = 0.0f;
        m_Coli.lp[2] = 0.0f;
        m_Coli.ln[0] = 0.0f;
        m_Coli.ln[1] = 0.0f;
        m_Coli.ln[2] = 0.0f;
        m_Coli.cp[0] = 0.0f;
        m_Coli.cp[1] = 0.0f;
        m_Coli.cp[2] = 0.0f;
        m_Coli.ColiRef = 0;
        m_Coli.m_BoneId = 0;
        m_Coli.m_bBothSides = false;
        m_eDamageType = UNKNOWN;
        m_bBigForce = false;
        m_fBaseDamage = 1.0f;
        m_BodyPart = 0;
    }
    inline __attribute__((always_inline)) ZHM3Damage(EDamageType eDamageType, REF rEnemy) {
        HitInfo.rWeaponOwner = rEnemy;
        HitInfo.pColi = &m_Coli;
        HitInfo.rShot = 0;
        HitInfo.rWeapon = 0;
        HitInfo.rWeaponTemplate = 0;
        HitInfo.fRange = 0.0f;
        ColiReset(&m_Coli);
        m_eDamageType = eDamageType;
        m_bBigForce = false;
        m_fBaseDamage = 1.0f;
        m_BodyPart = 0;
    }
    void ColiReset(COLI *pColi) {
        pColi->lp[0] = 0.0f;
        pColi->lp[1] = 0.0f;
        pColi->lp[2] = 0.0f;
        pColi->ln[0] = 0.0f;
        pColi->ln[1] = 0.0f;
        pColi->ln[2] = 0.0f;
        pColi->cp[0] = 0.0f;
        pColi->cp[1] = 0.0f;
        pColi->cp[2] = 0.0f;
        pColi->ColiRef = 0;
        pColi->m_BoneId = 0;
        pColi->m_bBothSides = false;
    }
    void SetHitLocNorm(const float *vLocation, const float *vNormal) {
        v3copy(HitInfo.pColi->cp, vLocation);
        v3copy(HitInfo.pColi->ln, vNormal);
    }
    void SetBaseDamage(float fBaseDamage) { m_fBaseDamage = fBaseDamage; }
    void SetDamageType(EDamageType eType) { m_eDamageType = eType; }
    void SetWeaponRef(REF rWeapon) { HitInfo.rWeapon = rWeapon; }
    void SetWeaponOwner(REF rWeaponOwner) { HitInfo.rWeaponOwner = rWeaponOwner; }
};

typedef char check_zhm3damage_size[(sizeof(void *) != 4 || (sizeof(ZHM3Damage) == 0x90)) ? 1 : -1];
typedef char check_zhm3damage_align[(sizeof(void *) != 4 || (__alignof__(ZHM3Damage) == __alignof__(COLI))) ? 1 : -1];

#endif
